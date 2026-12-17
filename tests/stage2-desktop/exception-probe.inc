; Original 68.24/25: delivery clears the vector bit. No re-arm means
; the next matching fault takes the ordinary process teardown path.
EXC_MASK = (1 shl 6) or (1 shl 14)
check_exceptions:
        mov     r14b,'X'
        ; No handler, no usable stack. A controlled read preserves all
        ; registers and transfers to the full native continuation above 4G.
        mov     rbx,rsp
        mov     edi,PROCESS_BLOCK_ALLOC
        mov     esi,4096
        call    process
        test    rax,rax
        jle     failure
        mov     r9,rax
        mov     rsi,rax
        mov     edi,PROCESS_BLOCK_FREE
        call    process
        test    eax,eax
        jnz     failure
        mov     edi,PROCESS_EXCEPTION_CONTROL
        lea     rsi,[.recovered]
        mov     eax,0x12345678
        xor     esp,esp
        mov     eax,[r9]
        mov     rsp,rbx
        jmp     failure
.recovered:
        mov     rcx,rsp
        mov     rsp,rbx
        test    rcx,rcx
        jnz     failure
        cmp     eax,0x12345678
        jne     failure
        cmp     rdi,PROCESS_EXCEPTION_CONTROL
        jne     failure
        lea     rcx,[.recovered]
        cmp     rsi,rcx
        jne     failure
        mov     edi,PROCESS_EXCEPTION_HANDLER
        lea     rsi,[payload]
        mov     edx,EXC_MASK
        xor     r10d,r10d
        call    process
        cmp     rax,-1
        jne     failure
        lea     rsi,[.handler]
        lea     r10,[start+128]
        and     r10,-8
        call    process
        cmp     rax,-11
        jne     failure
        lea     r10,[spawn_test_pages+8192]
        or      edx,1 shl 7
        call    process
        or      rax,rdx
        or      rax,r8
        jnz     failure
        mov     edi,PROCESS_EXCEPTION_STATE
        mov     esi,32
        mov     edx,1
        call    process
        cmp     rax,-1
        jne     failure
        mov     esi,6
        mov     edx,2
        call    process
        cmp     rax,-1
        jne     failure
        mov     rbx,rsp
        xor     r15d,r15d
        ; EXPT never intercepts a non-page-fault vector.
        mov     edi,PROCESS_EXCEPTION_CONTROL
        lea     rsi,[failure]
        lea     r13,[.first]
.first:
        ud2
        cmp     r15d,1
        jne     failure
        cmp     rsp,rbx
        jne     failure
        mov     edi,PROCESS_EXCEPTION_STATE
        mov     esi,6
        mov     edx,1
        call    process
        test    rax,rax
        jnz     failure
        call    process
        cmp     rax,1
        jne     failure
        ; The interrupted stack is unusable. The return executes on
        ; the registered fallback stack, then switches back explicitly.
        lea     r13,[.second]
        xor     esp,esp
.second:
        ud2
        lea     rax,[spawn_test_pages+8192]
        cmp     rsp,rax
        mov     rsp,rbx
        jne     failure
        cmp     r15d,2
        jne     failure

        ; Check the saved fault address against a just-released block.
        mov     edi,PROCESS_BLOCK_ALLOC
        mov     esi,4096
        call    process
        test    rax,rax
        jle     failure
        mov     rsi,rax
        mov     edi,PROCESS_BLOCK_FREE
        call    process
        test    rax,rax
        jnz     failure
        mov     r9,rsi
        mov     edi,PROCESS_EXCEPTION_CONTROL
        lea     rsi,[.write_recovered]
        mov     dword [r9],1
        jmp     failure
.write_recovered:
        cmp     rsp,rbx
        jne     failure
        ; The previous controlled write did not consume the #PF mask.
        ; A non-executable continuation must fall back to the handler.
        lea     rsi,[spawn_test_pages]
        lea     r13,[.page]
.page:
        mov     eax,[r9]
.resume:
        cmp     r15d,3
        jne     failure
        mov     edi,PROCESS_EXCEPTION_HANDLER
        xor     esi,esi
        xor     edx,edx
        xor     r10d,r10d
        call    process
        lea     rcx,[.handler]
        cmp     rax,rcx
        jne     failure
        test    rdx,rdx
        jnz     failure
        lea     rcx,[spawn_test_pages+8192]
        cmp     r8,rcx
        jne     failure
        lea     rdx,[exception_arg]
        call    spawn_probe
        mov     rbx,rax
        call    wait_child
        cmp     rdx,-9
        jne     failure
        ret
.handler:
        cmp     [rsp+EXCEPTION_IP],r13
        jne     failure
        cmp     qword [rsp+EXCEPTION_VECTOR],14
        je      .page_handler
        cmp     qword [rsp+EXCEPTION_VECTOR],6
        jne     failure
        cmp     qword [rsp+EXCEPTION_ADDRESS],0
        jne     failure
        cmp     qword [rsp+EXCEPTION_ERROR],0
        jne     failure
        xor     eax,eax
        test    r15d,r15d
        cmovz   rax,rbx
        cmp     [rsp+EXCEPTION_OLD_SP],rax
        jne     failure
        add     qword [rsp+EXCEPTION_IP],2
        inc     r15d
        ret     32
.page_handler:
        xor     edi,edi
        cmp     [rsp+EXCEPTION_ADDRESS],r9
        jne     failure
        test    byte [rsp+EXCEPTION_ERROR],4
        jz      failure
        lea     rax,[.resume]
        mov     [rsp+EXCEPTION_IP],rax
        inc     r15d
        ret     32

exception_child:
        mov     edi,PROCESS_EXCEPTION_HANDLER
        lea     rsi,[.once]
        mov     edx,1 shl 6
        xor     r10d,r10d
        call    process
        test    rax,rax
        jnz     child_error
        xor     ebx,ebx
        ud2
        cmp     ebx,1
        jne     child_error
        ud2
        jmp     child_error
.once:
        inc     ebx
        add     qword [rsp+EXCEPTION_IP],2
        ret     32
exception_arg db 'X',0
