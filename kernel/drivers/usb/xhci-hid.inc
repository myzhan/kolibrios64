; Multiple HID interfaces share a slot but own independent transfer rings.
XHCI_HID_CANDIDATE_SIZE = 32
XHCI_HID_REPORT_CANDIDATES = 15
XHCI_CAND_DCI      = 0
XHCI_CAND_PACKET   = 4
XHCI_CAND_INTERVAL = 8
XHCI_CAND_IFACE    = 12
XHCI_CAND_REPORT_ONLY = 16
XHCI_CAND_LAYOUT   = 20
XHCI_CAND_DESC_LENGTH = 24

XHCI_POINTER_LIMIT = 4
XHCI_KEYBOARD_LIMIT = 4
XHCI_MEDIA_LIMIT = 4
XHCI_MEDIA_FIRST = XHCI_KEYBOARD_LIMIT + XHCI_POINTER_LIMIT
XHCI_HID_ENDPOINTS = XHCI_MEDIA_FIRST + XHCI_MEDIA_LIMIT
XHCI_MEDIA_KEYS = 80
XHCI_HID_ENDPOINT_SIZE = 144
XHCI_HID_FAULT = 84
XHCI_HID_RETRIED = 85
XHCI_HID_CONTROL = 120
; One EP0 producer per device slot, shared by all interfaces.
HID_CTL_DEVICE = 0
HID_CTL_CURSOR = 8
HID_CTL_STRIDE = 16
HID_CTL_STATE = 20
HID_CTL_DEADLINE = 24
HID_CTL_SIZE = 32
HID_CTL_READY = 0
HID_CTL_LED = 1
HID_CTL_STALLED = 2
HID_CTL_BLOCKED = 3
XHCI_TRB_TRANSACTION_ERROR = 4
XHCI_POINTER_BASE = XHCI_KEYBOARD_LIMIT * XHCI_HID_ENDPOINT_SIZE
; Composite reports share a ring. Keyboard output may remain in flight
; while a pointer report updates buttons or digitizer state.
KBD_IFACE = 128
KBD_LED_DATA = 132
KBD_LED_SENT = 133
KBD_LED_FAILED = 134
KBD_LED_PENDING = 136
assert KBD_LED_PENDING + 8 <= XHCI_HID_ENDPOINT_SIZE
XHCI_HID_POINTER = 135
KBD_KEYS = 104
assert KBD_KEYS + 16 <= XHCI_HID_ENDPOINT_SIZE
KBD_REPEAT_AT = 88
KBD_REPEAT_SCAN = 96
KBD_LED_NEXT = 100                    ; next output ID, zero starts a new snapshot
assert KBD_LED_NEXT + 1 <= KBD_KEYS
XHCI_HID_BUTTONS = 36
XHCI_HID_DIGITIZER = 40
XHCI_HID_SEEN = 76
assert XHCI_HID_DIGITIZER + HID_DIGITIZER_STATE_BYTES <= XHCI_HID_SEEN
XHCI_HID_SLOT      = 0
XHCI_HID_DCI       = 4
XHCI_HID_RING_OWNER = 8
XHCI_HID_INDEX     = 12
XHCI_HID_CYCLE     = 16
XHCI_HID_LENGTH    = 20
XHCI_HID_PENDING   = 24
XHCI_HID_LAYOUT    = 32
XHCI_HID_TRBS      = 16
XHCI_HID_REPORT    = XHCI_HID_TRBS * XHCI_TRB_BYTES

XHCI_TRB_NORMAL    = 1
XHCI_TRB_CONFIGURE = 12
XHCI_TRB_PORT_EVENT = 34
XHCI_TRB_SHORT     = 13
USB_DESC_ENDPOINT  = 5
USB_SET_CONFIG     = 9 shl 8
USB_SET_IDLE       = (10 shl 8) or 0x21
USB_SET_BOOT       = (11 shl 8) or 0x21

; ECX..EDX (exclusive) is a bank of interrupt rings. Reserve neither
; a live/retiring ring nor one already selected by another interface.
; Return ECX = absolute ring index and RAX = candidate, zero on exhaustion.
xhci_hid_find_free:
        imul    r8d,ecx,XHCI_HID_ENDPOINT_SIZE
        lea     rax,[xhci_hid_endpoints]
        add     r8,rax
        imul    r10d,ecx,XHCI_HID_CANDIDATE_SIZE
        lea     rax,[xhci_hid_candidates]
        add     rax,r10
.next:
        cmp     dword [r8+XHCI_HID_RING_OWNER],0
        jne     .skip
        cmp     dword [rax+XHCI_CAND_DCI],0
        je      .out
.skip:
        add     r8,XHCI_HID_ENDPOINT_SIZE
        add     rax,XHCI_HID_CANDIDATE_SIZE
        inc     ecx
        cmp     ecx,edx
        jb      .next
        xor     eax,eax
.out:
        ret

