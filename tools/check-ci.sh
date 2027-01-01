#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."

art=build/ci
bin=build/fasm2
mkdir -p "$art"
status=0

part=${K64_CI_PART:-1}
total=${K64_CI_TOTAL:-1}
if ! [[ $part =~ ^[1-9][0-9]*$ && $total =~ ^[1-9][0-9]*$ ]] || (( part > total )); then
    echo "Invalid CI partition $part/$total" >&2
    exit 2
fi
check_index=0
select_check() {
    check_index=$((check_index + 1))
    (( (check_index - 1) % total == part - 1 ))
}

run_check() {
    select_check || return 0
    run_selected "$@"
}

# Keep each check in the same shard. Development runs always select the
# current RAM disk, even if an old release image is present in the tree.
run_payload_check() {
    if [[ ${K64_CI_PACKAGE:-1} == 0 ]]; then
        set -- "$@" --ramdisk "$PWD/build/fs-v1/disk-desktop.img"
    fi
    run_check "$@"
}

run_selected() {
    local name=$1
    shift
    # A stalled guest used to consume the rest of the storage job and
    # prevent its logs from being uploaded. Bound the whole process group,
    # retain the failing status and keep running the remaining checks.
    if [[ ${GITHUB_ACTIONS:-} == true && ${SUITE:-} == qemu-storage ]]; then
        printf 'RUN %s\n' "$name"
        set -- timeout --verbose --kill-after=30s 8m "$@"
    fi
    if PYTHONUNBUFFERED=1 K64_TEST_FAILURE_DIR="$PWD/$art/failures/$name" "$@" >"$art/$name.log" 2>&1; then
        printf 'PASS %s\n' "$name"
    else
        printf 'FAIL %s\n' "$name" >&2
        tail -n 50 "$art/$name.log" >&2
        status=1
    fi
}

wait_host_slot() {
    local index
    while :; do
        for index in "${!pending[@]}"; do
            if ! kill -0 "${pending[index]}" 2>/dev/null; then
                wait "${pending[index]}" || status=1
                unset 'pending[index]'
                return
            fi
        done
        sleep 0.1
    done
}

