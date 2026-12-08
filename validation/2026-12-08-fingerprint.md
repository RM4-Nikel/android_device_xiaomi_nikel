# Goodix fingerprint and credential setup — 2026-12-08

## Hardware and settings entry

The tested phone reports ro.boot.fpsensor=gdx (Goodix). goodixfingerprintd and the
stock fingerprintd wrapper run, android.hardware.fingerprint is declared, and
FingerprintService logged a nonzero HAL device ID. Initially no prints existed.
CM13 puts enrollment under Settings -> Lock screen -> Fingerprint, rather than
Security. The initial wrong menu instruction was corrected; no menu code change
was needed. The default Settings sensor-location value 0 already means back.
The FPC hardware variant was not tested.

## Failures and fixes

First credential creation aborted gatekeeperd in gatekeeper.mt6797.so::enroll.
SELinux denied gatekeeperd -> tee unix_stream_socket connectto on the abstract
mcdaemon endpoint. Device commit eb5db52 adds that specific permission. Existing
platform Gatekeeper device permissions suffice; no Gatekeeper permissive rule
was added. The installed Boot retained the stock kernel, passed verify-boot.py
and was byte-checked after the TWRP write.

The failed save also left stale password-quality metadata with no stored
credential. Android reported DEVICE_SECURE=false. Settings tried to confirm the
stale password type, and LockSettingsService dereferenced CredentialHash=null,
crashing Settings with a NullPointerException.

Two separate platform fixes address this state:
- frameworks/base 3a76f0dbd65 rejects non-empty verification when the stored
  credential is absent/empty, returning ERROR instead of dereferencing null.
  The existing empty-credential/no-stored-credential case is unchanged. Existing
  nonempty credentials still use normal Gatekeeper verification.
- packages/apps/Settings 99f5923f2 uses getActivePasswordQuality for confirmation,
  matching fingerprint onboarding and checking actual stored lock state. It
  does not reset password metadata or delete credential files. Existing secure
  credentials still require confirmation.

The device tree carries the patches in commits c1f5d5d and 5d6322c:
frameworks-base-locksettings-missing-credential.patch and
settings-active-credential-confirmation.patch. Both patches were checked by
applying to their base source in a temporary directory, comparing with current
source and checking reverse application. Services/Settings builds passed.
No automated credential-verification suite was run; functional verification
used the actual device with credentials entered by the user.

## Installation and checks

Boot SHA256:
9227d9a058a9aed05f37b235c197087b04f567aae8b02a29bd1397b58c580c12

Updated system files were backed up, installed through TWRP, restored to
root:root 0644 / system_file and compared byte-for-byte with host builds:
- services.jar: 012914a6c112f5e8651191079ba34abed473c3545d2b5edcc9fd657380c44236
- Settings.apk: b77f45a5749f64933c358f1638f80c10aecb5032f4fc256fff8179bba5174088

The user confirmed PIN creation, rejection of one wrong PIN and successful
unlock with the correct PIN. The user then registered a finger and confirmed
fingerprint unlock after turning off the display. Public API status changed to
DEVICE_SECURE=true and dumpsys fingerprint reported count=1. One subsequent
snapshot also showed KEYGUARD_LOCKED=true during the sleep/rejection check,
confirming the lock was active rather than absent.

The working log snapshot contained zero Gatekeeper aborts, zero Gatekeeper TEE
connect denials and zero Settings fatal-exception records. No password, PIN or
biometric template files were read or deleted, and no Data wipe was performed.
Credentials and finger touches were entered by the user only. Debugging used
public secure-state booleans, enrollment counts and service logs.

## Remaining scope

The user then confirmed an unregistered finger was rejected and the enrolled
finger unlocked after the requested 20–30-second display-off period. This is a
manual functional check, not an instrumented deep-suspend or biometric error-rate
measurement.
Enrollment persistence across reboot, first-unlock behavior, additional fingers,
app CryptoObject/keystore authentication and long-term stability remain untested.
The existing fingerprintd userdebug permissive exemption remains; this test does
not establish production SELinux enforcement for the fingerprint stack.

Private captures/backups: /home/ma3axata/nikel-validation/2026-12-08/fingerprint.
Raw phone logs and credential data are not committed. No new full ZIP or push
was performed for these fixes.
