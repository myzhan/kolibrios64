ZSEA_INI_CAPACITY = 4096

zsea_load_settings:
        call    zsea_read_ini
        test    rax, rax
        jle     .done
        mov     r13d, eax
        xor     ebx, ebx
.key:
        lea     rdi, [zsea_ini]
        mov     ecx, r13d
        lea     rsi, [zsea_ini_section]
        lea     rdx, [zsea_ini_keys]
        mov     rdx, [rdx + rbx*8]
        call    ini_value
        jc      .next
        test    ecx, ecx
        jz      .next
        xor     eax, eax
.digit:
        movzx   edx, byte [rsi]
        sub     edx, '0'
        cmp     edx, 9
        ja      .next
        lea     eax, [rax + rax*4]
        lea     eax, [rdx + rax*2]
        cmp     eax, 99990
        ja      .next
        inc     rsi
        dec     ecx
        jnz     .digit
        cmp     ebx, 0
        je      .delay
        cmp     ebx, 1
        je      .pan
        cmp     ebx, 4
        je      .sort
        cmp     eax, 1
        jne     .next
        lea     ecx, [rbx - 2]
        bts     dword [zsea_options + ZSEA_FLAGS], ecx
        jmp     .next
.delay:
        mov     [zsea_options + ZSEA_DELAY], eax
        jmp     .next
.pan:
        dec     eax
        cmp     eax, 99
        ja      .next
        inc     eax
        mov     [zsea_options + ZSEA_PAN], eax
        jmp     .next
.sort:
        cmp     eax, 6
        ja      .next
        shr     eax, 1
        jc      .next
        mov     [sort_mode], al
.next:
        inc     ebx
        cmp     ebx, 5
        jb      .key
.done:
        ret

zsea_save_settings:
        call    zsea_read_ini
        cmp     rax, -3
        jne     .read
        xor     eax, eax
.read:
        test    rax, rax
        js      .failed
        mov     r13d, eax
        xor     ebx, ebx
.key:
        cmp     ebx, 2
        jae     .flag_or_mode
        lea     rax, [zsea_options]
        mov     eax, [rax + rbx*4]
        jmp     .set
.flag_or_mode:
        movzx   eax, byte [sort_mode]
        shl     eax, 1
        cmp     ebx, 4
        je      .set
        lea     ecx, [rbx - 2]
        mov     eax, [zsea_options + ZSEA_FLAGS]
        shr     eax, cl
        and     eax, 1
.set:
        lea     rdi, [zsea_number]
        call    format_decimal
        lea     rdi, [zsea_ini]
        mov     ecx, r13d
        lea     rsi, [zsea_ini_section]
        lea     rdx, [zsea_ini_keys]
        mov     rdx, [rdx + rbx*8]
        lea     r8, [zsea_number]
        mov     r9d, ZSEA_INI_CAPACITY
        call    ini_store
        test    eax, eax
        js      .failed
        mov     r13d, eax
        inc     ebx
        cmp     ebx, 5
        jb      .key
        xor     edi, edi                ; whole-file replacement
        lea     rsi, [zsea_ini_path]
        lea     rdx, [zsea_ini]
        mov     r10d, r13d
        mov     eax, 11
        syscall
        test    rax, rax
        jns     .done
.failed:
        lea     rax, [zsea_ini_error]
        mov     [status_text], rax
.done:
        ret

zsea_read_ini:
        lea     rdi, [zsea_ini_path]
        lea     rsi, [zsea_ini]
        mov     edx, ZSEA_INI_CAPACITY
        jmp     load_bounded

zsea_ini_keys dq zsea_ini_delay, zsea_ini_pan, zsea_ini_filename, zsea_ini_filter, zsea_ini_sort
zsea_ini_path     db '/SETTINGS/ZSEA.INI', 0
zsea_ini_section  db 'Variables', 0
zsea_ini_delay    db 'SlideShowDelay', 0
zsea_ini_pan      db 'ArrowsOffset', 0
zsea_ini_filename db 'ShowFileName', 0
zsea_ini_filter   db 'FilteringFlag', 0
zsea_ini_sort     db 'SortMode', 0
zsea_ini_error    db 'Could not save zSea settings.', 0

include '../common/fileio.inc'
include '../common/ini.inc'
include '../common/ini-edit.inc'
