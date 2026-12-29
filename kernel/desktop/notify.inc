; Keep each card in place when other notices are dismissed or time out.
NOTICE_SLOTS = 15
NOTICE_BYTES = (NOTICE_TEXT + NOTICE_TEXT_MAX + 1 + 7) and -8
NOTICE_ID = 0
NOTICE_DEADLINE = 8
NOTICE_X = 16
NOTICE_ROW = 20
NOTICE_ROWS = 24
NOTICE_LINES = 28
NOTICE_OPTIONS = 32
NOTICE_TEXT = NOTICE_OPTIONS + NOTICE_REQ_TEXT
NOTICE_TOP = 12
NOTICE_RIGHT = DESKTOP_SCREEN_W - 12
NOTICE_PITCH = 12

; Legacy single-line syscall, preserving its zero success result.
desktop_notify_post:
        desktop_enter
        lea     rax,[rdx-1]
        cmp     rax,NOTICE_LINE_MAX-1
        ja      .invalid
        cmp     r8,11
        ja      .invalid
        lea     r15,[desktop_notice_request]
        mov     [r15+NOTICE_REQ_LENGTH],edx
        mov     [r15+NOTICE_REQ_ICON],r8d
        mov     dword [r15+NOTICE_REQ_FLAGS],0
        mov     qword [r15+NOTICE_REQ_CURRENT],0
        lea     rdx,[r15+NOTICE_REQ_TEXT]
        mov     r8d,[r15+NOTICE_REQ_LENGTH]
        call    desktop_notice_copy
        test    eax,eax
        jnz     .out
        xor     r12d,r12d
        xor     r13d,r13d                ; do not accept LF for legacy callers
        call    desktop_notice_commit
        test    rax,rax
        js      .out
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
.out:
        desktop_leave
        ret

; RCX = request, RDX = zero for a new card or the handle to update.
desktop_notice_submit:
        desktop_enter
        mov     rbx,rcx
        mov     r12,rdx
        lea     r15,[desktop_notice_request]
        mov     rdx,r15
        mov     r8d,NOTICE_REQ_TEXT
        call    desktop_notice_copy
        test    eax,eax
        jnz     .error
        mov     r8d,[r15+NOTICE_REQ_LENGTH]
        lea     eax,[r8-1]
        cmp     eax,NOTICE_TEXT_MAX-1
        ja      .invalid
        cmp     dword [r15+NOTICE_REQ_ICON],11
        ja      .invalid
        mov     eax,[r15+NOTICE_REQ_FLAGS]
        test    eax,not NOTICE_FLAGS_ALL
        jnz     .invalid
        test    al,NOTICE_PROGRESS
        jz      .text
        mov     eax,[r15+NOTICE_REQ_MAXIMUM]
        test    eax,eax
        jz      .invalid
        cmp     [r15+NOTICE_REQ_CURRENT],eax
        ja      .invalid
.text:
        lea     rcx,[rbx+NOTICE_REQ_TEXT]
        lea     rdx,[r15+NOTICE_REQ_TEXT]
        call    desktop_notice_copy
        test    eax,eax
        jnz     .error
        mov     r13d,1
        call    desktop_notice_commit
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
.error:
        cdqe
.out:
        desktop_leave
        ret

desktop_notice_copy:
        sub     rsp,56
        mov     [rsp+32],rdx
        mov     [rsp+40],r8
        mov     [rsp+48],rcx
        mov     rdx,r8
        xor     r8d,r8d
        call    fsys_check_range
        test    eax,eax
        jnz     .out
        mov     rcx,[rsp+48]
        mov     rdx,[rsp+32]
        mov     r8,[rsp+40]
        call    app_copy_from_user
.out:
        add     rsp,56
        ret

; R12 handle or zero, R13D permits LF. Validate and place in scratch before
; publishing, so a malformed request or overflow leaves the old card intact.
desktop_notice_commit:
        desktop_enter
        lea     rbp,[desktop_notice_scratch]
        lea     r15,[desktop_notice_request]
        mov     rsi,r15
        lea     rdi,[rbp+NOTICE_OPTIONS]
        mov     ecx,[r15+NOTICE_REQ_LENGTH]
        mov     edx,ecx
        add     ecx,NOTICE_REQ_TEXT
        cld
        rep     movsb
        mov     byte [rdi],0
        lea     rsi,[rbp+NOTICE_TEXT]
        mov     ebx,25
        xor     edi,edi
        mov     ecx,1
.scan:
        mov     al,[rsi]
        inc     rsi
        cmp     al,32
        jae     .character
        cmp     al,10
        jne     .invalid
        test    r13d,r13d
        jz      .invalid
        mov     byte [rsi-1],0
        inc     ecx
        cmp     ecx,NOTICE_LINES_MAX
        ja      .invalid
        xor     edi,edi
        jmp     .next
.character:
        inc     edi
        cmp     edi,NOTICE_LINE_MAX
        ja      .invalid
        cmp     ebx,edi
        cmovb   ebx,edi
.next:
        dec     edx
        jnz     .scan
        mov     [rbp+NOTICE_LINES],ecx
        add     ecx,3
        test    byte [rbp+NOTICE_OPTIONS+NOTICE_REQ_FLAGS],NOTICE_PROGRESS
        jz      .geometry
        inc     ecx
.geometry:
        mov     [rbp+NOTICE_ROWS],ecx
        imul    ebx,6
        mov     eax,NOTICE_RIGHT-24
        cmp     dword [rbp+NOTICE_OPTIONS+NOTICE_REQ_ICON],0
        je      .x
        sub     eax,36
.x:
        sub     eax,ebx
        mov     [rbp+NOTICE_X],eax
        mov     [rbp+NOTICE_ID],r12
        call    desktop_notice_find
        test    rax,rax
        jz      .no_slot
        mov     r14,rax
        mov     rcx,rax
        mov     edx,[rbp+NOTICE_ROWS]
        call    desktop_notice_place
        test    eax,eax
        js      .busy
        mov     [rbp+NOTICE_ROW],eax
        mov     eax,[rbp+NOTICE_ROWS]
        sub     eax,3
        imul    eax,600                  ; six seconds per text or progress row
        add     rax,[irq_tick_count]
        mov     [rbp+NOTICE_DEADLINE],rax
        test    r12,r12
        jnz     .publish
        inc     qword [desktop_notice_serial]
        mov     r12,[desktop_notice_serial]
        mov     [rbp+NOTICE_ID],r12
.publish:
        mov     rsi,rbp
        mov     rdi,r14
        mov     ecx,NOTICE_BYTES/8
        rep     movsq
        or      byte [app_window_dirty],APP_OVERLAY
        mov     rax,r12
        jmp     .out
.no_slot:
        test    r12,r12
        jz      .busy
        mov     rax,APP_ENOENT
        jmp     .out
.invalid:
        mov     rax,APP_EINVAL
        jmp     .out
.busy:
        mov     rax,FS_EBUSY
.out:
        desktop_leave
        ret

; R12 = ID (zero matches an empty slot).
desktop_notice_find:
        lea     rax,[desktop_notices]
        mov     ecx,NOTICE_SLOTS
.next:
        cmp     [rax+NOTICE_ID],r12
        je      .out
        add     rax,NOTICE_BYTES
        dec     ecx
        jnz     .next
        xor     eax,eax
.out:
        ret

; RCX = chosen slot, EDX = required grid rows. Try the old position
; first. Search intervals directly because a tall desktop has >64 rows.
desktop_notice_place:
        mov     r10,rcx
        mov     r11d,edx
        mov     eax,[desktop_work_bottom]
        sub     eax,[desktop_work_top]
        sub     eax,NOTICE_TOP
        xor     edx,edx
        mov     ecx,NOTICE_PITCH
        div     ecx
        mov     r9d,eax
        xor     ecx,ecx
        cmp     qword [r10+NOTICE_ID],0
        je      .first
        mov     ecx,1
        mov     eax,[r10+NOTICE_ROW]
        jmp     .candidate
