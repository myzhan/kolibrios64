use64
include '../../user/common/events.inc'
include '../../user/common/system.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

virtual at 0x100600000
stage rb 1
align 8
irq_tick_count rq 1
irq_tsc_hz rq 1
app_boot_tsc rq 1
app_uptime_coarse rq 1
app_uptime_ns rq 1
app_uptime_ticks rq 1
mock_tsc rq 1
mock_frame rq 1
end virtual
CPU_FRAME_RDX = 0
macro app_read_tsc
        mov     rax,[mock_tsc]
end macro
include '../../kernel/app/uptime.inc'

; Check the boot kernel identity as well as its monotonic clock.
version_record = 0x100601ff9
start:
        mov     byte [stage],'V'
        lea     rsi,[version_record]
        mov     byte [rsi-1],0x55
        mov     byte [rsi],0x33
        mov     byte [rsi+KERNEL_VERSION_SIZE],0xaa
        mov     edi,SYSTEM_KERNEL_VERSION
        mov     edx,KERNEL_VERSION_SIZE-1
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,-1
        jne     .save
        cmp     byte [version_record],0x33
        jne     .save
        mov     edi,SYSTEM_KERNEL_VERSION
        mov     rsi,0x100800000
        mov     edx,KERNEL_VERSION_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,-11
        jne     .save
        mov     edi,SYSTEM_KERNEL_VERSION
        lea     rsi,[version_record]
        mov     edx,KERNEL_VERSION_SIZE+1
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .save
        mov     r13,rdx
        cmp     byte [version_record-1],0x55
        jne     .save
        cmp     byte [version_record+KERNEL_VERSION_SIZE],0xaa
        jne     .save
        cmp     word [version_record+KERNEL_VERSION_RESERVED],0
        jne     .save
        cmp     word [version_record+KERNEL_VERSION_MAJOR],1
        jne     .save
        cmp     byte [version_record+KERNEL_VERSION_MINOR],0
        jne     .save
        mov     edi,SYSTEM_NATIVE_ABI
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,r13
        jne     .save
        mov     rdx,'K64APP01'
        cmp     rax,rdx
        jne     .save

        mov     byte [stage],'T'
        mov     edi,SYSTEM_UPTIME
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     .save
        mov     r13,rax
        mov     r14,rdx
        mov     ebx,128
.sample:
        mov     edi,SYSTEM_UPTIME
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,r13
        jb      .save
        cmp     rdx,r14
        jb      .save
        mov     r13,rax
        mov     r14,rdx
        dec     ebx
        jnz     .sample
        mov     byte [stage],'W'
        xor     edi,edi
        mov     esi,6
        mov     eax,SYS_WAIT_EVENT
        syscall
        sub     rdx,r14
        cmp     rdx,6
        jb      .save
        mov     edi,SYSTEM_UPTIME
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,r13
        jbe     .save
        sub     rdx,r14
        cmp     rdx,6
        jb      .save

        ; Replay the exact kernel conversion with a known TSC. Include
        ; a product wider than 64 bits and a fractional cycle period.
        mov     byte [stage],'N'
        lea     r12,[mock_frame]
        mov     rax,3000000000
        mov     [irq_tsc_hz],rax
        mov     qword [app_boot_tsc],123
        mov     rax,30000000000+125
        mov     [mock_tsc],rax
        mov     qword [irq_tick_count],300
        call    app_uptime
        mov     rbx,10000000000
        cmp     rax,rbx
        jne     .save
        cmp     qword [mock_frame],300
        jne     .save
        ; Regression in the hardware clock must not move time backwards.
        mov     byte [stage],'R'
        mov     qword [mock_tsc],150
        mov     qword [irq_tick_count],305
        call    app_uptime
        add     rbx,50000000
        cmp     rax,rbx
        jne     .save
        ; Without calibration, retain the high bits of the tick count.
        mov     byte [stage],'F'
        xor     eax,eax
        mov     [app_uptime_coarse],rax
        mov     [app_uptime_ns],rax
        mov     [app_uptime_ticks],rax
        mov     [irq_tsc_hz],rax
        mov     rbx,0x100000007
        mov     [irq_tick_count],rbx
        call    app_uptime
        cmp     [mock_frame],rbx
        jne     .save
        imul    rbx,rbx,10000000
        cmp     rax,rbx
        jne     .save
        mov     byte [stage],'0'
.save:
        xor     edi,edi
        lea     rsi,[path]
        lea     rdx,[stage]
        mov     r10d,1
        mov     eax,11
        syscall
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2
path db '/UPTIME.TXT',0
