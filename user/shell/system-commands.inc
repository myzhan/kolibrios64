cmd_date:
        mov     edi,SYSTEM_DATE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     file_error
        mov     r12d,eax
        mov     edi,SYSTEM_TIME
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      file_error
        mov     r13d,eax

        lea     rsi,[date_label]
        call    write_z
        lea     rdi,[line]
        movzx   eax,r12b
        call    append_two_digits
        mov     al,'.'
        stosb
        mov     eax,r12d
        shr     eax,8
        and     eax,0xff
        call    append_two_digits
        mov     al,'.'
        stosb
        mov     eax,r12d
        shr     eax,16
        call    format_decimal
        lea     rsi,[line]
        call    write_z
        call    newline

        lea     rsi,[time_label]
        call    write_z
        lea     rdi,[line]
        mov     eax,r13d
        shr     eax,16
        call    append_two_digits
        mov     al,':'
        stosb
        mov     eax,r13d
        shr     eax,8
        and     eax,0xff
        call    append_two_digits
        mov     al,':'
        stosb
        movzx   eax,r13b
        call    append_two_digits
        jmp     write_system_line

cmd_lsmod:
        cmp     byte [rsi],0
        jne     command_usage
        mov     edi,SYSTEM_DRIVER_SNAPSHOT
        lea     rsi,[driver_details]
        mov     edx,DRIVER_RECORD_LIMIT*DRIVER_RECORD_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      file_error
        mov     r13d,eax
        lea     r14,[driver_details]
        lea     rsi,[driver_heading]
        call    write_z
.row:
        test    r13d,r13d
        jz      .done
        lea     rdi,[line]
        lea     rsi,[r14+DRIVER_RECORD_NAME]
        call    copy_string
        dec     rdi
        mov     ecx,33
        call    process_pad
        mov     eax,[r14+DRIVER_RECORD_CLASS]
        lea     rsi,[driver_classes]
        mov     rsi,[rsi+rax*8]
        call    copy_string
        dec     rdi
        mov     ecx,45
        call    process_pad
        mov     eax,[r14+DRIVER_RECORD_COUNT]
        call    format_decimal
        dec     rdi
        call    write_system_line
        add     r14,DRIVER_RECORD_SIZE
        dec     r13d
        jmp     .row
.done:
        ret

cmd_uptime:
        lea     rsi,[uptime_label]
        call    write_z
        call    format_uptime
        jc      file_error
        jmp     write_system_line

; Format monotonic uptime into line and return RDI at its end.
format_uptime:
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    rax,rax
        js      .unavailable
        mov     rax,rdx
        xor     edx,edx
        mov     ecx,EVENT_TICKS_PER_SECOND
        div     rcx
        mov     r14d,edx
        xor     edx,edx
        mov     ecx,86400
        div     rcx
        mov     r12,rax
        mov     r13d,edx

        mov     rax,r12
        lea     rdi,[line]
        call    format_decimal
        dec     rdi
        lea     rsi,[uptime_days]
        call    copy_string
        dec     rdi
        mov     eax,r13d
        xor     edx,edx
        mov     ecx,3600
        div     ecx
        mov     r13d,edx
        call    append_two_digits
        mov     al,':'
        stosb
        mov     eax,r13d
        xor     edx,edx
        mov     ecx,60
        div     ecx
        mov     r13d,edx
        call    append_two_digits
        mov     al,':'
        stosb
        mov     eax,r13d
        call    append_two_digits
        mov     al,'.'
        stosb
        mov     eax,r14d
        call    append_two_digits
        clc
        ret
.unavailable:
        stc
        ret

cmd_free:
        cmp     byte [rsi],0
        je      .brief
        call    next_arg
        test    rax,rax
        jz      command_usage
        cmp     byte [rsi],0
        jne     command_usage
        cmp     word [rax],'-v'
        jne     command_usage
        cmp     byte [rax+2],0
        jne     command_usage

        ; Derive both views from the same sample. Console writes can
        ; block and let another process allocate memory between rows.
        mov     edi,SYSTEM_RAM_INFO
        lea     rsi,[ram_info]
        mov     edx,RAM_INFO_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     file_error
        mov     edi,SYSTEM_TASK_SWITCHES
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      file_error
        mov     [task_switches],rax
        mov     r14,[ram_info+RAM_INFO_TOTAL_PAGES]
        mov     r15,[ram_info+RAM_INFO_FREE_PAGES]
        shl     r14,12
        shl     r15,12
        call    .summary
        lea     r14,[memory_fields]
        lea     r15,[memory_fields.end]
.field:
        mov     rsi,[r14]
        lea     rdi,[line]
        call    copy_string
        dec     rdi
        mov     rax,[r14+8]
        mov     rax,[rax]
        call    format_decimal
        dec     rdi
        call    write_system_line
        add     r14,16
        cmp     r14,r15
        jb      .field
        ret
.brief:
        mov     edi,SYSTEM_MEMORY
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     file_error
        mov     r14,rax
        mov     r15,rdx
.summary:
        mov     rax,r15
        mov     ecx,100
        mul     rcx
        div     r14
        mov     ebx,eax
        mov     rax,r14
        mov     ecx,100
        lea     rsi,[memory_total]
        call    write_memory_row
        mov     rax,r15
        mov     ecx,ebx
        lea     rsi,[memory_free]
        call    write_memory_row
        mov     rax,r14
        sub     rax,r15
        mov     ecx,100
        sub     ecx,ebx
        lea     rsi,[memory_used]
        jmp     write_memory_row

