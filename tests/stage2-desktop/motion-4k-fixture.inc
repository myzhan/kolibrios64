; Split the unused 4K shadow at row 1120. Use a large packed source with
; a clipped pitch and a short last band. Verify both the number of real
; comparisons and every destination pixel after each translation.
fixture_motion_4k:
        app_enter
        cmp     dword [app_drag_mapped],0
        jne     .bad
        mov     dword [app_drag_w],3817
        mov     dword [app_drag_h],997+APP_WINDOW_TITLE_H
        call    app_motion_reserve
        cmp     qword [app_motion_maps],0
        je      .bad
        mov     dword [rbp+window_width],3821
        mov     dword [rbp+window_height],997
        mov     byte [rbp+window_dirty],0
        mov     rdi,[video_canvas_ptr]
        lea     rax,[rdi+3840*1120*4]
        mov     [rbp+window_pixels],rax
        mov     ecx,3840*2160
        mov     eax,0xac880099
        cld
        rep     stosd
        ; Only one byte in the reserved channel varies. Both copies of
        ; that pixel stay in one tile on positive motion, two on reversal.
        mov     rdi,[rbp+window_pixels]
        xor     byte [rdi+(423*3821+987)*4+3],1
        mov     r12d,2
        mov     r13d,40
        call    .paint
        mov     dword [app_motion_dx],4
        mov     dword [app_motion_dy],2
        mov     r12d,6
        mov     r13d,42
        call    .cold
        ; The first arriving strips happened to match. Force a real
        ; change outside the preceding client on the same displacement.
        mov     rax,[video_canvas_ptr]
        xor     dword [rax+(45*3840+3826)*4],0x334455
        xor     dword [rax+(1040*3840+50)*4],0xabcdef
        mov     r12d,10
        mov     r13d,44
        mov     r15d,238*124-1
        call    .warm
        cmp     dword [fixture_motion_direct],1
        jne     .bad
        mov     dword [app_motion_dx],-4
        mov     dword [app_motion_dy],-2
        mov     r12d,6
        mov     r13d,42
        ; The first reversal can already reuse the known flat tiles.
        ; Four translated tiles touch the one unknown tile.
        mov     r15d,237*123-4
        call    .warm
        cmp     dword [fixture_motion_direct],0
        jne     .bad
        mov     r12d,2
        mov     r13d,40
        mov     r15d,237*123-2
        call    .warm
        cmp     dword [fixture_motion_direct],2
        jne     .bad
        ; A nonadjacent reuse must survive the direction change.
        mov     dword [app_motion_dx],4
        mov     dword [app_motion_dy],2
        mov     r12d,6
        mov     r13d,42
        mov     r15d,238*124-1
        call    .warm
        cmp     dword [fixture_motion_direct],1
        jne     .bad
        call    app_drag_release
        cmp     qword [video_drag_paints],5
        jne     .bad
        cmp     qword [video_drag_reused],4
        jne     .bad
        cmp     qword [video_drag_candidates],5*3817*997*4
        jne     .bad
        cmp     qword [video_drag_skipped],(2*(238*124-1)+2*237*123-6)*512
        jne     .bad
        ; A scrolling 3072x256 band within a 3817x997 window. Learn
        ; opposite motions on a uniform canvas before changing the band.
        call    app_motion_reserve
        mov     rdi,[rbp+window_pixels]
        mov     ecx,3821*997
        xor     eax,eax
        cld
        rep     stosd
        mov     r12d,2
        mov     r13d,40
        call    .paint
        mov     dword [app_motion_dx],4
        mov     dword [app_motion_dy],2
        add     r12d,4
        add     r13d,2
        call    .cold
        mov     dword [app_motion_dx],-4
        mov     dword [app_motion_dy],-2
        sub     r12d,4
        sub     r13d,2
        mov     r15d,237*123
        call    .warm
        mov     eax,0xff000000
        call    .band
        mov     dword [app_motion_dx],4
        mov     dword [app_motion_dy],2
        add     r12d,4
        add     r13d,2
        ; The union of D and D-(4,2) is 193x33 tiles. Its left
        ; and right boundaries bisect two different bitmap words.
        mov     r15d,238*124-193*33
        call    .wide
        cmp     dword [fixture_motion_direct],0
        jne     .bad
        cmp     byte [rbp+window_dirty],0
        jne     .bad
        add     r12d,4
        add     r13d,2
        ; The live paint learned the new band. On the very next move
        ; metadata must recover its interior and both boundaries.
        mov     r15d,238*124-(193*33-191*31)
        call    .wide
        cmp     dword [fixture_motion_direct],193*33-191*31
        jne     .bad
        add     r12d,4
        add     r13d,2
        ; The 191x31 interior of the 193x33 union stays unchanged.
        mov     r15d,238*124-(193*33-191*31)
        call    .warm
        cmp     dword [fixture_motion_direct],193*33-191*31
        jne     .bad
        ; Revert while stationary. Split the notification at a word
        ; boundary. The two translated footprints overlap by one tile.
        xor     eax,eax
        call    .band
        mov     byte [rbp+window_dirty],3
        mov     dword [rbp+window_damage_x2],128*16
        mov     dword [rbp+window_damage_more],128*16
        mov     dword [rbp+window_damage_more+4],20*8
        mov     dword [rbp+window_damage_more+8],223*16
        mov     dword [rbp+window_damage_more+12],52*8
        mov     rax,rbp
        call    app_motion_invalidate
        mov     byte [rbp+window_dirty],0
        call    .paint
        mov     dword [app_motion_dx],-4
        mov     dword [app_motion_dy],-2
        sub     r12d,4
        sub     r13d,2
        mov     r15d,237*123-193*33
        call    .wide
        cmp     dword [fixture_motion_direct],0
        jne     .bad
        sub     r12d,4
        sub     r13d,2
        mov     r15d,237*123
        call    .warm
        mov     dword [app_motion_dx],4
        mov     dword [app_motion_dy],2
        add     r12d,4
        add     r13d,2
        ; The negative movement rebuilt the descriptors. Reuse them
        ; on the positive key without counting the surviving bits twice.
        mov     r15d,238*124
        call    .wide
        cmp     dword [fixture_motion_direct],0
        jne     .bad
        call    app_drag_release
        ; Two columns of colored panels with a horizontal boundary
        ; and a third region using the former 32-bit invalid marker.
        ; Both axes differ only in the fourth byte. No hash or RGB-only
        ; comparison can justify dropping a changed tile here.
        call    app_motion_reserve
        mov     rdi,[rbp+window_pixels]
        xor     ebx,ebx
        cld
