edit_source:
        cmp     byte [document_ready],0
        je      .not_ready
        cmp     byte [document_docx],0
        jne     .copy
        lea     rdx,[page_path]
        cmp     byte [rdx],0
        jne     .open
.copy:
        call    prepare_source_directory
        call    next_source_copy_path
        lea     rsi,[source_copy_path]
        mov     edi,6                   ; start a create-only FAT transaction
        mov     edx,1
        mov     eax,11
        syscall
        test    rax,rax
        jnz     .write_error
        mov     edx,[raw_size]
        test    edx,edx
        jz      .publish
        mov     rsi,[raw]
        mov     edi,7
        mov     eax,11
        syscall
        test    rax,rax
        jnz     .abort
.publish:
        mov     r12d,32
        mov     edi,8
.commit:
        lea     rsi,[source_copy_path]
        mov     eax,11
        syscall
        test    rax,rax
        jz      .copy_open
        cmp     rax,-4                  ; existing name, including an earlier boot
        jne     .abort
        dec     r12d
        jz      .abort
        call    next_source_copy_path
        mov     edi,11                  ; publish the same chain under a new name
        jmp     .commit
.abort:
        mov     edi,9
        mov     eax,11
        syscall
.write_error:
        lea     rax,[source_write_error]
        mov     [message],rax
        ret
.copy_open:
        lea     rdx,[source_copy_path]
.open:
        lea     rsi,[source_editor_program]
        jmp     launch_webview_tool
.not_ready:
        lea     rax,[source_not_ready]
        mov     [message],rax
        ret

next_source_copy_path:
        call    next_source_path_stem
        mov     eax,'.HTM'
        cmp     byte [document_docx],0
        je      .suffix
        mov     eax,'.XML'
.suffix:
        mov     [rdi-1],eax
        mov     byte [rdi+3],0
        ret

prepare_source_directory:
        mov     edi,PROCESS_SELF
        mov     eax,10
        syscall
        mov     [source_pid],rax
        lea     rsi,[source_copy_dir]
        mov     edi,1
        mov     eax,11
        syscall
        ret

; Append a short suffix just before the terminator at RDI-1.
next_source_path_stem:
        lea     rdi,[source_copy_path]
        lea     rsi,[source_copy_prefix]
        mov     ecx,source_copy_prefix_end-source_copy_prefix
        rep movsb
        mov     rax,[source_pid]
        call    format_decimal
        mov     byte [rdi-1],'-'
        inc     dword [source_sequence]
        mov     eax,[source_sequence]
        jmp     format_decimal

launch_webview_tool:
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,10
        syscall
        test    rax,rax
        jns     .done
        lea     rax,[tool_launch_error]
        mov     [message],rax
.done:
        ret

browser_program db '/PROGRAMS/WEBVIEW.BIN',0
source_editor_program db '/PROGRAMS/CEDIT.BIN',0
source_copy_dir db '/TMP',0
source_copy_prefix db '/TMP/WV-'
source_copy_prefix_end:
source_write_error db 'Could not save a copy of this page',0
source_not_ready db 'Wait for the page to load',0
tool_launch_error db 'Could not start the requested program',0
