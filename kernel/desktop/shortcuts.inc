; R12 points at the record. Draw and hit testing share the same grid.
; Keep ECX/EDX intact for the pointer coordinates. CF means offscreen.
desktop_icon_position_grid:
        xor     r8d,r8d
        xor     r9d,r9d
        jmp     desktop_icon_position.place
desktop_icon_position:
        movsx   r8d,byte [r12+ICON_DX]
        movsx   r9d,byte [r12+ICON_DY]
.place:
        imul    r10d,[r12+ICON_X],CLASSIC_CELL
        test    r10d,r10d
        jns     .left
        add     r10d,[video_logical_width]
.left:
        add     r10d,r8d
        mov     eax,[video_logical_width]
        sub     eax,CLASSIC_CELL
        jc      .outside
        cmp     r10d,eax
        ja      .outside
        mov     r11d,[r12+ICON_Y]
        imul    r11d,[classic_shortcut_step]
        test    r11d,r11d
        js      .bottom
        add     r11d,[desktop_work_top]
        jmp     .check
.bottom:
        add     r11d,[desktop_work_bottom]
.check:
        add     r11d,r9d
        cmp     r11d,[desktop_work_top]
        jl      .outside
        mov     eax,[desktop_work_bottom]
        sub     eax,[classic_shortcut_step]
        cmp     eax,r11d
        ret
.outside:
        stc
        ret

desktop_icons_draw:
        desktop_enter
        mov     ebx,[desktop_icons+ICONS_COUNT]
        lea     r12,[desktop_icons+ICONS_ITEMS]
        test    ebx,ebx
        jz      .out
.next:
        call    desktop_icon_position
        jc      .skip
        cmp     r12,[icon_capture]
        jne     .placed
        cmp     byte [icon_drop_valid],0
        je      .placed
        mov     r10d,[icon_drop_x]
        mov     r11d,[icon_drop_y]
.placed:
        mov     r13d,r10d
        mov     r14d,r11d
        mov     eax,[classic_shortcut_step]
        cmp     eax,32
        jb      .skip
        sub     eax,32
        cmp     eax,10
        jbe     .tile
        mov     eax,10
.tile:
        lea     edx,[r14+rax]
        imul    edx,[video_canvas_stride]
        mov     rdi,[video_canvas_ptr]
        add     rdi,rdx
        lea     rdi,[rdi+r13*4+18*4]
        mov     eax,[r12+ICON_IMAGE]
        shl     eax,12
        lea     rsi,[desktop_dock_icons+rax]
        mov     ebp,32
.row:
        xor     r15d,r15d
.pixel:
        mov     edx,[rsi+r15]
        mov     ecx,edx
        shr     ecx,24
        jz      .transparent
        inc     ecx
        mov     eax,[rdi+r15]
        call    desktop_blend_bgr
        mov     [rdi+r15],eax
.transparent:
        add     r15d,4
        cmp     r15d,128
        jb      .pixel
        add     rsi,128
        mov     eax,[video_canvas_stride]
        add     rdi,rax
        dec     ebp
        jnz     .row
        mov     eax,[classic_shortcut_step]
        cmp     eax,52
        jb      .skip
        sub     eax,10
        cmp     eax,53
        jbe     .caption
        mov     eax,53
.caption:
        add     r14d,eax
        add     r13d,CLASSIC_CELL/2
        lea     r9,[r12+ICON_LABEL]
        mov     rsi,r9
.length:
        sub     r13d,3
        inc     rsi
        cmp     byte [rsi],0
        jne     .length
        lea     ecx,[r13+1]
        lea     edx,[r14+1]
        xor     r8d,r8d
        call    classic_text
        mov     ecx,r13d
        mov     edx,r14d
        mov     r8d,0xffffff
        lea     r9,[r12+ICON_LABEL]
        call    classic_text
.skip:
        add     r12,ICON_BYTES
        dec     ebx
        jnz     .next
.out:
        desktop_leave
        ret

; Keep catalog activation for stock targets even after moving or renaming.
; Any explicit argument or uncatalogued path starts a new native task.
desktop_icon_launch:
        desktop_enter
        cmp     byte [r12+ICON_ARGUMENT],0
        jne     .start
        lea     rbp,[desktop_icons_defaults+ICONS_ITEMS+ICON_PATH]
        lea     rbx,[classic_shortcuts]
        mov     r13d,CLASSIC_SHORTCUT_COUNT
.search:
        lea     rsi,[r12+ICON_PATH]
        mov     rdi,rbp
.compare:
        mov     al,[rsi]
        cmp     al,[rdi]
        jne     .advance
        inc     rsi
        inc     rdi
        test    al,al
        jnz     .compare
        movzx   eax,word [rbx]
        lea     r9,[r12+ICON_LABEL]
        call    classic_launch
        jmp     .out
.advance:
        add     rbp,ICON_BYTES
        add     rbx,2
        dec     r13d
        jnz     .search
.start:
        mov     qword [classic_unavailable],0
        lea     rcx,[r12+ICON_PATH]
        lea     rdx,[r12+ICON_ARGUMENT]
        xor     r8d,r8d
        xor     r9d,r9d
        xor     r10d,r10d
        call    app_task_start_path
        test    eax,eax
        jns     .out
        lea     rax,[r12+ICON_LABEL]
        mov     [classic_unavailable],rax
.out:
        desktop_leave
        ret
include 'icon-drag.inc'
