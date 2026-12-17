SERIAL_OPEN_FIELD = 6
SERIAL_FLOW_FIELD = 7
SERIAL_TIMER_FIELD = 8
SERIAL_TIMER_X = 362
SERIAL_ROWS_Y = 70
SERIAL_ROW_H = 32
SERIAL_FORM_BOTTOM = SERIAL_ROWS_Y + (SERIAL_OPEN_FIELD + 1) * SERIAL_ROW_H
SERIAL_FLOW_Y = 324
SERIAL_FLOW_H = 24
SERIAL_DEFAULT_ORIGIN = CLIENT_X or ((CLIENT_Y - 24) shl 16)

; Keep the caller's row, coordinates and direction intact.
serial_is_ftdi:
        cmp     dword [serial_port],SERIAL_USB_PORT
        je      .done
        cmp     dword [serial_port],SERIAL_USB_PORT2
.done:
        ret

; Only called for COM5/COM7. Return a per-port setting without changing
; the pending digit in EAX or the adjustment direction in R11D.
serial_timer_address:
        mov     edi,[serial_port]
        sub     edi,SERIAL_USB_PORT
        lea     rcx,[serial_latency]
        lea     rdi,[rcx+rdi*2]
        ret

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
.refresh:
        ; Keep manual port selection usable across unplug/replug. Probe
        ; only on entry and explicit refresh, not on every baud edit.
        mov     dword [serial_count],0
        lea     rdi,[serial_list]
        mov     esi,SERIAL_ACM_PORT2 * SERIAL_ENTRY_BYTES
        lea     rdx,[serial_total]
        lea     rcx,[serial_count]
        call    serial_port_enum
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
        call    serial_is_ftdi
        jne     .regular_row
        lea     edx, [rax - SERIAL_FLOW_Y]
        cmp     edx, SERIAL_FLOW_H
        jae     .regular_row
        mov     eax, SERIAL_FLOW_FIELD
        cmp     ecx, SERIAL_TIMER_X
        jb      .select_row
        mov     eax, SERIAL_TIMER_FIELD
        jmp     .select_row
.regular_row:
        sub     eax, SERIAL_ROWS_Y
        cmp     eax, SERIAL_FORM_BOTTOM - SERIAL_ROWS_Y
        jae     .wait
        shr     eax, 5
.select_row:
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
        cmp     edx, 0x3f              ; F5
        je      .refresh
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
        lea     rdi,[serial_baud]
        mov     r9d,-1
        cmp     dword [serial_field], 1
        je      .digits
        cmp     dword [serial_field], SERIAL_TIMER_FIELD
        jne     .wait
        call    serial_timer_address
        mov     r9d,255
.digits:
        mov     ecx, [rdi]
        cmp     edx, 0x0e
        je      .erase_baud
        sub     al, '0'
        cmp     al, 9
        ja      .wait
        imul    rcx, 10
        movzx   eax, al
        add     rax, rcx
        cmp     rax, r9
        ja      .wait
        jmp     .save_number
.erase_baud:
        mov     eax, ecx
        xor     edx, edx
        mov     ecx, 10
        div     ecx
.save_number:
        mov     [rdi],eax
        jmp     .changed
.focus:
        mov     eax, [serial_field]
        xor     ecx, ecx
        mov     edx, SERIAL_OPEN_FIELD
        call    serial_is_ftdi
        jne     .focus_cycle
        mov     edx, SERIAL_TIMER_FIELD
.focus_cycle:
        call    serial_cycle
        mov     [serial_field], eax
        jmp     .form
.adjust:
        mov     eax, [serial_field]
        cmp     eax, SERIAL_OPEN_FIELD
        je      .open
        cmp     eax, SERIAL_FLOW_FIELD
        je      .flow_preset
        cmp     eax, SERIAL_TIMER_FIELD
        je      .timer_preset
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
.timer_preset:
        call    serial_timer_address
        mov     eax,[rdi]
        xor     ecx,ecx
        mov     edx,255
        call    serial_cycle
        mov     [rdi],eax
        jmp     .changed
