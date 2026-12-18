; Native port of the KolibriOS SNTP command-line client.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 540
WINDOW_CLIENT_HEIGHT = 140
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/network.inc'
include '../common/console.inc'

NTP_PORT = 123
NTP_BYTES = 48
DNS_HEADER = 12
REPLY_LIMIT = 4
SYNC_DATE = 1
SYNC_TIME = 2
SYNC_MINUTES = 3
SECONDS_PER_DAY = 86400

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
hostname        rb 128
config          rb NET_CONFIG_SIZE
query           rb 128 + DNS_HEADER + 4
answer          rb NET_UDP_PAYLOAD
addresses       rd REPLY_LIMIT
query_length    rd 1
reply_count     rd 1
ntp_query       rb NTP_BYTES
peer            rd 1
port            rd 1
send_buffer     rq 1
send_length     rd 1
tries           rd 1
sent_ticks      rq 1
corrected       rq 1
mode            db 1
synchronize     db 1
zone_seen       db 1
zone_seconds    rd 1
packed_date     rd 1
packed_time     rd 1
reference       rq 1
message         rq 1
result          rb 36
rtc_line        rb 20
end virtual

start:
        cld
        mov     rsi, rdi
        call    parse_options
        test    ebp, ebp
        jnz     .bad_args
        lea     rax, [usage]
        cmp     byte [hostname], 0
        je      .show
        lea     rsi, [hostname]
        call    parse_ipv4_text
        jnc     .server
        call    resolve_server
        jc      .dns_error
.server:
        mov     [peer], eax
        mov     dword [port], NTP_PORT
        call    rtc_reference
        mov     [reference], rax
        bswap   eax
        mov     dword [ntp_query + 40], eax
        mov     byte [ntp_query], 0x23   ; version 4, client, no leap indicator
        lea     rax, [ntp_query]
        mov     [send_buffer], rax
        mov     dword [send_length], NTP_BYTES
        mov     byte [mode], 1
        call    exchange
        jc      .net_error
        ; Keep the raw server timestamp for display. Only the RTC is
        ; adjusted for network delay and rounded to whole seconds.
        mov     rax, [reference]
        call    timestamp_fields
        jc      .bad_date
        lea     rdi, [result]
        call    format_timestamp
        call    append_zone
        lea     rax, [reply_ok]
        cmp     byte [synchronize], 0
        je      .show
        mov     rax, [corrected]
        call    timestamp_fields
        jc      .bad_date
        xor     esi, esi
        xor     r10d, r10d
        cmp     byte [synchronize], SYNC_DATE
        jne     .time_only
        mov     esi, [packed_date]
.time_only:
        cmp     byte [synchronize], SYNC_MINUTES
        jne     .set
        mov     r10d, RTC_KEEP_HOUR
.set:
        mov     edi, SYSTEM_RTC_SET
        mov     edx, [packed_time]
        call    system_call
        test    eax, eax
        jnz     .clock_error
        mov     edi, SYSTEM_DATE
        call    system_call
        test    eax, eax
        js      .clock_error
        mov     [packed_date], eax
        mov     edi, SYSTEM_TIME
        call    system_call
        test    eax, eax
        js      .clock_error
        mov     [packed_time], eax
        lea     rdi, [rtc_line]
        call    format_timestamp
        lea     rax, [synced]
        jmp     .show
.clock_error:
        lea     rax, [set_failed]
        jmp     .show
.bad_args:
        lea     rax, [bad_arguments]
        jmp     .show
.dns_error:
        lea     rax, [dns_failed]
        jmp     .show
.net_error:
        lea     rax, [network_failed]
        jmp     .show
.bad_date:
        lea     rax, [date_invalid]
.show:
        mov     [message], rax
        mov     edi, CONSOLE_INFO
        mov     eax, SYS_CONSOLE
        syscall
        cmp     eax, CONSOLE_ATTACHED
        jne     .window
        mov     rsi, [message]
        call    write_line
        lea     rsi, [result]
        call    write_line
        lea     rsi, [rtc_line]
        call    write_line
        jmp     .exit
.window:
        set_native_caption caption
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 245 or (205 shl 16)
        xor     r10d, r10d
        call    system_call
        canvas_box 0, 0, CLIENT_W, CLIENT_H, COLOR_BACK
        mov     rcx, [message]
        mov     edi, 12
        mov     esi, 18
        mov     edx, COLOR_TEXT
        call    draw_text
        canvas_text 12, 48, COLOR_TEXT, result
        canvas_text 12, 78, COLOR_TEXT, rtc_line
        call    present_canvas
.wait_key:
        mov     edi, EVENT_KEY
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        jne     .wait_key
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

