; AMD64 port of ktcc/libc.obj/source/setjmp/{setjmp,longjmp}.s.
; Save the caller's stack after the return, plus the SysV nonvolatile
; registers and floating-point control state. No signal mask is changed.
setjmp:
        mov [rdi],rbx
        mov [rdi+8],rbp
        mov [rdi+16],r12
        mov [rdi+24],r13
        mov [rdi+32],r14
        mov [rdi+40],r15
        lea rax,[rsp+8]
        mov [rdi+48],rax
        mov rax,[rsp]
        mov [rdi+56],rax
        stmxcsr [rdi+64]
        fnstcw [rdi+68]
        xor eax,eax
        ret

longjmp:
        mov eax,esi
        cmp eax,1
        adc eax,0                  ; longjmp(env, 0) resumes with 1
        mov rbx,[rdi]
        mov rbp,[rdi+8]
        mov r12,[rdi+16]
        mov r13,[rdi+24]
        mov r14,[rdi+32]
        mov r15,[rdi+40]
        ldmxcsr [rdi+64]
        fldcw [rdi+68]
        mov rsp,[rdi+48]
        jmp qword [rdi+56]