.flow_preset:
        mov     eax, [serial_flow]
        mov     ecx, SERIAL_FLOW_NONE
        mov     edx, SERIAL_FLOW_XON_XOFF
        call    serial_cycle
        mov     [serial_flow], eax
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
        mov     [serial_baud],eax
        jmp     .changed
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
        lea     rsi,[serial_conf]
        mov     dword [rsi+SP_CONF_SIZE],SP_CONF_BYTES
        mov     eax,[serial_baud]
        mov     [rsi+SP_CONF_BAUDRATE],eax
        mov     eax,[serial_bits]
        mov     [rsi+SP_CONF_WORD_SIZE],al
        mov     edx,SERIAL_CONF_STOP_BITS_1
        cmp     dword [serial_stop],2
        jne     .parity
        mov     edx,SERIAL_CONF_STOP_BITS_2
        cmp     eax,5
        jne     .parity
        mov     edx,SERIAL_CONF_STOP_BITS_1_5
.parity:
        mov     [rsi+SP_CONF_STOP_BITS],dl
        mov     eax,[serial_parity]
        lea     rcx,[serial_parity_codes]
        mov     al,[rcx+rax]
        mov     [rsi+SP_CONF_PARITY],al
        ; The FTDI flow control extension is applied after opening.
        mov     byte [rsi+SP_CONF_FLOW_CTRL],SERIAL_CONF_FLOW_CTRL_NONE
        mov     edi,[serial_port]
        lea     rdx,[serial_handle]
        call    serial_port_open
        lea     rcx, [serial_open_failed]
        test    rax, rax
        js      .error
        call    serial_is_ftdi
        jne     .exchange
        mov     edx, [serial_flow]
        test    edx, edx
        jz      .timer
        mov     r8d, SERIAL_FTDI_FLOW
        call    serial_call
        test    rax, rax
        jnz     .flow_failed
.timer:
        call    serial_timer_address
        mov     edx,[rdi]
        test    edx,edx
        jz      .exchange
        mov     r8d,SERIAL_FTDI_LATENCY_SET
        call    serial_call
        test    rax,rax
        jnz     .timer_failed
        mov     r8d,SERIAL_FTDI_LATENCY_GET
        call    serial_call
        call    serial_timer_address
        cmp     eax,[rdi]
        je      .exchange
.timer_failed:
        mov     edi,[serial_handle]
        call    serial_port_close
        lea     rcx,[serial_timer_failed]
        jmp     .error
.flow_failed:
        mov     edi,[serial_handle]
        call    serial_port_close
        lea     rcx, [serial_flow_failed]
        jmp     .error
.exchange:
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
        canvas_text 464, 22, COLOR_TITLE, serial_refresh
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
        cmp     r12d, SERIAL_OPEN_FIELD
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
        test    r12d,r12d
        jnz     .next
        mov     eax,[serial_port]
        mov     edx,[serial_count]
        lea     rcx,[serial_list]
.lookup:
        test    edx,edx
        jz      .absent
        cmp     eax,[rcx+SERIAL_ENTRY_ID]
        je      .found
        add     rcx,SERIAL_ENTRY_BYTES
        dec     edx
        jmp     .lookup
.absent:
        lea     rcx,[serial_not_present]
        jmp     .label
.found:
        cmp     dword [rcx+SERIAL_ENTRY_BUSY],0
        jne     .busy
        add     rcx,SERIAL_ENTRY_DESCRIPTION
        jmp     .label
.busy:
        lea     rcx,[serial_reserved]
.label:
        mov     edi,300
        lea     esi,[r13d+7]
        mov     edx,COLOR_TEXT
        call    draw_text
