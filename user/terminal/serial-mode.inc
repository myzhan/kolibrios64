SERIAL_FIELDS = 6
SERIAL_ROWS_Y = 70
SERIAL_ROW_H = 32
SERIAL_FORM_BOTTOM = SERIAL_ROWS_Y + (SERIAL_FIELDS + 1) * SERIAL_ROW_H
SERIAL_DEFAULT_ORIGIN = CLIENT_X or ((CLIENT_Y - 24) shl 16)

serial_session:
        mov     edi, SYSTEM_WINDOW_GEOMETRY
        mov     eax, SYS_SYSTEM
        syscall
        ; A maximized client starts at the origin. Use the normal default
        ; placement when entering serial mode from that state.
        mov     ecx, SERIAL_DEFAULT_ORIGIN
        cmp     rdx, CLIENT_W or (CLIENT_H shl 16)
        jne     .save_origin
        lea     ecx, [rax - (24 shl 16)]
.save_origin:
        mov     [serial_origin], ecx
        mov     edx, ecx
        mov     esi, CLIENT_W or (SERIAL_H shl 16)
        call    serial_place
        test    rax, rax
        jns     .placed
        mov     edx, SERIAL_DEFAULT_ORIGIN
        mov     esi, CLIENT_W or (SERIAL_H shl 16)
        call    serial_place
        test    rax, rax
        js      .unavailable
.placed:
        set_native_caption serial_caption
        cmp     dword [serial_port], 0
        jne     .settings
        mov     dword [serial_port], 2
        mov     dword [serial_baud], 9600
        mov     dword [serial_bits], 8
        mov     dword [serial_stop], 1
.settings:
        mov     dword [serial_field], 0
        mov     qword [serial_status], 0
.form:
        call    serial_draw_setup
.wait:
        mov     edi, EVENT_KEY or EVENT_POINTER
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jz      .wait
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ecx, ax
        cmp     ecx, 20
        jb      .wait
        cmp     ecx, 620
        jae     .wait
        shr     eax, 16
        sub     eax, SERIAL_ROWS_Y
        cmp     eax, SERIAL_FORM_BOTTOM - SERIAL_ROWS_Y
        jae     .wait
        shr     eax, 5
        mov     [serial_field], eax
        mov     r11d, 1
        jmp     .adjust
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    dl, 0x80
        jnz     .wait
        cmp     edx, 1
        je      .leave
        cmp     edx, 0x1c
        je      .open
        mov     r11d, 1
        cmp     edx, 0x14d              ; Right
        je      .adjust
        cmp     edx, 0x150              ; Down
        je      .focus
        cmp     edx, 0x0f               ; Tab
        je      .focus
        mov     r11d, -1
        cmp     edx, 0x14b              ; Left
        je      .adjust
        cmp     edx, 0x148              ; Up
        je      .focus
        cmp     dword [serial_field], 1
        jne     .wait
        mov     ecx, [serial_baud]
        cmp     edx, 0x0e
        je      .erase_baud
        sub     al, '0'
        cmp     al, 9
        ja      .wait
        cmp     ecx, 11520
        ja      .wait
        imul    ecx, 10
        movzx   eax, al
        add     eax, ecx
        cmp     eax, 115200
        ja      .wait
        jmp     .save_baud
.erase_baud:
        mov     eax, ecx
        xor     edx, edx
        mov     ecx, 10
        div     ecx
.save_baud:
        mov     [serial_baud], eax
        jmp     .changed
.focus:
        mov     eax, [serial_field]
        xor     ecx, ecx
        mov     edx, SERIAL_FIELDS
        call    serial_cycle
        mov     [serial_field], eax
        jmp     .form
.adjust:
        mov     eax, [serial_field]
        cmp     eax, SERIAL_FIELDS
        je      .open
        cmp     eax, 1
        je      .baud_preset
        lea     rdi, [serial_port]
        lea     rsi, [serial_minimums]
        movzx   ecx, byte [rsi + rax]
        lea     rsi, [serial_maximums]
        movzx   edx, byte [rsi + rax]
        lea     rdi, [rdi + rax * 4]
        mov     eax, [rdi]
        call    serial_cycle
        mov     [rdi], eax
        jmp     .changed
.baud_preset:
        lea     rdi, [serial_bauds]
        mov     edx, serial_baud_count - 1
        mov     ecx, [serial_baud]
        xor     eax, eax
.find_baud:
        cmp     ecx, [rdi + rax * 4]
        je      .next_baud
        inc     eax
        cmp     eax, serial_baud_count
        jb      .find_baud
        mov     eax, -1
        test    r11d, r11d
        jns     .next_baud
        xor     eax, eax
.next_baud:
        xor     ecx, ecx
        call    serial_cycle
        mov     eax, [rdi + rax * 4]
        jmp     .save_baud
.changed:
        mov     qword [serial_status], 0
        jmp     .form
