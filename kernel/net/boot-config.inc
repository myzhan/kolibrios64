; A userspace link monitor may retry after sockets close. Do not touch
; the live configuration until the settings file has been read in full.
net_reconfigure:
        cmp     byte [net_ready],0
        je      .offline
        sub     rsp,40
        call    net_config_quiet
        lea     rsp,[rsp+40]
        jc      .busy
        jmp     net_configure_boot
.offline:
        mov     eax,APP_ENOTREADY
        ret
.busy:
        mov     eax,FS_EBUSY
        ret

net_configure_boot:
        app_enter
        lea     rcx, [net_ini_path]
        lea     rdx, [app_stat_buf]
        call    fs_stat
        test    eax, eax
        jnz     .done
        mov     r13, [app_stat_buf]
        cmp     r13, NET_INI_CAP
        ja      .invalid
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
        test    eax,eax
        jnz     .done
        mov     eax,r12d
        test    eax,eax
        jnz     .done
        cmp     r14, r13
        jne     .invalid
        test    r13,r13
        jz      .invalid

        lea     rdi, [net_boot_ini]
        mov     ecx, r13d
        call    net_ini_mode
        mov     r12d, eax
        mov     r14, rdx              ; section selected by ip_type
        cmp     eax, NET_BOOT_DISABLED
        je      .disable

        ; Missing fields use the built-in defaults. Malformed values
        ; discard the static candidate without preventing DHCP discovery.
        mov     rax, [net_boot_defaults]
        mov     rdx, [net_boot_defaults + 8]
        mov     [net_config_candidate], rax
        mov     [net_config_candidate + 8], rdx
        xor     r15d, r15d              ; explicit static fallback address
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
        jz      .bad_field
        cmp     ecx, 15
        ja      .bad_field
        lea     rdi, [net_boot_ipv4]
        cld
        rep     movsb
        mov     byte [rdi], 0
        lea     rsi, [net_boot_ipv4]
        call    parse_ipv4_text
        jc      .bad_field
        mov     [net_config_candidate + rbp*4], eax
        test    ebp, ebp
        jnz     .next
        inc     r15d
        mov     qword [net_config_candidate + NET_CFG_GATEWAY], 0
.next:
        inc     ebp
        cmp     ebp, NET_CONFIG_SIZE / 4
        jb      .field
        call    net_config_validate
        jnc     .apply
.bad_field:
        cmp     r12d,NET_BOOT_STATIC
        je      .invalid
        call    net_reset_policy
        call    net_config_clear
        jmp     .boot_mode
.apply:
        call    net_reset_policy
        ; Never claim the emulator's default address on a DHCP-only LAN.
        cmp     r12d,NET_BOOT_DHCP
        jne     .install
        test    r15d,r15d
        jnz     .install
        call    net_config_clear
        jmp     .dns
.install:
        call    net_config_apply
        cmp     r12d, NET_BOOT_STATIC
        je      .success
.dns:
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
        mov     eax, [net_config_candidate + NET_CFG_DNS]
        mov     [net_dhcp_fixed_dns], eax
.boot_mode:
        cmp     r12d, NET_BOOT_STATIC
        je      .success
        cmp     r12d, NET_BOOT_AUTO
        je      .link_local
        mov     byte [net_dhcp_retry], DHCP_RETRY_MIN
        jmp     .start_dhcp
.link_local:
        mov     byte [net_dhcp_auto], 1
        call    net_config_clear
.start_dhcp:
        call    net_dhcp_start
        jmp     .done
.disable:
        call    net_reset_policy
        call    net_config_clear
.success:
        xor     eax,eax
        jmp     .done
.invalid:
        mov     eax,APP_EINVAL
.done:
        app_leave
        ret

net_reset_policy:
        mov     byte [net_dhcp_dns_fixed],0
        mov     byte [net_dhcp_auto],0
        mov     byte [net_dhcp_retry],0
        mov     qword [net_dhcp_expiry],0
        mov     dword [net_dhcp_lease],0
        mov     byte [net_dhcp_state],DHCP_IDLE
        ret

net_boot_defaults: db 10,0,2,15, 255,255,255,0, 10,0,2,2, 10,0,2,3

include '../../user/common/net-ini.inc'
include '../../user/common/parse-ipv4.inc'
