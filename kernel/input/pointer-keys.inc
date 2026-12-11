; Fallback for a working keyboard and no PS/2 mouse.
; R10D = raw key, CF set when the key belongs to the pointer.
input_pointer_key:
        mov     eax, r10d
        and     eax, not INPUT_SCANCODE_BREAK
        cmp     eax, 0x1c
        je      .click
        cmp     eax, 0x14b
        je      .left
        cmp     eax, 0x14d
        je      .right
        cmp     eax, 0x148
        je      .up
        cmp     eax, 0x150
        je      .down
        clc
        ret
.left:
        lea     rdx, [input_mouse_x]
        mov     ecx, -16
        mov     r11d, INPUT_MOUSE_XMAX
        jmp     .move
.right:
        lea     rdx, [input_mouse_x]
        mov     ecx, 16
        mov     r11d, INPUT_MOUSE_XMAX
        jmp     .move
.up:
        lea     rdx, [input_mouse_y]
        mov     ecx, -16
        mov     r11d, INPUT_MOUSE_YMAX
        jmp     .move
.down:
        lea     rdx, [input_mouse_y]
        mov     ecx, 16
        mov     r11d, INPUT_MOUSE_YMAX
.move:
        test    r10d, INPUT_SCANCODE_BREAK
        jnz     .used
        add     rcx, [rdx]
        movsxd  rcx, ecx
        xor     eax, eax
        test    rcx, rcx
        cmovs   rcx, rax
        cmp     rcx, r11
        cmova   rcx, r11
        mov     [rdx], rcx
.used:
        stc
        ret
.click:
        test    r10d, INPUT_SCANCODE_BREAK
        jnz     .used
        mov     edx, 1
        mov     ecx, 1
        call    input_mouse_publish_buttons
        xor     edx, edx
        mov     ecx, 1
        call    input_mouse_publish_buttons
        jmp     .used

; EDX = held buttons, ECX = changed buttons. Store the new presses,
; transitions and actual chord with the position sampled by the device.
input_mouse_publish_buttons:
        mov     eax, edx
        and     edx, ecx
        shl     ecx, 3
        or      edx, ecx
        shl     eax, 8
        or      edx, eax
        jmp     input_mouse_publish_edge

; AL is the signed wheel displacement, positive towards the bottom.
input_mouse_publish_wheel:
        movzx   edx,al
        shl     edx,16
        jmp     input_mouse_wheel_edge

; AL is the signed horizontal displacement, positive towards the right.
input_mouse_publish_hwheel:
        movzx   edx,al
        shl     edx,16
        or      edx,1 shl 24
input_mouse_wheel_edge:
        inc     qword [input_activity_sequence]
input_mouse_publish_edge:
        mov     rax, [input_mouse_y]
        shl     rax, 16
        or      rax, [input_mouse_x]
        shl     rdx, 32
        or      rax, rdx
        mov     rcx, [input_mouse_edge_write]
        and     ecx, INPUT_MOUSE_EDGE_CAP - 1
        shl     ecx, 4
        lea     rdx, [input_mouse_edges]
        mov     [rdx + rcx], rax
        mov     rax, [irq_tick_count]
        mov     [rdx + rcx + 8], rax
        inc     qword [input_mouse_edge_write]
        ret