.next:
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
        call    serial_is_ftdi
        jne     .lower_help
        mov     ecx, COLOR_PANEL
        mov     eax, COLOR_SELECTED
        cmp     dword [serial_field], SERIAL_FLOW_FIELD
        cmove   ecx, eax
        mov     edi, 20
        mov     esi, SERIAL_FLOW_Y
        mov     edx, SERIAL_TIMER_X - 24
        mov     r8d, SERIAL_FLOW_H
        call    fill_box
        canvas_text 30, SERIAL_FLOW_Y + 4, COLOR_TEXT, serial_flow_label
        mov     eax, [serial_flow]
        lea     rcx, [serial_flows]
        mov     rcx, [rcx + rax * 8]
        mov     edi, 258
        mov     esi, SERIAL_FLOW_Y + 4
        mov     edx, COLOR_TEXT
        call    draw_text
        mov     ecx,COLOR_PANEL
        mov     eax,COLOR_SELECTED
        cmp     dword [serial_field],SERIAL_TIMER_FIELD
        cmove   ecx,eax
        mov     edi,SERIAL_TIMER_X
        mov     esi,SERIAL_FLOW_Y
        mov     edx,620-SERIAL_TIMER_X
        mov     r8d,SERIAL_FLOW_H
        call    fill_box
        canvas_text SERIAL_TIMER_X+10,SERIAL_FLOW_Y+4,COLOR_TEXT,serial_timer_label
        call    serial_timer_address
        mov     eax,[rdi]
        lea     rcx,[serial_timer_keep]
        test    eax,eax
        jz      .timer_text
        lea     rdi,[decimal]
        call    format_decimal
        lea     rcx,[decimal]
.timer_text:
        mov     edi,518
        mov     esi,SERIAL_FLOW_Y+4
        mov     edx,COLOR_TEXT
        call    draw_text
.lower_help:
        canvas_text 24, 398, COLOR_MUTED, serial_line_help
        canvas_text 24, 350, COLOR_MUTED, serial_form_help
        call    serial_is_ftdi
        jne     .no_flow_help
        canvas_text 24, 374, COLOR_MUTED, serial_baud_only_help
        jmp     serial_present
.no_flow_help:
        canvas_text 24, 374, COLOR_MUTED, serial_baud_help
        jmp     serial_present

serial_exchange:
        mov     byte [serial_ctrl], 0
        mov     dword [serial_tx_size], 0
        mov     byte [serial_closing],0
        mov     byte [serial_break_on],0
        mov     dword [serial_outputs],SERIAL_MODEM_OUTPUTS
        mov     dword [serial_auto],0
        mov     byte [serial_line_error],0
        mov     qword [serial_poll_due],0
        mov     dword [serial_wait_ticks],0
        mov     dword [serial_inputs],SERIAL_AGAIN
        call    serial_is_ftdi
        jne     .manual
        cmp     dword [serial_flow],SERIAL_FLOW_RTS_CTS
        jne     .dsr
        mov     dword [serial_auto],SERIAL_MODEM_RTS
.dsr:
        cmp     dword [serial_flow],SERIAL_FLOW_DTR_DSR
        jne     .manual
        mov     dword [serial_auto],SERIAL_MODEM_DTR
.manual:
        call    clear_screen
.loop:
        mov     edi,[serial_handle]
        lea     rsi,[out_buffer]
        lea     rdx,[serial_bytes]
        mov     dword [rdx],CONSOLE_CHUNK
        call    serial_port_read
        cmp     rax,SERIAL_AGAIN
        je      .write
        test    rax,rax
        js      .io_error
        mov     eax,[serial_bytes]
        test    eax,eax
        jz      .write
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
        mov     edi,[serial_handle]
        lea     rsi,[serial_tx]
        lea     rdx,[serial_bytes]
        mov     [rdx],r10d
        call    serial_port_write
        cmp     rax,SERIAL_AGAIN
        je      .paint
        test    rax,rax
        js      .io_error
        mov     eax,[serial_bytes]
        test    eax,eax
        jz      .io_error
        ; Retain the unsent suffix while still accepting F6 and Esc.
        sub     [serial_tx_size],eax
        jz      .paint
        mov     ecx,[serial_tx_size]
        lea     rdi,[serial_tx]
        lea     rsi,[rdi+rax]
        rep movsb
.paint:
        cmp     byte [serial_closing],0
        je      .draw
        cmp     dword [serial_tx_size],0
        jne     .draw
        mov     edi,[serial_handle]
        call    serial_port_close
        cmp     rax,SERIAL_AGAIN
        jne     .closed
.draw:
        cmp     byte [dirty], 0
        je      .wait
        call    paint_console_cells
        call    serial_draw_lines
        call    serial_present
