; Part of the native Screenshooter event loop. Keep manual capture and
; streaming BMP writes on the same thread, with one immutable screen read.
.controls:
        movzx   eax,ax
        sub     eax,24
        cmp     eax,3*200
        jae     .wait
        xor     edx,edx
        mov     ecx,200
        div     ecx
        cmp     edx,192
        jae     .wait
        test    eax,eax
        jz      .settings
        cmp     eax,1
        je      .autosave
.autoshoot:
        cmp     byte [recording],0
        jne     .stop
        lea     rax,[shot_need_pattern]
        cmp     dword [shot_digits],0
        je      .status
        mov     byte [recording],1
        mov     qword [shot_deadline],0
        lea     rax,[shot_running]
        jmp     .status
.stop:
        mov     byte [recording],0
        lea     rax,[ready]
        jmp     .status
.autosave:
        cmp     byte [recording],0
        jne     .wait
        xor     byte [shot_autosave],1
        jmp     .paint
.settings:
        cmp     byte [recording],0
        jne     .wait
        call    shot_begin_edit
        jmp     .paint
.edit_click:
        movzx   ecx,ax
        shr     eax,16
        sub     ecx,24
        cmp     ecx,592
        jae     .wait
        cmp     eax,252
        jae     .actions
        sub     eax,60
        cmp     eax,160
        jae     .wait
        xor     edx,edx
        mov     ecx,40
        div     ecx
        inc     eax
        jmp     .field
.actions:
        cmp     eax,282
        jae     .wait
        cmp     ecx,128
        jb      .apply
        sub     ecx,144
        cmp     ecx,128
        jb      .cancel
        jmp     .wait
.editing:
        cmp     edx,1
        je      .cancel
        cmp     edx,0x1c
        je      .apply
        cmp     edx,0x0f
        je      .tab
        cmp     edx,0x150
        je      .tab
        cmp     edx,0x148
        je      .previous
        call    shot_edit_key
        jmp     .paint
.previous:
        mov     al,[shot_field]
        dec     al
        jnz     .field
        mov     al,4
        jmp     .field
.tab:
        mov     al,[shot_field]
        inc     al
        cmp     al,5
        jb      .field
        mov     al,1
.field:
        call    shot_select_field
        jmp     .paint
.apply:
        call    shot_apply
        jc      .paint
        lea     rax,[ready]
        mov     [message],rax
.cancel:
        mov     byte [shot_field],0
        jmp     .paint
.decrease:
        mov     eax,[delay]
        sub     eax,EVENT_TICKS_PER_SECOND
        jnc     .delay
        xor     eax,eax
        jmp     .delay
.increase:
        mov     eax,[delay]
        add     eax,EVENT_TICKS_PER_SECOND
        cmp     eax,99999
        ja      .wait
.delay:
        mov     [delay],eax
        mov     qword [shot_deadline],0
        jmp     .paint