; RSI label, RAX bytes, ECX percent.
write_memory_row:
        mov     r12,rax
        mov     r13d,ecx
        call    write_z
        lea     rdi,[line]
        mov     rax,r12
        shr     rax,10
        call    format_decimal
        dec     rdi
        lea     rsi,[memory_separator]
        call    copy_string
        dec     rdi
        mov     rax,r12
        shr     rax,20
        call    format_decimal
        dec     rdi
        lea     rsi,[memory_separator]
        call    copy_string
        dec     rdi
        mov     eax,r13d
        call    format_decimal
        dec     rdi
        jmp     write_system_line

cmd_ps:
        call    next_arg
        mov     r12,rax
        cmp     byte [rsi],0
        jne     command_usage
        call    process_snapshot
        test    rax,rax
        js      file_error
        mov     r13d,eax
        lea     r14,[process_details]
        lea     rsi,[process_heading]
        call    write_z
.next:
        test    r13d,r13d
        jz      .done
        test    r12,r12
        jz      .row
        mov     rdi,r12
        lea     rsi,[r14+SYSTEM_PROCESS_NAME]
        call    process_name_matches
        jne     .advance
        mov     rax,[r14+SYSTEM_PROCESS_PID]
        mov     [last_pid],rax
.row:
        lea     rdi,[line]
        mov     rax,[r14+SYSTEM_PROCESS_PID]
        call    format_decimal
        dec     rdi
        mov     ecx,10
        call    process_pad
        lea     rsi,[r14+SYSTEM_PROCESS_NAME]
        call    copy_string
        dec     rdi
        mov     ecx,44
        call    process_pad
        mov     rax,[r14+SYSTEM_PROCESS_PRIVATE_KIB]
        call    format_decimal
        dec     rdi
        call    write_system_line
.advance:
        add     r14,SYSTEM_PROCESS_DETAILS_SIZE
        dec     r13d
        jmp     .next
.done:
        ret

process_name_matches:
        lodsb
        mov     dl,[rdi]
        inc     rdi
        cmp     al,dl
        jne     .fold
        test    al,al
        jnz     process_name_matches
        ret
.fold:
        or      al,32
        or      dl,32
        cmp     al,'a'
        jb      .mismatch
        cmp     al,'z'
        ja      .mismatch
        cmp     al,dl
        je      process_name_matches
        ret
.mismatch:
        or      al,1
        ret

; Pad to a byte column, keeping a separator for unusually long fields.
process_pad:
        lea     rax,[line]
        sub     rax,rdi
        add     ecx,eax
        mov     eax,1
        cmovle  ecx,eax
        mov     al,' '
        rep stosb
        ret

cmd_sleep:
        call    next_arg
        test    rax,rax
        jz      command_usage
        cmp     byte [rsi],0
        jne     command_usage
        mov     rsi,rax
        cmp     byte [rsi],0
        je      command_usage
        xor     ecx,ecx
.digit:
        lodsb
        test    al,al
        jz      .wait
        movzx   eax,al
        sub     eax,'0'
        cmp     eax,9
        ja      command_usage
        imul    rcx,10
        add     rcx,rax
        cmp     rcx,0x7fffffff
        ja      command_usage
        jmp     .digit
.wait:
        mov     rsi,rcx
        mov     edi,PROC_SLEEP
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      file_error
        ret

append_two_digits:
        xor     edx,edx
        mov     ecx,10
        div     ecx
        add     al,'0'
        stosb
        mov     eax,edx
        add     al,'0'
        stosb
        ret

write_system_line:
        mov     byte [rdi],10
        mov     byte [rdi+1],0
        lea     rsi,[line]
        jmp     write_z

date_label       db 'Date [dd.mm.yyyy]: ',0
time_label       db 'Time [hh:mm:ss]: ',0
uptime_label     db 'Uptime: ',0
uptime_days      db ' day(s), ',0
memory_total     db 'Total [KiB / MiB / %]: ',0
memory_free      db 'Free  [KiB / MiB / %]: ',0
memory_used      db 'Used  [KiB / MiB / %]: ',0
memory_fields:
        dq .total,ram_info+RAM_INFO_TOTAL_PAGES
        dq .free,ram_info+RAM_INFO_FREE_PAGES
        dq .faults,ram_info+RAM_INFO_FAULTS
        dq .heap,ram_info+RAM_INFO_HEAP_BYTES
        dq .available,ram_info+RAM_INFO_HEAP_FREE
        dq .blocks,ram_info+RAM_INFO_BLOCKS
        dq .free_blocks,ram_info+RAM_INFO_FREE_BLOCKS
        dq .largest_free,ram_info+RAM_INFO_LARGEST_FREE
        dq .largest_alloc,ram_info+RAM_INFO_LARGEST_ALLOC
        dq .switches,task_switches
.end:
.total          db 'Total pages: ',0
.free           db 'Free pages: ',0
.faults         db 'User page faults: ',0
.heap           db 'Kernel heap bytes: ',0
.available      db 'Free heap bytes: ',0
.blocks         db 'Heap blocks: ',0
.free_blocks    db 'Free heap blocks: ',0
.largest_free   db 'Largest free block (bytes): ',0
.largest_alloc  db 'Largest allocation (bytes): ',0
.switches       db 'Task switches: ',0
memory_separator db ' / ',0
process_heading  db 'PID       NAME                              RAM KiB',10,0
driver_heading   db 'Name',29 dup ' ','Class',7 dup ' ','Instances',10,0
driver_classes   dq .platform,.display,.input,.storage,.network,.audio,.usb,.serial
.platform       db 'Platform',0
.display        db 'Display',0
.input          db 'Input',0
.storage        db 'Storage',0
.network        db 'Network',0
.audio          db 'Audio',0
.usb            db 'USB',0
.serial         db 'Serial',0
