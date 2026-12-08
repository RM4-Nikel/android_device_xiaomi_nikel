# GPS HAL CM13 candidate — 2026-12-08

## Result and provenance

A separate gps.nikel_candidate.so was built for ARM32 and ARM64. It adapts the
pinned newer MTK reference to CM13 hardware/gps.h and the legacy Nikel protocol;
it is not the incompatible gps_mtk_aosp.c from local ALPS. Upstream notices and
pristine import hashes are retained under gps/hal/. The original verbose dump
source is retained as reference but excluded from the explicit build source list.
No Android 7 platform headers, callback casts, firmware, mnld or libmnl replacement
is needed by this candidate.

Commits: 9bf3072 (reference/protocol evidence), 3a0eff1 (checked wire protocol),
ae91b57 (CM13 callbacks/lifecycle), 371fe40 (contract/lifecycle/transport tests).

## Stock protocol evidence

The already working phone-backup HALs and the matching vendor daemon were
examined offline. Their hashes and 22 outbound version/command pairs are recorded
in gps/hal/stock-protocol.json. Version is 1; controls 101–108 cover GPS, 201–204
AGPS data, 301–303 server/cell/identity, 401–402 NI, 501–502 network and 601–602
legacy measurement/navigation. Commands use explicit little-endian fields.
The actual socket names are abstract mtk_hal2mnl / mtk_mnl2hal. Stock passes a
full 110-byte sockaddr_un: trailing zero bytes are significant for Linux abstract
names, so trimming the address would break communication.

Stock callback copies/field loads establish 56-byte location, 5124-byte satellite
payload (count + 256 records of 20 bytes: int PRN, SNR/elevation/azimuth floats,
three byte flags), 240-byte legacy measurements and 7752-byte measurement list.
The ARM32 callback copy uses a 16-byte register prefix and tail sizes 5108/7736,
consistent with the total SV/measurement sizes. Static ABI assertions pass in
both target builds. Wire measurement count is explicitly 32 bits plus the shared
alignment slot; it is not treated as a host size_t. Navigation payloads of 52
(ARM32) and 56 (ARM64) bytes are decoded with explicit length/data offsets.

Only the stock working HAL contract was reverse-checked; no commands were sent
to the real daemon during this task. Full daemon/hardware compatibility remains
a runtime check, not a result inferred from matching socket names.

## Adaptation

Bounded per-call codec state replaces unchecked offsets/structure copies. The
decoder checks version, datagram size, exact blob lengths, counts, string NULs,
NMEA lengths and navigation data bounds before dispatching callbacks. Oversized
socket datagrams are rejected rather than silently truncated. Invalid frames do
not invoke framework callbacks. There is no packet-count approximation of time
intervals; set_position_mode forwards the requested interval to stock mnld.

The satellite adapter prioritizes GPS entries when the wire list exceeds CM13's
GPS_MAX_SVS, keeps legacy PRNs for other constellations, removes duplicate/invalid
entries and only shifts the 32-bit GPS masks for PRNs 1–32. Callback output
structures are zero-initialized and their size fields use the actual CM13 types.
Newer Android GNSS measurement/navigation callbacks are neither accessed nor
advertised; the stock legacy measurement/navigation interfaces are retained.
Unsupported geofencing/unknown capabilities are masked out.

Callback tables are copied into HAL-owned storage and worker snapshots are
protected by a mutex. Optional callbacks may be absent or cancelled. Failed
resource initialization closes FDs and permits retry. Start/stop transport errors
propagate to the framework. Cleanup keeps a single reusable worker/socket for
this built-in provider, matching the intended process-lifetime design. Desired
state is synchronized and daemon-reboot replay respects the current intent.
Debug coordinate/NMEA/identity/APN payload logging is disabled; the transport
never formats binary datagrams as C strings on its error path.

## Build and checks

Use the existing Java 8/Python 2 build environment; no packages were installed.
From /home/ma3axata/cm13:

```sh
export LC_ALL=C
export JAVA_HOME=/usr/lib/jvm/java-8-openjdk-amd64
export PATH=/home/ma3axata/nikel-validation/python2-bin:$JAVA_HOME/bin:$PATH
export OUT_DIR=out-nikel-gps-candidate
export NIKEL_BUILD_GPS_CANDIDATE=true
source build/envsetup.sh
lunch lineage_nikel-userdebug
make -j6 gps.nikel_candidate gps.nikel_candidate_32
```

Final build passed in 31 seconds with no GPS source warnings. The candidate flag
only exposes the build target; it is independent of NIKEL_BUILD_ALPS_LIBRARIES.
No PRODUCT_PACKAGES or copy override replaces gps.mt6797. The distinct basename
is not selected by the normal MT6797 HAL loader. The isolated OUT_DIR avoids
contaminating the working ROM output.

Host tests: python3 device/xiaomi/nikel/gps/hal/tests/run.py. They use the actual
CM13 GPS header and mock transport/framework callbacks, not Android 7 structures.
ASan/UBSan runs passed: valid/truncated/malformed legacy frames, 20,000 malformed
short frames, 256-to-CM13 SV conversion including PRN 32 masks, real public HAL
open/init failure retry, owned callbacks, start/stop/re-init, daemon-reboot replay,
measurement/navigation close, full-length abstract socket naming, nonblocking /
close-on-exec FDs and oversized receive rejection. Independent Python golden
vectors passed for all 22 stock outbound headers and payloads. Oversized requests
were not sent. Socket tests run only on the host under unique names.

ELF32 ARM / ELF64 AArch64 and HMI exports passed. Strong undefined symbols were
checked recursively against the existing working out-nikel-alps system library
closure: liblog, libcutils, libhardware, libc++, libdl, libc and libm; none remain
unresolved. Results are recorded in gps/hal/BUILD-RESULTS.json.

| ABI | Bytes | SHA256 |
| --- | --- | --- |
| lib | 34688 | 534c887da4ed237a841a7878592fbf8d792a73af0786453a741d68eba8e37676 |
| lib64 | 39232 | 7fecebd2592815727061c0cbf89934aaad770c635191e98d3537fef9ae6e837b |

Private candidate copies, verification.json, build log and disassembly evidence:
/home/ma3axata/nikel-validation/2026-12-08/gps-hal/candidate/ (libraries in lib/ and
lib64/). The original phone HAL backups remain in the parent gps-hal directory;
the vendor copies still match them byte-for-byte. Build products also remain in
out-nikel-gps-candidate/target/product/nikel/system/lib{,64}/hw/.

## Runtime boundary and rollback

No phone installation, ADB mutation, provider restart, aiding-data reset, Boot /
System flash, full ZIP build or GitHub push was performed. The existing stock
GPS provider remains selected. Both ABI backups from the preceding audit were
rechecked against their recorded SHA256 and vendor originals.

This is a compiled candidate with checked ABI/wire fixtures, not a claim of a
new measured GPS fix. A later authorized phone test must check initialization,
start/stop/restart and satellite/fix callbacks with the unchanged stock daemon,
then optional AGPS/NI, measurements and navigation. Actual acquisition/TTFF,
accuracy, window/outdoor tracking, suspend/wake and battery behavior remain
untested for this source candidate. Existing stock boot-time SELinux/permissions
remain the baseline; no new policy grants are justified without runtime evidence.

## Subsequent phone installation

The build-only status above is historical. See the
[runtime report](2026-12-08-gps-hal-runtime.md) for installation, confirmed
start/satellite/stop callbacks with stock mnld and the remaining unconfirmed fix.
