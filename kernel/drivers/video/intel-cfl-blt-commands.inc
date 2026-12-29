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
        mov     eax,[cfl_back_bytes]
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

; Do not assume that firmware's BLT MOCS uses snooped reads. Write back
; just the source lines touched by the validated batch. The final fence
; orders every CLFLUSHOPT before publication to the submission port.
bcs_publish_pixels:
        video_enter
        mov     r12,BCS_VA+5*4096
        mov     r13d,[video_canvas_stride]
        mov     r14,VIDEO_CANVAS_VA
        cmp     byte [bcs_verified],0
        jne     .packet
        ; Never accept a stale identical frame as proof of a real copy.
        ; This plane is inactive. Evict both canaries before submission.
        mov     rdi,[video_gop_origin]
        mov     edx,[cfl_back_bytes]
        mov     eax,[r14]
        not     eax
        mov     [rdi],eax
        mov     eax,[r14+rdx-4]
        not     eax
        mov     [rdi+rdx-4],eax
        clflush [rdi]
        clflush [rdi+rdx-4]
.packet:
        cmp     dword [r12],BCS_END
        je      .done
        movzx   ebx,word [r12+10]
        movzx   ebp,word [r12+14]
        sub     ebp,ebx
        imul    ebx,r13d
        movzx   esi,word [r12+8]
        movzx   edi,word [r12+12]
        shl     esi,2
        and     esi,-64
        shl     edi,2
        add     rbx,r14
.row:
        lea     rax,[rbx+rsi]
        lea     rdx,[rbx+rdi]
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
        add     rbx,r13
        dec     ebp
        jnz     .row
        add     r12,40
        jmp     .packet
.done:
        mfence
        video_leave
        ret
