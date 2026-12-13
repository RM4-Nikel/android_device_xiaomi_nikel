# MTK radio HIDL candidate

Source donor: ibilux/android_device_tree_hermes, revision 3a0248b9a117ad1292f393b89671e972d1e2876e, mtk/ril/libril and include/telephony. The donor retains daniel_hk's original MTK Oreo port provenance. Original notices are preserved.

Nikel uses its own stock mtk-ril and librilmtk backend, plus ALPS MT6797_64 rild-prop-md1 init helper. No Hermes modem firmware or init-helper blob is used. The bridge and daemon have Nikel-specific module names in the system namespace; the shared AOSP RIL source is untouched. The donor's duplicate libnetutils ioctl implementation is not built; validated Nikel libnetutils is used instead.

This is a build candidate. Service/init routing and matching radio ABI require validation before installation. No functioning calls, mobile data, dual SIM or secure features are claimed from compilation alone.
