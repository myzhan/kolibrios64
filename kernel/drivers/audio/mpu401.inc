; Legacy MPU-401 UART at the original MIDI TEST program's I/O base.
MPU_DATA = 0x330
MPU_STATUS = MPU_DATA + 1
MPU_TX_BUSY = 0x40
MPU_RX_EMPTY = 0x80
MPU_CMD_RESET = 0xff
MPU_CMD_UART = 0x3f
MPU_ACK = 0xfe
MPU_POLLS = 10000
MPU_CHANNEL_NOTE = 0x9f
MPU_SILENCE = 0x0078bf           ; CC120 on MIDI channel 16

macro mpu401_in
if defined MPU401_REGISTER_MODEL
        call    mpu401_model_in
else
        in      al, dx
end if
end macro

macro mpu401_out
if defined MPU401_REGISTER_MODEL
        call    mpu401_model_out
else
        out     dx, al
end if
end macro

; RCX owner, RDX operation, R8 note, R9 velocity.
mpu401_control:
        cmp     rdx, MPU401_RELEASE
        ja      .invalid
        mov     rax, [mpu401_owner]
        test    rax, rax
        jz      .free
        cmp     rax, rcx
        jne     .busy
.free:
        cmp     edx, MPU401_RESET
        je      .reset
        cmp     edx, MPU401_RELEASE
        je      mpu401_release_task
        cmp     r8, 127
        ja      .invalid
        cmp     r9, 127
        ja      .invalid
        test    rax, rax
        jz      .missing
        shl     r9d, 16
        shl     r8d, 8
        lea     ecx, [r8 + r9 + MPU_CHANNEL_NOTE]
        jmp     mpu401_write_message
.reset:
        push    rbx
        sub     rsp, 32
        mov     rbx, rcx
        call    mpu401_release_task
        mov     byte [mpu401_present], 0
        call    mpu401_reset_uart
        jc      .reset_failed
        mov     [mpu401_owner], rbx
        mov     byte [mpu401_present], 1
        xor     eax, eax
        jmp     .reset_done
.reset_failed:
        mov     rax, APP_ENOTREADY
.reset_done:
        add     rsp, 32
        pop     rbx
        ret
.invalid:
        mov     rax, APP_EINVAL
        ret
.busy:
        mov     rax, FS_EBUSY
        ret
.missing:
        mov     rax, APP_ENOENT
        ret

; On task teardown always release ownership, even if the device stopped
; responding. Only the owning task can affect the connected instrument.
mpu401_release_task:
        cmp     [mpu401_owner], rcx
        jne     .idle
        mov     qword [mpu401_owner], 0
        mov     ecx, MPU_SILENCE
        jmp     mpu401_write_message
.idle:
        xor     eax, eax
        ret

mpu401_reset_uart:
        sub     rsp, 40
        mov     ecx, 32
.flush:
        mov     dx, MPU_STATUS
        mpu401_in
        test    al, MPU_RX_EMPTY
        jnz     .reset
        mov     dx, MPU_DATA
        mpu401_in
        dec     ecx
        jnz     .flush
.reset:
        mov     cl, MPU_CMD_RESET
        call    mpu401_send_command
        jc      .done
        call    mpu401_receive_ack
        jnc     .enter
        ; A device already in UART mode can execute RESET without an ACK.
        mov     cl, MPU_CMD_RESET
        call    mpu401_send_command
        jc      .done
        call    mpu401_receive_ack
        jc      .done
.enter:
        ; The reset ACK confirms the device. Some compatible UARTs acknowledge
        ; entry into UART mode too. The input FIFO is ignored during playback.
        mov     cl, MPU_CMD_UART
        call    mpu401_send_command
.done:
        lea     rsp, [rsp + 40]
        ret

mpu401_send_command:
        sub     rsp, 40
        mov     byte [rsp + 32], cl
        call    mpu401_wait_tx
        jc      .done
        mov     al, [rsp + 32]
        mpu401_out
        clc
.done:
        lea     rsp, [rsp + 40]
        ret

; ECX contains three wire-order bytes. A fixed length bounds the polling time
; spent in any request. Each message starts with its own MIDI status byte.
mpu401_write_message:
        push    rbx
        sub     rsp, 32
        mov     ebx, ecx
        mov     r8d, 3
.byte:
        call    mpu401_wait_tx
        jc      .unavailable
        mov     dx, MPU_DATA
        mov     al, bl
        mpu401_out
        shr     ebx, 8
        dec     r8d
        jne     .byte
        xor     eax, eax
        jmp     .done
.unavailable:
        mov     rax, APP_ENOTREADY
.done:
        add     rsp, 32
        pop     rbx
        ret

mpu401_wait_tx:
        mov     dx, MPU_STATUS
        mov     ecx, MPU_POLLS
.poll:
        mpu401_in
        cmp     al, 0xff
        je      mpu401_no_reply
        test    al, MPU_TX_BUSY
        jz      mpu401_reply
        pause
        dec     ecx
        jnz     .poll
        jmp     mpu401_no_reply

mpu401_receive_ack:
        mov     ecx, MPU_POLLS
.poll:
        mov     dx, MPU_STATUS
        mpu401_in
        cmp     al, 0xff
        je      mpu401_no_reply
        test    al, MPU_RX_EMPTY
        jnz     .wait
        mov     dx, MPU_DATA
        mpu401_in
        cmp     al, MPU_ACK
        je      mpu401_reply
.wait:
        pause
        dec     ecx
        jnz     .poll
mpu401_no_reply:
        stc
        ret
mpu401_reply:
        clc
        ret
