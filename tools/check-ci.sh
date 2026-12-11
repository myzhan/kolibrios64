#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."

art=build/ci
bin=build/fasm2
mkdir -p "$art"
status=0

run_check() {
    local name=$1
    shift
    if "$@" >"$art/$name.log" 2>&1; then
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

case ${1:-} in
    host)
        run_check chip8_model python3 tests/stage2-app/chip8_model.py
        pending=()
        for check in tests/stage2-*/check.py; do
            suite=$(basename "$(dirname "$check")")
            (
                status=0
                run_check "$suite" python3 "$check" --out "$art/$suite"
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
        run_check image python3 tests/stage2-desktop/check-ventoy-image.py --bin-dir "$bin"
        ;;
    qemu)
        run_check desktop python3 tests/stage2-desktop/check-packaged-desktop.py "$art/desktop" --bin-dir "$bin" --resize
        run_check notify python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 notify thashview
        run_check colorref python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 1 colorref
        run_check asciivju python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 1 asciivju
        run_check graphics python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 iconedit imgf animage kiv-png kiv-jpeg zsea reshare scrv
        run_check xcf python3 tests/stage2-desktop/check-xcf.py --bin-dir "$bin"
        run_check kfm python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" kfm
        run_check ircc python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 1 ircc
        run_check midamp python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 1 midamp
        run_check tinypad-clipboard python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 3 classic clipboard tinypad
        run_check passwordgen python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 passwordgen passwordgen-no-rng
        run_check tinybasic python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 1 tinybasic
        run_check associations python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 1 associations
        run_check table python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 1 table
        run_check tmpdisk python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 1 tmpdisk
        run_check virtdisk python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 virtdisk virtdisk-iso
        run_check atapi python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 3 atapi-ide atapi-mixed atapi-tray appplus
        run_check optical-sessions python3 tests/stage2-desktop/check-optical-sessions.py --bin-dir "$bin"
        run_check hda python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 playnote-hda playnote-hda-ich9
        run_check hda-jack python3 tests/stage2-desktop/check-hda-jack.py --bin-dir "$bin"
        run_check sb16 python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 playnote-sb16 playnote-sb16-alt
        run_check es1370 python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" playnote-es1370
        run_check cmi8x38 python3 tests/stage2-desktop/check-cmi8x38.py --bin-dir "$bin"
        run_check sis-ac97 python3 tests/stage2-desktop/check-sis-ac97.py --bin-dir "$bin"
        run_check via-ac97 python3 tests/stage2-desktop/check-via-ac97.py --bin-dir "$bin"
        run_check fm801 python3 tests/stage2-desktop/check-fm801.py --bin-dir "$bin"
        run_check mp3info python3 tests/stage2-desktop/check-mp3info.py "$art/mp3info" --bin-dir "$bin"
        run_check ac97snd python3 tests/stage2-desktop/check-ac97snd.py "$art/ac97snd" --bin-dir "$bin"
        run_check pixie python3 tests/stage2-desktop/check-pixie.py --bin-dir "$bin"
        run_check fplay python3 tests/stage2-desktop/check-fplay.py --bin-dir "$bin"
        run_check fplay-mov python3 tests/stage2-desktop/check-fplay-mov.py --bin-dir "$bin"
        run_check fplay-avc python3 tests/stage2-desktop/check-fplay-avc.py --bin-dir "$bin"
        run_check fplay-fragments python3 tests/stage2-desktop/check-fplay-fragments.py --bin-dir "$bin"
        run_check fliplayer python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" fliplayer
        run_check long-paths python3 tests/stage2-desktop/check-long-paths.py --bin-dir "$bin"
        run_check volume python3 tests/stage2-desktop/check-volume.py "$art/volume" --bin-dir "$bin"
        run_check ntfs-delete python3 tests/stage2-desktop/check-ntfs.py --delete-only --bin-dir "$bin"
        mkdir -p "$art/native"
        cp build/native-test/disk.img "$art/native/disk.img"
        run_check native python3 tests/stage2-desktop/check-native.py "$art/native" \
            "$art/native/disk.img" --boot-bin-dir "$bin" --cpus 4
        mkdir -p "$art/native-library-sharing"
        cp build/native-test/disk.img "$art/native-library-sharing/disk.img"
        run_check native-library-sharing python3 tests/stage2-desktop/check-native.py "$art/native-library-sharing" \
            "$art/native-library-sharing/disk.img" --boot-bin-dir "$bin" --cpus 4 --library-sharing
        for cpu_count in 2 4; do
            parallel_art="$art/native-smp-parallel-$cpu_count"
            mkdir -p "$parallel_art"
            cp build/native-test/disk.img "$parallel_art/disk.img"
            run_check "native-smp-parallel-$cpu_count" python3 tests/stage2-desktop/check-native.py "$parallel_art" \
                "$parallel_art/disk.img" --boot-bin-dir "$bin" --cpus "$cpu_count" --smp-parallel
        done
        mkdir -p "$art/native-directory-copy"
        cp build/native-test/disk.img "$art/native-directory-copy/disk.img"
        run_check native-directory-copy python3 tests/stage2-desktop/check-native.py \
            "$art/native-directory-copy" "$art/native-directory-copy/disk.img" \
            --boot-bin-dir "$bin" --directory-copy
        run_check serial python3 tests/stage2-desktop/check-serial.py --bin-dir "$bin"
        run_check serial-usb python3 tests/stage2-desktop/check-serial.py --bin-dir "$bin" --usb
        run_check serial-acm python3 tests/stage2-desktop/check-serial.py --acm-fixture
        run_check serial-terminal python3 tests/stage2-desktop/check-serial.py --bin-dir "$bin" --terminal
        run_check thermals python3 tests/stage2-cpu/check-thermal.py
        run_check amdtemp python3 tests/stage2-desktop/check-amdtemp.py --bin-dir "$bin"
        run_check open-beep python3 tests/stage2-desktop/check-open-beep.py --bin-dir "$bin"
        run_check searchap python3 tests/stage2-desktop/check-searchap.py --bin-dir "$bin"
        run_check autorun python3 tests/stage2-desktop/check-autorun.py --bin-dir "$bin"
        run_check system-panel python3 tests/stage2-desktop/check-syspanel.py "$art/system-panel" --bin-dir "$bin"
        run_check hardware python3 tests/stage2-desktop/check-hardware-boot.py "$art/hardware" --bin-dir "$bin"
        run_check smp python3 tests/stage2-desktop/check-smp.py "$art/smp" --bin-dir "$bin"
        run_check tinfo python3 tests/stage2-desktop/check-tinfo.py --bin-dir "$bin"
        run_check window-control python3 tests/stage2-desktop/check-window-control.py --bin-dir "$bin"
        run_check window-shape python3 tests/stage2-desktop/check-window-shape.py --bin-dir "$bin"
        run_check sysmon python3 tests/stage2-desktop/check-sysmon.py --bin-dir "$bin"
        run_check console-board python3 tests/stage2-desktop/check-dbgboard.py --bin-dir "$bin"
        run_check shell-power python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 shell-poweroff shell-reboot
        run_check driver-inventory python3 tests/stage2-desktop/check-driver-inventory.py --bin-dir "$bin"
        run_check hot-angles python3 tests/stage2-desktop/check-hot-angles.py --bin-dir "$bin"
        run_check video-mode python3 tests/stage2-desktop/check-vmode.py --bin-dir "$bin"
        run_check dock python3 tests/stage2-desktop/check-dock.py --bin-dir "$bin"
        run_check taskbar python3 tests/stage2-desktop/check-taskbar.py --bin-dir "$bin"
        run_check taskbar-tray python3 tests/stage2-desktop/check-taskbar-tray.py --bin-dir "$bin"
        run_check keyboard-map python3 tests/stage2-desktop/check-keyboard-map.py --bin-dir "$bin"
        run_check keyboard-map-usb python3 tests/stage2-desktop/check-keyboard-map.py --usb --bin-dir "$bin"
        run_check input-tools python3 tests/stage2-desktop/check-input-tools.py --bin-dir "$bin"
        run_check ps2-explorer python3 tests/stage2-desktop/check-ps2-explorer.py --bin-dir "$bin"
        run_check ps2-dual-wheel python3 tests/stage2-desktop/check-ps2-explorer.py --legacy --bin-dir "$bin"
        run_check usb-pointer-reports python3 tests/stage2-desktop/check-ps2-explorer.py --usb-reports --bin-dir "$bin"
        run_check tinypad-scroll python3 tests/stage2-desktop/check-tinypad-scroll.py --bin-dir "$bin"
        run_check period python3 tests/stage2-desktop/check-period.py --bin-dir "$bin"
        run_check resize-file python3 tests/stage2-desktop/check-resize-file.py --bin-dir "$bin"
        run_check classic-hotkeys python3 tests/stage2-desktop/check-classic-hotkeys.py --bin-dir "$bin"
        run_check classic-hotkeys-usb python3 tests/stage2-desktop/check-classic-hotkeys.py --usb --bin-dir "$bin"
        run_check smp-scale python3 tests/stage2-desktop/check-smp.py "$art/smp-scale" --bin-dir "$bin" --cpus 32
        run_check gop python3 tests/stage2-desktop/check-gop-scanout.py "$art/gop" --bin-dir "$bin"
        run_check ide python3 tests/stage2-desktop/check-ata.py --bin-dir "$bin"
        run_check ide-dma-recovery python3 tests/stage2-desktop/check-ata.py --bin-dir "$bin" --dma-recovery
        run_check hdd-smart python3 tests/stage2-desktop/check-hddinfo.py "$art/hdd-smart" --bin-dir "$bin" --live
        run_check hdd-smart-reject python3 tests/stage2-desktop/check-hddinfo.py "$art/hdd-smart-reject" --bin-dir "$bin" --live --reject-sata-change
        run_check ext python3 tests/stage2-desktop/check-ext.py --bin-dir "$bin"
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
        run_check gpt python3 tests/stage2-desktop/check-ata.py --bin-dir "$bin" --ahci --external --gpt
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
        run_check sntp python3 tests/stage2-desktop/check-network.py "$art/sntp" --bin-dir "$bin" --sntp
        run_check dhcp python3 tests/stage2-desktop/check-network.py "$art/dhcp" --bin-dir "$bin" --dhcp
        run_check dhcp-boot python3 tests/stage2-desktop/check-dhcp-boot.py --bin-dir "$bin"
        run_check dhcp-renew python3 tests/stage2-desktop/check-dhcp-renew.py --bin-dir "$bin"
        run_check ftpd python3 tests/stage2-desktop/check-ftpd.py "$art/ftpd" --bin-dir "$bin"
        run_check rtl8139-cplus python3 tests/stage2-desktop/check-network.py "$art/rtl8139-cplus" --bin-dir "$bin" --nic rtl8139 --config
        run_check rtl8169 python3 tests/stage2-desktop/check-rtl8169.py --bin-dir "$bin"
        run_check rtl8168 python3 tests/stage2-desktop/check-rtl8168.py --bin-dir "$bin"
        run_check 3c59x python3 tests/stage2-desktop/check-3c59x.py --bin-dir "$bin"
        run_check tulip python3 tests/stage2-desktop/check-network.py "$art/tulip" --bin-dir "$bin" --nic tulip --config
        run_check dec21x4x python3 tests/stage2-desktop/check-dec21x4x.py --bin-dir "$bin"
        run_check dec21140 python3 tests/stage2-desktop/check-dec21140.py --bin-dir "$bin"
        run_check intel-82574 python3 tests/stage2-desktop/check-network.py "$art/intel-82574" --bin-dir "$bin" --nic e1000e --config
        run_check intel-82576 python3 tests/stage2-desktop/check-network.py "$art/intel-82576" --bin-dir "$bin" --nic igb --config
        run_check intel-fiber python3 tests/stage2-desktop/check-intel-fiber.py --bin-dir "$bin"
        run_check intel-copper python3 tests/stage2-desktop/check-intel-copper.py --bin-dir "$bin"
        run_check intel-i218 python3 tests/stage2-desktop/check-intel-i218.py --bin-dir "$bin"
        mkdir -p "$art/diagnostic"
        cp build/fs-v1/disk-big.img "$art/diagnostic/disk.img"
        run_check diagnostic python3 tools/run-qemu-debug.py --no-freeze --display none \
            --disk "$art/diagnostic/disk.img" --art-dir "$art/diagnostic" --fs --fsprobe
        ;;
    *)
        printf 'Usage: bash tools/check-ci.sh {host|qemu}\n' >&2
        exit 2
        ;;
esac

exit "$status"
