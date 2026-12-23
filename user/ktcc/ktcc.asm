; Native TinyCC 0.9.26, hosted by the KolibriOS64 console.
if ~ defined CMM_FRONTEND
        define tool_file 'TCC'
else
        define tool_file 'CMM'
end if
include '../common/coff-entry.inc'
include '../common/volumes.inc'
include '../common/clipboard.inc'

tool_main:
        mov r12,rdi
        lea rsi,[ktcc_initial]
        lea rdi,[ktcc_rw]
        mov ecx,ktcc_initial_end-ktcc_initial
        rep movsb
        mov rdi,r12
if defined CMM_FRONTEND
        mov esi,1
else
        xor esi,esi
end if
        jmp compiler_main

native_call:
        mov rax,rdi
        mov rdi,rsi
        mov rsi,rdx
        mov rdx,rcx
        mov r10,r8
        syscall
        ret
memcpy:
        mov rax,rdi
        mov rcx,rdx
        rep movsb
        ret
memset:
        mov r8,rdi
        mov rcx,rdx
        mov eax,esi
        rep stosb
        mov rax,r8
        ret
include 'core.inc'
if ktcc_rw+ktcc_initial_end-ktcc_initial > 0x100780000
        err 'TinyCC data overlaps compiler stack'
end if

; The linker copies this position-independent startup into each program.
; Header offsets 24..39 hold the entry address and the data image layout.
startup_template:
        lea rax,[program]
        ret
program:
        db 'K64APP01'
        dd 24,.start-program
        dq PROCESS_IMAGE_LONG_ARGUMENTS
.entry dq 0
.source dd 0
.count dd 0
.start:
        cld
        and rsp,-16
        mov r12,rdi
        lea rsi,[program]
        mov eax,[.source]
        add rsi,rax
        mov rdi,0x100600000
        mov ecx,[.count]
        rep movsb
        mov rdi,r12
        call qword [.entry]
        mov edi,eax
        xor eax,eax
        syscall
        ud2
        db 104-($-program) dup 0
.invoke:
        mov r10,r8
        xor r8d,r8d
        xor r9d,r9d
        jmp short .dispatch
        db 118-($-program) dup 0
.invoke6:
        ; SysV argument 7 lives above the return address.
        mov r10,r8
        mov r8,r9
        mov r9,[rsp+8]
.dispatch:
        mov rax,rdi
        mov rdi,rsi
        mov rsi,rdx
        mov rdx,rcx
        syscall
        ret
        db 144-($-program) dup 0
.media_generation:
        mov eax,SYS_VOLUMES
        mov edi,VOLUMES_SNAPSHOT
        syscall
        mov rax,r9
        ret
        db 160-($-program) dup 0
.clip_read:
        ; Return the type and encoding from the same snapshot as the bytes.
        push r8
        mov r8,rcx
        mov r10,rdx
        mov rdx,rsi
        mov esi,edi
        mov r9,-1
        mov edi,SYSTEM_CLIP_TYPED_SNAPSHOT
        mov eax,13
        syscall
        pop rdi
        mov [rdi],edx
        mov [rdi+4],r9d
        ret
        db 208-($-program) dup 0
