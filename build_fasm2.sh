#!/bin/sh
# Build the 64-bit KolibriOS loader and kernel with fasm2 (fasmg).
#
# The 64-bit sources load the native fasm2 macro headers, see
# kernel/fasm2_compat.inc, so the fasm2 checkout next to this repository is
# required. This script builds the loader, kernel, applications and
# FAT32 images. Booting QEMU is a separate step.
#
# Environment:
#   FASMG      fasm2 host executable, overrides the default location
#   FASM2_DIR  fasm2 checkout (default: <repo>/../fasm2)
#   FASM1      flat assembler 1.x executable used when the host is bootstrapped
#   OUTDIR     output directory (default: <repo>/build/fasm2)
#   K64_SMOKE_TEST=1 enables the host-driven kernel boot diagnostics
#   K64_USB_DIAG=1 keeps a USB diagnostics row visible on the desktop
#
# All three may be given as a relative path. They are made absolute against
# the directory this script was started from before any other path is used,
# because tools/bootstrap-macos.sh changes into the fasm2 source tree and a
# relative FASM2_DIR, FASM1 or OUTDIR would silently point somewhere else
# there.
#
# When no usable host exists at <fasm2>/build/fasm2-bootstrap/fasmg-macos-x64,
# the official <fasm2>/tools/bootstrap-macos.sh is called to create one. The
# bootstrap builds into <fasm2>/build/fasm2-bootstrap, never into OUTDIR, so the
# kernel build tree receives the artifacts below.
#
# Artifacts:
#   $OUTDIR/BOOTX64.EFI   PE32+ EFI application, machine 0x8664, subsystem 10
#   $OUTDIR/KERNEL64.BIN  flat binary linked at VIRT_KERNEL_BASE
#   $OUTDIR/KolibriOS64.img  desktop boot image for QEMU and Ventoy (x86-64 UEFI)
#   --no-image skips packaging for development. --ventoy remains accepted.

set -eu

usage() {
        printf '%s\n' 'Usage: build_fasm2.sh [--no-image | --ventoy]' \
                'Builds build/fasm2/KolibriOS64.img by default.' \
                'Use --no-image to build intermediate files only.'
}

root=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)

# Print $1 as an absolute path with . and .. folded away.
#
# The path is only touched lexically: nothing is resolved through the file
# system, so a directory that does not exist keeps its name and the error
# messages below stay meaningful instead of turning into a getcwd failure.
normalise() {
        case $1 in
                /*) path=$1 ;;
                *) path=${PWD:-$(pwd -P)}/$1 ;;
        esac
        out=
        rest=$path
        while [ -n "$rest" ]; do
                case $rest in
                        */*) head=${rest%%/*}; rest=${rest#*/} ;;
                        *) head=$rest; rest= ;;
                esac
                case $head in
                        ''|.) ;;
                        ..) out=${out%/*} ;;
                        *) out=$out/$head ;;
                esac
        done
        printf '%s\n' "${out:-/}"
}

# An empty value stays empty, a bare name is left alone so the shell still
# searches PATH for it, and a path is made absolute.
abspath_or_name() {
        case $1 in
                '') ;;
                */*) normalise "$1" ;;
                *) printf '%s\n' "$1" ;;
        esac
}

fasm2_dir=$(normalise "${FASM2_DIR:-$root/../fasm2}")
outdir=$(normalise "${OUTDIR:-$root/build/fasm2}")

package_image=1
ventoy_requested=0
for arg in "$@"; do
        case $arg in
                --ventoy) ventoy_requested=1; package_image=1 ;;
                --no-image) package_image=0 ;;
                -h|--help)
                        usage
                        exit 0
                        ;;
                *)
                        echo "build_fasm2.sh: unknown option: $arg" >&2
                        exit 2
                        ;;
        esac
done

if [ "$ventoy_requested" = 1 ] && [ "$package_image" = 1 ] && [ "${K64_SMOKE_TEST:-0}" = 1 ]; then
        echo "build_fasm2.sh: --ventoy requires a desktop build" >&2
        exit 2
fi

# The macro headers are part of the fasm2 include directory.
if [ ! -f "$fasm2_dir/include/macro/struct.inc" ] || \
   [ ! -f "$fasm2_dir/include/macro/proc64.inc" ]; then
        echo "build_fasm2.sh: $fasm2_dir is not a fasm2 checkout" >&2
        echo "build_fasm2.sh: set FASM2_DIR to the fasm2 repository" >&2
        exit 1
fi

