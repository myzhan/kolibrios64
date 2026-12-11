; Native port of Mouse Configuration Utility 1.71, including its indexed artwork.
WINDOW_CLIENT_WIDTH=450
WINDOW_CLIENT_HEIGHT=365
DEMO_X=430
DEMO_Y=150
include '../common/rgb-demo.inc'
include '../common/pointer-config.inc'
WORK=0xddd7cf
FIELD=0xf0f2f3
INI_CAP=16384
virtual at RGB_DATA_END
values rd POINTER_SETTING_COUNT
held rd 1
wheel_until rq 1
message rq 1
ink rd 7
ini rb INI_CAP
decimal rb 24
end virtual

main:
        set_native_caption caption
        xor     ebx,ebx
.read:
        mov     esi,ebx
        mov     rdx,-1
        call    setting
        lea     rdi,[values]
        mov     [rdi+rbx*4],eax
        inc     ebx
        cmp     ebx,POINTER_SETTING_COUNT
        jb      .read
paint:
        call    draw_panel
wait_events:
        mov     rsi,EVENT_FOREVER
        cmp     qword [wheel_until],0
        jne     .timer
        cmp     dword [held],0
        jne     .timer
        cmp     dword [values+POINTER_SERIAL*4],2
        jne     .wait
.timer:
        mov     esi,4
.wait:
        mov     edi,EVENT_MASK or EVENT_AUX_POINTER or EVENT_SCROLL or EVENT_HSCROLL
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_SCROLL or EVENT_HSCROLL
        jz      .expiry
        lea     rbx,[rdx+10]
        mov     edi,SYSTEM_POINTER_SCROLL
        mov     ecx,SYSTEM_POINTER_HSCROLL
        test    eax,EVENT_SCROLL
        cmovz   edi,ecx
        mov     eax,SYS_SYSTEM
        syscall
        movzx   edi,dx
        shr     edx,16
        sub     edi,18
        cmp     edi,CLIENT_W-36
        jae     wait_events
        sub     edx,18
        cmp     edx,130
        jae     wait_events
        mov     [wheel_until],rbx
        jmp     paint
.expiry:
        cmp     qword [wheel_until],0
        je      .key
        cmp     rdx,[wheel_until]
        jb      .key
        mov     qword [wheel_until],0
        jmp     paint
.key:
        test    eax,EVENT_KEY
        jz      .poll
        mov     eax,SYS_READ_KEY
        syscall
        cmp     dl,1
        je      quit
        mov     ebx,POINTER_NUMPAD
        cmp     dl,0x3b
        je      toggle
        mov     ebx,POINTER_SERIAL
        cmp     dl,0x3c
        je      toggle
        mov     ebx,POINTER_PS2_LEGACY_WHEELS
        cmp     dl,0x3d
        je      toggle
        jmp     wait_events
.poll:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        mov     ebp,edx
        movzx   edi,ax
        shr     eax,16
        lea     edx,[rax-18]
        cmp     edx,130
        jae     .outside
        lea     edx,[rdi-18]
        cmp     edx,CLIENT_W-36
        jae     .outside
        mov     edx,ebp
        and     edx,7
        cmp     edx,[held]
        je      .serial
        mov     [held],edx
        jmp     paint
.outside:
        cmp     dword [held],0
        je      .buttons
        mov     dword [held],0
        call    draw_panel
        jmp     wait_events
.buttons:
        test    ebp,POLL_PRESS
        jz      .serial
        cmp     eax,256
        jae     .boxes
        sub     eax,163
        cmp     eax,78
        jae     wait_events
        xor     edx,edx
        mov     ecx,30
        div     ecx
        cmp     edx,18
        jae     wait_events
        mov     ebx,eax
        sub     edi,53
        cmp     edi,35
        jae     wait_events
        mov     edx,1
        cmp     ebx,POINTER_DOUBLE_CLICK
        jne     .delta
        mov     edx,8
.delta:
        cmp     edi,17
        jb      .add
        neg     edx
