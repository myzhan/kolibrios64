; Link the engine using 32-bit offsets while executing in 64-bit mode in
; the application address space. R15 is the base of all engine pointers.
engine_bias = 0x100000000
engine_data_offset = 0x740000
org $-engine_bias
namespace engine
LINE_FEED = 10
run:
        push rbp
        push rbx
        push r12
        push r13
        push r14
        push r15
        mov [host_stack],rsp
        mov [in_name],edi
        mov [out_name],esi
        mov [timestamp],rdx
        mov [debug_path],ecx
        mov r15,engine_bias
        mov edi,engine_data_offset
        add rdi,r15
        mov ecx,engine_data_end-engine_data_offset
        xor eax,eax
        rep stosb
        mov dword [heap_used],0
        mov dword [staging],0
        mov qword [fds],0
        mov byte [log_data],0
        mov dword [log_used],0
        mov edi,57
        mov esi,0x100000
        mov eax,13
        syscall
        test rax,rax
        js out_of_memory
        mov dword [heap_used],0x100000
        lea rsp,[rax+0x100000]
        mov [maximum_number_of_errors],8
        mov [maximum_depth_of_stack],2000
        mov al,TRACE_ERROR_STACK or TRACE_DISPLAY
        call assembly_init
.pass:
        mov dword [debug_size],0
        mov esi,startup_commands
        mov edx,[in_name]
        call assembly_pass
        jc .done
        cmp [current_pass],100
        jb .pass
        mov esi,too_many
        jmp fatal
.done:
        call show_display_data
        cmp [first_error],0
        jne .errors
        mov ebx,[in_name]
        mov edi,[out_name]
        call write_output_file
        jc .output_error
        cmp dword [debug_path],0
        je .success
        call save_labels
        jnc .success
        mov rax,-2
        jmp finish
.success:
        mov eax,[current_pass]
        jmp finish
.errors:
        call show_errors
        mov rax,-1
        jmp finish
.output_error:
        mov esi,write_failed
        jmp fatal
internal_error:
        mov esi,bad_engine
        jmp fatal
out_of_memory:
        mov esi,no_memory
fatal:
        cld
        xor ecx,ecx
        call display_error_string
        mov rax,-1
finish:
        cld
        mov rsp,[host_stack]
        push rax
        cmp dword [staging],0
        je .cleanup
        mov edi,9
        mov eax,11
        syscall
.cleanup:
        bsf rdi,qword [fds]
        jz .free
        btr qword [fds],rdi
        mov eax,6
        syscall
        jmp .cleanup
.free:
        mov edi,57
        xor esi,esi
        mov eax,13
        syscall
        pop rax
        pop r15
        pop r14
        pop r13
        pop r12
        pop rbx
        pop rbp
        ret

; Adapt assembler path separators. Include paths handed to the engine use
; forward slashes; backslashes also occur in the standard macro headers.
adapt_path:
        lea rsi,[r15+rdx]
        lea rdi,[path_buffer]
        mov ecx,PROCESS_PATH_BYTES
.copy:
        lodsb
        cmp al,92
        jne .char
        mov al,'/'
.char:  stosb
        test al,al
        jz .ok
        loop .copy
        stc
        ret
.ok:    lea rdi,[path_buffer]
        clc
        ret
open:
        push rsi
        push rdi
        call adapt_path
        jc io_error
        xor esi,esi
        mov eax,4
        syscall
        test rax,rax
        js io_error
        bts qword [fds],rax
        mov ebx,eax
io_ok:
        pop rdi
        pop rsi
        clc
        ret
io_error:
        pop rdi
        pop rsi
        stc
        ret
create:
        push rsi
        push rdi
        call adapt_path
        jc io_error
        mov rsi,rdi
        mov edi,6
        xor edx,edx
        xor r10d,r10d
        mov eax,11
        syscall
        test rax,rax
        js io_error
        mov dword [staging],1
        mov ebx,0x7ffffffe
        jmp io_ok