.open:
        mov     r8d, SERIAL_INFO
        call    serial_call
        lea     rcx, [serial_absent]
        test    rax, rax
        js      .error
        test    eax, SERIAL_PRESENT
        jz      .error
        lea     rcx, [serial_reserved]
        test    eax, SERIAL_BUSY or SERIAL_MOUSE or SERIAL_DIAGNOSTICS
        jnz     .error
        mov     r10d, [serial_bits]
        sub     r10d, 5
        cmp     dword [serial_stop], 2
        jne     .parity
        or      r10d, SERIAL_EXTRA_STOP
.parity:
        mov     eax, [serial_parity]
        lea     rcx, [serial_parity_flags]
        or      r10b, [rcx + rax]
        mov     edx, [serial_baud]
        mov     r8d, SERIAL_OPEN
        call    serial_call
        lea     rcx, [serial_open_failed]
        test    rax, rax
        js      .error
        call    serial_exchange
        lea     rcx, [serial_disconnected]
.error:
        mov     [serial_status], rcx
        jmp     .form
.leave:
        mov     edx, [serial_origin]
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        call    serial_place
        set_native_caption terminal_caption
        ret
.unavailable:
        lea     rsi, [serial_window_failed]
        jmp     append_string

serial_cycle:
        add     eax, r11d
        cmp     eax, ecx
        cmovl   eax, edx
        cmp     eax, edx
        cmovg   eax, ecx
        ret

serial_place:
        mov     edi, SYSTEM_WINDOW_PLACE
        xor     r10d, r10d
        mov     eax, SYS_SYSTEM
        syscall
        ret

serial_call:
        mov     esi, [serial_port]
        mov     edi, SYSTEM_SERIAL
        mov     eax, SYS_SYSTEM
        syscall
        ret

serial_draw_setup:
        canvas_box 0, 0, CLIENT_W, SERIAL_H, COLOR_BACK
        canvas_text 24, 22, COLOR_TITLE, serial_title
        xor     r12d, r12d
        mov     r13d, SERIAL_ROWS_Y
.row:
        mov     ecx, COLOR_PANEL
        mov     eax, COLOR_SELECTED
        cmp     r12d, [serial_field]
        cmove   ecx, eax
        mov     edi, 20
        mov     esi, r13d
        mov     edx, 600
        mov     r8d, SERIAL_ROW_H - 2
        call    fill_box
        lea     rax, [serial_labels]
        mov     rcx, [rax + r12 * 8]
        mov     edi, 30
        lea     esi, [r13d + 7]
        mov     edx, COLOR_TEXT
        call    draw_text
        cmp     r12d, SERIAL_FIELDS
        je      .footer
        lea     rax, [serial_port]
        mov     eax, [rax + r12 * 4]
        lea     rcx, [serial_parities]
        cmp     r12d, 4
        je      .named
        lea     rcx, [serial_echoes]
        cmp     r12d, 5
        je      .named
        lea     rdi, [decimal]
        ; Use "1.5" when 16550 framing selects two stops with five data bits.
        lea     rcx, [serial_one_and_half]
        cmp     r12d, 3
        jne     .decimal
        cmp     eax, 2
        jne     .decimal
        cmp     dword [serial_bits], 5
        je      .value
.decimal:
        call    format_decimal
        lea     rcx, [decimal]
        jmp     .value
.named:
        mov     rcx, [rcx + rax * 8]
.value:
        mov     edi, 258
        lea     esi, [r13d + 7]
        mov     edx, COLOR_TEXT
        call    draw_text
        inc     r12d
        add     r13d, SERIAL_ROW_H
        jmp     .row
.footer:
        mov     rcx, [serial_status]
        test    rcx, rcx
        jz      .help
        mov     edi, 24
        mov     esi, 308
        mov     edx, COLOR_TITLE
        call    draw_text
.help:
        canvas_text 24, 350, COLOR_MUTED, serial_form_help
        canvas_text 24, 374, COLOR_MUTED, serial_baud_help
        jmp     serial_present

serial_exchange:
        mov     byte [serial_ctrl], 0
        mov     dword [serial_tx_size], 0
        call    clear_screen
.loop:
        lea     rdx, [out_buffer]
        mov     r10d, CONSOLE_CHUNK
        mov     r8d, SERIAL_READ
        call    serial_call
        test    rax, rax
        jle     .write
        lea     r14, [out_buffer]
        lea     r15, [r14 + rax]
.receive:
        mov     al, [r14]
        call    terminal_byte
        inc     r14
        cmp     r14, r15
        jb      .receive
.write:
        mov     r10d, [serial_tx_size]
        test    r10d, r10d
        jz      .paint
        mov     eax, [serial_tx_offset]
        lea     rdx, [serial_tx]
        add     rdx, rax
        sub     r10d, eax
        mov     r8d, SERIAL_WRITE
        call    serial_call
        cmp     rax, SERIAL_AGAIN
        je      .paint
        test    rax, rax
        jle     .close
        add     eax, [serial_tx_offset]
        mov     [serial_tx_offset], eax
        cmp     eax, [serial_tx_size]
        jb      .paint
        mov     dword [serial_tx_size], 0
.paint:
        cmp     byte [dirty], 0
        je      .wait
        call    paint_console_cells
        call    serial_present
