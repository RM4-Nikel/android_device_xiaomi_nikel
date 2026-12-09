#!/sbin/sh
set -e
S=/tmp/nikel-exif-test
[ "$(id -u)" = 0 ]
[ -n "$(getprop ro.twrp.version)" ]
cd "$S"
sha256sum -c stock.sha256
sha256sum -c candidate.sha256
(cd /system && sha256sum -c "$S/stock-system.sha256" && sha256sum -c "$S/protected.sha256")
context() {
 chcon u:object_r:system_file:s0 "$1" >/dev/null 2>&1 || :
 ls -Z "$1" | grep -q u:object_r:system_file:s0
}
rollback() {
 trap - EXIT
 set +e
 for abi in lib lib64; do
  cp "$S/stock/$abi/libcam.exif.so" "/system/$abi/libcam.exif.so"
  chown 0:0 "/system/$abi/libcam.exif.so"
  chmod 0644 "/system/$abi/libcam.exif.so"
  context "/system/$abi/libcam.exif.so"
  rm -f "/system/$abi/.libcam.exif.so.nikel-new"
 done
 sync
}
trap rollback EXIT
for abi in lib lib64; do
 dest="/system/$abi/.libcam.exif.so.nikel-new"
 cp "$S/candidate/$abi/libcam.exif.so" "$dest"
 chown 0:0 "$dest"
 chmod 0644 "$dest"
 context "$dest"
 mv "$dest" "/system/$abi/libcam.exif.so"
done
sync
(cd /system && sha256sum -c "$S/installed.sha256" && sha256sum -c "$S/protected.sha256")
trap - EXIT
echo NIKEL_EXIF_INSTALLED_OK
