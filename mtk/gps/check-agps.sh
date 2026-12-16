#!/bin/bash
# Run from the Android 9 source root. No phone or full build required.
set -euo pipefail
gps="$(dirname "$0")"
src=vendor/xiaomi/nikel/proprietary/bin/mtk_agpsd
tmp="$(mktemp -d)"
trap 'rm -f "$tmp/candidate" "$tmp/repatched"; rmdir "$tmp"' EXIT
cc=${CLANG:-prebuilts/clang/host/linux-x86/clang-4691093/bin/clang}
"$cc" -target armv7a-linux-androideabi -fsyntax-only -x c \
    -isystem bionic/libc/include -isystem bionic/libc/kernel/uapi \
    -isystem bionic/libc/kernel/uapi/asm-arm -isystem bionic/libc/kernel/android/uapi \
    -Iexternal/boringssl/src/include - <<'C'
#include <stddef.h>
#include <openssl/bio.h>
#include <openssl/x509_vfy.h>
#define CHECK(t, f, n) _Static_assert(offsetof(t, f) == n, #t "." #f)
CHECK(BIO, init, 4);
CHECK(BIO, ptr, 28);
CHECK(X509_STORE_CTX, untrusted, 8);
CHECK(X509_STORE_CTX, chain, 80);
CHECK(X509_STORE_CTX, error, 96);
CHECK(X509_STORE_CTX, current_cert, 100);
C
python3 "$gps/fix-agps.py" "$src" "$tmp/candidate"
echo "c73d6ba301d1ae0e8173a53a5848c23f6e862eaba94b0112bd7714ff2af7ce62  $tmp/candidate" | sha256sum -c -
if python3 "$gps/fix-agps.py" "$tmp/candidate" "$tmp/repatched" 2>/dev/null; then
    echo 'Generator accepted an already modified daemon' >&2
    exit 1
fi
