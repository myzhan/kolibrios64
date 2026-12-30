; Clipboard entries own a forward chain of resident pages. Keep revision
; validation and the corresponding copy in the same syscall.
CLIP_PAGE_BYTES = MM_PAGE_SIZE - 8
virtual at 0
        clip_page dq ?
        clip_size dd ?
        clip_type dw ?
        clip_encoding dw ?
        CLIP_SLOT_SIZE = $
end virtual

app_h_clipboard:
        app_enter
        mov     r12, rcx
        mov     eax, [r12 + CPU_FRAME_RDI]
        cmp     eax, SYSTEM_CLIP_CAPTURE
        je      .capture
        cmp     eax, SYSTEM_CLIP_PASTE_HOTKEY
        je      .paste
        cmp     eax, SYSTEM_CLIP_COUNT
        je      .count
        cmp     eax, SYSTEM_CLIP_TYPED_SNAPSHOT
        je      .snapshot
        cmp     eax, SYSTEM_CLIP_SNAPSHOT
        je      .snapshot
        cmp     eax, SYSTEM_CLIP_SLICE
        je      .slice
        cmp     eax, SYSTEM_CLIP_READ
        je      .read
        cmp     eax, SYSTEM_CLIP_PUSH_BLOCK
        je      .push_block
        cmp     eax, SYSTEM_CLIP_PUSH_TEXT
        je      .push_text
        cmp     eax, SYSTEM_CLIP_PUSH
        je      .push
        cmp     eax, SYSTEM_CLIP_POP_AT
        je      .pop_at
        cmp     eax, SYSTEM_CLIP_POP
        je      .pop
        call    app_clipboard_clear
        jmp     .out
.count:
        mov     eax, [app_clip_count]
        mov     rdx, [app_clip_revision]
        jmp     .with_metadata
.snapshot:
        mov     rax, [r12 + CPU_FRAME_R8]
        cmp     rax, [app_clip_revision]
        jne     .changed
        mov     r9, [r12 + CPU_FRAME_R9]
        jmp     .get
.changed:
        mov     rax, FS_EBUSY
        jmp     .out
.slice:
        mov     r9,[r12+CPU_FRAME_R8]
        test    r9,r9
        jns     .get
        mov     rax,APP_EINVAL
        jmp     .out
.read:
        mov     r9,-1
.get:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rdx, [r12 + CPU_FRAME_RDX]
        mov     r8, [r12 + CPU_FRAME_R10]
        call    app_clipboard_get
        test    rax, rax
        js      .out
        cmp     qword [r12 + CPU_FRAME_RDI], SYSTEM_CLIP_TYPED_SNAPSHOT
        je      .encoding
        ; Older clients accept ordinary text only. Keep their paste behavior.
        cmp     edx, CLIPBOARD_TEXT_BLOCK
        jne     @f
        mov     edx, CLIPBOARD_TEXT
@@:
        cmp     qword [r12 + CPU_FRAME_RDI], SYSTEM_CLIP_SNAPSHOT
        jne     .with_metadata
.encoding:
        mov     [r12 + CPU_FRAME_R9], r9
.with_metadata:
        test    rax, rax
        js      .out
        mov     [r12 + CPU_FRAME_RDX], rdx
        jmp     .out
.paste:
        mov     rax,APP_EINVAL
        mov     rbx,[app_task_running]
        mov     rbx,[rbx+task_pid]
        cmp     rbx,[app_paste_owner]
        jne     .out
        mov     qword [app_paste_owner],0
        mov     rbx,[irq_tick_count]
        sub     rbx,[app_paste_tick]
        cmp     rbx,100
        ja      .out
        mov     rbx,[app_window_front]
        test    rbx,rbx
        jz      .out
        cmp     rbx,[app_paste_target]
        jne     .out
        cmp     qword [desktop_menu_flag],0
        jne     .out
        cmp     qword [app_task_menu_tid],0
        jne     .out
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     rdx,[r12+CPU_FRAME_RDX]
        mov     r8d,CLIPBOARD_TEXT
        mov     r9d,CLIP_CP866
        call    app_clipboard_push_encoded
        test    rax,rax
        js      .out
        mov     ecx,[app_clip_count]
        dec     ecx
        imul    ecx,CLIP_SLOT_SIZE
        mov     rdx,[app_clip_slots+rcx+clip_page]
        mov     [app_paste_page],rdx
        mov     edx,[app_clip_slots+rcx+clip_size]
        mov     [app_paste_left],edx
        mov     dword [app_paste_index],0
        jmp     .out
.capture:
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     rdx,[r12+CPU_FRAME_RDX]
        call    app_clip_capture
        jmp     .out
.push_block:
        mov     r8d, CLIPBOARD_TEXT_BLOCK
        jmp     .encoded
.push_text:
        mov     r8d, CLIPBOARD_TEXT
.encoded:
        mov     r9, [r12 + CPU_FRAME_R10]
        mov     rax, APP_EINVAL
        cmp     r9, CLIP_ENCODING_MAX
        ja      .out
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rdx, [r12 + CPU_FRAME_RDX]
        call    app_clipboard_push_encoded
        jmp     .out
.push:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rdx, [r12 + CPU_FRAME_RDX]
        mov     r8, [r12 + CPU_FRAME_R10]
        call    app_clipboard_push
        jmp     .out
.pop_at:
        mov     rax, [r12 + CPU_FRAME_RSI]
        cmp     rax, [app_clip_revision]
        jne     .changed
.pop:
        call    app_clipboard_pop
.out:
        app_leave
        ret

; RCX user source, RDX length, R8 item type. Publish only after copying.
app_clipboard_push:
        xor     r9d, r9d