.panels:
        mov     eax,0xffffffff
        cmp     ebx,512
        jb      @f
        xor     eax,02000000h
@@:
        mov     ecx,80*16
        rep     stosd
        xor     eax,01000000h
        mov     ecx,80*16
        rep     stosd
        mov     eax,0753bc17h
        mov     ecx,3821-160*16
        rep     stosd
        inc     ebx
        cmp     ebx,997
        jb      .panels
        xor     r12d,r12d
        mov     r13d,40
        call    .paint
        ; Crossing the right edge of each panel fails the initial
        ; horizontal comparison. Both boundary columns must still be
        ; classified before the next displacement.
        lea     r14,[.steps]
.step:
        mov     eax,[r14]
        mov     edx,[r14+4]
        mov     [app_motion_dx],eax
        mov     [app_motion_dy],edx
        add     r12d,eax
        add     r13d,edx
        mov     r15d,[r14+8]
        call    .warm
        mov     eax,[r14+12]
        cmp     [fixture_motion_direct],eax
        jne     .bad
        add     r14,16
        cmp     dword [r14],-1
        jne     .step
        ; The next displacement has been evicted. A changed pixel at
        ; column 2 matches the old canvas at column 1 but that match
        ; cannot be used after this paint. Also check the inverse key.
        mov     rdi,[rbp+window_pixels]
        xor     dword [rdi+(64*3821+32)*4],40000000h
        mov     byte [rbp+window_dirty],2
        mov     dword [rbp+window_damage_x],32
        mov     dword [rbp+window_damage_y],64
        mov     dword [rbp+window_damage_x2],33
        mov     dword [rbp+window_damage_y2],65
        mov     dword [app_motion_dx],16
        mov     r12d,23
        mov     r15d,235*124-2
        call    .warm
        cmp     byte [rbp+window_dirty],0
        jne     .bad
        mov     dword [app_motion_dx],-16
        mov     r12d,7
        mov     r15d,235*124-2
        call    .warm
        mov     dword [app_motion_dx],16
        mov     r12d,23
        call    .warm
        ; A large producer update takes the bounded reset path.
        mov     byte [rbp+window_dirty],2
        mov     dword [rbp+window_damage_x2],3800
        mov     dword [rbp+window_damage_y2],990
        mov     rax,rbp
        call    app_motion_invalidate
        mov     byte [rbp+window_dirty],0
        cmp     dword [app_motion_count],0
        jne     .bad
        call    app_drag_release
        cmp     qword [app_motion_colors],0
        jne     .bad

        ; Every neighbor in this texture differs. The second move must
        ; copy the whole overlap without comparing any complete tile.
        call    app_motion_reserve
        mov     rdi,[rbp+window_pixels]
        mov     ecx,3821*997
        xor     eax,eax
