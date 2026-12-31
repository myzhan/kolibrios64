;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; Desktop shell: the mouse cursor.
;;
;; The move protocol is frozen: restore the saved background at the
;; OLD position (video_blit_rect of the save buffer), then save the
;; background under the NEW position (video_readback_rect, the only
;; sanctioned framebuffer read path of the kernel), composite the
;; sprite over the saved pixels (transparent bytes keep the background)
;; and draw the result (video_blit_rect of the draw buffer). All of it
;; runs in the main loop with IF = 0; the IRQ handlers only accumulate
;; coordinates, they never draw.
;;
;; The default sprite is the visible part of the original 32-bit arrow.cur,
;; including its palette and transparency mask.
;;

; ------------------------------------------------------------------
; save + composite + draw the sprite at one position
; in
; rcx = x, rdx = y (hotspot in bounds, both blits clip at the edges)
; out
; eax = DESKTOP_OK or the video status of the save/draw
; ------------------------------------------------------------------

if defined K64_RUNTIME
; Standard arrow only. ECX/EDX = hotspot. Bit 0 reflects X, bit 1
; reflects Y. Use the same bounds for software and the Gen9 plane.
desktop_cursor_edges:
        xor     eax,eax
        lea     r8d,[rcx+DESKTOP_SPRITE_W]
        cmp     r8d,[video_logical_width]
        seta    al
        lea     r8d,[rdx+DESKTOP_SPRITE_H]
        cmp     r8d,[video_pointer_height]
        jbe     .done
        or      al,2
.done:
        ret
end if

desktop_cursor_place:
        desktop_enter
        cld
        mov     r12, rcx
        mov     r13, rdx
if defined K64_RUNTIME
        lea     rsi,[desktop_cursor_sprite]
        ; Keep input coordinates unchanged. Only move the origin of
        ; the saved rectangle and reflect the sprite around its tip.
        call    desktop_cursor_edges
        test    al,1
        jz      .y
        sub     r12d,DESKTOP_SPRITE_W-1
.y:
        test    al,2
        jz      .save
        sub     r13d,DESKTOP_SPRITE_H-1
.save:
        imul    eax,DESKTOP_SPRITE_BYTES
        add     rsi,rax
        mov     [app_cursor_saved_x],r12d
        mov     [app_cursor_saved_y],r13d
end if
        ; save the background under the sprite, packed 12 dword rows
        lea     rcx, [desktop_cursor_save]
        mov     rdx, r12
        mov     r8, r13
        mov     r9d, DESKTOP_SPRITE_W
        mov     dword [rsp+32], DESKTOP_SPRITE_H
        call    video_readback_rect
        test    eax, eax
        jnz     .out
        call    desktop_cursor_composite
        ; draw the composited sprite over the saved background
        lea     rcx, [desktop_cursor_draw]
        mov     rdx, r12
        mov     r8, r13
        mov     r9d, DESKTOP_SPRITE_W
        mov     dword [rsp+32], DESKTOP_SPRITE_H
        call    video_blit_rect
.out:
        desktop_leave
        ret

; ------------------------------------------------------------------
; composite the sprite over the save buffer into the draw buffer:
; a transparent code keeps the saved pixel, other codes select a CUR color
; in
; RSI = oriented sprite. Read the background from desktop_cursor_save.
; out
; eax = DESKTOP_OK; desktop_cursor_draw holds the packed BGRX result
; ------------------------------------------------------------------

desktop_cursor_composite:
        desktop_enter
        cld
if ~ defined K64_RUNTIME
        lea     rsi, [desktop_cursor_sprite]
end if
        lea     rdi, [desktop_cursor_save]
        lea     rdx, [desktop_cursor_draw]
        lea     r8, [desktop_cursor_palette]
        mov     ecx, DESKTOP_SPRITE_BYTES
.loop:
        movzx   eax, byte [rsi]
        test    eax, eax
        jz      .keep
        mov     eax, [r8+rax*4-4]
        mov     [rdx], eax
        jmp     .next
.keep:
        mov     eax, [rdi]
        mov     [rdx], eax
.next:
        inc     rsi
        add     rdi, 4
        add     rdx, 4
        dec     ecx
        jnz     .loop
        xor     eax, eax
        desktop_leave
        ret

; ------------------------------------------------------------------
; synchronise the cursor with the accumulated input coordinates
; in
; nothing; reads input_mouse_x / input_mouse_y (already clamped to
; 1024x768 by the mouse handler)
; out
; eax = DESKTOP_OK
; the hotspot clamp keeps the sprite bottom right corner on screen;
; the public evidence counters mirror the clamped position every pass
; ------------------------------------------------------------------

desktop_cursor_sync:
if defined K64_RUNTIME
        jmp     app_window_sync_pointer
