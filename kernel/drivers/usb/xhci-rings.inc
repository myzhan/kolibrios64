; Use 4 KiB scratchpad pages. DMA structures are embedded in the
; contiguous kernel image and scratchpad pages are individually allocated.
xhci_setup_dma:
        input_enter
        sub     rsp, 64
        lea     rcx, [xhci_dma_start]
        lea     rdx, [rsp + 32]
        call    mm_vmm_resolve
        mov     rdx, [rsp + 80]
        add     rsp, 64
        test    eax, eax
        jnz     .out
        lea     rax, [xhci_dma_start]
        sub     rdx, rax
        mov     [xhci_dma_delta], rdx
        mov     r15, rdx

        mov     eax, [r12 + XHCI_HCSPARAMS2]
        mov     esi, eax
        shr     esi, 27
        shr     eax, 16
        and     eax, 0x3e0
        or      esi, eax
        jz      .program
        lea     rdi, [xhci_scratch]
        lea     rax, [rdi + r15]
        mov     [xhci_dcbaa], rax
.scratch:
        call    pmm_alloc_page
        test    eax, eax
        jnz     .out
        mov     [rdi], rdx
        inc     dword [xhci_scratch_count]
        add     rdi, 8
        dec     esi
        jnz     .scratch

.program:
        lea     rax, [xhci_commands]
        add     rax, r15
        mov     [xhci_command_phys], rax
        mov     [xhci_commands + (XHCI_RING_TRBS - 1)*XHCI_TRB_BYTES], rax
        or      eax, 1                 ; Ring Cycle State
        mov     [r13 + XHCI_CRCR], eax
        shr     rax, 32
        mov     [r13 + XHCI_CRCR + 4], eax

        lea     rax, [xhci_dcbaa]
        add     rax, r15
        mov     [r13 + XHCI_DCBAAP], eax
        shr     rax, 32
        mov     [r13 + XHCI_DCBAAP + 4], eax

        ; Keep interrupts disabled while the boot-time consumer polls.
        mov     dword [r14 + XHCI_IMAN], 1
        mov     dword [r14 + XHCI_ERSTSZ], 1
        lea     rax, [xhci_events]
        add     rax, r15
        mov     [xhci_event_phys], rax
        mov     [xhci_erst], rax
        mov     dword [xhci_erst + 8], XHCI_RING_TRBS
        mov     [r14 + XHCI_ERDP], eax
        shr     rax, 32
        mov     [r14 + XHCI_ERDP + 4], eax
        sfence
        lea     rax, [xhci_erst]
        add     rax, r15
        mov     [r14 + XHCI_ERSTBA], eax
        shr     rax, 32
        mov     [r14 + XHCI_ERSTBA + 4], eax

        mov     eax, [xhci_slots]
        mov     [r13 + XHCI_CONFIG], eax
        xor     eax, eax
.out:
        input_leave
        ret

xhci_free_scratch:
        input_enter
        mov     esi, [xhci_scratch_count]
        lea     rdi, [xhci_scratch]
.free:
        test    esi, esi
        jz      .done
        mov     rcx, [rdi]
        call    pmm_free_page
        mov     qword [rdi], 0
        add     rdi, 8
        dec     esi
        jmp     .free
.done:
        mov     dword [xhci_scratch_count], 0
        input_leave
        ret

; RCX = parameter, EDX = status, R8D = control with Cycle clear.
; One command in flight. Return EAX = 0 and EDX = the completed slot ID,
; or EAX = -1 for timeout, a mismatched command, or an xHCI error.
xhci_command:
        input_enter
        call    xhci_command_submit
        mov     ecx,XHCI_TRB_COMPLETE
        xor     r8d,r8d
        xor     r9d,r9d
        call    xhci_wait_event
        input_leave
        ret

; Queue a command and return its physical TRB address in RDX.
xhci_command_submit:
        input_enter
        mov     eax, [xhci_command_index]
        shl     eax, 4
        mov     r15, [xhci_command_phys]
        add     r15, rax
        lea     rdi, [xhci_commands]
        add     rdi, rax
        mov     [rdi], rcx
        mov     [rdi + 8], edx
        mov     edx, [xhci_command_cycle]
        or      r8d, edx
        inc     dword [xhci_command_index]
        cmp     dword [xhci_command_index], XHCI_RING_TRBS - 1
        jb      .publish
        or      edx, (XHCI_TRB_LINK shl 10) or XHCI_TRB_TOGGLE
        mov     [rdi + XHCI_TRB_BYTES + 12], edx
        mov     dword [xhci_command_index], 0
        xor     dword [xhci_command_cycle], 1
.publish:
        sfence
        mov     [rdi + 12], r8d
        sfence
        mov     rax, [xhci_doorbells]
        mov     dword [rax], 0

        mov     rdx,r15
        input_leave
        ret

