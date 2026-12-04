; The filesystem is already mounted when the desktop enumerates its NIC.
net_configure_boot:
        app_enter
        lea     rcx, [net_ini_path]
        lea     rdx, [app_stat_buf]
        call    fs_stat
        test    eax, eax
        jnz     .done
        mov     r13, [app_stat_buf]
        cmp     r13, NET_INI_CAP
        ja      .done
        lea     rcx, [net_ini_path]
        xor     edx, edx
        call    fs_open
        test    eax, eax
        jnz     .done
        mov     ebx, edx
        mov     ecx, edx
        lea     rdx, [net_boot_ini]
        mov     r8, r13
        call    fs_read
        mov     r12d, eax
        mov     r14, rdx
        mov     ecx, ebx
        call    fs_close
        or      eax, r12d
        jnz     .done
        cmp     r14, r13
        jne     .done

        lea     rdi, [net_boot_ini]
        mov     ecx, r13d
        call    net_ini_mode
        mov     r12d, eax
        mov     r14, rdx              ; section selected by ip_type
        cmp     eax, NET_BOOT_DISABLED
        je      .disable

        ; Missing fields use the built-in defaults. Malformed values
        ; discard the static candidate without preventing DHCP discovery.
        mov     rax, [net_config]
        mov     rdx, [net_config + 8]
        mov     [net_config_candidate], rax
        mov     [net_config_candidate + 8], rdx
        xor     ebp, ebp
.field:
        lea     rax, [net_ini_fields]
        mov     rdx, [rax + rbp*8]
        mov     rsi, r14
        lea     rdi, [net_boot_ini]
        mov     ecx, r13d
        call    ini_value
        jc      .next
        test    ecx, ecx
        jz      .boot_mode
        cmp     ecx, 15
        ja      .boot_mode
        lea     rdi, [net_boot_ipv4]
        cld
        rep     movsb
        mov     byte [rdi], 0
        lea     rsi, [net_boot_ipv4]
        call    parse_ipv4_text
        jc      .boot_mode
        mov     [net_config_candidate + rbp*4], eax
        test    ebp, ebp
        jnz     .next
        mov     qword [net_config_candidate + NET_CFG_GATEWAY], 0
.next:
        inc     ebp
        cmp     ebp, NET_CONFIG_SIZE / 4
        jb      .field
        call    net_config_validate
        jc      .boot_mode
        call    net_config_apply
        cmp     r12d, NET_BOOT_STATIC
        je      .done
        ; The original dns_type=static overrides only DNS in DHCP mode.
        lea     rdi, [net_boot_ini]
        mov     ecx, r13d
        mov     rsi, r14
        lea     rdx, [net_ini_dns_type]
        call    ini_value
        jc      .boot_mode
        cmp     ecx, 6
        jne     .boot_mode
        mov     eax, [rsi]
        or      eax, 0x20202020
        cmp     eax, 'stat'
        jne     .boot_mode
        mov     ax, [rsi + 4]
        or      ax, 0x2020
        cmp     ax, 'ic'
        jne     .boot_mode
        mov     byte [net_dhcp_dns_fixed], 1
        mov     eax, [net_dns]
        mov     [net_dhcp_fixed_dns], eax
.boot_mode:
        cmp     r12d, NET_BOOT_STATIC
        je      .done
        cmp     r12d, NET_BOOT_AUTO
        jne     .start_dhcp
        mov     byte [net_dhcp_auto], 1
        call    net_config_clear
.start_dhcp:
        call    net_dhcp_start
        jmp     .done
.disable:
        call    net_config_clear
.done:
        app_leave
        ret

include '../../user/common/net-ini.inc'
include '../../user/common/parse-ipv4.inc'
