;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; GUI-G1 framebuffer video: linear framebuffer handover, 32bpp BGRX
;; primitives, 8x16 ASCII text and the frozen self test pattern.
;;
;; This file is the single aggregation point of the module. It emits
;; nothing but the code and the data of the sub files, in this order:
;;
;;   api.inc      private copy of the contract and the pattern spec
;;   drivers/video/gop-framebuffer.inc  GOP handover and MMIO mapping
;;   draw.inc     putpixel / fill_rect / blit_rect and their helpers
;;   text.inc     video_puts, the clipped 8x16 text renderer
;;   font.inc     the constant ASCII font subset, 1520 bytes
;;   selftest.inc the frozen deterministic pattern
;;   drivers/video/virtio-gpu.inc  desktop scanout and PCI control queue
;;   data.inc     every mutable byte, 4 KiB aligned at both ends
;;
;; data.inc must stay last: it ends on a page boundary and no code may
;; follow it, so a loader can map the block read write without dragging
;; instructions into the mapping.
;;
;; The GOP handover uses the MMIO mapper. The regular desktop scanout
;; also uses the PCI config accessors, PMM and VMM.
;; It does not call the console or the serial port and never panics:
;; every unexpected condition is an EAX status of the public entries.
;;
;; Standalone assembly (this is what the layout tests do) sets
;; VIDEO_HOSTED and supplies the origin; a kernel include leaves both
;; alone. The .inc files carry no org and no use64 of their own.
;;

if ~ defined VIDEO_HOSTED
        format binary
        use64
        org 0xFFFFFFFF80000000
end if

include 'api.inc'

include '../drivers/video/gop-framebuffer.inc'
include 'draw.inc'
include 'text.inc'
include 'font.inc'
include 'selftest.inc'
if defined K64_RUNTIME
include '../../user/common/display-mode.inc'
video_canvas_ptr equ video_fb_state + VIDEO_FB_STATE.fb_va
video_canvas_stride equ video_fb_state + VIDEO_FB_STATE.stride
include 'canvas.inc'
include 'scanout.inc'
include 'damage.inc'
include 'frame-clock.inc'
include 'gop-update.inc'
include 'parallel.inc'
include '../drivers/video/virtio-gpu.inc'
include '../drivers/video/intel-cfl.inc'
include 'display-mode.inc'
end if
include 'data.inc'
