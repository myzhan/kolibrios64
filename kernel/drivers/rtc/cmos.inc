; RTC calendar date as YYYY << 16 | MM << 8 | DD. The RTC reports
; either binary or BCD fields. Bound the retry if the RTC is absent.
app_rtc_date:
        app_enter
        mov     r15d, 2048
.retry:
        mov     al, 0x0a
        call    .read
        test    al, 0x80
        jnz     .again
        xor     eax, eax
        call    .read
        mov     r14b, al
        mov     al, 0x0b
        call    .read
        mov     bl, al
        mov     al, 7
        call    .read
        movzx   r12d, al
        mov     al, 8
        call    .read
        movzx   r13d, al
        mov     al, 9
        call    .read
        movzx   ebp, al
        mov     al, 0x32
        call    .read
        movzx   esi, al
        xor     eax, eax
        call    .read
        cmp     al, r14b
        jne     .again
        mov     al, 0x0a
        call    .read
        test    al, 0x80
        jz      .convert
.again:
        pause
        dec     r15d
        jnz     .retry
.invalid:
        mov     rax, APP_EIO
        jmp     .out
.convert:
        mov     eax, r12d
        call    .number
        lea     edx, [rax - 1]
        cmp     edx, 30
        ja      .invalid
        mov     r12d, eax
        mov     eax, r13d
        call    .number
        lea     edx, [rax - 1]
        cmp     edx, 11
        ja      .invalid
        mov     r13d, eax
        mov     eax, ebp
        call    .number
        cmp     eax, 99
        ja      .invalid
        mov     ebp, eax
        mov     eax, esi
        call    .number
        lea     edx, [rax - 1]
        cmp     edx, 98
        jbe     .century
        mov     eax, 20
.century:
        imul    eax, 100
        add     eax, ebp
        shl     eax, 16
        shl     r13d, 8
        or      eax, r13d
        or      eax, r12d
.out:
        app_leave
        ret
.read:
        out     0x70, al
        in      al, 0x71
        ret
.number:
        test    bl, 4
        jnz     .binary
        mov     edx, eax
        and     eax, 0x0f
        shr     edx, 4
        cmp     eax, 9
        ja      .bad_bcd
        cmp     edx, 9
        ja      .bad_bcd
        imul    edx, 10
        add     eax, edx
.binary:
        ret
.bad_bcd:
        mov     eax, 0xff
        ret

; Time of day in binary, normalized to 24-hour mode. Recheck seconds
; and the update flag around the sample to avoid crossing a rollover.
app_rtc_time:
        app_enter
        mov     r15d, 2048
.retry:
        mov     al, 0x0a
        call    app_rtc_date.read
        test    al, 0x80
        jnz     .again
        xor     eax, eax
        call    app_rtc_date.read
        movzx   r12d, al
        mov     al, 2
        call    app_rtc_date.read
        movzx   r13d, al
        mov     al, 4
        call    app_rtc_date.read
        movzx   r14d, al
        mov     al, 0x0b
        call    app_rtc_date.read
        mov     bl, al
        xor     eax, eax
        call    app_rtc_date.read
        cmp     al, r12b
        jne     .again
        mov     al, 0x0a
        call    app_rtc_date.read
        test    al, 0x80
        jz      .convert
.again:
        pause
        dec     r15d
        jnz     .retry
.invalid:
        mov     rax, APP_EIO
        jmp     .out
.convert:
        mov     eax, r12d
        call    app_rtc_date.number
        cmp     eax, 59
        ja      .invalid
        mov     r12d, eax
        mov     eax, r13d
        call    app_rtc_date.number
        cmp     eax, 59
        ja      .invalid
        mov     r13d, eax
        mov     eax, r14d
        and     eax, 0x7f
        call    app_rtc_date.number
        test    bl, 2
        jnz     .range
        lea     edx, [rax - 1]
        cmp     edx, 11
        ja      .invalid
        cmp     eax, 12
        jne     .pm
        xor     eax, eax
.pm:
        test    r14b, 0x80
        jz      .range
        add     eax, 12
.range:
        cmp     eax, 23
        ja      .invalid
        shl     eax, 16
        shl     r13d, 8
        or      eax, r13d
        or      eax, r12d
.out:
        app_leave
        ret

; RCX packed date, zero preserves the calendar. RDX packed 24-hour time.
; R8 selects full time, minute/second only, or date without time writes.
app_rtc_set:
        app_enter
        cmp     r8, RTC_KEEP_TIME
        ja      .invalid
        jb      .check_time
        test    rcx,rcx
        jz      .invalid
        test    rdx,rdx
        jnz     .invalid
