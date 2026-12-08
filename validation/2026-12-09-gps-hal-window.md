# Source GPS HAL: position fixes at the window — 2026-12-09

The user reported that the phone had obtained GPS at the window. Both installed
ARM32/ARM64 GPS libraries were independently read and their SHA256 matched the
source candidate recorded in gps/hal/BUILD-RESULTS.json before this test. The
stock mnld remains the existing installed backend; no HAL/Boot replacement or
service restart was made for this validation.

A short first ADB stream was interrupted by USB re-enumeration and is not a
completed test. The completed LocationManager probe wrote its result on the
phone, so a host USB interruption would not discard the output. It used existing
shell permissions and printed no latitude, longitude or NMEA. The final report
and redacted fix samples were pulled before removing the temporary JAR/result
files from /data/local/tmp.

## Completed 60-second capture

- Duration: 60015 ms; 58 fresh GPS location callbacks, roughly 1 Hz.
- All 58 callbacks contained finite coordinates within latitude/longitude bounds.
- Reported horizontal accuracy estimates: 2.4–5.5 m. This is the receiver's
  estimate, not externally measured position error.
- Location age from elapsedRealtime: 1–28 ms, establishing fresh callbacks rather
  than a cached old location.
- Up to 32 satellites exposed through the CM13 API (the legacy list's limit),
  up to 16 marked used; the legacy used mask covers GPS PRNs 1–32.
- Maximum reported SNR: 42.8.

The probe's started=false and firstFix=false mean those particular lifecycle
notifications were not observed during this subscription; they do not negate the
58 fresh position callbacks. The user had already acquired GPS before the
recording. This was not a controlled cold/warm start, so no TTFF is asserted.
Previous source-HAL startup/restart/stop validation is in the preceding report.

Android stayed booted, system_server PID 819 and boot ID were unchanged across
the capture, mnld remained running and global SELinux stayed Enforcing. No GPS
HAL error-tag line was found in the captured native logs. Location provider
setting remained gps; no aiding-data reset, debug/power/property override or
permission grant was introduced. The source candidate remains installed; stock
HAL rollback backups from the installation task remain intact.

Private redacted samples, result.json, state snapshots and raw logs:
/home/ma3axata/nikel-validation/2026-12-09/gps-hal-window/.
Raw native logs can contain receiver NMEA and are not committed. No coordinates
are included in this report. No GitHub push or new full ZIP was performed.

This confirms source HAL -> stock mnld -> CM13 position delivery in a stationary
window test. Outdoor navigation, measured absolute accuracy, controlled TTFF,
long-term tracking, suspend/wake acquisition and AGPS/measurement/navigation
extensions still require their own tests.
