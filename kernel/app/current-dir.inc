; Native function 30. Each syscall runs with the calling thread installed.
; The string is private kernel storage, independent of file descriptors.
assert FS_PATH_MAX = PROCESS_PATH_BYTES
assert BDFE_UTF16LE = FILE_PATH_UTF16LE
assert BDFE_CP866 = FILE_PATH_CP866
app_set_cwd:
        mov     rdx,[r12+CPU_FRAME_RDX]
        cmp     rdx,FILE_PATH_UTF8
        ja      app_h_process.invalid
        mov     rcx,[r12+CPU_FRAME_RSI]
        call    fsys_copy_input
        test    eax,eax
        jnz     app_h_process.signed
        call    fsys_join_cwd
        test    eax,eax
        jnz     app_h_process.signed
        call    fsys_expand_system_dir
        test    eax,eax
        jnz     app_h_process.signed
        lea     rcx,[fsys_path_buf]
        lea     rdx,[app_stat_buf]
        call    fs_stat
        test    eax,eax
        jnz     app_h_process.signed
        test    byte [app_stat_buf+8],FS_ATTR_DIRECTORY
        jz      app_h_process.invalid
        mov     rcx,[app_thread_running]
        lea     rdx,[fsys_path_buf]
        call    app_cwd_store
        jmp     app_h_process.signed

app_get_cwd:
        mov     r14,[r12+CPU_FRAME_R10]
        cmp     r14,FILE_PATH_UTF8
        ja      app_h_process.invalid
        mov     rsi,[app_thread_running]
        mov     rsi,[rsi+thread_cwd]
        mov     r15,rsi
        test    r14d,r14d
        jnz     .explicit
        cmp     qword [r12+CPU_FRAME_RDI],PROCESS_GET_CWD_BOUNDED
        jne     .native
        mov     r14d,FILE_PATH_CP866
.explicit:
        cmp     r14d,FILE_PATH_UTF8
        je      .native
        ; Both output encodings occupy at most two bytes per UTF-8
        ; source byte. Stage the entire string before checking capacity.
        lea     rdi,[app_cwd_encoded]
.component:
        mov     rbx,rsi
.scan:
        mov     al,[rbx]
        test    al,al
        jz      .encode
        cmp     al,'/'
        je      .encode
        inc     rbx
        jmp     .scan
.encode:
        mov     rdx,rbx
        sub     rdx,rsi
        jz      .separator
        call    fsys_encode_component
        test    eax,eax
        jnz     app_h_process.signed
.separator:
        movzx   eax,byte [rbx]
        stosb
        cmp     r14d,FILE_PATH_UTF16LE
        jne     .next
        mov     byte [rdi],0
        inc     rdi
.next:
        lea     rsi,[rbx+1]
        test    al,al
        jnz     .component
        lea     r15,[app_cwd_encoded]
        mov     r13,rdi
        sub     r13,r15
        jmp     .result
.native:
        mov     rdi,rsi
        mov     ecx,FS_PATH_MAX
        xor     eax,eax
        repne   scasb
        mov     r13d,FS_PATH_MAX
        sub     r13d,ecx
.result:
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     rdx,[r12+CPU_FRAME_RDX]
        cmp     qword [r12+CPU_FRAME_RDI],PROCESS_GET_CWD_BOUNDED
        je      .bounded
        mov     rax,rdx
        or      rax,rcx
        jz      .length
        cmp     rdx,r13
        jb      app_h_process.path_overflow
.copy:
        mov     rdx,r13
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     app_h_process.signed
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     rdx,r15
        mov     r8,r13
        call    fsys_copy_to_user
        test    eax,eax
        jnz     app_h_process.signed
.length:
        mov     rax,r13
        jmp     app_h_process.out

; Match fs_lfn.inc sys_current_directory.get: reserve space for NUL
; and return the actual copied byte count. Never split a Unicode scalar
; or write a partial UTF-16 terminator for an odd buffer size.
.bounded:
        cmp     rdx,r13
        jae     .copy
        mov     r13,rdx
        cmp     r14d,FILE_PATH_UTF16LE
        je      .wide
        test    r13d,r13d
        jz      .length
        cmp     r14d,FILE_PATH_UTF8
        jne     .terminate
        ; UTF-8 points directly into the private CWD. Stage the prefix
        ; before terminating it so a short read cannot shorten the CWD.
.boundary:
        mov     al,[r15+r13-1]
        and     al,0xc0
        cmp     al,0x80
        jne     .stage
        dec     r13
        jnz     .boundary
        jmp     .length
.stage:
        mov     rsi,r15
        lea     r15,[app_cwd_encoded]
        mov     rdi,r15
        lea     rcx,[r13-1]
        rep     movsb
        mov     rcx,[r12+CPU_FRAME_RSI]
