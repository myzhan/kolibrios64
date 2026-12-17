use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../../user/common/console.inc'
include '../../user/common/process.inc'
include '../../user/common/system.inc'
include '../../user/common/network.inc'

virtual at 0x100600000
records rb 400 * SOCKET_RECORD_SIZE
end virtual

start:
        test    rdi,rdi
        jz      .parent
        cmp     byte [rdi],0
        je      .parent
        ; A second process is told the exact live handle. Neither a read
        ; nor a close may access the parent's endpoint.
        mov     ebx,1
        xor     r9d,r9d
        mov     ecx,8
.decode:
        movzx   eax,byte [rdi]
        inc     rdi
        sub     eax,'A'
        cmp     eax,15
        ja      fail
        shl     r9d,4
        or      r9d,eax
        loop    .decode
        mov     r14,r9
        mov     edi,SYSTEM_NET_DGRAM_RECV
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,-3
        jne     fail
        mov     rsi,r14
        call    close_port
        cmp     rax,-3
        jne     fail
        xor     ebx,ebx
        jmp     fail
.parent:
        mov     ebx,1
        lea     rdx,[plain]
        call    backup
        test    rdx,rdx
        jnz     fail
        inc     ebx
        lea     rdx,[quoted]
        call    backup
        test    rdx,rdx
        jnz     fail
        inc     ebx
        lea     rdx,[invalid]
        call    backup
        cmp     rdx,1
        jne     fail
        inc     ebx
        lea     rdx,[missing]
        call    backup
        cmp     rdx,13
        jne     fail
        inc     ebx
        mov     edi,SYSTEM_NET_UDP_OPEN
        mov     esi,54321
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,54321
        jne     fail
        inc     ebx
        ; Keep the default endpoint open while allocating an explicit one.
        mov     edi,SYSTEM_NET_DGRAM_OPEN
        mov     esi,54321
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,NET_UDP_AGAIN
        jne     fail
        call    open_port
        mov     r14,rax
        lea     rdi,[records]
        mov     ecx,8
.encode:
        mov     edx,eax
        and     dl,15
        add     dl,'A'
        mov     [rdi+rcx-1],dl
        shr     eax,4
        loop    .encode
        mov     byte [records+8],0
        lea     rsi,[self_path]
        lea     rdx,[records]
        call    run
        test    rdx,rdx
        jnz     fail
        mov     r9,r14
        mov     edi,SYSTEM_NET_DGRAM_RECV
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,NET_UDP_AGAIN
        jne     fail
        mov     rsi,r14
        call    close_port
        test    rax,rax
        jnz     fail
        call    open_port
        mov     r15,rax
        cmp     rax,r14
        je      fail
        mov     rsi,r14
        call    close_port
        cmp     rax,-3
        jne     fail
        xor     esi,esi
        call    close_port
        cmp     rax,-1
        jne     fail
        mov     rsi,r15
        call    close_port
        test    rax,rax
        jnz     fail
        mov     edi,SYSTEM_NET_TCP_LISTEN
        mov     esi,12345
        mov     edx,3
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     fail
        inc     ebx
        xor     esi,esi
        xor     edx,edx
        call    snapshot
        cmp     rax,2
        jne     fail
        inc     ebx
        lea     rsi,[records]
        mov     qword [rsi],-1
        mov     edx,2*SOCKET_RECORD_SIZE-1
        call    snapshot
        cmp     rax,-10
        jne     fail
        cmp     qword [records],-1
        jne     fail
        inc     ebx
        lea     rsi,[start]          ; read-only user text
        mov     edx,2*SOCKET_RECORD_SIZE
        call    snapshot
        test    rax,rax
        jns     fail
        inc     ebx
        lea     rsi,[records]
        mov     edx,2*SOCKET_RECORD_SIZE
        call    snapshot
        cmp     rax,2
        jne     fail
        mov     edi,PROCESS_SELF
        mov     eax,SYS_PROCESS
        syscall
        lea     rsi,[records]
        cmp     [rsi+SOCKET_RECORD_PID],rax
        jne     fail
        cmp     word [rsi+SOCKET_RECORD_PORT],54321
        jne     fail
        cmp     byte [rsi+SOCKET_RECORD_PROTOCOL],17
        jne     fail
        cmp     byte [rsi+SOCKET_RECORD_STATE],0
        jne     fail
        add     rsi,SOCKET_RECORD_SIZE
        cmp     [rsi+SOCKET_RECORD_PID],rax
        jne     fail
        cmp     word [rsi+SOCKET_RECORD_PORT],12345
        jne     fail
        cmp     byte [rsi+SOCKET_RECORD_PROTOCOL],6
        jne     fail
        cmp     byte [rsi+SOCKET_RECORD_STATE],6
        jne     fail
        inc     ebx
        mov     edi,0
        lea     rsi,[observed]
        lea     rdx,[records]
        mov     r10d,2*SOCKET_RECORD_SIZE
        mov     eax,11
        syscall
        test    rax,rax
        jnz     fail
        lea     rsi,[debugger]
        xor     edx,edx
        call    run
        ; Cross both the old socket limit and multiple kernel copy batches.
        mov     ebx,11
        mov     r14d,257