app_clipboard_push_encoded:
        app_enter
        mov     eax,CLIPBOARD_MAX_BYTES
        cmp     r8,CLIPBOARD_IMAGE
        jne     @f
        mov     eax,CLIPBOARD_MAX_IMAGE_BYTES
@@:
        test    rdx,rdx
        jz      .invalid
        cmp     rdx,rax
        ja      .invalid
        cmp     r8,CLIPBOARD_TEXT_BLOCK
        ja      .invalid
        cmp     dword [app_clip_count],CLIPBOARD_MAX_ITEMS
        jae     .full
        mov     r12,rcx                 ; user cursor
        mov     r13,rdx                 ; bytes remaining
        mov     r14d,r8d
        shl     r9d,16
        or      r14d,r9d
        xor     r8d,r8d
        call    fsys_check_range
        test    eax,eax
        jnz     .signed
        mov     ecx,[app_clip_count]
        imul    ecx,CLIP_SLOT_SIZE
        lea     rbp,[app_clip_slots+rcx]
        mov     [rbp+clip_size],r13d
        mov     dword [rbp+clip_type],r14d   ; type and encoding
        lea     r15,[rbp+clip_page]     ; location to publish the next link
        mov     qword [r15],0
.page:
        call    pmm_alloc_alias
        test    eax,eax
        jnz     .exhausted
        mov     [r15],rdx
        mov     r15,rdx
        mov     qword [r15],0
        add     rdx,8
        mov     ebx,CLIP_PAGE_BYTES
        cmp     r13,rbx
        cmovb   rbx,r13
        mov     rcx,r12
        mov     r8,rbx
        call    app_copy_from_user
        test    eax,eax
        jnz     .release
        add     r12,rbx
        sub     r13,rbx
        jnz     .page
        inc     dword [app_clip_count]
        inc     qword [app_clip_revision]
        jmp     .out
.exhausted:
        mov     eax,APP_ENOMEM
.release:
        mov     ebx,eax
        mov     rcx,[rbp+clip_page]
        call    app_clip_free_chain
        mov     eax,ebx
        jmp     .signed
.invalid:
        mov     eax, APP_EINVAL
        jmp     .signed
.full:
        mov     eax, APP_ENOMEM
.signed:
        cdqe
.out:
        app_leave
        ret

; RCX index, RDX user destination, R8 capacity. RDX=0/R8=0 queries metadata.
app_clipboard_read:
        mov     r9,-1
; R9=-1 requests the complete entry. A slice returns at most R8 bytes.
app_clipboard_get:
        app_enter
        mov     eax,[app_clip_count]
        cmp     rcx,rax
        jae     .missing
        imul    ecx,CLIP_SLOT_SIZE
        lea     rbp,[app_clip_slots+rcx]
        mov     r13d,[rbp+clip_size]
        mov     r14,rdx
        mov     r15,[rbp+clip_page]
        mov     rdi,r9
        cmp     rdi,-1
        jne     .slice
        mov     rax,rdx
        or      rax,r8
        jz      .result
        cmp     r8,r13
        jb      .overflow
        xor     edi,edi
        jmp     .range
.slice:
        cmp     rdi,r13
        ja      .invalid
        sub     r13,rdi
        cmp     r13,r8
        cmova   r13,r8
        test    r13,r13
        jz      .result
.range:
        mov     rcx,r14
        mov     rdx,r13
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .signed
        mov     r12,r13
.skip:
        cmp     rdi,CLIP_PAGE_BYTES
        jb      .copy
        sub     rdi,CLIP_PAGE_BYTES
        mov     r15,[r15]
        jmp     .skip
.copy:
        mov     ebx,CLIP_PAGE_BYTES
        sub     rbx,rdi
        cmp     rbx,r12
        cmova   rbx,r12
        lea     rdx,[r15+rdi+8]
        mov     rcx,r14
        mov     r8,rbx
        call    fsys_copy_to_user
        test    eax,eax
        jnz     .signed
        xor     edi,edi
        mov     r15,[r15]
        add     r14,rbx
        sub     r12,rbx
        jnz     .copy
.result:
        mov     eax,r13d
        movzx   edx,word [rbp+clip_type]
        movzx   r9d,word [rbp+clip_encoding]
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
        jmp     .signed
.missing:
        mov     eax, APP_ENOENT
        jmp     .signed
.overflow:
        mov     eax, FS_EOVERFLOW
.signed:
        cdqe
.out:
        app_leave
        ret

app_clipboard_pop:
        app_enter
        mov     ebx, [app_clip_count]
        test    ebx, ebx
        jz      .missing
        dec     ebx
        imul    eax, ebx, CLIP_SLOT_SIZE
        ; A paste borrows the resident chain, never a user pointer.
        mov     dword [app_paste_left],0
        mov     rcx, [app_clip_slots + rax + clip_page]
        call    app_clip_free_chain
        test    eax, eax
        jnz     .fault
        mov     [app_clip_count], ebx
        inc     qword [app_clip_revision]
        jmp     .out
.missing:
        mov     rax, APP_ENOENT
        jmp     .out
.fault:
        mov     rax, APP_EIO
.out:
        app_leave
        ret

app_clipboard_clear:
        app_enter
.next:
        xor     eax, eax
        cmp     dword [app_clip_count], 0
        je      .out
        call    app_clipboard_pop
        test    eax, eax
        jz      .next
.out:
        app_leave
        ret

include 'clip-capture.inc'

; RCX=head. The next link must be read before PMM returns the page.
app_clip_free_chain:
        app_enter
        xor     eax,eax
.next:
        test    rcx,rcx
        jz      .out
        mov     rbx,[rcx]
        call    pmm_free_alias
        test    eax,eax
        jnz     .out
        mov     rcx,rbx
        jmp     .next
.out:
        app_leave
        ret
