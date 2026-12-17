; Native subset of programs/debug-fdo.inc (mike.dld, 2005-2006).
; Format arguments are native qword registers or immediate values.
; Include system.inc and debuglog.inc first and emit include_debug_strings
; once after the application code. Filtered calls emit no instructions.
macro DEBUGFG level*, group, fmt*, args&
        match threshold,group
                if level >= threshold
                        DEBUGF 999,fmt,args
                end if
        else
                DEBUGF level,fmt,args
        end match
end macro

macro DEBUGF level*, fmt*, args&
        if __DEBUG__ = 1 & level >= __DEBUG_LEVEL__
                local literal, resume, count
                pushfq
                push    rax
                push    rcx
                push    rdx
                push    rsi
                push    rdi
                push    r8
                push    r9
                push    r10
                push    r11
                count = 0
                match any, args
                        iterate value,args
                                push    value
                                count = count+1
                        end iterate
                end match
                lea     rsi,[literal]
                lea     rdx,[rsp+count*8]
                mov     ecx,count
                call    debug_format
                add     rsp,count*8
                pop     r11
                pop     r10
                pop     r9
                pop     r8
                pop     rdi
                pop     rsi
                pop     rdx
                pop     rcx
                pop     rax
                popfq
                jmp     resume
                literal db fmt,0
                resume:
        end if
end macro

macro include_debug_strings
        if used debug_format
; RSI = format, RDX = end of reverse argument vector, ECX = count.
; Build one bounded record on the caller's stack, even across threads.
debug_format:
        cld
        sub     rsp,DEBUG_WRITE_MAX+32
        mov     rdi,rsp
        lea     r8,[rsp+DEBUG_WRITE_MAX]
        mov     r9,rdx
        mov     r10d,ecx
.next:
        cmp     rdi,r8
        jae     .write
        lodsb
        test    al,al
        jz      .write
        cmp     al,92
        jne     .percent
        cmp     byte [rsi],'n'
        jne     .emit
        inc     rsi
        mov     al,13
        stosb
        cmp     rdi,r8
        je      .write
        mov     al,10
        jmp     .emit
.percent:
        cmp     al,'%'
        jne     .emit
        cmp     byte [rsi],'%'
        jne     .arg
        inc     rsi
        jmp     .emit
.arg:
        test    r10d,r10d
        jz      .emit
        mov     cl,[rsi]
        cmp     cl,'s'
        je      .take
        cmp     cl,'x'
        je      .take
        cmp     cl,'d'
        je      .take
        cmp     cl,'u'
        jne     .emit
.take:
        inc     rsi
        sub     r9,8
        dec     r10d
        mov     rax,[r9]
        cmp     cl,'s'
        je      .string
        mov     r11d,10
        cmp     cl,'x'
        jne     .decimal
        mov     r11d,16
        jmp     .number
.decimal:
        cmp     cl,'d'
        jne     .number
        test    rax,rax
        jns     .number
        mov     byte [rdi],'-'
        inc     rdi
        neg     rax
.number:
        lea     rcx,[r8+32]
.digit:
        xor     edx,edx
        div     r11
        cmp     dl,10
        jb      .small
        add     dl,'A'-'0'-10
.small:
        add     dl,'0'
        dec     rcx
        mov     [rcx],dl
        test    rax,rax
        jnz     .digit
        lea     rdx,[r8+32]
.copy:
        cmp     rdi,r8
        je      .write
        mov     al,[rcx]
        stosb
        inc     rcx
        cmp     rcx,rdx
        jne     .copy
        jmp     .next
.string:
        mov     rcx,rax
        test    rcx,rcx
        jz      .next
.char:
        cmp     rdi,r8
        je      .write
        mov     al,[rcx]
        test    al,al
        jz      .next
        stosb
        inc     rcx
        jmp     .char
.emit:
        stosb
        jmp     .next
.write:
        mov     rdx,rdi
        sub     rdx,rsp
        jz      .out
        mov     rsi,rsp
        mov     edi,SYSTEM_DEBUG_WRITE
        mov     eax,SYS_SYSTEM
        syscall
.out:
        add     rsp,DEBUG_WRITE_MAX+32
        ret
        end if
end macro