; Configuration descriptor is already length-checked by enumeration.
; Collect interrupt IN endpoints for alternate zero HID interfaces.
; Prefer a Boot pointer over a report-only interface on the same device.
xhci_hid_candidates_read:
        input_enter
        mov     dword [xhci_hid_report_count],0
        xor     eax, eax
        xor     r13d,r13d               ; unique interrupt IN endpoint addresses
        lea     rdi,[xhci_hid_configured]
        mov     ecx,XHCI_HID_ENDPOINTS
        rep stosb
        mov     ecx, (XHCI_HID_ENDPOINTS * XHCI_HID_CANDIDATE_SIZE) / 8
        lea     rdi, [xhci_hid_candidates]
        rep stosq
        movzx   r12d, word [xhci_descriptor + 2]
        lea     rsi, [xhci_descriptor]
        add     r12, rsi
        add     rsi, 9
        xor     edi, edi
.next:
        cmp     rsi, r12
        jae     .out
        movzx   ebp, byte [rsi]
        movzx   eax, byte [rsi + 1]
        cmp     eax, USB_DESCRIPTOR_INTERFACE
        jne     .endpoint
        xor     edi, edi
        cmp     byte [rsi + 3], 0
        jne     .advance
        cmp     byte [rsi + 5], 3       ; HID interface
        jne     .advance
        ; Only the two defined Boot protocols have a fixed layout.
        ; Other HID interfaces must prove their layout via a report.
        cmp     byte [rsi + 6],1
        jne     .collect_report
        xor     r9d,r9d
        xor     ecx,ecx
        mov     edx,XHCI_KEYBOARD_LIMIT
        cmp     byte [rsi+7],1
        je      .boot
        cmp     byte [rsi+7],2
        jne     .collect_report
        mov     ecx,XHCI_KEYBOARD_LIMIT
        mov     edx,XHCI_MEDIA_FIRST
.boot:
        call    xhci_hid_find_free
        mov     rdi,rax
        test    rdi,rdi
        jz      .advance
        jmp     .candidate
.collect_report:
        mov     r9d,1
        mov     eax,[xhci_hid_report_count]
        cmp     eax,XHCI_HID_REPORT_CANDIDATES
        jae     .advance
        imul    eax,XHCI_HID_CANDIDATE_SIZE
        lea     rdi,[xhci_hid_report_candidates]
        add     rdi,rax
.candidate:
        movzx   eax, byte [rsi + 2]
        mov     [rdi + XHCI_CAND_IFACE], eax
        mov     [rdi + XHCI_CAND_REPORT_ONLY],r9d
        mov     dword [rdi + XHCI_CAND_DESC_LENGTH],0
        jmp     .advance
.endpoint:
        cmp     eax,0x21                ; HID descriptor on this interface
        jne     .check_endpoint
        test    rdi,rdi
        jz      .advance
        cmp     ebp,9
        jb      .advance
        ; Validate the entire subordinate descriptor list before
        ; looking for Report. A Physical descriptor can precede it.
        movzx   ecx,byte [rsi+5]
        test    ecx,ecx
        jz      .advance
        lea     eax,[rcx+rcx*2+6]
        cmp     eax,ebp
        ja      .advance
        lea     rdx,[rsi+6]
.subdescriptor:
        cmp     byte [rdx],0x22
        je      .report
        add     rdx,3
        dec     ecx
        jnz     .subdescriptor
        jmp     .advance
.report:
        movzx   eax,word [rdx+1]
        cmp     eax,4096
        ja      .advance
        mov     [rdi + XHCI_CAND_DESC_LENGTH],eax
        jmp     .advance
.check_endpoint:
        cmp     eax, USB_DESC_ENDPOINT
        jne     .advance
        test    rdi, rdi
        jz      .advance
        cmp     ebp, 7
        jb      .advance
        movzx   eax, byte [rsi + 3]
        and     eax, 3
        cmp     eax, 3
        jne     .advance
        movzx   eax, byte [rsi + 2]
        test    al, 0x80
        jz      .advance
        and     eax, 15
        jz      .advance
        movzx   edx, word [rsi + 4]
        cmp     edx, 8
        jb      .small
        cmp     edx, 1024
        ja      .advance
        jmp     .interval
.small:
        lea     rcx,[xhci_hid_candidates+XHCI_KEYBOARD_LIMIT*XHCI_HID_CANDIDATE_SIZE]
        cmp     rdi,rcx
        jb      .advance
        test    edx,edx
        jz      .advance
        cmp     dword [rdi + XHCI_CAND_REPORT_ONLY],0
        jne     .interval
        cmp     edx,3
        jb      .advance
.interval:
        movzx   ecx, byte [rsi + 6]
        test    ecx, ecx
        jz      .advance
        cmp     r14d, 3
        jae     .microframes
        shl     ecx, 3
        bsr     ecx, ecx
        jmp     .save
.microframes:
        cmp     ecx, 16
        ja      .advance
        dec     ecx
.save:
        bt      r13d,eax
        jc      .clear
        cmp     dword [rdi + XHCI_CAND_REPORT_ONLY],0
        je      .save_endpoint
        cmp     dword [rdi + XHCI_CAND_DESC_LENGTH],0
        je      .clear
        inc     dword [xhci_hid_report_count]
.save_endpoint:
        bts     r13d,eax
        lea     eax, [eax*2 + 1]
        mov     [rdi + XHCI_CAND_DCI], eax
        mov     [rdi + XHCI_CAND_PACKET], edx
        mov     [rdi + XHCI_CAND_INTERVAL], ecx
.clear:
        xor     edi, edi
.advance:
        add     rsi, rbp
        jmp     .next
.out:
        input_leave
        ret

