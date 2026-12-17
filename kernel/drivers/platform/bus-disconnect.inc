; Kolibri Bus Disconnect 1.1. Only PCI host bridges from the original table
; have a register map. The Athlon K7 divisor MSR does not exist on our target.
; RCX = operation, RDX = expected identity on updates.
bridge_disconnect:
        app_enter
        cmp     rcx,BRIDGE_DISABLE
        ja      .invalid
        mov     r12d,ecx
        mov     r13,rdx
        xor     ecx,ecx
.scan:
        call    pci_next_function
        test    eax,eax
        jz      .absent
        cmp     edx,0x300
        jae     .absent
        lea     rcx,[bridge_models]
.match:
        cmp     eax,[rcx]
        je      .candidate
        add     rcx,8
        cmp     dword [rcx],0
        jne     .match
.next:
        lea     ecx,[rdx+1]
        jmp     .scan
.candidate:
        mov     r14d,r8d
        mov     ebx,edx
        shl     rbx,32
        or      rbx,rax
        mov     esi,[rcx+4]
        lea     rax,[bridge_models]
        add     rsi,rax
        lea     ecx,[r14+8]
        call    pci_cfg_read
        shr     eax,16
        cmp     eax,0x0600
        je      .host
        mov     rdx,rbx
        shr     rdx,32
        jmp     .next
.host:
        test    r12d,r12d
        jz      .query
        cmp     rbx,r13
        jne     .absent
.query:
        mov     eax,BRIDGE_UNSUPPORTED
        cmp     byte [rsi],0
        je      .done
        xor     edi,edi                 ; bit 0: set bits, bit 1: clear bits
.reg:
        movzx   r15d,byte [rsi]
        add     r15d,r14d
        mov     ecx,r15d
        mov     r8d,1
        call    pci_cfg_read_sized
        movzx   ebp,byte [rsi+1]
        test    r12d,r12d
        jz      .inspect
        mov     r9d,eax
        cmp     ebx,0x01e010de
        jne     .change
        ; nForce2 400 requires the upper three bits cleared first.
        and     r9d,0x1f
        mov     ecx,r15d
        mov     r8d,1
        call    pci_cfg_write_sized
.change:
        or      r9d,ebp
        cmp     r12d,BRIDGE_ENABLE
        je      .write
        xor     r9d,ebp
.write:
        mov     ecx,r15d
        mov     r8d,1
        call    pci_cfg_write_sized
        mov     ecx,r15d
        mov     r8d,1
        call    pci_cfg_read_sized
.inspect:
        and     eax,ebp
        jz      .clear
        or      edi,1
        cmp     eax,ebp
        je      .advance
.clear:
        or      edi,2
.advance:
        add     rsi,2
        cmp     byte [rsi],0
        jne     .reg
        mov     eax,edi
        cmp     eax,2
        jne     .done
        xor     eax,eax
.done:
        mov     rdx,rbx
        jmp     .out
.absent:
        mov     eax,APP_ENOENT
        jmp     .error
.invalid:
        mov     eax,APP_EINVAL
.error:
        xor     edx,edx
.out:
        app_leave
        ret

align 8
bridge_models:
macro bridge_model id,name,mask
        dd id,bridge_#mask-bridge_models
end macro
include '../../../user/common/bridge-models.inc'
purge bridge_model
        dd 0
bridge_i440 db 0
bridge_nforce db 0x6D, 0x80, 0xE7, 0x06, 0
bridge_nforce2 db 0x6F, 0x10, 0
bridge_sis730 db 0x6B, 0x01, 0
bridge_sis735 db 0x6A, 0x03, 0
bridge_sis746 db 0x6C, 0x01, 0
bridge_amd751 db 0x62, 0x06, 0
bridge_amd762 db 0x62, 0x02, 0x6A, 0x02, 0
bridge_viakt133 db 0x52, 0x80, 0x70, 0x08, 0
bridge_viakt266 db 0x92, 0x80, 0x95, 0x02, 0x70, 0x08, 0
bridge_viakt400 db 0xD2, 0x80, 0xD5, 0x02, 0x70, 0x08, 0
bridge_viakt880 db 0x82, 0x80, 0x85, 0x02, 0
