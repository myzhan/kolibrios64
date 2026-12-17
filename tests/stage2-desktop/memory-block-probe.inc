; R12 = PID and R13 = baseline private KiB throughout this test.
check_block_memory:
        mov     r14b,'A'
        mov     edi,PROCESS_HEAP_INIT
        call    process
        test    rax,rax
        jle     failure
        test    eax,4095
        jnz     failure
        mov     edi,PROCESS_BLOCK_ALLOC
        lea     rsi,[rax+1]
        call    process
        cmp     rax,-2
        jne     failure
        xor     esi,esi
        call    process
        cmp     rax,-1
        jne     failure
        mov     esi,4097
        call    process
        test    rax,rax
        js      failure
        mov     rbx,rax
        cmp     qword [rbx+4094],0
        jne     failure
        mov     dword [rbx+4094],'save'
        mov     byte [rbx+8191],0x6d
        mov     edi,PROCESS_IPC_REGISTER
        mov     rsi,rbx
        mov     edx,4096
        call    process
        test    eax,eax
        jnz     failure

        ; A live neighbor prevents growing this block in place.
        mov     edi,PROCESS_BLOCK_RESIZE
        xor     esi,esi
        mov     edx,1
        call    process
        lea     r15,[rbx+8192]
        cmp     rax,r15
        jne     failure
        mov     dword [r15],'keep'
        mov     edi,PROCESS_BLOCK_FREE
        lea     rsi,[rbx+1]
        call    process
        cmp     rax,-1
        jne     failure
        lea     rsi,[rbx+4096]
        call    process
        cmp     rax,-3
        jne     failure
        mov     edi,PROCESS_HEAP_INIT
        call    process
        mov     edi,PROCESS_BLOCK_RESIZE
        mov     rsi,rbx
        mov     rdx,rax
        call    process
        cmp     rax,-2
        jne     failure
        cmp     dword [rbx+4094],'save'
        jne     failure
        mov     edx,8193
        call    process
        test    rax,rax
        js      failure
        cmp     rax,rbx
        je      failure
        mov     rbx,rax
        cmp     dword [rbx+4094],'save'
        jne     failure
        cmp     byte [rbx+8191],0x6d
        jne     failure
        cmp     qword [rbx+8192],0
        jne     failure
        cmp     dword [r15],'keep'
        jne     failure
        mov     edi,EVENT_IPC           ; previous receive page was moved
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     rax,-7
        jne     failure
        mov     edi,PROCESS_BLOCK_RESIZE
        mov     rsi,rbx
        mov     edx,12289
        call    process
        cmp     rax,rbx
        jne     failure
        call    own_private_kib
        sub     rax,r13
        cmp     rax,20
        jne     failure
        mov     edi,PROCESS_BLOCK_RESIZE
        mov     rsi,rbx
        mov     edx,4096
        call    process
        cmp     rax,rbx
        jne     failure
        mov     edi,PROCESS_FUTEX_WAKE
        lea     rsi,[rbx+4096]
        xor     edx,edx
        call    process
        cmp     rax,-11
        jne     failure
        mov     edi,PROCESS_BLOCK_RESIZE
        mov     rsi,rbx
        xor     edx,edx
        call    process
        test    rax,rax
        jnz     failure
        mov     edi,PROCESS_BLOCK_FREE
        call    process
        cmp     rax,-3
        jne     failure
        mov     rsi,r15
        call    process
        test    rax,rax
        jnz     failure
        call    own_private_kib
        cmp     rax,r13
        jne     failure
        ret

