;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; The keyboard IRQ handler and the frozen en_US set 1 key maps.
;;
;; input_keyboard_irq is called by irq_dispatch with RCX = frame
;; (unused) inside the interrupt frame: IF = 0, caller saved registers
;; only, no heap, no unbounded wait, no serial output, no EOI. One call
;; consumes at most one data byte.
;;
;; A masked RTE can leave a pending edge in the IOAPIC IRR that fires
;; right after the unmask; the handler therefore checks the 8042 OBF
;; first and ignores a delivery with an empty output buffer. That makes
;; the phantom harmless and keeps the counters honest.
;;
;; Source filter: status bit 5 (AUX) marks a mouse-sourced byte. The
;; keyboard leaf never consumes it: it returns without reading 0x60
;; and without touching any counter. The byte keeps OBF full, so the
;; 8042 keeps IRQ 12 asserted (a masked mouse RTE latches the edge in
;; the IOAPIC IRR and delivers it right after the unmask); the mouse
;; leaf consumes the byte on its own delivery. No edge is lost and no
;; byte is counted by the wrong stream, so the frozen counts derived
;; from the injection sequence stay exact under both streams live.
;;
;; Decoding: 0xE0 prefix state machine, the 0xE1 Pause prefix (the two
;; payload bytes are swallowed raw, never decoded as modifiers: E1 1D
;; would otherwise set CTRL), break bit 0x80, the modifier state
;; machine (LShift/RShift/Ctrl/Alt set-clear, Caps toggles on make),
;; then the en_US set 1 translation aligned with the 32 bit data32.inc
;; keymap/keymap_shift semantics. Every key event stores one
;; 16 byte buffer entry (ascii + raw scancode); extended keys store
;; raw | 0x100 with ascii 0. Read and write sequences index a ring. A
;; full ring drops new entries and counts each drop.
;;

input_keyboard_irq:
        i8042_read_irq_byte 0, .out
        inc     qword [input_test_kbd_count]
.decode:
        cmp     al, INPUT_SCANCODE_E1
        jne     .not_e1
        mov     qword [input_kbd_e1], 2 ; Pause: two payload bytes follow
        ret
.not_e1:
        cmp     qword [input_kbd_e1], 0
        je      .not_pause
        dec     qword [input_kbd_e1]
        ret                             ; swallowed raw, no modifier decode
.not_pause:
        cmp     al, INPUT_SCANCODE_E0
        jne     .not_prefix
        mov     qword [input_kbd_e0], 1
        ret
.not_prefix:
        movzx   r9d, al                 ; the raw set 1 code
        mov     r10, r9                 ; buffer raw value
        xor     r8d, r8d                ; buffer ascii value
        cmp     qword [input_kbd_e0], 0
if defined K64_RUNTIME
        je      .ps2
        mov     qword [input_kbd_e0],0
        or      r10d,INPUT_RAW_E0_FLAG
.ps2:
        mov     edx,1
        jmp     .sources
.usb:
        mov     r10d,edx
        movzx   r9d,dl
        xor     r8d,r8d
        mov     edx,2
.sources:
        ; Only physical Escape can revoke the active session. Releasing
        ; its held keys must precede decoding Escape with local modifiers.
        cmp     r10d,1
        jne     .combine
        cmp     qword [input_session_owner],0
        je      .combine
        push    rdx
        call    input_session_cancel
        pop     rdx
        mov     r10d,1
        mov     r9d,1
        xor     r8d,r8d
        jmp     .combine
.session:
        mov     r10d,edx
        movzx   r9d,dl
        xor     r8d,r8d
        mov     edx,4
.combine:
        ; Bits 0, 1, 2 track 8042, USB and the software session.
        lea     rcx,[input_key_sources]
        mov     eax,r10d
        and     eax,INPUT_RAW_E0_FLAG or 0x7f
        add     rcx,rax
        test    r9b,INPUT_SCANCODE_BREAK
        jnz     .source_break
        mov     al,[rcx]
        or      [rcx],dl
        test    al,al
        jz      .accepted
        test    al,dl
        jz      .out
        ; One repeat source, in priority order USB, 8042, session.
        cmp     dl,2
        je      .accepted
        test    al,2
        jnz     .out
        cmp     dl,1
        je      .accepted
        test    al,1
        jnz     .out
        jmp     .accepted
.source_break:
        not     dl
        and     [rcx],dl
        jnz     .out
.accepted:
        ; The ABI combines left and right Ctrl/Alt. A break on one side
        ; must leave the modifier active while the opposite side is down.
        mov     eax,r9d
        and     eax,0x7f
        cmp     eax,INPUT_SC_CTRL
        je      .ctrl_sources
        cmp     eax,INPUT_SC_ALT
        je      .alt_sources
        test    r10d,INPUT_RAW_E0_FLAG
        jnz     .store
        jmp     .plain
