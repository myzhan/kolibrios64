; For a stable, opaque client C at old origin O, the destination of
; C(x,y) after moving by (dx,dy) contains C(x+dx,y+dy) inside the
; overlap. Whether these two tiles are equal is independent of O.
; Two bit planes identify tiles to retain and tiles to copy. Unknown
; tiles still require comparison. Round rows to dwords so workers
; own disjoint words even for narrow clients and clipped last stripes.
APP_MOTION_SLOTS = 4
assert APP_TILE_W = 16
assert APP_TILE_H = 8
assert DISPLAY_MAX_WIDTH < 32768
assert DISPLAY_MAX_HEIGHT < 32768

; Append the maps to the circular snapshot, without reducing the maximum
; supported grab size. A failed optional grow leaves the snapshot usable.
app_motion_reserve:
        mov     dword [app_motion_reseed],0
        mov     byte [app_motion_repair],0
        mov     qword [app_motion_colors],0
        mov     qword [app_motion_maps],0
        mov     dword [app_motion_count],0
        mov     eax,[app_drag_w]
        cmp     eax,64
        jb      .done
        mov     ecx,[app_drag_h]
        sub     ecx,APP_WINDOW_TITLE_H
        cmp     ecx,APP_TILE_H
        jb      .done
        mov     edx,eax
        imul    edx,[app_drag_h]
        shl     edx,2
        add     eax,511
        shr     eax,9
        shl     eax,2
        mov     [app_motion_pitch],eax
        add     ecx,7
        shr     ecx,3
        imul    eax,ecx
        mov     [app_motion_plane],eax
        add     eax,eax
        mov     [app_motion_bytes],eax
        mov     r9,APP_DRAG_VA
        add     r9,rdx
        imul    eax,APP_MOTION_SLOTS
        add     edx,eax
        cmp     edx,APP_DRAG_BYTES
        ja      .done
        cmp     edx,[app_drag_mapped]
        jbe     .ready
        sub     rsp,40
        mov     [rsp+32],r9
        mov     rcx,APP_DRAG_VA
        lea     r8,[app_drag_mapped]
        call    mm_resize_mapping
        mov     r9,[rsp+32]
        add     rsp,40
        test    eax,eax
        jnz     .done
.ready:
        mov     [app_motion_maps],r9
.done:
        ret

; BSP only, immediately around the moving owner's full client paint,
; after lower clients have completed and before painting any overlay.
; app_drag_scroll recorded the displacement between composed positions.
app_motion_begin:
        mov     byte [app_motion_active],1
        cmp     byte [rbp+window_dirty],0
        je      .clean
        mov     rax,rbp
        sub     rsp,40
        call    app_motion_invalidate
        add     rsp,40
        cmp     dword [app_motion_count],0
        je      .done
.clean:
        cmp     qword [app_motion_maps],0
        je      .done
        mov     eax,[app_motion_dx]
        mov     edx,[app_motion_dy]
        mov     r8d,edx
        shl     r8d,16
        mov     r8w,ax
        ; Both the source and the old client must cover the *whole*
        ; tile. Never learn the title, newly covered edges or tail tiles.
        neg     eax
        neg     edx
        xor     r9d,r9d
        mov     r10d,[app_drag_w]
        sub     r10d,APP_TILE_W
        mov     r11d,[app_drag_h]
        sub     r11d,APP_WINDOW_TITLE_H+APP_TILE_H
        test    eax,eax
        jns     .x
        add     r10d,eax
        mov     eax,r9d
.x:
        cmp     eax,r10d
        jg      .done
        test    edx,edx
        jns     .y
        add     r11d,edx
        mov     edx,r9d
.y:
        cmp     edx,r11d
        jg      .done
        mov     [app_motion_left],eax
        mov     [app_motion_right],r10d
        mov     [app_motion_top],edx
        mov     [app_motion_bottom],r11d
        ; A local update invalidates its source descriptions across
        ; all keys. Rebuild them in the next full paint, even on a hit.
        ; Only publish the capture pointer inside this synchronous job.
        cmp     byte [app_motion_repair],0
        je      @f
        mov     byte [app_motion_repair],0
        mov     rax,[app_motion_colors]
        mov     [app_motion_capture],rax
