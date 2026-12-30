; ZKEY's reload_ascii_keymap and lights_on. A native keyboard event
; carries both raw scan code and translated text, so receivers select
; which representation to use. The panel never takes their keyboard focus.
update_map:
        mov     edi, SYSTEM_CONTROL_KEYS
        mov     eax, SYS_SYSTEM
        syscall
        mov     dword [sample + physical-state], eax
        mov     edi, SYSTEM_KEYBOARD_LAYOUT
        mov     rsi, -1
        mov     eax, SYS_SYSTEM
        syscall
        mov     dword [sample + layout-state], eax
        mov     ebx, KEYBOARD_MAP_NORMAL
        lea     r10, [sample + normal-state]
.plane:
        mov     edi, SYSTEM_KEYBOARD_MAP
        mov     esi, KEYBOARD_MAP_GET
        mov     edx, ebx
        mov     eax, SYS_SYSTEM
        syscall
        add     r10, KEYBOARD_MAP_BYTES
        inc     ebx
        cmp     ebx, KEYBOARD_MAP_ALT
        jbe     .plane
        lea     rsi, [sample]
        lea     rdi, [state]
        mov     ecx, STATE_BYTES / 8
        repe cmpsq
        je      .same
        lea     rsi, [sample]
        lea     rdi, [state]
        mov     ecx, STATE_BYTES / 8
        rep movsq                       ; leaves ZF clear
.same:
        ret

macro lock_light x,bit,label
        local off
        mov     ecx, KEY_MODIFIER
        test    dword [physical], bit
        jz      off
        mov     ecx, KEY_LATCHED
off:
        canvas_box x,12,80,24,ecx
        canvas_text x+8,16,COLOR_TEXT,label
end macro

draw_layout:
        ; Shift, Ctrl and Alt overlay physical state. A virtual Caps
        ; press inverts physical Caps exactly as SYSTEM_INPUT_TAP does.
        mov     eax, [modifiers]
        mov     ecx, [physical]
        test    ecx, 3
        jz      .ctrl
        or      eax, PANEL_SHIFT
.ctrl:
        test    ecx, 12
        jz      .alt
        or      eax, PANEL_CTRL
.alt:
        test    ecx, 48
        jz      .caps
        or      eax, PANEL_ALT
.caps:
        test    ecx, 64
        jz      .show
        xor     eax, PANEL_CAPS
.show:
        mov     [effective], eax
        canvas_box 194,12,108,24,KEY_MODIFIER
        canvas_text 202,16,COLOR_TEXT,layout_label
        mov     eax, [layout]
        lea     rcx, [languages]
        lea     rcx, [rcx+rax*4]
        mov     edi, 258
        mov     esi, 16
        mov     edx, COLOR_TITLE
        call    draw_text
        cmp     dword [output_mode],0
        jne     .raw
        canvas_box 307,12,48,24,KEY_MODIFIER
        canvas_text 311,16,COLOR_TEXT,text_mode
        jmp     .lights
.raw:
        canvas_box 307,12,48,24,KEY_LATCHED
        canvas_text 311,16,COLOR_TEXT,scan_mode
.lights:
        lock_light 360,64,caps_label
        lock_light 448,128,num_label
        lock_light 536,256,scroll_label
        ret

; Printable key faces use the same physical positions as their make
; codes. Keep the fixed labels of function, modifier and extended keys.
key_caption:
        movzx   eax, word [r12+8]
        lea     rcx, [r12+12]
        cmp     eax, 2
        jb      .out
        cmp     eax, 0x35
        ja      .out
        cmp     byte [rcx+1], 0
        jne     .out
        lea     r8, [normal]
        test    dword [effective], PANEL_ALT
        jz      .pair
        movzx   edx, byte [r8+rax+2*KEYBOARD_MAP_BYTES]
        test    edx, edx
        jnz     .glyph
.pair:
        movzx   edx, byte [r8+rax]
        movzx   r9d, byte [r8+rax+KEYBOARD_MAP_BYTES]
        mov     eax, [effective]
        test    eax, PANEL_CAPS
        jz      .choose
        ; Caps swaps only lower/uppercase ASCII and CP866 letter pairs.
        lea     r10d, [rdx-'a']
        cmp     r10d, 25
        jbe     .lower
        lea     r10d, [rdx-0xa0]
        cmp     r10d, 15
        jbe     .lower
        lea     r10d, [rdx-0xe0]
        cmp     r10d, 15
        jbe     .tail
        lea     r10d, [rdx-0xf1]
        cmp     r10d, 6
        ja      .choose
        test    dl, 1
        jz      .choose
        lea     r10d, [rdx-1]
        jmp     .check
.tail:
        lea     r10d, [rdx-0x50]
        jmp     .check
.lower:
        lea     r10d, [rdx-32]
.check:
        cmp     r10d, r9d
        jne     .choose
        xor     eax, PANEL_SHIFT
.choose:
        test    eax, PANEL_SHIFT
        cmovnz  edx, r9d
.glyph:
        lea     rcx, [caption]
        mov     byte [rcx], 0
        cmp     edx, 32
        jb      .out
        cmp     edx, 127
        je      .out
        cmp     edx, 128
        jb      .ascii
        mov     eax, [layout]
        call    input_text_codepoint
        lea     rsi, [caption]
        cmp     edx, 128
        jb      .single
        mov     eax, edx
        call    encode_scalar
        mov     byte [rsi+rcx], 0
        mov     rcx, rsi
        ret
.single:
        mov     rcx, rsi
.ascii:
        mov     [rcx], dx
.out:
        ret

layout_label db 'Layout    >',0
languages db 'EN',0,0,'FI',0,0,'DE',0,0,'RU',0,0,'FR',0,0
          db 'ET',0,0,'UA',0,0,'IT',0,0,'BE',0,0
assert $-languages = KEYBOARD_LAYOUT_COUNT*4
caps_label db 'Caps',0
num_label db 'Num',0
scroll_label db 'Scroll',0
include '../common/encode-scalar.inc'
; From kernel/input/key-text.inc, with a 64-bit user address for CP866.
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
        lea     rcx,[.cp866-256]
        movzx   edx,word [rcx+rdx*2]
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
include '../common/cp866-unicode.inc'
assert $-.cp866 = 256

; The original ASCII position also delivers non-Latin layout text.
text_mode db 'ASCII',0
scan_mode db 'SCAN',0