run_qemu_desktop() {
    run_payload_check desktop python3 tests/stage2-desktop/check-packaged-desktop.py "$art/desktop" --bin-dir "$bin" --resize
    run_check tanks-rforces-fara python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 tanks rforces fara arcanii
    run_check almaz-levels python3 tests/stage2-desktop/check-almaz.py --bin-dir "$bin"
    run_check almaz-megamaze-phenix python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 almaz megamaze phenix dungeons dgen
    run_check lasertank-bomber python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 lasertank bomber
    run_check arkanoid-invaders python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 arkanoid invaders
    run_check notify python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 notify thashview marble heliothryx event-apps
    run_check h2d2b python3 tests/stage2-desktop/check-h2d2b.py --bin-dir "$bin"
    run_check colorref python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 1 colorref
    run_check asciivju python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 1 asciivju
    run_check fb2reader python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 fb2read fb2-config
    run_check graphics python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 iconedit imgf img-transform log-el unrtf man2html mgb copyr files-batch unimg animage kiv-png kiv-jpeg zsea reshare scrv newfract qjulia life life2 life3 cslide transp latency 3dspiral
    run_check fridge-klavisha python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 fridge klavisha
    run_check freecell-soko python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 freecell soko solitare codemaster 21days checkers
    run_check gears-graph python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 gears graph
    run_check gears-4k python3 -B tests/stage2-desktop/check-gears-4k.py --bin-dir "$bin"
    run_check flatwav python3 tests/stage2-desktop/check-flatwav.py --bin-dir "$bin"
    run_check fire python3 tests/stage2-desktop/check-fire.py --bin-dir "$bin"
    run_check flag python3 tests/stage2-desktop/check-flag.py --bin-dir "$bin"
    run_check kmatrix python3 tests/stage2-desktop/check-kmatrix.py --bin-dir "$bin"
    run_check skincfg python3 tests/stage2-desktop/check-skincfg.py --bin-dir "$bin"
    run_check skin-dialogs python3 tests/stage2-desktop/check-skin-dialogs.py --bin-dir "$bin"
    run_check skinsel python3 tests/stage2-desktop/check-skinsel.py --bin-dir "$bin"
    run_check packed-skin python3 tests/stage2-desktop/check-packed-skin.py --bin-dir "$bin"
    run_check eskin python3 tests/stage2-desktop/check-eskin.py --bin-dir "$bin"
    run_check mos3de python3 tests/stage2-desktop/check-mos3de.py --bin-dir "$bin"
    run_check cubetext python3 tests/stage2-desktop/check-cubetext.py --bin-dir "$bin"
    run_check appearance python3 tests/stage2-desktop/check-appearance.py --bin-dir "$bin"
    run_check bbench python3 tests/stage2-desktop/check-bbench.py --bin-dir "$bin"
    run_check drvinst python3 tests/stage2-desktop/check-drvinst.py --bin-dir "$bin"
    run_check kiv-wallpaper python3 tests/stage2-desktop/check-kiv-wallpaper.py --bin-dir "$bin"
    run_check gifview python3 tests/stage2-desktop/check-gifview.py --bin-dir "$bin"
    run_check jpegview python3 tests/stage2-desktop/check-jpegview.py --bin-dir "$bin"
    run_check widgets python3 tests/stage2-desktop/check-widgets.py --bin-dir "$bin"
    run_check circle python3 tests/stage2-desktop/check-circle.py --bin-dir "$bin"
    run_check xcf python3 tests/stage2-desktop/check-xcf.py --bin-dir "$bin"
    run_check zsea-bmp python3 tests/stage2-desktop/check-zsea-bmp.py --bin-dir "$bin"
    run_check eolite-ui python3 tests/stage2-desktop/check-eolite.py --bin-dir "$bin"
    run_check kfm2 python3 tests/stage2-desktop/check-kfm2.py --bin-dir "$bin"
    run_check kfar-zip-ui python3 tests/stage2-desktop/check-kfar-zip-ui.py --bin-dir "$bin"
    run_check meview python3 tests/stage2-desktop/check-mv.py --bin-dir "$bin"
    run_check slovarik python3 tests/stage2-desktop/check-slovarik.py --bin-dir "$bin"
    run_check planet-v python3 tests/stage2-desktop/check-planet-v.py --bin-dir "$bin"
    run_check exif python3 tests/stage2-desktop/check-exif.py --bin-dir "$bin"
    run_check kfar-editor python3 tests/stage2-desktop/check-kfar-editor.py --bin-dir "$bin"
    run_check synergyc python3 tests/stage2-desktop/check-synergyc.py --bin-dir "$bin"
    run_check menu-launch python3 tests/stage2-desktop/check-menu-launch.py --bin-dir "$bin"
    run_check imgview python3 tests/stage2-desktop/check-imgview.py --bin-dir "$bin"
    run_check dictionary python3 tests/stage2-desktop/check-dictionary.py --bin-dir "$bin"
    run_check protection python3 tests/stage2-desktop/check-protection.py --bin-dir "$bin"
    run_check tinybas python3 tests/stage2-desktop/check-tinybas.py --bin-dir "$bin"
    run_check cmm64 python3 tests/stage2-desktop/check-cmm64.py --bin-dir "$bin"
    run_check osupdate-local python3 tests/stage2-desktop/check-osupdate-local.py
    run_check diff python3 tests/stage2-desktop/check-diff.py --bin-dir "$bin"
    run_check notes-clipview python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 notes clipview
    run_check cmm-tools python3 tests/stage2-desktop/check-cmm-tools.py --bin-dir "$bin"
    run_check cmm-source python3 tests/stage2-desktop/check-cmm-source.py --bin-dir "$bin"
    run_check cmm-language python3 tests/stage2-desktop/check-cmm-language.py --bin-dir "$bin"
    run_check imgedit python3 tests/stage2-desktop/check-imgedit.py --bin-dir "$bin"
    run_check liza python3 tests/stage2-desktop/check-liza.py --bin-dir "$bin"
    run_check cmm-experiments-guest python3 tests/stage2-desktop/check-cmm-experiments.py --bin-dir "$bin" --guest
    run_check cmm-experiments python3 tests/stage2-desktop/check-cmm-experiments.py --bin-dir "$bin"
    run_check cmm-games python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 the_bus numbers numbers-ru mblocks clicks mine flood
    run_check appplus-paths python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 appplus-choose appplus-volume
    run_check format python3 tests/stage2-desktop/check-format.py --bin-dir "$bin"
    run_check tinypy python3 tests/stage2-desktop/check-tinypy.py --bin-dir "$bin"
    run_check scc python3 tests/stage2-desktop/check-scc.py --bin-dir "$bin"
    run_check free3d python3 tests/stage2-desktop/check-free3d.py --bin-dir "$bin"
    run_check keyzxtst python3 tests/stage2-desktop/check-keyzxtst.py --bin-dir "$bin"
    run_check 3detx60b python3 tests/stage2-desktop/check-3detx60b.py --bin-dir "$bin"
    run_check te-syntax python3 tests/stage2-desktop/check-te-syntax.py --bin-dir "$bin"
    run_check kol-f-edit python3 tests/stage2-desktop/check-kol-f-edit.py --bin-dir "$bin"
    run_check meforth python3 tests/stage2-desktop/check-meforth.py --bin-dir "$bin"
    run_check t-edit python3 tests/stage2-desktop/check-t-edit.py --bin-dir "$bin"
    run_check tte python3 tests/stage2-desktop/check-tte.py --bin-dir "$bin"
    run_check webview-background python3 tests/stage2-desktop/check-webview-background.py --bin-dir "$bin"
    run_check netsurf-launcher python3 tests/stage2-desktop/check-netsurf-launcher.py --bin-dir "$bin"
    run_check kfm python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 kfm fnav
    run_check template python3 tests/stage2-desktop/check-template.py --bin-dir "$bin"
    run_check mhc python3 tests/stage2-desktop/check-mhc.py --bin-dir "$bin"
    run_check example2 python3 tests/stage2-desktop/check-example2.py --bin-dir "$bin"
    run_check example3 python3 tests/stage2-desktop/check-example3.py --bin-dir "$bin"
    run_check editbox python3 tests/stage2-desktop/check-editbox.py --bin-dir "$bin"
    run_check pasta python3 tests/stage2-desktop/check-pasta.py --bin-dir "$bin"
    run_check unz python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 1 unz
    run_check minizip python3 tests/stage2-desktop/check-minizip.py --bin-dir "$bin"
    run_check screenruler python3 tests/stage2-desktop/check-screenruler.py --bin-dir "$bin"
    run_check screen-tools python3 tests/stage2-desktop/check-screen-tools.py "$art/screen-tools" --bin-dir "$bin" --disk build/fs-v1/disk-desktop.img
    run_check background-read python3 tests/stage2-desktop/check-background-read.py --bin-dir "$bin"
    run_check gmon python3 tests/stage2-desktop/check-gmon.py --bin-dir "$bin"
    run_check heart python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 3dsheart textures1 tinygl glu md2view blocks voxel paint pic4 vox-tgl vox-mover vox-creator cnc-editor info3ds info3ds-user labyrinth
    run_check qrtool python3 tests/stage2-desktop/check-qrtool.py --bin-dir "$bin"
    run_check rainbow python3 tests/stage2-desktop/check-rainbow.py --bin-dir "$bin"
    run_check objconv python3 tests/stage2-desktop/check-objconv.py --bin-dir "$bin"
    run_check objconv-large python3 -B tests/stage2-desktop/check-objconv-large.py --bin-dir "$bin"
    run_check objconv-bigobj python3 -B tests/stage2-desktop/check-objconv-bigobj.py --bin-dir "$bin"
    run_check objconv-extended python3 -B tests/stage2-desktop/check-objconv-extended.py --bin-dir "$bin"
    run_check objconv-archive python3 -B tests/stage2-desktop/check-objconv-archive.py --bin-dir "$bin"
    run_check objconv-imports python3 -B tests/stage2-desktop/check-objconv-imports.py --bin-dir "$bin"
    run_check ktcc python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 ktcc ktcc-streams cmm-compiler cmm-containers cmm-graphics cmm-helpers cmm-pipet
    run_check ar python3 tests/stage2-desktop/check-ar.py --bin-dir "$bin"
    run_check ar-large python3 tests/stage2-desktop/check-ar-large.py --bin-dir "$bin"
    run_check ar-mri python3 tests/stage2-desktop/check-ar-mri.py --bin-dir "$bin"
    run_check ar-coff python3 tests/stage2-desktop/check-ar-coff.py --bin-dir "$bin"
    run_check ar-xindex python3 tests/stage2-desktop/check-ar-xindex.py --bin-dir "$bin"
    run_check ar-bsd python3 tests/stage2-desktop/check-ar-bsd.py --bin-dir "$bin"
    run_check ar-paths python3 tests/stage2-desktop/check-ar-paths.py --bin-dir "$bin"
    run_check ar-thin python3 tests/stage2-desktop/check-ar-thin.py --bin-dir "$bin"
    run_check objcopy python3 tests/stage2-desktop/check-objcopy.py --bin-dir "$bin"
    run_check objcopy-large python3 tests/stage2-desktop/check-objcopy-large.py --bin-dir "$bin"
    run_check objcopy-symbols python3 tests/stage2-desktop/check-objcopy-symbols.py --bin-dir "$bin"
    run_check objcopy-archive python3 tests/stage2-desktop/check-objcopy-archive.py --bin-dir "$bin"
    run_check objcopy-bsd python3 tests/stage2-desktop/check-objcopy-bsd.py --bin-dir "$bin"
    run_check objcopy-sections python3 tests/stage2-desktop/check-objcopy-sections.py --bin-dir "$bin"
    run_check objcopy-xindex python3 tests/stage2-desktop/check-objcopy-xindex.py --bin-dir "$bin"
    run_check objcopy-coff python3 tests/stage2-desktop/check-objcopy-coff.py --bin-dir "$bin"
    run_check objcopy-prefix python3 tests/stage2-desktop/check-objcopy-prefix.py --bin-dir "$bin"
    run_check objcopy-clang python3 tests/stage2-desktop/check-objcopy-clang.py --bin-dir "$bin"
    run_check objcopy-zlib python3 tests/stage2-desktop/check-objcopy-zlib.py --bin-dir "$bin"
    run_check objcopy-group python3 tests/stage2-desktop/check-objcopy-group.py --bin-dir "$bin"
    run_check xdpk python3 tests/stage2-desktop/check-xdpk.py --bin-dir "$bin"
    run_check xdpk-arrays python3 tests/stage2-desktop/check-xdpk-arrays.py --bin-dir "$bin"
    run_check xdpk-pascal python3 tests/stage2-desktop/check-xdpk-pascal.py --bin-dir "$bin"
    run_check xdpk-cross python3 tests/stage2-desktop/check-xdpk-cross.py --bin-dir "$bin"
    run_check xdpk-crt python3 tests/stage2-desktop/check-xdpk-crt.py --bin-dir "$bin"
    run_check xdpk-units python3 tests/stage2-desktop/check-xdpk-units.py --bin-dir "$bin"
    run_check xdpk-gui python3 tests/stage2-desktop/check-xdpk-gui.py --bin-dir "$bin"
    run_check xdpk-methods python3 tests/stage2-desktop/check-xdpk-methods.py --bin-dir "$bin"
    run_check xdpk-dialogs python3 tests/stage2-desktop/check-xdpk-dialogs.py --bin-dir "$bin"
    run_check xdpk-libimg python3 tests/stage2-desktop/check-xdpk-libimg.py --bin-dir "$bin"
    run_check xdpk-tinygl python3 tests/stage2-desktop/check-xdpk-tinygl.py --bin-dir "$bin"
    run_check xdpk-files python3 tests/stage2-desktop/check-xdpk-files.py --bin-dir "$bin"
    run_check xdpk-2026 python3 tests/stage2-desktop/check-xdpk-2026.py --bin-dir "$bin"
    run_check xdpk-native python3 tests/stage2-desktop/check-xdpk-native.py --bin-dir "$bin"
    run_check xdpk-native-abi python3 tests/stage2-desktop/check-xdpk-native-abi.py --bin-dir "$bin"
    run_check xdpk-native-crt python3 tests/stage2-desktop/check-xdpk-native-crt.py --bin-dir "$bin"
    run_check xdpk-native-files python3 tests/stage2-desktop/check-xdpk-files.py --native --bin-dir "$bin"
    run_check xdpk-native-gui python3 tests/stage2-desktop/check-xdpk-gui.py --native --bin-dir "$bin"
    run_check xdpk-native-arrays python3 tests/stage2-desktop/check-xdpk-arrays.py --native --bin-dir "$bin"
    run_check xdpk-native-methods python3 tests/stage2-desktop/check-xdpk-methods.py --native --bin-dir "$bin"
    run_check xdpk-native-units python3 tests/stage2-desktop/check-xdpk-units.py --native --bin-dir "$bin"
    run_check xdpk-native-libimg python3 tests/stage2-desktop/check-xdpk-libimg.py --native --bin-dir "$bin"
    run_check xdpk-native-dialogs python3 tests/stage2-desktop/check-xdpk-dialogs.py --native --bin-dir "$bin"
    run_check xdpk-native-tinygl python3 tests/stage2-desktop/check-xdpk-tinygl.py --native --bin-dir "$bin"
    run_check xdpk-native-2026 python3 tests/stage2-desktop/check-xdpk-2026.py --native --bin-dir "$bin"
    run_check ktcc-sqlite python3 -B tests/stage2-desktop/check-ktcc-sqlite.py --bin-dir "$bin" ${K64_KTCC_REFERENCE:+--require-upstream}
    run_check ktcc-linker python3 tests/stage2-desktop/check-ktcc-linker.py --bin-dir "$bin"
    run_check ktcc-ldscript python3 tests/stage2-desktop/check-ktcc-ldscript.py --bin-dir "$bin"
    run_check ob07 python3 -B tests/stage2-desktop/check-ob07.py --bin-dir "$bin"
    run_check highmem python3 -B tests/stage2-desktop/check-highmem.py --bin-dir "$bin"
    run_check ktcc-crt python3 tests/stage2-desktop/check-ktcc-crt.py --bin-dir "$bin"
    run_check ktcc-cryptal python3 tests/stage2-desktop/check-ktcc-cryptal.py --bin-dir "$bin"
    run_check vmode-dp python3 tests/stage2-desktop/check-vmode-dp.py
    run_check ktcc-archives python3 tests/stage2-desktop/check-ktcc-archives.py --bin-dir "$bin"
    run_check ktcc-libmaker python3 tests/stage2-desktop/check-ktcc-libmaker.py --bin-dir "$bin"
    run_check ktcc-sizes python3 tests/stage2-desktop/check-ktcc-sizes.py --bin-dir "$bin"
    run_check ktcc-sections python3 tests/stage2-desktop/check-ktcc-sections.py --bin-dir "$bin"
    run_check ktcc-groups python3 tests/stage2-desktop/check-ktcc-groups.py --bin-dir "$bin"
    run_check ktcc-tcclib python3 tests/stage2-desktop/check-ktcc-tcclib.py --bin-dir "$bin"
    run_check ktcc-upstream python3 tests/stage2-desktop/check-ktcc-upstream.py --bin-dir "$bin"
    run_check ktcc-tcctest python3 tests/stage2-desktop/check-ktcc-tcctest.py --bin-dir "$bin"
    run_check ktcc-libtcc python3 tests/stage2-desktop/check-ktcc-libtcc.py --bin-dir "$bin"
    run_check ktcc-liboptions python3 tests/stage2-desktop/check-ktcc-liboptions.py --bin-dir "$bin"
    run_check ktcc-sdk-exports python3 tests/stage2-desktop/check-ktcc-sdk-exports.py --bin-dir "$bin"
    run_check ktcc-mbedtls python3 tests/stage2-desktop/check-ktcc-mbedtls.py --bin-dir "$bin"
    run_check fat-stream python3 -B tests/stage2-desktop/check-fat-stream.py --bin-dir "$bin"
    run_check ktcc-segments python3 -B tests/stage2-desktop/check-ktcc-segments.py --bin-dir "$bin"
    run_check image-stack python3 -B tests/stage2-desktop/check-image-stack.py --bin-dir "$bin"
    run_check ktcc-stack python3 -B tests/stage2-desktop/check-ktcc-stack.py --bin-dir "$bin"
    run_check compiler-stacks python3 -B tests/stage2-desktop/check-compiler-stacks.py --bin-dir "$bin"
    run_check ktcc-window python3 -B tests/stage2-desktop/check-ktcc-window.py --bin-dir "$bin"
    run_check ktcc-clipboard python3 -B tests/stage2-desktop/check-ktcc-clipboard.py --bin-dir "$bin"
    run_check ktcc-file python3 -B tests/stage2-desktop/check-ktcc-file.py --bin-dir "$bin"
    run_check ktcc-background python3 -B tests/stage2-desktop/check-ktcc-background.py --bin-dir "$bin"
    run_check ktcc-events python3 -B tests/stage2-desktop/check-ktcc-events.py --bin-dir "$bin"
    run_check ktcc-drawing python3 -B tests/stage2-desktop/check-ktcc-drawing.py --bin-dir "$bin"
    run_check ktcc-keyboard python3 -B tests/stage2-desktop/check-ktcc-keyboard.py --bin-dir "$bin"
    run_check ktcc-mouse python3 -B tests/stage2-desktop/check-ktcc-mouse.py --bin-dir "$bin"
    run_check ktcc-rtc python3 -B tests/stage2-desktop/check-ktcc-rtc.py --bin-dir "$bin"
    run_check ktcc-terminate python3 -B tests/stage2-desktop/check-ktcc-terminate.py --bin-dir "$bin"
    run_check ktcc-power python3 -B tests/stage2-desktop/check-ktcc-power.py --bin-dir "$bin"
    run_check ktcc-access python3 -B tests/stage2-desktop/check-ktcc-access.py --bin-dir "$bin"
    run_check ktcc-drawlimits python3 -B tests/stage2-desktop/check-ktcc-drawlimits.py --bin-dir "$bin"
    run_check ktcc-blitter python3 -B tests/stage2-desktop/check-ktcc-blitter.py --bin-dir "$bin"
    run_check ktcc-dirkey python3 -B tests/stage2-desktop/check-ktcc-dirkey.py --bin-dir "$bin"
    run_check ktcc-sysheaders python3 -B tests/stage2-desktop/check-ktcc-sysheaders.py --bin-dir "$bin"
    run_check ktcc-ramdisk python3 -B tests/stage2-desktop/check-ktcc-ramdisk.py --bin-dir "$bin"
    run_check ktcc-shm python3 -B tests/stage2-desktop/check-ktcc-shm.py --bin-dir "$bin"
    run_check ktcc-memory64 python3 -B tests/stage2-desktop/check-ktcc-memory64.py --bin-dir "$bin"
    run_check ktcc-impdef python3 -B tests/stage2-desktop/check-ktcc-impdef.py --bin-dir "$bin"
    run_check objcopy-patterns python3 -B tests/stage2-desktop/check-objcopy-patterns.py --bin-dir "$bin"
    run_check ktcc-binutils python3 -B tests/stage2-desktop/check-ktcc-binutils.py --bin-dir "$bin"
    run_check ktcc-bootstrap python3 tests/stage2-desktop/check-ktcc-bootstrap.py --bin-dir "$bin"
    run_check obj2def python3 tests/stage2-desktop/check-obj2def.py --bin-dir "$bin"
    run_check clink python3 -B tests/stage2-desktop/check-clink.py --bin-dir "$bin"
    run_check obj2def-objects python3 -B tests/stage2-desktop/check-obj2def-objects.py --bin-dir "$bin"
    run_check obj2def-xindex python3 -B tests/stage2-desktop/check-obj2def-xindex.py --bin-dir "$bin"
    run_check obj2def-bigobj python3 -B tests/stage2-desktop/check-obj2def-bigobj.py --bin-dir "$bin"
    run_check socket-tools python3 tests/stage2-desktop/check-socket-tools.py --bin-dir "$bin"
    run_check launch python3 tests/stage2-desktop/check-launch.py --bin-dir "$bin"
    run_check kobra python3 tests/stage2-desktop/check-kobra.py --bin-dir "$bin"
    run_check fht4a python3 tests/stage2-desktop/check-fht4a.py --bin-dir "$bin"
    run_check cmd python3 tests/stage2-desktop/check-cmd.py --bin-dir "$bin"
    run_check rdinfo python3 tests/stage2-desktop/check-rdinfo.py --bin-dir "$bin"
    run_check weather python3 tests/stage2-desktop/check-weather.py --bin-dir "$bin"
    run_check services-fontconv python3 tests/stage2-desktop/check-services-fontconv.py --bin-dir "$bin"
    run_check keybi-usb python3 tests/stage2-desktop/check-keybi.py --bin-dir "$bin"
    run_check ircc python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 1 ircc
    run_check midamp python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 1 midamp
    run_check tinypad-clipboard python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 3 classic clipboard tinypad utilities calendar-ru personal numcalc copy2
    run_check passwordgen python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 passwordgen passwordgen-no-rng
    run_check tinybasic python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 1 tinybasic
    run_check associations python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 1 associations
    run_check table python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 1 table
    run_check tmpdisk python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 1 tmpdisk
    run_check virtdisk python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 virtdisk virtdisk-iso
    run_check atapi python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 3 atapi-ide atapi-mixed atapi-tray appplus guide dicty
    run_check cd-audio python3 tests/stage2-desktop/check-cd-audio.py --bin-dir "$bin"
    run_check cdp python3 tests/stage2-desktop/check-cdp.py --bin-dir "$bin"
    run_check iconv python3 tests/stage2-desktop/check-iconv.py --bin-dir "$bin"
    run_check base64 python3 tests/stage2-desktop/check-base64.py --bin-dir "$bin"
    run_check qs python3 tests/stage2-desktop/check-qs.py --bin-dir "$bin"
    run_check sortdir python3 tests/stage2-desktop/check-sortdir.py --bin-dir "$bin"
    run_check utils python3 tests/stage2-desktop/check-utils.py --bin-dir "$bin"
    run_check t2fasm python3 tests/stage2-desktop/check-t2fasm.py --bin-dir "$bin"
    run_check prmk python3 tests/stage2-desktop/check-prmk.py --bin-dir "$bin"
    run_check draw-text python3 tests/stage2-desktop/check-draw-text.py --bin-dir "$bin"
    run_check draw-primitives python3 tests/stage2-desktop/check-draw-primitives.py --bin-dir "$bin"
    run_check blitter python3 tests/stage2-desktop/check-blitter.py --bin-dir "$bin"
    run_check put-image python3 tests/stage2-desktop/check-put-image.py --bin-dir "$bin"
    run_check optical-sessions python3 tests/stage2-desktop/check-optical-sessions.py --bin-dir "$bin"
    run_check hda python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 playnote-hda playnote-hda-ich9
    run_check hda-jack python3 tests/stage2-desktop/check-hda-jack.py --bin-dir "$bin"
    run_check sb16 python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 playnote-sb16 playnote-sb16-alt
    run_check es1370 python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" playnote-es1370
    run_check cmi8x38 python3 tests/stage2-desktop/check-cmi8x38.py --bin-dir "$bin"
    run_check sis-ac97 python3 tests/stage2-desktop/check-sis-ac97.py --bin-dir "$bin"
    run_check via-ac97 python3 tests/stage2-desktop/check-via-ac97.py --bin-dir "$bin"
    run_check fm801 python3 tests/stage2-desktop/check-fm801.py --bin-dir "$bin"
    run_check emu10k1x python3 tests/stage2-desktop/check-emu10k1x.py --bin-dir "$bin"
    run_check geode-ac97 python3 tests/stage2-desktop/check-geode-ac97.py --bin-dir "$bin"
    run_check mp3info python3 tests/stage2-desktop/check-mp3info.py "$art/mp3info" --bin-dir "$bin"
    run_check ac97snd python3 tests/stage2-desktop/check-ac97snd.py "$art/ac97snd" --bin-dir "$bin"
    run_check libini python3 tests/stage2-desktop/check-libini.py --bin-dir "$bin"
    run_check fasm-cli python3 -B tests/stage2-desktop/check-fasm-cli.py --bin-dir "$bin"
    run_check fasm-predefines python3 -B tests/stage2-desktop/check-fasm-predefines.py --bin-dir "$bin" ${K64_KTCC_REFERENCE:+--require-upstream}
    run_check fasm-encoding python3 -B tests/stage2-desktop/check-fasm-encoding.py --bin-dir "$bin" ${K64_KTCC_REFERENCE:+--require-upstream}
    run_check kpackl python3 -B tests/stage2-desktop/check-kpackl.py --bin-dir "$bin"
    run_check kernpack python3 -B tests/stage2-desktop/check-kernpack.py --bin-dir "$bin"
    run_check guest-tools python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 fasm kpack
    run_check e80 python3 tests/stage2-desktop/check-e80.py --bin-dir "$bin"
    run_check uxn python3 tests/stage2-desktop/check-uxn.py --bin-dir "$bin"
    run_check doc2txt python3 tests/stage2-desktop/check-doc2txt.py --bin-dir "$bin"
    run_check pixie python3 tests/stage2-desktop/check-pixie.py --bin-dir "$bin"
    run_check fplay python3 tests/stage2-desktop/check-fplay.py --bin-dir "$bin"
    run_check fplay-mov python3 tests/stage2-desktop/check-fplay-mov.py --bin-dir "$bin"
    run_check fplay-avc python3 tests/stage2-desktop/check-fplay-avc.py --bin-dir "$bin"
    run_check fplay-fragments python3 tests/stage2-desktop/check-fplay-fragments.py --bin-dir "$bin"
    run_check fliplayer python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" fliplayer
    run_check open-beep python3 tests/stage2-desktop/check-open-beep.py --bin-dir "$bin"
    run_check cobj-startmus python3 tests/stage2-desktop/check-cobj-startmus.py --bin-dir "$bin"
    run_check setup python3 tests/stage2-desktop/check-setup.py --bin-dir "$bin"
    run_check runod python3 tests/stage2-desktop/check-runod.py --bin-dir "$bin"
    run_check files-nav python3 tests/stage2-desktop/check-files-navigation.py --bin-dir "$bin"
    run_check cpuspeed python3 tests/stage2-desktop/check-cpuspeed.py --bin-dir "$bin"
    run_check pe2kos python3 -B tests/stage2-desktop/check-pe2kos.py --bin-dir "$bin"
    run_check exe2kos python3 tests/stage2-desktop/check-exe2kos.py --bin-dir "$bin"
    run_check fp-examples python3 tests/stage2-desktop/check-fp-examples.py --bin-dir "$bin"
    run_check spedump python3 tests/stage2-desktop/check-spedump.py --bin-dir "$bin"
    run_check spedump-pascal python3 tests/stage2-desktop/check-spedump-pascal.py --bin-dir "$bin"
    run_check search python3 tests/stage2-desktop/check-search.py --bin-dir "$bin"
    run_check searchap python3 tests/stage2-desktop/check-searchap.py --bin-dir "$bin"
    run_check autorun python3 tests/stage2-desktop/check-autorun.py --bin-dir "$bin"
    run_check bus-disconnect python3 tests/stage2-desktop/check-bus-disconnect.py --bin-dir "$bin"
    run_check system-panel python3 tests/stage2-desktop/check-syspanel.py "$art/system-panel" --bin-dir "$bin"
    run_check ipc python3 tests/stage2-desktop/check-ipc.py --bin-dir "$bin"
    run_check libipc python3 tests/stage2-desktop/check-libipc.py --bin-dir "$bin"
    run_check desktop-tools python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 pipet binary-tools easyshot
    run_check classic-pipet python3 tests/stage2-desktop/check-classic-pipet.py --bin-dir "$bin"
    run_check tinfo python3 tests/stage2-desktop/check-tinfo.py --bin-dir "$bin"
    run_check window-control python3 tests/stage2-desktop/check-window-control.py --bin-dir "$bin"
    run_check thread-example python3 tests/stage2-desktop/check-thread.py --bin-dir "$bin"
    run_check clip-examples python3 tests/stage2-desktop/check-clip-examples.py --bin-dir "$bin"
    run_check native-demos python3 tests/stage2-desktop/check-native-demos.py --bin-dir "$bin"
    run_check cursor-load python3 tests/stage2-desktop/check-cursor-load.py --bin-dir "$bin"
    run_check large-window python3 tests/stage2-desktop/check-large-window.py --bin-dir "$bin"
    run_check window-shape python3 tests/stage2-desktop/check-window-shape.py --bin-dir "$bin"
    run_check sysmon python3 tests/stage2-desktop/check-sysmon.py --bin-dir "$bin"
    run_check board python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 1 board
    run_check console-board python3 tests/stage2-desktop/check-dbgboard.py --bin-dir "$bin"
    run_check free python3 tests/stage2-desktop/check-free.py --bin-dir "$bin"
    run_check shell-console python3 -B tests/stage2-desktop/check-console.py --bin-dir "$bin"
    run_check shell-tcc python3 -B tests/stage2-desktop/check-shell-tcc.py --bin-dir "$bin"
    run_check shell-editor python3 -B tests/stage2-desktop/check-shell-editor.py --bin-dir "$bin"
    run_check console-foreground python3 tests/stage2-desktop/check-console-foreground.py --bin-dir "$bin"
    run_check console-text python3 tests/stage2-desktop/check-console-text.py --bin-dir "$bin"
    run_check wrap-open python3 tests/stage2-desktop/check-wrap-open.py --bin-dir "$bin"
    run_check shell-power python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 shell-poweroff shell-reboot
    run_check drv-test python3 tests/stage2-desktop/check-drv-test.py --bin-dir "$bin"
    run_check mutex-one python3 tests/stage2-desktop/check-mutex.py --cpus 1 --bin-dir "$bin"
    run_check mutex-four python3 tests/stage2-desktop/check-mutex.py --cpus 4 --bin-dir "$bin"
    run_check thread-shm-one python3 tests/stage2-desktop/check-thread-shm.py --cpus 1 --bin-dir "$bin"
    run_check thread-shm-four python3 tests/stage2-desktop/check-thread-shm.py --cpus 4 --bin-dir "$bin"
    run_check suspended-one python3 tests/stage2-desktop/check-suspended.py --cpus 1 --bin-dir "$bin"
    run_check suspended-four python3 tests/stage2-desktop/check-suspended.py --cpus 4 --bin-dir "$bin"
    run_check koldbg python3 tests/stage2-desktop/check-koldbg.py --bin-dir "$bin"
    run_check forwarded python3 tests/stage2-desktop/check-forward.py --bin-dir "$bin"
    run_check bdfe python3 tests/stage2-desktop/check-bdfe.py --bin-dir "$bin"
    run_check driver-services python3 tests/stage2-desktop/check-driver-services.py --bin-dir "$bin"
    run_check driver-inventory python3 tests/stage2-desktop/check-driver-inventory.py --bin-dir "$bin"
    run_check hot-angles python3 tests/stage2-desktop/check-hot-angles.py --bin-dir "$bin"
    run_check video-mode python3 tests/stage2-desktop/check-vmode.py --bin-dir "$bin"
    run_check native-desktop python3 tests/stage2-desktop/check-native-desktop.py --bin-dir "$bin"
    run_check cropflat python3 tests/stage2-desktop/check-cropflat.py --bin-dir "$bin"
    run_check action-settings python3 tests/stage2-desktop/check-action-settings.py --bin-dir "$bin"
    run_check du python3 tests/stage2-desktop/check-du.py --bin-dir "$bin"
    run_check charset python3 tests/stage2-desktop/check-charset.py --bin-dir "$bin"
    run_check bgitest python3 tests/stage2-desktop/check-bgitest.py --bin-dir "$bin"
    run_check rasterworks python3 tests/stage2-desktop/check-rasterworks.py --bin-dir "$bin"
    run_check dialog python3 tests/stage2-desktop/check-dialog.py --bin-dir "$bin"
    run_check dllinfo python3 tests/stage2-desktop/check-dllinfo.py --bin-dir "$bin"
    run_check png2raw python3 tests/stage2-desktop/check-png2raw.py --bin-dir "$bin"
    run_check bmp2raw python3 tests/stage2-desktop/check-bmp2raw.py --bin-dir "$bin"
    run_check gif2raw python3 tests/stage2-desktop/check-gif2raw.py --bin-dir "$bin"
    run_check jpeg2raw python3 tests/stage2-desktop/check-jpeg2raw.py --bin-dir "$bin"
    run_check rawrot python3 tests/stage2-desktop/check-rawrot.py --bin-dir "$bin"
    run_check lookup python3 tests/stage2-desktop/check-lookup.py --bin-dir "$bin"
    run_check udp-queue python3 tests/stage2-desktop/check-udp-queue.py --bin-dir "$bin" --nic virtio-net-pci --nic tulip
    run_check workarea python3 tests/stage2-desktop/check-workarea.py --bin-dir "$bin"
    run_check background-event python3 tests/stage2-desktop/check-background-event.py --bin-dir "$bin"
    run_check fastcall python3 tests/stage2-desktop/check-fastcall.py --bin-dir "$bin"
    run_check sysxtree python3 tests/stage2-desktop/check-sysxtree.py --bin-dir "$bin"
    run_check uniq python3 tests/stage2-desktop/check-uniq.py --bin-dir "$bin"
    run_check libio python3 tests/stage2-desktop/check-libio.py --bin-dir "$bin"
    run_check vectors python3 tests/stage2-desktop/check-vectors.py --bin-dir "$bin"
    run_check gblib python3 tests/stage2-desktop/check-gblib.py --bin-dir "$bin"
    run_check msgbox python3 tests/stage2-desktop/check-msgbox.py --bin-dir "$bin"
    run_check inputbox python3 tests/stage2-desktop/check-inputbox.py --bin-dir "$bin"
    run_check barscfg python3 tests/stage2-desktop/check-barscfg.py --bin-dir "$bin"
    run_check dock python3 tests/stage2-desktop/check-dock.py --bin-dir "$bin"
    run_check icon-settings python3 tests/stage2-desktop/check-icon-settings.py --bin-dir "$bin"
    run_check desktop-icons python3 tests/stage2-desktop/check-desktop-icons.py --bin-dir "$bin"
    run_check icon-drag python3 tests/stage2-desktop/check-icon-drag.py --bin-dir "$bin"
    run_check icon-popup python3 tests/stage2-desktop/check-icon-popup.py --bin-dir "$bin"
    run_check icon-ini python3 tests/stage2-desktop/check-icon-ini.py --bin-dir "$bin"
    run_check deskcfg python3 tests/stage2-desktop/check-deskcfg.py --bin-dir "$bin"
    run_check taskbar python3 tests/stage2-desktop/check-taskbar.py --bin-dir "$bin"
    run_check taskbar-paths python3 tests/stage2-desktop/check-taskbar-paths.py --bin-dir "$bin"
    run_check taskbar-tray python3 tests/stage2-desktop/check-taskbar-tray.py --bin-dir "$bin"
    run_check mousecfg python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 mousecfg mousecfg-serial
    run_check keyboard-map python3 tests/stage2-desktop/check-keyboard-map.py --bin-dir "$bin"
    run_check input-tools python3 tests/stage2-desktop/check-input-tools.py --bin-dir "$bin"
    run_check usb-pointer-reports python3 tests/stage2-desktop/check-usb-pointer-reports.py --bin-dir "$bin"
    run_check input-fallback python3 tests/stage2-desktop/check-input-fallback.py "$art/usb-input" --bin-dir "$bin"
    run_check usb-handoff python3 tests/stage2-desktop/check-xhci.py "$art/usb-handoff" --bin-dir "$bin" --handoff-only
    run_check usb-dual-hosts python3 tests/stage2-desktop/check-xhci.py "$art/usb-dual-hosts" --bin-dir "$bin" --dual-hosts-only
    run_check usb-hid-recovery python3 tests/stage2-desktop/check-xhci.py "$art/usb-hid-recovery" --bin-dir "$bin" --hid-recovery-only
    run_check usb-receiver python3 tests/stage2-desktop/check-xhci.py "$art/usb-receiver" --bin-dir "$bin" --receiver-only
    run_check usb-keyboard-media python3 tests/stage2-desktop/check-xhci.py "$art/usb-keyboard-media" --bin-dir "$bin" --keyboard-media-only
    run_check usb-nkro python3 tests/stage2-desktop/check-xhci.py "$art/usb-nkro" --bin-dir "$bin" --nkro-only
    run_check usb-report-keyboard python3 tests/stage2-desktop/check-xhci.py "$art/usb-report-keyboard" --bin-dir "$bin" --report-keyboard-only
    run_check usb-shared-hid python3 tests/stage2-desktop/check-xhci.py "$art/usb-shared-hid" --bin-dir "$bin" --shared-hid-only
    run_check usb-pointer-receiver python3 tests/stage2-desktop/check-xhci.py "$art/usb-pointer-receiver" --bin-dir "$bin" --pointer-receiver-only
    run_check usb-keyboards python3 tests/stage2-desktop/check-xhci.py "$art/usb-keyboards" \
        --bin-dir "$bin" --keyboards-only
    run_check usb-pointers python3 tests/stage2-desktop/check-xhci.py "$art/usb-pointers" \
        --bin-dir "$bin" --pointers-only
    run_check usb-hub-disabled python3 tests/stage2-desktop/check-xhci.py "$art/usb-hub-disabled" --bin-dir "$bin" --hub-disabled-only
    run_check usb-hub-power python3 tests/stage2-desktop/check-xhci.py "$art/usb-hub-power" --bin-dir "$bin" --hub-power-only
    run_check usb-hub-resume python3 tests/stage2-desktop/check-xhci.py "$art/usb-hub-resume" --bin-dir "$bin" --hub-resume-only
    run_check usb-root-disabled python3 tests/stage2-desktop/check-xhci.py "$art/usb-root-disabled" --bin-dir "$bin" --root-disabled-only
    run_check usb-root-resume python3 tests/stage2-desktop/check-xhci.py "$art/usb-root-resume" --bin-dir "$bin" --root-resume-only
    run_check usb-root-edge python3 tests/stage2-desktop/check-xhci.py "$art/usb-root-edge" --bin-dir "$bin" --root-edge-only
    run_check usb-root-reconcile python3 tests/stage2-desktop/check-xhci.py "$art/usb-root-reconcile" --bin-dir "$bin" --root-reconcile-only
    run_check usb-setup-retry python3 tests/stage2-desktop/check-xhci.py "$art/usb-setup-retry" --bin-dir "$bin" --setup-retry-only
    run_check usb-root-retry python3 tests/stage2-desktop/check-xhci.py "$art/usb-root-retry" \
        --bin-dir "$bin" --root-retry-only
    run_check usb-consumer python3 tests/stage2-desktop/check-xhci.py "$art/usb-consumer" \
        --bin-dir "$bin" --consumer-only
    run_check usb-hid-descriptors python3 tests/stage2-desktop/check-xhci.py "$art/usb-hid-descriptors" --bin-dir "$bin" --hid-descriptors-only
    run_check usb-hid-protocol python3 tests/stage2-desktop/check-xhci.py "$art/usb-hid-protocol" \
        --bin-dir "$bin" --protocol-stall-only
    run_check usb-hub-tt python3 tests/stage2-desktop/check-xhci.py "$art/usb-hub-tt" \
        --bin-dir "$bin" --multi-tt-only
    run_check tinypad-scroll python3 tests/stage2-desktop/check-tinypad-scroll.py --bin-dir "$bin"
    run_check period python3 tests/stage2-desktop/check-period.py --bin-dir "$bin"
    run_check resize-file python3 tests/stage2-desktop/check-resize-file.py --bin-dir "$bin"
    run_check rewrite-file python3 tests/stage2-desktop/check-rewrite-file.py --bin-dir "$bin"
    run_check rename-local python3 tests/stage2-desktop/check-rename-local.py --bin-dir "$bin"
    run_check classic-hotkeys python3 tests/stage2-desktop/check-classic-hotkeys.py --bin-dir "$bin"
    run_check scrshoot python3 tests/stage2-desktop/check-scrshoot.py --bin-dir "$bin"
    run_check ac97-capture python3 tests/stage2-desktop/check-ac97-capture.py --bin-dir "$bin"
    run_check hda-capture python3 tests/stage2-desktop/check-ac97-capture.py --bin-dir "$bin" --hda
    run_check reclevel python3 tests/stage2-desktop/check-reclevel.py --bin-dir "$bin"
    run_check dl python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" dl
    run_check webview python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 1 webview
    run_check console-examples python3 tests/stage2-desktop/check-console-examples.py --bin-dir "$bin"
    run_check mcities python3 tests/stage2-desktop/check-mcities.py --bin-dir "$bin"
    run_check sstartrek python3 tests/stage2-desktop/check-sstartrek.py --bin-dir "$bin"
    run_check min-windows python3 tests/stage2-desktop/check-min.py --bin-dir "$bin"
    run_check kox-square python3 tests/stage2-desktop/check-kox-square.py --bin-dir "$bin"
    run_check bnc python3 tests/stage2-desktop/check-bnc.py --bin-dir "$bin"
    run_check hunter python3 tests/stage2-desktop/check-hunter.py --bin-dir "$bin"
    run_check cnc-control python3 tests/stage2-desktop/check-cnc-control.py --bin-dir "$bin"
    run_check console15 python3 tests/stage2-desktop/check-console15.py --bin-dir "$bin"
    run_check stock-games python3 tests/stage2-desktop/check-stock-games.py --bin-dir "$bin"
    run_check goexample python3 tests/stage2-desktop/check-goexample.py --bin-dir "$bin"
    run_check xdpk-img-generated python3 -B user/xdpk/img/build.py --check
    run_check ktcc-defs python3 -B tools/gen-ktcc-defs.py --check
    run_payload_check xdpk-packaged python3 -B tests/stage2-desktop/check-packaged-desktop.py "$art/xdpk-packaged" --bin-dir "$bin" --pascal
    run_payload_check ktcc-packaged python3 -B tests/stage2-desktop/check-packaged-desktop.py "$art/ktcc-packaged" --bin-dir "$bin" --ktcc-module
    run_payload_check mbedtls-packaged python3 -B tests/stage2-desktop/check-packaged-desktop.py "$art/mbedtls-packaged" --bin-dir "$bin" --ktcc-mbedtls
    run_check ktcc-clayer python3 tests/stage2-desktop/check-ktcc-clayer.py --bin-dir "$bin"
    run_check ktcc-object python3 tests/stage2-desktop/check-ktcc-object.py --bin-dir "$bin"
    run_check ktcc-import python3 tests/stage2-desktop/check-ktcc-import.py --bin-dir "$bin"
    run_check ktcc-shared python3 tests/stage2-desktop/check-ktcc-shared.py --bin-dir "$bin"
    run_check ktcc-clayer-libs python3 tests/stage2-desktop/check-ktcc-clayer-libs.py --bin-dir "$bin"
    run_check ktcc-ini python3 tests/stage2-desktop/check-ktcc-ini.py --bin-dir "$bin"
    run_check ktcc-tree python3 tests/stage2-desktop/check-ktcc-tree.py --bin-dir "$bin"
    run_check ktcc-menubar python3 tests/stage2-desktop/check-ktcc-menubar.py --bin-dir "$bin"
    run_check ktcc-filebrowser python3 tests/stage2-desktop/check-ktcc-filebrowser.py --bin-dir "$bin"
    run_check ktcc-tooltip python3 tests/stage2-desktop/check-ktcc-tooltip.py --bin-dir "$bin"
    run_check ktcc-ted python3 tests/stage2-desktop/check-ktcc-ted.py --bin-dir "$bin"
    run_check ktcc-ted-syntax python3 tests/stage2-desktop/check-ktcc-ted-syntax.py --bin-dir "$bin"
    run_check ktcc-ted-ui python3 tests/stage2-desktop/check-ktcc-ted-ui.py --bin-dir "$bin"
    run_check ktcc-cli python3 tests/stage2-desktop/check-ktcc-cli.py --bin-dir "$bin"
    run_check ktcc-batch python3 -B tests/stage2-desktop/check-ktcc-batch.py --bin-dir "$bin"
    run_check ktcc-run python3 tests/stage2-desktop/check-ktcc-run.py --bin-dir "$bin"
    run_check ktcc-stdin python3 tests/stage2-desktop/check-ktcc-stdin.py --bin-dir "$bin"
    run_check terminal-stdin python3 tests/stage2-desktop/check-terminal-stdin.py --bin-dir "$bin"
    run_check terminal-cjk python3 tests/stage2-desktop/check-terminal-cjk.py --bin-dir "$bin"
    run_check ktcc-kr python3 -B tests/stage2-desktop/check-ktcc-kr.py --bin-dir "$bin"
    run_check ktcc-options python3 tests/stage2-desktop/check-ktcc-options.py --bin-dir "$bin"
    run_check ktcc-debug python3 tests/stage2-desktop/check-ktcc-debug.py --bin-dir "$bin"
    run_check ktcc-stdio python3 tests/stage2-desktop/check-ktcc-stdio.py --bin-dir "$bin"
    run_check ktcc-libc python3 tests/stage2-desktop/check-ktcc-libc.py --bin-dir "$bin"
    run_check ktcc-sdl python3 tests/stage2-desktop/check-ktcc-sdl.py --bin-dir "$bin"
    run_check ktcc-sdl-audio python3 tests/stage2-desktop/check-ktcc-sdl-audio.py --bin-dir "$bin"
    run_check ktcc-sound python3 tests/stage2-desktop/check-ktcc-sound.py --bin-dir "$bin"
    run_check ktcc-sound-hda python3 tests/stage2-desktop/check-ktcc-sound.py --device hda --bin-dir "$bin"
    run_check ktcc-samples python3 tests/stage2-desktop/check-ktcc-samples.py --bin-dir "$bin"
    run_check ktcc-socket python3 tests/stage2-desktop/check-ktcc-socket.py --bin-dir "$bin"
    run_check ktcc-buf2d python3 tests/stage2-desktop/check-ktcc-buf2d.py --bin-dir "$bin"
    run_check ktcc-inputbox python3 tests/stage2-desktop/check-ktcc-inputbox.py --bin-dir "$bin"
    run_check ktcc-dialog python3 tests/stage2-desktop/check-ktcc-dialog.py --bin-dir "$bin"
    run_check ktcc-boxlib python3 tests/stage2-desktop/check-ktcc-boxlib.py --bin-dir "$bin"
    run_check ktcc-libimg python3 tests/stage2-desktop/check-ktcc-libimg.py --bin-dir "$bin"
    run_check ktcc-tmpdisk python3 tests/stage2-desktop/check-ktcc-tmpdisk.py --bin-dir "$bin"
    run_check ktcc-format python3 tests/stage2-desktop/check-ktcc-format.py --bin-dir "$bin"
    run_check ktcc-hexfloat python3 tests/stage2-desktop/check-ktcc-hexfloat.py --bin-dir "$bin"
    run_check ktcc-dir python3 tests/stage2-desktop/check-ktcc-dir.py --bin-dir "$bin"
    run_check ktcc-thread python3 tests/stage2-desktop/check-ktcc-thread.py --bin-dir "$bin"
    run_check objcopy-add-symbol python3 tests/stage2-desktop/check-objcopy-add-symbol.py --bin-dir "$bin"
    run_check ktcc-file-storage python3 tests/stage2-desktop/check-ktcc-file-storage.py --bin-dir "$bin"
    run_check ktcc-ctype python3 tests/stage2-desktop/check-ktcc-ctype.py --bin-dir "$bin"
    run_check ktcc-msgbox python3 tests/stage2-desktop/check-ktcc-msgbox.py --bin-dir "$bin"
    run_check objcopy-imports python3 tests/stage2-desktop/check-objcopy-imports.py --bin-dir "$bin"
    run_check objcopy-interleave python3 tests/stage2-desktop/check-objcopy-interleave.py --bin-dir "$bin"
    run_check ktcc-union-init python3 tests/stage2-desktop/check-ktcc-union-init.py --bin-dir "$bin"
    run_check ktcc-boxlib-original python3 tests/stage2-desktop/check-ktcc-boxlib-original.py --bin-dir "$bin"
    run_check ktcc-std-address python3 -B tests/stage2-desktop/check-ktcc-std-address.py --bin-dir "$bin"
    run_check ktcc-whois-source python3 -B tests/stage2-desktop/check-ktcc-whois-source.py --bin-dir "$bin"
    run_check ktcc-getc python3 -B tests/stage2-desktop/check-ktcc-getc.py --bin-dir "$bin"
    run_check objcopy-padding python3 -B tests/stage2-desktop/check-objcopy-padding.py --bin-dir "$bin"
    run_check ktcc-defines python3 -B tests/stage2-desktop/check-ktcc-defines.py --bin-dir "$bin"
    run_check objcopy-address python3 -B tests/stage2-desktop/check-objcopy-address.py --bin-dir "$bin"
    run_check ktcc-title python3 -B tests/stage2-desktop/check-ktcc-title.py --bin-dir "$bin"
    run_check objcopy-ihex python3 -B tests/stage2-desktop/check-objcopy-ihex.py --bin-dir "$bin"
    run_check ktcc-run-options python3 -B tests/stage2-desktop/check-ktcc-run-options.py --bin-dir "$bin"
    run_check objcopy-srec python3 -B tests/stage2-desktop/check-objcopy-srec.py --bin-dir "$bin"
    run_check ktcc-verbose python3 -B tests/stage2-desktop/check-ktcc-verbose.py --bin-dir "$bin"
    run_check ktcc-img-scale python3 -B tests/stage2-desktop/check-ktcc-img-scale.py --bin-dir "$bin" ${K64_KTCC_REFERENCE:+--require-upstream}
    run_check gears-4k-high python3 -B tests/stage2-desktop/check-gears-4k.py --bin-dir "$bin" --memory 5121
    run_check gears-4k-mixed python3 -B tests/stage2-desktop/check-gears-4k.py --bin-dir "$bin" --memory 1088
    run_check gears-4k-avx2 python3 -B tests/stage2-desktop/check-gears-4k.py --bin-dir "$bin" --memory 1088 --cpu max
    run_check ar-times python3 -B tests/stage2-desktop/check-ar-times.py --bin-dir "$bin"
    run_check ktcc-con-gets2 python3 -B tests/stage2-desktop/check-ktcc-con-gets2.py --bin-dir "$bin"
    run_check objcopy-dates python3 -B tests/stage2-desktop/check-objcopy-dates.py --bin-dir "$bin"
    run_check ktcc-con-input python3 -B tests/stage2-desktop/check-ktcc-con-input.py --bin-dir "$bin"
    run_check ktcc-stat python3 -B tests/stage2-desktop/check-ktcc-stat.py --bin-dir "$bin"
    run_check ktcc-descriptors python3 -B tests/stage2-desktop/check-ktcc-descriptors.py --bin-dir "$bin"
    run_check ktcc-dup python3 -B tests/stage2-desktop/check-ktcc-dup.py --bin-dir "$bin"
    run_check objcopy-extract python3 -B tests/stage2-desktop/check-objcopy-extract.py --bin-dir "$bin"
    run_check ktcc-boundaries python3 -B tests/stage2-desktop/check-ktcc-boundaries.py --bin-dir "$bin"
    run_check ranlib python3 -B tests/stage2-desktop/check-ranlib.py --bin-dir "$bin"
    run_payload_check input-panel python3 -B tests/stage2-desktop/check-packaged-desktop.py "$art/input-panel" --bin-dir "$bin" --keypanel
    run_check objcopy-response python3 -B tests/stage2-desktop/check-objcopy-response.py --bin-dir "$bin"
    run_check objcopy-target python3 -B tests/stage2-desktop/check-objcopy-target.py --bin-dir "$bin"
    run_check ktcc-attributes python3 -B tests/stage2-desktop/check-ktcc-attributes.py --bin-dir "$bin"
    run_check ktcc-alias python3 -B tests/stage2-desktop/check-ktcc-alias.py --bin-dir "$bin"
    run_check objcopy-pe python3 -B tests/stage2-desktop/check-objcopy-pe.py --bin-dir "$bin"
    run_check ktcc-bits python3 -B tests/stage2-desktop/check-ktcc-bits.py --bin-dir "$bin"
    run_check ktcc-overflow python3 -B tests/stage2-desktop/check-ktcc-overflow.py --bin-dir "$bin"
    run_check ar-windows python3 -B tests/stage2-desktop/check-ar-windows.py --bin-dir "$bin"
    run_check ktcc-overflow-p python3 -B tests/stage2-desktop/check-ktcc-overflow-p.py --bin-dir "$bin"
    run_check ar-elf32 python3 -B tests/stage2-desktop/check-ar-elf32.py --bin-dir "$bin"
    run_check ktcc-modes python3 -B tests/stage2-desktop/check-ktcc-modes.py --bin-dir "$bin"
    run_check obj2def-i386 python3 -B tests/stage2-desktop/check-obj2def-i386.py --bin-dir "$bin"
    run_check ktcc-fp python3 -B tests/stage2-desktop/check-ktcc-fp.py --bin-dir "$bin"
    run_check clink-i386 python3 -B tests/stage2-desktop/check-clink-i386.py --bin-dir "$bin"
    run_check objcopy-i386 python3 -B tests/stage2-desktop/check-objcopy-i386.py --bin-dir "$bin"
    run_check ktcc-alloca python3 -B tests/stage2-desktop/check-ktcc-alloca.py --bin-dir "$bin"
    run_check ktcc-atomic python3 -B tests/stage2-desktop/check-ktcc-atomic.py --bin-dir "$bin"
    run_check ar-i386 python3 -B tests/stage2-desktop/check-ar-i386.py --bin-dir "$bin"
    run_check ktcc-generic python3 -B tests/stage2-desktop/check-ktcc-generic.py --bin-dir "$bin"
    run_check objcopy-elf64-image python3 -B tests/stage2-desktop/check-objcopy-elf64-image.py --bin-dir "$bin"
    run_check objcopy-elf32 python3 -B tests/stage2-desktop/check-objcopy-elf32.py --bin-dir "$bin"
    run_check ktcc-packed python3 -B tests/stage2-desktop/check-ktcc-packed.py --bin-dir "$bin"
    run_check objcopy-kobra python3 -B tests/stage2-desktop/check-objcopy-kobra.py --bin-dir "$bin"
    run_check epep python3 -B tests/stage2-desktop/check-epep.py --bin-dir "$bin"
    run_check ktcc-memory python3 -B tests/stage2-desktop/check-ktcc-memory.py --bin-dir "$bin"
    run_check ktcc-cpu python3 -B tests/stage2-desktop/check-ktcc-cpu.py --bin-dir "$bin"
    run_check ktcc-cpuid python3 -B tests/stage2-desktop/check-ktcc-cpuid.py --bin-dir "$bin" ${K64_KTCC_REFERENCE:+--require-upstream}
    run_check ktcc-simd python3 -B tests/stage2-desktop/check-ktcc-simd.py --bin-dir "$bin" ${K64_KTCC_REFERENCE:+--require-upstream}
    run_check avra python3 -B tests/stage2-desktop/check-avra.py --bin-dir "$bin"
    run_check ktcc-hints python3 -B tests/stage2-desktop/check-ktcc-hints.py --bin-dir "$bin"
    run_check ktcc-choose python3 -B tests/stage2-desktop/check-ktcc-choose.py --bin-dir "$bin"
    run_check ktcc-has-builtin python3 -B tests/stage2-desktop/check-ktcc-has-builtin.py --bin-dir "$bin"
    run_check objcopy-sound python3 -B tests/stage2-desktop/check-objcopy-sound.py --bin-dir "$bin" ${K64_KTCC_REFERENCE:+--require-upstream}
    run_check ktcc-varargs python3 -B tests/stage2-desktop/check-ktcc-varargs.py --bin-dir "$bin"
    run_check ktcc-mixed python3 -B tests/stage2-desktop/check-ktcc-mixed.py --bin-dir "$bin"
    run_check ktcc-alignas python3 -B tests/stage2-desktop/check-ktcc-alignas.py --bin-dir "$bin"
    run_check clink-archive python3 -B tests/stage2-desktop/check-clink-archive.py --bin-dir "$bin" ${K64_KTCC_REFERENCE:+--require-upstream}
    run_check objcopy-coff-symbol python3 -B tests/stage2-desktop/check-objcopy-coff-symbol.py --bin-dir "$bin" ${K64_KTCC_REFERENCE:+--require-upstream}
    run_check ktcc-stdatomic python3 -B tests/stage2-desktop/check-ktcc-stdatomic.py --bin-dir "$bin"
    run_check objcopy-pe-strip python3 -B tests/stage2-desktop/check-objcopy-pe-strip.py --bin-dir "$bin" ${K64_KTCC_REFERENCE:+--require-upstream}
    run_check fasm-paths python3 -B tests/stage2-desktop/check-fasm-paths.py --bin-dir "$bin" ${K64_KTCC_REFERENCE:+--require-upstream}
    run_check ktcc-filenames python3 -B tests/stage2-desktop/check-ktcc-filenames.py --bin-dir "$bin" ${K64_KTCC_REFERENCE:+--require-upstream}
    run_check ktcc-fdstat python3 -B tests/stage2-desktop/check-ktcc-fdstat.py --bin-dir "$bin" ${K64_KTCC_REFERENCE:+--require-upstream}
    run_check fasm-kos python3 -B tests/stage2-desktop/check-fasm-kos.py --bin-dir "$bin" ${K64_KTCC_REFERENCE:+--require-upstream}
    run_check fasm-imports python3 -B tests/stage2-desktop/check-fasm-imports.py --bin-dir "$bin" ${K64_KTCC_REFERENCE:+--require-upstream}
    local original=${K64_KTCC_REFERENCE:-../kolibrios/programs/develop/ktcc}
    if [[ -n ${K64_KTCC_REFERENCE:-} || -f "$original/../../../data/Tupfile.lua" ]]; then
        run_check original-paths python3 -B tools/compare-program-paths.py \
            --upstream "$original/../../.." --check-map docs/PROGRAM-PATHS.csv \
            --ramdisk build/fs-v1/disk-desktop.img
    fi
    run_check port-languages python3 -B tools/audit-port-languages.py
    run_check legacy-loaders python3 -B tests/stage2-desktop/check-legacy-loaders.py
    run_check develop-paths python3 -B tests/stage2-desktop/check-develop-paths.py --bin-dir "$bin"
    run_check fasm-globals python3 -B tests/stage2-desktop/check-fasm-globals.py --bin-dir "$bin" ${K64_KTCC_REFERENCE:+--require-upstream}
    run_check cobj-coff python3 -B tests/stage2-desktop/check-cobj-coff.py --bin-dir "$bin" ${K64_KTCC_REFERENCE:+--require-upstream}
    run_check mtdbg-ktcc python3 -B tests/stage2-desktop/check-mtdbg-ktcc.py --bin-dir "$bin"
    run_check heed python3 -B tests/stage2-desktop/check-heed.py --bin-dir "$bin"
    run_check entropyview-charsets python3 -B tests/stage2-desktop/check-entropyview-charsets.py --bin-dir "$bin"
    run_check tinypad-ktcc python3 -B tests/stage2-desktop/check-tinypad-ktcc.py --bin-dir "$bin"
    run_check mstate-scancode python3 -B tests/stage2-desktop/check-mstate-scancode.py --bin-dir "$bin"
    run_check cedit-path python3 -B tests/stage2-desktop/check-cedit-path.py --bin-dir "$bin"
    run_check scancode-report python3 -B tests/stage2-desktop/check-mstate-scancode.py --bin-dir "$bin" --report
    run_check develop-3d python3 -B tests/stage2-desktop/check-develop-3d.py --bin-dir "$bin"
    run_check lod python3 -B tests/stage2-desktop/check-lod.py --bin-dir "$bin"
    run_check emulator-paths python3 -B tests/stage2-desktop/check-emulator-paths.py --bin-dir "$bin"
    run_check managers-paths python3 -B tests/stage2-desktop/check-managers-paths.py --bin-dir "$bin"
    run_check archive-paths python3 -B tests/stage2-desktop/check-archive-paths.py --bin-dir "$bin"
    run_check board-paths python3 -B tests/stage2-desktop/check-board-paths.py --bin-dir "$bin"
    run_check shell-paths python3 -B tests/stage2-desktop/check-shell-paths.py --bin-dir "$bin"
    run_check open-paths python3 -B tests/stage2-desktop/check-open-paths.py --bin-dir "$bin"
    run_check doc-tools-paths python3 -B tests/stage2-desktop/check-doc-tools-paths.py --bin-dir "$bin"
    run_check startup-paths python3 -B tests/stage2-desktop/check-startup-paths.py --bin-dir "$bin"
    run_check pointer-tools-paths python3 -B tests/stage2-desktop/check-pointer-tools-paths.py --bin-dir "$bin"
    run_check task-tools-paths python3 -B tests/stage2-desktop/check-task-tools-paths.py --bin-dir "$bin"
    run_check calendar-color-paths python3 -B tests/stage2-desktop/check-calendar-color-paths.py --bin-dir "$bin"
    run_check key-tools-paths python3 -B tests/stage2-desktop/check-key-tools-paths.py --bin-dir "$bin"
    run_check power-tools-paths python3 -B tests/stage2-desktop/check-power-tools-paths.py --bin-dir "$bin"
    run_check skin-tools-paths python3 -B tests/stage2-desktop/check-skin-tools-paths.py --bin-dir "$bin"
    run_check monitor-tools-paths python3 -B tests/stage2-desktop/check-monitor-tools-paths.py --bin-dir "$bin"
    run_check setup-tools-paths python3 -B tests/stage2-desktop/check-setup-tools-paths.py --bin-dir "$bin"
    run_check panel-menu-paths python3 -B tests/stage2-desktop/check-panel-menu-paths.py --bin-dir "$bin"
    run_check reshare-sheets python3 -B tests/stage2-desktop/check-reshare-sheets.py --bin-dir "$bin"
    run_check service-tools-paths python3 -B tests/stage2-desktop/check-service-tools-paths.py --bin-dir "$bin"
    run_check desktop-launchers-paths python3 -B tests/stage2-desktop/check-desktop-launchers-paths.py --bin-dir "$bin"
    run_check preferences-paths python3 -B tests/stage2-desktop/check-preferences-paths.py --bin-dir "$bin"
    run_check developer-extras-paths python3 -B tests/stage2-desktop/check-developer-extras-paths.py --bin-dir "$bin"
    run_check panel-extras-paths python3 -B tests/stage2-desktop/check-panel-extras-paths.py --bin-dir "$bin"
    run_check editing-paths python3 -B tests/stage2-desktop/check-editing-paths.py --bin-dir "$bin"
    run_check cmm-files-paths python3 -B tests/stage2-desktop/check-cmm-files-paths.py --bin-dir "$bin"
    run_check capture-paths python3 -B tests/stage2-desktop/check-capture-paths.py --bin-dir "$bin"
    run_check image-conversion-paths python3 -B tests/stage2-desktop/check-image-conversion-paths.py --bin-dir "$bin"
    run_check image-editor-paths python3 -B tests/stage2-desktop/check-image-editor-paths.py --bin-dir "$bin"
    run_check color-media-paths python3 -B tests/stage2-desktop/check-color-media-paths.py --bin-dir "$bin"
    run_check passwordgen-paths python3 -B tests/stage2-desktop/check-passwordgen-paths.py --bin-dir "$bin"
    run_check graph-paths python3 -B tests/stage2-desktop/check-graph-paths.py --bin-dir "$bin"
    run_check porting-score python3 -B tools/porting-score.py --remaining
    run_check ktcc-2048 python3 -B tests/stage2-desktop/check-ktcc-2048.py --bin-dir "$bin" --edge
    run_check ktcc-foxhunt python3 -B tests/stage2-desktop/check-ktcc-foxhunt.py --bin-dir "$bin"
    run_check ktcc-flpybird python3 -B tests/stage2-desktop/check-ktcc-flpybird.py --bin-dir "$bin"
    if [[ -n ${K64_KTCC_REFERENCE:-} || -f "$original/../../../data/Tupfile.lua" ]]; then
        run_check original-c python3 -B tools/check-original-c.py --upstream "$original/../../.."
    fi
    run_check ktcc-tinybas python3 -B tests/stage2-desktop/check-ktcc-tinybas.py --bin-dir "$bin"
    run_check ktcc-basic python3 -B tests/stage2-desktop/check-ktcc-basic.py --bin-dir "$bin"
    run_check ktcc-man2html python3 -B tests/stage2-desktop/check-ktcc-man2html.py --bin-dir "$bin"
    run_check ktcc-kmatrix python3 -B tests/stage2-desktop/check-ktcc-kmatrix.py --bin-dir "$bin"
    run_check ktcc-epep python3 -B tests/stage2-desktop/check-ktcc-epep.py --bin-dir "$bin"
    run_check ktcc-e80 python3 -B tests/stage2-desktop/check-ktcc-e80.py --bin-dir "$bin"
    run_check ktcc-clink python3 -B tests/stage2-desktop/check-ktcc-clink.py --bin-dir "$bin" ${K64_KTCC_REFERENCE:+--require-upstream}
    run_check ktcc-obj2def python3 -B tests/stage2-desktop/check-ktcc-obj2def.py --bin-dir "$bin" ${K64_KTCC_REFERENCE:+--require-upstream}
    run_check ktcc-coff-pipeline python3 -B tests/stage2-desktop/check-ktcc-coff-pipeline.py --bin-dir "$bin"
    run_check ktcc-tinycc-suite python3 -B tests/stage2-desktop/check-ktcc-tinycc-suite.py --bin-dir "$bin"
    run_check ktcc-tinycc python3 -B tests/stage2-desktop/check-ktcc-tinycc.py --bin-dir "$bin"
    run_check ktcc-tinycc-shared python3 -B tests/stage2-desktop/check-ktcc-tinycc-shared.py --bin-dir "$bin"
    run_check ktcc-beat python3 -B tests/stage2-desktop/check-ktcc-beat.py --bin-dir "$bin"
    run_check ktcc-tte python3 -B tests/stage2-desktop/check-ktcc-tte.py --bin-dir "$bin"
    run_check ktcc-kpack python3 -B tests/stage2-desktop/check-ktcc-kpack.py --bin-dir "$bin"
    run_check ktcc-kobra python3 -B tests/stage2-desktop/check-ktcc-kobra.py --bin-dir "$bin"
    run_check ktcc-sdltest python3 -B tests/stage2-desktop/check-ktcc-sdltest.py --bin-dir "$bin"
    run_check ktcc-gears python3 -B tests/stage2-desktop/check-ktcc-gears.py --bin-dir "$bin"
    run_check ktcc-unzip60 python3 -B tests/stage2-desktop/check-ktcc-unzip60.py --bin-dir "$bin"
    run_check ktcc-qrtool python3 -B tests/stage2-desktop/check-ktcc-qrtool.py --bin-dir "$bin"
    run_check ktcc-fontconv python3 -B tests/stage2-desktop/check-ktcc-fontconv.py --bin-dir "$bin"
    run_check ktcc-funzip python3 -B tests/stage2-desktop/check-ktcc-funzip.py --bin-dir "$bin" ${K64_KTCC_REFERENCE:+--require-upstream}
    run_check ktcc-lua python3 -B tests/stage2-desktop/check-ktcc-lua.py --bin-dir "$bin"
    run_check ktcc-expat python3 -B tests/stage2-desktop/check-ktcc-expat.py --bin-dir "$bin"
    run_check ktcc-libogg python3 -B tests/stage2-desktop/check-ktcc-libogg.py --bin-dir "$bin"
    run_check ktcc-libvorbis python3 -B tests/stage2-desktop/check-ktcc-libvorbis.py --bin-dir "$bin"
    run_check ktcc-vorbis-tools python3 -B tests/stage2-desktop/check-ktcc-vorbis-tools.py --bin-dir "$bin"
    run_check ktcc-openjpeg python3 -B tests/stage2-desktop/check-ktcc-openjpeg.py --bin-dir "$bin"
    run_check ktcc-opjluts python3 -B tests/stage2-desktop/check-ktcc-opjluts.py --bin-dir "$bin"
    run_check ktcc-libjbig2dec python3 -B tests/stage2-desktop/check-ktcc-libjbig2dec.py --bin-dir "$bin"
    run_check ktcc-jbig2dec python3 -B tests/stage2-desktop/check-ktcc-jbig2dec.py --bin-dir "$bin"
    run_check ktcc-recipes python3 -B tests/stage2-desktop/check-ktcc-recipes.py --bin-dir "$bin"
    run_check ktcc-tinycc-recipes python3 -B tests/stage2-desktop/check-ktcc-recipes.py --bin-dir "$bin" --tinycc
    run_check ktcc-weather python3 -B tests/stage2-desktop/check-ktcc-weather.py --bin-dir "$bin"
    run_check ktcc-thashview python3 -B tests/stage2-desktop/check-ktcc-thashview.py --bin-dir "$bin"
    run_check ktcc-include python3 -B tests/stage2-desktop/check-ktcc-include.py --bin-dir "$bin"
    run_check ktcc-backy python3 -B tests/stage2-desktop/check-ktcc-backy.py --bin-dir "$bin"
    run_check ktcc-tinypy python3 -B tests/stage2-desktop/check-ktcc-tinypy.py --bin-dir "$bin"
    run_check ktcc-shell python3 -B tests/stage2-desktop/check-ktcc-shell.py --bin-dir "$bin"
    run_check ktcc-utime python3 -B tests/stage2-desktop/check-ktcc-utime.py --bin-dir "$bin"
    run_check ktcc-original-libmaker python3 -B tests/stage2-desktop/check-ktcc-original-libmaker.py --bin-dir "$bin"
    run_check avra-includes python3 -B tests/stage2-desktop/check-avra-includes.py --bin-dir "$bin"
    run_check ktcc-avra python3 -B tests/stage2-desktop/check-ktcc-avra.py --bin-dir "$bin"
    run_check ktcc-unrtf python3 -B tests/stage2-desktop/check-ktcc-unrtf.py --bin-dir "$bin"
    run_check ktcc-libjpeg python3 -B tests/stage2-desktop/check-ktcc-libjpeg.py --bin-dir "$bin"
    run_check ktcc-libpng python3 -B tests/stage2-desktop/check-ktcc-libpng.py --bin-dir "$bin"
    run_check ktcc-zlib python3 -B tests/stage2-desktop/check-ktcc-zlib.py --bin-dir "$bin"
    run_check ktcc-unimg python3 -B tests/stage2-desktop/check-ktcc-unimg.py --bin-dir "$bin"
    run_check ktcc-scc python3 -B tests/stage2-desktop/check-ktcc-scc.py --bin-dir "$bin"
    run_check ktcc-minizip python3 -B tests/stage2-desktop/check-ktcc-minizip.py --bin-dir "$bin"
    run_check sphinx python3 -B tests/stage2-desktop/check-sphinx.py --bin-dir "$bin"
    run_check xdpk-native-link python3 -B tests/stage2-desktop/check-xdpk-native-link.py --bin-dir "$bin"
    run_check ktcc-libc-exports python3 -B tests/stage2-desktop/check-ktcc-libc-exports.py --bin-dir "$bin"
    run_check ktcc-wchar python3 -B tests/stage2-desktop/check-ktcc-wchar.py --bin-dir "$bin"
    run_check ktcc-bytes python3 -B tests/stage2-desktop/check-ktcc-bytes.py --bin-dir "$bin"
    run_check ktcc-dialog-imports python3 -B tests/stage2-desktop/check-ktcc-dialog-imports.py --bin-dir "$bin"
    run_check ktcc-box-exports python3 -B tests/stage2-desktop/check-ktcc-box-exports.py --bin-dir "$bin"
    run_check ktcc-mbedtls-exports python3 -B tests/stage2-desktop/check-ktcc-mbedtls-exports.py --bin-dir "$bin"
    run_check ktcc-ftw python3 -B tests/stage2-desktop/check-ktcc-ftw.py --bin-dir "$bin"
    run_check ob07-reader python3 -B user/fb2read/generate.py --check --bin-dir "$bin" --image build/user-fb2read/fb2read.bin
    run_check ob07-cedit python3 -B user/cedit/generate.py --verify --bin-dir "$bin" \
        --image build/user-cedit/cedit.bin ${K64_KTCC_REFERENCE:+--source "$K64_KTCC_REFERENCE/../../.."}
    run_check cedit-core python3 -B tests/stage2-desktop/check-cedit-core.py
    run_check ob07-driver python3 -B drivers/examples/generate-oberon.py --verify --bin-dir "$bin" \
        --image build/drivers/test_drv.sys ${K64_KTCC_REFERENCE:+--source "$K64_KTCC_REFERENCE/../../.."}
}

