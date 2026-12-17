# Settings launch on Nikel, 17 December 2026

A black rectangle flashed over the network and battery icons during Settings
launch. Disabling hardware overlays removed it in the control test. Hardware
overlays were restored before installing the targeted workaround.

Patch 0017 carries frameworks/native commit 4a4884f. On the primary display
it requests client composition for the non-secure StatusBar layer while a
scaled Settings window and Launcher are visible together. Both ARM and ARM64
libsurfaceflinger.so files were backed up, installed through TWRP and verified
by readback. Boot and Power HAL were unchanged.

The tester confirmed that the rectangle disappeared when opening Settings
from both the home screen and the app drawer. On another app drawer launch,
10 of 12 SurfaceFlinger samples showed Client and two showed Device for the
1080 x 72 status bar. A separate sample one second later confirmed Device.
SurfaceFlinger and the hardware composer retained their process IDs.
This was a component test on the phone. A full ZIP was not rebuilt.