host=$(abspath_or_name "${FASMG:-}")
if [ -z "$host" ]; then
        # The bootstrap installs the host into the fasm2 checkout, so its output
        # directory is spelled out here instead of being inherited: OUTDIR names
        # the kernel artifacts and must not leak into the bootstrap script.
        bootstrap_outdir=$fasm2_dir/build/fasm2-bootstrap
        host=$bootstrap_outdir/fasmg-macos-x64
        if [ ! -x "$host" ]; then
                if [ ! -f "$fasm2_dir/tools/bootstrap-macos.sh" ]; then
                        echo "build_fasm2.sh: no host and no bootstrap script in $fasm2_dir" >&2
                        echo "build_fasm2.sh: set FASMG to a fasm2 host executable" >&2
                        exit 1
                fi
                fasm1=${FASM1:-}
                if [ -z "$fasm1" ]; then
                        if command -v fasm >/dev/null 2>&1; then
                                fasm1=fasm
                        elif [ -x "$root/../.tools/fasm-fixed" ]; then
                                fasm1=$root/../.tools/fasm-fixed
                        fi
                fi
                if [ -z "$fasm1" ]; then
                        echo "build_fasm2.sh: the fasm2 bootstrap needs flat assembler 1.x" >&2
                        echo "build_fasm2.sh: set FASM1 to the executable to use" >&2
                        exit 1
                fi
                # bootstrap-macos.sh changes into <fasm2>/source/macos/x64, so
                # a relative FASM1 would be looked up from the wrong directory
                fasm1=$(abspath_or_name "$fasm1")
                echo "build_fasm2.sh: bootstrapping the fasm2 host with $fasm1"
                FASM1=$fasm1 OUTDIR=$bootstrap_outdir \
                        sh "$fasm2_dir/tools/bootstrap-macos.sh"
        fi
fi

if [ ! -x "$host" ]; then
        echo "build_fasm2.sh: $host is not executable" >&2
        exit 1
fi

# Assemble one source into one artifact, the exit status is propagated.
assemble() {
        src=$1
        out=$2
        shift 2
        set -- "-iInclude 'fasm2.inc'" "$@"
        if [ "${K64_SMOKE_TEST:-0}" = 1 ]; then
                case "$src" in
                        kernel/kernel64.asm|kernel/boot/bootx64.asm)
                                set -- "$@" "-iK64_SMOKE_TEST = 1" ;;
                esac
        fi
        if [ "${K64_USB_DIAG:-0}" = 1 ] && [ "$src" = kernel/kernel64.asm ]; then
                set -- "$@" "-iK64_USB_DIAG = 1"
        fi
        echo "build_fasm2.sh: $src -> $out"
        INCLUDE="$fasm2_dir/include" "$host" -e100 \
                "$@" "$root/$src" "$out"
}

mkdir -p "$outdir"

# FS-v1 M3: prebuild the Ring 3 fsprobe image that kernel/fsys/fsys.inc
# embeds with a file directive; it must exist before the kernel pass.
mkdir -p "$root/build/user-fsprobe"
assemble user/fsprobe/fsprobe.asm "$root/build/user-fsprobe/fsprobe.bin"

# APP-v1 task 115: prebuild the Ring 3 chip8 image. It is no longer
# embedded in the kernel: tools/build-fat32-image.py --manifest puts
# build/user-chip8/chip8.bin onto the app disk image as /PROGRAMS/CHIP8.BIN
# and kernel/app loads it through the fs API at launch time.
mkdir -p "$root/build/user-chip8"
assemble user/chip8/chip8.asm "$root/build/user-chip8/chip8.bin"

# Generate the diagnostic FAT32 disks from the same image builder.
python3 "$root/tools/build-fat32-image.py" --out "$root/build/fs-v1/disk.img"
python3 "$root/tools/build-fat32-image.py" --diagnostic-big --out "$root/build/fs-v1/disk-big.img"
# The builder resolves the manifest host paths against the repo root.
python3 "$root/tools/build-fat32-image.py" \
        --manifest "$root/tests/stage2-app/app-manifest.json" \
        --out "$root/build/fs-v1/disk-app.img"