.wait:
        ; Sleep until data or the next modem sample. Only retry writes
        ; and in-flight close requests at the one-tick cadence.
        mov     edi, EVENT_KEY or EVENT_POINTER or EVENT_SERIAL_RX
        mov     esi,1
        cmp     byte [serial_closing],0
        jne     .wait_io
        cmp     dword [serial_tx_size],0
        jne     .wait_io
        mov     esi,[serial_wait_ticks]
.wait_io:
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    rax,rax
        js      .io_error
        mov     r15d,eax
        mov     rcx,[serial_poll_due]
        sub     rcx,rdx
        jbe     .modem_due
        mov     [serial_wait_ticks],ecx
        jmp     .events
.modem_due:
        mov     dword [serial_wait_ticks],EVENT_TICKS_PER_SECOND / 4
        add     rdx,EVENT_TICKS_PER_SECOND / 4
        mov     [serial_poll_due],rdx
        mov     r8d,SERIAL_MODEM_GET
        call    serial_call
        test    eax,eax
        js      .sample
        and     eax,SERIAL_MODEM_INPUTS
.sample:
        cmp     eax,[serial_inputs]
        je      .events
        mov     [serial_inputs],eax
        mov     byte [dirty],1
.events:
        test    r15d,EVENT_KEY
        jnz     .key
        test    r15d,EVENT_POINTER
        jz      .loop
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      .loop
        movzx   ecx,ax
        shr     eax,16
        sub     eax,SERIAL_BAR_Y
        cmp     eax,24
        jae     .loop
        cmp     ecx,120
        jb      .dtr
        sub     ecx,124
        cmp     ecx,120
        jb      .rts
        jmp     .loop
.key:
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
        cmp     edx,0x3d                ; F3
        je      .dtr
        cmp     edx,0x3e                ; F4
        je      .rts
        cmp     edx,0x3f                ; F5 discards received bytes
        je      .purge_rx
        cmp     edx,0x40                ; F6 discards queued output
        je      .purge_tx
        cmp     edx,0x41                ; F7
        je      .break
        cmp     byte [serial_break_on],0
        jne     .loop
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
.break:
        cmp     dword [serial_tx_size],0
        jne     .break_failed
        movzx   r14d,byte [serial_break_on]
        xor     r14d,1
        mov     edx,r14d
        mov     r8d,SERIAL_BREAK
        call    serial_call
        test    rax,rax
        jnz     .break_failed
        mov     [serial_break_on],r14b
        mov     byte [serial_line_error],0
        jmp     .repaint
.break_failed:
        mov     byte [serial_line_error],4
        jmp     .repaint
.purge_rx:
        mov     edx,SERIAL_PURGE_RX
        jmp     .purge
.purge_tx:
        mov     edx,SERIAL_PURGE_TX
.purge:
        call    serial_is_ftdi
        jne     .loop
        cmp     edx,SERIAL_PURGE_TX
        jne     .purge_device
        mov     dword [serial_tx_size],0
.purge_device:
        mov     r8d,SERIAL_FTDI_PURGE
        call    serial_call
        mov     byte [serial_line_error],0
        test    rax,rax
        jz      .repaint
        mov     byte [serial_line_error],2
        jmp     .repaint
.dtr:
        mov     r10d,SERIAL_MODEM_DTR
        jmp     .toggle
.rts:
        mov     r10d,SERIAL_MODEM_RTS
.toggle:
        test    [serial_auto],r10d
        jnz     .loop
        mov     r14d,[serial_outputs]
        xor     r14d,r10d
        mov     edx,r14d
        mov     r8d,SERIAL_MODEM_SET
        call    serial_call
        test    rax,rax
        setnz   byte [serial_line_error]
        jnz     .repaint
        mov     [serial_outputs],r14d
.repaint:
        mov     byte [dirty],1
        jmp     .loop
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
        cmp     byte [serial_closing],0
        jne     .loop
        mov     ecx,[serial_tx_size]
        cmp     ecx,SERIAL_TX_CAPACITY
        jae     .full
        lea     rdx,[serial_tx]
        mov     [rdx+rcx],al
        inc     dword [serial_tx_size]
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
        cmp     byte [serial_closing],0
        jne     .loop
        mov     ecx,[serial_tx_size]
        cmp     ecx,SERIAL_TX_CAPACITY-3
        ja      .full
        lea     rdx,[serial_tx]
        mov     word [rdx+rcx],0x5b1b
        mov     [rdx+rcx+2],al
        add     dword [serial_tx_size],3
        jmp     .loop
