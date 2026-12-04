; Render an ANIMAGE BGR24 clipboard payload into a bounded preview.
paint_image:
        call    clear_canvas
        canvas_text 24, 14, COLOR_TITLE, heading
        canvas_text 24, 37, COLOR_MUTED, image_hint
        mov     esi, [detail_size]
        cmp     esi, IMAGE_HEADER_BYTES
        jb      .failed
        cmp     esi, CLIPBOARD_MAX_IMAGE_BYTES
        ja      .failed
        mov     edi, SYSTEM_HEAP_RESIZE
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        js      .failed
        mov     [image_ptr], rax
        mov     rdx, rax
        mov     esi, [selection]
        mov     r10d, [detail_size]
        mov     r8, [revision]
        call    clipboard_read_snapshot
        mov     ecx, [detail_size]
        cmp     rax, rcx
        jne     .release_failed
        cmp     edx, CLIPBOARD_IMAGE
        jne     .release_failed
        mov     rbx, [image_ptr]
        cmp     [rbx], eax
        jne     .release_failed
        cmp     dword [rbx + 4], 1
        jne     .release_failed
        cmp     dword [rbx + 16], 24
        jne     .release_failed
        mov     eax, [rbx + 8]
        mov     edx, [rbx + 12]
        test    eax, eax
        jz      .release_failed
        test    edx, edx
        jz      .release_failed
        cmp     eax, ecx
        ja      .release_failed
        cmp     edx, ecx
        ja      .release_failed
        mov     [image_source_w], eax
        mov     [image_source_h], edx
        imul    rax, rdx
        lea     rax, [rax + rax*2 + IMAGE_HEADER_BYTES]
        cmp     rax, rcx
        jne     .release_failed
        call    image_fit
        call    draw_image
        call    image_release
        jmp     present_canvas
.release_failed:
        call    image_release
.failed:
        canvas_text 24, IMAGE_Y + 8, COLOR_TITLE, image_error
        jmp     present_canvas

image_release:
        xor     esi, esi
        mov     edi, SYSTEM_HEAP_RESIZE
        mov     eax, SYS_SYSTEM
        syscall
        ret

; Keep the original aspect ratio and avoid enlarging small images.
image_fit:
        mov     ecx, [image_source_w]
        mov     esi, [image_source_h]
        mov     edi, IMAGE_W
        cmp     ecx, edi
        cmovb   edi, ecx
        mov     eax, edi
        mul     esi
        div     ecx
        cmp     eax, IMAGE_H
        jbe     .height
        mov     eax, IMAGE_H
        mul     ecx
        div     esi
        mov     edi, eax
        mov     eax, IMAGE_H
.height:
        mov     edx, 1
        test    edi, edi
        cmovz   edi, edx
        test    eax, eax
        cmovz   eax, edx
        mov     [image_width], edi
        mov     [image_height], eax
        mov     edx, IMAGE_W
        sub     edx, edi
        shr     edx, 1
        add     edx, IMAGE_X
        mov     [image_left], edx
        mov     edx, IMAGE_H
        sub     edx, eax
        shr     edx, 1
        add     edx, IMAGE_Y
        mov     [image_top], edx
        ret

draw_image:
        mov     rbx, [image_ptr]
        add     rbx, IMAGE_HEADER_BYTES
        mov     eax, [image_top]
        imul    eax, STRIDE
        mov     ecx, [image_left]
        lea     r12, [frame]
        add     r12, rax
        lea     r12, [r12 + rcx*4]
        xor     r13d, r13d
.row:
        mov     eax, r13d
        mul     dword [image_source_h]
        div     dword [image_height]
        imul    eax, [image_source_w]
        lea     rax, [rax + rax*2]
        lea     rsi, [rbx + rax]
        mov     rdi, r12
        xor     r14d, r14d
.pixel:
        mov     eax, r14d
        mul     dword [image_source_w]
        div     dword [image_width]
        lea     r15, [rax + rax*2]
        movzx   eax, word [rsi + r15]
        movzx   edx, byte [rsi + r15 + 2]
        shl     edx, 16
        or      eax, edx
        stosd
        inc     r14d
        cmp     r14d, [image_width]
        jb      .pixel
        add     r12, STRIDE
        inc     r13d
        cmp     r13d, [image_height]
        jb      .row
        ret