run_qemu_storage() {
    run_check uhci-keyboard python3 tests/stage2-desktop/check-usb1-keyboard.py --bin-dir "$bin"
    run_check ohci-keyboard python3 tests/stage2-desktop/check-usb1-keyboard.py --ohci --bin-dir "$bin"
    run_check i2c-hid python3 tests/stage2-desktop/check-i2chid.py --bin-dir "$bin"
    run_check i2c-touchpad python3 tests/stage2-desktop/check-i2chid.py --bin-dir "$bin" --touchpad
    run_check usb1-tablets python3 tests/stage2-desktop/check-usb1-keyboard.py --both --tablet --bin-dir "$bin"
    run_check usb1-report-keyboards python3 tests/stage2-desktop/check-usb1-keyboard.py --both --reports --bin-dir "$bin"
    run_check uhci-hub python3 tests/stage2-desktop/check-ehci.py --uhci --hub --bin-dir "$bin"
    run_check uhci-hub-hotplug python3 tests/stage2-desktop/check-ehci.py --uhci --hub --hotplug --bin-dir "$bin"
    run_check ohci-hub python3 tests/stage2-desktop/check-ehci.py --ohci --hub --bin-dir "$bin"
    run_check ohci-hub-hotplug python3 tests/stage2-desktop/check-ehci.py --ohci --hub --hotplug --bin-dir "$bin"
    run_check ehci-pair python3 tests/stage2-desktop/check-ehci.py --ehci-pair --bin-dir "$bin"
    run_check ehci-pair-hotplug python3 tests/stage2-desktop/check-ehci.py --ehci-pair --hotplug --bin-dir "$bin"
    run_check ohci-pair python3 tests/stage2-desktop/check-ehci.py --ohci-pair --bin-dir "$bin"
    run_check ohci-pair-hotplug python3 tests/stage2-desktop/check-ehci.py --ohci-pair --hotplug --bin-dir "$bin"
    run_check uhci-pair python3 tests/stage2-desktop/check-ehci.py --uhci-pair --bin-dir "$bin"
    run_check uhci-pair-hotplug python3 tests/stage2-desktop/check-ehci.py --uhci-pair --hotplug --bin-dir "$bin"
    run_check uhci-storage python3 tests/stage2-desktop/check-ehci.py --uhci --art-dir "$art/uhci-storage" --bin-dir "$bin"
    run_check uhci-slow-write python3 -B tests/stage2-desktop/check-ehci.py --uhci --slow-write --bin-dir "$bin"
    run_check uhci-hotplug python3 tests/stage2-desktop/check-ehci.py --uhci --hotplug --art-dir "$art/uhci-hotplug" --bin-dir "$bin"
    run_check usb-hosts python3 tests/stage2-desktop/check-usb-hosts.py --bin-dir "$bin"
    run_check ohci-storage python3 tests/stage2-desktop/check-ehci.py --ohci --art-dir "$art/ohci-storage" --bin-dir "$bin"
    run_check ohci-hotplug python3 tests/stage2-desktop/check-ehci.py --ohci --hotplug --art-dir "$art/ohci-hotplug" --bin-dir "$bin"
    run_check ehci-hotplug python3 tests/stage2-desktop/check-ehci.py --hotplug --art-dir "$art/ehci-hotplug" --bin-dir "$bin"
    run_check ehci-storage python3 tests/stage2-desktop/check-ehci.py --art-dir "$art/ehci-storage" --bin-dir "$bin"
    run_check usb-dual-storage python3 tests/stage2-desktop/check-usb-storage.py "$art/usb-dual-storage" --bin-dir "$bin" --dual-hosts
    run_check usb-superspeed python3 tests/stage2-desktop/check-usb-storage.py "$art/usb-superspeed" \
        --bin-dir "$bin" --superspeed
    run_check path-encoding python3 tests/stage2-desktop/check-path-encoding.py --bin-dir "$bin"
    run_check current-dir python3 tests/stage2-desktop/check-current-dir.py --bin-dir "$bin"
    run_check readlink python3 tests/stage2-desktop/check-readlink.py --bin-dir "$bin"
    run_check directory-alias python3 tests/stage2-desktop/check-directory-alias.py --bin-dir "$bin"
    run_check library-large python3 -B tests/stage2-desktop/check-library-large.py --bin-dir "$bin"
    run_check kpck-exec python3 tests/stage2-desktop/check-kpck-exec.py --bin-dir "$bin"
    run_check long-paths python3 tests/stage2-desktop/check-long-paths.py --bin-dir "$bin"
    run_check volume python3 tests/stage2-desktop/check-volume.py "$art/volume" --bin-dir "$bin"
    run_check bcc-examples python3 tests/stage2-desktop/check-bcc-examples.py --bin-dir "$bin"
    run_check bcc-dialogs python3 tests/stage2-desktop/check-bcc-dialogs.py --bin-dir "$bin"
    run_check sdkhello python3 tests/stage2-desktop/check-sdkhello.py --bin-dir "$bin"
    run_check testbitmap python3 tests/stage2-desktop/check-testbitmap.py --bin-dir "$bin"
    run_check sdl-audio python3 tests/stage2-desktop/check-sdl-audio.py --bin-dir "$bin"
    run_check libgui python3 tests/stage2-desktop/check-libgui.py --bin-dir "$bin"
    run_check eliza python3 tests/stage2-desktop/check-eliza.py --bin-dir "$bin"
    run_check piton python3 tests/stage2-desktop/check-piton.py "$art/piton" --bin-dir "$bin"
    run_check mpg123 python3 tests/stage2-desktop/check-mpg123.py --bin-dir "$bin"
    run_check fb2-links python3 tests/stage2-desktop/check-fb2-links.py --bin-dir "$bin"
    run_check plasmaeffect python3 tests/stage2-desktop/check-plasmaeffect.py --bin-dir "$bin"
    run_check httpdeflate python3 tests/stage2-desktop/check-httpdeflate.py --bin-dir "$bin"
    run_check httppost python3 tests/stage2-desktop/check-httppost.py --bin-dir "$bin"
    run_check unicode python3 tests/stage2-desktop/check-unicode.py --bin-dir "$bin"
    run_check kpm python3 tests/stage2-desktop/check-kpm.py --bin-dir "$bin"
    run_check lua python3 tests/stage2-desktop/check-lua.py --bin-dir "$bin"
    run_check udcli python3 tests/stage2-desktop/check-udcli.py --bin-dir "$bin"
    run_check udcli-console python3 -B user/udcli/check-console.py --bin-dir "$bin"
    run_check pixlib python3 tests/stage2-desktop/check-pixlib.py --bin-dir "$bin"
    run_check truetype python3 tests/stage2-desktop/check-truetype.py --bin-dir "$bin"
    run_check ufmod python3 tests/stage2-desktop/check-ufmod.py --bin-dir "$bin"
    run_check buf2d python3 tests/stage2-desktop/check-buf2d.py --bin-dir "$bin"
    run_check nnp python3 tests/stage2-desktop/check-nnp.py --bin-dir "$bin"
    run_check minimp3 python3 tests/stage2-desktop/check-minimp3.py --bin-dir "$bin"
    run_check fontslib python3 tests/stage2-desktop/check-fontslib.py --bin-dir "$bin"
    run_check vorbis python3 tests/stage2-desktop/check-vorbis.py --bin-dir "$bin"
    run_check flac python3 tests/stage2-desktop/check-flac.py --bin-dir "$bin"
    run_check sdltest python3 tests/stage2-desktop/check-sdltest.py --bin-dir "$bin"
    run_check bcc-lib python3 tests/stage2-desktop/check-bcc-lib.py --bin-dir "$bin"
    run_check mfar python3 tests/stage2-desktop/check-mfar.py --bin-dir "$bin"
    run_check clip python3 tests/stage2-desktop/check-clip.py --bin-dir "$bin"
    run_check archer python3 tests/stage2-desktop/check-archer.py --bin-dir "$bin"
    run_check rb python3 tests/stage2-desktop/check-rb.py --bin-dir "$bin"
    run_check sb python3 tests/stage2-desktop/check-sb.py --bin-dir "$bin"
    for audio_device in ac97 hda sb16; do
        run_check "sb-mixer-$audio_device" python3 tests/stage2-desktop/check-sb-mixer.py --bin-dir "$bin" --device "$audio_device"
    done
    run_check mixer python3 tests/stage2-desktop/check-mixer.py "$art/mixer" --bin-dir "$bin"
    run_check ntfs-copy python3 tests/stage2-desktop/check-ntfs.py --copy-only --bin-dir "$bin"
    run_check ntfs-rename python3 tests/stage2-desktop/check-ntfs.py --rename-only --bin-dir "$bin"
    run_check ntfs-delete python3 tests/stage2-desktop/check-ntfs.py --delete-only --bin-dir "$bin"
    mkdir -p "$art/native"
    cp build/native-test/disk.img "$art/native/disk.img"
    run_check native python3 tests/stage2-desktop/check-native.py "$art/native" \
        "$art/native/disk.img" --boot-bin-dir "$bin" --cpus 4
    mkdir -p "$art/native-library-sharing"
    cp build/native-test/disk.img "$art/native-library-sharing/disk.img"
    run_check native-library-sharing python3 tests/stage2-desktop/check-native.py "$art/native-library-sharing" \
        "$art/native-library-sharing/disk.img" --boot-bin-dir "$bin" --cpus 4 --memory-mib 5121 --library-sharing
    for cpu_count in 2 4; do
        parallel_art="$art/native-smp-parallel-$cpu_count"
        mkdir -p "$parallel_art"
        cp build/native-test/disk.img "$parallel_art/disk.img"
        run_check "native-smp-parallel-$cpu_count" python3 tests/stage2-desktop/check-native.py "$parallel_art" \
            "$parallel_art/disk.img" --boot-bin-dir "$bin" --cpus "$cpu_count" --smp-parallel
    done
    for cpu_count in 2 4; do
        parallel_art="$art/native-ymm-$cpu_count"
        mkdir -p "$parallel_art"
        cp build/native-test/disk.img "$parallel_art/disk.img"
        run_check "native-ymm-$cpu_count" python3 tests/stage2-desktop/check-native.py "$parallel_art" \
            "$parallel_art/disk.img" --boot-bin-dir "$bin" --cpus "$cpu_count" --ymm
    done
    mkdir -p "$art/native-directory-copy"
    cp build/native-test/disk.img "$art/native-directory-copy/disk.img"
    run_check native-directory-copy python3 tests/stage2-desktop/check-native.py \
        "$art/native-directory-copy" "$art/native-directory-copy/disk.img" \
        --boot-bin-dir "$bin" --directory-copy
    run_check ide python3 tests/stage2-desktop/check-ata.py --bin-dir "$bin"
    run_check ide-slow python3 tests/stage2-desktop/check-ata.py --bin-dir "$bin" --slow-ide
    run_check ide-dma-recovery python3 tests/stage2-desktop/check-ata.py --bin-dir "$bin" --dma-recovery
    run_check battery python3 tests/stage2-desktop/check-battery.py --bin-dir "$bin"
    run_check apm python3 tests/stage2-desktop/check-apm.py --bin-dir "$bin"
    run_check apm-faults python3 tests/stage2-desktop/check-apm.py --bin-dir "$bin" --faults
    run_check hdd-info python3 tests/stage2-desktop/check-hddinfo.py "$art/hdd-info" --bin-dir "$bin"
    run_check hdd-smart python3 tests/stage2-desktop/check-hddinfo.py "$art/hdd-smart" --bin-dir "$bin" --live
    run_check hdd-smart-reject python3 tests/stage2-desktop/check-hddinfo.py "$art/hdd-smart-reject" --bin-dir "$bin" --live --reject-sata-change
    run_check ext python3 tests/stage2-desktop/check-ext.py --bin-dir "$bin"
    run_check exfat python3 tests/stage2-desktop/check-exfat.py --bin-dir "$bin"
    run_check volume-label python3 tests/stage2-desktop/check-volume-label.py --bin-dir "$bin"
    run_check xfs python3 tests/stage2-desktop/check-xfs.py --bin-dir "$bin"
    run_check ebr python3 tests/stage2-desktop/check-ata.py --bin-dir "$bin" --ebr
    run_check multi-disk python3 tests/stage2-desktop/check-ata.py --bin-dir "$bin" --multiple
    run_check multi-virtio python3 tests/stage2-desktop/check-virtio-disks.py --bin-dir "$bin"
    run_check multi-virtio-external python3 tests/stage2-desktop/check-virtio-disks.py --bin-dir "$bin" --external
    run_check modern-virtio-external python3 tests/stage2-desktop/check-virtio-disks.py --bin-dir "$bin" --external --transport modern
    run_check mixed-virtio python3 tests/stage2-desktop/check-virtio-disks.py --bin-dir "$bin" --transport mixed
    run_check multi-ahci python3 tests/stage2-desktop/check-ata.py --bin-dir "$bin" --multiple --ahci
    run_check ahci python3 tests/stage2-desktop/check-ata.py --bin-dir "$bin" --ahci --external
    run_check ahci-no-ncq python3 tests/stage2-desktop/check-ata.py --bin-dir "$bin" --ahci --external --no-ncq
    run_check ahci-boot python3 tests/stage2-desktop/check-ahci-boot.py --bin-dir "$bin"
    run_check ahci-hotplug python3 tests/stage2-desktop/check-ahci-hotplug.py "$art/ahci-hotplug" --bin-dir "$bin"
    run_check sdhci python3 tests/stage2-desktop/check-sdhci.py --bin-dir "$bin"
    run_check nvme python3 tests/stage2-desktop/check-nvme.py --bin-dir "$bin"
    run_check nvme-recovery python3 tests/stage2-desktop/check-nvme-recovery.py --bin-dir "$bin"
    run_check gpt python3 tests/stage2-desktop/check-ata.py --bin-dir "$bin" --ahci --external --gpt
    run_check library-stage-high python3 -B tests/stage2-desktop/check-library-large.py --bin-dir "$bin" --audit-high
    run_check rdsave python3 -B tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 rdsave rdsave-no-image
}