.add:
        lea     rax,[values]
        add     edx,[rax+rbx*4]
        xor     eax,eax
        test    edx,edx
        cmovs   edx,eax
        mov     eax,64
        cmp     ebx,POINTER_DOUBLE_CLICK
        jne     .limit
        mov     eax,999
.limit:
        cmp     edx,eax
        cmova   edx,eax
        jmp     change
.boxes:
        sub     eax,256
        cmp     eax,27*CHECK_COUNT
        jae     wait_events
        cmp     edi,17
        jb      wait_events
        cmp     edi,430
        jae     wait_events
        xor     edx,edx
        mov     ecx,27
        div     ecx
        cmp     edx,15
        jae     wait_events
        lea     rdi,[check_order]
        movzx   ebx,byte [rdi+rax]
        jmp     toggle
.serial:
        cmp     dword [values+POINTER_SERIAL*4],2
        jne     wait_events
        mov     esi,POINTER_SERIAL
        mov     rdx,-1
        call    setting
        cmp     eax,2
        je      wait_events
        mov     [values+POINTER_SERIAL*4],eax
        mov     ebx,POINTER_SERIAL
        cmp     eax,1
        je      .found
        lea     rax,[not_found]
        mov     [message],rax
        xor     edx,edx
        jmp     .save
.found:
        lea     rax,[detected]
        mov     [message],rax
        mov     edx,1
.save:
        call    persist
        jmp     paint

toggle:
        lea     rdi,[values]
        xor     edx,edx
        cmp     dword [rdi+rbx*4],1
        setne   dl
        cmp     dword [rdi+rbx*4],2     ; second click cancels a probe
        jne     change
        xor     edx,edx
change:
        mov     esi,ebx
        call    setting
        test    eax,eax
        js      paint
        lea     rdi,[values]
        mov     [rdi+rbx*4],eax
        mov     qword [message],0
        cmp     ebx,POINTER_SERIAL
        jne     .save
        cmp     eax,2
        jne     .save
        lea     rdi,[probing]
        mov     [message],rdi
        jmp     paint
.save:
        mov     edx,eax
        call    persist
        jmp     paint
setting:
        mov     edi,SYSTEM_POINTER_CONFIG
        mov     eax,SYS_SYSTEM
        syscall
        ret

; Read the latest file before each update, preserving edits to other
; components' settings. MUT_WRITE replaces the complete file atomically.
persist:
        push    r12
        mov     r12d,edx
        lea     rdi,[config_path]
        lea     rsi,[ini]
        mov     edx,INI_CAP
        call    load_bounded
        cmp     rax,-3                  ; missing file is created
        jne     .read
        xor     eax,eax
.read:
        test    rax,rax
        js      .error
        push    rax
        mov     eax,r12d
        lea     rdi,[decimal]
        call    format_decimal
        lea     rdi,[ini]
        pop     rcx
        lea     rsi,[mouse_ini_section]
        cmp     ebx,POINTER_SERIAL
        jne     .key
        lea     rsi,[mouse_driver_section]
.key:
        lea     rdx,[mouse_ini_keys]
        mov     rdx,[rdx+rbx*8]
        lea     r8,[decimal]
        mov     r9d,INI_CAP
        call    ini_store
        test    eax,eax
        js      .error
        mov     r10d,eax
        xor     edi,edi
        lea     rsi,[config_path]
        lea     rdx,[ini]
        mov     eax,11
        syscall
        test    rax,rax
        jns     .done
.error:
        lea     rax,[save_error]
        mov     [message],rax
.done:
        pop     r12
        ret

include 'draw.inc'
include '../common/fileio.inc'
include '../common/ini.inc'
include '../common/ini-edit.inc'
include '../common/mouse-ini.inc'
check_order db POINTER_NUMPAD,POINTER_SERIAL,POINTER_WRAP,POINTER_PS2_LEGACY_WHEELS
CHECK_COUNT = $-check_order
config_path db '/SETTINGS/SYSTEM.INI',0
caption db 'Mouse testing and configuration'
.end:
probing db 'Detecting serial mouse...',0
not_found db 'Serial mouse not found',0
detected db 'Serial mouse detected',0
save_error db 'Could not save settings',0