.texture:
        stosd
        inc     eax
        loop    .texture
        ; Two mixed neighbors with identical first pixels still need
        ; comparison. Their contents differ, including the final row.
        mov     rdi,[rbp+window_pixels]
        mov     dword [rdi+16*4],0
        xor     r12d,r12d
        mov     r13d,40
        call    .paint
        mov     dword [app_motion_dx],1
        mov     dword [app_motion_dy],0
        inc     r12d
        call    .cold
        inc     r12d
        call    .warm
        cmp     dword [fixture_motion_direct],238*124
        jne     .bad
        ; No prior move with this magnitude or its reverse. These
        ; copy-only maps have zero skipped bytes, yet must be consulted.
        mov     dword [app_motion_dx],16
        add     r12d,16
        call    .cold
        cmp     dword [fixture_motion_direct],237*124-1
        jne     .bad
        mov     dword [app_motion_dx],-16
        sub     r12d,16
        call    .cold
        cmp     dword [fixture_motion_direct],237*124-1
        jne     .bad
        mov     dword [app_motion_dx],1
        ; A stationary producer writes 32 flat pixels on eight rows.
        ; Both the original and translated footprint must be rechecked.
        ; Of three invalidated tiles, exactly one is now equal.
        mov     rdi,[rbp+window_pixels]
        add     rdi,(64*3821+16)*4
        mov     edx,8
.fill:
        mov     ecx,32
        mov     eax,0x1371ab55
        rep     stosd
        add     rdi,(3821-32)*4
        dec     edx
        jnz     .fill
        mov     byte [rbp+window_dirty],2
        mov     dword [rbp+window_damage_x],16
        mov     dword [rbp+window_damage_y],64
        mov     dword [rbp+window_damage_x2],48
        mov     dword [rbp+window_damage_y2],72
        mov     rax,rbp
        call    app_motion_invalidate
        mov     byte [rbp+window_dirty],0
        call    .paint
        inc     r12d
        call    .warm
        cmp     dword [fixture_motion_direct],238*124-3
        jne     .bad
        inc     r12d
        mov     r15d,1
        call    .warm
        cmp     dword [fixture_motion_direct],238*124-1
        jne     .bad
        ; A *new* shift must see the two freshly painted flat tiles,
        ; using their restored descriptions rather than the +1 key.
        mov     dword [app_motion_dx],-2
        sub     r12d,2
        call    .warm
        cmp     dword [fixture_motion_direct],0
        jne     .bad
        mov     dword [app_motion_dx],1
        ; Change the shared edge while moving. A transient comparison
        ; with the old canvas cannot become a proof for the next move.
        mov     rdi,[rbp+window_pixels]
        xor     dword [rdi+(64*3821+32)*4],0x44000000
        mov     byte [rbp+window_dirty],2
        inc     r12d
        call    .cold
        cmp     dword [fixture_motion_direct],238*124-3
        jne     .bad
        cmp     byte [rbp+window_dirty],0
        jne     .bad
        inc     r12d
        call    .warm
        cmp     dword [fixture_motion_direct],238*124-3
        jne     .bad
        inc     r12d
        call    .warm
        cmp     dword [fixture_motion_direct],238*124
        jne     .bad
        ; Restore just the first pixel of tile 2. With dx=1 the old
        ; destination intersects the edit only in tile 1. Tile 2's copy
        ; is still valid, tile 1 must be compared and then retained.
        mov     rdi,[rbp+window_pixels]
        xor     dword [rdi+(64*3821+32)*4],0x44000000
        mov     byte [rbp+window_dirty],2
        mov     dword [rbp+window_damage_x],32
        mov     dword [rbp+window_damage_x2],33
        mov     dword [rbp+window_damage_y2],65
        inc     r12d
        call    .cold
        cmp     dword [fixture_motion_direct],238*124-2
        jne     .bad
        cmp     byte [rbp+window_dirty],0
        jne     .bad
        inc     r12d
        call    .warm
        cmp     dword [fixture_motion_direct],238*124-1
        jne     .bad
        inc     r12d
        mov     r15d,1
        call    .warm
        cmp     dword [fixture_motion_direct],238*124-1
        jne     .bad
        call    app_drag_release

        ; Test fresh diagonal keys. All first pixels differ except one
        ; deliberately planted match. The rest of that tile must change.
        ; The positive displacement reaches the partial right/bottom
        ; strips. The negative displacement crosses stripe boundaries.
        call    app_motion_reserve
        mov     rdi,[rbp+window_pixels]
        mov     ecx,3821*997
        xor     eax,eax