run_qemu_platform() {
    run_payload_check install-efi python3 tests/stage2-desktop/check-install-uefi.py --bin-dir "$bin" --qemu
    run_check serial python3 tests/stage2-desktop/check-serial.py --bin-dir "$bin"
    run_check serial-usb python3 tests/stage2-desktop/check-serial.py --bin-dir "$bin" --usb
    run_check serial-acm python3 tests/stage2-desktop/check-serial.py --acm-fixture
    run_check serial-uart python3 tests/stage2-desktop/check-serial.py --uart-fixture
    run_check serial-ftdi-models python3 tests/stage2-desktop/check-serial.py --ftdi-fixture
    run_check ft232cc python3 tests/stage2-desktop/check-ft232cc.py --bin-dir "$bin"
    run_check serial-rx-event python3 tests/stage2-desktop/check-serial-event.py --bin-dir "$bin"
    run_check serial-usb-rx-event python3 tests/stage2-desktop/check-serial-event.py --bin-dir "$bin" --usb
    run_check serial-kterm python3 tests/stage2-desktop/check-serial.py --bin-dir "$bin" --kterm
    run_check serial-kterm-usb python3 tests/stage2-desktop/check-serial.py --bin-dir "$bin" --kterm --usb
    run_check serial-rtdata python3 tests/stage2-desktop/check-serial.py --bin-dir "$bin" --rtdata
    run_check serial-terminal python3 tests/stage2-desktop/check-serial.py --bin-dir "$bin" --terminal
    run_check serial-usb-secondary python3 tests/stage2-desktop/check-serial.py --bin-dir "$bin" --usb --terminal --secondary
    run_check serial-usb-terminal python3 tests/stage2-desktop/check-serial.py --bin-dir "$bin" --usb --terminal
    run_check mpu401 python3 tests/stage2-desktop/check-mpu401.py --bin-dir "$bin"
    run_check thermals python3 tests/stage2-cpu/check-thermal.py
    run_check amdtemp python3 tests/stage2-desktop/check-amdtemp.py --bin-dir "$bin"
    run_check hardware python3 tests/stage2-desktop/check-hardware-boot.py "$art/hardware" --bin-dir "$bin"
    run_check irq-pending python3 tests/stage2-desktop/check-irq-pending.py --bin-dir "$bin"
    run_check smp python3 tests/stage2-desktop/check-smp.py "$art/smp" --bin-dir "$bin"
    run_check coretemp python3 tests/stage2-desktop/check-coretemp.py --bin-dir "$bin"
    run_check smp-scale python3 tests/stage2-desktop/check-smp.py "$art/smp-scale" --bin-dir "$bin" --cpus 32
    run_check gop python3 tests/stage2-desktop/check-gop-scanout.py "$art/gop" --bin-dir "$bin"
    run_check gop-avx2 python3 -B tests/stage2-desktop/check-gop-avx2.py --bin-dir "$bin"
    run_check refresh-screen python3 tests/stage2-desktop/check-refresh-screen.py --bin-dir "$bin"
    run_check frame-slice python3 tests/stage2-desktop/check-frame-slice.py --bin-dir "$bin"
    run_check tlb-trim python3 -B tests/stage2-desktop/check-tlb-trim.py --bin-dir "$bin"
    run_check pit-latency python3 tests/stage2-desktop/check-cpuspeed.py --bin-dir "$bin" --pit-latency
    mkdir -p "$art/diagnostic"
    cp build/fs-v1/disk-big.img "$art/diagnostic/disk.img"
    run_check diagnostic python3 tools/run-qemu-debug.py --no-freeze --display none \
        --disk "$art/diagnostic/disk.img" --art-dir "$art/diagnostic" --fs --fsprobe
}

