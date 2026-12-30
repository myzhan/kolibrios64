; Use a separate draft so browsing or cancelling never changes CMOS.
begin_time:
        mov     edi,SYSTEM_TIME
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      clock_error
        mov     [draft_time],eax
        mov     byte [edit_mode],2
        ret

; EAX selects a button. The hour and minute spinners wrap independently.
adjust_time:
        cmp     eax,8
        je      .zero
        lea     rdx,[deltas]
        movsx   ecx,byte [rdx+rax]
        mov     edx,24
        lea     rdi,[draft_time+2]
        cmp     eax,4
        jb      .adjust
        dec     rdi
        mov     edx,60
.adjust:
        movzx   eax,byte [rdi]
        add     eax,ecx
        jns     .limit
        add     eax,edx
.limit:
        cmp     eax,edx
        jb      .store
        sub     eax,edx
.store:
        mov     [rdi],al
        ret
.zero:
        mov     byte [draft_time],0
        ret

apply_rtc:
        cmp     byte [edit_mode],1
        je      .date
        xor     esi,esi
        mov     edx,[draft_time]
        xor     r10d,r10d
        jmp     .write
.date:
        mov     esi,[year]
        lea     eax,[rsi-1900]
        cmp     eax,299
        ja      .range
        shl     esi,8
        or      esi,[month]
        shl     esi,8
        or      esi,[day]
        mov     r10d,RTC_KEEP_TIME
        xor     edx,edx
.write:
        mov     edi,SYSTEM_RTC_SET
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     clock_error
        mov     dword [notice],1
        cmp     byte [edit_mode],1
        je      go_today
        ret
.range:
        mov     dword [notice],2
        ret
clock_error:
        mov     dword [notice],3
        ret

; Same rectangle in the backing surface and displayed client.
refresh_clock:
        canvas_box 236,12,196,26,COLOR_BACK
        call    draw_clock
        lea     rdx,[.region]
        mov     edi,SYSTEM_BLIT_BITMAP
        mov     esi,BLIT_CLIENT_RELATIVE
        mov     eax,SYS_SYSTEM
        syscall
        ret
.region:
        dd 236,12,196,26
        dd 236,12,CLIENT_W,CLIENT_H
        dq frame
        dd STRIDE,0
assert $-.region = BLIT_RECORD_BYTES

draw_clock:
        mov     eax,[draft_time]
        cmp     byte [edit_mode],2
        je      .format
        mov     edi,SYSTEM_TIME
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .missing
.format:
        mov     ebx,eax
        lea     rdi,[clock_text]
        shr     eax,16
        call    .pair
        mov     al,':'
        stosb
        mov     eax,ebx
        shr     eax,8
        call    .pair
        mov     al,':'
        stosb
        mov     eax,ebx
        call    .pair
        mov     byte [rdi],0
        canvas_text 236,18,COLOR_TITLE,clock_text
        cmp     byte [edit_mode],0
        jne     .out
        canvas_button 320,12,112,26,COLOR_PANEL
        cal_text 340,18,COLOR_TEXT,25
.out:
        ret
.pair:
        and     eax,255
        xor     edx,edx
        mov     ecx,10
        div     ecx
        add     al,'0'
        stosb
        lea     eax,[rdx+'0']
        stosb
        ret
.missing:
        cal_text 236,18,COLOR_MUTED,34
        ret

draw_confirmation:
        cmp     byte [edit_mode],2
        je      .clock
        cal_text 24,266,COLOR_TITLE,28
        jmp     .actions
.clock:
        xor     r12d,r12d
.buttons:
        imul    r13d,r12d,48
        add     r13d,24
        canvas_button r13d,CONTROLS_Y,44,28,COLOR_PANEL
        lea     edi,[r13+6]
        mov     esi,266
        mov     edx,COLOR_TEXT
        lea     rcx,[adjust_labels]
        lea     rcx,[rcx+r12*8]
        call    draw_text
        inc     r12d
        cmp     r12d,9
        jb      .buttons
.actions:
        canvas_button 464,CONTROLS_Y,70,28,COLOR_SELECTED
        canvas_button 538,CONTROLS_Y,74,28,COLOR_PANEL
        cal_text 478,266,COLOR_TEXT,26
        cal_text 550,266,COLOR_TEXT,27
        cal_text 24,300,COLOR_MUTED,30
        ret

deltas db -10,-1,1,10,-10,-1,1,10
adjust_labels:
        db '-10h',0,0,0,0,' -1h',0,0,0,0,' +1h',0,0,0,0,'+10h',0,0,0,0
        db '-10m',0,0,0,0,' -1m',0,0,0,0,' +1m',0,0,0,0,'+10m',0,0,0,0
        db ' :00',0,0,0,0
