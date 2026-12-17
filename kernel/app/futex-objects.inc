; Original posix/futex.inc binds a user word to an independent FIFO.
; Keep handle serial numbers global and slots private to the process.
FUTEX_OBJECT_SCOPE = 2
FUTEX_OBJECT_ID = 0
FUTEX_OBJECT_WORD = 8
FUTEX_OBJECT_LIST = 16
FUTEX_OBJECT_SIZE = 32
assert (PROCESS_FUTEX_OBJECT_LIMIT and (PROCESS_FUTEX_OBJECT_LIMIT-1)) = 0
assert PROCESS_FUTEX_OBJECT_LIMIT < 256
assert task_threads - task_futex_objects = PROCESS_FUTEX_OBJECT_LIMIT * FUTEX_OBJECT_SIZE

app_futex_create:
        xor     edi,edi
        call    app_futex_check_word
        test    eax,eax
        jnz     app_h_process.ok       ; original failure result is zero
        xor     ecx,ecx
        lea     rsi,[rbp+task_futex_objects]
.scan:
        cmp     qword [rsi+FUTEX_OBJECT_ID],0
        je      .allocate
        add     rsi,FUTEX_OBJECT_SIZE
        inc     ecx
        cmp     ecx,PROCESS_FUTEX_OBJECT_LIMIT
        jb      .scan
        jmp     app_h_process.ok
.allocate:
        mov     rax,[app_futex_serial]
        add     rax,PROCESS_FUTEX_OBJECT_LIMIT
        js      app_h_process.ok
        mov     [app_futex_serial],rax
        inc     byte [rbp+task_futex_count]
        or      rax,rcx
        mov     [rsi+FUTEX_OBJECT_ID],rax
        mov     [rsi+FUTEX_OBJECT_WORD],r14
        lea     rcx,[rsi+FUTEX_OBJECT_LIST]
        mov     [rcx],rcx
        mov     [rcx+8],rcx
        jmp     app_h_process.out

; RSI = object, ZF if invalid. Handles never identify kernel pointers.
app_futex_find:
        mov     rax,[r12+CPU_FRAME_RSI]
        mov     esi,eax
        and     esi,PROCESS_FUTEX_OBJECT_LIMIT-1
        imul    esi,FUTEX_OBJECT_SIZE
        lea     rsi,[rbp+rsi+task_futex_objects]
        cmp     [rsi+FUTEX_OBJECT_ID],rax
        jne     .missing
        test    rax,rax
        ret
.missing:
        xor     eax,eax
        ret

app_futex_destroy:
        call    app_futex_find
        jz      app_h_process.invalid
        lea     rcx,[rsi+FUTEX_OBJECT_LIST]
        cmp     [rcx],rcx
        jne     app_h_process.invalid
        dec     byte [rbp+task_futex_count]
        mov     qword [rsi+FUTEX_OBJECT_ID],0
        mov     qword [rsi+FUTEX_OBJECT_WORD],0
        jmp     app_h_process.ok
