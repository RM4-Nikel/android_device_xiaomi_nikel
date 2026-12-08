# BMI160 step-counter resume correction — 2026-12-08

## Evidence and scope

The working phone uses the 2019 MIUI stock kernel, not the older source-built
kernel. Driver step_counter binds dummy I2C client 2-007a; native BMI160 gsensor
uses 1-0068. After two successful deep suspend cycles, failed_resume=2 and logs
show dummy-address I2C -121, chip-ID failure and resume -5.

Legacy Bosch source independently shows probe stores bmi160_acc_i2c_client in
obj->client, while resume calls step_c_init_client(client) using its dummy
argument. Reference: [legacy driver](https://github.com/Smosia/hennessy_3.10.72/blob/b6de2dc92084c307f253ac05bc25400a15bc0f2c/kernel-3.10/drivers/misc/mediatek/step_counter/bmi160_stc/bmi160_stc.c).
The equivalent source patch is patches/kernel-bmi160-step-resume.patch; it passes
git apply --check against that pinned reference. The currently published
RM4-Nikel kernel checkout lacks this driver and does not reproduce stock 2019.

Stock ARM64 disassembly confirms suspend only sets obj->suspend=1, with no
hardware write. Resume calls chip initialization with the incoming dummy client,
then clears the flag on success. Probe uses obj->client for initialization.
The initialization also programs 200 Hz and suspend mode; switching just the
address would overwrite the primary BMI160/FIFO owner's configuration on wake.
The minimal fix pairs suspend's software state change without reinitializing
shared hardware. It does not unbind/disable the step driver or invent step data.
Functional pedometer counting is not established by this fix.

## Reproducible stock-kernel adapter

Original prebuilt/kernel-stock is preserved, SHA256
fe3d4f60ebf16cd515bdc1e71a385a495852cc78050e967c819e1993facaf661.
Run tools/patch-stock-step-resume.py with distinct input and output paths.
The tool refuses any other input hash, verifies the surrounding instructions,
changes exactly one ARM64 instruction at uncompressed Image offset 0x3f6e78:
BL step_c_init_client (7e ff ff 97) -> MOV w0,#0 (00 00 80 52).
The existing success path still clears obj->suspend at offset 100 and returns 0.
No function size, address, ABI, DTB, probe or sensor activation code is changed.
The gzip stream is deterministically regenerated and the original DTB appended
byte-for-byte. This is a binary adaptation of stock, not a source kernel build.

Generated prebuilt/kernel-stock-step-resume SHA256:
be74fca4fdf37c12f7882517eb9149aed8e4767744d33657cfe332eac22e24ec.
Host checks passed: reproducibility, identical decompressed size/DTB, changed
bytes restricted to that instruction, rejection of wrong/truncated/already-fixed
inputs and disassembly retaining flag clear and normal return.

Working power-enabled Boot is preserved privately under
/home/ma3axata/nikel-validation/2026-12-08/step-resume/boot-working-power.img,
SHA256 3f39acd975142edcc94fc028ffb039cb0f3abb72ab1cbe18fb114a55e28de057.
A fresh partition backup/readback is required before flashing the candidate.
Runtime checks were completed afterward; see the results below.

## Boot packaging

BoardConfig now selects prebuilt/kernel-stock-step-resume by default; original
kernel-stock and the previous source-built kernel remain available. The Boot
verifier uses the new default and accepts --kernel for historical backups.
Normal make -j6 bootimage with all working ALPS flags including power succeeded
in 40 seconds. Its output equals the installed candidate byte-for-byte:
SHA256 eb7ed0989298c4e7b1d9ee4bcd1b15d8f6dcdffa88b1b4f2669ff84e90701a72,
9854976 bytes. Ramdisk matches the previous working power Boot exactly.
Fresh 16 MiB Boot partition backup matched the known working Boot before write;
installed partition was read back and candidate bytes matched. System and Data
were not flashed or wiped. Android boot completed with SELinux Enforcing,
power flag=1, balanced Performance/Default. All six configured sensor types
produced events before standby; accel/gyro ~50 Hz, mag/orientation ~25 Hz,
no backwards/future timestamps. ALS was stationary at 0 lux in this test;
this is not a new functional lighting/proximity test.

## Unplugged deep-sleep validation

User confirmed normal wake/unlock after unplugged standby. Before the test:
elapsedRealtime=112108 ms, uptime=112108 ms, suspend success/fail/resume-failure=0.
After: elapsedRealtime=302500 ms, uptime=163335 ms. The difference increased by
139165 ms (~139 seconds of kernel suspend). success=2, fail=0 and every failed_*
counter, including failed_resume, stayed 0; last_failed_dev remained empty.
The saved kernel buffer contains two suspend entry/exit pairs and step_c_suspend,
with no old dummy-address I2C/chip-ID/init/resume error. Captured logcat has no
FATAL EXCEPTION, ANR or fatal signal. These observations cover this test only.

system_server remained PID 819 across standby. Android remained booted with
SELinux Enforcing, ro.nikel.power_hal=1, balanced Performance/Default and Battery
Saver off. A subsequent 40-second sensor test produced 2005 accel and 2005 gyro
events (~49.94 Hz), 1001 magnetometer and orientation events (~25.02 Hz), with
no backwards/future timestamps. ALS/proximity emitted their current values;
ALS remained 0 lux, so illumination response was not retested. No regression in
the four motion/compass event streams was observed. This is not a pedometer
counting test or a long-term power/drain measurement.

Temporary diagnostic APK and clock JAR were removed. Private raw evidence and
Boot backups are under the step-resume artifact directory above. Rollback is to
restore boot-before.raw.img (fresh complete partition backup) or the known
boot-working-power.img to Boot through TWRP, without wiping Data; this retains
the previous power HAL ramdisk. Source rollback can override
TARGET_PREBUILT_KERNEL=device/xiaomi/nikel/prebuilt/kernel-stock and rebuild Boot.
No System/Data flash, full ZIP build or GitHub push was performed for this fix.
