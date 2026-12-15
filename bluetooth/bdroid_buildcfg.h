#ifndef NIKEL_BDROID_BUILDCFG_H
#define NIKEL_BDROID_BUILDCFG_H

#define BTM_DEF_LOCAL_NAME "Xiaomi Redmi Note 4"

// MTK rejects Enhanced Setup Synchronous Connection during HFP calls.
#define BTM_SCO_ENHANCED_SYNC_ENABLED FALSE

// Match the legacy MTK CVSD link parameters (10 ms, power retransmission).
#define BTA_HFP_VERSION HFP_VERSION_1_6

// HFP 1.6 does not advertise HF Indicators or eSCO S4 (HFP 1.7).
#define BTIF_HF_FEATURES (BTA_AG_FEAT_3WAY | BTA_AG_FEAT_ECNR | BTA_AG_FEAT_REJECT | \
                          BTA_AG_FEAT_ECS | BTA_AG_FEAT_EXTERR | BTA_AG_FEAT_VREC | \
                          BTA_AG_FEAT_CODEC | BTA_AG_FEAT_UNAT)

#endif  // NIKEL_BDROID_BUILDCFG_H
