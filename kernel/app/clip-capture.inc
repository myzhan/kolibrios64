; Convert the immutable BGRX snapshot to ANIMAGE's top-down BGR24 format.
; The same syscall serialization as app_clipboard_push protects the row
; scratch and the uncommitted slot. Keep the snapshot usable for BMP saves.
assert DISPLAY_MAX_WIDTH*3+1 <= SCREEN_READ_MAX_PIXELS*4
assert DISPLAY_MAX_WIDTH*DISPLAY_MAX_HEIGHT*3+28 <= CLIPBOARD_MAX_IMAGE_BYTES
app_clip_capture:
        app_enter
        mov     rax,[app_task_running]
        cmp     [app_screen_owner],rax
        jne     .missing
        mov     rax,rcx
        or      rax,rdx
        jz      .full
        shr     rax,32
        jnz     .invalid
        movzx   r12d,dx
        shr     edx,16
        mov     r13d,edx
        test    r12d,r12d
        jz      .invalid
        test    r13d,r13d
        jz      .invalid
        movzx   eax,cx
        shr     ecx,16
        lea     edx,[rax+r12]
        cmp     edx,[app_capture_width]
        ja      .invalid
        lea     edx,[rcx+r13]
        cmp     edx,[app_capture_height]
        ja      .invalid
        imul    ecx,[app_capture_width]
        add     ecx,eax
        jmp     .begin
.full:
        mov     r12d,[app_capture_width]
        mov     r13d,[app_capture_height]
.begin:
        mov     r14,[video_capture_ptr]
        lea     r14,[r14+rcx*4]
        mov     eax,[app_clip_count]
        cmp     eax,CLIPBOARD_MAX_ITEMS
        jae     .exhausted
        imul    eax,CLIP_SLOT_SIZE
        lea     rbp,[app_clip_slots+rax]
        call    pmm_alloc_alias
        test    eax,eax
        jnz     .exhausted
        mov     [rbp+clip_page],rdx
        mov     r15,rdx
        mov     qword [r15],0
        mov     eax,r12d
        imul    eax,r13d
        lea     eax,[rax+rax*2+28]
        mov     [rbp+clip_size],eax
        mov     dword [rbp+clip_type],CLIPBOARD_IMAGE
        mov     [r15+8],eax
        mov     dword [r15+12],CLIPBOARD_IMAGE
        mov     [r15+16],r12d
        mov     [r15+20],r13d
        mov     dword [r15+24],24
        mov     qword [r15+28],0
        lea     rdi,[r15+36]
        mov     ebx,CLIP_PAGE_BYTES-28
        cld
.row:
        ; Drop each fourth byte. The final X byte is inside scratch but
        ; never included in the copy, even for a one-pixel-wide selection.
        lea     rsi,[app_screen_readback]
        mov     rdx,rsi
        xor     ecx,ecx
.pack:
        mov     eax,[r14+rcx*4]
        mov     [rdx],eax
        add     rdx,3
        inc     ecx
        cmp     ecx,r12d
        jb      .pack
        mov     [rsp+32],rdx
.copy:
        test    ebx,ebx
        jnz     .chunk
        call    pmm_alloc_alias
        test    eax,eax
        jnz     .rollback
        mov     [r15],rdx
        mov     r15,rdx
        mov     qword [r15],0
        lea     rdi,[r15+8]
        mov     ebx,CLIP_PAGE_BYTES
.chunk:
        mov     rcx,[rsp+32]
        sub     rcx,rsi
        cmp     ecx,ebx
        cmova   ecx,ebx
        sub     ebx,ecx
        rep     movsb
        cmp     rsi,[rsp+32]
        jb      .copy
        mov     eax,[app_capture_width]
        lea     r14,[r14+rax*4]
        dec     r13d
        jnz     .row
        inc     dword [app_clip_count]
        inc     qword [app_clip_revision]
        xor     eax,eax
        jmp     .out
.rollback:
        mov     rcx,[rbp+clip_page]
        call    app_clip_free_chain
        mov     qword [rbp+clip_page],0
.exhausted:
        mov     rax,APP_ENOMEM
        jmp     .out
.invalid:
        mov     rax,APP_EINVAL
        jmp     .out
.missing:
        mov     rax,APP_ENOENT
.out:
        app_leave
        ret
