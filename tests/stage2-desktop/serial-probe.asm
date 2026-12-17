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
        mov     r14b,'V'
        call    serial_port_init
        test    eax,eax
        jz      fail
        lea     rdi,[in_data]
        call    serial_port_get_version
        test    rax,rax
        jnz     fail
        cmp     dword [in_data],0x00010001
        jne     fail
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
        mov     r14b,'E'
        call    enumerate_ports
        mov     r14b,'B'
        mov     r8d,SERIAL_BREAK
        mov     rdx,0x100000001
        call    serial_port_call
        cmp     rax,-1
        jne     fail
        mov     r14b,'M'
        mov     r8d,SERIAL_MODEM_SET
        xor     edx,edx
        xor     r10d,r10d
        call    serial_port_call
        cmp     rax,-1
        jne     fail
        mov     r8d,SERIAL_MODEM_SET
        mov     edx,0x100
        mov     r10d,SERIAL_MODEM_DTR
        call    serial_port_call
        cmp     rax,-1
        jne     fail
        mov     r8d,SERIAL_MODEM_SET
        xor     edx,edx
        mov     r10d,SERIAL_MODEM_DTR
        call    serial_port_call
        test    rax,rax
        jnz     fail
        mov     r8d,SERIAL_MODEM_SET
        mov     edx,SERIAL_MODEM_DTR
        mov     r10d,SERIAL_MODEM_DTR
        call    serial_port_call
        test    rax,rax
        jnz     fail
        mov     r8d,SERIAL_MODEM_GET
        call    serial_port_call
        cmp     dword [port],SERIAL_USB_PORT
        je      .ftdi_status
        test    rax,rax
        js      fail
        and     eax,0x600f              ; UART TX empty, no MSR delta bits
        cmp     eax,0x6000
        jne     fail
        mov     r8d,SERIAL_FTDI_LATENCY_GET
        call    serial_port_call
        cmp     rax,-1
        jne     fail
        jmp     .purge
.ftdi_status:
        cmp     rax,0x60b0             ; QEMU socket serial reports CTS, DSR, DCD and TX idle
        jne     fail
        mov     r14b,'L'
        mov     r8d,SERIAL_FTDI_LATENCY_SET
        xor     edx,edx
        call    serial_port_call
        cmp     rax,-1
        jne     fail
        mov     r8d,SERIAL_FTDI_LATENCY_SET
        mov     rdx,0x100000001
        call    serial_port_call
        cmp     rax,-1
        jne     fail
        mov     r8d,SERIAL_FTDI_LATENCY_SET
        mov     edx,7
        call    serial_port_call
        test    rax,rax
        jnz     fail
        mov     r8d,SERIAL_FTDI_LATENCY_GET
        call    serial_port_call
        cmp     rax,7
        jne     fail
        mov     r14b,'P'
        mov     r8d,SERIAL_FTDI_EVENT_CHAR
        mov     edx,0x200
        call    serial_port_call
        cmp     rax,-1
        jne     fail
        mov     r8d,SERIAL_FTDI_ERROR_CHAR
        mov     rdx,0x100000001
        call    serial_port_call
        cmp     rax,-1
        jne     fail
.purge:
        mov     r14b,'p'
        mov     r8d,SERIAL_PURGE
        xor     edx,edx
        call    serial_port_call
        cmp     rax,-1
        jne     fail
        mov     r8d,SERIAL_PURGE
        mov     rdx,0x100000001
        call    serial_port_call
        cmp     rax,-1
        jne     fail
        mov     r8d,SERIAL_PURGE
        mov     edx,SERIAL_PURGE_TX or SERIAL_PURGE_RX
        call    serial_port_call
        cmp     rax,-1
        jne     fail
        mov     r8d,SERIAL_PURGE
        mov     edx,SERIAL_PURGE_RX
        call    serial_port_call
        test    rax,rax
        jnz     fail
        mov     r8d,SERIAL_PURGE
        mov     edx,SERIAL_PURGE_TX
        call    serial_port_call
        test    rax,rax
        jnz     fail
        cmp     dword [port],SERIAL_USB_PORT
        jne     .ownership
        mov     r14b,'F'
        mov     r8d,SERIAL_FTDI_FLOW
        mov     edx,SERIAL_FLOW_XON_XOFF+1
        call    serial_port_call
        cmp     rax,-1
        jne     fail
        mov     r8d,SERIAL_FTDI_FLOW
        mov     edx,SERIAL_FLOW_XON_XOFF
        call    serial_port_call
        test    rax,rax
        jnz     fail
        mov     r8d,SERIAL_FTDI_FLOW
        mov     edx,SERIAL_FLOW_NONE
        call    serial_port_call
        test    rax,rax
        jnz     fail
