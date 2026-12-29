; No Intel GPU in QEMU. Inspect the real pinned physical pages, context,
; ring, then decode the submitted command bytes and model the engine's
; memory effects. Never substitute a full-frame copy for a sparse command.
; Deny helpers on the single-target trial. Normal dispatch resumes
; with the second activation. Keep the real flush loops in both cases.
fixture_bcs_publish:
        cmp     byte [fixture_pair_tries],1
        jne     bcs_publish_pixels
        sub     rsp,40
        mov     al,[app_smp_enabled]
        mov     [rsp+32],al
        mov     byte [app_smp_enabled],0
        call    bcs_publish_pixels
        mov     cl,[rsp+32]
        mov     [app_smp_enabled],cl
        add     rsp,40
        ret

fixture_bcs_poll:
        video_enter
        lea     rdi,[fixture_bcs]
        mov     rdx,[cfl_pipe_base]
        mov     eax,[rdx+CFL_PLANE_LIVE]
        cmp     eax,[rdx+CFL_PLANE_SURF]
        jne     .bad
        cmp     eax,[cfl_flip_target]
        je      .bad
        mov     r9,CFL_BACK_VA
        cmp     dword [cfl_flip_target],0x10000000
        jne     .alternate
        cmp     eax,[cfl_surface]
        je      .target
        cmp     eax,0x16000000
        jne     .bad
        jmp     .target
.alternate:
        cmp     eax,0x10000000
        jne     .bad
        cmp     dword [cfl_flip_target],0x16000000
        jne     .bad
        mov     r9,CFL_PAIR_VA
.target:
        cmp     r9,[video_gop_origin]
        jne     .bad
        cmp     dword [rdi+0x1188],0x10001
        jne     .bad
        cmp     dword [rdi+0x230],0x1400111d
        jne     .bad
        cmp     byte [fixture_flip_tries],3
        jb      .run
        ; Stall A with B visible, then check that a failed return to
        ; GOP mirrors B only and leaves the late DMA destination alone.
        cmp     eax,0x16000000
        je      .stall
.run:
        mov     rax,BCS_VA
        mov     ecx,[bcs_seq]
        cmp     ecx,[rax+0x600]
        je      .finish
        cmp     dword [rax+0x2004],0x1100101b
        jne     .bad
        cmp     dword [rax+0x2008],0x22244
        jne     .bad
        cmp     dword [rax+0x201c],64
        jne     .bad
        cmp     dword [rax+0x2024],0x14004000
        jne     .bad
        cmp     dword [rax+0x202c],1
        jne     .bad
        mov     rdx,[bcs_phys+72]
        cmp     dword [cfl_flip_target],0x16000000
        jne     @f
        mov     rdx,[bcs_phys+BCS_PAIR_ROOT*8]
@@:
        cmp     [rax+0x20cc],edx
        jne     .bad
        shr     rdx,32
        cmp     [rax+0x20c4],edx
        jne     .bad
        cmp     dword [rax+0x4014],0x18800101
        jne     .bad
        cmp     qword [rax+0x4018],0x200000
        jne     .bad
        cmp     dword [rax+0x4020],0x13004002
        jne     .bad
        cmp     qword [rax+0x4024],0x14000604
        jne     .bad
        cmp     [rax+0x402c],ecx
        jne     .bad
        cmp     byte [bcs_verified],0
        jne     .copy
        mov     rdx,VIDEO_CANVAS_VA
        mov     rax,[video_gop_origin]
        mov     ecx,[rdx]
        not     ecx
        cmp     [rax],ecx
        jne     .bad
        mov     ecx,[rdx+3840*2160*4-4]
        not     ecx
        cmp     [rax+3840*2160*4-4],ecx
        jne     .bad
        call    fixture_bcs_pages
        jc      .bad
.copy:
        xor     r15d,r15d
        mov     rbx,BCS_VA+0x5000
        lea     rbp,[rbx+16384-44]