.fill:
        mov     edi,SYSTEM_NET_DGRAM_OPEN
        lea     esi,[r14+30000]
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     fail
        lea     eax,[r14+30000]
        cmp     rdx,rax
        jne     fail
        dec     r14d
        jnz     .fill
        xor     esi,esi
        xor     edx,edx
        call    snapshot
        cmp     rax,259
        jne     fail
        lea     rsi,[records]
        mov     qword [rsi],-1
        mov     edx,259*SOCKET_RECORD_SIZE-1
        call    snapshot
        cmp     rax,-10
        jne     fail
        cmp     qword [rsi],-1
        jne     fail
        mov     edx,259*SOCKET_RECORD_SIZE
        call    snapshot
        cmp     rax,259
        jne     fail
        mov     edi,PROCESS_SELF
        mov     eax,SYS_PROCESS
        syscall
        lea     rsi,[records]
        mov     ecx,30001
.verify:
        cmp     [rsi+SOCKET_RECORD_PID],rax
        jne     fail
        cmp     [rsi+SOCKET_RECORD_PORT],cx
        jne     fail
        cmp     byte [rsi+SOCKET_RECORD_PROTOCOL],17
        jne     fail
        add     rsi,SOCKET_RECORD_SIZE
        inc     ecx
        cmp     ecx,30258
        jb      .verify
        cmp     word [rsi+SOCKET_RECORD_PORT],54321
        jne     fail
        cmp     word [rsi+SOCKET_RECORD_SIZE+SOCKET_RECORD_PORT],12345
        jne     fail
        lea     rsi,[debugger]
        xor     edx,edx
        call    run
        ; Exercise the TCP cursor over multiple batches as well.
        mov     r14d,120
.more:
        mov     edi,SYSTEM_NET_TCP_LISTEN
        lea     esi,[r14+18000]
        mov     edx,20
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     fail
        dec     r14d
        jnz     .more
        lea     rsi,[records]
        mov     edx,400*SOCKET_RECORD_SIZE
        call    snapshot
        cmp     rax,379
        jne     fail
        lea     rsi,[records+258*SOCKET_RECORD_SIZE]
        mov     ecx,18001
.check_tcp:
        cmp     [rsi+SOCKET_RECORD_PORT],cx
        jne     fail
        cmp     byte [rsi+SOCKET_RECORD_PROTOCOL],6
        jne     fail
        cmp     byte [rsi+SOCKET_RECORD_STATE],6
        jne     fail
        add     rsi,SOCKET_RECORD_SIZE
        inc     ecx
        cmp     ecx,18121
        jb      .check_tcp
        cmp     word [rsi+SOCKET_RECORD_PORT],12345
        jne     fail
        ; Process exit must release all 258 UDP sockets and 121 listeners.
        xor     ebx,ebx
fail:
        mov     edi,ebx
        xor     eax,eax
        syscall
open_port:
        mov     edi,SYSTEM_NET_DGRAM_OPEN
        mov     esi,54322
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     fail
        cmp     rdx,54322
        jne     fail
        ret
close_port:
        mov     edi,SYSTEM_NET_DGRAM_CLOSE
        mov     eax,SYS_SYSTEM
        syscall
        ret
snapshot:
        mov     edi,SYSTEM_SOCKET_SNAPSHOT
        mov     eax,SYS_SYSTEM
        syscall
        ret
backup:
        lea     rsi,[backy]
run:
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     fail
        mov     rsi,rax
        mov     edi,PROC_WAIT_BLOCK
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jnz     fail
        ret
self_path db '/STEST.BIN',0
plain db 'sample.txt',0
quoted db '"/docs/long note.txt" -o "/my copies/"',0
invalid db 'sample.txt -o',0
missing db '/not-found.txt',0
observed db '/observed.bin',0
backy db '/sys/develop/backy',0
debugger db '/sys/network/socketdbg',0
