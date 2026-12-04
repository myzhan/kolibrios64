; Display a chord using the key printed on a US keyboard. Unknown
; Set 1 codes keep their hexadecimal spelling.
format_chord:
        lea     rdi, [chord_label]
        mov     ebx, [rbp + HOTKEY_CHORD]
        test    ebx, ebx
        jz      .empty
        mov     r9d, HOTKEY_CTRL
        lea     r10, [modifier_names]
.modifier:
        mov     rsi, [r10]
        test    ebx, r9d
        jz      .next
        call    copy_key_label
        mov     al, '+'
        stosb
.next:
        add     r10, 8
        shl     r9d, 1
        cmp     r9d, HOTKEY_SIDE_RALT
        jbe     .modifier

        and     ebx, HOTKEY_RAW_MASK
        lea     rsi, [named_keys]
.named:
        lodsw
        test    ax, ax
        jz      .ascii
        cmp     ax, bx
        je      .use_name
.skip:
        lodsb
        test    al, al
        jnz     .skip
        jmp     .named
.use_name:
        call    copy_key_label
        jmp     .terminate
.ascii:
        cmp     ebx, key_ascii_end - key_ascii
        jae     .hex
        lea     rdx, [key_ascii]
        mov     al, [rdx + rbx]
        test    al, al
        jz      .hex
        stosb
        jmp     .terminate
.hex:
        mov     ax, '0x'
        stosw
        mov     esi, 8
        lea     rdx, [digits]
.digit:
        mov     ecx, esi
        mov     eax, ebx
        shr     eax, cl
        and     eax, 15
        mov     al, [rdx + rax]
        stosb
        sub     esi, 4
        jns     .digit
.terminate:
        xor     eax, eax
        stosb
        ret
.empty:
        mov     word [rdi], '-'
        ret

copy_key_label:
        lodsb
        test    al, al
        jz      .done
        stosb
        jmp     copy_key_label
.done:
        ret

align 8
modifier_names dq ctrl_name, alt_name, shift_name
               dq lshift_name, rshift_name, lctrl_name, rctrl_name, lalt_name, ralt_name
ctrl_name   db 'Ctrl', 0
alt_name    db 'Alt', 0
shift_name  db 'Shift', 0
lshift_name db 'LShift', 0
rshift_name db 'RShift', 0
lctrl_name  db 'LCtrl', 0
rctrl_name  db 'RCtrl', 0
lalt_name   db 'LAlt', 0
ralt_name   db 'RAlt', 0

macro key_name code, text
        dw code
        db text, 0
end macro

named_keys:
        key_name 0x001, 'Esc'
        key_name 0x00e, 'Backspace'
        key_name 0x00f, 'Tab'
        key_name 0x01c, 'Enter'
        key_name 0x037, 'KP *'
        key_name 0x039, 'Space'
        key_name 0x03b, 'F1'
        key_name 0x03c, 'F2'
        key_name 0x03d, 'F3'
        key_name 0x03e, 'F4'
        key_name 0x03f, 'F5'
        key_name 0x040, 'F6'
        key_name 0x041, 'F7'
        key_name 0x042, 'F8'
        key_name 0x043, 'F9'
        key_name 0x044, 'F10'
        key_name 0x045, 'Num Lock'
        key_name 0x046, 'Scroll Lock'
        key_name 0x047, 'KP 7'
        key_name 0x048, 'KP 8'
        key_name 0x049, 'KP 9'
        key_name 0x04a, 'KP -'
        key_name 0x04b, 'KP 4'
        key_name 0x04c, 'KP 5'
        key_name 0x04d, 'KP 6'
        key_name 0x04e, 'KP +'
        key_name 0x04f, 'KP 1'
        key_name 0x050, 'KP 2'
        key_name 0x051, 'KP 3'
        key_name 0x052, 'KP 0'
        key_name 0x053, 'KP .'
        key_name 0x057, 'F11'
        key_name 0x058, 'F12'
        key_name 0x11c, 'KP Enter'
        key_name 0x135, 'KP /'
        key_name 0x137, 'Print Screen'
        key_name 0x147, 'Home'
        key_name 0x148, 'Up'
        key_name 0x149, 'Page Up'
        key_name 0x14b, 'Left'
        key_name 0x14d, 'Right'
        key_name 0x14f, 'End'
        key_name 0x150, 'Down'
        key_name 0x151, 'Page Down'
        key_name 0x152, 'Insert'
        key_name 0x153, 'Delete'
        key_name 0x15b, 'Left Super'
        key_name 0x15c, 'Right Super'
        key_name 0x15d, 'Menu'
        dw 0

key_ascii:
        db 0, 0, '1234567890-=', 0, 0
        db 'QWERTYUIOP[]', 0, 0
        db 'ASDFGHJKL;', 39, 96, 0
        db 92, 'ZXCVBNM,./'
key_ascii_end:
