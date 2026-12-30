; Keyboard and mouse actions share the same month, year and RTC operations.
start:
        cld
        call    read_language
        mov     dword [year],2000
        mov     dword [month],1
        mov     dword [day],1
        call    go_today
.paint:
        call    paint_calendar
.key:
        mov     edi,EVENT_MASK or EVENT_REDRAW
        mov     esi,EVENT_TICKS_PER_SECOND
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,eax
        jz      .tick
        test    eax,EVENT_REDRAW
        jnz     .paint
        ; Capture Ctrl with the key, even if focus changed during the chord.
        mov     edi,SYSTEM_READ_KEY_EVENT
        mov     eax,SYS_SYSTEM
        syscall
        test    edx,edx
        jz      .poll
        test    dl,0x80
        jnz     .key
        mov     dword [notice],0
        cmp     byte [edit_mode],0
        jne     .confirm_key
        ; Upstream handles Tab and month shortcuts before per-control keys.
        cmp     edx,0x0f
        je      .tab
        test    r9b,INPUT_ACTIVITY_CTRL
        jz      .ordinary
        lea     ecx,[rdx-0x3b]
        cmp     ecx,9
        jbe     .shortcut
        lea     ecx,[rdx-0x57]
        cmp     ecx,1
        ja      .key
        add     ecx,10
.shortcut:
        mov     byte [dropdown],0
        inc     ecx
        mov     [month],ecx
        call    commit_year
        call    clamp_day
        jmp     .paint
.ordinary:
        cmp     byte [dropdown],0
        jne     .list_key
        cmp     edx,1
        je      .escape
        cmp     edx,0x147
        je      .today
        cmp     byte [focus],2
        je      .edit_year
        cmp     byte [focus],1
        jne     .navigate
        cmp     edx,0x150
        je      .drop
        cmp     edx,0x1c
        je      .drop
        cmp     edx,0x14b
        je      .prev_month
        cmp     edx,0x14d
        je      .next_month
.navigate:
        mov     edi,-1
        cmp     edx,0x149
        je      .month
        cmp     edx,0x1a
        je      .year
        cmp     edx,0x14b
        je      .day
        mov     edi,1
        cmp     edx,0x151
        je      .month
        cmp     edx,0x1b
        je      .year
        cmp     edx,0x14d
        je      .day
        mov     edi,-7
        cmp     edx,0x148
        je      .day
        mov     edi,7
        cmp     edx,0x150
        je      .day
        jmp     .key
.tick:
        ; Midnight invalidates the date markers. Other ticks need only
        ; update the clock. Leave an in-progress time edit untouched.
        mov     edi,SYSTEM_DATE
        mov     eax,SYS_SYSTEM
        syscall
        cmp     eax,[today]
        jne     .paint
        cmp     byte [edit_mode],2
        je      .key
        call    refresh_clock
        jmp     .key
.tab:
        mov     byte [dropdown],0
        call    commit_year
        inc     byte [focus]
        cmp     byte [focus],3
        jb      .paint
.days_focus:
        mov     byte [focus],0
        jmp     .paint
.escape:
        cmp     byte [typing],0
        je      .exit
        mov     byte [typing],0
        jmp     .paint
.edit_year:
        cmp     edx,0x1c
        je      .finish_year
        cmp     edx,0x14b
        je      .prev_year
        cmp     edx,0x14d
        je      .next_year
        cmp     edx,0x153
        je      .clear_year
        cmp     edx,0x0e
        je      .erase
        sub     eax,'0'
        cmp     eax,9
        ja      .navigate
        xor     ecx,ecx
        cmp     byte [typing],0
        je      .digit
        mov     ecx,[draft_year]
        cmp     ecx,1000
        jae     .key
.digit:
        imul    ecx,10
        add     eax,ecx
        jmp     .draft
.erase:
        mov     eax,[year]
        cmp     byte [typing],0
        je      .divide
        mov     eax,[draft_year]
.divide:
        xor     edx,edx
        mov     ecx,10
        div     ecx
        jmp     .draft
.clear_year:
        xor     eax,eax
.draft:
        mov     byte [typing],1
        mov     [draft_year],eax
        jmp     .paint
.finish_year:
        call    commit_year
        jmp     .days_focus
.drop:
        mov     byte [focus],1
        mov     eax,[month]
        mov     [dropdown],al
        jmp     .paint
.list_key:
        cmp     edx,1
        je      .dismiss
        cmp     edx,0x1c
        je      .choose
        cmp     edx,0x148
        je      .up
        cmp     edx,0x150
        jne     .key
        inc     byte [dropdown]
        cmp     byte [dropdown],12
        jbe     .paint
        mov     byte [dropdown],1
        jmp     .paint
.up:
        dec     byte [dropdown]
        jnz     .paint
        mov     byte [dropdown],12
        jmp     .paint
.choose:
        movzx   eax,byte [dropdown]
        mov     [month],eax
        call    clamp_day