else
        desktop_enter
        cld
        mov     r12, [input_mouse_x]
        mov     r13, [input_mouse_y]
        cmp     r12, DESKTOP_CURSOR_XMAX
        jbe     .x_ok
        mov     r12, DESKTOP_CURSOR_XMAX
.x_ok:
        cmp     r13, DESKTOP_CURSOR_YMAX
        jbe     .y_ok
        mov     r13, DESKTOP_CURSOR_YMAX
.y_ok:
        mov     [desktop_test_cursor_x], r12
        mov     [desktop_test_cursor_y], r13
        cmp     r12, [desktop_cursor_x]
        jne     .move
        cmp     r13, [desktop_cursor_y]
        je      .out
.move:
        ; restore the background under the OLD position first
        lea     rcx, [desktop_cursor_save]
        mov     rdx, [desktop_cursor_x]
        mov     r8, [desktop_cursor_y]
        mov     r9d, DESKTOP_SPRITE_W
        mov     dword [rsp+32], DESKTOP_SPRITE_H
        call    video_blit_rect
        ; then save + composite + draw at the new position
        mov     rcx, r12
        mov     rdx, r13
        call    desktop_cursor_place
        mov     [desktop_cursor_x], r12
        mov     [desktop_cursor_y], r13
.out:
        xor     eax, eax
        desktop_leave
        ret
end if


; The original 32-bit kernel embeds video/arrow.cur as def_arrow. Convert
; its bottom-up DIB at assembly time to the desktop's padded sprite.
virtual at 0
        file 'assets/arrow.cur'
        load cursor_kind:word from 2
        load cursor_count:word from 4
        load cursor_hotspot:dword from 10
        load cursor_dib:dword from 18
        load cursor_header:dword from cursor_dib
        load cursor_width:dword from cursor_dib+4
        load cursor_height:dword from cursor_dib+8
        load cursor_depth:word from cursor_dib+14
        load cursor_compression:dword from cursor_dib+16

        if cursor_kind <> 2 | cursor_count <> 1 | cursor_hotspot <> 0
                err 'unexpected classic arrow resource or hotspot'
        end if
        if cursor_header <> 40 | cursor_width <> 32 | cursor_height <> 64 | cursor_depth <> 4 | cursor_compression <> 0
                err 'unexpected classic arrow bitmap format'
        end if

        cursor_palette_offset = cursor_dib + cursor_header
        cursor_xor_offset = cursor_palette_offset + 16*4
        cursor_and_offset = cursor_xor_offset + 32*16

        repeat 16, index:0
                load cursor_color_#index:dword from cursor_palette_offset+index*4
        end repeat

        repeat 32, y:0
                repeat 32, x:0
                        load cursor_mask:byte from cursor_and_offset+(31-y)*4+(x shr 3)
                        load cursor_nibbles:byte from cursor_xor_offset+(31-y)*16+(x shr 1)
                        cursor_pixel = (cursor_nibbles shr ((1-(x and 1))*4)) and 15
                        if cursor_mask and (0x80 shr (x and 7))
                                if cursor_pixel <> 0
                                        err 'classic arrow uses an unsupported background XOR pixel'
                                end if
                                cursor_index_#y#_#x = 0
                        else
                                if x >= DESKTOP_SPRITE_W | y >= DESKTOP_SPRITE_H
                                        err 'classic arrow does not fit the desktop sprite'
                                end if
                                cursor_index_#y#_#x = cursor_pixel + 1
                        end if
                end repeat
        end repeat
end virtual

desktop_cursor_sprite:
        repeat DESKTOP_SPRITE_H, y:0
                repeat DESKTOP_SPRITE_W, x:0
                        db cursor_index_#y#_#x
                end repeat
        end repeat
desktop_cursor_sprite_end:

if defined K64_RUNTIME
        ; Expand the original indexed arrow once at assembly time.
        repeat 3, flags:1
                repeat DESKTOP_SPRITE_H, y:0
                        repeat DESKTOP_SPRITE_W, x:0
                                sx = x
                                sy = y
                                if flags and 1
                                        sx = DESKTOP_SPRITE_W-1-x
                                end if
                                if flags and 2
                                        sy = DESKTOP_SPRITE_H-1-y
                                end if
                                load cursor_sample:byte from desktop_cursor_sprite + sy*DESKTOP_SPRITE_W + sx
                                db cursor_sample
                        end repeat
                end repeat
        end repeat
end if

if desktop_cursor_sprite_end - desktop_cursor_sprite <> DESKTOP_SPRITE_BYTES
        err 'the classic cursor sprite has the wrong size'
end if

desktop_cursor_palette:
        repeat 16, index:0
                dd cursor_color_#index and 0x00ffffff
        end repeat
