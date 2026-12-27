;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2026. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; APP-v1 hosted program loader over the frozen FS-v1 fs API, task 115.
;;
;; This file is the single aggregation point of the module. It emits
;; nothing but the code and the data of the sub files, in this order:
;;
;;   api.inc      the frozen APP-v1 integration contract + cross checks
;;   app.inc      the four handlers, the loader, teardown and redraw
;;   selftest.inc the bring-up state and handler table shape gate
;;   data.inc     every mutable byte, 4 KiB aligned at both ends
;;
;; data.inc must stay last: it ends on a page boundary and no code may
;; follow it, so the foundation can map the region RW/NX without
;; dragging instructions into the mapping.
;;
;; The module needs cpu (frame layout, syscall/fault registration,
;; RSP0), mm (resolve, user mapper, allocator), fs (the kernel-internal
;; file calls), video (the draw primitives), desktop (cursor sync/place,
;; the frozen frame constants) and input/irq (the public evidence
;; labels, the IOAPIC helper) included first; the kernel and the
;; stage2-app probe both do. The program image is NOT embedded: it is
;; prebuilt by build_fasm2.sh into build/user-chip8/chip8.bin and put
;; onto the app disk image as /PROGRAMS/CHIP8.BIN by
;; tools/build-fat32-image.py --manifest.
;;
;; Standalone assembly sets APP_HOSTED and supplies the origin; a
;; kernel include leaves both alone.
;;

if ~ defined APP_HOSTED
        format binary
        org 0xFFFFFFFF80000000
end if

include 'api.inc'

if defined K64_RUNTIME
include 'image-segments.inc'
end if
include 'app.inc'
if defined K64_RUNTIME
include '../../user/common/system.inc'
include '../../user/common/thread-info.inc'
include '../../user/common/amd-thermal.inc'
include '../../user/common/notify.inc'
include '../../user/common/console.inc'
include '../../user/common/events.inc'
include '../../user/common/clipboard.inc'
include '../../user/common/screen.inc'
include '../../user/common/keypanel.inc'
include '../../user/common/input-session.inc'
include '../../user/common/network.inc'
include '../../user/common/pci.inc'
include '../../user/common/drivers.inc'
include '../../user/common/acpi-info.inc'
include '../../user/common/disk.inc'
include '../../user/common/battery.inc'
include '../../user/common/virtdisk.inc'
include '../../user/common/library.inc'
include '../../user/common/process.inc'
include '../../user/common/serial.inc'
include '../../user/common/futex.inc'
include 'tasks.inc'
include 'smp-sched.inc'
include 'events.inc'
include 'clipboard.inc'
include 'screen.inc'
include 'fullscreen.inc'
include 'disk.inc'
include 'keypanel.inc'
include 'input-session.inc'
include 'system.inc'
include 'drivers.inc'
include '../drivers/services.inc'
include '../drivers/inventory.inc'
include 'debuglog.inc'
include 'workspace.inc'
include 'process.inc'
include 'futex.inc'
include '../../user/common/shared-memory.inc'
include 'shared-memory.inc'
include 'shared-region.inc'
include '../../user/common/pipe.inc'
include 'pipe.inc'
include 'library.inc'
include 'console.inc'
include 'window.inc'
include 'window-shape.inc'
include 'cursor.inc'
include 'serial.inc'
include '../drivers/serial/uart-service.inc'
include '../net/net.inc'
end if
include 'selftest.inc'
include 'data.inc'

if $ <> app_data_end
        err 'nothing may follow the app data region'
end if
