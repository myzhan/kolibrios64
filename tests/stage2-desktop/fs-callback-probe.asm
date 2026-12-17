; Verify exact source/destination pairs and pre-order through FS.K64.
define tool_file 'FSCB'
include '../../user/common/coff-entry.inc'

tool_main:
        push    rbx
        mov     edi,23
        lea     rsi,[module]
        xor     edx,edx
        xor     r10d,r10d
        call    process_call
        test    rax,rax
        js      err2
        mov     rbx,rax
        lea     rax,[expected]
        mov     [cursor_ptr],rax

        lea     rdx,[copy_name]
        call    resolve
        lea     rdi,[src]
        lea     rsi,[dst]
        lea     rdx,[notify]
        call    rax
        test    eax,eax
        jz      err3

        lea     rdx,[move_name]
        call    resolve
        lea     rdi,[dst]
        lea     rsi,[moved]
        lea     rdx,[notify]
        call    rax
        test    eax,eax
        jz      err4

        lea     rdx,[remove_name]
        call    resolve
        lea     rdi,[moved]
        lea     rsi,[notify]
        call    rax
        test    eax,eax
        jz      err5
        lea     rdx,[remove_name]
        call    resolve
        lea     rdi,[moved]
        lea     rsi,[notify]
        call    rax
        test    eax,eax
        jnz     err6
        ; A single file notifies once. A failed read-only removal must
        ; leave the cursor at the end of the event table.
        lea     rdx,[copy_name]
        call    resolve
        lea     rdi,[single_src]
        lea     rsi,[single_dst]
        lea     rdx,[notify]
        call    rax
        test    eax,eax
        jz      err3
        lea     rdx,[remove_name]
        call    resolve
        lea     rdi,[single_src]
        lea     rsi,[notify]
        call    rax
        test    eax,eax
        jnz     err6
        lea     rax,[expected_end]
        cmp     [cursor_ptr],rax
        jne     err7
        mov     edi,25
        mov     rsi,rbx
        xor     r10d,r10d
        call    process_call
        lea     rdi,[success]
        mov     esi,success_end-success
        call    console_out
        xor     eax,eax
        pop     rbx
        ret
resolve:
        mov     edi,29
        mov     rsi,rbx
        xor     r10d,r10d
        call    process_call
        test    rax,rax
        jle     err8
        ret
notify:
        mov     rcx,[cursor_ptr]
        lea     rax,[expected_end]
        cmp     rcx,rax
        jae     err9
        call    compare_path
        mov     rdi,rsi
        call    compare_path
        mov     [cursor_ptr],rcx
        ret
compare_path:
        mov     rdx,[rcx]
        add     rcx,8
        test    rdi,rdi
        jz      .null
        test    rdx,rdx
        jz      err10
.loop:
        mov     al,[rdi]
        cmp     al,[rdx]
        jne     err11
        inc     rdi
        inc     rdx
        test    al,al
        jnz     .loop
        ret
.null:
        test    rdx,rdx
        jnz     err12
        ret

cursor_ptr = tool_bss
module db '/LIB/FS.K64',0
copy_name db 'fs.callback_copy',0
move_name db 'fs.callback_move',0
remove_name db 'fs.callback_remove',0
src db '/P',0
dst db '/Q',0
moved db '/R',0
pdir db '/P/SUB',0
qdir db '/Q/SUB',0
rdir db '/R/SUB',0
pfile db '/P/SUB/LONG NAME.TXT',0
qfile db '/Q/SUB/LONG NAME.TXT',0
rfile db '/R/SUB/LONG NAME.TXT',0
single_src db '/D/A',0
single_dst db '/EMPTY',0
expected dq pdir,qdir,pfile,qfile,qdir,rdir,qfile,rfile,rdir,0,rfile,0,single_src,single_dst
expected_end:
success db 'FS callbacks OK',10
success_end:
macro error_exit label_name, status
label_name:
        mov     edi,status
        jmp     exit
end macro
error_exit err2, 2
error_exit err3, 3
error_exit err4, 4
error_exit err5, 5
error_exit err6, 6
error_exit err7, 7
error_exit err8, 8
error_exit err9, 9
error_exit err10, 10
error_exit err11, 11
error_exit err12, 12
