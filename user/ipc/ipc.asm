; SPDX-License-Identifier: NOASSERTION
; programs/develop/examples/ipc/ipc.asm, native function 60 equivalent.
; Keep the PID + message field, fixed 20-byte sends, and nine visible rows.
use64
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0

WINDOW_CLIENT_WIDTH = 384
WINDOW_CLIENT_HEIGHT = 272
include '../common/window.inc'
include '../common/console.inc'
include '../common/process.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'

INK = 0x224466
BUTTON = 0x5588dd
QUEUE_SIZE = 1000
BODY = 20
INPUT_MAX = 19+1+BODY
VISIBLE = 9
ROW_SIZE = 48
ROW_TEXT = 24

virtual at 0x100600000
frame       rd CLIENT_W*CLIENT_H
inbox       rb QUEUE_SIZE
rows        rb VISIBLE*ROW_SIZE
row_count   rd 1
input_len   rd 1
message     rb INPUT_MAX+BODY+1
own_pid     rb 24
notice      rq 1
end virtual

start:
        cld
        mov     edx,100 or (100 shl 16)
        ; Optional 'right' places another example alongside the first.
        test    rdi,rdi
        jz      .place
        cmp     dword [rdi],'righ'
        jne     .place
        cmp     word [rdi+4],'t'
        jne     .place
        mov     edx,536 or (100 shl 16)
.place:
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        xor     r10d,r10d
        syscall
        test    rax,rax
        js      quit
        set_native_caption title
        mov     edi,PROCESS_SELF
        call    process
        lea     rdi,[own_pid]
        call    format_pid
        mov     edi,PROCESS_IPC_REGISTER
        lea     rsi,[inbox]
        mov     edx,QUEUE_SIZE
        call    process
        test    rax,rax
        js      quit
redraw:
        call    paint
wait_input:
        mov     edi,EVENT_MASK or EVENT_REDRAW
        ; IPC is level-triggered. Once the screen is full, leave excess
        ; records in the kernel-visible mailbox until the user pops a row.
        cmp     dword [row_count],VISIBLE
        jae     .wait
        or      edi,EVENT_IPC
.wait:
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,eax
        js      quit
        test    eax,EVENT_KEY
        jnz     key
        test    eax,EVENT_POINTER
        jnz     pointer
        test    eax,EVENT_IPC
        jz      redraw
        call    receive
        jmp     redraw
quit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2
process:
        mov     eax,SYS_PROCESS
        syscall
        ret

pointer:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      wait_input
        movzx   ecx,ax
        shr     eax,16
        sub     ecx,16
        cmp     ecx,352
        jae     wait_input
        sub     eax,36
        cmp     eax,22
        jb      clear_input
        sub     eax,52
        cmp     eax,20
        jae     wait_input
        cmp     ecx,296
        jb      wait_input
pop_row:
        mov     ecx,[row_count]
        test    ecx,ecx
        jz      wait_input
        dec     ecx
        mov     [row_count],ecx
        imul    ecx,ROW_SIZE
        lea     rdi,[rows]
        lea     rsi,[rdi+ROW_SIZE]
        rep     movsb
        jmp     redraw
key:
        mov     eax,SYS_READ_KEY
        syscall
        test    dl,0x80
        jnz     wait_input
        cmp     edx,0x153                ; Delete = POP
        je      pop_row
        cmp     edx,1
        jne     .text
        cmp     dword [input_len],0
        je      quit
        jmp     clear_input
.text:
        cmp     edx,0x1c
        je      send
        cmp     edx,0x11c
        je      send
        mov     ecx,[input_len]
        lea     rdi,[message]
        cmp     edx,0x0e
        jne     .append
        test    ecx,ecx
        jz      wait_input
        dec     ecx
        mov     byte [rdi+rcx],0
        jmp     .changed
.append:
        cmp     ecx,INPUT_MAX
        jae     wait_input
        cmp     eax,32
        jb      wait_input
        cmp     eax,126
        ja      wait_input
        cmp     al,'a'
        jb      .store
        cmp     al,'z'
        ja      .store
        sub     al,32
.store:
        mov     [rdi+rcx],al
        inc     ecx
.changed:
        mov     [input_len],ecx
        mov     qword [notice],0
        jmp     redraw
clear_input:
        mov     qword [notice],0
reset_field:
        mov     dword [input_len],0
        lea     rdi,[message]
        mov     ecx,INPUT_MAX+BODY+1
        xor     eax,eax
        rep     stosb
        jmp     redraw

; As in the original, four digits can be followed immediately by text.
; A colon also permits a longer native PID. Never truncate or wrap a PID.
send:
        lea     r12,[message]
        mov     r13d,[input_len]
        mov     rdi,r12
        ; Only a colon immediately following the digit prefix separates
        ; the PID. In the legacy form 0004HI:THERE the colon is payload.
.scan:
        movzx   eax,byte [rdi]
        cmp     al,':'
        je      .separator
        sub     eax,'0'
        cmp     eax,9
        ja      .fixed
        inc     rdi
        jmp     .scan
.separator:
        mov     r14,rdi
        inc     rdi
        add     r13,r12
        sub     r13,rdi
        jmp     .parse
.fixed:
        lea     r14,[r12+4]
        mov     rdi,r14
        sub     r13d,4
.parse:
        cmp     r13d,BODY
        ja      .invalid
        test    r13d,r13d
        jz      .invalid
        mov     r15,rdi
        xor     esi,esi
