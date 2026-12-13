# Residual HWC metrics: app phase 0 ms rejected

Status: no proven improvement from this experiment. Restored the previously
working SF10/app1 configstore exactly; three framebuffer buffers and native HWC
remain enabled. User clarified that UI already looks smooth and the goal is
better metrics. Data, Boot, kernel and HWC blobs were not modified.

## Preserved working variant

A fresh copy of the actual installed SF10/app1 service was saved before testing:
workspace phone-firstboot/20261213/rollback/configstore-working-phase10.
SHA256: 6b6b9e016bc2ad7e43d941f40ac8c0b1417996289f82d45a9335dc8096395e1b
Root:shell 0755, hal_configstore_default_exec label. Earlier Boot and graphics
library backups are retained. SF6 backup is also retained.

## Isolated candidate and rollback

Device c650495 added VSYNC_EVENT_PHASE_OFFSET_NS := 0, retaining SF10/framebuffer3.
Built configstore, installed via TWRP with exact full-file readback verification.
Candidate SHA256:
873551096063ab31f5599c50d0d7e175adf47e76b656d9692676f60f905c43b9
Runtime confirmed app0/SF10 and three Device-composed layers. Both optional
fence experiments, HWC profiling and the rejected backpressure setting stay off
by default. No related errors found in the collected short log fragment.

Same three-swipe launcher sequence, first global gfxinfo summary:

| Mode | Frames | Janky | Median | p90 | p95 | p99 | Missed Vsync |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Fresh SF10/app1 | 139 | 55 | 13 ms | 19 ms | 21 ms | 28 ms | 0 |
| SF10/app0 first | 141 | 82 | 18 ms | 20 ms | 21 ms | 28 ms | 0 |
| SF10/app0 repeat | 141 | 60 | 13 ms | 23 ms | 26 ms | 28 ms | 0 |
| Restored SF10/app1 | 141 | 82 | 18 ms | 24 ms | 25 ms | 30 ms | 0 |

Frame counts, warm-up and scheduling vary. The candidate did not consistently
improve these metrics, so it was rejected rather than promoted as a fix. Device
e4cf199 reverts c650495. The saved SF10/app1 binary was restored through TWRP,
verified byte-for-byte by readback, retaining owner/mode/label. Runtime confirms
boot_completed=1, app1/SF10, framebuffer3, HWC enabled with Device layers.

## Reported presentation cadence

After restoration, latency stats were cleared and collected over the same swipe
sequence. 127 valid reported present rows, 125 positive intervals: median and
p90 16.409583 ms, max 278.962911 ms. The maximum is not classified as a freeze:
the short sequence includes gesture-command boundaries and no independent trace
was captured to attribute that gap. Do not discard it from the report.

These are HWC1-to-HWC2 adapted fence timestamps, not independent measurements of
physical scanout or input-to-photon latency. They do not prove perfect 60 fps.
Phase changes can alter deadline accounting, so gfxinfo jank alone cannot
establish an equivalent physical improvement. Baseline measurements vary enough
that another unvalidated phase change is not justified by this experiment.

No new full ZIP was built and no commits were pushed. Current working source
retains SF10/app1 and three framebuffer buffers; no data wipe occurred.