.packet:
        cmp     dword [rbx],0x05000000
        je      .done
        cmp     rbx,rbp
        ja      .bad
        cmp     dword [rbx],0x54f00008
        jne     .bad
        cmp     dword [rbx+4],0x03cc3c00
        jne     .bad
        cmp     dword [rbx+28],15360
        jne     .bad
        mov     eax,0x8000000
        cmp     dword [cfl_flip_target],0x16000000
        jne     @f
        mov     eax,0xc000000
@@:
        cmp     [rbx+16],rax
        jne     .bad
        cmp     qword [rbx+32],0x4000000
        jne     .bad
        mov     eax,[rbx+8]
        cmp     eax,[rbx+24]
        jne     .bad
        movzx   r12d,ax
        shr     eax,16
        movzx   r13d,word [rbx+12]
        movzx   r14d,word [rbx+14]
        cmp     r13d,3840
        ja      .bad
        cmp     r14d,2160
        ja      .bad
        sub     r13d,r12d
        jbe     .bad
        sub     r14d,eax
        jbe     .bad
        imul    eax,3840
        add     eax,r12d
        mov     r8,[video_canvas_ptr]
        lea     r8,[r8+rax*4]
        mov     r9,[video_gop_origin]
        lea     r9,[r9+rax*4]
.row:
        mov     rcx,VIDEO_CANVAS_VA
        neg     rcx
        add     rcx,r8
        lea     rdx,[rcx+r13*4-1]
        shr     rcx,6
        shr     rdx,6
.line:
        cmp     byte [fixture_bcs_lines+rcx],1
        jne     .bad
        mov     byte [fixture_bcs_lines+rcx],0
        inc     ecx
        cmp     ecx,edx
        jbe     .line
        mov     rsi,r8
        mov     rdi,r9
        mov     ecx,r13d
        cld
        rep     movsd
        lea     r15d,[r15+r13*4]
        add     r8,15360
        add     r9,15360
        dec     r14d
        jnz     .row
        add     rbx,40
        jmp     .packet
.done:
        cmp     dword [fixture_bad_line],0
        jne     .bad
        xor     eax,eax
        lea     rdi,[fixture_bcs_lines]
        mov     ecx,3840*2160/16/8
        cld
        repe    scasq
        jne     .bad
        cmp     byte [fixture_pair_tries],1
        jne     .parallel
        cmp     dword [video_frame_helpers],0
        jne     .bad
        lea     rsi,[.serial]
        jmp     .report
.parallel:
        cmp     dword [video_frame_helpers],0
        je      .bytes
        lea     rsi,[.smp]
.report:
        call    com1_puts
.bytes:
        cmp     [bcs_work],r15d
        jne     .bad
        cmp     [video_frame_bytes],r15
        jne     .bad
        mov     rsi,[video_canvas_ptr]
        mov     rdi,[video_gop_origin]
        mov     ecx,3840*2160/2
        repe    cmpsq
        jne     .bad
        lea     rsi,[.ok]
        cmp     r15d,3840*2160*4
        je      .print
        lea     rsi,[.partial]
        cmp     dword [cfl_flip_target],0x16000000
        jne     .print
        lea     rsi,[.alternate_rect]
.print:
        call    com1_puts
        ; Fence without a new CSB record must not permit a flip.
        mov     rax,BCS_VA
        mov     ecx,[bcs_seq]
        mov     [rax+0x600],ecx
        mov     rax,[irq_tick_count]
        mov     [bcs_start],rax
        video_leave
        ret
.finish:
        cmp     byte [bcs_verified],0
        jne     .status
        cmp     byte [fixture_pair_tries],3
        jne     .status
        cmp     byte [bcs_tested],0
        je      .status
        ; A correct token and context event must not mask one bad pixel.
        mov     rax,[video_gop_origin]
        xor     dword [rax+15360+172],1
        lea     rsi,[.corrupt]
        call    com1_puts
.status:
        mov     eax,[bcs_csb]
        inc     eax
        cmp     eax,6
        jb      .slot
        xor     eax,eax
.slot:
        mov     [rdi+0x3a0],eax
        mov     dword [rdi+rax*8+0x370],0x18
        mov     edx,[bcs_id]
        mov     [rdi+rax*8+0x374],edx
        mov     dword [rdi+0x9c],0x200
        video_leave
        ret
