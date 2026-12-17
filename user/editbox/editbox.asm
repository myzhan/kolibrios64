; Native port of programs/develop/examples/editbox by Alexey Teplov
; (<Lrz>, based on Maxxxx32's EditBox, GPL). Keep the original field
; declarations, six-pixel text metrics and separate per-field edit state.
WINDOW_CLIENT_WIDTH = 390
WINDOW_CLIENT_HEIGHT = 200-24
DEMO_X = 50
DEMO_Y = 30
include '../common/rgb-demo.inc'

ed_height = 14
ed_figure_only = 8000h
ed_focus = 2
ed_insert = 80h
virtual at 0
        ed_width rd 1
        ed_left rd 1
        ed_top rd 1
        ed_color rd 1
        shift_color rd 1
        ed_focus_border_color rd 1
        ed_blur_border_color rd 1
        ed_text_color rd 1
        ed_max rd 1
        ed_flags rd 1
        ed_text rq 1
        ed_size rd 1
        ed_pos rd 1
        ed_shift rd 1
        ed_offset rd 1
        ed_visible rd 1
        ed_stride = $
end virtual

virtual at RGB_DATA_END
        editboxes rb defaults.end-defaults
        editboxes_end = $
        hed rb 309
        ed_buffer:
        .2 rb 101
        .3 rb 11
        .4 rb 3
        active rq 1
        dragging db ?
        input_len rd 1
        cursor rd 1
        first_col rd 1
        select_all db ?
end virtual
macro edit_box width,left,top,color,shiftc,focus,blur,ink,limit,buffer,flags,size:0,pos:0
        dd width,left,top,color,shiftc,focus,blur,ink,limit,flags
        dq buffer
        dd size,pos,pos,0,(width-4)/6
end macro
defaults:
        edit_box 168,5,10,0xffffff,0x6a9480,0,0,0,99,ed_buffer.2,ed_figure_only
        edit_box 250,5,30,0xffffff,0x6a9480,0,0xAABBCC,0,308,hed,ed_focus,53,53
        edit_box 35,5,50,0xffffff,0x6a9480,0,0,0,9,ed_buffer.3,ed_figure_only
        edit_box 16,5,70,0xffffff,0x6a9480,0,0,0,1,ed_buffer.4,ed_figure_only
.end:
assert defaults.end-defaults = 4*ed_stride
title db 'EDITBOX optimization and retype <Lrz> date 23.07.2008'
.end:
assert title.end-title = 53
font6 file '../../kernel/desktop/assets/classic-font.raw'

main:
        set_native_caption title
        lea     rsi,[defaults]
        lea     rdi,[editboxes]
        mov     ecx,defaults.end-defaults
        rep movsb
        lea     rsi,[title]
        lea     rdi,[hed]
        mov     ecx,title.end-title
        rep movsb
        lea     rbx,[editboxes+ed_stride]
        mov     [active],rbx
redraw:
        call    paint
wait_input:
        mov     eax,SYS_WAIT_EVENT
        mov     edi,EVENT_KEY or EVENT_POINTER or EVENT_REDRAW
        mov     rsi,EVENT_FOREVER
        ; EVENT_POINTER reports button presses. Poll motion and release
        ; only while selecting, as in the native TinyPad editor.
        cmp     byte [dragging],0
        je      .sleep
        mov     esi,1
.sleep:
        syscall
        test    eax,EVENT_REDRAW
        jnz     redraw
        test    eax,EVENT_KEY
        jnz     key
        mov     eax,SYS_POLL
        mov     edi,POLL_CLIENT
        syscall
        movzx   ecx,ax
        shr     eax,16
        test    edx,POLL_PRESS
        jnz     .hit
        test    dl,1
        jz      .release
        cmp     byte [dragging],0
        je      wait_input
        mov     rbx,[active]
        jmp     .place
.release:
        mov     byte [dragging],0
        jmp     wait_input
.hit:
        mov     qword [active],0
        mov     byte [dragging],0
        lea     rbx,[editboxes]
.next:
        mov     edx,ecx
        sub     edx,[rbx+ed_left]
        cmp     edx,[rbx+ed_width]
        ja      .skip
        mov     edx,eax
        sub     edx,[rbx+ed_top]
        cmp     edx,ed_height
        jbe     .focus
.skip:
        add     rbx,ed_stride
        lea     rdx,[editboxes_end]
        cmp     rbx,rdx
        jb      .next
        jmp     redraw
.focus:
        mov     [active],rbx
.place:
        sub     ecx,[rbx+ed_left]
        add     ecx,1
        js      .before
        mov     eax,ecx
        xor     edx,edx
        mov     ecx,6
        div     ecx
        add     eax,[rbx+ed_offset]
        cmp     eax,[rbx+ed_size]
        cmova   eax,[rbx+ed_size]
        jmp     .update
.before:
        xor     eax,eax
.update:
        cmp     byte [dragging],0
        je      .anchor
        cmp     eax,[rbx+ed_pos]
        je      wait_input
        mov     [rbx+ed_pos],eax
        jmp     redraw
.anchor:
        mov     [rbx+ed_pos],eax
        mov     [rbx+ed_shift],eax
        mov     byte [dragging],1
        jmp     redraw

key:
        mov     eax,SYS_READ_KEY
        syscall
        test    dl,80h
        jnz     wait_input
        cmp     dl,1
        je      quit
        mov     rbx,[active]
        test    rbx,rbx
        jz      wait_input
        cmp     dl,52h
        jne     .classify
        xor     dword [rbx+ed_flags],ed_insert
        jmp     redraw
.classify:
        mov     rdi,[rbx+ed_text]
        mov     r9d,[rbx+ed_max]
        mov     ecx,[rbx+ed_pos]
        mov     [cursor],ecx
        mov     ecx,[rbx+ed_size]
        mov     [input_len],ecx
        cmp     dl,47h
        je      .move
        cmp     dl,4fh
        je      .move
        cmp     dl,4bh
        je      .move
        cmp     dl,4dh
        je      .move
        cmp     dl,53h
        je      .erase
        cmp     al,8
        je      .erase
        cmp     al,32
        jb      wait_input
        cmp     al,127
        jae     wait_input
        test    dword [rbx+ed_flags],ed_figure_only
        jz      .type
        cmp     al,'0'
        jb      wait_input
        cmp     al,'9'
        ja      wait_input
.type:
        mov     ecx,[rbx+ed_pos]
        cmp     ecx,[rbx+ed_shift]
        jne     .replace
        test    dword [rbx+ed_flags],ed_insert
        jz      .edit
        cmp     ecx,[rbx+ed_size]
        jae     .edit
        mov     [rdi+rcx],al
        inc     dword [cursor]
        jmp     .collapse
.replace:
        push    rax
        push    rdx
        call    erase_selection
        pop     rdx
        pop     rax
        jmp     .edit
.erase:
        mov     ecx,[rbx+ed_pos]
        cmp     ecx,[rbx+ed_shift]
        je      .edit
        call    erase_selection
        jmp     .collapse
.move:
        call    line_edit_key
        mov     edi,SYSTEM_INPUT_ACTIVITY
        mov     eax,SYS_SYSTEM
        syscall
        test    dl,3
        jnz     .save
        jmp     .collapse
.edit:
        call    line_edit_key
.collapse:
        mov     eax,[cursor]
        mov     [rbx+ed_shift],eax
.save:
        mov     eax,[cursor]
        mov     [rbx+ed_pos],eax
        mov     eax,[input_len]
        mov     [rbx+ed_size],eax
        jmp     redraw

; R8D, EDX = sorted half-open selection, in bytes.
selection:
        mov     r8d,[rbx+ed_pos]
        mov     edx,[rbx+ed_shift]
        cmp     r8d,edx
        jbe     .done
        xchg    r8d,edx
.done:
        ret
erase_selection:
        call    selection
        mov     [cursor],r8d
        lea     rsi,[rdi+rdx]
        add     rdi,r8
        mov     ecx,[input_len]
        sub     ecx,edx
        add     r8d,ecx
        mov     [input_len],r8d
        inc     ecx
        rep movsb
        mov     rdi,[rbx+ed_text]
        ret

include '../common/line-edit.inc'
include 'draw.inc'
