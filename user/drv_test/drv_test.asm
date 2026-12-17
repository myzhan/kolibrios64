; Native console port of drivers/examples/test/drv_test.c.
include '../cmd/client.inc'
include '../common/system.inc'
include '../common/drivers.inc'
include '../common/decimal.inc'

DRV_ADD_FUNC = 0
virtual at 0x100600000
ioctl rb DRIVER_IO_SIZE
operands rd 2
sum rd 1
digits rb 12                           ; signed dword, including NUL
end virtual

start:
        print_text prompt
        call    getkey
        cmp     al,'1'
        je      .asm
        cmp     al,'2'
        je      .c
        print_text no_driver
        jmp     endipc
.asm:
        mov     edi,SYSTEM_DRIVER_LOAD
        lea     r12,[asm_name]
        mov     ebp,asm_name.end-asm_name
        jmp     .load
.c:
        mov     edi,SYSTEM_DRIVER_LOAD_PATH
        lea     r12,[c_path]
        mov     ebp,c_path.end-c_path
.load:
        mov     rsi,r12
        xor     edx,edx                  ; no optional service command line
        mov     eax,SYS_SYSTEM
        syscall
        mov     qword [ioctl+DRIVER_IO_HANDLE],rax
        print_text quote
        mov     rsi,r12
        mov     edx,ebp
        call    print
        cmp     qword [ioctl+DRIVER_IO_HANDLE],0
        jle     .load_error
        print_text loaded

        mov     dword [operands],43
        mov     dword [operands+4],532
        mov     qword [ioctl+DRIVER_IO_CODE],DRV_ADD_FUNC
        lea     rax,[operands]
        mov     qword [ioctl+DRIVER_IO_INPUT],rax
        mov     qword [ioctl+DRIVER_IO_INPUT_BYTES],8
        lea     rax,[sum]
        mov     qword [ioctl+DRIVER_IO_OUTPUT],rax
        mov     qword [ioctl+DRIVER_IO_OUTPUT_BYTES],4
        lea     rsi,[ioctl]
        mov     edi,SYSTEM_DRIVER_CONTROL
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .call_error
        cmp     rdx,4
        jne     .call_error

        mov     eax,[operands]
        call    print_int
        print_text plus
        mov     eax,[operands+4]
        call    print_int
        print_text equals
        mov     eax,[sum]
        call    print_int
        call    eol
        mov     eax,[operands]
        add     eax,[operands+4]
        cmp     [sum],eax
        jne     .wrong
        print_text correct
        jmp     endipc
.wrong:
        print_text incorrect
        jmp     endipc
.load_error:
        print_text not_loaded
        jmp     endipc
.call_error:
        print_text error_text
        jmp     endipc

; Format the returned value as a signed int, including INT32_MIN.
print_int:
        lea     rdi,[digits]
        cdqe
        test    rax,rax
        jns     .decimal
        mov     byte [rdi],'-'
        inc     rdi
        neg     rax
.decimal:
        call    format_decimal
        lea     rsi,[digits]
        lea     rdx,[rdi-1]
        sub     rdx,rsi
        jmp     print

asm_name db 'asm_drv'
.end:   db 0
c_path db '/sys/drivers/c_drv.dll'
.end:   db 0
prompt db 'Which driver?',10,'1 - asm_drv.sys',10,'2 - c_drv.dll',10
.end:
no_driver db 'No driver selected!',10
.end:
quote db 39
.end:
loaded db 39,' driver is load!',10
.end:
not_loaded db 39,' driver not load!',10
.end:
error_text db 'Error!',10
.end:
plus db ' + '
.end:
equals db '  = '
.end:
correct db 'True!',10
.end:
incorrect db 'False!',10
.end:
