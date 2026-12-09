# Camera source candidates, third group — 2026-12-09

Prepared libcam_hwutils, libcam.hal3a.v3.dng, libeffecthal.base and
libfeatureio.featurefactory for ARM32 and ARM64. Final isolated build passed
in 37 seconds. All eight artifacts retain every stock export; required direct
vendor consumer imports and strong dependency imports resolve. These are static
checks, not approval for installation. 34 inventory module names remain unattempted.

## Changes by commit

- 737e03d: import four candidates, 15 source units, provenance and opt-in recipes.
- 741d55e: select mmp/Profile.h; the generic Profile.h lacked initCommonProfile.
- 277b714: expose MT6797 ISP scenario declarations required by hardware helpers.
- a456fa4: retain 45 required local headers, including platform declarations;
  remove external ALPS include roots and preserve original include spelling.

Original notices and hashes are retained in camera/candidates/import.json;
adapted hashes identify the Profile include change. No sensor tuning source or
B6 default table was imported into a compiled module. Separate candidate SONAMEs
and opt-in build flags keep production selection unchanged. Dependencies use
existing stock implementations, not another unvalidated source candidate.

## Compatibility findings

| Module | Offline result | Remaining gate |
| --- | --- | --- |
| libcam_hwutils | All stock exports retained, one additional DualPDAF method | ARM64 AutoCPTLog hidden destructor instruction signatures differ; inspect full control flow and object layouts |
| libcam.hal3a.v3.dng | Exports and inspected virtual slots match both ABIs | Audit stock ISP/3A/shading NVRAM and LSC structures before connection |
| libeffecthal.base | Exports and inspected virtual slots match both ABIs | Binder parcel/private layouts and runtime effects remain untested |
| libfeatureio.featurefactory | Exports and named virtual slots match both ABIs | Hidden EffectFactory thunk instruction signatures differ on both ABIs; inspect full targets |

The hidden differences include branch displacement bytes. Matching table sizes
and named slots do not prove hidden implementation equivalence. No speculative
stub or ABI change was added to hide them. The checker can also report NULL or
UNRESOLVED table entries; equality there is not proof of callable targets.
Consumer discovery covers direct DT_NEEDED vendor DSOs, not arbitrary dlsym users.

DNG obtains ISP, shading and 3A buffers using NvBufUtil::getBufAndRead. No NVRAM
write path was found in this imported source. This still requires a structure
layout audit: a successful link cannot validate interpretation of B6 calibration.
Stock NVRAM, LSC, metadata providers, tuning and kernel OTP remain selected.

## Reproduction and preservation

Use camera/candidates/build-batch3.sh in the configured CM13 Java8/Python2
build environment. Output stays under out-nikel-exif-candidate, with separately
named .nikel_candidate.so artifacts for both ABIs. Run check-abi.py with the four
module names to reproduce the ELF/consumer/dependency inspection.

[Machine-readable results](2026-12-09-camera-batch3-results.json) include artifact
SHA256, dependencies, exports, consumers and inspected virtual tables. Original
stock copies for all four modules and both ABIs, hashes, build logs and artifacts
are retained privately in workspace camera-research/2026-12-09-camera-batch3/.
All 20 protected vendor baseline hashes and imported source/adaptation hashes
were checked again after the final build. No phone access, installation, full ZIP
build, product selection change or push was performed.
