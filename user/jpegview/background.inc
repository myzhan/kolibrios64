; Original BGR triples packed as BGRX for SYSTEM_BACKGROUND.
mono dd 0,0xffffff,0x008080,0xa6caf0,0xc0c0c0,0x00ffff,0x0000ff,0xc0dcc0,0xff00ff,0xffff00

solid_color:
        movzx   eax,byte [rbx+3]
        sub     eax,'0'
        cmp     eax,9
        jbe     .set
.green:
        mov     eax,2
.set:
        lea     rsi,[mono]
        lea     rsi,[rsi+rax*4]
        mov     edx,1 or 1 shl 16
        mov     r10d,BACKGROUND_TILE
        mov     edi,SYSTEM_BACKGROUND
        mov     eax,SYS_SYSTEM
        syscall
        jmp     quit

boot_background:
        lea     rbx,[default_file]
.from_path:
        mov     rdi,rbx
        call    read_jpeg
        jc      quit
        call    set_background
        jmp     quit

; Fit the compositor's maximum source dimensions. For TILE we retain
; the top-left area. STRETCH samples across the whole decoded image.
set_background:
        mov     rsi,[pixels]
        test    rsi,rsi
        jz      .failed
        mov     r12d,[image_width]
        mov     r13d,[image_height]
        mov     eax,BACKGROUND_MAX_WIDTH
        cmp     r12d,eax
        cmova   r12d,eax
        mov     eax,BACKGROUND_MAX_HEIGHT
        cmp     r13d,eax
        cmova   r13d,eax
        cmp     r12d,[image_width]
        jne     .resize
        cmp     r13d,[image_height]
        je      .publish
.resize:
        mov     esi,r12d
        imul    esi,r13d
        shl     esi,2
        add     rsi,[pixel_bytes]
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .failed
        add     rax,[pixel_bytes]
        mov     rdi,rax
        mov     r14,rax
        mov     r8d,[image_width]
        mov     r9d,[image_height]
        cmp     dword [background_mode],BACKGROUND_TILE
        jne     .scale
        mov     r8d,r12d
        mov     r9d,r13d
.scale:
        xor     r10d,r10d
.row:
        mov     eax,r9d
        imul    eax,r10d
        xor     edx,edx
        div     r13d
        imul    eax,[image_width]
        mov     rsi,[pixels]
        lea     rsi,[rsi+rax*4]
        xor     ecx,ecx
.col:
        mov     eax,r8d
        imul    eax,ecx
        xor     edx,edx
        div     r12d
        mov     eax,[rsi+rax*4]
        stosd
        inc     ecx
        cmp     ecx,r12d
        jb      .col
        inc     r10d
        cmp     r10d,r13d
        jb      .row
        mov     rsi,r14
.publish:
        mov     edx,r13d
        shl     edx,16
        or      edx,r12d
        mov     r10d,[background_mode]
        mov     edi,SYSTEM_BACKGROUND
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rsi,[pixels]
        je      .done
        push    rax
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     rsi,[pixel_bytes]
        mov     eax,SYS_SYSTEM
        syscall
        pop     rax
.done:
        ret
.failed:
        mov     rax,-1
        ret