run_qemu_network() {
    run_check ktcc-network python3 tests/stage2-desktop/check-ktcc-network.py --bin-dir "$bin"
    run_check ktcc-stream-scan python3 tests/stage2-desktop/check-ktcc-stream-scan.py --bin-dir "$bin"
    run_check hwprobe python3 tests/stage2-desktop/check-hwprobe.py --bin-dir "$bin"
    run_check intel-cfl python3 tests/stage2-desktop/check-intel-cfl.py --bin-dir "$bin"
    run_check nec8-inventory python3 tests/stage2-desktop/check-nec8-inventory.py
    run_check ktcc-http python3 tests/stage2-desktop/check-ktcc-http.py --bin-dir "$bin"
    run_check network python3 tests/stage2-desktop/check-network.py "$art/network" --bin-dir "$bin" --config
    run_check usb-rndis python3 tests/stage2-desktop/check-network.py "$art/usb-rndis" --bin-dir "$bin" --nic usb-net
    run_check usb-ecm python3 tests/stage2-desktop/check-network.py "$art/usb-ecm" --bin-dir "$bin" --nic usb-ecm
    run_check usb-ncm python3 tests/stage2-desktop/check-network.py --ncm-fixture
    run_check virtio-net-modern python3 tests/stage2-desktop/check-network.py "$art/net-modern" --bin-dir "$bin" \
        --nic virtio-net-pci-non-transitional --config
    run_check virtio-net-modern-dhcp python3 tests/stage2-desktop/check-network.py "$art/net-modern-dhcp" --bin-dir "$bin" \
        --nic virtio-net-pci-non-transitional --dhcp
    run_check tcp-active python3 tests/stage2-desktop/check-network.py "$art/tcp-active" --bin-dir "$bin" --tcp
    run_check tcp-listen python3 tests/stage2-desktop/check-network.py "$art/tcp-listen" --bin-dir "$bin" --listen
    run_check socket-servers python3 tests/stage2-desktop/check-socket-servers.py --bin-dir "$bin"
    run_check whois python3 tests/stage2-desktop/check-whois.py --bin-dir "$bin"
    run_check tracert python3 tests/stage2-desktop/check-tracert.py --bin-dir "$bin"
    run_check sntp python3 tests/stage2-desktop/check-network.py "$art/sntp" --bin-dir "$bin" --sntp
    run_check dhcp python3 tests/stage2-desktop/check-network.py "$art/dhcp" --bin-dir "$bin" --dhcp
    run_check dhcp-boot python3 tests/stage2-desktop/check-dhcp-boot.py --bin-dir "$bin"
    run_check network-paths python3 -B tests/stage2-desktop/check-network-paths.py --bin-dir "$bin"
    run_check zeroconf python3 tests/stage2-desktop/check-zeroconf.py --bin-dir "$bin"
    run_check dhcp-renew python3 tests/stage2-desktop/check-dhcp-renew.py --bin-dir "$bin"
    run_check ftpd python3 tests/stage2-desktop/check-ftpd.py "$art/ftpd" --bin-dir "$bin"
    run_check rtl8139-cplus python3 tests/stage2-desktop/check-network.py "$art/rtl8139-cplus" --bin-dir "$bin" --nic rtl8139 --config
    run_check rtl8139-legacy python3 tests/stage2-desktop/check-rtl8139-legacy.py --bin-dir "$bin"
    run_check rtl8169 python3 tests/stage2-desktop/check-rtl8169.py --bin-dir "$bin"
    run_check rtl8168 python3 tests/stage2-desktop/check-rtl8168.py --bin-dir "$bin"
    run_check rtl8139-tx python3 tests/stage2-desktop/check-rtl8139-tx.py --bin-dir "$bin"
    run_check rtl8029-bus python3 tests/stage2-desktop/check-rtl8029.py --bin-dir "$bin"
    run_check intel-rings python3 tests/stage2-desktop/check-intel-rings.py --bin-dir "$bin"
    run_check intel-pro100-mdi python3 tests/stage2-desktop/check-i8255x.py --bin-dir "$bin"
    run_check intel-pro100-82557 python3 tests/stage2-desktop/check-i8255x.py --bin-dir "$bin" --nic i82557a
    run_check r6040 python3 tests/stage2-desktop/check-r6040.py --bin-dir "$bin"
    run_check mtd80x python3 tests/stage2-desktop/check-mtd80x.py --bin-dir "$bin"
    run_check sis900 python3 tests/stage2-desktop/check-sis900.py --bin-dir "$bin"
    run_check pcnet-variants python3 tests/stage2-desktop/check-pcnet.py --bin-dir "$bin"
    run_check forcedeth python3 tests/stage2-desktop/check-forcedeth.py --bin-dir "$bin"
    run_check rhine python3 tests/stage2-desktop/check-rhine.py --bin-dir "$bin"
    run_check ar81xx python3 tests/stage2-desktop/check-ar81xx.py --bin-dir "$bin"
    run_check 3c59x python3 tests/stage2-desktop/check-3c59x.py --bin-dir "$bin"
    run_check tulip python3 tests/stage2-desktop/check-network.py "$art/tulip" --bin-dir "$bin" --nic tulip --config
    run_check dec21x4x python3 tests/stage2-desktop/check-dec21x4x.py --bin-dir "$bin"
    run_check dec21140 python3 tests/stage2-desktop/check-dec21140.py --bin-dir "$bin"
    run_check tulip-direct python3 tests/stage2-desktop/check-tulip-direct.py --bin-dir "$bin"
    run_check tulip-pnic python3 tests/stage2-desktop/check-tulip-pnic.py --bin-dir "$bin"
    run_check tulip-macronix python3 tests/stage2-desktop/check-tulip-macronix.py --bin-dir "$bin"
    run_check intel-82574 python3 tests/stage2-desktop/check-network.py "$art/intel-82574" --bin-dir "$bin" --nic e1000e --config --require-msi
    run_check intel-82576 python3 tests/stage2-desktop/check-network.py "$art/intel-82576" --bin-dir "$bin" --nic igb --config --require-msi
    run_check intel-fiber python3 tests/stage2-desktop/check-intel-fiber.py --bin-dir "$bin"
    run_check intel-copper python3 tests/stage2-desktop/check-intel-copper.py --bin-dir "$bin"
    run_check intel-i218 python3 tests/stage2-desktop/check-intel-i218.py --bin-dir "$bin"
    run_check intel-i219 python3 tests/stage2-desktop/check-intel-i218.py --bin-dir "$bin" --i219
    run_check ping python3 tests/stage2-desktop/check-ping.py --bin-dir "$bin"
    run_check pppoe python3 tests/stage2-desktop/check-pppoe.py --bin-dir "$bin"
    run_check ktcc-tls-client python3 -B tests/stage2-desktop/check-ktcc-tls-client.py --bin-dir "$bin"
}