; Use a provisional ring only when the device has no Boot interfaces.
; Report descriptors are read after SET_CONFIGURATION, before polling.
XHCI_HID_CONTROL_FAILED = -2
xhci_hid_attach:
        input_enter
        call    xhci_hid_candidates_read
        xor     r12d,r12d
        lea     rsi,[xhci_hid_candidates]
        mov     ecx,XHCI_HID_ENDPOINTS
.boot_candidates:
        cmp     dword [rsi+XHCI_CAND_DCI],0
        jne     .initial
        add     rsi,XHCI_HID_CANDIDATE_SIZE
        loop    .boot_candidates
        cmp     dword [xhci_hid_report_count],0
        je      .unused
        mov     ecx,XHCI_KEYBOARD_LIMIT
        mov     edx,XHCI_HID_ENDPOINTS
        call    xhci_hid_find_free
        test    rax,rax
        jnz     .provisional
        xor     ecx,ecx
        mov     edx,XHCI_KEYBOARD_LIMIT
        call    xhci_hid_find_free
        test    rax,rax
        jz      .unused
.provisional:
        mov     r12,rax
        mov     rdi,rax
        lea     rsi,[xhci_hid_report_candidates]
        mov     ecx,XHCI_HID_CANDIDATE_SIZE / 8
        rep movsq
.initial:
        movzx   eax, byte [xhci_descriptor + 5]
        test    eax, eax
        jz      .unused
        mov     ebp, eax                ; bConfigurationValue
        call    xhci_hid_commit
        test    eax,eax
        jnz     .unused
        mov     ecx, ebp
        shl     ecx, 16
        or      ecx, USB_SET_CONFIG
        mov     r8d, r15d
        call    xhci_control_request
        test    eax, eax
        jnz     .control_failed

        mov     r13d,[xhci_hid_report_count]
        test    r13d,r13d
        jz      .protocol_start
        test    r12,r12
        jz      .reports
        mov     dword [r12+XHCI_CAND_DCI],0
.reports:
        lea     rsi,[xhci_hid_report_candidates]
.probe_report:
        call    xhci_hid_read_pointer_report
        test    eax,eax
        js      .control_failed
        and     eax,7                   ; report-only auxiliary controls are usable
        mov     r14d,eax
        test    eax,1
        jz      .try_keyboard
        mov     ecx,XHCI_KEYBOARD_LIMIT
        mov     edx,XHCI_MEDIA_FIRST
        call    xhci_hid_find_free
.pointer_result:
        test    rax,rax
        jnz     .select_report
.try_keyboard:
        test    r14d,4
        jz      .try_media
        xor     ecx,ecx
        mov     edx,XHCI_KEYBOARD_LIMIT
        call    xhci_hid_find_free
        test    rax,rax
        jnz     .select_report
.try_media:
        and     r14d,2
        jz      .next_report
        mov     ecx,XHCI_MEDIA_FIRST
        mov     edx,XHCI_HID_ENDPOINTS
        call    xhci_hid_find_free
        test    rax,rax
        jz      .next_report
.select_report:
        mov     rdi,rax
        mov     [rsi+XHCI_CAND_LAYOUT],r14d
        call    xhci_save_report_layout
        test    eax,eax
        jnz     .next_report
        push    rsi
        mov     ecx,XHCI_HID_CANDIDATE_SIZE / 8
        rep movsq
        pop     rsi
.next_report:
        add     rsi,XHCI_HID_CANDIDATE_SIZE
        dec     r13d
        jnz     .probe_report
        call    xhci_hid_commit
        test    eax,eax
        jnz     .unused

.protocol_start:
        lea     rsi, [xhci_hid_candidates]
        xor     edi, edi
        xor     r13d, r13d              ; unpolled endpoints to drop
.protocol:
        cmp     dword [rsi + XHCI_CAND_DCI], 0
        je      .protocol_next
        cmp     dword [rsi + XHCI_CAND_REPORT_ONLY],0
        jne     .protocol_next          ; report-only HID has no SET_PROTOCOL
        call    xhci_hid_read_pointer_report
        test    eax,eax
        js      .control_failed
        cmp     edi,XHCI_KEYBOARD_LIMIT
        jae     .pointer_layout
        ; Preserve pointer and Consumer reports on a Boot keyboard
        ; when its keyboard collection can also run in Report mode.
        test    eax,4
        jz      .boot_protocol
        jmp     .save_layout
.pointer_layout:
        ; Do not trade a Boot mouse's X/Y motion for just side buttons
        ; or scrolling when the main Report collection was unusable.
        test    eax,8
        jnz     .boot_protocol
        test    eax,1
        jz      .boot_protocol
.save_layout:
        and     eax,7
        mov     [rsi + XHCI_CAND_LAYOUT],eax
        mov     ecx,edi
        call    xhci_save_report_layout
        test    eax,eax
        jz      .boot_protocol
        mov     dword [rsi + XHCI_CAND_LAYOUT],0
.boot_protocol:
        ; Track the requested protocol separately from the saved layout.
        ; R14D survives control transfers, including EP0 stall recovery.
        mov     r14d,[rsi+XHCI_CAND_LAYOUT]
        cmp     r14d,4
        jne     .choose_protocol
        push    rsi
        push    rdi
        lea     rdi,[xhci_report_scratch]
        call    hid_keyboard_extended
        pop     rdi
        pop     rsi
        mov     r14d,eax
