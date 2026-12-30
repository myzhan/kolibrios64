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
        ret

; The synchronous tile dispatch has joined every worker. Other windows,
; held grabs and partial client updates must never use this job's map.
app_motion_end:
        mov     byte [app_motion_active],0
        mov     qword [app_motion_record],0
        mov     qword [app_motion_lookup],0
        mov     dword [app_motion_omitted],0
        ret
