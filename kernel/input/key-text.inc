; EAX = layout at make time, EDX = high OEM byte. Return Unicode in EDX.
; KEYMAP.KEY mixes CP866 with layout-specific slots. Keep this translation
; separate from raw keys, desktop accelerators and the byte-oriented API.
input_text_codepoint:
        movzx   edx,dl
        lea     rcx,[.exceptions]
.next:
        cmp     byte [rcx],0xff
        je      .default
        cmp     [rcx],al
        jne     .skip
        cmp     [rcx+1],dl
        je      .found
.skip:
        add     rcx,4
        jmp     .next
.found:
        movzx   edx,word [rcx+2]
        ret
.default:
        cmp     eax,KEYBOARD_ET
        je      .latin
        cmp     eax,KEYBOARD_IT
        je      .latin
        cmp     eax,KEYBOARD_BE
        jne     .oem
.latin:
        cmp     edx,0xa0
        jae     .done
.oem:
        movzx   edx,word [.cp866-256+rdx*2]
.done:
        ret
.exceptions:
        ; layout, byte, Unicode scalar (little endian)
        db KEYBOARD_FI,0xc0,0xe5,0, KEYBOARD_FI,0xc8,0xc5,0
        db KEYBOARD_FI,0xc1,0xe4,0, KEYBOARD_FI,0xc9,0xc4,0
        db KEYBOARD_FI,0xc2,0xf6,0, KEYBOARD_FI,0xca,0xd6,0
        db KEYBOARD_FI,0x8f,0xa4,0
        db KEYBOARD_DE,0xc1,0xe4,0, KEYBOARD_DE,0xc9,0xc4,0
        db KEYBOARD_DE,0xc2,0xf6,0, KEYBOARD_DE,0xca,0xd6,0
        db KEYBOARD_DE,0xcb,0xfc,0, KEYBOARD_DE,0xc3,0xdc,0
        db KEYBOARD_DE,0xc5,0xdf,0
        db KEYBOARD_FR,0xcd,0xe9,0, KEYBOARD_FR,0xce,0xe8,0
        db KEYBOARD_FR,0xd3,0xe7,0, KEYBOARD_FR,0xd0,0xe0,0
        db KEYBOARD_FR,0x92,0xf9,0, KEYBOARD_FR,0x94,0xa3,0
        db KEYBOARD_FR,0x95,0xa8,0, KEYBOARD_FR,0x96,0xb5,0
        db KEYBOARD_FR,0x98,0x60,0
        db KEYBOARD_UA,0xfd,0x90,4, KEYBOARD_UA,0xfe,0x91,4
        db KEYBOARD_BE,0x80,0xac,0x20, KEYBOARD_BE,0x88,0x5e,0
        db 0xff
.cp866:
include '../../user/common/cp866-unicode.inc'
assert $-.cp866 = 256