.first:
        xor     ecx,ecx
        xor     eax,eax
.candidate:
        lea     edx,[rax+r11]
        cmp     edx,r9d
        ja      .outside
        lea     r8,[desktop_notices]
.scan:
        cmp     r8,r10
        je      .next
        cmp     qword [r8+NOTICE_ID],0
        je      .next
        cmp     edx,[r8+NOTICE_ROW]
        jbe     .next
        mov     edx,[r8+NOTICE_ROW]
        add     edx,[r8+NOTICE_ROWS]
        cmp     eax,edx
        jb      .overlap
        lea     edx,[rax+r11]
.next:
        add     r8,NOTICE_BYTES
        cmp     r8,desktop_notices+NOTICE_SLOTS*NOTICE_BYTES
        jb      .scan
        ret
.overlap:
        test    ecx,ecx
        jnz     .first
        mov     eax,edx
        jmp     .candidate
.outside:
        test    ecx,ecx
        jnz     .first
        mov     eax,-1
        ret

desktop_notice_close:
        desktop_enter
        mov     r12,rcx
        test    r12,r12
        jz      .missing
        call    desktop_notice_find
        test    rax,rax
        jz      .missing
        mov     qword [rax+NOTICE_ID],0
        or      byte [app_window_dirty],APP_OVERLAY
        xor     eax,eax
        jmp     .out
.missing:
        mov     rax,APP_ENOENT
.out:
        desktop_leave
        ret

desktop_notify_expire:
        lea     rcx,[desktop_notices]
        mov     edx,NOTICE_SLOTS
        mov     r8,[irq_tick_count]
.next:
        cmp     qword [rcx+NOTICE_ID],0
        je      .skip
        test    byte [rcx+NOTICE_OPTIONS+NOTICE_REQ_FLAGS],NOTICE_PIN
        jnz     .skip
        cmp     r8,[rcx+NOTICE_DEADLINE]
        jb      .skip
        mov     qword [rcx+NOTICE_ID],0
        or      byte [app_window_dirty],APP_OVERLAY
.skip:
        add     rcx,NOTICE_BYTES
        dec     edx
        jnz     .next
        ret

; ECX/EDX desktop x/y, R9D pointer edges. Return 1 to consume the press.
desktop_notify_hit:
        ; NOTICE_X stays in stock coordinates for cards posted before resize.
        add     ecx,DESKTOP_SCREEN_W
        sub     ecx,[video_logical_width]
        cmp     ecx,NOTICE_RIGHT
        jae     .miss
        cmp     edx,[desktop_work_bottom]
        jae     .miss
        sub     edx,[desktop_work_top]
        jb      .miss
        sub     edx,NOTICE_TOP
        jb      .miss
        lea     r8,[desktop_notices]
.next:
        cmp     qword [r8+NOTICE_ID],0
        je      .skip
        cmp     ecx,[r8+NOTICE_X]
        jb      .skip
        imul    eax,[r8+NOTICE_ROW],NOTICE_PITCH
        cmp     edx,eax
        jb      .skip
        imul    r10d,[r8+NOTICE_ROWS],NOTICE_PITCH
        lea     eax,[rax+r10-NOTICE_PITCH]
        mov     r11d,[desktop_work_bottom]
        sub     r11d,[desktop_work_top]
        sub     r11d,NOTICE_TOP
        cmp     eax,r11d
        ja      .skip
        cmp     edx,eax
        jae     .skip
        test    r9b,8
        jz      .consumed
        test    byte [r8+NOTICE_OPTIONS+NOTICE_REQ_FLAGS],NOTICE_NO_CLICK
        jnz     .consumed
        mov     qword [r8+NOTICE_ID],0
        or      byte [app_window_dirty],APP_OVERLAY