.choose_protocol:
        mov     ecx, [rsi + XHCI_CAND_IFACE]
        shl     rcx, 32
        or      rcx, USB_SET_BOOT
        test    r14d,r14d
        jz      .set_protocol
        bts     rcx,16                  ; SET_PROTOCOL(report)
.set_protocol:
        call    xhci_hid_optional
        test    eax, eax
        js      .control_failed
        jnz     .protocol_stalled
        test    r14d,r14d
        jnz     .protocol_next
        jmp     .use_boot
.protocol_stalled:
        cmp     dword [rsi + XHCI_CAND_LAYOUT], 0
        je      .drop_protocol
        test    r14d,r14d
        jz      .protocol_next          ; Boot stalled, keep default Report mode
        ; The device rejected SET_PROTOCOL(report). Try Boot explicitly.
        ; If that request also stalls, its validated report descriptor still
        ; describes the default mode after USB reset.
        mov     ecx, [rsi + XHCI_CAND_IFACE]
        shl     rcx, 32
        or      rcx, USB_SET_BOOT
        call    xhci_hid_optional
        test    eax, eax
        js      .control_failed
        jnz     .protocol_next
.use_boot:
        mov     dword [rsi + XHCI_CAND_LAYOUT], 0
        jmp     .protocol_next
.drop_protocol:
        ; This profile has no decoder for the default report mode. Its
        ; failure must not strand a usable sibling on the same slot.
        xor     eax, eax
        xchg    eax, [rsi + XHCI_CAND_DCI]
        bts     r13d, eax
.protocol_next:
        add     rsi, XHCI_HID_CANDIDATE_SIZE
        inc     edi
        cmp     edi,XHCI_MEDIA_FIRST
        jb      .protocol
        test    r13d, r13d
        jz      .published_contexts
        call    xhci_hid_commit
        test    eax,eax
        jnz     .unused

.published_contexts:
        lea     rsi, [xhci_hid_candidates]
        imul    eax,r15d,HID_CTL_SIZE
        lea     r14,[xhci_hid_controls]
        add     r14,rax
        mov     rax,[xhci_current_device]
        mov     [r14+HID_CTL_DEVICE],rax
        mov     rax,[xhci_control_index]
        mov     [r14+HID_CTL_CURSOR],rax
        mov     [r14+HID_CTL_STRIDE],ebx
        mov     dword [r14+HID_CTL_STATE],HID_CTL_READY
        xor     edi, edi
.publish:
        mov     eax, [rsi + XHCI_CAND_DCI]
        test    eax, eax
        jz      .publish_next
        lea     r12,[xhci_hid_endpoints]
        imul    ecx,edi,XHCI_HID_ENDPOINT_SIZE
        add     r12,rcx
        mov     [r12 + XHCI_HID_DCI], eax
        mov     [r12 + XHCI_HID_SLOT], r15d
        mov     [r12 + XHCI_HID_RING_OWNER],r15d
        mov     dword [r12 + XHCI_HID_CYCLE], 1
        mov     dword [r12 + XHCI_HID_INDEX],0
        mov     qword [r12 + XHCI_HID_PENDING],0
        mov     eax, [rsi + XHCI_CAND_LAYOUT]
        mov     [r12 + XHCI_HID_LAYOUT], eax
        push    rdi
        lea     rdi,[r12+XHCI_HID_BUTTONS]
        mov     ecx,(XHCI_HID_ENDPOINT_SIZE-XHCI_HID_BUTTONS)/4
        xor     eax,eax
        rep stosd
        pop     rdi
        mov     [r12+XHCI_HID_CONTROL],r14
        mov     eax,[r12+XHCI_HID_LAYOUT]
        test    eax,eax
        jz      .boot_length
        mov     eax,[rsi + XHCI_CAND_PACKET]
        jmp     .length
.boot_length:
        mov     eax,[rsi + XHCI_CAND_PACKET]
        mov     edx,8
        cmp     eax,edx
        cmova   eax,edx
.length:
        mov     [r12 + XHCI_HID_LENGTH], eax
        mov     eax,[r12+XHCI_HID_LAYOUT]
        test    eax,eax
        jnz     .report_profile
        cmp     edi,XHCI_KEYBOARD_LIMIT
        jb      .publish_keyboard
        jmp     .publish_pointer
.report_profile:
        test    eax,1
        jz      .check_keyboard
.publish_pointer:
if defined K64_USB_DIAG
        mov     byte [r12+XHCI_HID_SEEN],0
end if
        mov     byte [r12+XHCI_HID_POINTER],1
        or      byte [xhci_host_devices],2
.check_keyboard:
        test    eax,4
        jz      .publish_next
.publish_keyboard:
        or      byte [xhci_host_devices],1
        mov     eax,[rsi + XHCI_CAND_IFACE]
        mov     [r12+KBD_IFACE],eax
        mov     byte [r12+KBD_LED_SENT],-1
        mov     byte [r12+KBD_LED_FAILED],0
        mov     byte [r12+KBD_LED_NEXT],0
.publish_next:
        add     rsi, XHCI_HID_CANDIDATE_SIZE
        inc     edi
        cmp     edi,XHCI_HID_ENDPOINTS
        jb      .publish
        call    xhci_merge_devices
        inc     dword [xhci_retained_slots]
        xor     eax, eax
        jmp     .out
