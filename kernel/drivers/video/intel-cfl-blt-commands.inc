; Gen9 BCS logical-ring image. Restore only the context-specific state.
; The first page at LRCA is the process status page. Load commands start
; on the next page. Ring, PD and tail addresses are filled in by the BSP.
BCS_LRI = 0x11001000
BCS_END = 0x05000000
BCS_COPY = 0x54f00008                    ; XY_SRC_COPY_BLT, RGBA, 10 DW
BCS_ROP = 0x03cc0000                     ; 32 bpp, source copy
bcs_image:
        dd 0,BCS_LRI+27
        dd BCS_ENGINE+0x244,0x000f0009
        dd BCS_ENGINE+0x34,0
        dd BCS_ENGINE+0x30,bcs_ring_end-bcs_ring
        dd BCS_ENGINE+0x38,BCS_RING
        dd BCS_ENGINE+0x3c,1
        iterate off,0x168,0x140,0x110,0x11c,0x114,0x118,0x1c0,0x1c4,0x1c8
                dd BCS_ENGINE+off,0
        end iterate
        dd 0,0,0,BCS_LRI+17
        iterate off,0x3a8,0x28c,0x288,0x284,0x280,0x27c,0x278,0x274
                dd BCS_ENGINE+off,0
        end iterate
        dd BCS_ENGINE+0x270,0
        dd 13 dup 0,BCS_LRI+1,BCS_ENGINE+0x200,0
        dd 13 dup 0,BCS_LRI+87
        dd BCS_ENGINE+0x028,0,BCS_ENGINE+0x09c,0x01000000
        iterate off,0xc0,0x178,0x17c,0x358,0x170,0x150,0x154,0x158,0x41c
                dd BCS_ENGINE+off,0
        end iterate
        repeat 32
                dd BCS_ENGINE+0x600+(%-1)*4,0
        end repeat
        dd BCS_ENGINE+0x068,0,BCS_END
bcs_image_end:
assert bcs_image_end-bcs_image = 171*4

; Flush before executing a non-privileged PPGTT batch, then finish with
; a sequenced GGTT post-sync write. Never use a user-supplied opcode.
bcs_ring:
        dd 0x13044002,BCS_GGTT+BCS_FENCE+12,0,0
        dd 0x04000000,0x18800101,BCS_BATCH,0
        dd 0x13004002,BCS_GGTT+BCS_FENCE+4,0,0
        dd 0x04000001,0x02800000,0,0
bcs_ring_end:

; Collapse consecutive identical sparse rows to rectangles. A batch
; holds at most 409 commands. Reject fragmented frames before the ELSP
; write so that the normal CPU path can consume the unchanged damage.
bcs_commands:
        video_enter
        cld
        mov     rbx,BCS_VA+5*4096
        mov     r15,rbx
        cmp     byte [bcs_verified],0
        je      .full
        cmp     byte [video_gop_present_kind],VIDEO_DIRTY_BANDS
        jne     .full
        mov     r12d,[video_damage_top]
.band:
        mov     eax,r12d
        shl     eax,VIDEO_ROW_SHIFT
        lea     rbp,[video_damage_rows+rax]
        mov     r13d,r12d
        mov     rdi,rbp
.match:
        inc     r13d
        cmp     r13d,[video_damage_end]
        jae     .emit
        add     rdi,VIDEO_ROW_BYTES
        mov     rsi,rbp
        mov     ecx,VIDEO_SPANS
        repe    cmpsq
        jne     .emit
        sub     rdi,VIDEO_ROW_BYTES
        jmp     .match
.emit:
        xor     r14d,r14d
.span:
        mov     edx,[rbp+r14+4]
        test    edx,edx
        jz      .next
        mov     eax,[rbp+r14]
        shr     eax,2
        shr     edx,2
        call    .rect
        jc      .fallback
        add     r14d,8
        cmp     r14d,VIDEO_ROW_BYTES
        jb      .span
.next:
        mov     r12d,r13d
        cmp     r12d,[video_damage_end]
        jb      .band
        mov     eax,[video_damage_bytes]
        jmp     .end
.full:
        xor     r12d,r12d
        mov     r13d,[video_logical_height]
        xor     eax,eax
        mov     edx,[video_logical_width]
        call    .rect
        jc      .fallback
        mov     eax,[video_canvas_stride]
        imul    eax,[video_logical_height]
.end:
        cmp     rbx,r15
        je      .fallback
        mov     [bcs_work],eax
        mov     dword [rbx],BCS_END
        mov     rax,r15
        sub     rbx,r15
        lea     ecx,[rbx+4]
        call    bcs_flush
        video_leave
        clc
        ret
.fallback:
        video_leave
        stc
        ret
.rect:
        cmp     eax,edx
        jae     .invalid
        cmp     edx,[video_logical_width]
        ja      .invalid
        cmp     r12d,r13d
        jae     .invalid
        cmp     r13d,[video_logical_height]
        ja      .invalid
        lea     rcx,[r15+BCS_BATCH_BYTES-44]
        cmp     rbx,rcx
        ja      .invalid
        mov     ecx,[video_canvas_stride]
        mov     [rbx+28],ecx
        mov     ecx,[video_gop_pitch]
        shl     ecx,2
        or      ecx,BCS_ROP
        mov     dword [rbx],BCS_COPY
        mov     [rbx+4],ecx
        mov     ecx,r12d
        shl     ecx,16
        or      eax,ecx
        mov     [rbx+8],eax
        mov     [rbx+24],eax
        mov     ecx,r13d
        shl     ecx,16
        or      edx,ecx
        mov     [rbx+12],edx
        mov     ecx,BCS_DST
        cmp     dword [cfl_flip_target],CFL_PAIR_SURF
        jne     @f
        mov     ecx,BCS_PAIR_DST