.diagonal:
        stosd
        inc     eax
        loop    .diagonal
        mov     rdi,[rbp+window_pixels]
        mov     dword [rdi+(3*3821+5)*4],0
        mov     dword [rdi+(3*3821+21)*4],0x80000010
        mov     r12d,2
        mov     r13d,40
        call    .paint
        mov     dword [app_motion_dx],1
        mov     dword [app_motion_dy],0
        inc     r12d
        call    .cold
        mov     dword [app_motion_dx],5
        mov     dword [app_motion_dy],3
        add     r12d,5
        add     r13d,3
        call    .cold
        cmp     dword [fixture_motion_probes],238*124-1
        jne     .bad
        cmp     dword [fixture_compared],364
        jne     .bad
        mov     dword [app_motion_dx],-7
        mov     dword [app_motion_dy],-5
        sub     r12d,7
        sub     r13d,5
        call    .cold
        cmp     dword [fixture_motion_probes],237*123
        jne     .bad
        cmp     dword [fixture_compared],724
        jne     .bad
        mov     dword [app_motion_dx],5
        mov     dword [app_motion_dy],3
        add     r12d,5
        add     r13d,3
        call    .cold
        cmp     dword [fixture_motion_direct],238*124
        jne     .bad
        cmp     dword [fixture_motion_probes],0
        jne     .bad
        call    app_drag_release
        lea     rsi,[.ok]
        call    com1_puts
        app_leave
        ret
.band:
        mov     rdi,[rbp+window_pixels]
        add     rdi,(160*3821+496)*4
        mov     edx,256
        cld
.fill_band:
        mov     ecx,3072
        rep     stosd
        add     rdi,(3821-3072)*4
        dec     edx
        jnz     .fill_band
        mov     byte [rbp+window_dirty],2
        mov     dword [rbp+window_damage_x],31*16
        mov     dword [rbp+window_damage_y],20*8
        mov     dword [rbp+window_damage_x2],223*16
        mov     dword [rbp+window_damage_y2],52*8
        ret
.wide:
        sub     rsp,40
        call    .warm
        app_enter
        lea     rsi,[.band_text]
        call    com1_puts
        mov     eax,[fixture_compared]
        call    com1_puthex
        app_leave
        add     rsp,40
        ret
.band_text db 13,10,'MOTION-BAND ',0
.cold:
        xor     r15d,r15d
.warm:
        sub     rsp,40
        mov     dword [fixture_compared],0
        mov     dword [fixture_motion_direct],0
        mov     dword [fixture_motion_probes],0
        mov     dword [video_tile_helpers],0
        call    app_motion_begin
        imul    eax,r15d,16*8*4
        cmp     eax,[app_motion_omitted]
        jne     .bad
        call    .paint
        call    app_motion_end
        mov     eax,239*125
        sub     eax,r15d
        sub     eax,[fixture_motion_direct]
        sub     eax,[fixture_motion_probes]
        cmp     eax,[fixture_compared]
        jne     .bad
        imul    eax,r15d,512
        mov     ecx,3817*997*4
        sub     ecx,eax
        cmp     ecx,VIDEO_HELPER_BYTES
        jb      .limited
        cmp     dword [video_tile_helpers],0
        je      .bad
        jmp     .ok_paint
.limited:
        ; Less than 512 KiB of comparisons remain, so no helper IPIs.
        cmp     dword [video_tile_helpers],0
        jne     .bad
.ok_paint:
        add     rsp,40
        ret
.paint:
        sub     rsp,40
        mov     byte [video_gpu_dirty],0
        mov     r10d,r12d
        mov     r11d,r13d
        mov     r8d,3817
        mov     r9d,997
        call    app_client_surface
        imul    edi,r13d,3840*4
        add     rdi,[video_canvas_ptr]
        lea     rdi,[rdi+r12*4]
        mov     rsi,[rbp+window_pixels]
        mov     edx,997
        cld
.row:
        mov     ecx,3817
        repe    cmpsd
        jne     .bad
        add     rsi,4*4
        add     rdi,23*4
        dec     edx
        jnz     .row
        add     rsp,40
        ret
.bad:
        lea     rsi,[.fail]
        call    com1_puts
        mov     eax,[fixture_compared]
        call    com1_puthex
        mov     eax,[fixture_motion_direct]
        call    com1_puthex
        mov     eax,[fixture_motion_probes]
        call    com1_puthex
        mov     eax,[app_motion_omitted]
        call    com1_puthex
        mov     eax,r15d
        call    com1_puthex
        jmp     $
; dx, dy, retain count and direct-copy count from the host reference
.steps:
        ; GENERATED_PANEL_MOTION
        dd -1
.ok db 'MOTION-4K-OK',13,10,0
.fail db 'MOTION-4K-FAIL ',0
