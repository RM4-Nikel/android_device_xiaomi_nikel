# Nikel removable storage and Wi-Fi tethering (2026-12-17)

## Storage

The kernel detected the external card and its partition before the fix, but
Android 9 vold had no matching disk source. The ramdisk fstab now matches only
MSDC1 on mmc1 and the mmcblk1 disk. It leaves the internal MSDC0 device alone.

On the test phone TWRP identified a FAT partition. After updating Boot and
restarting Android, sm listed disk 179,128 and public volume 179,129 as mounted.
The vfat mount was read-write, with an sdcardfs view under /storage. No
formatting or file write test was performed. Other filesystems remain untested.

On the 16 GB card, vold reported a successful filesystem check at boot.
A directory listing and a 1 MiB read from an existing file succeeded.
The kernel log showed no card I/O errors during the check. This was a
sample read. Write access and full card integrity were not tested.

## Tethering

The previous hostapd attempted nl80211 setup on wlan0. The gen3 WMT driver
registers ap0 for AP mode. Apply patch 0016 in hardware/interfaces and build
the Wi-Fi service with the device HAL. The vendor manifest declares the
installed hostapd 1.0 service.

The installed framework-res.apk matched the build byte for byte. Android
reported both ap[0-9]+ and wlan[0-9]+ in tetherableWifiRegexs. Keep these
rules. Hermes lineage-16.0 uses wlan0, wlan plus a digit and softap.*.
Sony MT6757 lineage-17.1-teak uses wlan0. Neither covers ap0. SHIFT MT6797
lineage-15.1 enables dual-band support, already present on Nikel.

## Installation

Boot, the Wi-Fi HAL service and vendor manifest were backed up and checked
before installation via TWRP. Readback matched all three new files and Android
completed startup without a data wipe.

## Required components and failure analysis

Install the rebuilt vendor/lib64/libwifi-hal.so together with the service,
manifest and fixed kernel. The first test left the old library on the phone.
It did not enumerate ap0, and wifi_set_country_code dereferenced a missing
handle. The rebuilt HAL enumerates ap0 and rejects missing handles.

With that library and the earlier kernel, enabling tethering caused a reboot.
The persistent kernel log showed down_interruptible via kalIoctl and
mtk_cfg80211_vendor_set_country_code. In gen3, gl_init.c reserves GLUE_INFO_T
in the station wiphy, while gl_p2p.c stores a pointer in the AP wiphy.
Kernel commit 1cd66356 reads the common netdev private field in both shared
handlers (country code and channel list). Both require a netdev. Regulatory
selection remains active.

The user confirmed that the card is visible. Android also mounted it on the
following boot. All four original files were saved and verified by SHA-256.

## Forwarding and retest

After the glue fix, hostapd enabled ap0 and the service stayed alive. Android
then tore down tethering because ip6tables-restore rejected the IPv6 reverse
path filter. Pie netd also requests CT with the FTP helper for IPv4. Kernel
commit 3af3f37e enables IP6_NF_MATCH_RPFILTER and NETFILTER_XT_TARGET_CT.
The standard rules are unchanged.

The final Boot readback matched SHA-256
`ab4b0906bd219a892276d3d36124fedf3cb14952e66eb2d624b5b9d6ccc1309b`
over the image length. On 2.4 GHz, hostapd accepted a client and Android
reported ap0 in TetheredState with lastError 0 and upstream ccmni0. RX and TX
counters advanced without interface errors. The Wi-Fi service PID stayed the
same. No forwarding-rule failure was observed in this run.
The tester confirmed Internet access on the connected client.

## 5 GHz retest

The tester confirmed operation after selecting 5 GHz. Android reported
apBand 1 (AP_BAND_5GHZ), one associated station and TetheredState with
lastError 0 on ap0, using ccmni0. RX and TX increased with zero interface
errors. The driver did not report a channel through iw and the framework
reported frequency -1, so the exact RF channel was not independently verified.