@@:
        xor     ecx,ecx
.find:
        cmp     ecx,[app_motion_count]
        jae     .learn
        cmp     r8d,[app_motion_keys+rcx*4]
        je      .hit
        inc     ecx
        jmp     .find
.hit:
        mov     [app_motion_slot],ecx
        mov     eax,[app_motion_credit+rcx*4]
        mov     [app_motion_omitted],eax
        imul    ecx,[app_motion_bytes]
        add     rcx,[app_motion_maps]
        mov     [app_motion_lookup],rcx
        ; Repair invalidated tiles as they are compared. Bounds have
        ; to be recomputed even on a hit after a direction change.
        mov     [app_motion_record],rcx
        ; A large edit leaves holes in every translation. The first
        ; paint repairs the color table, so other directions can use
        ; those new descriptions before reading any pixel data.
        ; During a live edit this paint still compares against the OLD
        ; destination. Defer this slot's reseed until the next clean move.
        cmp     byte [rbp+window_dirty],0
        jne     .done
        mov     ecx,[app_motion_slot]
        btr     [app_motion_reseed],ecx
        jnc     .done
        cmp     qword [app_motion_capture],0
        jne     .done
        cmp     qword [app_motion_colors],0
        jne     app_motion_seed
.done:
        ret
.learn:
        cmp     ecx,APP_MOTION_SLOTS
        jb      .append
        mov     ecx,[app_motion_next]
        inc     dword [app_motion_next]
        and     dword [app_motion_next],APP_MOTION_SLOTS-1
        jmp     .slot
.append:
        inc     dword [app_motion_count]
.slot:
        cmp     byte [rbp+window_dirty],0
        jne     @f
        btr     [app_motion_reseed],ecx
@@:
        mov     [app_motion_slot],ecx
        mov     dword [app_motion_credit+rcx*4],0
        mov     [app_motion_keys+rcx*4],r8d
        imul    ecx,[app_motion_bytes]
        add     rcx,[app_motion_maps]
        mov     [app_motion_record],rcx
        push    rdi
        mov     rdi,rcx
        mov     ecx,[app_motion_bytes]
        shr     ecx,2
        xor     eax,eax
        cld
        rep     stosd
        pop     rdi
        ; First comparison of a stable client builds the color table.
        ; Seed both retain and direct-copy decisions on new translations.
        cmp     dword [app_motion_count],1
        je      app_motion_classify
        cmp     qword [app_motion_colors],0
        jne     app_motion_seed
        ret

; The synchronous tile dispatch has joined every worker. Other windows,
; held grabs and partial client updates must never use this job's map.
app_motion_end:
        ; Only a partial update successfully admitted by app_motion_begin
        ; can publish a recording map while dirty. A reset or a missed
        ; capture leaves consumption to the ordinary window cleanup.
        cmp     byte [rbp+window_dirty],2
        jb      .finish
        cmp     qword [app_motion_record],0
        je      .finish
        app_enter
        mov     r13d,[app_motion_slot]
        mov     rdi,[app_motion_record]
        movzx   r14d,byte [rbp+window_dirty]
        dec     r14d
        lea     rsi,[rbp+window_damage_x]
        ; The source descriptions now describe the new client. Only the
        ; active map has gained transient decisions, and only where the old
        ; destination overlaps D. Other maps were masked before dispatch.
.moved:
        mov     eax,[app_motion_dx]
        mov     edx,[app_motion_dy]
        call    app_motion_invalidate.erase
        add     rsi,16
        dec     r14d
        jnz     .moved
        mov     byte [rbp+window_dirty],0
        app_leave
.finish:
        mov     qword [app_motion_capture],0
        mov     qword [app_motion_probe],0
        mov     byte [app_motion_active],0
        mov     qword [app_motion_record],0
        mov     qword [app_motion_lookup],0
        mov     dword [app_motion_omitted],0
        ret

