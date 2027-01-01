; K64APP01 startup and Pascal calling convention for the native XD backend.
; Arguments are pushed from left to right, one 64-bit slot each. R14 holds
; the code base, R15 the allocated data base, R12 the argument string.
use64
org 0x100400000
include '../../common/volumes.inc'
include '../../common/console.inc'
include '../../common/process.inc'
image:
        db 'K64APP01'
        dd 24,entry-image
        dq 1
if ~ definite xp_main
        xp_main = 0
        xp_init = 0
        xp_total = 0
        xp_code = 0
end if
start_offset dd xp_main
initial_size dd xp_init
global_size dd xp_total
code_size dd xp_code
        dd 1                     ; callback context ABI, checked by Linker.pas
        dd 2                     ; segmented header with metadata at 48
        db 64-($-image) dup 0
; Stable five-byte jump table, see Linker.pas.
        jmp near terminate
        jmp near allocate
        jmp near release
        jmp near input
        jmp near output
        jmp near file_size
        jmp near truncate
        jmp near load_file
        jmp near save_file
        jmp near arguments
        jmp near ticks
entry:
        cld
        mov r12,rdi
        lea r14,[image+2048]
        lea rbp,[start_offset]
        cmp dword [image+8],48
        jne .heap
        add rbp,24               ; Pascal metadata follows the segment header
        mov r15,0x408000000      ; loader populated writable, NX globals
        mov edi,[rbp+8]
        cmp edi,(256 shl 20)-4096
        ja .heap
        add rdi,r15
        jmp .context
.heap:
        mov esi,[rbp+8]
        add esi,4096
        mov edi,48
        mov eax,10
        syscall
        test rax,rax
        jle out_of_memory
        mov r15,rax
        mov rdi,rax
        mov esi,[rbp+12]
        add rsi,r14
        cmp dword [image+8],48
        jne .copy
        mov rsi,0x408000000
.copy:
        mov ecx,[rbp+4]
        rep movsb
        mov ecx,[rbp+8]
        sub ecx,[rbp+4]
        xor eax,eax
        rep stosb
.context:
        mov r13,rdi              ; scratch space for the program path
        ; The private RW segment begins at APP_USER_DATA_BASE. Pascal
        ; globals are heap-backed, leaving this first cache line available.
        ; A foreign caller can have its own values in R12..R15 on entry.
        mov rax,0x100600000
        mov [rax],r12
        mov [rax+8],r13
        mov [rax+16],r14
        mov [rax+24],r15
        mov eax,[rbp]
        xor ebp,ebp
        add rax,r14
        jmp rax
out_of_memory:
        mov edi,203
        jmp exit
terminate:
        mov edi,[rsp+8]
exit:
        xor eax,eax
        syscall
        ud2
allocate:
        mov esi,[rsp+8]
        mov edi,48
        mov eax,10
        syscall
        test rax,rax
        jle out_of_memory
        ret 8
release:
        mov rsi,[rsp+8]
        mov edi,49
        mov eax,10
        syscall
        ret 8
input:
        xor edi,edi
        mov rsi,[rsp+16]
        mov edx,[rsp+8]
        xor r10d,r10d           ; blocking console I/O
        mov eax,14
        syscall
        ret 16
output:
        mov rsi,[rsp+16]
        mov ebx,[rsp+8]
.next:
        test ebx,ebx
        jle .done
        mov edx,512
        cmp ebx,edx
        cmovb edx,ebx
        mov edi,1
        xor r10d,r10d           ; blocking console I/O
        mov eax,14
        syscall
        test rax,rax
        jle .done
        add rsi,rax
        sub ebx,eax
        jmp .next
.done:
        ret 16
file_size:
        mov rsi,[rsp+8]
        sub rsp,64
        mov rdx,rsp
        mov edi,38
        mov eax,11
        syscall
        test rax,rax
        js .error
        mov rax,[rsp]
        jmp .done
.error:
        mov eax,-1
.done:
        add rsp,64
        ret 8
truncate:
        mov rsi,[rsp+8]
        mov rdx,rsi
        xor r10d,r10d
        mov edi,36
        mov eax,11
        syscall
        ret 8
load_file:
        mov ebx,31
        jmp transfer
save_file:
        mov ebx,18
transfer:
        mov eax,SYS_VOLUMES
        mov edi,VOLUMES_SNAPSHOT
        syscall
        mov r8,r9
        mov rsi,[rsp+32]
        mov rdx,[rsp+24]
        mov r10d,[rsp+16]
        mov r9d,[rsp+8]
        mov edi,ebx
        bts rdi,MUTATE_CHECK_MEDIA_BIT
        mov eax,11
        syscall
        test rax,rax
        js .done
        mov eax,edx