.ownership:
        lea     rdx, [competitor]
        lea     rax, [usb_competitor]
        cmp     dword [port],SERIAL_USB_PORT
        cmove   rdx,rax
        call    spawn
        cmp     rdx, 41
        jne     fail

        mov     r14b, 'C'
        lea     rsi,[invalid_stop]
        mov     edi,[port]
        call    serial_port_setup
        cmp     rax,-1
        jne     fail
        lea     rsi,[conf_7e2]
        mov     edi,[port]
        call    serial_port_setup
        test    rax,rax
        jnz     fail
        lea     rsi,[conf_8n1]
        mov     edi,[port]
        call    serial_port_setup
        test    rax,rax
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
        mov     r8d,SERIAL_PURGE
        mov     edx,SERIAL_PURGE_RX
        call    serial_port_call
        cmp     rax,-3
        jne     child_fail
        mov     r8d,SERIAL_FTDI_LATENCY_SET
        mov     edx,15
        call    serial_port_call
        cmp     rax,-3
        jne     child_fail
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
; Check count-only, a partial trailing entry, and ownership of the
; currently opened UART or FTDI bridge. Reuse the idle receive buffer.
enumerate_ports:
        mov     r8d,SERIAL_ENUMERATE
        xor     esi,esi
        xor     edx,edx
        call    serial_call
        test    rdx,rdx
        jnz     fail
        cmp     rax,2
        jb      fail
        cmp     rax,SERIAL_ACM_PORT2
        ja      fail
        mov     r13,rax
        mov     byte [in_data+SERIAL_ENTRY_BYTES],0x55
        lea     rsi,[in_data]
        mov     edx,2*SERIAL_ENTRY_BYTES-1
        mov     r8d,SERIAL_ENUMERATE
        call    serial_call
        cmp     rax,r13
        jne     fail
        cmp     rdx,1
        jne     fail
        cmp     byte [in_data+SERIAL_ENTRY_BYTES],0x55
        jne     fail
        cmp     dword [in_data+SERIAL_ENTRY_ID],1
        jne     fail
        cmp     dword [in_data+SERIAL_ENTRY_BUSY],1
        jne     fail
        lea     rsi,[in_data]
        mov     rdx,-1
        mov     r8d,SERIAL_ENUMERATE
        call    serial_call
        cmp     rax,r13
        jne     fail
        cmp     rdx,r13
        jne     fail
        lea     rsi,[in_data]
        mov     eax,[port]
.scan:
        cmp     eax,[rsi+SERIAL_ENTRY_ID]
        je      .match
        add     rsi,SERIAL_ENTRY_BYTES
        dec     edx
        jnz     .scan
        jmp     fail
.match:
        cmp     dword [rsi+SERIAL_ENTRY_BUSY],1
        jne     fail
        cmp     byte [rsi+SERIAL_ENTRY_DESCRIPTION],0
        je      fail
        mov     ecx,'uart'
        cmp     eax,SERIAL_USB_PORT
        jne     .driver
        mov     ecx,'usbf'
.driver:
        cmp     [rsi+SERIAL_ENTRY_DRIVER],ecx
        jne     fail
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

include '../../user/common/serial-port.inc'
invalid_stop dd SP_CONF_BYTES,9600
        db 8,SERIAL_CONF_STOP_BITS_1_5,SERIAL_CONF_PARITY_NONE,0
conf_7e2 dd SP_CONF_BYTES,9600
        db 7,SERIAL_CONF_STOP_BITS_2,SERIAL_CONF_PARITY_EVEN,0
conf_8n1 dd SP_CONF_BYTES,115200
        db 8,SERIAL_CONF_STOP_BITS_1,SERIAL_CONF_PARITY_NONE,0