.terminate:
        mov     byte [r15+r13-1],0
        jmp     .copy
.wide:
        and     r13d,-2
        jz      .length
        cmp     r13d,4
        jb      .terminate_wide
        mov     ax,[r15+r13-4]
        and     ax,0xfc00
        cmp     ax,0xd800
        jne     .terminate_wide
        sub     r13d,2
.terminate_wide:
        mov     word [r15+r13-2],0
        jmp     .copy

; As in fs_lfn.inc getFullPath, remove dot components before lookup.
; A qualified volume (including k:/) starts a new root. A leading slash
; also starts at the global root. Never consume the volume's own slash.
fsys_join_cwd:
        fsys_enter
        cld
        lea     rsi,[fsys_path_buf]
        lea     rdi,[fs_aux_path]
        lea     r13,[rdi+FS_PATH_MAX-1]
        cmp     byte [rsi],0
        je      .invalid
        cmp     byte [rsi],'/'
        je      .root
        cmp     byte [rsi+1],':'
        jne     .relative
        cmp     byte [rsi+2],'/'
        jne     .invalid
        movsw
.root:
        mov     al,'/'
        stosb
        mov     rbx,rdi
        jmp     .component
.relative:
        mov     r8,[app_thread_running]
        mov     r8,[r8+thread_cwd]
        lea     rbx,[rdi+1]
        cmp     byte [r8+1],':'
        jne     .prefix
        add     rbx,2
.prefix:
        mov     al,[r8]
        inc     r8
        test    al,al
        jz      .component
        stosb
        jmp     .prefix
.component:
        lodsb
        test    al,al
        jz      .done
        cmp     al,'/'
        je      .component
        cmp     al,'.'
        jne     .append
        cmp     byte [rsi],0
        je      .done
        cmp     byte [rsi],'/'
        je      .component
        cmp     byte [rsi],'.'
        jne     .append
        cmp     byte [rsi+1],0
        je      .parent
        cmp     byte [rsi+1],'/'
        jne     .append
.parent:
        inc     rsi
        cmp     rdi,rbx
        jbe     .invalid
.rewind:
        dec     rdi
        cmp     rdi,rbx
        je      .component
        cmp     byte [rdi],'/'
        jne     .rewind
        jmp     .component
.append:
        cmp     rdi,rbx
        je      .copy
        cmp     rdi,r13
        jae     .invalid
        mov     byte [rdi],'/'
        inc     rdi
.copy:
        cmp     rdi,r13
        jae     .invalid
        stosb
        lodsb
        cmp     al,'/'
        je      .component
        test    al,al
        jnz     .copy
.done:
        mov     byte [rdi],0
        lea     rsi,[fs_aux_path]
        lea     rcx,[rdi+1]
        sub     rcx,rsi
        lea     rdi,[fsys_path_buf]
        rep     movsb
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FSYS_EINVAL
.out:
        fsys_leave
        ret


; core/taskman.inc copies APPDATA.cur_dir before publishing the new slot.
; Keep the root immutable. Private buffers are allocated on first use and
; reused by slot just like window masks, independent of PID/TID reuse.
app_cwd_root db '/',0
app_cwd_inherit:
        mov     rdx,[app_thread_running]
        test    rdx,rdx
        jz      app_cwd_store.root
        mov     rdx,[rdx+thread_cwd]

; RCX = target thread, RDX = validated UTF-8 directory, EAX = status.
app_cwd_store:
        cmp     word [rdx],'/'
        jne     .private
.root:
        lea     rax,[app_cwd_root]
        mov     [rcx+thread_cwd],rax
        xor     eax,eax
        ret
.private:
        app_enter
        mov     rsi,rdx
        mov     r12,rcx
        ; Each thread lies in task_threads at a multiple of THREAD_SIZE.
        lea     rax,[app_task_slots+task_threads]
        sub     rcx,rax
        mov     rax,rcx
        xor     edx,edx
        mov     ecx,APP_TASK_SIZE
        div     rcx
        imul    ebx,eax,APP_THREAD_LIMIT
        mov     eax,edx
        xor     edx,edx
        mov     ecx,THREAD_SIZE
        div     ecx
        add     ebx,eax
        lea     r13,[app_cwd_slots]
        mov     rdi,[r13+rbx*8]
        test    rdi,rdi
        jnz     .copy
        mov     ecx,FS_PATH_MAX
        xor     edx,edx
        call    heap_alloc
        test    eax,eax
        mov     eax,APP_ENOMEM
        jnz     .out
        mov     [r13+rbx*8],rdx
        mov     rdi,rdx
.copy:
        mov     [r12+thread_cwd],rdi
        cld
.byte:
        lodsb
        stosb
        test    al,al
        jnz     .byte
        xor     eax,eax
.out:
        app_leave
        ret
