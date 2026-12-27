; Intel LPSS and AMD FCH HID over I2C. Only claim an accessible
; DesignWare block after reading its component signature. Keep the
; original driver's one active pointing device across all candidates.
I2C_MMIO = 0xffffc00023040000
I2C_BANK = 0xffffc00022c00000
I2C_HOSTS = 16
I2C_CONTEXT = 4608
I2C_MOTION = 2060
I2C_CONFIG = 2076
namespace dw_i2c
include 'designware-core.inc'
end namespace

i2chid_init:
        input_enter
        mov     ecx,0x80000000
        call    pci_cfg_read
        xor     edi,edi
        cmp     ax,0x1022
        jne     .scan
        mov     byte [i2c_amd],1
.fixed:
        ; Same order as detect_amd_fixed. Do not force power on when
        ; firmware hides a block or assigns its address to a UART.
        lea     rax,[.bases]
        mov     esi,[rax+rdi*4]
        inc     edi
        test    esi,esi
        jnz     .map
        jmp     .out
.bases dd 0xfedc4000,0xfedc5000,0xfedc2000,0xfedc3000,0xfedc6000,0
.scan:
        cmp     dword [i2c_count],I2C_HOSTS
        jae     .out
        mov     ecx,edi
        call    pci_next_function
        test    eax,eax
        jz      .out
        lea     edi,[rdx+1]
        cmp     ax,0x8086
        jne     .scan
        mov     ebx,r8d
        lea     ecx,[rbx+8]
        call    pci_cfg_read
        shr     eax,8
        cmp     eax,0x0c8000
        je      .candidate
        cmp     eax,0x118000
        jne     .scan
.candidate:
        lea     ecx,[rbx+4]
        call    pci_cfg_read
        test    al,2
        jz      .scan
        lea     ecx,[rbx+16]
        call    pci_cfg_read
        mov     esi,eax
        and     esi,-16
        and     eax,7
        jz      .bar
        cmp     eax,4
        jne     .scan
        add     ecx,4
        call    pci_cfg_read
        shl     rax,32
        or      rsi,rax
.bar:
        test    rsi,rsi
        jz      .scan
        test    esi,4095
        jnz     .scan
.map:
        mov     r14d,[i2c_count]
        mov     r12,I2C_MMIO
        mov     eax,r14d
        shl     eax,12
        add     r12,rax
        mov     rcx,r12
        mov     rdx,rsi
        call    vmm_map_mmio
        test    eax,eax
        jnz     .next
        inc     dword [i2c_count]
.next:
        cmp     byte [i2c_amd],0
        jne     .fixed
        jmp     .scan
.out:
        input_leave
        ret

; Serialized with the other HID decoders in the desktop pump. Limit each
; slice to 0.8 ms of calibrated TSC time, with a second bound in the PIO loop.
i2chid_poll:
        mov     eax,[i2c_index]
        cmp     eax,[i2c_count]
        jae     .idle
        input_enter
        mov     rsi,I2C_MMIO
        shl     eax,12
        add     rsi,rax
        cmp     dword [i2c_context+I2C_CONFIG],0
        jne     .configured
        lea     rdi,[i2c_context+I2C_CONFIG]
        push    rsi
        lea     rsi,[i2c_settings]
        mov     ecx,10
        cld
        rep movsd
        pop     rsi
.configured:
        lea     rdi,[i2c_context]
        movzx   eax,byte [i2c_amd]
        mov     [rdi+2056],eax
        mov     rax,[irq_tsc_hz]
        mov     ecx,1250
        xor     edx,edx
        div     rcx
        mov     ecx,800000
        test    rax,rax
        cmovnz  rcx,rax
        mov     edx,[irq_tick_count]
        call    dw_i2c.dw_hid_step
        lea     r12,[i2c_endpoint]
        test    eax,eax
        jz      .out
        cmp     eax,-4
        je      .motion
        cmp     eax,-3
        je      .release
        cmp     eax,-2
        je      .publish
        test    eax,eax
        js      .retire
        cmp     byte [i2c_online],0
        jne     .input
        mov     ecx,eax
        lea     rsi,[i2c_context]
        mov     r8d,[i2c_context+2048]
        sub     r8d,2
        call    xhci_mouse_report_layout
        and     eax,9                  ; require a complete X/Y collection
        cmp     eax,1
        jne     .out
        lea     r8,[i2c_mapped]
        mov     rcx,I2C_BANK
        call    usb_save_report_layout
        test    eax,eax
        jnz     .out
        or      dword [i2c_context+2052],1
        jmp     .out
.publish:
        mov     byte [r12+XHCI_HID_POINTER],1
        mov     eax,[i2c_context+2052]
        and     eax,1
        mov     [r12+XHCI_HID_LAYOUT],eax
        mov     byte [i2c_online],INPUT_DEVICE_POINTER
        mov     byte [app_window_dirty],1
        jmp     .out
.motion:
        lea     rsi,[i2c_context+I2C_MOTION]
        movsxd  rdx,dword [rsi]
        movsxd  rcx,dword [rsi+4]
        neg     rcx
        mov     r10d,[rsi+12]
        call    xhci_pointer_merge
        call    xhci_pointer_relative
        mov     eax,[rsi+8]
        test    eax,eax
        jz      .out
        call    input_mouse_publish_wheel
        jmp     .out
.input:
        mov     edx,eax
        lea     rcx,[i2c_context+2]
        mov     r8,I2C_BANK
        call    usb_pointer_report
        jmp     .out
.release:
        mov     r8,I2C_BANK
        call    usb_hid_release_input
        jmp     .out
.retire:
        cmp     byte [i2c_online],0
        je      .clear
        mov     byte [i2c_online],0
        mov     byte [app_window_dirty],1
        mov     r8,I2C_BANK
        call    usb_hid_release_input
.clear:
        cld
        xor     eax,eax
        mov     rdi,r12
        mov     ecx,XHCI_HID_ENDPOINT_SIZE/8
        rep stosq
        lea     rdi,[i2c_context]
        mov     ecx,I2C_CONTEXT/8
        rep stosq
        inc     dword [i2c_index]
.out:
        input_leave
.idle:
        ret
