HID_POINTER_LAYOUT_BYTES = 464
HID_DIGITIZER_STATE_BYTES = 28
HID_POINTER_REPORTS = 256

; RSI = report descriptor, ECX = length, R8D = endpoint payload limit.
; EAX = one when a pointer layout has been saved for this candidate.
xhci_mouse_report_layout:
        input_enter
        mov     ebx,ecx
        mov     ebp,r8d
        mov     rdi,[xhci_hid_candidate_pointer]
        xor     eax,eax
        mov     ecx,HID_POINTER_REPORTS * HID_POINTER_LAYOUT_BYTES / 8
        cld
        rep stosq
        mov     rdx,[xhci_hid_candidate_pointer]
        mov     rdi,rsi
        mov     esi,ebx
        mov     ecx,ebp
        call    hid_pointer_parse
        input_leave
        ret

; RCX = completed report, EDX = actual byte count.
xhci_pointer_report:
        input_enter
        mov     rdi,rcx
        mov     esi,edx
        mov     rdx,[xhci_hid_active_pointer]
        lea     rcx,[rsp]
        lea     r8,[xhci_hid_digitizer_state]
        call    hid_pointer_decode
        test    eax,eax
        jz      .out
        mov     ebx,[rsp+28]            ; decoded wheel
        mov     r12d,[rsp+36]           ; decoded horizontal wheel
        mov     r10d,[rsp+24]           ; button values carried by this report
        mov     eax,[rsp+32]            ; leave buttons owned by other IDs alone
        not     eax
        and     eax,[input_usb_pointer_buttons]
        or      r10d,eax
        mov     rdx,[rsp]               ; X and Y retain full relative sign
        mov     rcx,[rsp+8]
        mov     r8d,[rsp+16]            ; zero span indicates relative motion
        mov     r9d,[rsp+20]
        mov     eax,r8d
        or      eax,r9d
        jz      .relative
        call    xhci_pointer_absolute
        jmp     .wheel
.relative:
        neg     rcx                     ; HID Y is positive downward
        call    xhci_pointer_relative
.wheel:
        mov     eax,ebx
        test    eax,eax
        jz      .horizontal
        call    input_mouse_publish_wheel
.horizontal:
        mov     eax,r12d
        test    eax,eax
        jz      .out
        call    input_mouse_publish_hwheel
.out:
        input_leave
        ret

; USB relative motion and its button state follow the shared pointer path.
xhci_pointer_relative:
        mov     [input_usb_pointer_buttons],r10d
        jmp     input_mouse_irq.relative

include 'hid-pointer-core.inc'