case ${1:-} in
    host)
        run_check mcities-host python3 user/mcities/check.py
        run_check sstartrek-host python3 user/sstartrek/check.py
        run_check pyexample-host python3 user/pyexample/check.py
        run_check hunter-host python3 user/hunter/check.py
        run_check cnc-control-host python3 user/cnc_control/check.py
        run_check whowtbam-host python3 user/whowtbam/check.py
        run_check mario2-host python3 user/mario2/check.py
        run_check goexample-host python3 user/goexample/check.py
        run_check search-native python3 -B user/search/check.py
        run_check mousecfg-native python3 -B user/mousecfg/check.py
        run_check clipview-native python3 -B user/clipview/check.py
        run_check webview-history-native python3 -B user/webview/check.py
        run_check sysmon-native python3 -B user/sysmon/check.py
        run_check tmpdisk-native python3 -B user/tmpdisk/check.py
        run_check meforth-native python3 -B user/meforth/check.py
        run_check dl-native python3 -B user/dl/check.py
        run_check osupdate-native python3 -B user/osupdate/check.py
        run_check iconedit-native python3 -B user/iconedit/check.py
        run_check liza-native python3 -B user/liza/check.py
        run_check notes-native python3 -B user/notes/check.py
        run_check scc-native python3 -B user/scc/check.py
        run_check bbench-native python3 -B user/bbench/check.py
        run_check reshare-native python3 -B user/reshare/check.py
        run_check armdemo-native python3 -B user/armdemo/check.py
        run_check dicty-native python3 -B user/dicty/check.py
        run_check kernprobe-native python3 -B user/kernprobe/check.py
        run_check quark-native python3 -B user/quark/check.py
        run_check rb-native python3 -B user/rb/check.py
        run_check sdkhello-native python3 -B user/sdkhello/check.py
        run_check brainfuck-native python3 -B user/brainfuck/check.py
        run_check allocdemo-native python3 -B user/allocdemo/check.py
        run_check format-native python3 -B user/format/check.py
        run_check chip8_model python3 tests/stage2-app/chip8_model.py
        run_check image-runs python3 tests/stage2-blk/check-image-runs.py
        run_check native-fasm python3 tests/stage2-app/check-native-fasm.py
        fork=${FASM2_DIR:-"$PWD/../fasm2"}
        run_check sntp-native python3 tests/stage2-desktop/check-sntp-host.py
        run_check acpinfo-native env INCLUDE="$fork/include" python3 tests/stage2-desktop/check-acpinfo.py \
            "${FASMG:-$fork/build/fasm2-bootstrap/fasmg-macos-x64}"
        run_check pci-resources-native env INCLUDE="$fork/include" python3 tests/stage2-desktop/check-pci-resources.py \
            "${FASMG:-$fork/build/fasm2-bootstrap/fasmg-macos-x64}"
        run_check pci-topology-native env INCLUDE="$fork/include" python3 tests/stage2-desktop/check-pci-topology.py \
            "${FASMG:-$fork/build/fasm2-bootstrap/fasmg-macos-x64}"
        run_check hot-angles-native bash -c '
            "${CLANG:-clang}" -O2 -fsanitize=address,undefined -fno-sanitize-recover=all user/ha/check.c -o "$1/ha-model" &&
                "$1/ha-model"
        ' _ "$art"
        run_check docky-native bash -c '
            "${CLANG:-clang}" -O2 -fsanitize=address,undefined -fno-sanitize-recover=all user/docky/check.c -o "$1/docky-model" &&
                "$1/docky-model"
        ' _ "$art"
        run_check synergyc-native bash -c '
            "${CLANG:-clang}" -O2 -fsanitize=address,undefined -fno-sanitize-recover=all user/synergyc/check.c -o "$1/synergyc-model" &&
                "$1/synergyc-model"
        ' _ "$art"
        run_check network-lib-native bash -c '
            "${CLANG:-clang}" -O2 -fsanitize=address,undefined -fno-sanitize-recover=all user/network/check.c -o "$1/network-lib-model" &&
                "$1/network-lib-model"
        ' _ "$art"
        run_check eolite-native python3 -B user/eolite/check.py
        run_check kfm2-native python3 -B user/kfm2/check.py
        run_check kfar-native python3 tests/stage2-desktop/check-kfar.py
        run_check str-double-native env INCLUDE="$fork/include" python3 tests/stage2-desktop/check-str-double.py \
            "${FASMG:-$fork/build/fasm2-bootstrap/fasmg-macos-x64}"
        run_check mtdbg-native env INCLUDE="$fork/include" python3 tests/stage2-desktop/check-mtdbg.py \
            "${FASMG:-$fork/build/fasm2-bootstrap/fasmg-macos-x64}"
        run_check kfar-zip-native env INCLUDE="$fork/include" python3 tests/stage2-desktop/check-kfar-zip.py \
            "${FASMG:-$fork/build/fasm2-bootstrap/fasmg-macos-x64}"
        run_check menu-native env INCLUDE="$fork/include" python3 tests/stage2-desktop/check-menu.py \
            "${FASMG:-$fork/build/fasm2-bootstrap/fasmg-macos-x64}"
        run_check usb1-periodic-native env INCLUDE="$fork/include" python3 tests/stage2-desktop/check-usb1-periodic.py \
            "${FASMG:-$fork/build/fasm2-bootstrap/fasmg-macos-x64}"
        run_check ehci-transfer-native env INCLUDE="$fork/include" python3 tests/stage2-desktop/check-ehci-transfer.py \
            "${FASMG:-$fork/build/fasm2-bootstrap/fasmg-macos-x64}"
        run_check hda-pci-native env INCLUDE="$fork/include" python3 tests/stage2-desktop/check-hda-pci.py \
            "${FASMG:-$fork/build/fasm2-bootstrap/fasmg-macos-x64}"
        run_check es1371-native env INCLUDE="$fork/include" python3 tests/stage2-desktop/check-es1371.py \
            "${FASMG:-$fork/build/fasm2-bootstrap/fasmg-macos-x64}"
        run_check pci-intx-native env INCLUDE="$fork/include" python3 tests/stage2-desktop/check-pci-intx.py \
            "${FASMG:-$fork/build/fasm2-bootstrap/fasmg-macos-x64}"
        run_check battery-native env INCLUDE="$fork/include" python3 tests/stage2-desktop/check-battery.py \
            --host-only --assembler "${FASMG:-$fork/build/fasm2-bootstrap/fasmg-macos-x64}"
        run_check webview-http env INCLUDE="$fork/include" python3 tests/stage2-desktop/check-http-proxy.py \
            "${FASMG:-$fork/build/fasm2-bootstrap/fasmg-macos-x64}"
        run_check webview-text env INCLUDE="$fork/include" python3 tests/stage2-desktop/check-webview-text.py \
            "${FASMG:-$fork/build/fasm2-bootstrap/fasmg-macos-x64}"
        run_check shell-path bash -c '
            "${CC:-cc}" -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/shell-path.c -o "$1/shell-path" &&
                "$1/shell-path"
        ' _ "$art"
        run_check resize-client bash -c '
            "${CC:-cc}" -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/resize-client.c -o "$1/resize-client" &&
                "$1/resize-client"
        ' _ "$art"
        run_check dicty-model bash -c '
            "${CC:-cc}" -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/dicty-model.c -o "$1/dicty-model" &&
                "$1/dicty-model"
        ' _ "$art"
        run_check cnc-document bash -c '
            "${CC:-cc}" -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/cnc-document.c -o "$1/cnc-document" &&
                "$1/cnc-document"
        ' _ "$art"
        run_check vox-tgl-mesh bash -c '
            "${CC:-cc}" -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/vox-tgl.c -o "$1/vox-tgl" &&
                "$1/vox-tgl" user/voxel/models/*.vox
        ' _ "$art"
        run_check log-el-model bash -c '
            "${CC:-cc}" -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/log-el.c -o "$1/log-el" &&
                "$1/log-el" user/log_el/examples/*.txt
        ' _ "$art"
        run_check img-transform bash -c '
            "${CC:-cc}" -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/img-transform.c -o "$1/img-transform" &&
                "$1/img-transform"
        ' _ "$art"
        run_check vox-mover bash -c '
            "${CC:-cc}" -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/vox-mover.c -o "$1/vox-mover" &&
                "$1/vox-mover" user/voxel/models/*.vox
        ' _ "$art"
        run_check vox-creator bash -c '
            "${CC:-cc}" -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/vox-creator.c -o "$1/vox-creator" &&
                "$1/vox-creator"
        ' _ "$art"
        run_check voxel-layout bash -c '
            "${CC:-cc}" -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/voxel-layout.c -o "$1/voxel-layout" &&
                "$1/voxel-layout"
        ' _ "$art"
        run_check voxel-model bash -c '
            "${CC:-cc}" -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/voxel-model.c -o "$1/voxel-model" &&
                "$1/voxel-model" user/voxel/models/*.vox
        ' _ "$art"
        run_check info3ds-model bash -c '
            "${CC:-cc}" -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/info3ds-model.c -o "$1/info3ds-model" &&
                "$1/info3ds-model" user/view3ds/house.3ds user/view3ds/models/*
        ' _ "$art"
        run_check file-navigation-model bash -c '
            "${CC:-cc}" -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/file-navigation-host.c -o "$1/file-navigation-model" &&
                "$1/file-navigation-model"
        ' _ "$art"
        run_check shell-list python3 -B tests/stage2-desktop/shell_host.py list
        run_check shell-files python3 -B tests/stage2-desktop/shell_host.py files
        run_check kfm-batch-model bash -c '
            linker=-Wl,--gc-sections
            if [[ $(uname -s) == Darwin ]]; then linker=-Wl,-dead_strip; fi
            "${CC:-cc}" -std=c11 -O2 -Wall -Wextra -Werror -ffunction-sections -fdata-sections "$linker" \
                tests/stage2-desktop/kfm-batch-host.c -o "$1/kfm-batch-model" &&
                "$1/kfm-batch-model"
        ' _ "$art"
        run_check files-edit-model bash -c '
            linker=-Wl,--gc-sections
            if [[ $(uname -s) == Darwin ]]; then linker=-Wl,-dead_strip; fi
            "${CC:-cc}" -std=c11 -O2 -Wall -Wextra -Werror -ffunction-sections -fdata-sections "$linker" \
                tests/stage2-desktop/files-edit-host.c -o "$1/files-edit-model" &&
                "$1/files-edit-model"
        ' _ "$art"
        run_check files-batch-model bash -c '
            linker=-Wl,--gc-sections
            if [[ $(uname -s) == Darwin ]]; then linker=-Wl,-dead_strip; fi
            "${CC:-cc}" -std=c11 -O2 -Wall -Wextra -Werror -ffunction-sections -fdata-sections "$linker" \
                tests/stage2-desktop/files-batch-host.c -o "$1/files-batch-model" &&
                "$1/files-batch-model"
        ' _ "$art"
        run_check fnav-model bash -c '
            linker=-Wl,--gc-sections
            if [[ $(uname -s) == Darwin ]]; then linker=-Wl,-dead_strip; fi
            "${CC:-cc}" -std=c11 -O2 -Wall -Wextra -Werror -ffunction-sections -fdata-sections "$linker" \
                tests/stage2-desktop/fnav-host.c -o "$1/fnav-model" &&
                "$1/fnav-model"
        ' _ "$art"
        run_check hid-pointer-model bash -c '
            "${CC:-cc}" -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/hid-pointer-host.c -o "$1/hid-pointer-model" &&
                "$1/hid-pointer-model"
        ' _ "$art"
        run_check dl-timing python3 tests/stage2-desktop/check-dl-timing.py
        run_check midamp-timebase bash -c '
            "${CC:-cc}" -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/midamp-timebase.c -o "$1/midamp-timebase" &&
                "$1/midamp-timebase"
        ' _ "$art"
        pending=()
        for check in tests/stage2-*/check.py; do
            select_check || continue
            suite=$(basename "$(dirname "$check")")
            (
                status=0
                run_selected "$suite" python3 "$check" --out "$art/$suite"
                exit "$status"
            ) &
            pending+=("$!")
            if (( ${#pending[@]} == 4 )); then
                wait_host_slot
            fi
        done
        for pid in "${pending[@]}"; do
            wait "$pid" || status=1
        done
        for check in tests/stage2-blk/virtqueue_model.py \
                     tests/stage2-fs/fat32_model.py tests/stage2-desktop/check-wallpaper.py \
                     tests/stage2-fb/check-gui-judge.py tools/test-boot-contract-checker.py; do
            run_check "$(basename "$check" .py)" python3 "$check"
        done
        run_check boot-contract python3 tools/check-boot-contract.py --artifact "$bin/BOOTX64.EFI"
        run_check vmode-timing python3 -B tests/stage2-desktop/check-vmode-timing.py
        run_check desktop-size python3 tests/stage2-fs/check-desktop-size.py
        run_payload_check image python3 tests/stage2-desktop/check-ventoy-image.py --bin-dir "$bin"
        ;;
    qemu)
        run_qemu_desktop
        run_qemu_storage
        run_qemu_platform
        run_qemu_network
        ;;
    qemu-desktop)
        run_qemu_desktop
        ;;
    qemu-storage)
        run_qemu_storage
        ;;
    qemu-platform)
        run_qemu_platform
        ;;
    qemu-network)
        run_qemu_network
        ;;
    *)
        printf 'Usage: bash tools/check-ci.sh {host|qemu|qemu-desktop|qemu-storage|qemu-platform|qemu-network}\n' >&2
        exit 2
        ;;
esac

exit "$status"