; Distinguish a failed EP0 transfer from an unsupported interface.
; Nothing is published until all control transfers have completed.
.control_failed:
        mov     eax,XHCI_HID_CONTROL_FAILED
        jmp     .out
.unused:
        mov     eax, -1
.out:
        input_leave
        ret

; Compare each ring to its last configured DCI. Reassigning a DCI
; to another ring requires both Drop and Add in the same command.
xhci_hid_commit:
        lea     r10,[xhci_hid_configured]
        lea     r11,[xhci_hid_candidates]
        xor     ecx,ecx
        xor     edx,edx
        xor     r8d,r8d
        xor     r9d,r9d
.next:
        mov     eax,[r11+XHCI_CAND_DCI]
        or      r9d,eax
        cmp     al,[r10+rcx]
        je      .advance
        xchg    al,[r10+rcx]
        test    al,al
        jz      .add
        bts     edx,eax
.add:
        cmp     byte [r10+rcx],0
        je      .advance
        bts     r8d,ecx
.advance:
        add     r11,XHCI_HID_CANDIDATE_SIZE
        inc     ecx
        cmp     ecx,XHCI_HID_ENDPOINTS
        jb      .next
        mov     eax,-1
        test    r9d,r9d
        jz      .out
        mov     eax,r8d
        or      eax,edx
        jnz     xhci_hid_configure_candidates
.out:
        ret

; EBX = hardware context size, R15D = slot. EDX = drop flags,
; R8D = mask of rings to add. Unchanged contexts are left intact.
xhci_hid_configure_candidates:
        input_enter
        mov     ebp,edx
        mov     r13d,r8d
        lea     rdi, [xhci_input_ctx]
        xor     eax, eax
        mov     ecx, 4096 / 8
        rep stosq
        lea     r12, [xhci_input_ctx]
        mov     [r12], ebp
        mov     rax, [xhci_current_device]
        mov     edx, [rax]
        and     edx, not (31 shl 27)
        mov     [r12 + rbx], edx
        mov     edx, [rax + 4]
        mov     [r12 + rbx + 4], edx
        mov     edx, [rax + 8]
        mov     [r12 + rbx + 8], edx
        mov     edx, 1                  ; Add Context Flags includes Slot
        xor     edi, edi
        lea     rsi, [xhci_hid_candidates]
        mov     r10d,1
.configure:
        mov     eax, [rsi + XHCI_CAND_DCI]
        test    eax, eax
        jz      .config_next
        cmp     eax, r10d
        cmova   r10d, eax
        bt      r13d, edi
        jnc     .config_next
        bts     edx, eax
        jc      .unused
        inc     eax
        imul    eax, ebx
        lea     r9, [r12 + rax]
        mov     eax, [rsi + XHCI_CAND_INTERVAL]
        shl     eax, 16
        mov     [r9], eax
        mov     eax, [rsi + XHCI_CAND_PACKET]
        shl     eax, 16
        or      eax, (7 shl 3) or (3 shl 1)
        mov     [r9 + 4], eax
        mov     eax,edi
        shl     eax,12
        lea     r8, [xhci_hid_pages]
        add     r8, rax
        ; The added ring is still idle, including after a profile change.
        push    rdi
        mov     rdi,r8
        xor     eax,eax
        mov     ecx,4096/8
        rep stosq
        pop     rdi
.ring_ready:
        add     r8, [xhci_dma_delta]
        or      r8, 1
        mov     [r9 + 8], r8
        mov     eax, [rsi + XHCI_CAND_PACKET]
        shl     eax, 16                 ; Max ESIT Payload Low
        or      eax, 8
        mov     [r9 + 16], eax
.config_next:
        add     rsi, XHCI_HID_CANDIDATE_SIZE
        inc     edi
        cmp     edi,XHCI_HID_ENDPOINTS
        jb      .configure
        shl     r10d, 27
        or      [r12 + rbx], r10d
        mov     [r12 + 4], edx
        mov     rcx, r12
        add     rcx, [xhci_dma_delta]
        xor     edx, edx
        mov     r8d, r15d
        shl     r8d, 24
        or      r8d, XHCI_TRB_CONFIGURE shl 10
        call    xhci_command
        jmp     .out
.unused:
        mov     eax,-1
.out:
        input_leave
        ret

; RCX = SET_IDLE or SET_PROTOCOL setup, R15D = slot. Return 1 after a recovered
; EP0 stall, zero on success, or a negative controller error.
xhci_hid_optional:
        sub     rsp, 40
        mov     r8d, r15d
        call    xhci_control_request_optional
        cmp     eax, XHCI_TRANSFER_STALL
        jne     .done
        call    xhci_control_continue
        test    eax, eax
        jnz     .done
        mov     eax, 1
.done:
        add     rsp, 40
        ret

