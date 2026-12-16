#!/bin/bash
set -eu
test "$(sha256sum < "$1" |cut -d' ' -f1)" = 23c3387b3970123de4031350f493c66d263bbecb25a36e8d92b51c2aed842728
for l in lib lib64; do
    mkdir -p raw/$l/{egl,hw}
    while read -r f; do
        debugfs -R "dump /$l/$f raw/$l/$f" "$1"
        test -s raw/$l/$f
    done < <(cat list extra)
done