.bad:
        lea     rsi,[.fail]
        call    com1_puts
.stall:
        mov     rax,CFL_BACK_VA
        mov     dword [rax+4096],0x66778899
        lea     rsi,[.stalled]
        call    com1_puts
        mov     rax,[irq_tick_count]
        sub     rax,BCS_TIMEOUT
        mov     [bcs_start],rax
        video_leave
        ret
.serial db 'BCS-SERIAL',13,10,0
.smp db 'BCS-PARALLEL',13,10,0
.corrupt db 'BCS-CORRUPT',13,10,0
.ok db 'BCS-FULL-OK',13,10,0
.partial db 'BCS-SPARSE-A',13,10,0
.alternate_rect db 'BCS-SPARSE-B',13,10,0
.fail db 'BCS-FAIL',13,10,0
.stalled db 'BCS-STALLED',13,10,0

fixture_bcs_pages:
        video_enter
        sub     rsp,64
        xor     ebx,ebx
        mov     r12,BCS_VA
        lea     r13,[fixture_bcs+0x4000]
        mov     r14,r12
        mov     r15d,5
        mov     ebp,1
        call    .verify
        jc      .bad
        ; Walk the actual selected PML4 from the context image. Check
        ; that only the chosen destination is reachable, verify every
        ; page of its GGTT and private translations against the CPU VMM.
        mov     eax,dword [r12+0x20cc]
        mov     edx,[r12+0x20c4]
        shl     rdx,32
        or      rax,rdx
        call    fixture_bcs_workspace
        jc      .bad
        mov     rax,[rax]
        call    fixture_bcs_workspace
        jc      .bad
        mov     rax,[rax]
        call    fixture_bcs_workspace
        jc      .bad
        mov     [rsp+96],rax
        mov     r15d,8100
        mov     ebp,1
        mov     r14,VIDEO_CANVAS_VA
        mov     rax,[rax+32*8]
        call    fixture_bcs_workspace
        jc      .bad
        mov     r13,rax
        call    .verify
        jc      .bad
        mov     rax,[rsp+96]
        mov     r14,CFL_BACK_VA
        lea     r13,[fixture_gtt]
        lea     rsi,[.primary]
        mov     ecx,64
        mov     edx,96
        cmp     dword [cfl_flip_target],0x16000000
        jne     .root
        mov     r14,CFL_PAIR_VA
        lea     r13,[fixture_pair_gtt]
        lea     rsi,[.alternate]
        xchg    edx,ecx
.root:
        ; All directory entries of the other destination must be absent.
        repeat 17
                cmp     qword [rax+rdx*8+(%-1)*8],0
                jne     .bad
        end repeat
        mov     rdi,rax
        mov     ebx,ecx
        mov     rax,[rdi+rbx*8]
        call    fixture_bcs_workspace
        jc      .bad
        mov     [rsp+96],rax
        ; Discontinuities in a PT group must not be hidden by a linear
        ; walk of the kernel virtual mapping of the leaf pages.
        xor     ecx,ecx
.dirs:
        mov     rax,[rdi+rbx*8]
        call    fixture_bcs_workspace
        jc      .bad
        mov     rdx,[rsp+96]
        add     rdx,rcx
        cmp     rdx,rax
        jne     .bad
        mov     edx,ecx
        shr     edx,9
        mov     rax,[rdi+32*8+rdx]
        call    fixture_bcs_workspace
        jc      .bad
        lea     rdx,[r12+0xd000+rcx]
        cmp     rdx,rax
        jne     .bad
        add     ecx,4096
        inc     ebx
        cmp     ecx,17*4096
        jb      .dirs
        call    com1_puts
        call    .verify
        jc      .bad
        sub     r14,8100*4096
        mov     r13,[rsp+96]
        mov     ebp,3
        call    .verify
        jc      .bad
        lea     rsi,[.ok]
        call    com1_puts
        add     rsp,64
        video_leave
        clc
        ret
.bad:
        add     rsp,64
        video_leave
        stc
        ret
.verify:
        xor     ebx,ebx
.loop:
        mov     rcx,r14
        lea     rdx,[rsp+40]
        sub     rsp,40
        call    mm_vmm_resolve
        add     rsp,40
        test    eax,eax
        jnz     .wrong
        mov     rax,[rsp+88]
        or      rax,rbp
        cmp     rax,[r13+rbx*8]
        jne     .wrong
        add     r14,4096
        inc     ebx
        cmp     ebx,r15d
        jb      .loop
        cmp     qword [r13+rbx*8],0
        jne     .wrong
        clc
        ret
.wrong:
        stc
        ret
.ok db 'BCS-PAGES-OK',13,10,0
.primary db 'BCS-ROOT-A',13,10,0
.alternate db 'BCS-ROOT-B',13,10,0

; First bind must reject even one occupied GGTT slot without clearing it
; or gaining a permanent hold on the desktop's dynamic allocation.
fixture_bcs_bind:
        cmp     byte [bcs_bound],0
        jne     bcs_bind
        video_enter
        mov     qword [fixture_bcs+0x4010],0x10203001
        call    bcs_bind
        jnc     .bad
        cmp     qword [fixture_bcs+0x4010],0x10203001
        jne     .bad
        cmp     dword [bcs_pinned],0
        jne     .bad
        mov     qword [fixture_bcs+0x4010],0
        call    bcs_bind
        jc      .bad
        lea     rsi,[.ok]
        call    com1_puts
        video_leave
        clc
        ret
.bad:
        lea     rsi,[.fail]
        call    com1_puts
        video_leave
        stc
        ret
.ok db 'BCS-CONFLICT-OK',13,10,0
.fail db 'BCS-FAIL',13,10,0

; Resolve a physical page from an actual GPU page table entry.
fixture_bcs_workspace:
        and     rax,-4096
        xor     edx,edx
.next:
        cmp     rax,[bcs_phys+rdx*8]
        je      .found
        inc     edx
        cmp     edx,BCS_PAGES
        jb      .next
        stc
        ret
.found:
        shl     edx,12
        mov     rax,BCS_VA
        add     rax,rdx
        clc
        ret

; First exercise both reasons to retain the single GPU target. Retry
; with ample RAM and a free GGTT, including a partial bind failure.
fixture_pair_bind:
        video_enter
        inc     byte [fixture_pair_tries]
        cmp     byte [fixture_pair_tries],1
        jne     .retry
        mov     byte [fixture_pair_low],1
        call    bcs_pair_bind
        jnc     .bad
        mov     byte [fixture_pair_low],0
        cmp     dword [cfl_pair_bytes],0
        jne     .bad
        mov     qword [fixture_pair_gtt+4096],0x55667001
        call    bcs_pair_bind
        jnc     .bad
        cmp     qword [fixture_pair_gtt+4096],0x55667001
        jne     .bad
        cmp     dword [cfl_pair_bytes],0
        jne     .bad
        mov     qword [fixture_pair_gtt+4096],0
        lea     rsi,[.single]
        call    com1_puts
        video_leave
        stc
        ret
.retry:
        cmp     byte [fixture_pair_tries],2
        jne     .again
        mov     byte [fixture_flip_bad_leaf],1
        call    bcs_pair_bind
        jnc     .bad
        mov     byte [fixture_flip_bad_leaf],0
        cmp     dword [cfl_pair_bytes],0
        jne     .bad
        cmp     dword [fixture_flip_maps],0
        jne     .bad
        xor     eax,eax
        lea     rdi,[fixture_pair_gtt]
        mov     ecx,8100
        cld
        repe    scasq
        jne     .bad
        lea     rsi,[.pair]
        call    com1_puts
.again:
        call    bcs_pair_bind
        jc      .bad
        cmp     dword [cfl_pair_bytes],3840*2160*4
        jne     .bad
        cmp     dword [fixture_flip_maps],0
        jne     .bad
        video_leave
        clc
        ret
.bad:
        lea     rsi,[.fail]
        call    com1_puts
        video_leave
        stc
        ret
.single db 'BCS-SINGLE-OK',13,10,0
.pair db 'BCS-PAIR-OK',13,10,0
.fail db 'BCS-FAIL',13,10,0