.ctrl_sources:
        mov     r11,[input_kbd_mods]
        mov     al,[input_key_sources+INPUT_SC_CTRL]
        or      al,[input_key_sources+INPUT_RAW_E0_FLAG+INPUT_SC_CTRL]
        jnz     .set_ctrl
        jmp     .clr_ctrl
.alt_sources:
        mov     r11,[input_kbd_mods]
        mov     al,[input_key_sources+INPUT_SC_ALT]
        or      al,[input_key_sources+INPUT_RAW_E0_FLAG+INPUT_SC_ALT]
        jnz     .set_alt
        jmp     .clr_alt
else
        je      .plain
        mov     qword [input_kbd_e0], 0
        or      r10, INPUT_RAW_E0_FLAG  ; extended key, ascii stays 0
        jmp     .store
end if
.plain:
        mov     r11, [input_kbd_mods]
if defined K64_RUNTIME
        cmp     r9d, 0x45
        jne     .not_num
        cmp     byte [desktop_hotkey_down+0x45],0
        jne     .store
        xor     r11, INPUT_MOD_NUM
        jmp     .mod_done
.not_num:
        cmp     r9d, 0x46
        jne     .not_scroll
        cmp     byte [desktop_hotkey_down + 0x46], 0
        jne     .store
        xor     r11, INPUT_MOD_SCROLL
        jmp     .mod_done
.not_scroll:
end if
        cmp     r9d, INPUT_SC_CAPS
        je      .caps
        cmp     r9d, INPUT_SC_LSHIFT
        je      .set_lshift
        cmp     r9d, INPUT_SC_LSHIFT or INPUT_SCANCODE_BREAK
        je      .clr_lshift
        cmp     r9d, INPUT_SC_RSHIFT
        je      .set_rshift
        cmp     r9d, INPUT_SC_RSHIFT or INPUT_SCANCODE_BREAK
        je      .clr_rshift
if ~ defined K64_RUNTIME
        cmp     r9d, INPUT_SC_CTRL
        je      .set_ctrl
        cmp     r9d, INPUT_SC_CTRL or INPUT_SCANCODE_BREAK
        je      .clr_ctrl
        cmp     r9d, INPUT_SC_ALT
        je      .set_alt
        cmp     r9d, INPUT_SC_ALT or INPUT_SCANCODE_BREAK
        je      .clr_alt
end if
        jmp     .key
.caps:
if defined K64_RUNTIME
        cmp     byte [desktop_hotkey_down + INPUT_SC_CAPS], 0
        jne     .store
end if
        xor     r11, INPUT_MOD_CAPS     ; toggle on make only
if defined K64_RUNTIME
        mov     byte [app_window_dirty],1
end if
        jmp     .mod_done
.set_lshift:
        or      r11, INPUT_MOD_LSHIFT
        jmp     .mod_done
.clr_lshift:
        and     r11, not INPUT_MOD_LSHIFT
        jmp     .mod_done
.set_rshift:
        or      r11, INPUT_MOD_RSHIFT
        jmp     .mod_done
.clr_rshift:
        and     r11, not INPUT_MOD_RSHIFT
        jmp     .mod_done
.set_ctrl:
        or      r11, INPUT_MOD_CTRL
        jmp     .mod_done
.clr_ctrl:
        and     r11, not INPUT_MOD_CTRL
        jmp     .mod_done
.set_alt:
        or      r11, INPUT_MOD_ALT
        jmp     .mod_done
.clr_alt:
        and     r11, not INPUT_MOD_ALT
.mod_done:
        mov     [input_kbd_mods], r11
        jmp     .store                  ; modifiers store ascii 0
.key:
        test    r9d, INPUT_SCANCODE_BREAK
        jnz     .store                  ; break: ascii 0, raw keeps 0x80
        ; make: translate through the active map
if defined K64_RUNTIME
        mov     r11,[input_kbd_mods]
        call    input_translate_layout
        jmp     .store
else
        lea     rax, [input_keymap]
        mov     r11, [input_kbd_mods]
        test    r11, INPUT_MOD_LSHIFT or INPUT_MOD_RSHIFT
        jz      .translate
        lea     rax, [input_keymap_shift]
.translate:
        movzx   r8d, byte [rax + r9]
        test    r11, INPUT_MOD_CAPS
        jz      .store
        ; caps lock flips the case of letters only
        mov     eax, r8d
        or      eax, 0x20
        sub     eax, 'a'
        cmp     eax, 25
        ja      .store
        xor     r8d, 0x20
