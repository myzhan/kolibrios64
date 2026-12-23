; icon_new/RButton.inc enumerates [rbmenu] each time the desktop opens
; its menu. Keep all strings independent of the shared INI scratch area.
DESKTOP_USER_ROWS = 30
DESKTOP_NAME_CAP = 64
DESKTOP_PROGRAM_CAP = FS_PATH_MAX
desktop_menu_section db 'rbmenu',0
desktop_rb_section db 'desktop',0
desktop_rb_key db 'right_click',0
desktop_rb_path db '/PROGRAMS/RB.BIN',0
desktop_menu_aliases:
        dq .cpu,app_cpu_path
        dq .skin,desktop_commands.skincfg
        dq .panel,app_syspanel_path
        dq .background,.palitra
        dq 0,0
.cpu db 'cpu',0
.skin db 'skincfg',0
.panel db 'syspanel',0
.background db '/sys/media/palitra',0
.palitra db '/PROGRAMS/PALITRA.BIN',0
        align 8
desktop_custom_rows rb (DESKTOP_USER_ROWS+DESKTOP_ACTIONS)*16
desktop_custom_text rb DESKTOP_USER_ROWS*(DESKTOP_NAME_CAP+DESKTOP_PROGRAM_CAP)

app_desktop_menu_config:
        app_enter
        cld
        xor     ebp,ebp
        call    desktop_icon_read_ini
        test    rax,rax
        jz      .out
        ; Opt in to the standalone RB menu for background clicks only.
        ; Leave the built-in menu available if RB is missing or cannot start.
        mov     r15,rax
        lea     rdi,[desktop_icon_text]
        mov     rcx,rax
        sub     rcx,rdi
        lea     rsi,[desktop_rb_section]
        lea     rdx,[desktop_rb_key]
        call    ini_value
        jc      .builtin
        cmp     ecx,2
        jne     .builtin
        mov     ax,[rsi]
        or      ax,0x2020
        cmp     ax,'rb'
        jne     .builtin
        lea     rdi,[app_popup_argument]
        mov     al,'@'
        stosb
        mov     eax,r12d
        call    .coordinate
        mov     al,','
        stosb
        mov     eax,r13d
        call    .coordinate
        mov     byte [rdi],0
        lea     rcx,[desktop_rb_path]
        lea     rdx,[app_popup_argument]
        xor     r8d,r8d
        xor     r9d,r9d
        xor     r10d,r10d
        call    app_task_start_path
        test    eax,eax
        js      .builtin
        mov     ebp,-1
        jmp     .out
.builtin:
        mov     r13,r15
        lea     rdi,[desktop_icon_text]
        lea     rsi,[desktop_menu_section]
        lea     rbx,[desktop_custom_rows]
        lea     r14,[desktop_custom_text]
.read:
        mov     rcx,r13
        sub     rcx,rdi
        xor     edx,edx
        call    ini_value
        jc      .finish
        mov     r12,rdx
        cmp     r11d,DESKTOP_NAME_CAP
        jae     .next
        lea     eax,[rcx-1]
        cmp     eax,DESKTOP_PROGRAM_CAP-1
        jae     .next
        mov     r8,rsi
        lea     r9,[rsi+rcx]
        lea     r15,[desktop_menu_aliases]
.alias:
        mov     rdi,[r15]
        test    rdi,rdi
        jz      .path
        call    ini_value.matches
        je      .known
        add     r15,16
        jmp     .alias
.known:
        mov     rax,[r15+8]
        jmp     .name
.path:
        lea     rdi,[r14+DESKTOP_NAME_CAP]
        mov     rsi,r8
        call    desktop_icon_program
        jc      .next
        lea     rax,[r14+DESKTOP_NAME_CAP]
.name:
        mov     [rbx+8],rax
        mov     [rbx],r14
        mov     rdi,r14
        mov     rsi,r10
        mov     ecx,r11d
        rep movsb
        mov     byte [rdi],0
        imul    eax,r11d,6
        add     eax,12
        cmp     eax,[app_popup_width]
        jbe     .advance
        mov     [app_popup_width],eax
.advance:
        add     r14,DESKTOP_NAME_CAP+DESKTOP_PROGRAM_CAP
        add     rbx,16
        inc     ebp
        cmp     ebp,DESKTOP_USER_ROWS
        jae     .finish
.next:
        mov     rdi,r12
        xor     esi,esi
        jmp     .read
.finish:
        test    ebp,ebp
        jz      .out
        lea     rsi,[desktop_commands.actions]
        mov     rdi,rbx
        mov     ecx,DESKTOP_ACTIONS*2
        rep movsq
        add     ebp,DESKTOP_ACTIONS
.out:
        mov     eax,ebp
        app_leave
        ret

; Append an unsigned pixel coordinate to the @X,Y argument.
.coordinate:
        mov     ecx,10
        xor     r8d,r8d
.digit:
        xor     edx,edx
        div     ecx
        push    rdx
        inc     r8d
        test    eax,eax
        jnz     .digit
.emit:
        pop     rax
        add     al,'0'
        stosb
        dec     r8d
        jnz     .emit
        ret