.done:
        ret 32
arguments:
        mov rsi,r13
        mov edx,4096
        mov edi,31
        mov eax,10
        syscall
        mov rdi,[rsp+8]
        mov [rdi],r13
        mov esi,1
        mov rdx,r12
        test rdx,rdx
        jz .done
.skip:
        cmp esi,128
        jae .done
        mov al,[rdx]
        test al,al
        jz .done
        cmp al,32
        ja .arg
        inc rdx
        jmp .skip
.arg:
        mov [rdi+rsi*8],rdx
        inc esi
        mov rcx,rdx
        xor ebx,ebx
.char:
        mov al,[rdx]
        test al,al
        jz .end
        inc rdx
        cmp al,'"'
        jne .plain
        xor bl,1
        jmp .char
.plain:
        test bl,bl
        jnz .copy
        cmp al,32
        jbe .end
.copy:
        mov [rcx],al
        inc rcx
        jmp .char
.end:
        mov byte [rcx],0
        jmp .skip
.done:
        mov eax,esi
        ret 8
ticks:
        mov eax,13
        mov edi,164
        syscall
        xor edx,edx
        mov ecx,1000000
        div rcx
        ret
; Second import table. Keep the first table and program entry stable.
db 1024-($-image) dup 0
        jmp near invoke
        jmp near simple_call
        assert $-image = 1034
        ; GenerateNativeEntry calls here before unpacking SysV parameters.
        ; Touch no integer or XMM argument registers.
        mov rax,0x100600000
        mov r12,[rax]
        mov r13,[rax+8]
        mov r14,[rax+16]
        mov r15,[rax+24]
        ret
; TK64Regs holds full user addresses and multiple syscall results.
invoke:
        mov rbx,[rsp+8]
        mov rax,[rbx]
        mov rdi,[rbx+8]
        mov rsi,[rbx+16]
        mov rdx,[rbx+24]
        mov r10,[rbx+32]
        mov r8,[rbx+40]
        mov r9,[rbx+48]
        syscall
        mov [rbx],rax
        mov [rbx+8],rdi
        mov [rbx+16],rsi
        mov [rbx+24],rdx
        mov [rbx+32],r10
        mov [rbx+40],r8
        mov [rbx+48],r9
        ret 8
simple_call:
        mov eax,[rsp+40]
        mov edi,[rsp+32]
        mov esi,[rsp+24]
        mov edx,[rsp+16]
        mov r10d,[rsp+8]
        xor r8d,r8d
        xor r9d,r9d
        syscall
        ret 40
; Executed only for an explicit APPTYPE CONSOLE, before Arguments splits
; the original command line in place. R13 points to a private scratch page.
db 1280-($-image) dup 0
attach_console:
        mov edi,CONSOLE_INFO
        mov eax,SYS_CONSOLE
        syscall
        cmp eax,CONSOLE_ATTACHED
        je .attached
        mov rdi,r13
        lea rsi,[.prefix]
        mov ecx,.end_prefix-.prefix
        rep movsb
        mov rsi,rdi
        mov edi,PROCESS_EXEC_PATH
        mov edx,PROCESS_ARGUMENT_BYTES-(.end_prefix-.prefix)-2
        mov eax,10
        syscall
        test rax,rax
        jle .bad
        lea rdi,[r13+rax+(.end_prefix-.prefix)]
        mov word [rdi],'" '
        add rdi,2
        mov ecx,PROCESS_ARGUMENT_BYTES-(.end_prefix-.prefix)-2
        sub ecx,eax
        jbe .bad
        mov rsi,r12
        test rsi,rsi
        jnz .copy
        lea rsi,[.empty]
.copy:
        lodsb
        stosb
        test al,al
        jz .run
        loop .copy
.bad:
        mov edi,1
        jmp exit
.run:
        lea rsi,[.terminal]
        call .spawn
        cmp rax,-3
        jne .status
        lea rsi,[.alias]
        call .spawn
.status:
        test rax,rax
        js .bad
        xor edi,edi
        jmp exit
.spawn:
        mov edi,PROCESS_SPAWN_CHECKED
        mov rdx,r13
        mov eax,10
        syscall
.attached:
        ret
.terminal db '/SYS/TERMINAL',0
.alias db '/PROGRAMS/TERM.BIN',0
.prefix db '--exec "'
.end_prefix:
.empty db 0
db 2048-($-image) dup 0
