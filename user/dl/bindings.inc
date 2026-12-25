; Native routines may clobber every register. Keep the SysV nonvolatile
; registers intact and translate flags before restoring the stack.
assert URL_MAX = 4095
assert PROCESS_PATH_BYTES = 4096
macro dl_bind entry,target,mode
entry:
        push    rbp
        push    rbx
        push    r12
        push    r13
        push    r14
        push    r15
        sub     rsp,8
        match =argument, mode
                mov     rsi,rdi
        else match =url, mode
                lea     rsi,[url]
        else match =reason, mode
                mov     rax,rdi
        else match =path, mode
                mov     ecx,PROCESS_PATH_BYTES-1
        else match =column, mode
                mov     ecx,edi
                lea     rdi,[url]
        else match =edit, mode
                mov     eax,edi
                mov     rdx,rdi
                shr     rdx,32
                lea     rdi,[url]
                mov     r9d,URL_MAX
        end match
        call    target
        match =success, mode
                setnc   al
                movzx   eax,al
        else match =argument, mode
                setnc   al
                movzx   eax,al
        else match =ticks, mode
                mov     rax,rdx
        else match =column, mode
                mov     eax,ecx
        else match =key, mode
                mov     eax,eax
                shl     rdx,32
                or      rax,rdx
        end match
        add     rsp,8
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        pop     rbp
        ret
end macro

dl_bind dl_load_proxy, load_http_proxy, native
dl_bind dl_paint, paint, native
dl_bind dl_release, release_download, native
dl_bind dl_relay_close, relay_close, native
dl_bind dl_relay_pump, relay_pump, native
dl_bind dl_begin, begin_download, native
dl_bind dl_advance, advance_with_status, native
dl_bind dl_http_error, download_http_error, native
dl_bind dl_unpack, unpack_zip, native
dl_bind dl_open, open_result, native
dl_bind dl_browse, open_folder_dialog, native
dl_bind dl_save_as, open_save_dialog, native
dl_bind dl_poll_dialog, poll_file_dialog, native
dl_bind dl_folder, show_folder, native
dl_bind dl_place, place_window, native
dl_bind dl_view_image, show_image, native
dl_bind dl_sync_field, http_url_changed, native
dl_bind dl_parse_url, parse_url, success
dl_bind dl_relay_argument, relay_argument, argument
dl_bind dl_refresh_deadline, refresh_deadline, ticks
dl_bind dl_relay_begin, relay_begin, ticks
dl_bind dl_scheme, link_http_scheme, url
dl_bind dl_fail, fail_download, reason
dl_bind dl_copy, copy_bounded_text, path
dl_bind dl_position, http_field_position, column
dl_bind dl_read_key, http_read_key, key
dl_bind dl_edit, http_field_key, edit

dl_launch:
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,10
        syscall
        ret

dl_exit:
        xor     eax,eax
        syscall
        ud2

dl_wait:
        xor     r9d,r9d                 ; default TCP stream
        mov     eax,SYS_WAIT_EVENT
        syscall
        ret

dl_press:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jnz     .done
        mov     eax,-1
.done:
        ret

show_image:
        lea     rsi,[assoc_kiv]
        lea     rdx,[destination]
        jmp     spawn

place_window:
        cmp     byte [silent], 0
        je      .window
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_SCREEN_WINDOW
        mov     esi, 1
        syscall
        ret
.window:
        cmp     byte [speed_test],0
        je      .download
        set_native_caption speed_title
        jmp     .position
.download:
        set_native_caption caption
.position:
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 180 or (160 shl 16)
        xor     r10d, r10d
        syscall
        ret

show_folder:
        lea     rsi, [destination]
        lea     rdi, [dialog_path]
        mov     ecx, PROCESS_PATH_BYTES-1
        call    copy_bounded_text
        lea     rdi, [dialog_path]
        add     rdi, rax
        std
        mov     ecx, eax
        inc     ecx
        mov     al, '/'
        repne scasb
        cld
        jne     .done
        inc     rdi
        lea     rax, [dialog_path]
        cmp     rdi, rax
        je      .root
        cmp     byte [rdi-1], ':'
        jne     .trim
.root:
        inc     rdi
.trim:
        mov     byte [rdi], 0
        lea     rsi, [files]
        lea     rdx, [dialog_path]
        jmp     spawn
.done:
        ret

; follow_redirect in the shared HTTP client rejects the fifth Location.
; Translate just that failure while the counter belongs to this request.
advance_with_status:
        call    advance_download
        cmp     dword [phase],FAILED
        jne     .done
        cmp     dword [redirects],5
        jb      .done
        lea     rax,[redirect_limit]
        mov     [message],rax
.done:
        ret
redirect_limit db 'Too many redirects.',0
