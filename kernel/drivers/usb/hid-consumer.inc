; Consumer usages follow drivers/usb/usbhid/multimedia.inc. Each report
; ID owns its held keys, and each endpoint owns its aggregate mask.
xhci_consumer_scans:
        db 0x19,0x10,0x24,0x22,0x20,0x30,0x2e,0x6d,0x6c
        db 0x21,0x6b,0x65,0x32,0x6a,0x69,0x68,0x67,0x66

; Preserve the packet for a pointer sharing this interface.
xhci_consumer_report:
        imul    eax,edi,XHCI_LAYOUT_STRIDE
        mov     r8,XHCI_LAYOUT_BASE
        add     r8,rax
; RCX report, EDX actual length, R8 selected layout bank, R12 endpoint.
usb_consumer_report:
        input_enter
        mov     [rsp+32],rcx
        mov     ebx,edx
        mov     rdi,rcx
        mov     esi,edx
        mov     rdx,r8
        call    hid_consumer_decode
        test    eax,eax
        js      .out
        call    xhci_consumer_update
.out:
        mov     rcx,[rsp+32]
        mov     edx,ebx
        input_leave
        ret

; R12 = endpoint, EAX = new mask, zero on unplug.
xhci_consumer_update:
        input_enter
        mov     ebx,[r12+XHCI_MEDIA_KEYS]
        mov     [r12+XHCI_MEDIA_KEYS],eax
        xor     ebx,eax
        jz      .done
        mov     ebp,eax
        lea     rcx,[xhci_all_endpoints]
        mov     edx,XHCI_TOTAL_ENDPOINTS + USB1_KEY_LIMIT
.merge:
        cmp     rcx,r12
        je      .next
        mov     eax,[rcx+XHCI_MEDIA_KEYS]
        not     eax
        and     ebx,eax
.next:
        add     rcx,XHCI_HID_ENDPOINT_SIZE
        dec     edx
        jnz     .merge
        lea     rsi,[xhci_consumer_scans]
.emit:
        bsf     ecx,ebx
        jz      .done
        btr     ebx,ecx
        movzx   edx,byte [rsi+rcx]
        or      edx,INPUT_RAW_E0_FLAG
        bt      ebp,ecx
        jc      .key
        or      edx,INPUT_SCANCODE_BREAK
.key:
        call    xhci_emit_key
        jmp     .emit
.done:
        input_leave
        ret