; A complete tile has a 64-bit description: its first pixel in bits
; 0..31 and bit 32 set iff the tile contains a second color. No pixel
; value is reserved. Invalidated and uncaptured tiles use all ones.
APP_MOTION_UNKNOWN = -1
app_motion_classify:
        app_enter
        mov     qword [app_motion_capture],0
        mov     qword [app_motion_colors],0
        mov     eax,[app_drag_w]
        shr     eax,4
        shl     eax,3
        mov     [app_motion_stride],eax
        mov     ebx,[app_drag_h]
        sub     ebx,APP_WINDOW_TITLE_H
        shr     ebx,3
        imul    ebx,eax
        mov     edi,[app_motion_bytes]
        imul    edi,APP_MOTION_SLOTS
        add     rdi,[app_motion_maps]
        mov     rcx,APP_DRAG_VA
        lea     rdx,[rdi+rbx]
        sub     rdx,rcx
        cmp     rdx,APP_DRAG_BYTES
        ja      .out
        cmp     edx,[app_drag_mapped]
        jbe     .clear
        lea     r8,[app_drag_mapped]
        call    mm_resize_mapping
        test    eax,eax
        jnz     .out
.clear:
        mov     [app_motion_colors],rdi
        mov     [app_motion_capture],rdi
        mov     ecx,ebx
        shr     ecx,3
        mov     rax,APP_MOTION_UNKNOWN
        cld
        rep     stosq
.out:
        app_leave
        ret

; For each complete tile T, T+(dx,dy) intersects at most four tiles of
; the old client. If T and *all* of them have the same known flat color,
; the destination is correct before this paint. Use floor and ceil for
; signed deltas. Aligned translations have coincident neighbor addresses.
; Only scan the metadata, before deciding how many workers are needed.
app_motion_seed:
        app_enter
        ; Mixed tiles on an unaligned move have no exact counterpart
        ; in the table. Let each worker test a single translated source
        ; pixel before accessing the old canvas. A live write makes the
        ; old destination unreliable, even outside the edited source.
        cmp     byte [rbp+window_dirty],0
        jne     .metadata
        cmp     qword [app_motion_capture],0
        jne     .metadata
        mov     eax,[app_motion_dx]
        mov     edx,[app_motion_dy]
        test    eax,APP_TILE_W-1
        jnz     .probe
        test    edx,APP_TILE_H-1
        jz      .metadata
.probe:
        imul    edx,[rbp+window_width]
        add     eax,edx
        cdqe
        shl     rax,2
        mov     [app_motion_probe],rax
.metadata:
        mov     rsi,[app_motion_colors]
        mov     rdi,[app_motion_record]
        mov     r12d,[app_motion_stride]
        mov     r13d,[app_motion_pitch]
        mov     ebp,[app_motion_omitted] ; zero on a new translation
        mov     eax,[app_motion_dx]
        lea     edx,[rax+15]
        sar     eax,4                    ; left neighbor column offset
        sar     edx,4                    ; right neighbor column offset
        mov     r11d,r12d
        shr     r11d,3                   ; full columns, exclusive end
        test    edx,edx
        jle     @f
        sub     r11d,edx
@@:
        sub     edx,eax
        shl     edx,3
        mov     r8d,edx                  ; horizontal neighbor step
        movsxd  rax,eax
        lea     rbx,[rsi+rax*8]
        neg     eax
        xor     r10d,r10d
        test    eax,eax
        cmovg   r10d,eax
        cmp     r10d,r11d
        jge     .out
        mov     eax,[app_motion_dy]
        lea     edx,[rax+7]
        sar     eax,3
        sar     edx,3
        mov     r14d,[app_drag_h]
        sub     r14d,APP_WINDOW_TITLE_H
        shr     r14d,3
        test    edx,edx
        jle     @f
        sub     r14d,edx
@@:
        sub     edx,eax
        imul    edx,r12d
        lea     r9,[rbx+rdx]             ; second neighbor row
        test    eax,eax
        jns     .down
        ; Negative dy skips initial candidate bands, not old bands.
        neg     eax
        sub     r14d,eax
        mov     edx,eax
        imul    edx,r13d
        add     rdi,rdx
        imul    eax,r12d
        add     rsi,rax
        jmp     .bounds
.down:
        imul    eax,r12d
        add     rbx,rax
        add     r9,rax
.bounds:
        test    r14d,r14d
        jle     .out
        lea     rdx,[rbx+r8]
        add     r8,r9
        xor     r15d,r15d                ; direct copies, no skip credit
