#!/bin/sh
# Assemble only three regular files. No disk image or device access.
set -eu
src=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
root=$(CDPATH= cd -- "$src/../.." && pwd)
fork=${FASM2_DIR:-$root/../fasm2}
host=${FASMG:-$fork/build/fasm2-bootstrap/fasmg-macos-x64}
out=$root/build/legacy
mkdir -p "$out"
assemble_legacy() {
    INCLUDE="$fork/include" "$host" -e100 "-iInclude 'fasm2.inc'" "$src/$1.asm" "$out/$2"
}
assemble_legacy boot_f32 BOOT_F32
assemble_legacy mtld_f32 MTLD_F32
assemble_legacy mtldr MTLDR
