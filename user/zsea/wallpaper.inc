; zSea win_bcgr.inc and backgrnd.inc: original four choices and 3x3 crop
; origin. Modes above BACKGROUND_STRETCH are composed before publication.
ZSEA_WALL_CROP = BACKGROUND_STRETCH + 1
ZSEA_WALL_FIT  = ZSEA_WALL_CROP + 1

include 'wall-window.inc'

zsea_wall_key:
        cmp     edx,1
        je      .cancel
        cmp     edx,0x1c
        je      .apply
        cmp     edx,0x0f
        je      .tab
        cmp     edx,0x2e                ; C
        je      zsea_wall_color
        cmp     byte [wall_group],0
        jne     .anchor
        movzx   eax,byte [wall_choice]
        cmp     edx,0x148
        jne     .next
        dec     eax
        jmp     .mode
.next:
        cmp     edx,0x150
        jne     .out
        inc     eax
.mode:
        cmp     eax,3
        ja      .out
        mov     [wall_choice],al
.out:
        ret
.tab:
        xor     byte [wall_group],1
        ret
.anchor:
        movzx   eax,byte [wall_anchor]
        mov     ecx,edx
        xor     edx,edx
        mov     esi,3
        div     esi
        cmp     ecx,0x148
        jne     .down
        dec     eax
        jmp     .check
.down:
        cmp     ecx,0x150
        jne     .left
        inc     eax
        jmp     .check
.left:
        cmp     ecx,0x14b
        jne     .right
        dec     edx
        jmp     .check
.right:
        cmp     ecx,0x14d
        jne     .out
        inc     edx
.check:
        cmp     eax,2
        ja      .out
        cmp     edx,2
        ja      .out
        imul    eax,eax,3
        add     eax,edx
        mov     [wall_anchor],al
        ret
.apply:
        mov     r15d,1
        ret
.cancel:
        mov     r15d,2
        ret

; Native ColorDialog also accepts RRGGBB without a shared history page.
zsea_wall_color:
        mov     eax,[wall_color]
        lea     rdx,[wall_hex]
        lea     rdi,[wall_rgb+6]
        mov     byte [rdi],0
        mov     ecx,6
.digit:
        mov     esi,eax
        and     esi,15
        dec     rdi
        mov     sil,[rdx+rsi]
        mov     [rdi],sil
        shr     eax,4
        dec     ecx
        jnz     .digit
        mov     rdx,rdi
        lea     rsi,[wall_dialog]
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,10
        syscall
        test    rax,rax
        js      .out
        mov     rsi,rax
        mov     edi,11                  ; PROC_WAIT_BLOCK
        mov     eax,10
        syscall
        test    eax,eax
        jnz     .out
        sub     edx,0x1000000           ; COLOR_DIALOG_ACCEPTED
        cmp     edx,0xffffff
        ja      .out
        mov     [wall_color],edx
.out:
        ret

; Keep the viewer crop/flip intact. The renderer samples the selected
; source rectangle in view coordinates, even for a rotated image.
zsea_wall_render:
        cmp     dword [wall_mode],ZSEA_WALL_FIT
        je      .inscribe
        movzx   eax,byte [wall_anchor]
        xor     edx,edx
        mov     ecx,3
        div     ecx
        mov     r8d,eax                 ; row
        mov     r9d,edx                 ; column
        imul    eax,[view_width],BACKGROUND_MAX_HEIGHT
        imul    ecx,[view_height],BACKGROUND_MAX_WIDTH
        cmp     eax,ecx
        ja      .wide
        xor     edx,edx
        mov     ecx,BACKGROUND_MAX_WIDTH
        div     ecx
        test    eax,eax
        jnz     .height
        inc     eax
.height:
        mov     [source_height],eax
        mov     edx,[view_height]
        sub     edx,eax
        imul    edx,r8d
        shr     edx,1
        mov     [source_y],edx
        jmp     render_image
.wide:
        mov     eax,ecx
        xor     edx,edx
        mov     ecx,BACKGROUND_MAX_HEIGHT
        div     ecx
        mov     [source_width],eax
        mov     edx,[view_width]
        sub     edx,eax
        imul    edx,r9d
        shr     edx,1
        mov     [source_x],edx
        jmp     render_image
.inscribe:
        mov     rdi,[render_dst]
        push    rdi
        mov     eax,[wall_color]
        mov     ecx,BACKGROUND_MAX_WIDTH*BACKGROUND_MAX_HEIGHT
        rep stosd
        mov     r12d,[view_width]
        mov     r13d,[view_height]
        mov     r8d,BACKGROUND_MAX_WIDTH
        mov     r9d,BACKGROUND_MAX_HEIGHT
        call    fit_image
        mov     [render_width],r12d
        mov     [render_height],r13d
        mov     eax,BACKGROUND_MAX_HEIGHT
        sub     eax,r13d
        shr     eax,1
        imul    eax,BACKGROUND_MAX_WIDTH
        mov     ecx,BACKGROUND_MAX_WIDTH
        sub     ecx,r12d
        shr     ecx,1
        add     eax,ecx
        shl     eax,2
        add     [render_dst],rax
        call    render_image
        pop     qword [render_dst]
        mov     dword [render_width],BACKGROUND_MAX_WIDTH
        mov     dword [render_height],BACKGROUND_MAX_HEIGHT
        ret

wall_modes db BACKGROUND_TILE,BACKGROUND_STRETCH,ZSEA_WALL_CROP,ZSEA_WALL_FIT
wall_labels dq wall_tile_text,wall_stretch_text,wall_crop_text,wall_fit_text
wall_tile_text db 'Tiled',0
wall_stretch_text db 'Stretch',0
wall_crop_text db 'Stretch + Crop',0
wall_fit_text db 'Stretch + Inscribe',0
wall_caption db 'Set wallpaper'
.end db 0
wall_title db 'Set as background:',0
wall_corner db 'Position:',0
wall_cancel db 'Cancel',0
wall_fill db 'Color',0
wall_window_error db 'Could not open the wallpaper window.',0
wall_dialog db '/SYS/COLRDIAL',0
wall_hex db '0123456789ABCDEF'
