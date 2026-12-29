; Native port of kernel/trunk/kernel.asm sys_putimage_palette and
; video/vesa20.inc vesa20_putimage. app_h_system entered with frame R12.
; Draw into the current thread's backing; composition handles occlusion.
app_put_image:
        cld
        mov     r13,[r12+CPU_FRAME_RSI]
        mov     ecx,[r12+CPU_FRAME_R9]
        cmp     ecx,32
        ja      app_h_blit.einval
        lea     rax,[.storage]
        movzx   ebx,byte [rax+rcx]
        test    ebx,ebx
        jz      app_h_blit.einval
        mov     ebp,[r12+CPU_FRAME_RDX]
        movzx   r15d,bp
        shr     ebp,16
        jz      app_h_blit.einval
        test    r15d,r15d
        jz      app_h_blit.einval

        ; Row advance uses the unclipped width, including any partial byte.
        mov     eax,ebp
        imul    eax,ebx
        add     eax,7
        shr     eax,3
        movsxd  r14,dword [r12+CPU_FRAME_R9+4]
        add     r14,rax
        mov     rdx,[app_window_running]
        mov     eax,[r12+CPU_FRAME_R10]
        movzx   r8d,ax
        shr     eax,16
        mov     esi,[rdx+window_width]
        mov     edi,esi
        sub     edi,eax
        jbe     app_h_blit.ok
        cmp     ebp,edi
        cmova   ebp,edi
        cmp     ebp,VIDEO_MAX_WIDTH
        ja      app_h_blit.einval
        mov     edi,[rdx+window_height]
        sub     edi,r8d
        jbe     app_h_blit.ok
        cmp     r15d,edi
        cmova   r15d,edi
        imul    r8d,esi
        add     r8d,eax
        mov     rdi,[rdx+window_pixels]
        lea     rdi,[rdi+r8*4]
        sub     esi,ebp
        shl     esi,2                   ; gap after visible destination pixels
        imul    ebx,ebp
        add     ebx,7
        shr     ebx,3                   ; visible bytes to copy per row

        ; The BSP serializes these handlers. Snapshot the palette before
        ; any drawing; app_copy_from_user resolves discontiguous pages.
        cmp     ecx,8
        ja      .check_rows
        mov     edx,4
        shl     edx,cl
        mov     [rsp+32],edx
        mov     rcx,[r12+CPU_FRAME_R8]
        xor     r8d,r8d
        call    app_check_range
        test    eax,eax
        jnz     app_h_blit.out
        mov     rcx,[r12+CPU_FRAME_R8]
        lea     rdx,[app_bounce]
        mov     r8d,[rsp+32]
        call    app_copy_from_user
        test    eax,eax
        jnz     app_h_blit.out
.check_rows:
        ; Check every visible span before touching the window. Row gaps
        ; can be negative (bottom-up) and need not contain mapped memory.
        mov     [rsp+32],r15d
.check:
        mov     rcx,r13
        mov     edx,ebx
        xor     r8d,r8d
        call    app_check_range
        test    eax,eax
        jnz     app_h_blit.out
        add     r13,r14
        dec     r15d
        jnz     .check
        mov     r13,[r12+CPU_FRAME_RSI]
        mov     r15d,[rsp+32]
.row:
        mov     rcx,r13
        lea     rdx,[app_image_row]
        mov     r8d,ebx
        call    app_copy_from_user
        test    eax,eax
        jnz     app_h_blit.out
        lea     r8,[app_image_row]
        lea     r9,[app_bounce]
        mov     ecx,ebp
        mov     eax,[r12+CPU_FRAME_R9]
        cmp     eax,8
        je      .indexed
        cmp     eax,1
        je      .mono
        cmp     eax,2
        je      .two
        cmp     eax,4
        je      .four
        cmp     eax,9
        je      .gray
        cmp     eax,15
        je      .rgb555
        cmp     eax,16
        je      .rgb565
        cmp     eax,24
        je      .bgr
.bgrx:
        mov     eax,[r8]
        add     r8,4
        and     eax,0xffffff
        stosd
        dec     ecx
        jnz     .bgrx
        jmp     .next
.bgr:
        movzx   eax,byte [r8+2]
        shl     eax,16
        mov     ax,[r8]
        add     r8,3
        stosd
        dec     ecx
        jnz     .bgr
        jmp     .next
.gray:
        movzx   eax,byte [r8]
        inc     r8
        imul    eax,0x10101
        stosd
        dec     ecx
        jnz     .gray
        jmp     .next

; Original putimage_get15bpp / putimage_get16bpp leave the low bits
; zero rather than replicating the high bits of the source channels.
iterate <label,green,gs,rs>, .rgb555,31,6,9, .rgb565,63,5,8
label:
        movzx   eax,word [r8]
        add     r8,2
        mov     edx,eax
        mov     r10d,eax
        and     eax,31
        and     edx,green shl 5
        and     r10d,31 shl (19-rs)
        shl     eax,3
        shl     edx,gs
        shl     r10d,rs
        or      eax,edx
        or      eax,r10d
        stosd
        dec     ecx
        jnz     label
        jmp     .next
end iterate

iterate <label,depth>, .mono,1, .two,2, .four,4
label:
        movzx   edx,byte [r8]
        inc     r8
        repeat 8/depth
                mov     eax,edx
                shr     eax,8-depth
                mov     eax,[r9+rax*4]
                and     eax,0xffffff
                stosd
                dec     ecx
                jz      .next
                shl     dl,depth
        end repeat
        jmp     label
end iterate
.indexed:
        movzx   eax,byte [r8]
        inc     r8
        mov     eax,[r9+rax*4]
        and     eax,0xffffff
        stosd
        dec     ecx
        jnz     .indexed
.next:
        add     rdi,rsi
        add     r13,r14
        dec     r15d
        jnz     .row
        mov     r10d,[r12+CPU_FRAME_R10]
        movzx   r11d,r10w
        shr     r10d,16
        mov     r8d,ebp
        mov     r9d,[rsp+32]
        jmp     app_h_blit.region

; Indexed pixels share bytes, gray (9) is one byte, 555 (15) one word.
.storage db 0,1,2,0,4,0,0,0,8,8,5 dup 0,16,16,7 dup 0,24,7 dup 0,32