; RCX type, RDX TRB address, R8D slot, R9D endpoint. On success,
; EDX is the slot and ECX is the remaining length. Other events still
; reach the runtime input consumers while a storage command polls.
xhci_wait_event:
        input_enter
        mov     r15, rdx
        mov     r12d, ecx
        mov     r13d, r8d
        mov     ebp, r9d
        and     ebp,31
        and     r9d,XHCI_WAIT_SHORT_DATA or XHCI_WAIT_CONTROL_STALL
        mov     [rsp+32],r9d
        mov     dword [rsp+36],0
        lfence
        rdtsc
        shl     rdx, 32
        or      rax, rdx
        mov     r14, rax
        mov     ebx, 0x2000000
.poll:
        lfence
        rdtsc
        shl     rdx, 32
        or      rax, rdx
        sub     rax, r14
        cmp     rax, [xhci_tsc_hz]
        jae     .error
        dec     ebx
        jz      .error
        call    xhci_next_event
        test    eax, eax
        jz      .pause
        mov     eax, r9d
        shr     eax, 10
        and     eax, 0x3f
        cmp     eax, r12d
        jne     .other
        cmp     eax, XHCI_TRB_TRANSFER
        jne     .check
        mov     eax, r9d
        shr     eax, 24
        cmp     eax, r13d
        jne     .other
        mov     eax, r9d
        shr     eax, 16
        and     eax, 31
        cmp     eax, ebp
        jne     .other
.check:
        test    dword [rsp+32],XHCI_WAIT_CONTROL_STALL
        jz      .check_address
        mov     ecx,r8d
        shr     ecx,24
        cmp     ecx,XHCI_TRB_STALL
        jne     .check_address
        cmp     rdx,r15
        ja      .error
        lea     rcx,[r15-2*XHCI_TRB_BYTES]
        cmp     rdx,rcx
        jae     .stall
.check_address:
        cmp     rdx,r15
        je      .matched
        cmp     eax,XHCI_TRB_COMPLETE
        jne     .data_short
        cmp     rdx,[xhci_retire_trb]
        je      .other
        jmp     .error
.data_short:
        test    dword [rsp+32],XHCI_WAIT_SHORT_DATA
        je      .error
        lea     rax,[r15-XHCI_TRB_BYTES]
        cmp     rdx,rax
        jne     .error
        mov     eax,r8d
        shr     eax,24
        cmp     eax,XHCI_TRB_SHORT
        jne     .error
        and     r8d,0xffffff
        mov     [rsp+36],r8d
        jmp     .poll
.matched:
        mov     eax, r8d
        shr     eax, 24
        cmp     eax, XHCI_TRB_SUCCESS
        je      .ok
        cmp     ebp, 1
        jbe     .error
        cmp     eax, XHCI_TRB_STALL
        je      .stall
        cmp     eax, XHCI_TRB_SHORT
        jne     .error
.ok:
        mov     ecx, r8d
        and     ecx, 0xffffff
        or      ecx,[rsp+36]
        mov     edx, r9d
        shr     edx, 24
        xor     eax, eax
        jmp     .out
.other:
        call    xhci_dispatch_event
        jmp     .poll
.stall:
        mov     ecx, r8d
        and     ecx, 0xffffff
        mov     eax, XHCI_TRANSFER_STALL
        jmp     .out
.pause:
        pause
        jmp     .poll
.error:
        mov     eax, -1
        xor     edx, edx
.out:
        input_leave
        ret

; ZF = a completion is available. The BSP display deadline check must
; neither dequeue a TRB nor ring a doorbell in the interrupted task.
xhci_frame_ready:
        cmp     byte [xhci_online],1
        jne     .out
        mov     eax,[xhci_event_index]
        shl     eax,4
        mov     eax,[xhci_events+rax+12]
        and     eax,1
        cmp     eax,[xhci_event_cycle]
.out:
        ret

; Consume one event. EAX = 0 if empty, otherwise RDX parameter,
; R8D status, R9D control. Keep ERDP in sync while polling.
xhci_next_event:
        mov     eax, [xhci_event_index]
        shl     eax, 4
        lea     r10, [xhci_events]
        add     r10, rax
        mov     r9d, [r10 + 12]
        mov     ecx, r9d
        and     ecx, 1
        cmp     ecx, [xhci_event_cycle]
        jne     .empty
        lfence
        mov     rdx, [r10]
        mov     r8d, [r10 + 8]
        mov     eax, [xhci_event_index]
        inc     eax
        cmp     eax, XHCI_RING_TRBS
        jb      .dequeue
        xor     eax, eax
        xor     dword [xhci_event_cycle], 1
.dequeue:
        mov     [xhci_event_index], eax
        shl     eax, 4
        add     rax, [xhci_event_phys]
        or      eax, XHCI_EHB
        mov     r10, [xhci_runtime]
        mov     [r10 + XHCI_ERDP], eax
        shr     rax, 32
        mov     [r10 + XHCI_ERDP + 4], eax
        mov     eax, 1
        ret
.empty:
        xor     eax, eax
        ret