; RSI = HID candidate, R15D = slot. Return layout, zero for an unsupported
; descriptor, or a negative error when the control endpoint cannot continue.
xhci_hid_read_pointer_report:
        input_enter
        ; Like usbhid, request change-only input on every report ID. SET_IDLE
        ; is optional. A recovered STALL leaves EP0 ready for the report.
        mov     ecx,[rsi + XHCI_CAND_IFACE]
        shl     rcx,32
        or      rcx,USB_SET_IDLE
        call    xhci_hid_optional
        test    eax,eax
        js      .out
        mov     ecx,[rsi + XHCI_CAND_DESC_LENGTH]
        test    ecx,ecx
        jz      .unsupported
        shl     rcx,48
        mov     eax,[rsi + XHCI_CAND_IFACE]
        shl     rax,32
        or      rcx,rax
        or      rcx,0x22000681          ; interface GET_DESCRIPTOR(report)
        mov     r8d,r15d
        lea     rdx,[xhci_descriptor]
        mov     r9d,XHCI_WAIT_SHORT_DATA or XHCI_WAIT_CONTROL_STALL
        call    xhci_control_queue
        cmp     eax,XHCI_TRANSFER_STALL
        je      .stall
        test    eax,eax
        jnz     .out
        mov     eax,[rsi + XHCI_CAND_DESC_LENGTH]
        sub     eax,ecx
        jbe     .unsupported
        mov     ecx,eax
        mov     r8d,[rsi + XHCI_CAND_PACKET]
        lea     rsi,[xhci_descriptor]
        call    xhci_mouse_report_layout
        jmp     .out
.stall:
        call    xhci_control_continue
        test    eax,eax
        jnz     .out
.unsupported:
        xor     eax,eax
.out:
        input_leave
        ret

; R12 = endpoint record, EDI = profile index. One outstanding report.
xhci_hid_submit:
        mov     eax, edi
        shl     eax, 12
        lea     r8, [xhci_hid_pages]
        add     r8, rax
        mov     r9, [xhci_dma_delta]
        mov     eax, [r12 + XHCI_HID_INDEX]
        shl     eax, 4
        lea     r10, [r8 + rax]
        lea     rax, [r10 + r9]
        mov     [r12 + XHCI_HID_PENDING], rax
        lea     rax, [r8 + r9 + XHCI_HID_REPORT]
        mov     [r10], rax
        mov     eax, [r12 + XHCI_HID_LENGTH]
        mov     [r10 + 8], eax
        mov     ecx, [r12 + XHCI_HID_CYCLE]
        inc     dword [r12 + XHCI_HID_INDEX]
        cmp     dword [r12 + XHCI_HID_INDEX], XHCI_HID_TRBS - 1
        jb      .publish
        lea     rax, [r8 + r9]
        mov     [r10 + XHCI_TRB_BYTES], rax
        mov     eax, ecx
        or      eax, (XHCI_TRB_LINK shl 10) or XHCI_TRB_TOGGLE
        mov     [r10 + XHCI_TRB_BYTES + 12], eax
        mov     dword [r12 + XHCI_HID_INDEX], 0
        xor     dword [r12 + XHCI_HID_CYCLE], 1
.publish:
        or      ecx, (XHCI_TRB_NORMAL shl 10) or XHCI_TRB_IOC or XHCI_TRB_ISP
        sfence
        mov     [r10 + 12], ecx
        sfence
        mov     rax, [xhci_doorbells]
        mov     edx, [r12 + XHCI_HID_SLOT]
        mov     ecx, [r12 + XHCI_HID_DCI]
        mov     [rax + rdx*4], ecx
        ret

xhci_hid_start:
        input_enter
        xor     edi, edi
        lea     r12, [xhci_hid_endpoints]
.next:
        cmp     dword [r12 + XHCI_HID_SLOT], 0
        je      .skip
        cmp     qword [r12 + XHCI_HID_PENDING],0
        jne     .skip
        call    xhci_hid_submit
.skip:
        add     r12, XHCI_HID_ENDPOINT_SIZE
        inc     edi
        cmp     edi, XHCI_HID_ENDPOINTS
        jb      .next
        input_leave
        ret

; Desktop pump with IF clear. Removal and hub status reads are asynchronous;
; debounced insertions use the bounded device enumeration path.
; The short display wake drains only a bounded batch of completions.
; Keep device discovery, recovery, keyboard repeat and serial maintenance
; on the normal desktop pass. Dispatch preserves the ordering of all TRBs.
xhci_frame_poll:
        cmp     byte [xhci_online],0
        je      .idle
        input_enter
        mov     r15d,16
.next:
        call    xhci_next_event
        test    eax,eax
        jz      .done
        call    xhci_dispatch_event
        dec     r15d
        jnz     .next
.done:
        input_leave
.idle:
        ret

xhci_poll:
        cmp     byte [xhci_online],0
        je      .idle
        input_enter
        mov     r15d, XHCI_RING_TRBS
.next:
        call    xhci_next_event
        test    eax, eax
        jz      .repeat
        call    xhci_dispatch_event
        dec     r15d
        jnz     .next
.repeat:
        call    xhci_hid_recover_poll
        call    xhci_retire_poll
        call    xhci_root_reconcile
        call    xhci_root_poll
        call    xhci_downstream_rebind_poll
        call    xhci_hub_poll
        call    xhci_keyboard_poll
        call    usb_net_notify_poll
        call    usb_acm_notify_poll
        lea     rcx,[usb_serial_ftdi]
        call    usb_serial_service
        lea     rcx,[usb_serial_acm]
        call    usb_serial_service
        input_leave
.idle:
        ret

