; User-mode service registry. The BSP serializes transitions. No service
; receives a client's pointers or runs code in the kernel. A slot owns a
; single synchronous exchange, identified by a non-reusable request ID.
SERVICE_STARTING = 1
SERVICE_STOPPING = 2
SERVICE_IDLE = 3
SERVICE_QUEUED = 4
SERVICE_ACTIVE = 5
SERVICE_DONE = 6
SERVICE_TICKS = 500
virtual at 0
        service_pid dq ?
        service_state dd ?
        service_name rq 2
        align 8
        service_client dq ?
        service_result dq ?
        service_length dq ?
        service_packet rq DRIVER_REQUEST_SIZE/8
        SERVICE_BYTES = $
end virtual
service_prefix db '/SYS/DRIVERS/'
.end db 0
SERVICE_PREFIX_BYTES = service_prefix.end-service_prefix
service_stock_prefix db '/KOLIBRIOS/DRIVERS/',0

; RBP = exiting task. Clients recheck the lifetime PID after every yield.
service_process_exit:
        lea     rcx,[service_slots]
        mov     edx,DRIVER_SERVICE_LIMIT
        mov     rax,[rbp+task_pid]
.next:
        cmp     [rcx+service_pid],rax
        je      .clear
        add     rcx,SERVICE_BYTES
        dec     edx
        jnz     .next
        ret
.clear:
        mov     dword [rcx+service_state],0
        mov     qword [rcx+service_pid],0
        ret

; R12 = syscall frame. The first 32 bytes are always shadow space.
; Keep the request descriptor on the caller's own stack across yields.
service_syscall:
        app_enter
        sub     rsp,112
        mov     rbp,[app_task_running]
        mov     r15,[r12+CPU_FRAME_RDI]
        mov     rsi,[r12+CPU_FRAME_RSI]
        cmp     r15d,SYSTEM_DRIVER_INFO
        je      .info
        cmp     r15d,SYSTEM_DRIVER_CONTROL
        je      .io
        cmp     r15d,SYSTEM_DRIVER_UNLOAD
        je      .unload
        jb      .load
        lea     rax,[rbp+task_threads]
        cmp     [app_thread_running],rax
        jne     .denied
        mov     r14,[rbp+task_pid]
        call    .by_handle
        jc      .denied
        cmp     r15d,SYSTEM_DRIVER_REGISTER
        je      .register
        cmp     r15d,SYSTEM_DRIVER_RECEIVE
        je      .receive
        cmp     r15d,SYSTEM_DRIVER_POLL
        je      .receive
        jmp     .reply

.load:
        mov     rcx,rsi
        cmp     r15d,SYSTEM_DRIVER_LOAD_PATH
        je      .path
        mov     edx,16
        call    app_read_bounded_string
        test    eax,eax
        jnz     .signed
        lea     rdi,[fsys_path_buf]
        lea     rsi,[service_prefix]
        mov     ecx,SERVICE_PREFIX_BYTES
        rep movsb
        lea     rsi,[app_proc_buffer]
        jmp     .component
.path:
        call    fsys_copy_path_input
        test    eax,eax
        jnz     .signed
        lea     rdi,[service_prefix]
        call    .prefix
        jnc     .component
        lea     rdi,[service_stock_prefix]
        call    .prefix
        jc      .invalid
.component:
        mov     r8,rsi
        xor     ecx,ecx
.name:
        lodsb
        test    al,al
        jz      .extension
        cmp     al,'.'
        je      .extension
        cmp     al,'/'
        je      .directory
        cmp     al,'-'
        je      .valid
        cmp     al,'_'
        je      .valid
        movzx   edx,al
        sub     edx,'0'
        cmp     edx,9
        jbe     .valid
        mov     dl,al
        or      dl,32
        sub     dl,'a'
        cmp     dl,25
        ja      .invalid
.valid:
        inc     ecx
        cmp     ecx,255
        jbe     .name
        jmp     .invalid
.directory:
        cmp     r15d,SYSTEM_DRIVER_LOAD_PATH
        jne     .invalid
        test    ecx,ecx
        jnz     .component
        jmp     .invalid
.extension:
        test    ecx,ecx
        jz      .invalid
        cmp     ecx,15
        ja      .invalid
        cmp     r15d,SYSTEM_DRIVER_LOAD_PATH
        je      .explicit
        test    al,al
        jnz     .invalid
        mov     rsi,r8
        mov     edx,ecx
        rep movsb
        mov     ecx,edx
        mov     dword [rdi],'.SYS'
        mov     byte [rdi+4],0
        jmp     .save_name
