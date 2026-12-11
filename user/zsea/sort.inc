ZSEA_SORT_NAME = 0
ZSEA_SORT_TYPE = 1
ZSEA_SORT_DATE = 2
ZSEA_SORT_SIZE = 3
ZSEA_SORT_ROW_Y = 88
ZSEA_SORT_ROW_H = 24

zsea_sort_panel:
        canvas_box 16, 46, 608, 196, COLOR_PANEL
        canvas_text 28, 56, COLOR_TITLE, zsea_sort_title
        xor     ebx,ebx
.row:
        imul    r12d,ebx,ZSEA_SORT_ROW_H
        add     r12d,ZSEA_SORT_ROW_Y
        cmp     bl,[sort_choice]
        jne     .name
        canvas_box 28, r12d, 168, ZSEA_SORT_ROW_H, COLOR_BACK
.name:
        lea     esi,[r12+4]
        mov     edi,40
        mov     edx,COLOR_TEXT
        lea     rcx,[zsea_sort_labels]
        mov     rcx,[rcx+rbx*8]
        call    draw_text
        inc     ebx
        cmp     ebx,4
        jb      .row
        canvas_box 28, 196, 72, 24, COLOR_BACK
        canvas_text 52, 200, COLOR_TITLE, zsea_sort_ok
        jmp     present_canvas

zsea_sort_key:
        cmp     edx,1
        je      .cancel
        cmp     edx,0x1c
        je      .apply
        cmp     edx,0x148
        je      .up
        cmp     edx,0x150
        jne     .out
        cmp     byte [sort_choice],ZSEA_SORT_SIZE
        jae     .out
        inc     byte [sort_choice]
        ret
.up:
        cmp     byte [sort_choice],ZSEA_SORT_NAME
        jbe     .out
        dec     byte [sort_choice]
.out:
        ret
.apply:
        mov     al,[sort_choice]
        mov     [sort_mode],al
        call    zsea_save_settings
.cancel:
        mov     byte [edit_open],0
        ret

zsea_sort_click:
        movzx   ecx,ax
        shr     eax,16
        sub     ecx,28
        cmp     ecx,168
        jae     .out
        cmp     eax,196
        jb      .row
        cmp     eax,220
        jae     .out
        cmp     ecx,72
        jb      zsea_sort_key.apply
.out:
        ret
.row:
        sub     eax,ZSEA_SORT_ROW_Y
        cmp     eax,4*ZSEA_SORT_ROW_H
        jae     .out
        xor     edx,edx
        mov     ecx,ZSEA_SORT_ROW_H
        div     ecx
        mov     [sort_choice],al
        ret

zsea_current_sort_key:
        mov     rax,[rbp+image_size]
        cmp     byte [sort_mode],ZSEA_SORT_DATE
        jne     .save
        lea     rdi,[path]
        lea     rsi,[file_stat]
        mov     eax,SYS_STAT
        syscall
        test    eax,eax
        js      .unknown
        mov     eax,dword [file_stat+FILE_STAT_MODIFIED]
        jmp     .save
.unknown:
        xor     eax,eax
.save:
        mov     [current_key],rax
        ret

; RSI/RDI = candidate and reference filenames, RAX = reference key.
zsea_compare_sort:
        cmp     byte [sort_mode],ZSEA_SORT_NAME
        je      compare_names
        cmp     byte [sort_mode],ZSEA_SORT_TYPE
        je      .extension
        cmp     [candidate_key],rax
        je      compare_names
        mov     eax,-1
        jb      .out
        mov     eax,1
.out:
        ret
.extension:
        push    rsi
        push    rdi
        call    .find_extension
        xchg    rsi,rdi
        call    .find_extension
        xchg    rsi,rdi
        call    compare_names
        pop     rdi
        pop     rsi
        test    eax,eax
        jz      compare_names
        ret
.find_extension:
        mov     rdx,rsi
.scan:
        mov     al,[rdx]
        inc     rdx
        cmp     al,'.'
        cmove   rsi,rdx
        test    al,al
        jnz     .scan
        ret

zsea_sort_labels dq zsea_sort_name_label,zsea_sort_type_label,zsea_sort_date_label,zsea_sort_size_label
zsea_sort_title      db 'Directory sorting mode:',0
zsea_sort_name_label db 'Name',0
zsea_sort_type_label db 'Type',0
zsea_sort_date_label db 'Date',0
zsea_sort_size_label db 'Size',0
zsea_sort_ok         db 'OK',0
