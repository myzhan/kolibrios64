; Relocatable runtime prefix for -Oexe. All code/data references within
; the copy are RIP-relative. RBX points to the executable's zeroed RW area,
; RBP to its RX base and R12D counts the separate GOSUB return stack.
bas_image:
        db 'K64APP01'
        dd 24,bas_start-bas_image
        dq PROCESS_IMAGE_LONG_ARGUMENTS
bas_index dd 0
bas_limit dd 0
bas_optional dd 0
bas_start:
        cld
        lea     rbp,[bas_image]
        mov     rbx,0x100600000
        xor     r12d,r12d
        mov     edi,2                   ; CONSOLE_INFO
        mov     eax,14
        syscall
        cmp     eax,1
        je      bas_begin
        ; Double-clicking a compiled program starts its own terminal.
        mov     rax,'--exec "'
        mov     [rbx],rax
        mov     edi,PROCESS_EXEC_PATH
        lea     rsi,[rbx+8]
        mov     edx,4096-9
        mov     eax,10
        syscall
        test    rax,rax
        js      bas_failure
        mov     word [rbx+rax+8],'"'
        mov     edi,PROCESS_SPAWN_CHECKED
        lea     rsi,[bas_terminal]
        mov     rdx,rbx
        mov     eax,10
        syscall
        test    rax,rax
        js      bas_failure
bas_exit:
        xor     edi,edi
        jmp     bas_quit
bas_failure:
        mov     edi,1
bas_quit:
        xor     eax,eax
        syscall
        ud2
bas_terminal db '/PROGRAMS/TERM.BIN',0

bas_call:
        cmp     r12d,[bas_limit]
        jae     bas_depth
        pop     qword [rbx+r12*8+8192]
        inc     r12d
bas_jump:
        mov     edx,[bas_index]
        add     rdx,rbp
.loop:
        mov     ecx,[rdx+4]
        test    ecx,ecx
        jz      bas_label
        cmp     [rdx],eax
        je      .found
        jl      .next
        cmp     dword [bas_optional],0
        je      .found
.next:
        add     rdx,8
        jmp     .loop
.found:
        add     rcx,rbp
        jmp     rcx
bas_return:
        test    r12d,r12d
        jz      bas_underflow
        dec     r12d
        jmp     qword [rbx+r12*8+8192]

bas_neg:
        neg     eax
        jmp     bas_check
bas_plus:
        add     eax,ecx
        jmp     bas_check
bas_minus:
        sub     ecx,eax
        mov     eax,ecx
        jmp     bas_check
bas_mul:
        imul    eax,ecx
        jmp     bas_check
bas_div:
        test    eax,eax
        jz      bas_zero
        xchg    eax,ecx
        cdq
        idiv    ecx
bas_check:
        movsx   edx,ax
        cmp     edx,eax
        jne     bas_overflow
        ret

; INPUT reads signed decimal tokens separated by whitespace or commas.
bas_input:
        xor     r13d,r13d
        xor     r14d,r14d
.skip:
        call    bas_get
        cmp     al,'-'
        sete    r14b
        cmp     al,'-'
        je      .sign
        jmp     .test
.sign:
        call    bas_get
.test:
        sub     al,'0'
        cmp     al,9
        ja      .skip
.digit:
        movzx   eax,al
        imul    r13d,r13d,10
        add     r13d,eax
        cmp     r13d,32768
        ja      bas_overflow
        call    bas_get
        sub     al,'0'
        cmp     al,9
        jbe     .digit
        mov     eax,r13d
        test    r14d,r14d
        jnz     bas_neg
        jmp     bas_check
bas_get:
        mov     ecx,[rbx+104]
        cmp     ecx,[rbx+108]
        jb      .ready
        mov     dword [rbx+108],0
.read:
        mov     edi,0
        lea     rsi,[rbx+112]
        mov     edx,1
        mov     eax,14
        syscall
        cmp     eax,1
        jne     bas_failure
        mov     al,[rbx+112]
        cmp     al,4
        je      bas_failure
        mov     ecx,[rbx+108]
        cmp     al,8
        jne     .character
        test    ecx,ecx
        jz      .read
        dec     dword [rbx+108]
        call    bas_string
        db 8,' ',8,0
        jmp     .read
.character:
        cmp     al,13
        je      .enter
        cmp     al,10
        je      .enter
        cmp     ecx,255
        jae     .read
        cmp     al,32
        jb      .read
        mov     [rbx+rcx+512],al
        inc     dword [rbx+108]
        mov     edx,1
        lea     rsi,[rbx+112]
        call    bas_write
        jmp     .read
.enter:
        mov     byte [rbx+rcx+512],10
        inc     dword [rbx+108]
        call    bas_newline
        xor     ecx,ecx
.ready:
        mov     al,[rbx+rcx+512]
        inc     ecx
        mov     [rbx+104],ecx
        ret

bas_number:
        mov     r8d,eax
        test    eax,eax
        jns     .positive
        neg     eax
.positive:
        lea     rsi,[rbx+144]
        mov     ecx,10
.digit:
        xor     edx,edx
        div     ecx
        add     dl,'0'
        dec     rsi
        mov     [rsi],dl
        test    eax,eax
        jnz     .digit
        test    r8d,r8d
        jns     .write
        dec     rsi
        mov     byte [rsi],'-'
.write:
        lea     rdx,[rbx+144]
        sub     rdx,rsi
        jmp     bas_write
bas_newline:
        call    bas_string
        db 10,0
        ret
; The return address points to the literal immediately after the call.
bas_string:
        pop     rsi
        xor     edx,edx
.scan:
        cmp     byte [rsi+rdx],0
        je      .end
        inc     edx
        jmp     .scan
.end:
        lea     rax,[rsi+rdx+1]
        push    rax
bas_write:
        test    edx,edx
        jz      .done
        mov     edi,1
        mov     eax,14
        syscall
        test    rax,rax
        jle     bas_failure
        add     rsi,rax
        sub     rdx,rax
        jmp     bas_write
.done:
        ret

bas_zero:
        call    bas_string
        db 'Runtime error: Divide by zero',10,0
        jmp     bas_failure
bas_overflow:
        call    bas_string
        db 'Runtime error: Overflow',10,0
        jmp     bas_failure
bas_label:
        call    bas_string
        db 'Runtime error: Invalid line number',10,0
        jmp     bas_failure
bas_depth:
        call    bas_string
        db 'Runtime error: Too many GOSUBs',10,0
        jmp     bas_failure
bas_underflow:
        call    bas_string
        db 'Runtime error: RETURN without GOSUB',10,0
        jmp     bas_failure
bas_begin:
        db 0xe9                         ; skip the emitted line index
        dd 0
bas_body:
