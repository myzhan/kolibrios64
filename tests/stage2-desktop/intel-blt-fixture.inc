; No Intel GPU in QEMU. Inspect the real pinned physical pages, context,
; ring, then decode the submitted command bytes and model the engine's
; memory effects. Never substitute a full-frame copy for a sparse command.
fixture_bcs_poll:
        video_enter
        lea     rdi,[fixture_bcs]
        mov     rdx,[cfl_pipe_base]
        mov     eax,[cfl_surface]
        cmp     eax,[rdx+CFL_PLANE_LIVE]
        jne     .bad
        cmp     eax,[rdx+CFL_PLANE_SURF]
        jne     .bad
        cmp     dword [rdi+0x1188],0x10001
        jne     .bad
        cmp     dword [rdi+0x230],0x1400111d
        jne     .bad
        cmp     byte [fixture_flip_tries],3
        jae     .stall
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
        mov     rax,CFL_BACK_VA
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
        cmp     qword [rbx+16],0x8000000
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
        mov     r9,CFL_BACK_VA
        lea     r9,[r9+rax*4]
.row:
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
        cmp     [bcs_work],r15d
        jne     .bad
        cmp     [video_frame_bytes],r15
        jne     .bad
        mov     rsi,[video_canvas_ptr]
        mov     rdi,CFL_BACK_VA
        mov     ecx,3840*2160/2
        repe    cmpsq
        jne     .bad
        lea     rsi,[.ok]
        cmp     r15d,3840*2160*4
        je      .print
        lea     rsi,[.partial]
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
        inc     byte [fixture_trials]
        cmp     byte [fixture_trials],2
        jne     .status
        ; A correct token and context event must not mask one bad pixel.
        mov     rax,CFL_BACK_VA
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
        lea     rsi,[.stalled]
        call    com1_puts
        mov     rax,[irq_tick_count]
        sub     rax,BCS_TIMEOUT
        mov     [bcs_start],rax
        video_leave
        ret
.corrupt db 'BCS-CORRUPT',13,10,0
.ok db 'BCS-FULL-OK',13,10,0
.partial db 'BCS-SPARSE-OK',13,10,0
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
        lea     r13,[r12+0xd000]
        mov     r14,VIDEO_CANVAS_VA
        mov     r15d,8100
        call    .verify
        jc      .bad
        ; Walk PD[64] to find the destination PTEs. Independently
        ; match their physical page to a page in the pinned workspace.
        mov     rax,[r12+0xb000+64*8]
        and     rax,-4096
        xor     ecx,ecx
.find:
        cmp     rax,[bcs_phys+rcx*8]
        je      .found
        inc     ecx
        cmp     ecx,BCS_PAGES
        jb      .find
        jmp     .bad
.found:
        shl     ecx,12
        lea     r13,[r12+rcx]
        mov     r14,CFL_BACK_VA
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