.check_time:
        cmp     rdx, 0x173b3b
        ja      .invalid
        cmp     dl, 59
        ja      .invalid
        cmp     dh, 59
        ja      .invalid
        mov     r12d, edx
        mov     r13d, r8d
        xor     r14d, r14d
        test    rcx, rcx
        jz      .wait
        cmp     rcx, 0x08970c1f         ; 2199-12-31
        ja      .invalid
        mov     r15d, ecx
        mov     edi, ecx
        shr     edi, 16
        cmp     edi, 1900
        jb      .invalid
        movzx   esi, ch
        lea     eax, [rsi - 1]
        cmp     eax, 11
        ja      .invalid
        call    gregorian_month_days
        movzx   ecx, r15b
        test    ecx, ecx
        jz      .invalid
        cmp     ecx, eax
        ja      .invalid
        mov     r14d, ecx
        ; Days since 1900-01-01 (Monday), then Sunday=1 through Saturday=7.
        lea     ecx, [rdi - 1]
        imul    eax, ecx, 365
        add     r14d, eax
        shr     ecx, 2
        add     r14d, ecx
        lea     eax, [rdi - 1]
        xor     edx, edx
        mov     ecx, 100
        div     ecx
        sub     r14d, eax
        shr     eax, 2
        add     r14d, eax
        sub     r14d, 693595            ; days through 1899-12-31
.months:
        dec     esi
        jz      .weekday
        call    gregorian_month_days
        add     r14d, eax
        jmp     .months
.weekday:
        mov     eax, r14d
        xor     edx, edx
        mov     ecx, 7
        div     ecx
        lea     r14d, [rdx + 1]
.wait:
        mov     ecx, 4096
.update:
        mov     al, 0x0a
        call    app_rtc_date.read
        test    al, 0x80
        jz      .freeze
        pause
        loop    .update
        jmp     .unavailable
.freeze:
        mov     al, 0x0b
        call    app_rtc_date.read
        test    al, 0x80
        jnz     .unavailable
        mov     bl, al
        or      al, 0x80
        out     0x71, al               ; SET: freeze time/date updates
        cmp     r13d,RTC_KEEP_TIME
        je      .date
        movzx   eax, r12b
        xor     edi, edi
        call    rtc_store_field
        mov     eax, r12d
        shr     eax, 8
        and     eax, 0xff
        mov     edi, 2
        call    rtc_store_field
        test    r13d, r13d
        jnz     .date
        mov     eax, r12d
        shr     eax, 16
        test    bl, 2
        jnz     .hour
        xor     r9d, r9d
        cmp     eax, 12
        jb      .am
        sub     eax, 12
        mov     r9d, 0x80
.am:
        test    eax, eax
        jnz     .half
        mov     eax, 12
.half:
        or      eax, r9d
.hour:
        mov     edi, 4
        call    rtc_store_field
.date:
        test    r14d, r14d
        jz      .resume
        mov     eax, r14d
        mov     edi, 6
        call    rtc_store_field
        movzx   eax, r15b
        mov     edi, 7
        call    rtc_store_field
        mov     eax, r15d
        shr     eax, 8
        and     eax, 0xff
        mov     edi, 8
        call    rtc_store_field
        mov     eax, r15d
        shr     eax, 16
        xor     edx, edx
        mov     ecx, 100
        div     ecx
        mov     r13d, eax
        mov     eax, edx
        mov     edi, 9
        call    rtc_store_field
        mov     eax, r13d
        mov     edi, 0x32
        call    rtc_store_field
.resume:
        mov     al, 0x0b
        out     0x70, al
        mov     al, bl
        out     0x71, al
        xor     eax, eax
        jmp     .out
.invalid:
        mov     rax, APP_EINVAL
        jmp     .out
.unavailable:
        mov     rax, APP_EIO
.out:
        app_leave
        ret

; EAX binary value, high bit is PM for 12-hour mode. EDI CMOS register.
rtc_store_field:
        mov     r10d, eax
        and     r10d, 0x80
        and     eax, 0x7f
        test    bl, 4
        jnz     .mode_ok
        xor     edx, edx
        mov     ecx, 10
        div     ecx
        shl     eax, 4
        or      eax, edx
.mode_ok:
        or      r10d, eax
        mov     eax, edi
        out     0x70, al
        mov     eax, r10d
        out     0x71, al
        ret

include '../../../user/common/gregorian.inc'