.consumed:
        mov     eax,1
        ret
.skip:
        add     r8,NOTICE_BYTES
        cmp     r8,desktop_notices+NOTICE_SLOTS*NOTICE_BYTES
        jb      .next
.miss:
        xor     eax,eax
        ret

desktop_notify_draw:
        desktop_enter
        lea     rbp,[desktop_notices]
.next:
        cmp     qword [rbp+NOTICE_ID],0
        je      .skip
        imul    ebx,[rbp+NOTICE_ROW],NOTICE_PITCH
        add     ebx,NOTICE_TOP
        add     ebx,[desktop_work_top]
        imul    r14d,[rbp+NOTICE_ROWS],NOTICE_PITCH
        sub     r14d,NOTICE_PITCH
        lea     eax,[rbx+r14]
        cmp     eax,[desktop_work_bottom]
        ja      .skip
        mov     r12d,[rbp+NOTICE_X]
        mov     r13d,NOTICE_RIGHT
        sub     r13d,r12d
        sub     r12d,DESKTOP_SCREEN_W
        add     r12d,[video_logical_width]
        mov     ecx,r12d
        mov     edx,ebx
        mov     r8d,r13d
        mov     r9d,r14d
        mov     dword [rsp+32],0x121212
        call    app_overlay_fill
        lea     ecx,[r12+1]
        lea     edx,[rbx+1]
        lea     r8d,[r13-2]
        lea     r9d,[r14-2]
        mov     dword [rsp+32],0x222222
        call    video_fill_rect
        add     r12d,12
        mov     eax,[rbp+NOTICE_OPTIONS+NOTICE_REQ_ICON]
        test    eax,eax
        jz      .text
        dec     eax
        imul    eax,24*24*4
        lea     rcx,[desktop_notice_icons+rax]
        mov     edx,r12d
        lea     r8d,[rbx+6]
        mov     r9d,24
        mov     dword [rsp+32],24
        call    video_blit_rect
        add     r12d,36
.text:
        lea     r15,[rbp+NOTICE_TEXT]
        lea     esi,[rbx+15]
        mov     edi,[rbp+NOTICE_LINES]
        mov     r8d,0xd0d0d0
        test    byte [rbp+NOTICE_OPTIONS+NOTICE_REQ_FLAGS],NOTICE_TITLE
        jz      .line
        mov     r8d,0xffffff
.line:
        mov     ecx,r12d
        mov     edx,esi
        mov     r9,r15
        call    classic_text
        dec     edi
        jz      .progress
.advance:
        cmp     byte [r15],0
        lea     r15,[r15+1]
        jne     .advance
        add     esi,NOTICE_PITCH
        mov     r8d,0xd0d0d0
        jmp     .line
.progress:
        test    byte [rbp+NOTICE_OPTIONS+NOTICE_REQ_FLAGS],NOTICE_PROGRESS
        jz      .skip
        lea     ebx,[rbx+r14-12]
        mov     r13d,[video_logical_width]
        sub     r13d,24
        sub     r13d,r12d
        mov     ecx,r12d
        mov     edx,ebx
        mov     r8d,r13d
        mov     r9d,5
        mov     dword [rsp+32],0x555555
        call    video_fill_rect
        mov     eax,[rbp+NOTICE_OPTIONS+NOTICE_REQ_CURRENT]
        mul     r13d
        div     dword [rbp+NOTICE_OPTIONS+NOTICE_REQ_MAXIMUM]
        test    eax,eax
        jz      .skip
        mov     ecx,r12d
        mov     edx,ebx
        mov     r8d,eax
        mov     r9d,5
        mov     dword [rsp+32],0xaaaaaa
        call    video_fill_rect
.skip:
        add     rbp,NOTICE_BYTES
        cmp     rbp,desktop_notices+NOTICE_SLOTS*NOTICE_BYTES
        jb      .next
        desktop_leave
        ret

desktop_notice_icons file 'assets/notify-icons.bgrx'
