; Read the stock [mouse] and [loaded drivers] settings before the desktop
; starts. Same bounded, case-insensitive INI reader as native settings tools.
; EDX = number of keys. SETUP BOOT restores only the three pointer values.
desktop_mouse_configure:
        desktop_enter
        mov     r12d,edx
        mov     r13d,ecx
        xor     ebx,ebx
.entry:
        lea     rdi,[desktop_saver_text]
        mov     ecx,r13d
        lea     rsi,[mouse_ini_section]
        cmp     ebx,POINTER_SERIAL
        jne     .key
        lea     rsi,[mouse_driver_section]
.key:
        lea     rdx,[mouse_ini_keys]
        mov     rdx,[rdx+rbx*8]
        call    ini_value
        jc      .next
        test    ecx,ecx
        jz      .next
        cmp     ecx,3
        ja      .next
        xor     edx,edx
.digit:
        lodsb
        movzx   eax,al
        sub     eax,'0'
        cmp     eax,9
        ja      .next
        imul    edx,10
        add     edx,eax
        loop    .digit
        mov     ecx,ebx
        call    input_pointer_config
.next:
        inc     ebx
        cmp     ebx,r12d
        jb      .entry
        desktop_leave
        ret
include '../../user/common/ini.inc'
include '../../user/common/mouse-ini.inc'
include '../drivers/i2chid/settings.inc'
