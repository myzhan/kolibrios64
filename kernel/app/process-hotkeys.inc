; Keep subscriptions with the process. Task startup clears both tables,
; and non-live slots neither consume capacity nor intercept input.
app_process_hotkey:
        mov     r14,[r12+CPU_FRAME_RSI]
        cmp     r14,0x1ff
        ja      app_h_process.invalid
        mov     rdx,[r12+CPU_FRAME_RDX]
        cmp     rdx,0xfff
        ja      app_h_process.invalid
        ; Encode each predicate as a mask over none/left/right/both.
        mov     ecx,16
.encode:
        mov     eax,edx
        and     eax,15
        cmp     eax,4
        ja      app_h_process.invalid
        movzx   eax,byte [app_hotkey_masks+rax]
        shl     eax,cl
        or      r14d,eax
        shr     edx,4
        add     ecx,4
        cmp     ecx,28
        jb      .encode
        mov     ecx,[rbp+task_hotkey_count]
.lookup:
        test    ecx,ecx
        jz      .add
        dec     ecx
        cmp     [rbp+task_hotkeys+rcx*4],r14d
        jne     .lookup
        cmp     qword [r12+CPU_FRAME_RDI],PROCESS_HOTKEY_REGISTER
        je      app_h_process.ok
        dec     dword [rbp+task_hotkey_count]
        mov     edx,[rbp+task_hotkey_count]
        mov     eax,[rbp+task_hotkeys+rdx*4]
        mov     [rbp+task_hotkeys+rcx*4],eax
        jmp     app_h_process.ok
.add:
        cmp     qword [r12+CPU_FRAME_RDI],PROCESS_HOTKEY_UNREGISTER
        je      app_h_process.missing
        lea     rdi,[app_task_slots]
        mov     ecx,APP_PROCESS_LIMIT
        xor     edx,edx
.count:
        cmp     byte [rdi+task_status],APP_TASK_LIVE
        jne     .advance
        add     edx,[rdi+task_hotkey_count]
.advance:
        add     rdi,APP_TASK_SIZE
        loop    .count
        cmp     edx,PROCESS_HOTKEY_LIMIT
        jae     .full
        mov     eax,[rbp+task_hotkey_count]
        mov     [rbp+task_hotkeys+rax*4],r14d
        inc     dword [rbp+task_hotkey_count]
        jmp     app_h_process.ok
.full:
        mov     eax,APP_ENOMEM
        jmp     app_h_process.signed

app_hotkey_masks db 1,6,8,2,4

; BSP keyboard path, interrupts off. Preserve input registers and set CF
; if any subscription claimed this edge. One delivery per matching task
; even for overlapping generic and side-specific registrations.
app_hotkey_modifier:
        push    rax
        xor     eax,eax
        jmp     app_hotkey_key.dispatch
app_hotkey_key:
        push    rax
        mov     eax,r10d
.dispatch:
        push    rcx
        push    rdx
        push    rbx
        push    rsi
        push    rdi
        push    r11
        mov     edi,[desktop_hotkey_mods]
        mov     edx,edi
        shl     edx,16
        or      eax,edx
        xor     edx,edx
        mov     ecx,16
.predicate:
        mov     ebx,edi
        and     ebx,3
        add     ebx,ecx
        bts     edx,ebx
        shr     edi,2
        add     ecx,4
        cmp     ecx,28
        jb      .predicate
        lea     rsi,[app_task_slots]
        mov     edi,APP_PROCESS_LIMIT
        xor     r11d,r11d
.task:
        cmp     byte [rsi+task_status],APP_TASK_LIVE
        jne     .next
        mov     ecx,[rsi+task_hotkey_count]
.scan:
        test    ecx,ecx
        jz      .next
        dec     ecx
        mov     ebx,[rsi+task_hotkeys+rcx*4]
        cmp     bx,ax
        jne     .scan
        and     ebx,edx
        cmp     ebx,edx
        jne     .scan
        mov     r11d,1
        mov     ecx,[rsi+task_hotkey_head]
        mov     ebx,[rsi+task_hotkey_used]
        cmp     ebx,PROCESS_HOTKEY_QUEUE
        jb      .append
        ; Full FIFO: overwrite the oldest item and advance the head.
        lea     ebx,[rcx+1]
        cmp     ebx,PROCESS_HOTKEY_QUEUE
        jb      .head
        xor     ebx,ebx
.head:
        mov     [rsi+task_hotkey_head],ebx
        jmp     .store
.append:
        inc     dword [rsi+task_hotkey_used]
        add     ecx,ebx
        cmp     ecx,PROCESS_HOTKEY_QUEUE
        jb      .store
        sub     ecx,PROCESS_HOTKEY_QUEUE
.store:
        mov     [rsi+task_hotkey_fifo+rcx*4],eax
        ; Grant only the registered Ctrl+Alt+V subscriber a short-lived
        ; paste into the window that owned focus at the physical make.
        cmp     ax,47
        jne     .next
        test    eax,3 shl 16
        jnz     .next
        test    eax,12 shl 16
        jz      .next
        test    eax,48 shl 16
        jz      .next
        mov     rbx,[app_window_front]
        test    rbx,rbx
        jz      .next
        mov     [app_paste_target],rbx
        mov     rbx,[rsi+task_pid]
        mov     [app_paste_owner],rbx
        mov     rbx,[irq_tick_count]
        mov     [app_paste_tick],rbx
.next:
        add     rsi,APP_TASK_SIZE
        dec     edi
        jnz     .task
        bt      r11d,0
        pop     r11
        pop     rdi
        pop     rsi
        pop     rbx
        pop     rdx
        pop     rcx
        pop     rax
        ret