@@:
        mov     [rbx+16],rcx
        mov     qword [rbx+32],BCS_SRC
        add     rbx,40
        clc
        ret
.invalid:
        stc
        ret

bcs_prepare:
        video_enter
        cld
        mov     rdi,BCS_VA+4096
        mov     ecx,4*512
        xor     eax,eax
        rep     stosq
        mov     rdi,BCS_VA+2*4096
        lea     rsi,[bcs_image]
        mov     ecx,(bcs_image_end-bcs_image)/4
        rep     movsd
        mov     rdi,BCS_VA+2*4096
        mov     rax,[bcs_phys+9*8]
        cmp     dword [cfl_flip_target],CFL_PAIR_SURF
        jne     @f
        mov     rax,[bcs_phys+BCS_PAIR_ROOT*8]
@@:
        mov     [rdi+0x33*4],eax
        shr     rax,32
        mov     [rdi+0x31*4],eax
        mov     rdi,BCS_VA+4*4096
        lea     rsi,[bcs_ring]
        mov     ecx,(bcs_ring_end-bcs_ring)/4
        rep     movsd
        mov     eax,[bcs_seq]
        inc     eax
        jnz     .token
        inc     eax
.token:
        mov     [bcs_seq],eax
        mov     [rdi-20],eax
        mov     rax,BCS_VA
        mov     dword [rax+BCS_FENCE],0
        mov     ecx,5*4096
        call    bcs_flush
        video_leave
        ret

; Poison the first and last visible pixel before a trial. Keep the
; source offset independent from the physical scanout pitch.
bcs_mark_trial:
        mov     r10,VIDEO_CANVAS_VA
        mov     r11,[video_gop_origin]
        mov     edx,[video_canvas_stride]
        imul    edx,[video_logical_height]
        mov     eax,[r10]
        not     eax
        mov     [r11],eax
        mov     eax,[r10+rdx-4]
        not     eax
        ; Last visible pixel, not the end of the allocation.
        mov     edx,[cfl_back_bytes]
        mov     ecx,[video_gop_pitch]
        sub     ecx,[video_logical_width]
        shl     ecx,2
        sub     edx,ecx
        mov     [r11+rdx-4],eax
        clflush [r11]
        clflush [r11+rdx-4]
        ret

; Do not assume that firmware's BLT MOCS uses snooped reads. Reuse the
; presentation workers on the exact immutable rows that generated the
; batch. No other core writes a command, descriptor or scanout register.
bcs_publish_pixels:
        video_enter
        movzx   eax,byte [video_gop_present_kind]
        mov     [rsp+32],eax
        cmp     byte [bcs_verified],0
        jne     .dispatch
        ; Both trials always copy the full canvas, even on a sparse frame.
        mov     byte [video_gop_present_kind],1
        call    bcs_mark_trial
.dispatch:
        mov     byte [video_scan_task],VIDEO_SCAN_PUBLISH
        call    video_submit_ranges
        ; APs have fenced before DONE. Finish the BSP's own lines before
        ; the ELSP writes, including when no helper could be borrowed.
        mfence
        mov     eax,[rsp+32]
        mov     [video_gop_present_kind],al
        mov     eax,[bcs_work]
        sub     rax,[video_frame_bytes]
        video_leave
        ret

; Same stripe ABI as video_native_range. Count logical bytes before
; rounding outwards to cache lines. Native flips require 64-byte pitch
; alignment, so no two workers can evict parts of the same line.
bcs_publish_range:
        mov     r9d,[video_canvas_stride]
        mov     eax,r12d
        imul    eax,r9d
        mov     r8,VIDEO_CANVAS_VA
        add     r8,rax
        mov     r11d,r13d
        sub     r11d,r12d
        xor     r10d,r10d
        cmp     byte [video_gop_present_kind],VIDEO_DIRTY_BANDS
        je      .partial
        imul    r11d,r9d
        add     r14d,r11d
        mov     rax,r8
        lea     rdx,[r8+r11]
        jmp     .flush
.partial:
        mov     r10d,r12d
        shl     r10d,VIDEO_ROW_SHIFT
        lea     r10,[video_damage_rows+r10]
.span:
        mov     edx,[r10+4]
        test    edx,edx
        jz      .end_row
        mov     eax,[r10]
        add     r14d,edx
        sub     r14d,eax
        and     eax,-64
        add     rax,r8
        add     rdx,r8
.flush:
        cmp     byte [bcs_flushopt],0
        je      .legacy
.optimized:
        clflushopt [rax]
        add     rax,64
        cmp     rax,rdx
        jb      .optimized
        jmp     .next
.legacy:
        clflush [rax]
        add     rax,64
        cmp     rax,rdx
        jb      .legacy
.next:
        test    r10,r10
        jz      .done
        add     r10,8
        test    r10b,VIDEO_ROW_BYTES-1
        jnz     .span
        jmp     .advance
.end_row:
        and     r10,-VIDEO_ROW_BYTES
        add     r10,VIDEO_ROW_BYTES
.advance:
        add     r8,r9
        dec     r11d
        jnz     .span
.done:
        ret
