; For a stable, opaque client C at old origin O, the destination of
; C(x,y) after moving by (dx,dy) contains C(x+dx,y+dy) inside the
; overlap. Whether these two tiles are equal is independent of O.
; Remember only proven equalities, never hashes or background pixels.
; Each map has one bit per 16x8 tile. Round rows to dwords so workers
; own disjoint words even for narrow clients and clipped last stripes.
APP_MOTION_SLOTS = 4
assert APP_TILE_W = 16
assert APP_TILE_H = 8
assert DISPLAY_MAX_WIDTH < 32768
assert DISPLAY_MAX_HEIGHT < 32768

; Append the maps to the circular snapshot, without reducing the maximum
; supported grab size. A failed optional grow leaves the snapshot usable.
app_motion_reserve:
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
        jne     .done
        cmp     qword [app_motion_maps],0
        je      .done
        mov     eax,[app_motion_dx]
        mov     edx,[app_motion_dy]
        mov     r8d,edx
        shl     r8d,16
        mov     r8w,ax
        xor     ecx,ecx
.find:
        cmp     ecx,[app_motion_count]
        jae     .learn
        cmp     r8d,[app_motion_keys+rcx*4]
        je      .hit
        inc     ecx
        jmp     .find
.hit:
        mov     eax,[app_motion_credit+rcx*4]
        mov     [app_motion_omitted],eax
        imul    ecx,[app_motion_bytes]
        add     rcx,[app_motion_maps]
        mov     [app_motion_lookup],rcx
.done:
        ret
.learn:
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
        cmp     ecx,APP_MOTION_SLOTS
        jb      .append
        mov     ecx,[app_motion_next]
        inc     dword [app_motion_next]
        and     dword [app_motion_next],APP_MOTION_SLOTS-1
        jmp     .slot
.append:
        inc     dword [app_motion_count]
.slot:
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
        ; On a new translation, seed only the bits proven by that table.
        cmp     dword [app_motion_count],1
        je      app_motion_classify
        cmp     qword [app_motion_colors],0
        jne     app_motion_seed
        ret

; The synchronous tile dispatch has joined every worker. Other windows,
; held grabs and partial client updates must never use this job's map.
app_motion_end:
        mov     qword [app_motion_capture],0
        mov     byte [app_motion_active],0
        mov     qword [app_motion_record],0
        mov     qword [app_motion_lookup],0
        mov     dword [app_motion_omitted],0
        ret

; For variable-speed motion, classify full tiles by their *exact* flat
; color on the first comparison. This marker is always treated as unknown,
; even when a client uses the marker itself as a pixel. Partial tiles and
; comparisons that short-circuit on a difference stay unclassified.
APP_MOTION_UNKNOWN = 0753BC17h
app_motion_classify:
        app_enter
        mov     qword [app_motion_colors],0
        mov     eax,[app_drag_w]
        shr     eax,4
        shl     eax,2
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
        shr     ecx,2
        mov     eax,APP_MOTION_UNKNOWN
        cld
        rep     stosd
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
        mov     rsi,[app_motion_colors]
        mov     rdi,[app_motion_record]
        mov     r12d,[app_motion_stride]
        mov     r13d,[app_motion_pitch]
        xor     ebp,ebp                  ; bytes already proven equal
        mov     eax,[app_motion_dx]
        lea     edx,[rax+15]
        sar     eax,4                    ; left neighbor column offset
        sar     edx,4                    ; right neighbor column offset
        mov     r11d,r12d
        shr     r11d,2                   ; full columns, exclusive end
        test    edx,edx
        jle     @f
        sub     r11d,edx
@@:
        sub     edx,eax
        shl     edx,2
        mov     r8d,edx                  ; horizontal neighbor step
        movsxd  rax,eax
        lea     rbx,[rsi+rax*4]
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
.row:
        mov     ecx,r10d
.tile:
        mov     eax,[rsi+rcx*4]
        cmp     eax,APP_MOTION_UNKNOWN
        je      .next
        cmp     eax,[rbx+rcx*4]
        jne     .next
        cmp     eax,[rdx+rcx*4]
        jne     .next
        cmp     eax,[r9+rcx*4]
        jne     .next
        cmp     eax,[r8+rcx*4]
        jne     .next
        bts     dword [rdi],ecx
        add     ebp,APP_TILE_W*APP_TILE_H*4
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
        test    ebp,ebp
        jz      .out
        mov     rax,[app_motion_record]
        mov     [app_motion_lookup],rax
        mov     [app_motion_omitted],ebp
.out:
        app_leave
        ret