.dismiss:
        mov     byte [dropdown],0
        jmp     .paint
.poll:
        mov     eax,SYS_POLL
        mov     edi,POLL_CLIENT
        syscall
        test    edx,POLL_PRESS
        jz      .key
        mov     dword [notice],0
        movzx   ebx,ax
        shr     eax,16
        cmp     byte [dropdown],0
        je      .ordinary_click
        lea     edx,[rbx-GRID_X]
        cmp     edx,108
        jae     .dismiss
        sub     eax,40
        cmp     eax,12*18
        jae     .dismiss
        xor     edx,edx
        mov     ecx,18
        div     ecx
        inc     eax
        mov     [dropdown],al
        jmp     .choose
.ordinary_click:
        cmp     byte [edit_mode],0
        jne     .confirm_click
        push    rax
        call    commit_year
        pop     rax
        cmp     eax,40
        jb      .header
        cmp     eax,CONTROLS_Y
        jb      .grid_click
        cmp     eax,CONTROLS_Y+28
        jae     .paint
        sub     ebx,GRID_X
        cmp     ebx,588
        jae     .paint
        cmp     ebx,384
        jae     .extra
        ; Four-pixel gaps between the 124-pixel buttons.
        mov     eax,ebx
        and     eax,127
        cmp     eax,124
        jae     .paint
        cmp     ebx,128
        jb      .prev_month
        cmp     ebx,256
        jb      .next_month
        jmp     .today
.extra:
        cmp     ebx,484
        jb      .toggle
        cmp     ebx,488
        jb      .paint
        mov     byte [edit_mode],1
        jmp     .paint
.toggle:
        xor     byte [raised],1
        jmp     .paint
.header:
        cmp     eax,12
        jb      .paint
        cmp     ebx,24
        jb      .paint
        cmp     ebx,108
        jb      .drop
        cmp     ebx,152
        jb      .year_focus
        cmp     ebx,180
        jb      .prev_year
        cmp     ebx,208
        jb      .next_year
        sub     ebx,320
        cmp     ebx,112
        jae     .paint
        call    begin_time
        jmp     .paint
.year_focus:
        mov     byte [focus],2
        jmp     .paint
.grid_click:
        sub     eax,GRID_Y
        cmp     eax,CELL_H*6
        jae     .paint
        xor     edx,edx
        mov     ecx,CELL_H
        div     ecx
        cmp     edx,CELL_H-3
        jae     .paint
        imul    r12d,eax,7
        lea     eax,[rbx-GRID_X]
        cmp     eax,CELL_W*7
        jae     .paint
        xor     edx,edx
        mov     ecx,CELL_W
        div     ecx
        cmp     edx,CELL_W-3
        jae     .paint
        add     r12d,eax
        call    first_weekday
        sub     r12d,eax
        inc     r12d
        jle     .paint
        call    current_month_days
        cmp     r12d,eax
        ja      .paint
        mov     [day],r12d
        jmp     .days_focus
.today:
        mov     byte [typing],0
        call    go_today
        jmp     .days_focus
.prev_month:
        mov     edi,-1
        jmp     .month
.next_month:
        mov     edi,1
.month:
        push    rdi
        call    commit_year
        pop     rdi
        call    step_month
        jmp     .paint
.prev_year:
        mov     edi,-1
        jmp     .spin
.next_year:
        mov     edi,1
.spin:
        mov     byte [focus],2
.year:
        push    rdi
        call    commit_year
        pop     rdi
        mov     eax,[year]
        add     eax,edi
        lea     ecx,[rax-1]
        cmp     ecx,9998
        ja      .paint
        mov     [year],eax
        call    clamp_day
        jmp     .paint
.day:
        add     edi,[day]
        test    edi,edi
        jle     .key
        mov     ebx,edi
        call    current_month_days
        cmp     ebx,eax
        ja      .key
        mov     [day],ebx
        jmp     .paint
.confirm_key:
        cmp     edx,1
        je      .cancel
        cmp     edx,0x1c
        je      .apply
        jmp     .key
.confirm_click:
        sub     eax,CONTROLS_Y
        cmp     eax,28
        jae     .key
        sub     ebx,24
        cmp     ebx,588
        jae     .key
        cmp     ebx,514
        jae     .cancel
        cmp     ebx,510
        jae     .key
        cmp     ebx,440
        jae     .apply
        cmp     byte [edit_mode],2
        jne     .key
        mov     eax,ebx
        xor     edx,edx
        mov     ecx,48
        div     ecx
        cmp     eax,9
        jae     .key
        cmp     edx,44
        jae     .key
        call    adjust_time
        jmp     .paint
.apply:
        call    apply_rtc
.cancel:
        mov     byte [edit_mode],0
        jmp     .paint
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

commit_year:
        cmp     byte [typing],0
        je      .out
        mov     byte [typing],0
        mov     eax,[draft_year]
        test    eax,eax
        jz      .out
        mov     [year],eax
        jmp     clamp_day
.out:
        ret
