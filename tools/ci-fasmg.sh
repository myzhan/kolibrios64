#!/usr/bin/env bash
# Bootstrap the pinned Linux fasm2 host once per runner. Its allocator uses
# 32-bit offsets. MAP_32BIT can exhaust the fragmented low mmap window even
# on a machine with many GiB free. Reserve one contiguous, demand-zero ELF
# BSS pool below 2 GiB instead of relying on repeated random mmap attempts.
set -euo pipefail
root=${FASM2_DIR:?}
work=$(mktemp -d "${RUNNER_TEMP:?}/k64-fasmg.XXXXXXXX")
trap 'rm -rf "$work"' EXIT
cp -R "$root/source" "$work/"
src="$work/source/linux/x64/fasmg.asm"
python3 - "$src" <<'PY'
from pathlib import Path
import sys
src = Path(sys.argv[1])
text = src.read_bytes()
old = b'LOCAL_HEAP_SIZE = 1000000h'
if text.count(old) != 1:
    raise SystemExit("Review the local heap definition in the pinned Linux fasm2 host")
src.write_bytes(text.replace(old, b'LOCAL_HEAP_SIZE = 70000000h'))
PY
export INCLUDE="$root/include"
"$root/fasmg.x64" "-iInclude 'fasm2.inc'" "$src" "$work/fasmg"
chmod +x "$work/fasmg"
"$work/fasmg" "-iInclude 'fasm2.inc'" "$src" "$work/rebuilt"
cmp "$work/fasmg" "$work/rebuilt"
mv "$work/fasmg" "$RUNNER_TEMP/k64-fasmg"
echo "FASMG=$RUNNER_TEMP/k64-fasmg" >> "${GITHUB_ENV:?}"
