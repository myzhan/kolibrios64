; Ring 3 probe for the native serial service, hosted only on the test disk.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../../user/common/system.inc'
include '../../user/common/serial.inc'
include '../../user/common/events.inc'

COM = 2
TOTAL = 2351

virtual at 0x100600000
out_data rb TOTAL
in_data  rb TOTAL
mark     rb 1
port     rd 1
end virtual

start:
        cld
        cmp     byte [rdi], 'd'
        je      removed_port_probe
        cmp     byte [rdi], 'r'
        je      replacement_port_probe
        mov     dword [port],COM
        cmp     byte [rdi],'u'
        je      .select_usb
        cmp     byte [rdi],'C'
        je      .select_usb
        cmp     byte [rdi],'H'
        jne     .role
.select_usb:
        mov     dword [port],SERIAL_USB_PORT
.role:
        cmp     byte [rdi], 'c'
        je      competing_child
        cmp     byte [rdi], 'C'
        je      competing_child
        cmp     byte [rdi], 'h'
        je      exiting_child
        cmp     byte [rdi], 'H'
        je      exiting_child
        mov     r14b, 'A'
        mov     r8d, SERIAL_INFO
        mov     esi, 1
        call    serial_call
        and     eax, SERIAL_DIAGNOSTICS or SERIAL_BUSY
        cmp     eax, SERIAL_DIAGNOSTICS or SERIAL_BUSY
        jne     fail
        mov     r8d, SERIAL_INFO
        call    serial_port_call
        cmp     eax, SERIAL_PRESENT
        jne     fail
        mov     r8d, SERIAL_OPEN
        mov     edx, 115201
        cmp     dword [port],SERIAL_USB_PORT
        jne     .invalid_baud
        mov     edx,1
.invalid_baud:
        mov     r10d, SERIAL_8N1
        call    serial_port_call
        cmp     rax, -1
        jne     fail
        call    open_port
        test    rax, rax
        jnz     fail
        lea     rdx, [competitor]
        lea     rax, [usb_competitor]
        cmp     dword [port],SERIAL_USB_PORT
        cmove   rdx,rax
        call    spawn
        cmp     rdx, 41
        jne     fail

        mov     r14b, 'C'
        mov     r8d, SERIAL_CONFIGURE
        mov     edx, 9600
        mov     r10d, SERIAL_7_BITS or SERIAL_PARITY_EVEN or SERIAL_EXTRA_STOP
        call    serial_port_call
        test    rax, rax
        jnz     fail
        mov     r8d, SERIAL_CONFIGURE
        mov     edx, 115200
        mov     r10d, SERIAL_8N1
        call    serial_port_call
        test    rax, rax
        jnz     fail

        mov     r14b, 'T'
        xor     ecx, ecx
        lea     rsi, [out_data]
.seed:
        imul    eax, ecx, 17
        mov     edx, ecx
        shr     edx, 8
        xor     eax, edx
        add     eax, 3
        mov     [rsi + rcx], al
        inc     ecx
        cmp     ecx, TOTAL
        jb      .seed

        xor     ebx, ebx
.write:
        mov     r8d, SERIAL_WRITE
        lea     rdx, [out_data]
        add     rdx, rbx
        mov     r10d, TOTAL
        sub     r10d, ebx
        cmp     r10d, 513
        jbe     .write_chunk
        mov     r10d, 513
.write_chunk:
        call    serial_port_call
        cmp     rax, SERIAL_AGAIN
        jne     .wrote
        call    sleep
        jmp     .write
.wrote:
        test    rax, rax
        jle     fail
        add     ebx, eax
        cmp     ebx, TOTAL
        jb      .write
        jne     fail

        mov     r14b, 'R'
.wait_bytes:
        mov     r8d, SERIAL_STATUS
        call    serial_port_call
        test    rax, rax
        js      fail
        test    r8, r8
        jnz     fail
        test    eax, eax
        jnz     .bad_pointer
        call    sleep
        jmp     .wait_bytes
.bad_pointer:
        mov     r8d, SERIAL_READ
        lea     rdx, [start]
        mov     r10d, 1
        call    serial_port_call
        cmp     rax, -11
        jne     fail
        xor     ebx, ebx
.read:
        mov     r8d, SERIAL_READ
        lea     rdx, [in_data]
        add     rdx, rbx
        mov     r10d, TOTAL
        sub     r10d, ebx
        cmp     r10d, 509
        jbe     .read_chunk
        mov     r10d, 509
