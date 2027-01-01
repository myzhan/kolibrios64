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
#   K64_APP_JOBS=4 parallel fasm2 processes for independent desktop programs (1..16)
#   K64_SMOKE_TEST=1 enables the host-driven kernel boot diagnostics
#   K64_GOP_4K=1 tries 3840x2160 first if firmware supplies no EDID timing
#   K64_USB_DIAG=1 keeps USB diagnostics visible on the desktop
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
        case "$src" in
                user/*.asm) set -- "$@" "-iInclude '$root/user/common/check-layout.inc'" ;;
        esac
        if [ "${K64_SMOKE_TEST:-0}" = 1 ]; then
                case "$src" in
                        kernel/kernel64.asm|kernel/boot/bootx64.asm)
                                set -- "$@" "-iK64_SMOKE_TEST = 1" ;;
                esac
        fi
        if [ "$src" = kernel/boot/bootx64.asm ] && [ "${K64_GOP_4K:-0}" = 1 ]; then
                set -- "$@" "-iK64_GOP_4K = 1"
        fi
        if [ "$src" = kernel/kernel64.asm ]; then
                if [ "${K64_USB_DIAG:-0}" = 1 ]; then
                        set -- "$@" "-iK64_USB_DIAG = 1"
                fi
        fi
        echo "build_fasm2.sh: $src -> $out"
        INCLUDE="$fasm2_dir/include" "$host" -e100 \
                "$@" "$root/$src" "$out"
}

# Desktop applications have separate output directories. Common inputs
# (including the FASM engine) must be complete before starting workers.
app_jobs=${K64_APP_JOBS:-4}
case "$app_jobs" in
        [1-9]|1[0-6]) ;;
        *) echo 'K64_APP_JOBS must be between 1 and 16' >&2; exit 2 ;;
esac
app_pids=
wait_for_apps() {
        failed=0
        for worker in $app_pids; do
                wait "$worker" || failed=1
        done
        app_pids=
        [ "$failed" -eq 0 ]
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
        FASMG="$host" FASM2_DIR="$fasm2_dir" "$root/boot/legacy/build.sh"
        assemble user/chip8/player.asm "$root/build/user-chip8/player.bin"
        mkdir -p "$root/build/user-files"
        assemble user/files/files.asm "$root/build/user-files/files.bin"
        mkdir -p "$root/build/user-calendar" "$root/build/user-cpu" "$root/build/user-cpuspeed"
        assemble user/calendar/calendar.asm "$root/build/user-calendar/calendar.bin"
        assemble user/cpu/cpu.asm "$root/build/user-cpu/cpu.bin"
        assemble user/cpuspeed/cpuspeed.asm "$root/build/user-cpuspeed/cpuspeed.bin"
        mkdir -p "$root/build/user-fastcall"
        assemble user/fastcall/fastcall.asm "$root/build/user-fastcall/fastcall.bin"
        mkdir -p "$root/build/user-spedump"
        assemble user/spedump/spedump.asm "$root/build/user-spedump/spedump.bin"
        mkdir -p "$root/build/user-run" "$root/build/user-runod" "$root/build/user-tinypad"
        assemble user/run/run.asm "$root/build/user-run/run.bin"
        assemble user/runod/runod.asm "$root/build/user-runod/runod.bin"
        assemble user/tinypad/tinypad.asm "$root/build/user-tinypad/tinypad.bin"
        mkdir -p "$root/build/user-terminal" "$root/build/user-shell"
        assemble user/terminal/terminal.asm "$root/build/user-terminal/term.bin"
        assemble user/shell/shell.asm "$root/build/user-shell/shell.bin"
        mkdir -p "$root/build/user-timer" "$root/build/user-h2d2b"
        assemble user/timer/timer.asm "$root/build/user-timer/timer.bin"
        assemble user/timer/uptime.asm "$root/build/user-timer/uptime.bin"
        assemble user/h2d2b/h2d2b.asm "$root/build/user-h2d2b/h2d2b.bin"
        python3 "$root/tools/gen-fasm.py" "$fasm2_dir" "$root/build/user-fasm/engine.inc"
        mkdir -p "$root/build/user-tinygl"
        assemble user/tinygl/module.asm "$root/build/user-tinygl/tinygl.k64"
        mkdir -p "$root/build/user-bcc_examples"
        for client in window template boxlib_1 tinygl_1 libimg_1 rasterworks file_open open_dlg color_dlg; do
            assemble "user/bcc_examples/$client.asm" "$root/build/user-bcc_examples/$client.bin"
        done
        mkdir -p "$root/build/user-bcc_lib"
        for client in kolibrios_lib bcc_hello binclock menuet_clock; do
            assemble "user/bcc_lib/$client.asm" "$root/build/user-bcc_lib/$client.bin"
        done
        mkdir -p "$root/build/user-pixlib" "$root/build/user-truetype" "$root/build/user-ufmod"
        assemble user/pixlib/library.asm "$root/build/user-pixlib/pixlib.k64"
        for n in 1 2 3; do
            assemble "user/pixlib/demo$n.asm" "$root/build/user-pixlib/demo$n.bin"
        done
        assemble user/truetype/library.asm "$root/build/user-truetype/truetype.k64"
        assemble user/truetype/ttfview.asm "$root/build/user-truetype/ttfview.bin"
        assemble user/ufmod/library.asm "$root/build/user-ufmod/ufmod.k64"
        assemble user/ufmod/ufmod.asm "$root/build/user-ufmod/ufmod.bin"
        assemble user/ufmod/ufmini.asm "$root/build/user-ufmod/ufmini.bin"
        mkdir -p "$root/build/user-buf2d" "$root/build/user-nnp"
        assemble user/buf2d/library.asm "$root/build/user-buf2d/buf2d.k64"
        assemble user/buf2d/buf2d.asm "$root/build/user-buf2d/buf2d.bin"
        assemble user/nnp/library.asm "$root/build/user-nnp/nnp.k64"
        assemble user/nnp/nnp_points.asm "$root/build/user-nnp/nnp_points.bin"
        mkdir -p "$root/build/user-fontslib" "$root/build/user-exif" "$root/build/user-minimp3"
        mkdir -p "$root/build/user-libgui"
        assemble user/libgui/library.asm "$root/build/user-libgui/libgui.k64"
        assemble user/libgui/demo.asm "$root/build/user-libgui/demo.bin"
        mkdir -p "$root/build/user-libcrash"
        assemble user/libcrash/library.asm "$root/build/user-libcrash/libcrash.k64"
        assemble user/fontslib/font_.asm "$root/build/user-fontslib/font01.ksf"
        assemble user/fontslib/library.asm "$root/build/user-fontslib/fonts_lib.k64"
        assemble user/fontslib/font_ex.asm "$root/build/user-fontslib/font_ex.bin"
        assemble user/exif/library.asm "$root/build/user-exif/exif.k64"
        mkdir -p "$root/build/user-libmpg123"
        assemble user/libmpg123/library.asm "$root/build/user-libmpg123/libmpg123.k64"
        assemble user/minimp3/library.asm "$root/build/user-minimp3/minimp3.k64"
        assemble user/minimp3/minimp3.asm "$root/build/user-minimp3/minimp3.bin"
        mkdir -p "$root/build/user-kpm"
        assemble user/kpm/kpm.asm "$root/build/user-kpm/kpm.bin"
        mkdir -p "$root/build/user-stb_vorbis" "$root/build/user-lua" "$root/build/user-udcli"
        assemble user/stb_vorbis/library.asm "$root/build/user-stb_vorbis/stb_vorbis.k64"
        assemble user/stb_vorbis/vorbis.asm "$root/build/user-stb_vorbis/vorbis.bin"
        assemble user/lua/lua.asm "$root/build/user-lua/lua.bin"
        assemble user/lua/luac.asm "$root/build/user-lua/luac.bin"
        assemble user/udcli/udcli.asm "$root/build/user-udcli/udcli.bin"
        mkdir -p "$root/build/user-dr_flac" "$root/build/user-sdkhello"
        assemble user/dr_flac/library.asm "$root/build/user-dr_flac/dr_flac.k64"
        assemble user/dr_flac/flac.asm "$root/build/user-dr_flac/flac.bin"
        assemble user/sdkhello/sdkhello.asm "$root/build/user-sdkhello/sdkhello.bin"
        assemble user/sdkhello/cpphello.asm "$root/build/user-sdkhello/cpphello.bin"
        mkdir -p "$root/build/user-clip"
        for client in clip cliptest test2; do
            assemble "user/clip/$client.asm" "$root/build/user-clip/$client.bin"
        done
        mkdir -p "$root/build/user-clipboard"
        assemble user/clipboard/clip_get.asm "$root/build/user-clipboard/clip_get.bin"
        assemble user/clipboard/clip_put.asm "$root/build/user-clipboard/clip_put.bin"
        mkdir -p "$root/build/user-libunicode"
        assemble user/libunicode/libunicode.asm "$root/build/user-libunicode/unicode.k64"
        mkdir -p "$root/build/user-iconv"
        assemble user/iconv/library.asm "$root/build/user-iconv/iconv.k64"
        assemble user/iconv/iconv.asm "$root/build/user-iconv/iconv.bin"
        mkdir -p "$root/build/user-charset"
        assemble user/charset/library.asm "$root/build/user-charset/charset.k64"
        assemble user/charset/charset.asm "$root/build/user-charset/charset.bin"
        mkdir -p "$root/build/user-base64"
        assemble user/base64/library.asm "$root/build/user-base64/base64.k64"
        assemble user/base64/base64.asm "$root/build/user-base64/base64.bin"
        mkdir -p "$root/build/user-qs"
        assemble user/qs/library.asm "$root/build/user-qs/qs.k64"
        assemble user/qs/qs.asm "$root/build/user-qs/qs.bin"
        mkdir -p "$root/build/user-sortdir"
        assemble user/sortdir/library.asm "$root/build/user-sortdir/sort.k64"
        assemble user/sortdir/sortdir.asm "$root/build/user-sortdir/sortdir.bin"
        mkdir -p "$root/build/user-piton"
        assemble user/piton/piton.asm "$root/build/user-piton/piton.bin"
        mkdir -p "$root/build/user-libunicode"
        assemble user/libunicode/unicode.asm "$root/build/user-libunicode/unicode.bin"
        mkdir -p "$root/build/user-eliza"
        assemble user/eliza/eliza.asm "$root/build/user-eliza/eliza.bin"
        mkdir -p "$root/build/user-utils"
        assemble user/utils/library.asm "$root/build/user-utils/utils.k64"
        assemble user/utils/utils.asm "$root/build/user-utils/utils.bin"
        mkdir -p "$root/build/user-vectors"
        assemble user/vectors/library.asm "$root/build/user-vectors/vectors.k64"
        assemble user/vectors/vectors.asm "$root/build/user-vectors/vectors.bin"
        mkdir -p "$root/build/user-libgfx" "$root/build/user-bgitest"
        assemble user/libgfx/libgfx.asm "$root/build/user-libgfx/libgfx.k64"
        assemble user/bgitest/bgitest.asm "$root/build/user-bgitest/bgitest.bin"
        mkdir -p "$root/build/user-rasterworks"
        assemble user/rasterworks/library.asm "$root/build/user-rasterworks/rasterworks.k64"
        assemble user/rasterworks/rasterworks.asm "$root/build/user-rasterworks/rasterworks.bin"
        mkdir -p "$root/build/user-proc-lib"
        assemble user/proc_lib/library.asm "$root/build/user-proc-lib/proc_lib.k64"
        assemble user/proc_lib/dialog.asm "$root/build/user-proc-lib/dialog.bin"
        mkdir -p "$root/build/user-dll"
        assemble user/dll/dll.asm "$root/build/user-dll/dll.k64"
        assemble user/dll/dllinfo.asm "$root/build/user-dll/dllinfo.bin"
        mkdir -p "$root/build/user-network"
        assemble user/network/network.asm "$root/build/user-network/network.k64"
        assemble user/network/lookup.asm "$root/build/user-network/lookup.bin"
        mkdir -p "$root/build/user-cnv-bmp"
        assemble user/cnv_bmp/cnv_bmp.asm "$root/build/user-cnv-bmp/cnv_bmp.k64"
        assemble user/cnv_bmp/bmp2raw.asm "$root/build/user-cnv-bmp/bmp2raw.bin"
        mkdir -p "$root/build/user-cnv-jpeg"
        assemble user/cnv_jpeg/cnv_jpeg.asm "$root/build/user-cnv-jpeg/cnv_jpeg.k64"
        assemble user/cnv_jpeg/jpeg2raw.asm "$root/build/user-cnv-jpeg/jpeg2raw.bin"
        mkdir -p "$root/build/user-cnv-gif"
        assemble user/cnv_gif/cnv_gif.asm "$root/build/user-cnv-gif/cnv_gif.k64"
        assemble user/cnv_gif/gif2raw.asm "$root/build/user-cnv-gif/gif2raw.bin"
        mkdir -p "$root/build/user-rotate"
        assemble user/rotate/rotate.asm "$root/build/user-rotate/rotate.k64"
        assemble user/rotate/rawrot.asm "$root/build/user-rotate/rawrot.bin"
        mkdir -p "$root/build/user-cnv-png"
        assemble user/cnv_png/cnv_png.asm "$root/build/user-cnv-png/cnv_png.k64"
        assemble user/cnv_png/png2raw.asm "$root/build/user-cnv-png/png2raw.bin"
        mkdir -p "$root/build/user-gblib"
        assemble user/gblib/library.asm "$root/build/user-gblib/gblib.k64"
        assemble user/gblib/gblib.asm "$root/build/user-gblib/gblib.bin"
        mkdir -p "$root/build/user-msgbox"
        assemble user/msgbox/library.asm "$root/build/user-msgbox/msgbox.k64"
        assemble user/msgbox/use_mb.asm "$root/build/user-msgbox/use_mb.bin"
        mkdir -p "$root/build/user-inputbox"
        assemble user/inputbox/library.asm "$root/build/user-inputbox/inputbox.k64"
        assemble user/inputbox/inputbox.asm "$root/build/user-inputbox/inputbox.bin"
        mkdir -p "$root/build/user-sysxtree"
        assemble user/sysxtree/sysxtree.asm "$root/build/user-sysxtree/sysxtree.bin"
        mkdir -p "$root/build/user-libs-v2"
        assemble user/libs-v2/array.asm "$root/build/user-libs-v2/array.k64"
        assemble user/libs-v2/library.asm "$root/build/user-libs-v2/library.k64"
        assemble user/libs-v2/uniq.asm "$root/build/user-libs-v2/uniq.bin"
        assemble user/libs-v2/fs.asm "$root/build/user-libs-v2/fs.k64"
        assemble user/libs-v2/du.asm "$root/build/user-libs-v2/du.bin"
        mkdir -p "$root/build/user-libio"
        assemble user/libio/library.asm "$root/build/user-libio/libio.k64"
        assemble user/libio/fileio.asm "$root/build/user-libio/fileio.bin"
        mkdir -p "$root/build/user-boxlib"
        assemble user/boxlib/library.asm "$root/build/user-boxlib/boxlib.k64"
        mkdir -p "$root/build/user-libhttp"
        assemble user/libhttp/library.asm "$root/build/user-libhttp/http.k64"
        mkdir -p "$root/build/user-httpdeflate"
        assemble user/httpdeflate/httpdeflate.asm "$root/build/user-httpdeflate/httpdeflate.bin"
        assemble user/httpdeflate/get.asm "$root/build/user-httpdeflate/httpdl.bin"
        mkdir -p "$root/build/user-cnc-control"
        assemble user/cnc_control/cnc_control.asm "$root/build/user-cnc-control/cnc_control.bin"
        mkdir -p "$root/build/user-mcities"
        assemble user/mcities/mcities.asm "$root/build/user-mcities/mcities.bin"
        mkdir -p "$root/build/user-httppost"
        assemble user/httppost/httppost.asm "$root/build/user-httppost/httppost.bin"
        mkdir -p "$root/build/user-libini"
        assemble user/libini/library.asm "$root/build/user-libini/libini.k64"
        assemble user/libini/ini.asm "$root/build/user-libini/ini.bin"
        mkdir -p "$root/build/user-wword"
        assemble user/wword/library.asm "$root/build/user-wword/wword.k64"
        assemble user/wword/doc2txt.asm "$root/build/user-wword/doc2txt.bin"
        mkdir -p "$root/build/user-forward"
        assemble user/forward/forwarded.asm "$root/build/user-forward/forwarded.k64"
        assemble user/forward/forwarder.asm "$root/build/user-forward/forwarder.k64"
        mkdir -p "$root/build/drivers"
        assemble drivers/audio/sound.asm "$root/build/drivers/SOUND.SYS"
        assemble drivers/audio/infinity.asm "$root/build/drivers/INFINITY.SYS"
        assemble drivers/disk/tmpdisk.asm "$root/build/drivers/tmpdisk.sys"
        assemble drivers/sensors/k10temp.asm "$root/build/drivers/k10temp.sys"
        assemble drivers/examples/asm_drv.asm "$root/build/drivers/asm_drv.sys"
        assemble drivers/examples/test_drv.asm "$root/build/drivers/test_drv.sys"
        assemble drivers/examples/c_drv.asm "$root/build/drivers/c_drv.dll"
        pending=0
        for app in conget testcon2 ir forward template cmm_template cmm_notify cmm_pigex cmm_timers cmm_array cmm_collections cmm_window cmm_menu cmm_console cmm_math brainfuck armdemo allocdemo lisp liza kernprobe cmm_rgb cmm_info imgedit quark lmenu loggroups rtdata loaddrv drv_test reclevel cobj services socketdbg backy obj2def clink epep avra ar objcopy strip setup fontconv fht4a kobra launch ft232cc aclock bcdclk scancode keyascii keybi numcalc clipview magnify scrshoot easyshot zkey calcplus calc heed diff search ping netstat tcpserv udpserv pppoe whois tracert nslookup console15 hunter sstartrek whowtbam kox sq_game bnc pyexample min goexample tftpc netcfg charsets fspeed latency genfiles pcidev acpinfo acpi_install nextinst osupdate syspanel sysmon gmon ha haconfig vmode cropflat barscfg docky taskbar deskcfg cpuid amdtemp open wrap_open refrscrn beep searchap launcher disptest protection hddinfo entropyview passwordgen tinybasic kruler screenruler mousepos mstate mousemul madmouse pipet palitra colrdial fillscr period kiv gifview jpegview exif mv scrv zsea unz minizip miniunz mhc mykey board dbgboard plasma unvwater movback tube tinyfrac newfract qjulia life life2 life3 cslide thread fire fire2 flag kmatrix menu kfar kfm2 eolite synergyc mtdbg koldbg str_double editbox example2 example3 mos3de 3dtcub10 firework trantest transp web zeroline 3dcube2 eyes spiral 3dspiral budhbrot 3dwav flatwav example ipc circle checkbox skin eskin skincfg skinsel appearance bbench mgb apm bi kbd drvinst optionbox luhna crownscr ray free3d04 piano midamp midiplay 15 flood-it gears view3ds mine pong pong3 gomoku clicks sudoku end rdsave rdinfo lights numbers foxhunt mblocks the_bus 2048 rtfread rsquare pipes msquare fb2read graph httpget pasta cedit t_edit te_syntax kol_f_edit meforth tinypy scc 3detx60b free3d keyzxtst format nsinstall mixer rb sb archer mfar sdltest testbitmap tte tinybas dictionary imgview prmk t2fasm docpack reshare kfm fnav dicty tpreload slovarik planet_v weather cmd hello param speech lod dl netsurf webview snake tetris flpybird sw mousecfg dino telnet ircc ftpc ftpd reversi xonix kosilka kpack kpackl c4 animage icon icon_new iconedit imgf fasm appplus donkey notes playnote mp3info ac97snd listplay startmus pixie fplay fliplayer vncc e80 uxn beat volume infinity_mixer lines ataka freecell soko solitare 21days checkers fridge klavisha thashview tinfo 3dsheart textures1 md2view blocks info3ds info3ds_u voxel vox_creator vox_mover vox_tgl paint pic4 copyr copy2 unimg unrtf man2html log_el img_transform cnc_editor spin texobj cubetext scrsaver array0 glu0 glu1 glu2 cubeline marble heliothryx arkanoid invaders lasertank bomber tanks fara rforces kterm dungeons dgen ktcc ob07 cmm_compiler xdpk objconv arcanii almaz megamaze phenix nsider qrtool colorref personal rainbow asciivju sntp zeroconf table tmpdisk virtdisk cd_tray cdp attack arcanoid nupogodi marblematch3 pig findnumbers knight chess jumpbump solitaire lrl use_mb notify; do
                (
                        mkdir -p "$root/build/user-$app" &&
                        assemble "user/$app/$app.asm" "$root/build/user-$app/$app.bin"
                ) &
                app_pids="$app_pids $!"
                pending=$((pending + 1))
                if [ "$pending" -eq "$app_jobs" ]; then
                        wait_for_apps
                        pending=0
                fi
        done
        wait_for_apps
        assemble user/plasma/effect.asm "$root/build/user-plasma/effect.bin"
        assemble user/xdpk/amd64/runtime.asm "$root/build/user-xdpk/startup.dat"
        assemble user/xdpk/amd64/x64.asm "$root/build/user-xdpk/x64.bin"
        mkdir -p "$root/build/user-pe2kos"
        assemble user/pe2kos/pe2kos.asm "$root/build/user-pe2kos/pe2kos.bin"
        mkdir -p "$root/build/user-fp"
        assemble user/fp/exe2kos/start64.asm "$root/build/user-fp/start64.dat"
        assemble user/fp/exe2kos/exe2kos.asm "$root/build/user-fp/exe2kos.bin"
        assemble user/fp/examples/example.asm "$root/build/user-fp/example.bin"
        assemble user/fp/examples/ray.asm "$root/build/user-fp/ray.bin"
        assemble user/xdpk/img/module.asm "$root/build/user-xdpk/libimg.k64"
        assemble user/ar/ranlib.asm "$root/build/user-ar/ranlib.bin"
        python3 -B "$root/user/ktcc/sqlite/build.py" --unpack "$root/build/user-ktcc/sqlite"
        assemble user/ktcc/sqlite/sqlite.asm "$root/build/user-ktcc/sqlite.bin"
        assemble user/ktcc/ktcc.asm "$root/build/user-ktcc/as.bin" "-iAS_FRONTEND = 1"
        assemble user/ktcc/ktcc.asm "$root/build/user-ktcc/ld.bin" "-iLD_FRONTEND = 1"
        assemble user/ktcc/impdef.asm "$root/build/user-ktcc/impdef.bin"
        assemble user/ktcc/libmaker.asm "$root/build/user-ktcc/libmaker.bin"
        assemble user/ktcc/tinycc.asm "$root/build/user-ktcc/tinycc.bin"
        assemble user/ktcc/i386.asm "$root/build/user-ktcc/i386.bin"
        assemble user/ktcc/opjluts.asm "$root/build/user-ktcc/opjluts.bin"
        assemble user/ktcc/fasm/sprintf_test.asm "$root/build/user-ktcc/sprintf_test.o"
        assemble user/ktcc/fasm/crt0.asm "$root/build/user-ktcc/crt0.o"
        assemble user/ktcc/fasm/tiny.asm "$root/build/user-ktcc/tiny.o"
        assemble user/ktcc/fasm/setjmp.asm "$root/build/user-ktcc/setjmp.o"
        for sample in gen_entropy gen_random_ctr_drbg tlsloop ssl_client1; do
                assemble "user/ktcc/mbedtls/$sample.inc" "$root/build/user-ktcc/$sample.bin"
        done
        for lib in gb network sdl shell tcc1 tcc sound box_lib img c m console http mbedtls cryptal z png16 jpeg ogg vorbis vorbisenc vorbisfile openjpeg jbig2dec; do
                assemble "user/ktcc/lib/lib$lib.inc" "$root/build/user-ktcc/lib$lib.a"
        done
        mkdir -p "$root/build/user-hwprobe"
        assemble user/hwprobe/hwprobe.asm "$root/build/user-hwprobe/hwprobe.bin"
        assemble user/tinfo/classic.asm "$root/build/user-tinfo/classic.bin"
        mkdir -p "$root/build/user-codemaster"
        for game in binary hang puzzle; do
                assemble "user/codemaster/$game.asm" "$root/build/user-codemaster/$game.bin"
        done
        assemble user/freecell/classic.asm "$root/build/user-freecell/classic.bin"
        assemble user/graph/tcc.asm "$root/build/user-graph/tcc.bin"
        assemble user/gears/gcc.asm "$root/build/user-gears/gcc.bin"
        assemble user/pipet/classic.asm "$root/build/user-pipet/classic.bin"
        assemble user/dl/dlcmm.asm "$root/build/user-dl/dlcmm.bin"
        assemble user/notify/test_ctrl.asm "$root/build/user-notify/test_ctrl.bin"
        python3 -B "$root/user/kpm/generate.py" --catalog-only "$root/build/user-kpm/packages.xml"
        python3 -B "$root/tools/gen-ktcc-defs.py"
        python3 "$root/tools/build-fat32-image.py" \
                --manifest "$root/user/desktop-manifest.json" \
                --out "$root/build/fs-v1/disk-desktop.img"
        if [ "${K64_NATIVE_TEST:-0}" = 1 ]; then
                mkdir -p "$root/build/native-test"
                assemble tests/stage2-desktop/sample-library.asm "$root/build/native-test/sample.k64"
                assemble tests/stage2-desktop/sample-library-v2.asm "$root/build/native-test/sample2.k64"
                assemble tests/stage2-desktop/sample-library-v2.asm "$root/build/native-test/overlib.k64" "-iLIBRARY_OVERSIZE = 1"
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
