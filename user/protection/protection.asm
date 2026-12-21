; Native port of programs/testing/protection/test.asm.
WINDOW_CLIENT_WIDTH = 360
WINDOW_CLIENT_HEIGHT = 265
DEMO_X = 200
DEMO_Y = 200
include '../common/rgb-demo.inc'
include '../common/process.inc'
include '../common/debuglog.inc'

virtual at RGB_DATA_END
report rb 96
align 16
rb 4096
fallback_top:
end virtual

main:
        set_native_caption title
.paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xffffff
        canvas_text 20,16,0,header
        canvas_text 20,42,0,hint
        xor     r12d,r12d
        mov     r13d,68
.row:
        canvas_box 31,r13d,15,15,0x6888b8
        lea     rax,[labels]
        mov     edi,60
        mov     esi,r13d
        xor     edx,edx
        mov     rcx,[rax+r12*8]
        call    draw_text
        add     r13d,26
        inc     r12d
        cmp     r12d,7
        jb      .row
        call    present_canvas
.wait:
        mov     eax,SYS_WAIT_EVENT
        mov     edi,EVENT_KEY or EVENT_POINTER or EVENT_REDRAW
        mov     rsi,EVENT_FOREVER
        syscall
        test    eax,eax
        js      quit
        test    eax,EVENT_REDRAW
        jnz     .paint
        test    eax,EVENT_POINTER
        jnz     .pointer
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,1
        je      quit
        jmp     .wait
.pointer:
        mov     eax,SYS_POLL
        mov     edi,POLL_CLIENT
        syscall
        test    edx,POLL_PRESS
        jz      .wait
        movzx   ecx,ax
        sub     ecx,31
        cmp     ecx,15
        jae     .wait
        shr     eax,16
        sub     eax,68
        xor     edx,edx
        mov     ecx,26
        div     ecx
        cmp     edx,15
        jae     .wait
        cmp     eax,7
        jae     .wait
        mov     r12d,eax
        mov     eax,10
        mov     edi,PROCESS_EXCEPTION_HANDLER
        lea     rsi,[caught]
        mov     edx,(1 shl 12) or (1 shl 13) or (1 shl 14)
        lea     r10,[fallback_top]
        syscall
        test    rax,rax
        js      quit
        lea     rdx,[actions]
        jmp     qword [rdx+r12*8]

; The process has no I/O grants. Only the selected operation may run.
disable_irq:
        cli
        jmp     unexpected
enable_irq:
        sti
        jmp     unexpected
write_low:
        mov     eax,0x10000
        mov     byte [rax],1
        jmp     unexpected
jump_low:
        mov     eax,0x10000
        jmp     rax
bad_stack:
        xor     esp,esp
        push    rax
        lea     rsp,[fallback_top]
        jmp     unexpected
read_port:
        in      al,0x60
        jmp     unexpected
write_port:
        out     0x60,al
unexpected:
        xor     r13d,r13d
        jmp     describe

; Keep the original exit-after-selection behavior. Report the observed
; CPU vector, including when the frame arrived on the alternate stack.
caught:
        mov     r13,[rsp+EXCEPTION_VECTOR]
describe:
        cld
        lea     rdi,[report]
        lea     rsi,[prefix]
        mov     ecx,prefix.end-prefix
        rep     movsb
        lea     rax,[labels]
        mov     rsi,[rax+r12*8]
.copy:
        lodsb
        test    al,al
        jz      .vector
        stosb
        jmp     .copy
.vector:
        test    r13,r13
        jnz     .number
        lea     rsi,[no_fault]
        mov     ecx,no_fault.end-no_fault
        rep     movsb
        jmp     .complete
.number:
        mov     ax,' #'
        stosw
        mov     rax,r13
        call    format_decimal
        mov     byte [rdi-1],10
.complete:
        lea     rdx,[report]
        sub     rdi,rdx
        mov     edx,edi
        lea     rsi,[report]
        mov     edi,SYSTEM_DEBUG_WRITE
        mov     eax,SYS_SYSTEM
        syscall
        jmp     quit

title db 'Kolibri protection test'
.end:
header db '64-bit user mode protection test',0
hint db 'Open debug board for result information',0
prefix db 'TEST: '
.end:
no_fault db ' NO TRAP',10
.end:
actions dq disable_irq,enable_irq,write_low,jump_low,bad_stack,read_port,write_port
labels dq cli_text,sti_text,write_text,jump_text,stack_text,in_text,out_text
cli_text db 'CLI',0
sti_text db 'STI',0
write_text db 'MOV [0x10000],BYTE 1',0
jump_text db 'JMP 0x10000',0
stack_text db 'MOV RSP,0 & PUSH RAX',0
in_text db 'IN AL,0x60',0
out_text db 'OUT 0x60,AL',0