.read_chunk:
        call    serial_port_call
        cmp     rax, SERIAL_AGAIN
        jne     .received
        call    sleep
        jmp     .read
.received:
        test    rax, rax
        jle     fail
        add     ebx, eax
        cmp     ebx, TOTAL
        jb      .read
        jne     fail
        xor     ecx, ecx
        lea     rsi, [in_data]
.compare:
        imul    eax, ecx, 31
        mov     edx, ecx
        shr     edx, 8
        xor     eax, edx
        add     eax, 9
        cmp     [rsi + rcx], al
        jne     fail
        inc     ecx
        cmp     ecx, TOTAL
        jb      .compare

        mov     r14b, 'X'
        mov     r8d, SERIAL_CLOSE
        call    serial_port_call
        test    rax, rax
        jnz     fail
        lea     rdx, [late_owner]
        lea     rax, [usb_late_owner]
        cmp     dword [port],SERIAL_USB_PORT
        cmove   rdx,rax
        call    spawn
        cmp     rdx, 42
        jne     fail
        call    open_port
        test    rax, rax
        jnz     fail
        cmp     dword [port],SERIAL_USB_PORT
        jne     .passed
        mov     r14b,'N'
        mov     byte [mark],'W'
        call    write_marker
        test    rax,rax
        jnz     fail
        xor     ebx,ebx
.after_reopen:
        mov     r8d,SERIAL_READ
        lea     rdx,[in_data]
        add     rdx,rbx
        mov     r10d,4
        sub     r10d,ebx
        call    serial_port_call
        cmp     rax,SERIAL_AGAIN
        jne     .received_reopen
        call    sleep
        jmp     .after_reopen
.received_reopen:
        test    rax,rax
        jle     fail
        add     ebx,eax
        cmp     ebx,4
        jb      .after_reopen
        cmp     dword [in_data],'NEXT'
        jne     fail
.passed:
        mov     byte [mark], 'P'
        jmp     report

removed_port_probe:
        mov     dword [port],SERIAL_USB_PORT
        mov     r14b,'U'
        call    open_port
        test    rax,rax
        jnz     fail
        mov     byte [mark],'D'
        call    write_marker
        test    rax,rax
        jnz     fail
.wait_remove:
        call    sleep
        mov     r8d,SERIAL_INFO
        call    serial_port_call
        test    eax,eax
        jnz     .wait_remove
        mov     r8d,SERIAL_STATUS
        call    serial_port_call
        cmp     rax,-3
        jne     fail
        mov     byte [mark],'Q'
        jmp     report

replacement_port_probe:
        mov     dword [port],SERIAL_USB_PORT
        mov     r14b,'V'
        call    open_port
        test    rax,rax
        jnz     fail
        mov     byte [mark],'B'
        jmp     report

competing_child:
        call    open_port
        cmp     rax, SERIAL_AGAIN
        jne     child_fail
        mov     edi, 41
        jmp     exit
exiting_child:
        call    open_port
        test    rax, rax
        jnz     child_fail
        mov     edi, 42
        jmp     exit
child_fail:
        mov     edi, 1
        jmp     exit

spawn:
        xor     edi, edi
        lea     rsi, [program]
        mov     eax, 10
        syscall
        test    rax, rax
        jle     fail
        mov     rsi, rax
        mov     edi, 11
        mov     eax, 10
        syscall
        test    rax, rax
        jnz     fail
        ret
sleep:
        xor     edi, edi
        mov     esi, 1
        mov     eax, SYS_WAIT_EVENT
        syscall
        ret
open_port:
        mov     r8d, SERIAL_OPEN
        mov     edx, 115200
        mov     r10d, SERIAL_8N1
serial_port_call:
        mov     esi, [port]
serial_call:
        mov     edi, SYSTEM_SERIAL
        mov     eax, SYS_SYSTEM
        syscall
        ret
fail:
        mov     [mark], r14b
report:
        call    write_marker
        xor     edi, edi
exit:
        xor     eax, eax
        syscall
        ud2
write_marker:
        xor     edi, edi
        lea     rsi, [marker]
        lea     rdx, [mark]
        mov     r10d, 1
        mov     eax, 11
        syscall
        ret

program db '/PROGRAMS/SERPROBE.BIN', 0
marker  db '/SERIAL.TXT', 0
competitor db 'c', 0
late_owner db 'h', 0
usb_competitor db 'C', 0
usb_late_owner db 'H', 0