end if
.store:
if defined K64_RUNTIME
        inc     qword [input_activity_sequence]
        call    desktop_hotkey_input
        jc      .out
        call    input_numpad_key
        jc      .out
        mov     al, [input_ps2_devices]
        or      al, [input_usb_devices]
        or      al, [i2c_online]
        test    al, INPUT_PS2_MOUSE
        jnz     .queue
        test    qword [input_kbd_mods], INPUT_MOD_ALT
        jz      .queue
        call    input_pointer_key
        jc      .out
.queue:
end if
        mov     rax, [input_kbd_used]
        sub     rax, [input_kbd_head]
        cmp     rax, INPUT_KBD_CAP
        jae     .drop
        jmp     input_publish_key
.drop:
        inc     qword [input_kbd_drops]
.out:
        ret

; Both physical input and the key panel publish here with interrupts off.
; The caller has reserved a slot. Keep the original 16-byte ABI unchanged.
input_publish_key:
if defined K64_RUNTIME
        mov     r11b,[input_kbd_mods]
.with_modifiers:
end if
        mov     rax, [input_kbd_used]
        input_kbd_slot
        lea     rdx, [input_kbd_buf]
        mov     [rdx + rax], r8
        mov     [rdx + rax + 8], r10
if defined K64_RUNTIME
        shr     eax,4
        mov     dl,byte [desktop_keyboard_layout]
        mov     [input_kbd_layout+rax],dl
        mov     byte [input_kbd_event_mods+rax*2],r11b
        mov     edx,eax
        call    input_side_modifiers
        mov     byte [input_kbd_event_mods+rdx*2+1],al
end if
        inc     qword [input_kbd_used]
        ret


; ------------------------------------------------------------------
if defined K64_RUNTIME
; EAX = physical sides for both the live query and queued key events.
; Read Super from the combined device sources. A desktop shortcut may
; consume its make without passing it to the menu gesture handler.
input_side_modifiers:
        mov     eax,[desktop_hotkey_mods]
        cmp     byte [input_key_sources+INPUT_RAW_E0_FLAG+0x5b],0
        je      .right
        or      eax,INPUT_SIDE_LWIN
.right:
        cmp     byte [input_key_sources+INPUT_RAW_E0_FLAG+0x5c],0
        je      .done
        or      eax,INPUT_SIDE_RWIN
.done:
        ret
end if

; the frozen en_US set 1 maps, 128 bytes each, indexed by the make
; code; 0 means "no ascii" (modifiers, function keys, unknown codes).
; Semantics follow the 32 bit data32.inc keymap/keymap_shift rows.
; ------------------------------------------------------------------

input_keymap:
        db 0, 27, '1234567890-=', 8, 9          ; 0x00..0x0F
        db 'qwertyuiop[]', 13, 0                ; 0x10..0x1D
        db 'asdfghjkl;', 39, 96, 0              ; 0x1E..0x2A
        db 92, 'zxcvbnm,./', 0                  ; 0x2B..0x36
        db '*', 0, ' ', 0                       ; 0x37..0x3A
        db 0, 0, 0, 0, 0, 0, 0, 0, 0, 0         ; 0x3B..0x44 F1..F10
        db 0, 0                                 ; 0x45..0x46
        db '789-456+1230.'                      ; 0x47..0x53 keypad
        db 0, 0, 0, 0, 0, 0                     ; 0x54..0x59
        db 0, 0, 0, 0, 0, 0, 0, 0, 0, 0         ; 0x5A..0x63
        db 0, 0, 0, 0, 0, 0, 0, 0, 0, 0         ; 0x64..0x6D
        db 0, 0, 0, 0, 0, 0, 0, 0, 0, 0         ; 0x6E..0x77
        db 0, 0, 0, 0, 0, 0, 0, 0               ; 0x78..0x7F
input_keymap_end:

input_keymap_shift:
        db 0, 27, '!@#$%^&*()_+', 8, 9          ; 0x00..0x0F
        db 'QWERTYUIOP{}', 13, 0                ; 0x10..0x1D
        db 'ASDFGHJKL:', 34, '~', 0             ; 0x1E..0x2A
        db '|ZXCVBNM<>?', 0                     ; 0x2B..0x36
        db '*', 0, ' ', 0                       ; 0x37..0x3A
        db 0, 0, 0, 0, 0, 0, 0, 0, 0, 0         ; 0x3B..0x44
        db 0, 0                                 ; 0x45..0x46
        db '789-456+1230.'                      ; 0x47..0x53 keypad
        db 0, 0, 0, 0, 0, 0                     ; 0x54..0x59
        db 0, 0, 0, 0, 0, 0, 0, 0, 0, 0         ; 0x5A..0x63
        db 0, 0, 0, 0, 0, 0, 0, 0, 0, 0         ; 0x64..0x6D
        db 0, 0, 0, 0, 0, 0, 0, 0, 0, 0         ; 0x6E..0x77
        db 0, 0, 0, 0, 0, 0, 0, 0               ; 0x78..0x7F
input_keymap_shift_end:

if input_keymap_end - input_keymap <> 128
        err 'the en_US key map must stay 128 bytes'
end if
if input_keymap_shift_end - input_keymap_shift <> 128
        err 'the en_US shift map must stay 128 bytes'
end if

if defined K64_RUNTIME
include '../../user/common/keyboard-layout.inc'
; R9D = plain Set 1 make code, R11D = effective modifiers, R8D = OEM byte.
; Stock layouts replace printable keyboard rows. Control keys and the
; keypad retain their native event contract, including zero for function keys.
input_translate_layout:
        mov     edx,[input_keymap_overrides]
        test    edx,edx
        jz      .stock
        test    r11d,INPUT_MOD_ALT
        jnz     .alt_selected
        test    dword [desktop_hotkey_mods],32
        jnz     .alt_selected
.custom_pair:
        xor     ecx,ecx
        test    r11d,INPUT_MOD_LSHIFT or INPUT_MOD_RSHIFT
        setnz   cl
        test    r11d,INPUT_MOD_CAPS
        jz      .custom_selected
        xor     ecx,1
.custom_selected:
        bt      edx,ecx
        jnc     .stock
        shl     ecx,7
        lea     rax,[input_custom_keymaps+rcx]
        movzx   r8d,byte [rax+r9]
        test    ecx,ecx
        jnz     .done
        test    dword [desktop_hotkey_mods],12 ; either Ctrl
        jz      .done
        sub     r8b,0x60
        ret
.alt_selected:
        test    edx,1 shl (KEYBOARD_MAP_ALT-1)
        jz      .stock
        movzx   r8d,byte [input_custom_keymaps+r9+2*KEYBOARD_MAP_BYTES]
        ret
.stock:
        mov     edx,[desktop_keyboard_layout]
        test    edx,edx
        jnz     .stock_printable
        cmp     byte [input_custom_stock_loaded],0
        je      .english
.stock_printable:
        cmp     r9d,0x02
        jb      .english
        cmp     r9d,0x0d
        jbe     .mapped
        cmp     r9d,0x10
        jb      .english
        cmp     r9d,0x1b
        jbe     .mapped
        cmp     r9d,0x1e
        jb      .english
        cmp     r9d,0x35
        ja      .english
        cmp     r9d,0x2a
        je      .english
.mapped:
        imul    edx,KEYBOARD_LAYOUT_BYTES
        mov     rax,[input_stock_keymaps_active]
        add     rax,rdx
        test    r11d,INPUT_MOD_ALT
        jnz     .alternate
        test    dword [desktop_hotkey_mods],32  ; right Alt / AltGr
        jz      .pair
.alternate:
        movzx   r8d,byte [rax+r9+256]
        test    r8d,r8d
        jnz     .done
.pair:
        movzx   r8d,byte [rax+r9]
        movzx   edx,byte [rax+r9+128]
        xor     ecx,ecx
        test    r11d,INPUT_MOD_LSHIFT or INPUT_MOD_RSHIFT
        setnz   cl
        test    r11d,INPUT_MOD_CAPS
        jz      .choose
        ; Caps affects letters. Compare the two OEM table entries so
        ; booleans on punctuation and keypad events stay unaffected.
        lea     eax,[r8d-'a']
        cmp     eax,25
        ja      .cyrillic
        lea     eax,[r8d-32]
        jmp     .case_pair
.cyrillic:
        lea     eax,[r8d-0xa0]
        cmp     eax,15
        jbe     .lower_first
        lea     eax,[r8d-0xe0]
        cmp     eax,15
        jbe     .lower_last
        lea     eax,[r8d-0xf1]
        cmp     eax,6
        ja      .choose
        test    r8b,1
        jz      .choose
        lea     eax,[r8d-1]
        jmp     .case_pair
.lower_first:
        lea     eax,[r8d-0x20]
        jmp     .case_pair
.lower_last:
        lea     eax,[r8d-0x50]
.case_pair:
        cmp     eax,edx
        jne     .choose
        xor     ecx,1
.choose:
        test    ecx,ecx
        cmovnz  r8d,edx
.done:
        ret
.english:
        lea     rax,[input_keymap]
        lea     rdx,[input_keymap_shift]
        test    r11d,INPUT_MOD_LSHIFT or INPUT_MOD_RSHIFT
        cmovnz  rax,rdx
        movzx   r8d,byte [rax+r9]
        test    r11d,INPUT_MOD_CAPS
        jz      .done
        mov     eax,r8d
        or      eax,0x20
        sub     eax,'a'
        cmp     eax,25
        ja      .done
        xor     r8d,0x20
        ret

include 'key-text.inc'
input_stock_keymaps file '../desktop/assets/classic-keymaps.raw'
assert $-input_stock_keymaps = KEYBOARD_STOCK_BYTES
end if
