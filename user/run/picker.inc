RUNOD_FIELD_X = 8
RUNOD_FIELD_Y = 24
RUNOD_FIELD_W = 382
RUNOD_FIELD_H = 24
RUNOD_BROWSE_X = 398
RUNOD_BUTTON_Y = 54
RUNOD_BUTTON_H = 23

place_run_picker:
        push    rdi
        mov     edi,SYSTEM_SCREEN_INFO
        mov     eax,SYS_SYSTEM
        syscall
        movzx   edx,ax
        shr     eax,16
        sub     edx,CLIENT_W
        sub     eax,CLIENT_H+24+100
        xor     ecx,ecx
        test    edx,edx
        cmovs   edx,ecx
        test    eax,eax
        cmovs   eax,ecx
        shr     edx,1
        shl     eax,16
        or      edx,eax
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        set_native_caption runod_caption
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        mov     eax,SYS_SYSTEM
        syscall
        pop     rdi
        ret

paint_run_picker:
        call    clear_canvas
        canvas_text 8, 4, COLOR_TEXT, runod_prompt
        canvas_box RUNOD_FIELD_X, RUNOD_FIELD_Y, RUNOD_FIELD_W, RUNOD_FIELD_H, COLOR_PANEL
        call    command_view
        push    rax
        canvas_text 12, 28, COLOR_TEXT, display_command
        pop     rax
        lea     edi,[rax*8+12]
        canvas_box edi, 43, 7, 2, COLOR_TITLE
        canvas_box RUNOD_BROWSE_X, RUNOD_FIELD_Y, CLIENT_W-RUNOD_BROWSE_X-RUNOD_FIELD_X, RUNOD_FIELD_H, COLOR_PANEL
        canvas_text 408, 28, COLOR_TEXT, browse_label
        canvas_box RUNOD_FIELD_X, RUNOD_BUTTON_Y, CLIENT_W-2*RUNOD_FIELD_X, RUNOD_BUTTON_H, COLOR_PANEL
        canvas_text (CLIENT_W-24)/2, 57, COLOR_TEXT, run_label
        mov     rcx,[error]
        test    rcx,rcx
        jz      .present
        mov     edi,8
        mov     esi,82
        mov     edx,COLOR_TITLE
        call    draw_text
.present:
        jmp     present_canvas

; ECX = horizontal click offset within the command field.
point_to_command:
        lea     rdi,[command]
        mov     edx,ecx
        shr     edx,3
        mov     ecx,[first_col]
.advance:
        test    edx,edx
        jz      .position
        cmp     ecx,[input_len]
        jae     .position
        call    following_scalar
        dec     edx
        jmp     .advance
.position:
        mov     [cursor],ecx
        mov     byte [select_all],0
        ret

apply_picked_path:
        lea     rsi,[dialog_path]
        xor     ecx,ecx
        xor     r8d,r8d
.scan:
        mov     al,[rsi+rcx]
        test    al,al
        jz      .copy
        cmp     al,' '
        je      .quote
        cmp     al,9
        jne     .next
.quote:
        mov     r8d,1
.next:
        inc     ecx
        jmp     .scan
.copy:
        lea     rdi,[command]
        test    r8d,r8d
        jz      .path
        mov     al,'"'
        stosb
.path:
        rep movsb
        test    r8d,r8d
        jz      .end
        mov     al,'"'
        stosb
.end:
        mov     byte [rdi],0
        mov     qword [error],0
        lea     rsi,[command]
        call    field_from_string
        mov     byte [select_all],0
        ret

runod_caption db 'Run with OpenDialog',0
.end:
runod_prompt db 'Type the name of a program',0
browse_label db 'Browse',0
run_label db 'Run',0
started db 'Program started successfully.',0
picker_error db 'Could not start Files.',0

include '../common/open-dialog.inc'
