; Native notification bridge for the downloader.
virtual at CMM_DATA
notice_request rb NOTICE_TEXT_MAX+NOTICE_REQ_TEXT
end virtual

dl_notice:
        push rbp
        push rbx
        push r12
        push r13
        push r14
        push r15
        mov r12,rdi
        mov r13d,esi
        lea rdi,[notice_request+NOTICE_REQ_TEXT]
        lea rsi,[notice_title]
        mov ecx,NOTICE_TEXT_MAX-1
.copy_title:
        lodsb
        test al,al
        jz .title_done
        stosb
        dec ecx
        jnz .copy_title
        jmp .finish
.title_done:
        mov al,10
        stosb
        dec ecx
        jz .finish
        mov rsi,r12
.copy_message:
        lodsb
        test al,al
        jz .finish
        stosb
        dec ecx
        jnz .copy_message
.finish:
        mov byte [rdi],0
        lea rax,[notice_request+NOTICE_REQ_TEXT]
        mov rdx,rdi
        sub rdx,rax
        mov dword [notice_request+NOTICE_REQ_LENGTH],edx
        mov dword [notice_request+NOTICE_REQ_ICON],r13d
        mov dword [notice_request+NOTICE_REQ_FLAGS],NOTICE_TITLE
        mov dword [notice_request+NOTICE_REQ_CURRENT],0
        mov dword [notice_request+NOTICE_REQ_MAXIMUM],100
        lea rsi,[notice_request]
        mov edi,SYSTEM_NOTICE_POST
        mov eax,SYS_SYSTEM
        syscall
        pop r15
        pop r14
        pop r13
        pop r12
        pop rbx
        pop rbp
        ret
notice_title db 'Download manager',0