; Command line: host [-tz [+|-]hh[:mm]] [-s|-st|-ss].
; RBP nonzero marks invalid syntax, including a duplicate switch.
parse_options:
        xor     ebp, ebp
        call    skip_spaces
        lea     rdi, [hostname]
.host:
        lodsb
        cmp     al, ' '
        jbe     .host_end
        mov     dl, al
        or      dl, 32
        sub     dl, 'a'
        cmp     dl, 25
        jbe     .copy
        cmp     al, '.'
        je      .copy
        cmp     al, '-'
        je      .copy
        mov     dl, al
        sub     dl, '0'
        cmp     dl, 9
        ja      .invalid
.copy:
        stosb
        jmp     .host
.host_end:
        dec     rsi
.option:
        call    skip_spaces
        cmp     byte [rsi], 0
        je      .done
        cmp     word [rsi], '-t'
        je      .zone
        cmp     word [rsi], '-s'
        jne     .invalid
        cmp     byte [synchronize], 0
        jne     .invalid
        add     rsi, 2
        mov     al, SYNC_DATE
        cmp     byte [rsi], 't'
        jne     .short_minutes
        mov     al, SYNC_TIME
        inc     rsi
        jmp     .sync_end
.short_minutes:
        cmp     byte [rsi], 's'
        jne     .sync_end
        mov     al, SYNC_MINUTES
        inc     rsi
.sync_end:
        mov     [synchronize], al
        jmp     .boundary
.zone:
        cmp     byte [zone_seen], 0
        jne     .invalid
        cmp     word [rsi + 2], 0x207a  ; 'z '
        jne     .invalid
        mov     byte [zone_seen], 1
        add     rsi, 4
        call    skip_spaces
        mov     r8d, 1
        cmp     byte [rsi], '-'
        jne     .positive
        mov     r8d, -1
        inc     rsi
        jmp     .hours
.positive:
        cmp     byte [rsi], '+'
        jne     .hours
        inc     rsi
.hours:
        call    number
        jc      .invalid
        imul    r9d, eax, 60
        cmp     byte [rsi], ':'
        jne     .zone_end
        inc     rsi
        call    number
        jc      .invalid
        cmp     eax, 59
        ja      .invalid
        add     r9d, eax
.zone_end:
        imul    r9d, r8d
        cmp     r9d, -720
        jl      .invalid
        cmp     r9d, 840
        jg      .invalid
        imul    r9d, 60
        mov     [zone_seconds], r9d
.boundary:
        cmp     byte [rsi], ' '
        je      .option
        cmp     byte [rsi], 0
        jne     .invalid
.done:
        ret
.invalid:
        mov     ebp, 1
        ret

skip_spaces:
        cmp     byte [rsi], ' '
        jne     .done
        inc     rsi
        jmp     skip_spaces
.done:
        ret

number:
        xor     eax, eax
        mov     ecx, 2
.next:
        movzx   edx, byte [rsi]
        sub     edx, '0'
        cmp     edx, 9
        ja      .end
        imul    eax, 10
        add     eax, edx
        inc     rsi
        loop    .next
.end:
        cmp     ecx, 2
        je      .missing
        clc
        ret
.missing:
        stc
        ret

resolve_server:
        call    build_query
        jc      .error
        mov     edi, SYSTEM_NET_CONFIG
        lea     rsi, [config]
        call    system_call
        test    eax, eax
        jnz     .error
        mov     eax, dword [config + NET_CFG_DNS]
        test    eax, eax
        jz      .error
        mov     [peer], eax
        mov     dword [port], 53
        lea     rax, [query]
        mov     [send_buffer], rax
        mov     eax, [query_length]
        mov     [send_length], eax
        rdtsc
        mov     word [query], ax
        call    exchange
        jc      .error
        mov     eax, [addresses]
        clc
        ret
.error:
        stc
        ret

; Wait for a datagram from the requested address and port, with bounded retries.
exchange:
        mov     edi, SYSTEM_NET_UDP_OPEN
        xor     esi, esi
        call    system_call
        test    rax, rax
        js      .fail
        mov     edi, SYSTEM_NET_DGRAM_CONNECT
        xor     r9d, r9d
        mov     r10d, [peer]
        mov     r8d, [port]
        call    system_call
        test    rax, rax
        js      .close_fail
        mov     dword [tries], 3
.send:
        ; A delayed response from an earlier retry cannot supply the RTT
        ; of the latest request. Give every attempt its own echo cookie.
        cmp     byte [mode], 0
        je      .send_udp
        rdtsc
        or      eax, 1
        mov     dword [ntp_query + 44], eax
.send_udp:
        call    ticks
        mov     [sent_ticks], rdx
        mov     edi, SYSTEM_NET_UDP_SEND
        mov     rsi, [send_buffer]
        mov     edx, [send_length]
        xor     r10d, r10d
        xor     r8d, r8d
        call    system_call
