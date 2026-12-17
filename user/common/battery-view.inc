; Shared by APM and Battery Indicator. Slots are stable for one boot.
virtual at battery_data_base
bat_slot rd 1
bat_record rb BATTERY_BYTES
bat_source rq 1
bat_condition rq 1
bat_slot_text rb 16
bat_percentage rb 16
bat_time rb 16
end virtual

battery_next:
        mov     eax,[bat_slot]
        inc     eax
        cmp     eax,dword [bat_record+BATTERY_COUNT]
        jb      .store
        xor     eax,eax
.store:
        mov     [bat_slot],eax
        ret

battery_refresh:
        mov     esi,[bat_slot]
        lea     rdx,[bat_record]
        mov     edi,SYSTEM_BATTERY
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jns     .source
        lea     rdi,[bat_record]
        mov     eax,-1
        mov     ecx,BATTERY_BYTES/4
        rep stosd
        mov     dword [bat_record],0
.source:
        lea     rcx,[bat_unknown]
        mov     eax,dword [bat_record+BATTERY_AC]
        cmp     eax,1
        ja      .ac
        lea     rcx,[bat_offline]
        lea     rdx,[bat_online]
        cmove   rcx,rdx
.ac:
        mov     [bat_source],rcx
        lea     rdi,[bat_slot_text]
        mov     dword [rdi],'BAT '
        mov     byte [rdi+4],'-'
        mov     byte [rdi+5],0
        lea     rcx,[bat_absent]
        cmp     dword [bat_record],0
        je      .set
        mov     eax,[bat_slot]
        add     al,'1'
        mov     [rdi+4],al
        mov     byte [rdi+5],'/'
        mov     al,byte [bat_record]
        add     al,'0'
        mov     byte [rdi+6],al
        mov     byte [rdi+7],0
        cmp     dword [bat_record+BATTERY_PRESENT],0
        je      .set
        lea     rcx,[bat_unknown]
        mov     eax,dword [bat_record+BATTERY_STATE]
        cmp     eax,-1
        je      .set
        lea     rcx,[bat_critical]
        test    al,4
        jnz     .set
        lea     rcx,[bat_charging]
        test    al,2
        jnz     .set
        lea     rcx,[bat_low]
        mov     edx,dword [bat_record+BATTERY_WARNING]
        cmp     edx,-1
        je      .rate
        cmp     dword [bat_record+BATTERY_REMAINING],edx
        jbe     .set
.rate:
        lea     rcx,[bat_discharging]
        test    al,1
        jnz     .set
        lea     rcx,[bat_full]
        cmp     dword [bat_record+BATTERY_PERCENT],100
        je      .set
        lea     rcx,[bat_ready]
.set:
        mov     [bat_condition],rcx
        lea     rdi,[bat_percentage]
        mov     eax,dword [bat_record+BATTERY_PERCENT]
        mov     dword [rdi],'--%'
        cmp     eax,-1
        je      .time
        call    format_decimal
        mov     word [rdi-1],'%'
.time:
        lea     rdi,[bat_time]
        mov     eax,dword [bat_record+BATTERY_MINUTES]
        mov     dword [rdi],'-- m'
        mov     dword [rdi+4],'in'
        cmp     eax,-1
        je      .done
        call    format_decimal
        mov     dword [rdi-1],' min'
        mov     byte [rdi+3],0
.done:
        ret
bat_online db 'on-line',0
bat_offline db 'off-line',0
bat_unknown db 'unknown',0
bat_absent db 'not present',0
bat_critical db 'critical',0
bat_discharging db 'discharging',0
bat_charging db 'charging',0
bat_low db 'low',0
bat_full db 'full',0
bat_ready db 'idle',0