.digit:
        cmp     r12,r14
        jae     .lookup
        movzx   eax,byte [r12]
        sub     eax,'0'
        cmp     eax,9
        ja      .invalid
        imul    rsi,rsi,10
        jo      .invalid
        add     rsi,rax
        jo      .invalid
        inc     r12
        jmp     .digit
.lookup:
        test    rsi,rsi
        jz      .invalid
        mov     edi,PROCESS_THREAD_LOOKUP
        xor     edx,edx                 ; main thread of target PID
        call    process
        test    rax,rax
        js      .missing
        mov     rsi,rax
        mov     rdx,r15
        mov     r10d,BODY
        mov     edi,PROCESS_IPC_SEND
        call    process
        test    rax,rax
        jnz     .error
        lea     rax,[sent]
        mov     [notice],rax
        jmp     reset_field
.error:
        cmp     rax,-3
        je      .missing
        lea     rcx,[not_ready]
        cmp     rax,-7
        je      .report
        lea     rcx,[full]
        cmp     rax,-10
        je      .report
        lea     rcx,[busy]
        jmp     .report
.invalid:
        lea     rcx,[bad_input]
        jmp     .report
.missing:
        lea     rcx,[no_pid]
.report:
        mov     [notice],rcx
        jmp     redraw

; Hold IPC_LOCK only for the bounded mailbox copy. Unlike the old 32-bit
; ipc_message_pop the move count excludes the header and removed record.
receive:
        lea     rbx,[inbox]
        mov     eax,1
        xchg    eax,[rbx+IPC_LOCK]
        test    eax,eax
        jnz     .done
        mov     ecx,[rbx+IPC_USED]
        cmp     ecx,IPC_HEADER+IPC_DATA
        jbe     .unlock
        lea     rdi,[rbx+IPC_HEADER]
        mov     r12,[rdi+IPC_SENDER]
        mov     r13,[rdi+IPC_LENGTH]
        mov     ebp,[row_count]
        imul    ebp,ROW_SIZE
        lea     r14,[rows]
        add     r14,rbp
        lea     rsi,[rdi+IPC_DATA]
        lea     rdi,[r14+ROW_TEXT]
        mov     ecx,BODY
        cmp     r13,rcx
        cmovb   ecx,r13d
.copy:
        lodsb
        test    al,al
        jz      .terminate
        cmp     al,32
        jb      .dot
        cmp     al,126
        jbe     .store
.dot:
        mov     al,'.'
.store:
        stosb
        loop    .copy
.terminate:
        mov     byte [rdi],0
        lea     rdi,[rbx+IPC_HEADER]
        lea     rsi,[rdi+r13+IPC_DATA]
        mov     ecx,[rbx+IPC_USED]
        sub     ecx,r13d
        sub     ecx,IPC_DATA
        mov     [rbx+IPC_USED],ecx
        sub     ecx,IPC_HEADER
        rep     movsb
        mov     dword [rbx+IPC_LOCK],0
        mov     edi,PROCESS_THREAD_OWNER
        mov     rsi,r12
        call    process
        mov     rdi,r14
        test    rax,rax
        js      .gone
        call    format_pid
        jmp     .next
.gone:
        mov     dword [rdi],'????'
        mov     byte [rdi+4],0
.next:
        inc     dword [row_count]
.done:
        ret
.unlock:
        mov     dword [rbx+IPC_LOCK],0
        ret

format_pid:
        cmp     rax,1000
        jae     format_decimal
        mov     byte [rdi],'0'
        inc     rdi
        cmp     eax,100
        jae     format_decimal
        mov     byte [rdi],'0'
        inc     rdi
        cmp     eax,10
        jae     format_decimal
        mov     byte [rdi],'0'
        inc     rdi
        jmp     format_decimal

paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xffffff
        canvas_text 16,10,INK,pid_label
        canvas_text 216,10,0,own_pid
        canvas_box 16,36,352,22,BUTTON
        canvas_text 22,39,0,message
        mov     edi,[input_len]
        lea     edi,[22+rdi*8]
        canvas_box edi,39,1,16,0
        mov     rcx,[notice]
        test    rcx,rcx
        jnz     .label
        lea     rcx,[example]
.label:
        mov     edi,16
        mov     esi,64
        mov     edx,INK
        call    draw_text
        canvas_text 16,90,INK,received
        canvas_box 312,88,56,20,BUTTON
        canvas_text 328,90,INK,pop_label
        canvas_box 16,112,352,144,0xdddddd
        lea     r12,[rows]
        xor     r13d,r13d
.row:
        cmp     r13d,[row_count]
        jae     present_canvas
        imul    r14d,r13d,16
        add     r14d,112
        mov     edi,22
        mov     esi,r14d
        mov     edx,0xff0000
        mov     rcx,r12
        call    draw_text
        mov     edi,200
        mov     esi,r14d
        mov     edx,INK
        lea     rcx,[r12+ROW_TEXT]
        call    draw_text
        add     r12,ROW_SIZE
        inc     r13d
        jmp     .row

include '../common/canvas.inc'
title db 'IPC - START AT LEAST 2'
.end:
pid_label db 'PROCESS ID FOR THIS APP:',0
example db 'PID:MESSAGE   0130 EXAMPLE MESSAGE   Enter',0
received db 'RECEIVED:',0
pop_label db 'POP',0
sent db 'Message sent.',0
bad_input db 'Enter a PID and 1 to 20 characters.',0
no_pid db 'No such process.',0
not_ready db 'The process has no IPC receive area.',0
full db 'Mailbox full. Pop a message and retry.',0
busy db 'Mailbox busy. Press Enter to retry.',0
