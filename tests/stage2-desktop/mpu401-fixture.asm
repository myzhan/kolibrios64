; Run the production MPU-401 driver against emulated status and data registers.
format pe64 efi
entry start
include '../../user/common/system.inc'
APP_EINVAL = -1
APP_ENOENT = -3
APP_ENOTREADY = -7
FS_EBUSY = -12
MPU401_REGISTER_MODEL = 1
OWNER = 0x1234
OTHER = 0x4321

section '.text' code readable executable
start:
        cld
        sub     rsp, 40
        mov     ecx, OWNER
        mov     edx, MPU401_RESET
        call    mpu401_control
        cmp     rax, APP_ENOTREADY       ; open-bus reads cannot bind the port
        jne     fail
        cmp     qword [mpu401_owner], 0
        jne     fail
        mov     byte [attached], 1
        mov     byte [uart], 1           ; previous UART mode suppresses first RESET ACK
        mov     byte [reply], MPU_ACK    ; stale entry ACK is drained before issuing RESET
        mov     ecx, OWNER
        mov     edx, MPU401_RESET
        call    mpu401_control
        test    rax, rax
        jnz     fail
        cmp     dword [resets], 2
        jne     fail
        cmp     byte [uart], 1
        jne     fail
        cmp     byte [mpu401_present], 1
        jne     fail

        mov     ecx, OTHER
        mov     edx, MPU401_RESET
        call    mpu401_control
        cmp     rax, FS_EBUSY
        jne     fail
        mov     ecx, OTHER
        call    mpu401_release_task
        cmp     qword [mpu401_owner], OWNER
        jne     fail
        mov     ecx, OWNER
        mov     edx, MPU401_NOTE
        mov     r8d, 128
        xor     r9d, r9d
        call    mpu401_control
        cmp     rax, APP_EINVAL
        jne     fail
        mov     ecx, OWNER
        mov     edx, MPU401_NOTE
        mov     r8d, 50
        mov     r9d, 100
        call    mpu401_control
        test    rax, rax
        jnz     fail
        mov     ecx, OWNER
        mov     edx, MPU401_NOTE
        mov     r8d, 50
        xor     r9d, r9d
        call    mpu401_control
        test    rax, rax
        jnz     fail
        mov     ecx, OWNER
        call    mpu401_release_task
        test    rax, rax
        jnz     fail
        cmp     qword [mpu401_owner], 0
        jne     fail
        cmp     dword [data_bytes], expected.end - expected
        jne     fail
        lea     rsi, [midi_data]
        lea     rdi, [expected]
        mov     ecx, expected.end - expected
        repe    cmpsb
        jne     fail

        mov     ecx, OTHER
        mov     edx, MPU401_RESET
        call    mpu401_control
        test    rax, rax
        jnz     fail
        mov     byte [permanent_busy], 1
        mov     ecx, OTHER
        mov     edx, MPU401_NOTE
        xor     r8d, r8d
        xor     r9d, r9d
        call    mpu401_control
        cmp     rax, APP_ENOTREADY
        jne     fail
        mov     ecx, OTHER
        call    mpu401_release_task
        cmp     rax, APP_ENOTREADY
        jne     fail
        cmp     qword [mpu401_owner], 0
        jne     fail
        mov     eax, 33
        jmp     finish
fail:
        mov     eax, 34
finish:
        out     0xf4, eax
        ud2

mpu401_model_in:
        cmp     byte [attached], 0
        je      .absent
        cmp     dx, MPU_DATA
        je      .read_data
        cmp     dx, MPU_STATUS
        jne     fail
        xor     eax, eax
        cmp     byte [reply], 0
        jne     .tx
        mov     al, MPU_RX_EMPTY
.tx:
        cmp     byte [permanent_busy], 0
        jne     .busy
        cmp     byte [tx_delay], 0
        je      .ready
        dec     byte [tx_delay]
.busy:
        or      al, MPU_TX_BUSY
.ready:
        ret
.read_data:
        xor     eax, eax
        xchg    al, [reply]
        ret
.absent:
        mov     al, 0xff
        ret

mpu401_model_out:
        cmp     byte [attached], 1
        jne     fail
        cmp     byte [tx_delay], 0
        jne     fail
        cmp     byte [permanent_busy], 0
        jne     fail
        mov     byte [tx_delay], 2
        cmp     dx, MPU_DATA
        je      .data
        cmp     dx, MPU_STATUS
        jne     fail
        cmp     al, MPU_CMD_UART
        je      .enter_uart
        cmp     al, MPU_CMD_RESET
        jne     fail
        inc     dword [resets]
        cmp     byte [uart], 1
        je      .already_uart
        mov     byte [reply], MPU_ACK
.already_uart:
        mov     byte [uart], 0
        ret
.enter_uart:
        mov     byte [uart], 1
        mov     byte [reply], MPU_ACK
        ret
.data:
        cmp     byte [uart], 1
        jne     fail
        mov     edx, [data_bytes]
        cmp     edx, 9
        jae     fail
        lea     r10, [midi_data]
        mov     [r10 + rdx], al
        inc     dword [data_bytes]
        ret

include '../../kernel/drivers/audio/mpu401.inc'

expected db 0x9f, 50, 100, 0x9f, 50, 0, 0xbf, 120, 0
.end:

section '.data' data readable writeable
mpu401_owner dq 0
mpu401_present db 0
attached db 0
reply db 0
uart db 0
tx_delay db 0
permanent_busy db 0
resets dd 0
data_bytes dd 0
midi_data rb 9