.full:
        mov     byte [serial_line_error],3
        jmp     .repaint
.close:
        mov     byte [serial_closing],1
        jmp     .repaint
.io_error:
        mov     edi,[serial_handle]
        call    serial_port_close
.closed:
        ret

; Draw below the 25 console rows. Keep hardware-controlled lines read-only.
serial_draw_lines:
        canvas_box 0,SERIAL_BAR_Y,CLIENT_W,24,COLOR_BACK
        canvas_box 0,SERIAL_BAR_Y,120,24,COLOR_SELECTED
        canvas_box 124,SERIAL_BAR_Y,120,24,COLOR_SELECTED
        canvas_text 8,SERIAL_BAR_Y+4,COLOR_TEXT,serial_dtr
        canvas_text 132,SERIAL_BAR_Y+4,COLOR_TEXT,serial_rts
        mov     eax,SERIAL_MODEM_DTR
        mov     edi,72
        call    .output
        mov     eax,SERIAL_MODEM_RTS
        mov     edi,196
        call    .output
        cmp     byte [serial_line_error],0
        jne     .failed
        cmp     byte [serial_closing],0
        je      .inputs
        canvas_text 264,SERIAL_BAR_Y+4,COLOR_TITLE,serial_draining
        jmp     .help
.inputs:
        cmp     byte [serial_break_on],0
        je      .sample
        canvas_text 264,SERIAL_BAR_Y+4,COLOR_TITLE,serial_break_label
        jmp     .help
.sample:
        mov     eax,[serial_inputs]
        cmp     eax,SERIAL_AGAIN
        je      .waiting
        test    eax,eax
        js      .unknown
        xor     r12d,r12d
        mov     r13d,264
.input:
        lea     rax,[serial_signals]
        mov     rcx,[rax+r12*8]
        mov     edx,COLOR_MUTED
        mov     edi,r13d
        mov     esi,SERIAL_BAR_Y+4
        call    draw_text
        lea     eax,[r12+4]
        bt      [serial_inputs],eax
        lea     rcx,[serial_low]
        lea     rax,[serial_high]
        cmovc   rcx,rax
        cmp     r12d,0
        jne     .level
        cmp     dword [serial_port],SERIAL_ACM_PORT
        je      .acm
        cmp     dword [serial_port],SERIAL_ACM_PORT2
        jne     .level
.acm:
        lea     rcx,[serial_na]         ; CDC SERIAL_STATE has no CTS
.level:
        lea     edi,[r13+32]
        mov     esi,SERIAL_BAR_Y+4
        mov     edx,COLOR_TITLE
        call    draw_text
        add     r13d,72
        inc     r12d
        cmp     r12d,4
        jb      .input
        jmp     .help
.waiting:
        canvas_text 264,SERIAL_BAR_Y+4,COLOR_MUTED,serial_waiting
        jmp     .help
.unknown:
        canvas_text 264,SERIAL_BAR_Y+4,COLOR_MUTED,serial_unknown
        jmp     .help
.failed:
        cmp     byte [serial_line_error],4
        jne     .check_full
        canvas_text 264,SERIAL_BAR_Y+4,COLOR_TITLE,serial_break_failed
        jmp     .help
.check_full:
        cmp     byte [serial_line_error],3
        jne     .check_purge
        canvas_text 264,SERIAL_BAR_Y+4,COLOR_TITLE,serial_full
        jmp     .help
.check_purge:
        cmp     byte [serial_line_error],2
        jne     .line_failed
        canvas_text 264,SERIAL_BAR_Y+4,COLOR_TITLE,serial_purge_failed
        jmp     .help
.line_failed:
        canvas_text 264,SERIAL_BAR_Y+4,COLOR_TITLE,serial_line_failed
.help:
        canvas_text 552,SERIAL_BAR_Y+4,COLOR_MUTED,serial_escape
        ret
