; Keep the launch recipe and the native bitmap cache in agreement.
; R8 = terminated KIV parameter, or zero for a backdrop without a source file.
; Edit both keys in memory before publishing either one.
include 'setup.inc'
include 'file-write.inc'
include 'fileio.inc'
include 'ini.inc'
include 'ini-edit.inc'

virtual at bg_settings_base
bg_ini rb SETUP_INI_CAP
end virtual

save_bg_settings:
        push    rbx
        push    r12
        mov     rbx,r8
        lea     r12,[bg_original_ini]
        call    .read
        cmp     rax,-3
        jne     .loaded
        lea     r12,[bg_ini_path]
        call    .read
        cmp     rax,-3
        jne     .loaded
        xor     eax,eax
        jmp     .loaded
.read:
        mov     rdi,r12
        lea     rsi,[bg_ini]
        mov     edx,SETUP_INI_CAP
        jmp     load_bounded
.loaded:
        test    rax,rax
        js      .out
        lea     r8,[bg_kiv]
        test    rbx,rbx
        jnz     .program
        ; No external program to displace on a stock desktop.
        push    rax
        mov     ecx,eax
        lea     rdi,[bg_ini]
        lea     rsi,[bg_style]
        lea     rdx,[bg_program]
        call    ini_value
        pop     rax
        jc      .nothing
        test    ecx,ecx
        jz      .nothing
        lea     rbx,[bg_empty]
        mov     r8,rbx
.program:
        lea     rdx,[bg_program]
        call    .store
        test    eax,eax
        js      .out
        mov     r8,rbx
        lea     rdx,[bg_param]
        call    .store
        test    eax,eax
        js      .out
        mov     r10d,eax
        mov     rsi,r12
        lea     rdx,[bg_ini]
        mov     edi,MUTATE_WRITE_FILE
        mov     eax,11
        syscall
        jmp     .out
.nothing:
        xor     eax,eax
.out:
        pop     r12
        pop     rbx
        ret
.store:
        mov     ecx,eax
        lea     rdi,[bg_ini]
        lea     rsi,[bg_style]
        mov     r9d,SETUP_INI_CAP
        jmp     ini_store
bg_original_ini db '/SYS/SETTINGS/SYSTEM.INI',0
bg_ini_path db '/SETTINGS/SYSTEM.INI',0
bg_style db 'style',0
bg_program db 'bg_program',0
bg_param db 'bg_param',0
bg_kiv db '/sys/media/kiv',0
bg_empty db 0
