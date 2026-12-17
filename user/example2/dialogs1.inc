; Build one immutable child canvas before the thread starts. Main and
; child can then blit concurrently without sharing writable drawing state.
alert_box:
        canvas_box 0,0,r12d,g_height,0xffffff
        cmp     r12d,170
        jne     .choose
        canvas_button 65,g_buttons_y,40,16,0x446688
        lea     rsi,[alert_t2]
        lea     r8,[frame+(80-24)*STRIDE+66*4]
        mov     ebx,0xffffff
        call    draw_text6
        lea     rsi,[alert_text]
        jmp     .text
.choose:
        canvas_button 60,g_buttons_y,40,16,0x446688
        canvas_button 117,g_buttons_y,40,16,0x446688
        lea     rsi,[alert_t1]
        lea     r8,[frame+(80-24)*STRIDE+61*4]
        mov     ebx,0xffffff
        call    draw_text6
        lea     rsi,[choose_text]
.text:
        lea     r8,[frame+(43-24)*STRIDE+10*4]
        xor     ebx,ebx
        call    draw_text6
        lea     rsi,[frame]
        lea     rdi,[popup]
        mov     edx,g_height
.copy:
        mov     rax,rsi
        mov     ecx,r12d
        rep movsd
        lea     rsi,[rax+STRIDE]
        dec     edx
        jnz     .copy
        mov     dword [menu_action],'MA  '
        mov     dword [window_on],1
        mov     edi,PROCESS_THREAD_CREATE
        lea     rsi,[alert_entry]
        mov     edx,r12d
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jns     redraw
        mov     dword [window_on],0
        jmp     dismiss

alert_entry:
        cld
        mov     r12d,edi
        mov     edi,SYSTEM_WINDOW_CONTROL
        mov     esi,WINDOW_ATTACH
        xor     edx,edx
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .cancel
        set_native_caption alert_title
        mov     edi,SYSTEM_SCREEN_INFO
        mov     eax,SYS_SYSTEM
        syscall
        movzx   edx,ax
        sub     edx,r12d
        shr     edx,1
        shr     eax,17
        sub     eax,80
        shl     eax,16
        or      edx,eax
        mov     esi,r12d
        or      esi,g_height shl 16
        mov     edi,SYSTEM_WINDOW_PLACE
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .cancel
.red:
        lea     rdi,[popup]
        mov     esi,CLIENT_X
        mov     edx,CLIENT_Y
        mov     r10d,r12d
        mov     r8d,g_height
        mov     eax,SYS_BLIT
        syscall
.wait:
        mov     edi,EVENT_KEY or EVENT_POINTER or EVENT_REDRAW or EVENT_WINDOW_CLOSE
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_WINDOW_CLOSE
        jnz     .cancel
        test    eax,EVENT_REDRAW
        jnz     .red
        test    eax,EVENT_KEY
        jz      .pointer
        mov     eax,SYS_READ_KEY
        syscall
        test    edx,edx
        jz      .cancel
        cmp     dl,1
        je      .cancel
        cmp     dl,1ch
        jne     .wait
        cmp     r12d,170
        je      .ok
        jmp     .yes
.pointer:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      .wait
        movzx   ecx,ax
        shr     eax,16
        sub     eax,g_buttons_y
        cmp     eax,16
        jae     .wait
        cmp     r12d,170
        jne     .choose
        sub     ecx,65
        cmp     ecx,40
        jae     .wait
.ok:
        mov     eax,'OK  '
        jmp     .finish
.choose:
        sub     ecx,60
        cmp     ecx,40
        jb      .no
        sub     ecx,57
        cmp     ecx,40
        jae     .wait
.yes:
        mov     eax,'YES '
        jmp     .finish
.no:
        mov     eax,'NO  '
        jmp     .finish
.cancel:
        mov     eax,'----'
.finish:
        mov     [result],eax
        mov     dword [window_on],2
        mov     edi,PROCESS_THREAD_EXIT
        mov     eax,SYS_PROCESS
        syscall
        ud2

alert_title db 'ALERT'
.end:
alert_text db '    File not found !',0
choose_text db '    Save file before exit ? ',0
alert_t1 db '  No      Yes',0
alert_t2 db '  OK',0