write:
        push rsi
        push rdi
        lea rsi,[r15+rdx]
        mov edx,ecx
        mov edi,7
        mov eax,11
        syscall
        test rax,rax
        jns io_ok
        mov dword [staging],-1
        jmp io_error
read:
        push rsi
        push rdi
        lea rsi,[r15+rdx]
        mov edx,ecx
        mov edi,ebx
        mov eax,5
        push rdx
        syscall
        pop rcx
        cmp rax,rcx
        jne io_error
        jmp io_ok
close:
        push rsi
        push rdi
        cmp ebx,0x7ffffffe
        je .output
        btr qword [fds],rbx
        mov edi,ebx
        mov eax,6
        syscall
        jmp io_ok
.output:
        cmp dword [staging],1
        jne .abort
        mov edi,8
        mov eax,11
        syscall
        test rax,rax
        jz .closed
.abort:
        mov edi,9
        mov eax,11
        syscall
        inc [output_failures]
.closed:
        mov dword [staging],0
        jmp io_ok
lseek:
        push rsi
        push rdi
        mov esi,edx
        shl rsi,32
        mov eax,eax
        or rsi,rax
        movzx edx,cl
        mov edi,ebx
        mov eax,7
        syscall
        test rax,rax
        js io_error
        mov rdx,rax
        shr rdx,32
        jmp io_ok
get_timestamp:
        mov eax,dword [timestamp]
        mov edx,dword [timestamp+4]
        ret
display_error_string:
display_string:
        push rsi
        push rdi
        push rbx
        mov edi,[log_used]
        lea rbx,[log_data]
        lea rsi,[r15+rsi]
        test ecx,ecx
        jnz .copy
        mov ecx,-1
.copy:
        cmp edi,4095
        jae .done
        lodsb
        test al,al
        jz .done
        mov [rbx+rdi],al
        inc edi
        loop .copy
.done:
        mov byte [rbx+rdi],0
        mov [log_used],edi
        pop rbx
        pop rdi
        pop rsi
        ret
get_environment_variable:
        push rsi
        push rdi
        lea rsi,[r15+rsi]
        cmp dword [rsi],'INCL'
        jne .empty
        cmp dword [rsi+4],'UDE'
        jne .empty
        lea rsi,[include_dir]
        mov eax,include_dir.end-include_dir
        jmp .copy
.empty: lea rsi,[empty]
        mov eax,1
.copy:  lea rdi,[r15+rdi]
        cmp ecx,eax
        cmova ecx,eax
        rep movsb
        pop rdi
        pop rsi
        ret
valloc:
        push rbx
        push rsi
        push rdi
        cmp ecx,0x100000
        jae .round
        mov ecx,0x100000
.round: add ecx,4095
        jc .bad
        and ecx,-4096
        mov ebx,[heap_used]
        lea rsi,[rbx+rcx]
        push rcx
        mov eax,13
        mov edi,57
        syscall
        pop rcx
        test rax,rax
        js .bad
        mov [heap_used],esi
        add eax,ebx
        jmp .out
.bad:   xor eax,eax
        xor ecx,ecx
.out:   pop rdi
        pop rsi
        pop rbx
        ret
startup_commands db "include '/FASM/FASM2.INC'",10,0
include_dir db '/FASM',0
.end:
empty db 0
no_memory db 'Out of memory.',0
too_many db 'Maximum assembly passes exceeded.',0
write_failed db 'Cannot write output.',0
bad_engine db 'Assembler internal error.',0
virtual at 0x738000
debug_path rd 1
debug_size rd 1
fds rq 1
host_stack rq 1
in_name rd 1
out_name rd 1
timestamp rq 1
heap_used rd 1
staging rd 1
log_used rd 1
log_data rb 4096
path_buffer rb PROCESS_PATH_BYTES
assert $ <= engine_data_offset
end virtual
include '../../build/user-fasm/engine.inc'
include 'labels.inc'
end namespace
org $+engine_bias