.poll:
        mov     edi, SYSTEM_NET_UDP_RECV
        lea     rsi, [answer]
        mov     edx, NET_UDP_PAYLOAD
        call    system_call
        test    rax, rax
        js      .wait
        cmp     edx, [peer]
        jne     .wait
        cmp     r8d, [port]
        jne     .wait
        cmp     byte [mode], 0
        jne     .check_ntp
        call    read_answer
        jc      .wait
        test    eax, eax
        jnz     .close_fail
        jmp     .close_ok
.check_ntp:
        cmp     eax, NTP_BYTES
        jb      .wait
        mov     al, [answer]
        and     al, 0x3f
        cmp     al, 0x1c                ; v3 server
        je      .flags
        cmp     al, 0x24                ; v4 server
        jne     .wait
.flags:
        mov     rax, qword [ntp_query + 40]
        cmp     qword [answer + 24], rax      ; originate timestamp matches client
        jne     .wait
        mov     al, [answer]
        and     al, 0xc0
        cmp     al, 0xc0                ; server unsynchronized
        je      .close_fail
        movzx   eax, byte [answer + 1]
        dec     eax
        cmp     eax, 14                 ; stratum 0 (kiss-o'-death) or above 15
        ja      .close_fail
        cmp     qword [answer + 40], 0
        je      .wait
        call    ticks
        sub     rdx, [sent_ticks]
        lea     rdi, [answer]
        mov     rsi, [reference]
        call    ntp_sample
        jc      .wait
        movsxd  rcx, [zone_seconds]
        add     rax, rcx
        add     rdx, rcx
        mov     [reference], rax
        mov     [corrected], rdx
        jmp     .close_ok
.wait:
        ; Ignore malformed replies without extending the original deadline.
        call    ticks
        sub     rdx, [sent_ticks]
        mov     esi, NTP_TIMEOUT
        sub     rsi, rdx
        jbe     .retry
        mov     edi, EVENT_DGRAM_READ
        xor     r8d, r8d
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    rax, rax
        js      .close_fail
        jnz     .poll
.retry:
        dec     dword [tries]
        jnz     .send
.close_fail:
        call    close_udp
.fail:
        stc
        ret
.close_ok:
        call    close_udp
        clc
        ret
close_udp:
        mov     edi, SYSTEM_NET_UDP_CLOSE
        jmp     system_call

ticks:
        xor     edi, edi
        xor     esi, esi
        mov     eax, SYS_WAIT_EVENT
        syscall
        ret

; Use the RTC year as the pivot, so the 2036 NTP rollover is unambiguous.
rtc_reference:
        mov     edi, SYSTEM_DATE
        call    system_call
        mov     ebx, eax
        shr     eax, 16
        mov     edi, eax
        sub     eax, 1900
        cmp     eax, 299
        ja      .fallback
        call    days_before_year
        mov     r12d, eax
        movzx   eax, bl
        test    eax, eax
        jz      .fallback
        lea     r12d, [r12 + rax - 1]
        mov     esi, ebx
        shr     esi, 8
        and     esi, 0xff
        lea     eax, [rsi - 1]
        cmp     eax, 11
        ja      .fallback
.month:
        dec     esi
        jz      .current_time
        call    gregorian_month_days
        add     r12d, eax
        jmp     .month
.current_time:
        mov     edi, SYSTEM_TIME
        call    system_call
        test    eax, eax
        js      .fallback
        mov     ecx, eax
        shr     eax, 16
        imul    eax, 3600
        movzx   edx, ch
        imul    edx, 60
        add     eax, edx
        movzx   edx, cl
        add     eax, edx
        imul    r12, SECONDS_PER_DAY
        add     rax, r12
        movsxd  rcx, [zone_seconds]
        sub     rax, rcx
        ret
.fallback:
        mov     eax, 3944678400         ; 2025-01-01
        ret

; EDI year. Return days between 1900-01-01 and January 1 of that year.
days_before_year:
        lea     ecx, [rdi - 1]
        imul    r8d, ecx, 365
        shr     ecx, 2
        add     r8d, ecx
        lea     eax, [rdi - 1]
        xor     edx, edx
        mov     ecx, 100
        div     ecx
        sub     r8d, eax
        shr     eax, 2
        add     eax, r8d
        sub     eax, 693595
        ret

; RAX seconds from 1900-01-01, including the requested time-zone offset.
timestamp_fields:
        test    rax, rax
        js      .bad
        xor     edx, edx
        mov     ecx, SECONDS_PER_DAY
        div     rcx
        cmp     rax, 109573             ; first day of 2200
        jae     .bad
        mov     ebx, eax
        mov     eax, edx
        xor     edx, edx
        mov     ecx, 3600
        div     ecx
        mov     r12d, eax
        shl     r12d, 16
        mov     eax, edx
        xor     edx, edx
        mov     ecx, 60
        div     ecx
        shl     eax, 8
        or      eax, edx
        or      eax, r12d
        mov     [packed_time], eax
        mov     edi, 1900
.year:
        mov     esi, 2
        call    gregorian_month_days
        add     eax, 337
        cmp     ebx, eax
        jb      .start_month
        sub     ebx, eax
        inc     edi
        jmp     .year
.start_month:
        mov     esi, 1
.month:
        call    gregorian_month_days
        cmp     ebx, eax
        jb      .store
        sub     ebx, eax
        inc     esi
        jmp     .month
.store:
        shl     edi, 16
        shl     esi, 8
        lea     eax, [rbx + 1]
        or      eax, edi
        or      eax, esi
        mov     [packed_date], eax
        clc
        ret
.bad:
        stc
        ret

; RDI destination for YYYY-MM-DD HH:MM:SS.
format_timestamp:
        mov     r12d, [packed_date]
        mov     r13d, [packed_time]
        mov     eax, r12d
        shr     eax, 16
        xor     edx, edx
        mov     ecx, 100
        div     ecx
        mov     ebx, edx
        call    pair
        mov     eax, ebx
        call    pair
        mov     al, '-'
        stosb
        mov     eax, r12d
        shr     eax, 8
        and     eax, 0xff
        call    pair
        mov     al, '-'
        stosb
        movzx   eax, r12b
        call    pair
        mov     al, ' '
        stosb
        mov     eax, r13d
        shr     eax, 16
        call    pair
        mov     al, ':'
        stosb
        mov     eax, r13d
        shr     eax, 8
        and     eax, 0xff
        call    pair
        mov     al, ':'
        stosb
        movzx   eax, r13b
        call    pair
        mov     byte [rdi], 0
        ret
pair:
        xor     edx, edx
        mov     ecx, 10
        div     ecx
        add     al, '0'
        stosb
        lea     eax, [rdx + '0']
        stosb
        ret

; Original SNTP prints the server's GMT bias. Keep its zero and whole
; hour forms, and preserve the sign for offsets between -01:00 and UTC.
append_zone:
        mov     eax, dword [answer + 44]
        bswap   eax
        imul    rax, 1000
        shr     rax, 32
        xor     edx, edx
        mov     ecx, 100
        div     ecx
        mov     byte [rdi], '.'
        inc     rdi
        add     al, '0'
        stosb
        mov     eax, edx
        call    pair
        mov     dword [rdi], ' GMT'
        add     rdi, 4
        mov     eax, [zone_seconds]
        test    eax, eax
        jz      .done
        mov     byte [rdi], '+'
        jns     .hours
        mov     byte [rdi], '-'
        neg     eax
.hours:
        inc     rdi
        xor     edx, edx
        mov     ecx, 3600
        div     ecx
        mov     ebx, edx
        call    pair
        test    ebx, ebx
        jz      .done
        mov     al, ':'
        stosb
        mov     eax, ebx
        xor     edx, edx
        mov     ecx, 60
        div     ecx
        call    pair
.done:
        mov     byte [rdi], 0
        ret

write_line:
        xor     edx, edx
.count:
        cmp     byte [rsi + rdx], 0
        je      .send
        inc     edx
        jmp     .count
.send:
        test    edx, edx
        jz      .done
        xor     r10d, r10d
        mov     edi, CONSOLE_WRITE
        mov     eax, SYS_CONSOLE
        syscall
        lea     rsi, [newline]
        mov     edx, 1
        xor     r10d, r10d
        mov     edi, CONSOLE_WRITE
        mov     eax, SYS_CONSOLE
        syscall
.done:
        ret

system_call:
        mov     eax, SYS_SYSTEM
        syscall
        ret

caption db 'SNTP'
.end:
usage db 'sntp host [-tz +hh:mm] [-s|-st|-ss]', 0
reply_ok db 'SNTP server time:', 0
synced db 'SNTP server time / local RTC after synchronization:', 0
set_failed db 'SNTP reply received, but the RTC could not be set.', 0
bad_arguments db 'Invalid arguments. Use sntp host [-tz +hh:mm] [-s|-st|-ss].', 0
dns_failed db 'Unable to resolve the SNTP server.', 0
network_failed db 'No usable reply from the SNTP server.', 0
date_invalid db 'SNTP timestamp is outside the supported calendar range.', 0
newline db 10

include 'sample.inc'
include '../common/parse-ipv4.inc'
include '../common/dns-query.inc'
include '../common/gregorian.inc'
include '../common/canvas.inc'
