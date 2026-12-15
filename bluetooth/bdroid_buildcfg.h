#ifndef NIKEL_BDROID_BUILDCFG_H
#define NIKEL_BDROID_BUILDCFG_H

#define BTM_DEF_LOCAL_NAME "Xiaomi Redmi Note 4"

// MTK rejects Enhanced Setup Synchronous Connection during HFP calls.
#define BTM_SCO_ENHANCED_SYNC_ENABLED FALSE

// Match the legacy MTK CVSD link parameters (10 ms, power retransmission).
#define BTA_HFP_VERSION HFP_VERSION_1_6

#endif  // NIKEL_BDROID_BUILDCFG_H