.explicit:
        cmp     al,'.'
        jne     .invalid
        lea     rax,[fsys_path_buf+FS_PATH_MAX-4]
        cmp     rsi,rax
        ja      .invalid
        mov     eax,[rsi]
        or      eax,0x00202020
        cmp     eax,'dll'
        je      .save_name
        cmp     eax,'sys'
        jne     .invalid
.save_name:
        mov     qword [rsp+80],0
        mov     qword [rsp+88],0
        lea     rdi,[rsp+80]
        mov     rsi,r8
        rep movsb
        call    fsys_expand_system_dir
        test    eax,eax
        jnz     .signed
        jmp     .search

; Match a fixed uppercase root, leaving RSI at the first component.
.prefix:
        lea     rsi,[fsys_path_buf]
.byte:
        mov     dl,[rdi]
        inc     rdi
        test    dl,dl
        jz      .matched
        lodsb
        cmp     al,dl
        je      .byte
        cmp     dl,'/'
        je      .mismatch
        sub     al,32
        cmp     al,dl
        je      .byte
.mismatch:
        stc
        ret
.matched:
        clc
        ret
.search:
        lea     r13,[service_slots]
        xor     ebx,ebx
        mov     ecx,DRIVER_SERVICE_LIMIT
.scan:
        mov     r14,[r13+service_pid]
        test    r14,r14
        jnz     .compare
        mov     rbx,r13
        jmp     .advance
.compare:
        mov     rax,[rsp+80]
        cmp     [r13+service_name],rax
        jne     .advance
        mov     rax,[rsp+88]
        cmp     [r13+service_name+8],rax
        je      .await
.advance:
        add     r13,SERVICE_BYTES
        loop    .scan
        test    rbx,rbx
        jz      .full
        mov     r13,rbx
        ; Only a first load consumes the command line. The path and
        ; registry name are already saved apart from app_proc_buffer.
        xor     edx,edx
        cmp     r15d,SYSTEM_DRIVER_LOAD_PATH
        jne     .start
        mov     rcx,[r12+CPU_FRAME_RDX]
        test    rcx,rcx
        jz      .start
        call    app_read_argument
        test    eax,eax
        jnz     .signed
        lea     rdx,[app_proc_buffer]
.start:
        lea     rcx,[fsys_path_buf]
        xor     r8d,r8d
        xor     r9d,r9d
        mov     r10d,APP_START_SERVICE
        call    app_task_start_path
        test    rax,rax
        js      .out
        mov     r14,rax
        mov     [r13+service_pid],rax
        mov     rax,[rsp+80]
        mov     [r13+service_name],rax
        mov     rax,[rsp+88]
        mov     [r13+service_name+8],rax
        mov     dword [r13+service_state],SERVICE_STARTING
.await:
        mov     r15,[irq_tick_count]
.wait_start:
        cmp     [r13+service_pid],r14
        jne     .missing
        cmp     dword [r13+service_state],SERVICE_STOPPING
        je      .busy
        cmp     dword [r13+service_state],SERVICE_STARTING
        jne     .handle
        call    .pause
        jnc     .wait_start
        jmp     .abort

.register:
        cmp     dword [r13+service_state],SERVICE_STARTING
        jne     .busy
        mov     rcx,rsi
        mov     edx,16
        call    app_read_bounded_string
        test    eax,eax
        jnz     .signed
        lea     rsi,[app_proc_buffer]
        lea     rdi,[r13+service_name]
        mov     ecx,16
.match:
        lodsb
        scasb
        jne     .denied
        test    al,al
        loopnz  .match
        mov     dword [r13+service_state],SERVICE_IDLE
.handle:
        mov     rax,r14
        jmp     .out

; Return a consistent pair of links even when some services have not
; finished registering. The zero handle is the doubly linked list head.
.info:
        cmp     qword [r12+CPU_FRAME_R10],DRIVER_INFO_SIZE
        jb      .overflow
        lea     rdi,[rsp+32]
        xor     eax,eax
        mov     ecx,DRIVER_INFO_SIZE/8
        rep stosq
        mov     [rsp+32+DRIVER_INFO_HANDLE],rsi
        lea     r13,[service_slots]
        mov     ecx,DRIVER_SERVICE_LIMIT
        xor     ebx,ebx                  ; previous live handle
.item:
        cmp     dword [r13+service_state],SERVICE_IDLE
        jb      .more
        mov     rax,[r13+service_pid]
        cmp     rbx,rsi
        jne     .target
        mov     [rsp+32+DRIVER_INFO_NEXT],rax
.target:
        cmp     rax,rsi
        jne     .advance_item
        mov     [rsp+32+DRIVER_INFO_PREV],rbx
        mov     rdx,[r13+service_name]
        mov     [rsp+32+DRIVER_INFO_NAME],rdx
        mov     rdx,[r13+service_name+8]
        mov     [rsp+32+DRIVER_INFO_NAME+8],rdx