; 68.26: reserve a middle run, relocate it, then demand-zero from
; both user mode and a syscall. The neighboring allocation cannot move.
check_block_decommit:
        mov     r14b,'~'
        mov     edi,PROCESS_BLOCK_ALLOC
        mov     esi,16384
        call    process
        test    rax,rax
        jle     failure
        mov     rbx,rax
        mov     dword [rbx],'head'
        mov     dword [rbx+4096],'old1'
        mov     dword [rbx+8192],'old2'
        mov     dword [rbx+12288],'tail'
        mov     esi,4096
        call    process
        lea     r15,[rbx+16384]
        cmp     rax,r15
        jne     failure
        mov     dword [r15],'next'
        mov     edi,PROCESS_IPC_REGISTER
        lea     rsi,[rbx+4096]
        mov     edx,4096
        call    process
        test    eax,eax
        jnz     failure
        mov     edi,PROCESS_BLOCK_DECOMMIT
        mov     rsi,rbx
        xor     edx,edx
        xor     r10d,r10d
        call    process
        cmp     rax,-1
        jne     failure
        mov     r10,-1
        call    process
        cmp     rax,-1
        jne     failure
        mov     rdx,-4096
        mov     r10d,1
        call    process
        cmp     rax,-1
        jne     failure
        mov     edx,12288
        mov     r10d,4097
        call    process
        cmp     rax,-1
        jne     failure
        lea     rsi,[rbx+4096]
        xor     edx,edx
        call    process
        cmp     rax,-3
        jne     failure
        mov     rsi,rbx
        mov     edx,8191
        call    process
        test    rax,rax
        jnz     failure
        call    process
        test    rax,rax
        jnz     failure
        mov     edi,EVENT_IPC
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     rax,-7
        jne     failure
        call    own_private_kib
        sub     rax,r13
        cmp     rax,12
        jne     failure
        mov     edi,PROCESS_BLOCK_RESIZE
        mov     rsi,rbx
        mov     edx,20480
        call    process
        test    rax,rax
        jle     failure
        cmp     rax,rbx
        je      failure
        mov     rbx,rax
        cmp     dword [r15],'next'
        jne     failure
        cmp     dword [rbx],'head'
        jne     failure
        cmp     dword [rbx+12288],'tail'
        jne     failure
        cmp     qword [rbx+16384],0
        jne     failure
        call    own_private_kib
        sub     rax,r13
        cmp     rax,16
        jne     failure
        cmp     qword [rbx+4096],0
        jne     failure
        mov     byte [rbx+4096],77
        mov     edi,PROCESS_EXEC_PATH
        lea     rsi,[rbx+8192]
        mov     edx,4096
        call    process
        test    rax,rax
        jle     failure
        cmp     byte [rbx+8192],0
        je      failure
        call    own_private_kib
        sub     rax,r13
        cmp     rax,24
        jne     failure
        mov     edi,PROCESS_BLOCK_DECOMMIT
        mov     rsi,rbx
        xor     edx,edx
        mov     r10d,20480
        call    process
        test    rax,rax
        jnz     failure
        mov     byte [rbx+16385],1
        cmp     word [rbx+16384],256
        jne     failure
        mov     edi,PROCESS_BLOCK_RESIZE
        mov     edx,4096
        call    process
        cmp     rax,rbx
        jne     failure
        call    own_private_kib
        sub     rax,r13
        cmp     rax,4
        jne     failure
        mov     edi,PROCESS_BLOCK_FREE
        mov     rsi,rbx
        call    process
        test    rax,rax
        jnz     failure
        mov     rsi,r15
        call    process
        test    rax,rax
        jnz     failure
        call    own_private_kib
        cmp     rax,r13
        jne     failure
        ret

; Return the cumulative Ring 3 fault count. Caller compares both sides
; of the demand-zero test. No hard-coded guest RAM or heap size.
check_ram_info:
        mov     r14b,'%'
        mov     edi,SYSTEM_TASK_SWITCHES
        call    system
        test    rax,rax
        jle     failure
        mov     rbx,rax
        call    terminate_pause
        mov     edi,SYSTEM_TASK_SWITCHES
        call    system
        cmp     rax,rbx
        jbe     failure
        mov     edi,SYSTEM_MEMORY
        call    system
        shr     rax,12
        mov     rbx,rax
        mov     edi,SYSTEM_RAM_INFO
        lea     rsi,[system_snapshot]
        mov     qword [rsi],-1
        mov     edx,RAM_INFO_SIZE-1
        call    system
        cmp     rax,-10
        jne     failure
        cmp     qword [rsi],-1
        jne     failure
        lea     rsi,[message]
        mov     edx,RAM_INFO_SIZE
        call    system
        cmp     rax,-11
        jne     failure
        lea     rsi,[system_snapshot]
        mov     qword [rsi+RAM_INFO_SIZE],-1
        mov     edx,RAM_INFO_SIZE
        call    system
        cmp     rax,rbx
        jne     failure
        cmp     qword [rsi+RAM_INFO_SIZE],-1
        jne     failure
        cmp     rax,[rsi+RAM_INFO_TOTAL_PAGES]
        jne     failure
        cmp     rax,[rsi+RAM_INFO_FREE_PAGES]
        jb      failure
        mov     rax,[rsi+RAM_INFO_HEAP_BYTES]
        test    rax,rax
        jz      failure
        sub     rax,[rsi+RAM_INFO_HEAP_FREE]
        jc      failure
        cmp     rax,[rsi+RAM_INFO_LARGEST_ALLOC]
        jb      failure
        mov     rax,[rsi+RAM_INFO_LARGEST_FREE]
        cmp     rax,[rsi+RAM_INFO_HEAP_FREE]
        jne     failure
        test    rax,rax
        setnz   al
        movzx   eax,al
        cmp     rax,[rsi+RAM_INFO_FREE_BLOCKS]
        jne     failure
        cmp     rax,[rsi+RAM_INFO_BLOCKS]
        ja      failure
        mov     rax,[rsi+RAM_INFO_FAULTS]
        ret