; Route an unrelated xHCI completion while bulk/control traffic is waiting.
xhci_dispatch_event:
        input_enter
        mov     eax, r9d
        shr     eax, 10
        and     eax, 0x3f
        cmp     eax,XHCI_TRB_COMPLETE
        je      .command_event
        cmp     eax, XHCI_TRB_PORT_EVENT
        je      .port_event
        cmp     eax, XHCI_TRB_TRANSFER
        jne     .out
        mov     eax, r9d
        shr     eax, 24
        shr     r9d, 16
        and     r9d, 31
        cmp     r9d,1
        jne     .input_event
        cmp     eax,[usb_net_slot]
        jne     .keyboard_control
        cmp     dword [usb_net_kind],NET_CARD_USB_RNDIS
        jne     .out
        call    rndis_runtime_event
        jmp     .out
.keyboard_control:
        lea     r12,[xhci_hid_endpoints]
        mov     ecx,XHCI_HID_ENDPOINTS
.find_keyboard:
        cmp     eax,[r12+XHCI_HID_RING_OWNER]
        jne     .next_keyboard
        cmp     qword [r12+KBD_LED_PENDING],0
        jne     .keyboard_led
.next_keyboard:
        add     r12,XHCI_HID_ENDPOINT_SIZE
        dec     ecx
        jnz     .find_keyboard
        jmp     .hub_control
.keyboard_led:
        call    xhci_keyboard_led_event
        jmp     .out
.hub_control:
        call    xhci_hub_control_event
        jmp     .out
.input_event:
        xor     edi, edi
        lea     r12, [xhci_hid_endpoints]
.find:
        cmp     eax, [r12 + XHCI_HID_SLOT]
        jne     .other
        cmp     r9d, [r12 + XHCI_HID_DCI]
        je      .transfer
.other:
        add     r12, XHCI_HID_ENDPOINT_SIZE
        inc     edi
        cmp     edi, XHCI_HID_ENDPOINTS
        jb      .find
        cmp     eax,[usb_net_slot]
        jne     .serial_event
        call    usb_net_event
        jmp     .out
.serial_event:
        lea     rcx,[usb_serial_ftdi]
        cmp     eax,[rcx+usb_serial_slot]
        je      .serial
        lea     rcx,[usb_serial_acm]
        cmp     eax,[rcx+usb_serial_slot]
        jne     .out
        test    eax,eax
        jz      .out
        cmp     r9d,[usb_acm_notify_pipe+USB_BULK_DCI]
        jne     .serial
        call    usb_acm_notify_event
        jmp     .out
.serial:
        test    eax,eax
        jz      .out
        call    usb_serial_event
        jmp     .out
.transfer:
        cmp     rdx, [r12 + XHCI_HID_PENDING]
        jne     .out
        mov     eax, r8d
        shr     eax, 24
        cmp     eax, XHCI_TRB_SUCCESS
        je      .packet
        cmp     eax, XHCI_TRB_SHORT
        je      .packet
        cmp     byte [r12+XHCI_HID_RETRIED],0
        jne     .disconnect
        cmp     eax,XHCI_TRB_STALL
        je      .retry
        cmp     eax,XHCI_TRB_TRANSACTION_ERROR
        jne     .disconnect
.retry:
        ; This dispatcher may be nested inside a synchronous USB request.
        ; Defer commands to the desktop pump and keep the ring reserved.
        mov     [r12+XHCI_HID_FAULT],al
        mov     byte [r12+XHCI_HID_RETRIED],1
        call    xhci_hid_release_input
        jmp     .out
.packet:
        mov     byte [r12+XHCI_HID_RETRIED],0
        and     r8d, 0xffffff
        mov     edx, [r12 + XHCI_HID_LENGTH]
        sub     edx, r8d
        jb      .resubmit
        lea     rcx, [xhci_hid_pages + XHCI_HID_REPORT]
        mov     eax, edi
        shl     eax, 12
        add     rcx, rax
        test    dword [r12+XHCI_HID_LAYOUT],2
        jz      .check_keys
        call    xhci_consumer_report
.check_keys:
        test    dword [r12+XHCI_HID_LAYOUT],4
        jz      .classify
        call    xhci_keyboard_report
        test    dword [r12+XHCI_HID_LAYOUT],1
        jz      .resubmit
.classify:
        cmp     byte [r12+XHCI_HID_POINTER],0
        je      .packet_keyboard
if defined K64_USB_DIAG
        test    edx, edx
        jz      .resubmit
        cmp     byte [r12+XHCI_HID_SEEN],0
        jne     .mouse
        mov     byte [r12+XHCI_HID_SEEN],1
        mov     byte [xhci_mouse_report_seen], 1
        mov     byte [app_window_dirty], 1
end if
        jmp     .mouse
.packet_keyboard:
        cmp     dword [r12+XHCI_HID_LAYOUT],0
        jne     .resubmit
        cmp     edx, 8
        jb      .resubmit
        call    xhci_boot_keyboard
        jmp     .resubmit
.mouse:
        cmp     dword [r12 + XHCI_HID_LAYOUT],0
        je      .boot_mouse
        call    xhci_pointer_report
        jmp     .resubmit
.boot_mouse:
        call    usb_boot_pointer
.resubmit:
        call    xhci_hid_submit
        jmp     .out