.output:
        lea     rcx,[serial_off]
        lea     rdx,[serial_on]
        test    [serial_outputs],eax
        cmovnz  rcx,rdx
        lea     rdx,[serial_automatic]
        test    [serial_auto],eax
        cmovnz  rcx,rdx
        mov     esi,SERIAL_BAR_Y+4
        mov     edx,COLOR_TITLE
        jmp     draw_text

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
serial_refresh db 'F5 Refresh ports', 0
serial_not_present db 'Not connected',0
serial_form_help db 'UP / DOWN Select    LEFT / RIGHT Change    ENTER Open    ESC Back', 0
serial_baud_help db 'Baud accepts digits and Backspace. Flow control: None.', 0
serial_line_help db 'Connected  F3 DTR   F4 RTS   F7 Toggle BREAK   ESC Close port', 0
serial_baud_only_help db 'Latency 1-255 ms, 0 keeps current. F5 purge RX, F6 purge TX.', 0
serial_timer_label db 'Latency (ms)',0
serial_timer_keep db 'Keep',0
serial_timer_failed db 'Could not set the FTDI latency timer.',0
serial_break_label db 'BREAK active - F7 release',0
serial_break_failed db 'Cannot change BREAK',0
serial_full db 'TX full - key dropped',0
serial_draining db 'Waiting for TX',0
serial_purge_failed db 'Queue purge failed',0
serial_window_failed db 10, 'Could not enlarge the window for serial mode.', 10, 0
serial_absent db 'This COM port is unavailable.', 0
serial_reserved db 'This COM port is in use.', 0
serial_open_failed db 'Could not open port. Check the baud rate and framing.', 0
serial_flow_failed db 'Could not set the selected flow control.', 0
serial_disconnected db 'Serial port closed.', 0
serial_port_label db 'COM port', 0
serial_baud_label db 'Baud rate', 0
serial_bits_label db 'Data bits', 0
serial_stop_label db 'Stop bits', 0
serial_parity_label db 'Parity', 0
serial_echo_label db 'Local echo', 0
serial_open_label db 'Open', 0
serial_flow_label db 'Flow control', 0
serial_none db 'None', 0
serial_odd db 'Odd', 0
serial_even db 'Even', 0
serial_mark db 'Mark', 0
serial_space db 'Space', 0
serial_off db 'Off', 0
serial_on db 'On', 0
serial_one_and_half db '1.5', 0
serial_rts_cts db 'RTS/CTS', 0
serial_dtr_dsr db 'DTR/DSR', 0
serial_xon_xoff db 'XON/XOFF', 0

serial_labels dq serial_port_label, serial_baud_label, serial_bits_label, serial_stop_label
              dq serial_parity_label, serial_echo_label, serial_open_label
serial_minimums db 2, 0, 5, 1, 0, 0
serial_maximums db SERIAL_ACM_PORT2, 0, 8, 2, 4, 1
serial_bauds dd 1200, 2400, 4800, 9600, 19200, 38400, 57600, 115200
serial_baud_count = ($ - serial_bauds) / 4
serial_parities dq serial_none, serial_odd, serial_even, serial_mark, serial_space
serial_parity_codes db SERIAL_CONF_PARITY_NONE, SERIAL_CONF_PARITY_ODD, SERIAL_CONF_PARITY_EVEN, SERIAL_CONF_PARITY_MARK, SERIAL_CONF_PARITY_SPACE
serial_echoes dq serial_off, serial_on
serial_flows dq serial_none, serial_rts_cts, serial_dtr_dsr, serial_xon_xoff

serial_dtr db 'F3 DTR',0
serial_rts db 'F4 RTS',0
serial_automatic db 'Auto',0
serial_waiting db 'Waiting for line status',0
serial_unknown db 'Line status unavailable',0
serial_line_failed db 'Line change failed',0
serial_escape db 'ESC Close',0
serial_signals dq serial_cts,serial_dsr,serial_ri,serial_dcd
serial_cts db 'CTS',0
serial_dsr db 'DSR',0
serial_ri db 'RI',0
serial_dcd db 'DCD',0
serial_high db '1',0
serial_low db '0',0
serial_na db '-',0
