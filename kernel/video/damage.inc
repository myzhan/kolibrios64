; A dirty flag of 1 always takes precedence over partial updates. Keep
; accumulating on the BSP until GOP actually presents, including frames
; deferred while the hardware frame counter has not advanced yet.
VIDEO_DIRTY_BANDS = 2
VIDEO_SPANS = 4
VIDEO_ROW_SHIFT = 5
VIDEO_ROW_BYTES = 1 shl VIDEO_ROW_SHIFT
assert VIDEO_ROW_BYTES = VIDEO_SPANS*8

; RCX -> four dwords (left, top, width, height) saved by the compositor.
video_damage_saved:
        mov     r10d,[rcx]
        mov     r11d,[rcx+4]
        mov     r8d,[rcx+8]
        mov     r9d,[rcx+12]

; R10D:R11D = origin, R8D:R9D = dimensions. Store [left,right) byte
; offsets relative to each row, aligned outwards to the eight-pixel loop.
; The scaled path clips the aligned right edge back to its own pitch.
video_damage_rect:
        cmp     byte [video_gpu_dirty],1
        je      .done
        cmp     byte [video_gpu_online],0
        jne     .full
        cmp     byte [video_gop_seeded],0
        je      .full
        add     r8d,r10d
        jc      .full
        cmp     r8d,[video_logical_width]
        ja      .full
        add     r9d,r11d
        jc      .full
        cmp     r9d,[video_logical_height]
        ja      .full
        cmp     r11d,r9d
        jae     .done
        cmp     r10d,r8d
        jae     .done
        cmp     byte [video_gpu_dirty],VIDEO_DIRTY_BANDS
        je      .extend
        mov     [video_damage_top],r11d
        mov     [video_damage_end],r11d
        mov     dword [video_damage_bytes],0
        mov     byte [video_gpu_dirty],VIDEO_DIRTY_BANDS
.extend:
        ; Each row holds up to four sorted disjoint [left,right) spans.
        ; Zero end terminates a short row. Initialise gaps between newly
        ; exposed rows without touching stale entries outside [top,end).
        push    rdi
        push    rsi
        push    rbx
        sub     rsp,32
        cld
        xor     eax,eax
        mov     ecx,[video_damage_top]
        sub     ecx,r11d
        jbe     .below
        mov     edi,r11d
        shl     edi,VIDEO_ROW_SHIFT
        lea     rdi,[video_damage_rows+rdi]
        shl     ecx,VIDEO_ROW_SHIFT-3
        rep     stosq
        mov     [video_damage_top],r11d
.below:
        mov     ecx,r9d
        sub     ecx,[video_damage_end]
        jbe     .merge
        mov     edi,[video_damage_end]
        shl     edi,VIDEO_ROW_SHIFT
        lea     rdi,[video_damage_rows+rdi]
        shl     ecx,VIDEO_ROW_SHIFT-3
        rep     stosq
        mov     [video_damage_end],r9d
.merge:
        shl     r10d,2
        and     r10d,-32
        lea     r8d,[r8*4+31]
        and     r8d,-32
        mov     ebx,r9d
        sub     ebx,r11d
        shl     r11d,VIDEO_ROW_SHIFT
        lea     rdi,[video_damage_rows+r11]
        mov     esi,[video_damage_bytes]
.row:
        call    video_span_insert
        add     esi,eax
        add     rdi,VIDEO_ROW_BYTES
        dec     ebx
        jnz     .row
        mov     [video_damage_bytes],esi
        add     rsp,32
        pop     rbx
        pop     rsi
        pop     rdi
.done:
        ret
.full:
        mov     byte [video_gpu_dirty],1
        ret

; RDI row, [R10D,R8D) new bytes, all three preserved. EAX returns the
; increase in covered bytes including any gap filled on overflow. A fifth
; disjoint interval extends a neighbour, never loses pixels or allocates.
video_span_insert:
        xor     ecx,ecx