if [ "${K64_SMOKE_TEST:-0}" != 1 ]; then
        mkdir -p "$root/build/user-files"
        assemble user/files/files.asm "$root/build/user-files/files.bin"
        mkdir -p "$root/build/user-calendar" "$root/build/user-cpu"
        assemble user/calendar/calendar.asm "$root/build/user-calendar/calendar.bin"
        assemble user/cpu/cpu.asm "$root/build/user-cpu/cpu.bin"
        mkdir -p "$root/build/user-run" "$root/build/user-tinypad"
        assemble user/run/run.asm "$root/build/user-run/run.bin"
        assemble user/tinypad/tinypad.asm "$root/build/user-tinypad/tinypad.bin"
        mkdir -p "$root/build/user-terminal" "$root/build/user-shell"
        assemble user/terminal/terminal.asm "$root/build/user-terminal/term.bin"
        assemble user/shell/shell.asm "$root/build/user-shell/shell.bin"
        mkdir -p "$root/build/user-timer" "$root/build/user-h2d2b"
        assemble user/timer/timer.asm "$root/build/user-timer/timer.bin"
        assemble user/h2d2b/h2d2b.asm "$root/build/user-h2d2b/h2d2b.bin"
        python3 "$root/tools/gen-fasm.py" "$fasm2_dir" "$root/build/user-fasm/engine.inc"
        mkdir -p "$root/build/user-libunicode"
        assemble user/libunicode/libunicode.asm "$root/build/user-libunicode/unicode.k64"
        for app in aclock bcdclk scancode keyascii clipview magnify scrshoot easyshot zkey calcplus calc heed diff search ping netstat nslookup tftpc netcfg charsets pcidev syspanel sysmon haconfig vmode barscfg cpuid amdtemp open beep searchap launcher disptest hddinfo entropyview passwordgen tinybasic kruler mousepos mstate mousemul pipet palitra fillscr period kiv scrv zsea unz mykey board dbgboard plasma unvwater movback tube tinyfrac firework trantest web 3dcube2 eyes spiral budhbrot 3dwav example crownscr ray free3d04 piano midamp 15 flood-it gears view3ds mine pong pong3 gomoku clicks sudoku end rdsave lights mblocks 2048 rtfread rsquare pipes msquare fb2read graph httpget cedit docpack reshare kfm dl webview snake tetris flpybird sw mousecfg dino telnet ircc ftpc ftpd reversi xonix kosilka kpack c4 animage iconedit imgf fasm appplus donkey notes playnote mp3info ac97snd pixie fplay fliplayer vncc e80 uxn beat volume lines ataka freecell thashview tinfo cubeline nsider colorref asciivju sntp table tmpdisk virtdisk cd_tray notify; do
                mkdir -p "$root/build/user-$app"
                assemble "user/$app/$app.asm" "$root/build/user-$app/$app.bin"
        done
        python3 "$root/tools/build-fat32-image.py" \
                --manifest "$root/user/desktop-manifest.json" \
                --out "$root/build/fs-v1/disk-desktop.img"
        if [ "${K64_NATIVE_TEST:-0}" = 1 ]; then
                mkdir -p "$root/build/native-test"
                assemble tests/stage2-desktop/sample-library.asm "$root/build/native-test/sample.k64"
                assemble tests/stage2-desktop/sample-library-v2.asm "$root/build/native-test/sample2.k64"
                assemble tests/stage2-desktop/bad-library-v2.asm "$root/build/native-test/badlib.k64"
                for fixture in libroot:0 libleft:1 libright:2 libmiss:3 libcycle:4; do
                        assemble tests/stage2-desktop/library-link-fixture.asm \
                                "$root/build/native-test/${fixture%:*}.k64" "-iLINK_CASE = ${fixture#*:}"
                done
                for fixture in exeimp:0 exemiss:1 exebad:2; do
                        assemble tests/stage2-desktop/executable-link-fixture.asm \
                                "$root/build/native-test/${fixture%:*}.bin" "-iEXEC_LINK_CASE = ${fixture#*:}"
                done
                assemble tests/stage2-desktop/native-probe.asm "$root/build/native-test/probe.bin"
                assemble tests/stage2-desktop/long-path-probe.asm "$root/build/native-test/longpath.bin"
                assemble tests/stage2-desktop/serial-probe.asm "$root/build/native-test/serprobe.bin"
                assemble tests/stage2-desktop/board-probe.asm "$root/build/native-test/logprobe.bin"
                assemble tests/stage2-desktop/tcp-listen-probe.asm "$root/build/native-test/tcpserve.bin"
                assemble tests/stage2-desktop/optical-probe.asm "$root/build/native-test/optprobe.bin"
                python3 "$root/tools/build-fat32-image.py" \
                        --manifest "$root/tests/stage2-desktop/native-manifest.json" \
                        --out "$root/build/native-test/disk.img"
        fi
fi

assemble kernel/boot/bootx64.asm "$outdir/BOOTX64.EFI"
assemble kernel/kernel64.asm "$outdir/KERNEL64.BIN"

for artifact in "$outdir/BOOTX64.EFI" "$outdir/KERNEL64.BIN"; do
        if [ ! -s "$artifact" ]; then
                echo "build_fasm2.sh: $artifact was not produced" >&2
                exit 1
        fi
done

echo "build_fasm2.sh: host     $host"
echo "build_fasm2.sh: BOOTX64.EFI  $(wc -c < "$outdir/BOOTX64.EFI" | tr -d ' ') bytes"
echo "build_fasm2.sh: KERNEL64.BIN $(wc -c < "$outdir/KERNEL64.BIN" | tr -d ' ') bytes"
if [ "$package_image" = 1 ] && [ "${K64_SMOKE_TEST:-0}" != 1 ]; then
        python3 "$root/tools/build-ventoy-image.py" "$outdir" "$root/build/fs-v1/disk-desktop.img"
fi
echo "build_fasm2.sh: done"