.advance_item:
        mov     rbx,rax
.more:
        add     r13,SERVICE_BYTES
        dec     ecx
        jnz     .item
        test    rsi,rsi
        jnz     .check_item
        mov     [rsp+32+DRIVER_INFO_PREV],rbx
        jmp     .copy_info
.check_item:
        cmp     byte [rsp+32+DRIVER_INFO_NAME],0
        je      .missing
.copy_info:
        mov     rcx,[r12+CPU_FRAME_RDX]
        mov     edx,DRIVER_INFO_SIZE
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .signed
        mov     rcx,[r12+CPU_FRAME_RDX]
        lea     rdx,[rsp+32]
        mov     r8d,DRIVER_INFO_SIZE
        call    fsys_copy_to_user
        jmp     .signed

.io:
        mov     qword [r12+CPU_FRAME_RDX],0
        mov     rcx,rsi
        lea     rdx,[rsp+32]
        mov     r8d,DRIVER_IO_SIZE
        call    app_copy_from_user
        test    eax,eax
        jnz     .signed
        mov     r14,[rsp+32+DRIVER_IO_HANDLE]
        call    .available
        jc      .signed
        cmp     qword [rsp+32+DRIVER_IO_INPUT_BYTES],DRIVER_IO_MAX
        ja      .overflow
        cmp     qword [rsp+32+DRIVER_IO_OUTPUT_BYTES],DRIVER_IO_MAX
        ja      .overflow
        mov     rcx,[rsp+32+DRIVER_IO_OUTPUT]
        mov     rdx,[rsp+32+DRIVER_IO_OUTPUT_BYTES]
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .signed
        mov     rcx,[rsp+32+DRIVER_IO_INPUT]
        lea     rdx,[r13+service_packet+DRIVER_REQUEST_DATA]
        mov     r8,[rsp+32+DRIVER_IO_INPUT_BYTES]
        call    app_copy_from_user
        test    eax,eax
        jnz     .signed
        mov     rax,[rsp+32+DRIVER_IO_CODE]
        mov     [r13+service_packet+DRIVER_REQUEST_CODE],rax
        mov     rax,[rsp+32+DRIVER_IO_INPUT_BYTES]
        mov     [r13+service_packet+DRIVER_REQUEST_INPUT_BYTES],rax
        mov     rax,[rsp+32+DRIVER_IO_OUTPUT_BYTES]
        mov     [r13+service_packet+DRIVER_REQUEST_OUTPUT_BYTES],rax
        mov     rax,[app_thread_running]
        mov     rax,[rax+thread_tid]
        mov     [r13+service_client],rax
        inc     qword [service_sequence]
        mov     rbx,[service_sequence]
        mov     [r13+service_packet+DRIVER_REQUEST_ID],rbx
        mov     dword [r13+service_state],SERVICE_QUEUED
        call    .wake
        mov     r15,[irq_tick_count]
.wait_result:
        cmp     [r13+service_pid],r14
        jne     .missing
        cmp     [r13+service_packet+DRIVER_REQUEST_ID],rbx
        jne     .missing
        cmp     dword [r13+service_state],SERVICE_DONE
        je      .result
        call    .pause
        jnc     .wait_result
        mov     dword [r13+service_state],SERVICE_IDLE
        jmp     .error
.result:
        mov     dword [r13+service_state],SERVICE_IDLE
        ; A sibling may have changed the destination while we slept.
        mov     rcx,[rsp+32+DRIVER_IO_OUTPUT]
        mov     rdx,[r13+service_length]
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .signed
        mov     rcx,[rsp+32+DRIVER_IO_OUTPUT]
        lea     rdx,[r13+service_packet+DRIVER_REQUEST_DATA]
        mov     r8,[r13+service_length]
        call    fsys_copy_to_user
        test    eax,eax
        jnz     .signed
        mov     rax,[r13+service_length]
        mov     [r12+CPU_FRAME_RDX],rax
        mov     rax,[r13+service_result]
        jmp     .out

.receive:
        cmp     dword [r13+service_state],SERVICE_STOPPING
        je      .missing
        cmp     dword [r13+service_state],SERVICE_QUEUED
        je      .deliver
        cmp     dword [r13+service_state],SERVICE_IDLE
        je      .sleep
        cmp     dword [r13+service_state],SERVICE_DONE
        jne     .busy
.sleep:
        cmp     r15d,SYSTEM_DRIVER_POLL
        je      .ok
        mov     rax,[app_thread_running]
        mov     byte [rax+thread_blocked],APP_THREAD_LINK_WAIT
        call    app_task_yield
        jmp     .receive