.find:
        mov     edx,[rdi+rcx+4]
        test    edx,edx
        jz      .append
        cmp     edx,r10d
        jae     .candidate
        add     ecx,8
        cmp     ecx,VIDEO_ROW_BYTES
        jb      .find
        jmp     .overflow
.candidate:
        mov     eax,[rdi+rcx]
        cmp     eax,r8d
        jbe     .overlap
        cmp     dword [rdi+VIDEO_ROW_BYTES-4],0
        je      .insert
        ; Overflow is rare. Form five spans on the stack, then close
        ; the smallest gap anywhere in the row. This bounds overdraw
        ; even if the new activity is at the far edge of a 4K screen.
.overflow:
        sub     rsp,VIDEO_ROW_BYTES+8
        xor     edx,edx
        xor     r9d,r9d
.gather:
        cmp     edx,ecx
        jne     .old
        mov     [rsp+rdx],r10d
        mov     [rsp+rdx+4],r8d
        jmp     .advance
.old:
        mov     rax,[rdi+r9]
        mov     [rsp+rdx],rax
        add     r9d,8
.advance:
        add     edx,8
        cmp     edx,VIDEO_ROW_BYTES+8
        jb      .gather
        mov     eax,-1
        mov     ecx,4
.gap:
        mov     edx,[rsp+rcx+4]
        sub     edx,[rsp+rcx]
        cmp     edx,eax
        cmovb   eax,edx
        cmovb   r9d,ecx
        add     ecx,8
        cmp     ecx,VIDEO_ROW_BYTES
        jb      .gap
        add     eax,r8d
        sub     eax,r10d
        xor     ecx,ecx
        xor     edx,edx
.scatter:
        cmp     ecx,r9d
        jne     .store
        add     edx,8               ; skip the two inner endpoints
.store:
        mov     r11d,[rsp+rdx]
        mov     [rdi+rcx],r11d
        add     edx,4
        add     ecx,4
        cmp     ecx,VIDEO_ROW_BYTES
        jb      .scatter
        add     rsp,VIDEO_ROW_BYTES+8
        ret
.insert:
        mov     edx,VIDEO_ROW_BYTES-8
.shift:
        mov     rax,[rdi+rdx-8]
        mov     [rdi+rdx],rax
        sub     edx,8
        cmp     edx,ecx
        ja      .shift
.append:
        mov     [rdi+rcx],r10d
        mov     [rdi+rcx+4],r8d
        mov     eax,r8d
        sub     eax,r10d
        ret
.overlap:
        ; EAX starts with the gain on the left. Consume all following
        ; spans reached by the new right edge and subtract their widths.
        xor     r9d,r9d
        cmp     eax,r10d
        jbe     .right
        mov     [rdi+rcx],r10d
        sub     eax,r10d
        mov     r9d,eax
.right:
        mov     eax,r9d
        cmp     edx,r8d
        jae     .done
        sub     eax,edx
        mov     edx,r8d
        lea     r9d,[rcx+8]
        mov     r11d,r9d
.consume:
        cmp     r11d,VIDEO_ROW_BYTES
        jae     .publish
        cmp     dword [rdi+r11+4],0
        je      .publish
        cmp     [rdi+r11],edx
        ja      .publish
        add     eax,[rdi+r11]
        sub     eax,[rdi+r11+4]
        cmp     edx,[rdi+r11+4]
        cmovb   edx,[rdi+r11+4]
        add     r11d,8
        jmp     .consume
.publish:
        add     eax,edx
        mov     [rdi+rcx+4],edx
        cmp     r9d,r11d
        je      .done
.pack:
        cmp     r11d,VIDEO_ROW_BYTES
        jae     .zero
        mov     rdx,[rdi+r11]
        mov     [rdi+r9],rdx
        add     r9d,8
        add     r11d,8
        jmp     .pack
.zero:
        mov     qword [rdi+r9],0
        add     r9d,8
        cmp     r9d,VIDEO_ROW_BYTES
        jb      .zero
.done:
        ret
