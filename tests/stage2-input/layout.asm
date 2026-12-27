;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; Shared key, pointer and IOAPIC layout in the smoke kernel.
;; INPUT_PROBE_ORG selects the link base; check.py assembles the probe
;; twice, once at 0 for byte offsets and once at the kernel base to
;; prove the module links high with the same internal layout.
;;
;; The manifest sits after input.asm: the module's own end assertion
;; runs at its include site and the data block is still the last module
;; byte. The manifest is a fixed list of qwords in the order check.py
;; expects; the magic and the entry count are checked before anything
;; else is read.
;;

use64

if defined INPUT_PROBE_ORG
        org INPUT_PROBE_ORG
else
        org 0
end if

include '../../kernel/cpu/cpu.asm'

MM_HOSTED = 1
include '../../kernel/mm/mm.asm'

include '../../kernel/irq/irq.asm'

INPUT_HOSTED = 1
include '../../kernel/input/input.asm'

; ------------------------------------------------------------------
; manifest, fixed order, read by check.py
; ------------------------------------------------------------------

align 8
input_probe:
        dq      'K64INPP1'                  ; magic
        dq      2                           ; manifest version
        dq      input_code_start
        dq      input_code_end
        dq      input_data_start
        dq      input_data_end
        dq      input_init
        dq      input_ioapic_read
        dq      input_ioapic_write
        dq      input_ioapic_bringup
        dq      input_key
        dq      input_pointer
        dq      input_test_pointer_poll
        dq      input_test_key
        dq      input_test_pointer
        dq      input_selftest
        dq      input_keymap
        dq      input_keymap_shift
        dq      input_state
        dq      input_test_selftest_mask
        dq      input_test_kbd_count
        dq      input_test_mouse_count
        dq      input_test_stage
        dq      input_test_pointer_request
        dq      input_test_mouse_buttons
        dq      input_ioapic_ver
        dq      input_ioapic_max
        dq      input_kbd_mods
        dq      input_kbd_used
        dq      input_kbd_drops
        dq      input_mouse_buttons
        dq      input_mouse_x
        dq      input_mouse_y
        dq      input_kbd_buf
        dq      msg_input_selftest
        dq      msg_input_nl
        dq      vmm_map_mmio
        dq      irq_sti_wait
        dq      INPUT_DEVICE_KEYBOARD
        dq      INPUT_DEVICE_POINTER
        dq      INPUT_KBD_CAP
        dq      INPUT_KBD_ENTRY
        dq      INPUT_IOAPIC_PA
        dq      INPUT_IOAPIC_VA
