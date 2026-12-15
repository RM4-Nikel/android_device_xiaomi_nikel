# Jelly rendering on Nikel, 2026-12-15

Tested on Android 9 userdebug with Jelly 9 and WebView 138.0.7204.63. The debug WebView command line applies to other WebView clients too. It does not change HWC, the system renderer, or release builds.

## Measurements

Local 1024 × 960 animated canvas, three pairs of scroll gestures, then Home and HIDDEN trim. Use `python3 tools/check-jelly.py SERIAL` on the unlocked test phone with Jelly stopped. The test needs Pillow and adb. The original baseline used a separate measurement script with the same page and gestures. Sampling windows differ slightly. The callback counter measures JavaScript cadence, not displayed FPS.

| Run | Canvas median / p90, ms | Scroll median / p90, ms | Canvas callbacks in about 6 s | Outcome |
|---|---|---|---|---|
| Previous 1 | 22 / 26 | 13 / 24 | 147 | Survived |
| Previous 2 | 22 / 26 | 19 / 24 | 147 | GPU fault and abort |
| Candidate 1 | 17 / 21 | 17 / 25 | 202 | Motion and trim passed |
| Candidate 2 | 17 / 21 | 17 / 21 | 200 | Motion and trim passed |

A separate repeated-open test passed six settings round trips with HIDDEN, BACKGROUND, MODERATE and COMPLETE trims. PID 16058 survived, pixels changed before and after, and no GPU fault or abort was observed during the run. This does not prove long-term stability. Scrolling did not consistently improve. Android still classified 64–65% of the candidate animation frames as janky.

## Selection and rollback

Zero-copy and disabled GPU composition produced misleadingly low timings with missing pixels. Four raster threads and re-enabled GPU rasterization reproduced GPU faults. Two threads and 1088 × 256 tiles alone faulted once. The tested combination adds Chromium's native fence fallback test switch. The measurements cannot establish which switches the provider honors individually.

The config target built and matched the direct file on the phone. No new ROM or boot image was flashed. The debug flags survive app restarts until the file is removed or replaced. To roll back, restore configs/nikel-webview-command-line from 368ee9b and use that same file on the test phone in place of its manual /data/local/tmp/webview-command-line override. Restart Jelly. Do not overwrite a developer's unrelated override.
