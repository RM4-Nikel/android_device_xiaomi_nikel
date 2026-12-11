#pragma once
#ifndef NIKEL_CAMERA_MORPHO_ROUTING
#define NIKEL_CAMERA_MORPHO_ROUTING 0
#endif
namespace nikel_morpho {
// Stock OEM mode, absent from the ALPS enum; do not alias it to VendorShot.
constexpr unsigned kHhtShotMode = 24;
}
#if NIKEL_CAMERA_MORPHO_ROUTING
extern int g_hht_num, g_hht_luma, g_hht_anti_shake;
int isMorphoHHTEnabled(unsigned openId, int antiMotion);
#endif