.port_event:
        shr     edx, 24
        test    edx, edx
        jz      .out
        cmp     edx, [xhci_ports]
        ja      .out
        lea     ecx, [edx - 1]
        shl     ecx, 4
        add     rcx, [xhci_operational]
        mov     eax, [rcx + XHCI_PORTSC]
        cmp     eax,-1
        je      .out
        mov     r8d, eax
        and     r8d, XHCI_PORT_PRESERVE or XHCI_PORT_CHANGES
        mov     [rcx + XHCI_PORTSC], r8d
        test    eax,XHCI_PORT_OVERCURRENT or XHCI_PORT_OVERCURRENT_CHANGE
        jz      .port_status
        xhci_note_overcurrent rdx
.port_status:
        cmp     byte [xhci_ports_live],0
        je      .boot_disconnect
        test    eax,XHCI_PORT_ATTACH_CHANGES
        jnz     .attachment
        test    eax,XHCI_PORT_PLC or XHCI_PORT_ENABLE_CHANGE
        jz      .out
        mov     qword [xhci_root_scan_due],0
        jmp     .out
.attachment:
        ; A synchronous enumeration can consume a port event before its
        ; current slot has been published. Finish that transaction first.
        cmp     byte [xhci_live_binding],0
        jne     .defer_change
        call    xhci_root_changed
if defined K64_USB_DIAG
        call    xhci_capture_ports
        mov     byte [app_window_dirty],1
end if
        jmp     .out
.boot_disconnect:
        test    eax,XHCI_PORT_CONNECT
        jz      .boot_gone
        ; An event on a port not yet scanned belongs to initial discovery.
        ; Once scanned, CCS can still be high after a fast replacement.
        test    eax,XHCI_PORT_ATTACH_CHANGES
        jz      .out
        bt      qword [xhci_root_present],rdx
        jnc     .out
.defer_change:
        bts     qword [xhci_root_rescan],rdx
        mov     qword [xhci_root_scan_due],0
        jmp     .out
.boot_gone:
        btr     qword [xhci_root_pending],rdx
        btr     qword [xhci_root_retry_pending],rdx
        btr     qword [xhci_root_present],rdx
        mov     ecx,edx
        shl     ecx,24
        mov     edx,0xff000000
        call    xhci_usb_remove_branch
        jmp     .out
.disconnect:
        mov     [r12+XHCI_HID_FAULT],al
        xor     ecx,ecx
        call    xhci_hid_recovery_log
        call    xhci_hid_disconnect
        jmp     .out
.command_event:
        call    xhci_retire_event
.out:
        input_leave
        ret

xhci_hid_disconnect:
        sub     rsp, 40
        xor     eax,eax
        call    xhci_consumer_update
        mov     dword [r12+XHCI_HID_SLOT],0
        cmp     edi,XHCI_KEYBOARD_LIMIT
        jb      .release_keyboard
        test    dword [r12+XHCI_HID_LAYOUT],4
        jz      .clear
.release_keyboard:
        lea     rcx,[xhci_empty_report]
        call    xhci_boot_keyboard
        lea     rax,[xhci_hid_endpoints]
        xor     ecx,ecx
.check_keyboard:
        cmp     dword [rax+XHCI_HID_SLOT],0
        je      .next_keyboard
        cmp     ecx,XHCI_KEYBOARD_LIMIT
        jb      .clear
        test    dword [rax+XHCI_HID_LAYOUT],4
        jnz     .clear
.next_keyboard:
        add     rax,XHCI_HID_ENDPOINT_SIZE
        inc     ecx
        cmp     ecx,XHCI_HID_ENDPOINTS
        jb      .check_keyboard
        and     byte [xhci_host_devices],not 1
        call    xhci_merge_devices
.clear:
        mov     dword [r12+XHCI_HID_LAYOUT],0
        ; Pending LED output retains EP0 ownership until completion or Disable Slot.
        cmp     byte [r12+XHCI_HID_POINTER],0
        je      .out
        mov     byte [r12+XHCI_HID_POINTER],0
        mov     dword [r12+XHCI_HID_SEEN],0
        mov     dword [r12+XHCI_HID_DIGITIZER+HID_DIGITIZER_SAMPLE_OFFSET],0
        and     byte [xhci_host_devices],not 2
        lea     rax,[xhci_hid_endpoints]
        mov     ecx,XHCI_HID_ENDPOINTS
        xor     edx,edx
        xor     r8d,r8d
.remaining:
        cmp     byte [rax+XHCI_HID_POINTER],0
        je      .next
        or      byte [xhci_host_devices],2
        or      dl,[rax+XHCI_HID_SEEN]
.next:
        add     rax,XHCI_HID_ENDPOINT_SIZE
        dec     ecx
        jnz     .remaining
        call    xhci_merge_devices
        call    usb_digitizer_detach
if defined K64_USB_DIAG
        mov     [xhci_mouse_report_seen],dl
end if
        xor     edx,edx
        xor     ecx,ecx
        xor     r10d,r10d
        call    xhci_pointer_merge
        call    xhci_pointer_relative
.out:
        add     rsp, 40
        ret
xhci_empty_report dq 0

include 'xhci-hid-recovery.inc'
include 'hid-consumer.inc'
include 'hid-pointer.inc'

include 'hid-absolute.inc'
