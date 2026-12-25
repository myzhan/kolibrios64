program:
        db 'K64APP01'
        dd 24,.start-program
        dq PROCESS_IMAGE_LONG_ARGUMENTS
if defined KTCC_CMD_CLIENT
        db 'CMDIPC64'
else if defined KTCC_GUI_CLIENT
.entry dq kt_entry
end if
if defined KTCC_CMD_CLIENT | defined KTCC_GUI_CLIENT
.source dd kt_source
.count dd kt_count
else
.entry dq 0
.source dd 0
.count dd 0
end if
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
if defined KTCC_CMD_CLIENT
        call kt_entry
else
        call qword [.entry]
end if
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
.worker:
        ; Kernel enters with RDI = C callback and no return address.
        and rsp,-16
        call rdi
        push 3
        pop rdi
        push 10
        pop rax
        syscall
        ud2
        db 224-($-program) dup 0