.wait:
        xor     edi, edi
        cmp     dword [serial_tx_size], 0
        jne     .sleep
        mov     edi, EVENT_KEY
.sleep:
        mov     esi, 1
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jz      .loop
        mov     eax, SYS_READ_KEY
        syscall
        mov     ecx, edx
        and     ecx, 0x17f
        cmp     ecx, 0x1d
        je      .ctrl
        cmp     ecx, 0x11d
        je      .ctrl
        test    dl, 0x80
        jnz     .loop
        cmp     edx, 1
        je      .close
        cmp     edx, 0x1c
        je      .enter
        cmp     edx, 0x11c
        je      .enter
        cmp     edx, 0x0e
        je      .backspace
        cmp     edx, 0x0f
        je      .tab
        cmp     edx, 0x148
        je      .up
        cmp     edx, 0x150
        je      .down
        cmp     edx, 0x14d
        je      .right
        cmp     edx, 0x14b
        je      .left
        test    al, al
        jz      .loop
        cmp     byte [serial_ctrl], 0
        je      .queue
        or      al, 0x20
        sub     al, 'a' - 1
        cmp     al, 1
        jb      .loop
        cmp     al, 26
        ja      .loop
        jmp     .queue
.ctrl:
        ; Keep left and right Ctrl separately, including the releases
        ; synthesized by the window manager when focus changes.
        shr     ecx, 8
        mov     al, 1
        shl     al, cl
        test    dl, 0x80
        jnz     .ctrl_release
        or      [serial_ctrl], al
        jmp     .loop
.ctrl_release:
        not     al
        and     [serial_ctrl], al
        jmp     .loop
.enter:
        mov     al, 13
        jmp     .queue
.backspace:
        mov     al, 8
        jmp     .queue
.tab:
        mov     al, 9
.queue:
        mov     [serial_tx], al
        mov     dword [serial_tx_size], 1
        mov     dword [serial_tx_offset], 0
        cmp     dword [serial_echo], 0
        je      .loop
        cmp     al, 13
        jne     .echo
        mov     al, 10
.echo:
        call    put_char
        jmp     .loop
.up:
        mov     al, 'A'
        jmp     .arrow
.down:
        mov     al, 'B'
        jmp     .arrow
.right:
        mov     al, 'C'
        jmp     .arrow
.left:
        mov     al, 'D'
.arrow:
        mov     word [serial_tx], 0x5b1b
        mov     [serial_tx + 2], al
        mov     dword [serial_tx_size], 3
        mov     dword [serial_tx_offset], 0
        jmp     .loop
.close:
        mov     r8d, SERIAL_CLOSE
        call    serial_call
        cmp     rax, SERIAL_AGAIN
        jne     .closed
        xor     edi, edi
        mov     esi, 1
        mov     eax, SYS_WAIT_EVENT
        syscall
        jmp     .close
.closed:
        ret

serial_present:
        lea     rdi, [frame]
        mov     esi, CLIENT_X
        mov     edx, CLIENT_Y
        mov     r10d, CLIENT_W
        mov     r8d, SERIAL_H
        mov     eax, SYS_BLIT
        syscall
        ret

terminal_caption db 'Terminal'
.end:
serial_caption db 'Terminal - Serial'
.end:
serial_title db 'Serial Terminal', 0
serial_form_help db 'UP / DOWN Select    LEFT / RIGHT Change    ENTER Open    ESC Back', 0
serial_baud_help db 'Baud accepts digits and Backspace. Flow control: None.', 0
serial_window_failed db 10, 'Could not enlarge the window for serial mode.', 10, 0
serial_absent db 'This COM port is unavailable.', 0
serial_reserved db 'This COM port is in use.', 0
serial_open_failed db 'Could not open port. Check the baud rate and framing.', 0
serial_disconnected db 'Serial port closed.', 0
serial_port_label db 'COM port', 0
serial_baud_label db 'Baud rate', 0
serial_bits_label db 'Data bits', 0
serial_stop_label db 'Stop bits', 0
serial_parity_label db 'Parity', 0
serial_echo_label db 'Local echo', 0
serial_open_label db 'Open', 0
serial_none db 'None', 0
serial_odd db 'Odd', 0
serial_even db 'Even', 0
serial_mark db 'Mark', 0
serial_space db 'Space', 0
serial_off db 'Off', 0
serial_on db 'On', 0
serial_one_and_half db '1.5', 0

serial_labels dq serial_port_label, serial_baud_label, serial_bits_label, serial_stop_label
              dq serial_parity_label, serial_echo_label, serial_open_label
serial_minimums db 2, 0, 5, 1, 0, 0
serial_maximums db SERIAL_ACM_PORT, 0, 8, 2, 4, 1
serial_bauds dd 1200, 2400, 4800, 9600, 19200, 38400, 57600, 115200
serial_baud_count = ($ - serial_bauds) / 4
serial_parities dq serial_none, serial_odd, serial_even, serial_mark, serial_space
serial_parity_flags db 0, SERIAL_PARITY_ODD, SERIAL_PARITY_EVEN, SERIAL_PARITY_MARK, SERIAL_PARITY_SPACE
serial_echoes dq serial_off, serial_on
