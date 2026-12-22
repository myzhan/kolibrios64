; Only top-level navigation uses DL. Embedded resources have their own sink.
transfer_classify:
        cmp     byte [source_mode],0
        jne     .page
        cmp     dword [status_code],200
        jne     .page
        cmp     byte [http_attachment],0
        jne     .file
        lea     r8,[http_content_type]
        lea     rdi,[.xhtml]
        mov     edx,21
        call    field_equals
        je      .page
        lea     rdi,[.app]
        mov     edx,12
        call    field_equals
        je      .file
        mov     edx,6
        lea     rdi,[.audio]
        call    field_equals
        je      .file
        lea     rdi,[.video]
        call    field_equals
        je      .file
        lea     rdi,[.image]
        call    field_equals
        jne     .page
        mov     eax,2
        ret
.file:
        mov     eax,1
        ret
.page:
        xor     eax,eax
        ret
.xhtml db 'application/xhtml+xml'
.app db 'application/'
.audio db 'audio/'
.video db 'video/'
.image db 'image/'

transfer_begin:
        mov     [relay_kind],eax
        mov     dword [relay_magic],'WVD2'
        mov     eax,[header_bytes]
        mov     [relay_header_bytes],eax
        mov     rax,r13
        sub     rax,r12
        mov     [relay_prefix_size],eax
        movzx   eax,byte [chunked]
        mov     [relay_chunked],eax
        mov     rax,-1
        cmp     byte [has_length],0
        cmovne  rax,[expected]
        mov     [relay_expected],rax
        lea     rdi,[url]
        call    .length
        mov     [relay_url_size],ecx
        lea     rdi,[content_name]
        call    .length
        mov     [relay_leaf_size],ecx
        mov     edi,PROCESS_PIPE_CREATE
        mov     eax,10
        syscall
        test    rax,rax
        js      .out
        mov     [transfer_writer],rdx
        push    rax
        mov     dword [transfer_arg],'-wv '
        lea     rdi,[transfer_arg+4]
        call    format_decimal
        mov     edi,PROCESS_SPAWN_CHECKED
        lea     rsi,[link_downloader]
        lea     rdx,[transfer_arg]
        mov     eax,10
        syscall
        test    rax,rax
        js      .failed
        ; DL cannot consume the preface until it owns the connection.
        mov     rsi,rax
        mov     edi,SYSTEM_NET_TCP_TRANSFER
        call    system_call
        test    rax,rax
        js      .failed
        mov     byte [tcp_open],0
        mov     rdx,rsi
        mov     rsi,[rsp]
        mov     edi,PROCESS_PIPE_TRANSFER
        mov     eax,10
        syscall
        test    rax,rax
        js      .failed
        pop     rsi
        lea     rdx,[relay_magic]
        mov     r10d,relay_header_size
        call    transfer_send
        jnz     .abort
        lea     rdx,[url]
        mov     r10d,[relay_url_size]
        call    transfer_send
        jnz     .abort
        mov     r10d,[relay_leaf_size]
        test    r10d,r10d
        jz      .prefix
        lea     rdx,[content_name]
        call    transfer_send
        jnz     .abort
.prefix:
        mov     r10d,[relay_prefix_size]
        test    r10d,r10d
        jz      .out
        mov     rdx,r12
        call    transfer_send
        jnz     .abort
.out:
        ret
.failed:
        pop     rsi
        call    close_dialog_pipe
.abort:
        call    transfer_abort
        mov     rax,-1
        ret
.length:
        xor     eax,eax
        mov     ecx,-1
        repne scasb
        not     ecx
        dec     ecx
        ret

; Atomic writes. Bound backpressure if the child is suspended.
transfer_send:
        mov     r9d,30*EVENT_TICKS_PER_SECOND
.retry:
        mov     rsi,[transfer_writer]
        mov     r8d,PROCESS_PIPE_NONBLOCK
        mov     edi,PROCESS_PIPE_WRITE
        mov     eax,10
        syscall
        cmp     rax,PROCESS_PIPE_AGAIN
        jne     .result
        push    rdx
        xor     edi,edi
        mov     esi,1
        mov     eax,SYS_WAIT_EVENT
        syscall
        pop     rdx
        dec     r9d
        jnz     .retry
        mov     rax,-1
.result:
        sub     rax,r10
        ret

transfer_abort:
        xor     esi,esi
        xchg    rsi,[transfer_writer]
        jmp     close_dialog_pipe

transfer_commit:
        call    transfer_abort
        ; Report handoff only. Publication and storage errors belong to DL.
        mov     rdi,[raw]
        lea     rsi,[.receipt]
        mov     ecx,.end-.receipt
        mov     [raw_size],ecx
        rep movsb
        mov     byte [document_plain],0
        mov     byte [http_encoding],0
        mov     byte [encoding_override],0
        xor     eax,eax
.out:
        ret
.receipt db '<title>Download</title><body>Sent to Download Manager.</body>'
.end:
