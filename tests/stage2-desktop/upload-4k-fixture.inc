; Use the actual MM walker on a parked PML4 for these uploads. Nothing
; is installed into CR3. Alternate two read-only frames across 16 PTs.
fixture_upload_resolve:
        cmp     byte [fixture_upload_active],0
        je      mm_vmm_resolve
        inc     dword [fixture_upload_count]
        mov     r8,[fixture_upload_root]
        jmp     mm_vmm_resolve_root

assert (MM_LARGE_REGION_BASE and 3fffffffh) = 0
assert (MM_LARGE_REGION_BASE shr 39) = 0
; The unseeded 4K shadow is a temporary app backing. Use the real BLIT
; handler including its domain checks and damage/scene publication.
fixture_upload_4k:
        app_enter
        push    qword [app_window_running]
        push    qword [app_blit_count]
        push    qword [app_stage]
        movzx   eax,byte [desktop_scene_changed]
        push    rax
        sub     rsp,48
        mov     [app_window_running],rbp
        mov     qword [app_blit_count],0
        lea     rcx,[fixture_upload_pml4]
        call    .physical
        mov     [fixture_upload_root],rax
        lea     rcx,[fixture_upload_pdpt]
        call    .physical
        or      eax,MM_PTE_US or MM_PTE_P
        mov     [fixture_upload_pml4],rax
        lea     rcx,[fixture_upload_pd]
        call    .physical
        or      eax,MM_PTE_US or MM_PTE_P
        mov     [fixture_upload_pdpt+(MM_LARGE_REGION_BASE shr 30)*8],rax
        xor     ebx,ebx
.tables:
        mov     ecx,ebx
        shl     ecx,12
        lea     rcx,[fixture_upload_pt+rcx]
        call    .physical
        or      eax,MM_PTE_US or MM_PTE_P
        mov     [fixture_upload_pd+rbx*8],rax
        inc     ebx
        cmp     ebx,16
        jb      .tables
        lea     rcx,[fixture_upload_source]
        call    .physical
        mov     rsi,rax
        lea     rcx,[fixture_upload_source+4096]
        call    .physical
        mov     rdx,rax
        or      rsi,MM_PTE_US or MM_PTE_P
        or      rdx,MM_PTE_US or MM_PTE_P
        bts     rsi,63
        bts     rdx,63
        lea     rdi,[fixture_upload_pt]
        mov     ecx,8100/2
.pages:
        mov     [rdi],rdx
        mov     [rdi+8],rsi
        add     rdi,16
        loop    .pages
        mov     byte [fixture_upload_active],1
        mov     dword [rbp+window_width],3840
        mov     dword [rbp+window_height],2160
        mov     rdi,[video_canvas_ptr]
        mov     [rbp+window_pixels],rdi
        lea     rdi,[fixture_upload_source]
        xor     eax,eax
        cld
.fill:
        stosd
        inc     eax
        cmp     eax,2048
        jb      .fill
        lea     r12,[fixture_draw_frame]
        mov     rax,MM_LARGE_REGION_BASE
        mov     [r12+CPU_FRAME_RDI],rax
        mov     qword [r12+CPU_FRAME_RSI],APP_BLIT_DST_X
        mov     qword [r12+CPU_FRAME_RDX],APP_BLIT_DST_Y
        mov     qword [r12+CPU_FRAME_R10],3840
        mov     qword [r12+CPU_FRAME_R8],2160
        ; Missing PTE, denied leaf, inaccessible parent, large page
        ; and a high frame outside the 512 MiB guest. All must fail
        ; before publishing writes, damage, workers or timing samples.
        mov     byte [rbp+window_dirty],1
        lea     rdi,[fixture_upload_pt+8099*8]
        mov     rsi,[rdi]
        mov     byte [fixture_upload_fault],1
        mov     qword [rdi],0
        call    .denied
        mov     [rdi],rsi
        mov     byte [fixture_upload_fault],2
        and     byte [rdi],0xff-MM_PTE_US
        call    .denied
        mov     rax,100000000h or MM_PTE_US or MM_PTE_P
        mov     [rdi],rax
        call    .denied
        mov     [rdi],rsi
        lea     rdi,[fixture_upload_pd+15*8]
        mov     rsi,[rdi]
        mov     byte [fixture_upload_fault],3
        and     byte [rdi],0xff-MM_PTE_US
        call    .denied
        mov     qword [rdi],200000h or MM_PTE_PS or MM_PTE_US or MM_PTE_P
        call    .denied
        mov     [rdi],rsi
        mov     byte [fixture_upload_fault],0
        call    .submit
        test    rax,rax
        jnz     .bad
        cmp     dword [fixture_upload_bytes],3840*2160*4
        jne     .bad
        call    .verify
        ; Reposting the same image must not schedule a frame.
        mov     byte [rbp+window_dirty],0
        call    .submit
        test    rax,rax
        jnz     .bad
        cmp     dword [fixture_upload_bytes],0
        jne     .bad
        cmp     byte [desktop_scene_changed],0
        jne     .bad
        cmp     byte [rbp+window_dirty],0
        jne     .bad
        movzx   eax,byte [video_avx2]
        imul    eax,3840*2160*4/64
        cmp     [fixture_upload_wide],eax
        jne     .bad
        ; A helper must have compared actual pixels. Upload activity
        ; must never leak into the recorded output or composition counts.
        cmp     dword [fixture_upload_helpers],0
        je      .bad
        cmp     dword [fixture_upload_helpers],VIDEO_MAX_HELPERS
        ja      .bad
        ; Opposite ends of the same row, including an X-only difference.
        mov     rdi,[rbp+window_pixels]
        xor     byte [rdi+(123*3840+17)*4+3],1
        xor     dword [rdi+(123*3840+3823)*4],0xabcd
        call    .submit
        test    rax,rax
        jnz     .bad
        cmp     dword [fixture_upload_bytes],128
        jne     .bad
        cmp     qword [app_blit_count],3
        jne     .bad
        cmp     byte [desktop_scene_changed],1
        jne     .bad
        cmp     byte [rbp+window_dirty],3
        jne     .bad
        lea     rsi,[.rectangles]
        lea     rdi,[rbp+window_damage_x]
        mov     ecx,8
        repe    cmpsd
        jne     .bad
        call    .verify
        ; Replay on the BSP with the same aliases and destinations.
        mov     al,[video_avx2]
        mov     [rsp+32],al
        mov     byte [video_avx2],0
        mov     byte [app_smp_enabled],0
        mov     byte [rbp+window_dirty],0
        mov     rdi,[rbp+window_pixels]
        xor     byte [rdi+(123*3840+17)*4+3],1
        xor     dword [rdi+(123*3840+3823)*4],0xabcd
        call    .submit
        mov     dl,[rsp+32]
        mov     [video_avx2],dl
        cmp     dword [fixture_upload_wide],0
        jne     .bad
        mov     byte [app_smp_enabled],1
        test    rax,rax
        jnz     .bad
        cmp     dword [fixture_upload_helpers],0
        jne     .bad
        cmp     dword [fixture_upload_bytes],128
        jne     .bad
        cmp     byte [rbp+window_dirty],3
        jne     .bad
        lea     rsi,[.rectangles]
        lea     rdi,[rbp+window_damage_x]
        mov     ecx,8
        repe    cmpsd
        jne     .bad
        call    .verify
        ; Dense and sparse updates sharing the same row. Force the
        ; first and last KiB to expand, leaving a third sparse change
        ; in the middle. Verify the exact order and full promoted areas.
        mov     byte [rbp+window_dirty],0
        mov     rdi,[rbp+window_pixels]
        add     rdi,2159*3840*4
        call    .promote
        xor     byte [rdi+1800*4+1],1
        add     rdi,14*1024
        call    .promote
        call    .submit
        test    rax,rax
        jnz     .bad
        cmp     dword [fixture_upload_dense],2
        jne     .bad
        cmp     dword [fixture_upload_bytes],2048+64
        jne     .bad
        cmp     byte [rbp+window_dirty],4
        jne     .bad
        lea     rsi,[.mixed]
        lea     rdi,[rbp+window_damage_x]
        mov     ecx,12
        repe    cmpsd
        jne     .bad
        call    .verify
        ; Two narrow runs start on the last row of band 0 and span
        ; both a whole band and a single row in band 2. The identical
        ; mask on row 31 must not fill the gap. Row 32 has only one run.
        mov     byte [rbp+window_dirty],0
        mov     rdi,[rbp+window_pixels]
        add     rdi,7*3840*4
        mov     ecx,10
.columns:
        xor     byte [rdi+17*4],1
        xor     byte [rdi+1234*4],1
        add     rdi,3840*4
        loop    .columns
        mov     rdi,[rbp+window_pixels]
        xor     byte [rdi+(31*3840+17)*4],1
        xor     byte [rdi+(31*3840+1234)*4],1
        xor     byte [rdi+(32*3840+17)*4],1
        call    .submit
        test    rax,rax
        jnz     .bad
        cmp     dword [fixture_upload_reports],5
        jne     .bad
        cmp     dword [fixture_upload_bytes],23*64
        jne     .bad
        cmp     byte [rbp+window_dirty],5
        jne     .bad
        lea     rsi,[.strips]
        lea     rdi,[rbp+window_damage_x]
        mov     ecx,16
        repe    cmpsd
        jne     .bad
        call    .verify
        ; Every source dword is in 0..2047. All pixels now differ.
        mov     byte [rbp+window_dirty],0
        mov     rdi,[rbp+window_pixels]
        mov     eax,-1
        mov     ecx,3840*2160
        rep     stosd
        call    .submit
        test    rax,rax
        jnz     .bad
        cmp     dword [fixture_upload_reports],1
        jne     .bad
        movzx   eax,byte [video_avx2]
        imul    eax,3840*2160*4/1024
        cmp     [fixture_upload_wide],eax
        jne     .bad
        cmp     dword [fixture_upload_dense],3840*2160*4/1024
        jne     .bad
        cmp     dword [fixture_upload_bytes],3840*2160*4
        jne     .bad
        cmp     byte [rbp+window_dirty],2
        jne     .bad
        lea     rsi,[.full]
        lea     rdi,[rbp+window_damage_x]
        mov     ecx,4
        repe    cmpsd
        jne     .bad
        call    .verify
        lea     rsi,[.ok]
        lea     rax,[.wide_ok]
        cmp     byte [video_avx2],0
        cmovne  rsi,rax
        call    com1_puts
        mov     byte [fixture_upload_active],0
        add     rsp,48
        pop     rax
        mov     [desktop_scene_changed],al
        pop     qword [app_stage]
        pop     qword [app_blit_count]
        pop     qword [app_window_running]
        app_leave
        ret
.physical:
        sub     rsp,104
        lea     rdx,[rsp+32]
        call    mm_vmm_resolve
        test    eax,eax
        jnz     .bad
        mov     rax,[rsp+32+48]
        mov     edx,eax
        cmp     rax,rdx
        jne     .bad
        test    eax,4095
        jnz     .bad
        add     rsp,104
        ret
.denied:
        sub     rsp,40
        call    .submit
        add     rsp,40
        cmp     rax,APP_EFAULT
        jne     .bad
        cmp     dword [fixture_upload_bytes],0
        jne     .bad
        cmp     dword [fixture_upload_helpers],0
        jne     .bad
        cmp     dword [fixture_upload_reports],0
        jne     .bad
        cmp     byte [desktop_scene_changed],0
        jne     .bad
        cmp     qword [app_blit_count],0
        jne     .bad
        ret
.promote:
        xor     byte [rdi],1
        xor     byte [rdi+777],1       ; unsampled byte
        pcmpeqd xmm0,xmm0
        movdqu  [rdi+336],xmm0
        movdqu  [rdi+672],xmm0
        movdqu  [rdi+1008],xmm0
        ret
.submit:
        mov     dword [fixture_upload_wide],0
        mov     dword [fixture_upload_reports],0
        mov     dword [fixture_upload_dense],0
        mov     dword [fixture_upload_helpers],0
        mov     dword [fixture_upload_bytes],0
        mov     dword [fixture_upload_count],0
        mov     dword [fixture_upload_leaves],0
        mov     byte [desktop_scene_changed],0
        mov     rcx,r12
        sub     rsp,56
        mov     rax,[video_upload_count]
        mov     [rsp+40],rax
        mov     eax,[video_frame_helpers]
        mov     [rsp+32],eax
        mov     eax,[video_tile_helpers]
        mov     [rsp+36],eax
        call    app_h_blit
        mov     edx,[rsp+32]
        cmp     edx,[video_frame_helpers]
        jne     .bad
        mov     edx,[rsp+36]
        cmp     edx,[video_tile_helpers]
        jne     .bad
        mov     rdx,[rsp+40]
        add     rsp,56
        mov     ecx,16
        cmp     byte [fixture_upload_fault],1
        jne     .walks
        inc     ecx                    ; missing leaf retries normal restore
.walks:
        cmp     [fixture_upload_count],ecx
        jne     .bad
        mov     ecx,8100-16
        cmp     byte [fixture_upload_fault],3
        jne     .leaves
        mov     ecx,15*511
.leaves:
        cmp     [fixture_upload_leaves],ecx
        jne     .bad
        test    rax,rax
        jnz     .failed_call
        lea     rcx,[rdx+1]
        cmp     rcx,[video_upload_count]
        jne     .bad
        and     edx,FRAME_SAMPLE_COUNT-1
        imul    edx,UPLOAD_SAMPLE_BYTES
        lea     rdx,[video_upload_samples+rdx]
        ; Cross-check against test-only instrumentation of actual stores
        ; and worker claims, not the kernel's own damage bounds.
        cmp     dword [rdx+40],3840*2160*4
        jne     .bad
        mov     ecx,[fixture_upload_bytes]
        cmp     ecx,[rdx+44]
        jne     .bad
        mov     ecx,[fixture_upload_dense]
        cmp     ecx,[rdx+48]
        jne     .bad
        mov     ecx,[fixture_upload_helpers]
        cmp     ecx,[rdx+52]
        jne     .bad
        mov     rcx,[video_frame_count]
        cmp     rcx,[rdx+32]
        jne     .bad
        mov     rcx,[rdx+8]
        test    rcx,rcx
        jz      .bad
        add     rcx,[rdx+16]
        add     rcx,[rdx+24]
        cmp     rcx,[rdx]
        ja      .bad
        ret
.failed_call:
        cmp     rdx,[video_upload_count]
        jne     .bad
        ret
.verify:
        mov     rdi,[rbp+window_pixels]
        xor     edx,edx
        cld
.page:
        mov     esi,edx
        and     esi,1
        xor     esi,1
        shl     esi,12
        lea     rsi,[fixture_upload_source+rsi]
        mov     ecx,1024
        repe    cmpsd
        jne     .bad
        inc     edx
        cmp     edx,8100
        jb      .page
        ret
.bad:
        lea     rsi,[.fail]
        call    com1_puts
        mov     eax,[fixture_upload_count]
        call    com1_puthex
        mov     eax,[fixture_upload_leaves]
        call    com1_puthex
        movzx   eax,byte [fixture_upload_fault]
        call    com1_puthex
        mov     eax,[fixture_upload_bytes]
        call    com1_puthex
        mov     rax,[app_blit_count]
        call    com1_puthex
        jmp     $
.rectangles dd 16,123,32,124,3808,123,3824,124
.mixed dd 0,2159,256,2160,1792,2159,1808,2160,3584,2159,3840,2160
.strips dd 16,7,32,17,1232,7,1248,17,16,31,32,33,1232,31,1248,32
.full dd 0,0,3840,2160
.wide_ok db 'UPLOAD-4K-OK-AVX2',13,10,0
.ok db 'UPLOAD-4K-OK',13,10,0
.fail db 'UPLOAD-4K-FAIL ',0
