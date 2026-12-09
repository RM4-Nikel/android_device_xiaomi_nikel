#!/sbin/sh
set -e
STAGE=/tmp/nikel-halsensor-test
[ "$(id -u)" = 0 ]
[ -n "$(getprop ro.twrp.version)" ]
cd "$STAGE"
sha256sum -c candidate.sha256
sha256sum -c stock.sha256
(cd /system && sha256sum -c "$STAGE/baseline-system.sha256")
[ ! -e /system/lib/libcam.b6meta.so ]
[ ! -e /system/lib64/libcam.b6meta.so ]
ensure_context() {
  # This TWRP chcon returns failure even when the expected label is present.
  # Accept the resulting label, not the tool's exit status alone.
  chcon u:object_r:system_file:s0 "$1" >/dev/null 2>&1 || :
  ls -Z "$1" | grep -q 'u:object_r:system_file:s0'
}
rollback() {
  trap - EXIT
  set +e
  for abi in lib lib64; do
    cp "$STAGE/stock/$abi/libcam.halsensor.so" "/system/$abi/libcam.halsensor.so"
    chown 0:0 "/system/$abi/libcam.halsensor.so"
    chmod 0644 "/system/$abi/libcam.halsensor.so"
    ensure_context "/system/$abi/libcam.halsensor.so"
    rm -f "/system/$abi/libcam.b6meta.so" "/system/$abi/.libcam.halsensor.so.nikel-new" "/system/$abi/.libcam.b6meta.so.nikel-new"
  done
  sync
}
trap rollback EXIT
for name in libcam.b6meta.so libcam.halsensor.so; do
  for abi in lib lib64; do
    cp "$STAGE/candidate/$abi/$name" "/system/$abi/.$name.nikel-new"
    chown 0:0 "/system/$abi/.$name.nikel-new"
    chmod 0644 "/system/$abi/.$name.nikel-new"
    ensure_context "/system/$abi/.$name.nikel-new"
    mv "/system/$abi/.$name.nikel-new" "/system/$abi/$name"
  done
done
sync
cd /system
sha256sum -c "$STAGE/installed.sha256"
trap - EXIT
printf 'NIKEL_HALSENSOR_INSTALLED_OK\n'