.deliver:
        mov     rbx,[r13+service_packet+DRIVER_REQUEST_INPUT_BYTES]
        add     rbx,DRIVER_REQUEST_DATA
        cmp     [r12+CPU_FRAME_RDX],rbx
        jb      .overflow
        mov     rcx,rsi
        mov     rdx,rbx
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .signed
        mov     rcx,rsi
        lea     rdx,[r13+service_packet]
        mov     r8,rbx
        call    fsys_copy_to_user
        test    eax,eax
        jnz     .signed
        mov     dword [r13+service_state],SERVICE_ACTIVE
        mov     rdx,[r13+service_client]
        mov     [r12+CPU_FRAME_RDX],rdx
        mov     rax,rbx
        jmp     .out
.reply:
        cmp     dword [r13+service_state],SERVICE_ACTIVE
        jne     .missing
        cmp     [r13+service_packet+DRIVER_REQUEST_ID],rsi
        jne     .missing
        mov     rbx,[r12+CPU_FRAME_R8]
        cmp     rbx,[r13+service_packet+DRIVER_REQUEST_OUTPUT_BYTES]
        ja      .overflow
        mov     rcx,[r12+CPU_FRAME_R10]
        lea     rdx,[r13+service_packet+DRIVER_REQUEST_DATA]
        mov     r8,rbx
        call    app_copy_from_user
        test    eax,eax
        jnz     .signed
        mov     [r13+service_length],rbx
        mov     rax,[r12+CPU_FRAME_RDX]
        mov     [r13+service_result],rax
        mov     dword [r13+service_state],SERVICE_DONE
        jmp     .ok

.unload:
        mov     r14,rsi
        call    .available
        jc      .signed
        mov     dword [r13+service_state],SERVICE_STOPPING
        call    .wake
        mov     r15,[irq_tick_count]
.wait_stop:
        cmp     [r13+service_pid],r14
        jne     .ok
        call    .pause
        jnc     .wait_stop
.abort:
        mov     rcx,r14
        call    app_task_lookup
        test    rax,rax
        jz      .error
        mov     byte [rax+window_close],1
.error:
        mov     eax,APP_EIO
        jmp     .signed
.invalid:
        mov     eax,APP_EINVAL
        jmp     .signed
.overflow:
        mov     eax,FS_EOVERFLOW
        jmp     .signed
.full:
        mov     eax,APP_ENOMEM
        jmp     .signed
.denied:
        mov     eax,APP_EPERM
        jmp     .signed
.busy:
        mov     eax,FS_EBUSY
        jmp     .signed
.missing:
        mov     eax,APP_ENOENT
.signed:
        cdqe
        jmp     .out
.ok:
        xor     eax,eax
.out:
        add     rsp,112
        app_leave
        ret

; Services sleep without polling. Clients wait at most one tick between
; checks so exited, malformed or unresponsive servers cannot strand them.
.wake:
        sub     rsp,40
        mov     rcx,r14
        call    app_task_lookup
        test    rax,rax
        jz      .awake
        cmp     byte [rax+task_threads+thread_blocked],APP_THREAD_LINK_WAIT
        jne     .awake
        mov     byte [rax+task_threads+thread_blocked],0
.awake:
        add     rsp,40
        ret
.pause:
        sub     rsp,40
        mov     rax,[irq_tick_count]
        sub     rax,r15
        cmp     rax,SERVICE_TICKS
        jae     .timeout
        mov     rax,[irq_tick_count]
        inc     rax
        mov     rcx,[app_thread_running]
        mov     [rcx+thread_wake],rax
        call    app_task_yield
        add     rsp,40
        clc
        ret
.timeout:
        add     rsp,40
        stc
        ret

.available:
        sub     rsp,40
        call    .by_handle
        jc      .absent
        cmp     [rbp+task_pid],r14
        je      .occupied
        cmp     dword [r13+service_state],SERVICE_IDLE
        je      .ready
        jb      .occupied
        ; A client may have been terminated during its syscall.
        mov     rcx,[r13+service_client]
        call    app_thread_lookup
        test    rax,rax
        jnz     .occupied
        mov     dword [r13+service_state],SERVICE_IDLE
.ready:
        add     rsp,40
        clc
        ret
.absent:
        mov     eax,APP_ENOENT
        jmp     .rejected
.occupied:
        mov     eax,FS_EBUSY
.rejected:
        add     rsp,40
        stc
        ret
.by_handle:
        test    r14,r14
        jz      .none
        lea     r13,[service_slots]
        mov     ecx,DRIVER_SERVICE_LIMIT
.lookup:
        cmp     [r13+service_pid],r14
        je      .found
        add     r13,SERVICE_BYTES
        dec     ecx
        jnz     .lookup
.none:
        stc
        ret
.found:
        clc
        ret