.row:
        mov     ecx,r10d
.tile:
        mov     rax,[rsi+rcx*8]
        cmp     rax,APP_MOTION_UNKNOWN
        je      .next
        cmp     rbx,r8
        jne     .split
        ; One complete old tile. Different first pixels, or just one
        ; mixed tile, prove inequality. Matching mixed samples do not
        ; prove equality, even when the first pixels coincide.
        cmp     qword [rbx+rcx*8],APP_MOTION_UNKNOWN
        je      .next
        cmp     rax,[rbx+rcx*8]
        jne     .copy
        bt      rax,32
        jc      .next
        jmp     .keep
.split:
        ; A nonempty part of every neighbor is visible. For a flat
        ; source, any different known flat neighbor proves a change.
        ; A mixed/unknown neighbor alone cannot prove either result.
        bt      rax,32
        jc      .next
        cmp     rax,[rbx+rcx*8]
        jne     .different
        cmp     rax,[rdx+rcx*8]
        jne     .different
        cmp     rax,[r9+rcx*8]
        jne     .different
        cmp     rax,[r8+rcx*8]
        jne     .different
.keep:
        bts     dword [rdi],ecx
        jc      .next                    ; surviving credit already counted
        add     ebp,APP_TILE_W*APP_TILE_H*4
        jmp     .next
.different:
        iterate neighbor,rbx,rdx,r9,r8
                cmp     dword [neighbor+rcx*8+4],0
                jne     @f
                cmp     eax,[neighbor+rcx*8]
                jne     .copy
            @@:
        end iterate
        jmp     .next
.copy:
        mov     eax,[app_motion_plane]
        bts     dword [rdi+rax],ecx
        inc     r15d
.next:
        inc     ecx
        cmp     ecx,r11d
        jb      .tile
        add     rsi,r12
        add     rbx,r12
        add     rdx,r12
        add     r9,r12
        add     r8,r12
        add     rdi,r13
        dec     r14d
        jnz     .row
        or      r15d,ebp
        jz      .out
        mov     rax,[app_motion_record]
        mov     [app_motion_lookup],rax
        mov     [app_motion_omitted],ebp
.out:
        app_leave
        ret

; RAX = grabbed client, preserved. A proof for (x,y) depends on both
; C(x,y) and C(x+dx,y+dy). Invalidate damage D and D-(dx,dy) for each
; learned displacement. Only D affects the source descriptions.
; app_motion_end handles the translated footprint after a dirty move.
app_motion_invalidate:
        cmp     dword [app_motion_count],0
        je      .done
        app_enter
        mov     rbp,rax
        movzx   r14d,byte [rbp+window_dirty]
        dec     r14d
        jle     .reset
        lea     rsi,[rbp+window_damage_x]
        ; Bound the work by the client size. A scrolling pane in a
        ; large window can cover thousands of tiles but still leave
        ; most of the learned translations useful.
        mov     eax,[app_drag_h]
        sub     eax,APP_WINDOW_TITLE_H
        shr     eax,3
        mov     ebx,[app_drag_w]
        shr     ebx,4
        imul    eax,ebx
        shr     eax,1
        mov     ebx,1024
        cmp     eax,ebx
        cmova   ebx,eax
        mov     [rsp+32],ebx
.rect:
        mov     eax,[rsi+8]
        sub     eax,[rsi]
        add     eax,2*APP_TILE_W-2
        shr     eax,4
        mov     edx,[rsi+12]
        sub     edx,[rsi+4]
        add     edx,2*APP_TILE_H-2
        shr     edx,3
        imul    eax,edx
        sub     ebx,eax
        jb      .reset
        mov     rdi,[app_motion_colors]
        test    rdi,rdi
        jz      .keys
        mov     r13d,-1
        xor     eax,eax
        xor     edx,edx
        call    .erase
.keys:
        mov     rdi,[app_motion_maps]
        xor     r13d,r13d
