set -euo pipefail
a="adb -s ${ANDROID_SERIAL:?}"
test "$($a shell getprop ro.product.device)" = nikel
t=$($a shell mktemp -d /data/local/tmp/nklgpu.XXXXXX|tr -d '\r')
[[ "$t" =~ ^/data/local/tmp/nklgpu\.[a-zA-Z0-9]{6}$ ]]
trap '$a shell "rm -rf $t"' EXIT
for l in lib lib64; do
  $a push stage/$l/. "$t/" >/dev/null
  $a push test/$l/probe test/$l/libhardware.so "$t/" >/dev/null
  $a shell "cd $t && chmod 700 probe && export LD_LIBRARY_PATH=$t:$t/egl; timeout 18 ./probe ./egl/libGLES_mali.so; echo pbuffer=\$?; timeout 18 ./probe ./egl/libGLES_mali.so gralloc; echo gralloc=\$?" |tee test/$l/results
  grep -qx "pbuffer=0" test/$l/results
  grep -qx "gralloc=0" test/$l/results
done
