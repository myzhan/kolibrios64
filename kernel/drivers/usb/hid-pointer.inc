HID_POINTER_LAYOUT_BYTES = 888
HID_DIGITIZER_STATE_BYTES = 36
HID_DIGITIZER_SAMPLE_OFFSET = 32
HID_POINTER_REPORTS = 256
HID_POINTER_LAYOUTS = HID_POINTER_REPORTS + 32 ; matches HID_LAYOUTS in hid-pointer.c
HID_POINTER_BANK_BYTES = HID_POINTER_LAYOUTS * HID_POINTER_LAYOUT_BYTES

; Reserve one VA range per host, mapping banks only for selected report
; endpoints. Reuse the pages on reconnect, overwriting the entire bank.
XHCI_LAYOUT_STRIDE = (HID_POINTER_BANK_BYTES + MM_PAGE_SIZE - 1) and -MM_PAGE_SIZE
XHCI_LAYOUT_BASE = 0xffffc00022400000 + XHCI_INSTANCE * 0x400000
assert XHCI_HID_ENDPOINTS * XHCI_LAYOUT_STRIDE <= 0x400000

; RSI = report descriptor, ECX = length, R8D = endpoint payload limit.
; EAX bit 0 = pointer, bit 1 = Consumer Control, bit 2 = keyboard.
; Bit 3 marks auxiliary pointer controls without a complete X/Y application.
xhci_mouse_report_layout:
        input_enter
        mov     ebx,ecx
        mov     ebp,r8d
        lea     rdi,[xhci_report_scratch]
        mov     rdx,rdi
        xor     eax,eax
        mov     ecx,HID_POINTER_BANK_BYTES / 8
        cld
        rep stosq
        mov     rdi,rsi
        mov     esi,ebx
        mov     ecx,ebp
        call    hid_pointer_parse
        input_leave
        ret

; ECX = reserved endpoint index. No published bank is touched by probes.
xhci_save_report_layout:
        lea     r8,[xhci_layout_mapped]
        lea     r8,[r8+rcx*4]
        imul    eax,ecx,XHCI_LAYOUT_STRIDE
        mov     rcx,XHCI_LAYOUT_BASE
        add     rcx,rax
; RCX target virtual address, R8 current mapped size field.
usb_save_report_layout:
        input_enter
        mov     rdi,rcx
        mov     edx,XHCI_LAYOUT_STRIDE
        call    mm_resize_mapping
        test    eax,eax
        jnz     .out
        lea     rsi,[xhci_report_scratch]
        mov     ecx,HID_POINTER_BANK_BYTES / 8
        cld
        rep movsq
.out:
        input_leave
        ret

; RCX = completed report, EDX = actual byte count.
xhci_pointer_report:
        imul    eax,edi,XHCI_LAYOUT_STRIDE
        mov     r8,XHCI_LAYOUT_BASE
        add     r8,rax
usb_pointer_report:
        input_enter
        mov     rdi,rcx
        mov     esi,edx
        mov     rdx,r8
        lea     rcx,[rsp]
        lea     r8,[r12+XHCI_HID_DIGITIZER]
        call    hid_pointer_decode
        test    eax,eax
        jz      .out
        cmp     eax,1                   ; fresh digitizer sample
        jne     .decoded
        mov     [xhci_digitizer_owner],r12
.decoded:
        mov     ebx,[rsp+28]            ; decoded wheel
        mov     r14d,[rsp+36]           ; decoded horizontal wheel
        mov     r10d,[rsp+24]           ; button values carried by this report
        mov     eax,[rsp+32]            ; leave buttons owned by other IDs alone
        not     eax
        and     eax,[r12+XHCI_HID_BUTTONS]
        or      r10d,eax
        call    xhci_pointer_merge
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
        mov     eax,r14d
        test    eax,eax
        jz      .out
        call    input_mouse_publish_hwheel
.out:
        input_leave
        ret

usb_boot_pointer:
        input_enter
        cmp     edx,3
        jb      .out
        movsx   rdx,byte [rcx+1]
        movzx   r10d,byte [rcx]
        and     r10d,7
        movsx   rcx,byte [rcx+2]
        neg     rcx
        call    xhci_pointer_merge
        call    xhci_pointer_relative
.out:
        input_leave
        ret

usb_digitizer_detach:
        xor     r8d,r8d
        cmp     [xhci_digitizer_owner],r12
        jne     .buttons
        ; The last active digitizer may now be on the other bus.
        lea     rax,[xhci_all_endpoints]
        mov     ecx,XHCI_TOTAL_ENDPOINTS + USB1_KEY_LIMIT + 1
.other_digitizer:
        cmp     byte [rax+XHCI_HID_POINTER],0
        je      .next_digitizer
        cmp     dword [rax+XHCI_HID_DIGITIZER+HID_DIGITIZER_SAMPLE_OFFSET],0
        cmovne  r8,rax
.next_digitizer:
        add     rax,XHCI_HID_ENDPOINT_SIZE
        dec     ecx
        jnz     .other_digitizer
        mov     [xhci_digitizer_owner],r8
.buttons:
        ret

; R12 owns this report. A release from one device cannot release a
; button still held on another. Preserve the motion arguments.
xhci_pointer_merge:
        mov     [r12+XHCI_HID_BUTTONS],r10d
        lea     rax,[xhci_all_endpoints]
        mov     r11d,XHCI_TOTAL_ENDPOINTS + USB1_KEY_LIMIT + 1
.next:
        or      r10d,[rax+XHCI_HID_BUTTONS]
        add     rax,XHCI_HID_ENDPOINT_SIZE
        dec     r11d
        jnz     .next
        ret

; USB relative motion and its button state follow the shared pointer path.
xhci_pointer_relative:
        mov     [input_usb_pointer_buttons],r10d
        jmp     input_mouse_irq.relative

include 'hid-pointer-core.inc'