.key:
        xor     eax,eax
        xor     edx,edx
        call    .erase
        movsx   eax,word [app_motion_keys+r13*4]
        movsx   edx,word [app_motion_keys+r13*4+2]
        call    .erase
        mov     eax,[app_motion_bytes]
        add     rdi,rax
        inc     r13d
        cmp     r13d,[app_motion_count]
        jb      .key
        add     rsi,16
        dec     r14d
        jnz     .rect
        sub     [rsp+32],ebx
        cmp     dword [rsp+32],1024
        jbe     .out
        mov     dword [app_motion_reseed],(1 shl APP_MOTION_SLOTS)-1
        jmp     .out
.reset:
        mov     dword [app_motion_reseed],0
        mov     dword [app_motion_count],0
.out:
        mov     rax,rbp
        app_leave
.done:
        ret

; Translate half-open pixel bounds before rounding out to whole tiles.
; Clip to complete tiles only. A tail pixel can still affect a full
; translated tile even though the tail itself is never cached.
.erase:
        mov     r10d,[rsi]
        mov     r11d,[rsi+4]
        mov     r8d,[rsi+8]
        mov     r9d,[rsi+12]
        sub     r10d,eax
        sub     r11d,edx
        sub     r8d,eax
        sub     r9d,edx
        xor     eax,eax
        test    r10d,r10d
        cmovs   r10d,eax
        test    r11d,r11d
        cmovs   r11d,eax
        shr     r10d,4
        shr     r11d,3
        add     r8d,APP_TILE_W-1
        add     r9d,APP_TILE_H-1
        sar     r8d,4
        sar     r9d,3
        mov     eax,[app_drag_w]
        shr     eax,4
        cmp     r8d,eax
        cmovg   r8d,eax
        mov     eax,[app_drag_h]
        sub     eax,APP_WINDOW_TITLE_H
        shr     eax,3
        cmp     r9d,eax
        cmovg   r9d,eax
        cmp     r10d,r8d
        jge     .return
        cmp     r11d,r9d
        jge     .return
        test    r13d,r13d
        js      .colors
        ; These maps have dword-aligned rows, even on a 64-bit host.
        ; Round the exclusive end down *after* subtracting one. Build
        ; a keep mask at either edge and combine them for a single word.
        push    rbx
        push    rsi
        mov     r15d,[app_motion_pitch]
        sub     r9d,r11d
        imul    r11d,r15d
        lea     rdx,[rdi+r11]
        mov     ecx,r10d
        shr     r10d,5
        lea     rdx,[rdx+r10*4]
        dec     r8d
        mov     r11d,r8d
        shr     r11d,5
        sub     r11d,r10d               ; last word relative to first
        mov     r10d,1
        shl     r10d,cl
        dec     r10d                    ; keep low bits before left
        mov     ecx,r8d
        not     ecx
        mov     r8d,-1
        shr     r8d,cl
        not     r8d                     ; keep high bits past right
        mov     eax,[app_motion_plane]
        xor     r12d,r12d               ; retained tiles removed
.mask_row:
        xor     esi,esi
        mov     ebx,r10d
.mask_word:
        cmp     esi,r11d
        jne     @f
        or      ebx,r8d
@@:
        lea     rcx,[rdx+rsi*4]
        and     [rcx+rax],ebx           ; copy bits carry no credit
        mov     ecx,[rcx]
        and     [rdx+rsi*4],ebx
        not     ebx
        and     ecx,ebx                 ; count only newly removed bits
        popcnt  ecx,ecx
        add     r12d,ecx
        xor     ebx,ebx
        inc     esi
        cmp     esi,r11d
        jbe     .mask_word
        add     rdx,r15
        dec     r9d
        jnz     .mask_row
        imul    r12d,APP_TILE_W*APP_TILE_H*4
        sub     [app_motion_credit+r13*4],r12d
        pop     rsi
        pop     rbx
.return:
        ret
.colors:
        mov     byte [app_motion_repair],1
        mov     eax,r11d
        imul    eax,[app_motion_stride]
        add     rdi,rax
        lea     rdi,[rdi+r10*8]
        mov     r15d,[app_motion_stride]
        sub     r8d,r10d
        lea     edx,[r8*8]
        sub     r15d,edx
        mov     rax,APP_MOTION_UNKNOWN
        cld
.color_row:
        mov     ecx,r8d
        rep     stosq
        add     rdi,r15
        inc     r11d
        cmp     r11d,r9d
        jb      .color_row
        ret
