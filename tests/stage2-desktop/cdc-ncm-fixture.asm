; Run the native NCM discovery, control and data paths against xHCI fixtures.
format pe64 efi
entry start
include '../../user/common/network.inc'

macro input_enter
        push    rbp
        push    rbx
        push    rsi
        push    rdi
        push    r12
        push    r13
        push    r14
        push    r15
        sub     rsp,40
end macro
macro input_leave
        add     rsp,40
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rdi
        pop     rsi
        pop     rbx
        pop     rbp
end macro

CPU_PUTS_MAX = 64
XHCI_TRB_BYTES = 16
XHCI_TRB_NORMAL = 1
XHCI_TRB_LINK = 6
XHCI_TRB_CONFIGURE = 12
XHCI_TRB_EVALUATE = 13
XHCI_TRB_TRANSFER = 32
XHCI_TRB_SUCCESS = 1
XHCI_TRB_SHORT = 13
XHCI_TRB_TRANSACTION_ERROR = 4
XHCI_EP_HALTED = 2
XHCI_EP_STOPPED = 3
XHCI_TRB_TOGGLE = 2
USB_SET_CONFIG = 0x900
USB_DESCRIPTOR_DEVICE = 1
USB_DESCRIPTOR_INTERFACE = 4
USB_DESC_ENDPOINT = 5
USB_HUB_DEVICE = 8
USB_MASS_STORAGE = 4
USB_BOOT_KEYBOARD = 1
USB_BOOT_MOUSE = 2

section '.text' code readable executable
start:
        sub     rsp,40
        cld
        lea     rax,[endpoint_context]
        mov     [xhci_current_device],rax
        mov     byte [rax+6],1          ; slot root port 1 runs USB 2
        lea     rax,[doorbells]
        mov     [xhci_doorbells],rax
        lea     rdi,[xhci_descriptor]
        lea     rsi,[descriptors]
        mov     ecx,descriptors.bytes
        rep movsb
        mov     r15d,2
        mov     r14d,1                 ; full speed, interval measured in frames
        mov     ebx,32
        call    usb_net_attach
        test    eax,eax
        jnz     fail
        cmp     [usb_net_slot],r15d
        jne     fail
        cmp     dword [usb_net_kind],NET_CARD_USB_NCM
        jne     fail
        cmp     dword [usb_net_rx_capacity],65536
        jne     fail
        cmp     dword [control_count],9
        jne     fail
        cmp     dword [usb_net_notify_pipe+USB_BULK_DCI],3
        jne     fail
        cmp     dword [usb_net_mac],0x12005452
        jne     fail
        cmp     word [usb_net_mac+4],0x5634
        jne     fail
        mov     r12,[usb_net_tx_buffer]
        mov     r13,[usb_net_rx_buffer]
        mov     rax,r12
        add     rax,[xhci_dma_delta]
        test    ax,ax
        jnz     fail
        mov     rax,r13
        add     rax,[xhci_dma_delta]
        test    ax,ax
        jnz     fail

        ; Ethernet frame + alignment pads end at exactly 3 USB packets.
        mov     ecx,62
        call    usb_net_send
        cmp     dword [r12],'NCMH'
        jne     fail
        cmp     dword [r12+4],12
        jne     fail
        cmp     word [r12+8],192
        jne     fail
        cmp     word [r12+10],64
        jne     fail
        cmp     dword [r12+64],'NCM0'
        jne     fail
        cmp     dword [r12+72],62 shl 16 or 130
        jne     fail
        cmp     byte [r12+130],'N'
        jne     fail
        cmp     dword [usb_net_rings+8],192
        jne     fail
        mov     eax,r15d
        mov     rdx,[usb_net_tx_trb]
        mov     r9d,4
        mov     r8d,XHCI_TRB_SUCCESS shl 24
        call    usb_net_event
        cmp     dword [usb_net_rings+16+8],0
        jne     fail
        cmp     byte [net_tx_busy],1
        jne     fail
        mov     eax,r15d
        mov     rdx,[usb_net_tx_trb]
        mov     r9d,4
        mov     r8d,XHCI_TRB_SUCCESS shl 24
        call    usb_net_event
        cmp     qword [net_tx_packets],1
        jne     fail

        ; Receive a chained NTB with three frames, including one with CRC.
        mov     rdi,r13
        lea     rsi,[ntb]
        mov     ecx,ntb.end-ntb
        rep movsb
        call    usb_net_pump
        cmp     dword [usb_net_rings+4096+8],65536
        jne     fail
        mov     eax,r15d
        mov     rdx,[usb_net_rx_trb]
        mov     r9d,7
        mov     r8d,(XHCI_TRB_SHORT shl 24) or (65536-(ntb.end-ntb))
        call    usb_net_event
        call    usb_net_pump
        cmp     qword [net_rx_packets],3
        jne     fail

        ; A TD can contain more bytes than the NTB claims. Ignore entries
        ; and NDPs that point outside the declared block.
        mov     word [r13+8],61
        mov     ecx,ntb.end-ntb
        call    ncm_receive
        cmp     qword [net_rx_packets],3
        jne     fail
        call    usb_net_bind
        call    usb_net_notify_poll
        ; Losing part of a speed notification must not swallow the
        ; first link transition on the repaired endpoint.
        mov     byte [usb_net_speed_tail],1
        mov     dword [endpoint_context+3*32],XHCI_EP_STOPPED
        mov     rdx,[usb_net_notify_trb]
        mov     eax,r15d
        mov     r9d,3
        mov     r8d,XHCI_TRB_TRANSACTION_ERROR shl 24
        call    usb_net_event
        call    usb_net_notify_poll
        cmp     byte [dequeue_seen],1
        jne     fail
        mov     rax,0x00000003000000a1 ; CDC carrier down
        call    notify
        cmp     byte [net_carrier_down],1
        jne     fail
        cmp     byte [net_ready],1
        jne     fail
        mov     ecx,62
        call    usb_net_send
        cmp     byte [net_tx_busy],0
        jne     fail
        mov     rax,0x00000003000100a1 ; carrier restored
        call    notify
        cmp     byte [net_carrier_down],0
        jne     fail
        cmp     byte [net_carrier_recovered],1
        jne     fail

        ; The RNDIS notification arms a short control-IN request. Its
        ; status indication and keepalive use the same transport as real USB.
        mov     dword [usb_net_kind],NET_CARD_USB_RNDIS
        mov     dword [net_driver_kind],NET_CARD_USB_RNDIS
        mov     eax,1
        call    notify
        mov     dword [rndis_runtime_data],RNDIS_MSG_STATUS
        mov     dword [rndis_runtime_data+4],20
        mov     dword [rndis_runtime_data+8],RNDIS_MEDIA_DISCONNECT
        mov     ecx,20
        call    control_in
        cmp     byte [net_carrier_down],1
        jne     fail
        mov     eax,1
        call    notify
        mov     dword [rndis_runtime_data],RNDIS_MSG_KEEPALIVE
        mov     dword [rndis_runtime_data+4],16
        mov     dword [rndis_runtime_data+8],0x11223344
        mov     ecx,16
        call    control_in
        cmp     byte [rndis_runtime_read],0
        jne     fail
        mov     rdx,[rndis_runtime_trb]
        test    rdx,rdx
        jz      fail
        cmp     dword [rndis_runtime_data],RNDIS_MSG_KEEPALIVE or RNDIS_MSG_COMPLETE
        jne     fail
        cmp     dword [rndis_runtime_data+8],0x11223344
        jne     fail
        ; A notification fault must wait until the keepalive leaves EP0.
        mov     rdx,[usb_net_notify_trb]
        mov     eax,r15d
        mov     r9d,3
        mov     r8d,XHCI_TRB_STALL shl 24
        call    usb_net_event
        call    usb_net_notify_poll
        cmp     byte [usb_net_notify_pipe+CDC_NOTIFY_FAULT],XHCI_TRB_STALL
        jne     fail
        mov     rdx,[rndis_runtime_trb]
        mov     r8d,XHCI_TRB_SUCCESS shl 24
        call    rndis_runtime_event
        cmp     qword [rndis_runtime_trb],0
        jne     fail
        ; CLEAR_FEATURE stalls too. Simulate unplug during EP0 reset.
        mov     rbx,[xhci_control_index]
        call    usb_net_notify_poll
        cmp     [xhci_control_index],rbx
        jne     fail
        cmp     dword [usb_net_slot],0
        jne     fail
        cmp     qword [usb_net_notify_trb],0
        jne     fail
        mov     eax,0x21
        jmp     finish
fail:
        mov     eax,0x22
finish:
        mov     dx,0xf4
        out     dx,eax
        hlt
        jmp     finish

notify:
        sub     rsp,40
        mov     [usb_net_notify_data],rax
        mov     rdx,[usb_net_notify_trb]
        test    rdx,rdx
        jz      fail
        mov     eax,r15d
        mov     r9d,3
        mov     r8d,XHCI_TRB_SUCCESS shl 24
        call    usb_net_event
        call    usb_net_notify_poll
        add     rsp,40
        ret

control_in:
        sub     rsp,40
        mov     rdx,[rndis_runtime_trb]
        test    rdx,rdx
        jz      fail
        sub     rdx,16
        mov     r8d,RNDIS_RESPONSE_BYTES
        sub     r8d,ecx
        or      r8d,XHCI_TRB_SHORT shl 24
        call    rndis_runtime_event
        mov     rdx,[rndis_runtime_trb]
        mov     r8d,XHCI_TRB_SUCCESS shl 24
        call    rndis_runtime_event
        call    usb_net_notify_poll
        add     rsp,40
        ret

net_receive:
        mov     eax,[net_rx_packets]
        cmp     ecx,14
        jne     fail
        add     eax,'A'-1
        cmp     [rsi],al
        jne     fail
        ret

xhci_command:
        cmp     r8d,0x02013800
        jne     .notification
        call    usb_net_disconnect
        xor     eax,eax
        ret
.notification:
        cmp     r8d,0x02034000
        jne     .configure
        lea     rax,[usb_net_notify_ring+17]
        add     rax,[xhci_dma_delta]
        cmp     rcx,rax
        jne     fail
        inc     byte [dequeue_seen]
        xor     eax,eax
        ret
.configure:
        cmp     r8d,(2 shl 24) or (XHCI_TRB_CONFIGURE shl 10)
        jne     fail
        cmp     dword [xhci_input_ctx+4],0x91  ; slot context, DCI 4 and 7
        je      .bulk
        cmp     dword [xhci_input_ctx+4],9     ; slot context and DCI 3
        jne     fail
        cmp     dword [xhci_input_ctx+4*32],6 shl 16
        jne     fail
.bulk:
        xor     eax,eax
        ret

xhci_wait_event:
        cmp     ecx,XHCI_TRB_TRANSFER
        jne     fail
        cmp     r8d,2
        jne     fail
        cmp     r9d,1
        je      .normal
        cmp     r9d,1 or XHCI_WAIT_CONTROL_STALL
        jne     fail
        cmp     qword [rndis_runtime_trb],0
        jne     fail
        sub     rdx,[xhci_dma_delta]
        mov     rax,0x0000008100000102
        cmp     [rdx-16],rax
        jne     fail
        mov     eax,XHCI_TRANSFER_STALL
        ret
.normal:
        sub     rdx,[xhci_dma_delta]
        mov     eax,[control_count]
        cmp     eax,9
        jae     fail
        inc     dword [control_count]
        lea     r10,[setups]
        lea     r11,[rdx-16]
        cmp     word [r10+rax*8+6],0
        je      .setup
        sub     r11,16
.setup:
        mov     r10,[r10+rax*8]
        cmp     [r11],r10
        jne     fail
        cmp     eax,0
        je      .lang
        cmp     eax,1
        je      .mac
        cmp     eax,3
        je      .params
        cmp     eax,5
        je      .rx_size
        cmp     eax,6
        je      .mtu
        jmp     .ok
.lang:
        mov     dword [xhci_descriptor],0x04090304
        jmp     .ok
.mac:
        lea     r10,[mac_string]
        mov     r11,[r10]
        mov     [xhci_descriptor],r11
        mov     r11,[r10+8]
        mov     [xhci_descriptor+8],r11
        mov     r11,[r10+16]
        mov     [xhci_descriptor+16],r11
        mov     r11w,[r10+24]
        mov     [xhci_descriptor+24],r11w
        jmp     .ok
.params:
        lea     r10,[parameters]
        lea     r11,[xhci_descriptor]
        mov     ecx,7
.copy:
        mov     eax,[r10]
        mov     [r11],eax
        add     r10,4
        add     r11,4
        loop    .copy
        jmp     .ok
.rx_size:
        cmp     dword [rdx-8],4
        jne     fail
        cmp     dword [xhci_descriptor],65536
        jne     fail
        jmp     .out_stage
.mtu:
        cmp     dword [rdx-8],2
        jne     fail
        cmp     word [xhci_descriptor],1514
        jne     fail
.out_stage:
        cmp     dword [rdx-4],(XHCI_TRB_DATA_STAGE shl 10) or 1
        jne     fail
.ok:
cpu_com1_puts:
net_noop:
        xor     eax,eax
        ret

include '../../kernel/drivers/usb/xhci-control.inc'
include '../../kernel/drivers/usb/xhci-bulk.inc'
include '../../kernel/drivers/usb/cdc-notify.inc'
include '../../kernel/drivers/usb/cdc-ecm.inc'
include '../../kernel/drivers/usb/cdc-ncm.inc'
include '../../kernel/drivers/usb/rndis.inc'
include '../../kernel/drivers/usb/network-bulk.inc'
include '../../kernel/drivers/usb/network-notify.inc'
include '../../kernel/drivers/net/link-state.inc'

setups dq 0x0004000003000680, 0x001a040903010680, 0x0000000000010900
       dq 0x001c0003000080a1, 0x0000000300008421, 0x0004000300008621
       dq 0x0002000300008821, 0x0000000500010b01, 0x00000003000c4321
mac_string db 26,3
           du '525400123456'
parameters dw 28,3
           dd 131072
           dw 4,0,4,0
           dd 4096
           dw 128,16,64,8

descriptors:
        db 9,2
        dw descriptors.bytes
        db 2,1,0,0x80,50
        db 9,4,3,0,1,2,0x0d,0,0
        db 5,0x24,6,3,5
        db 13,0x24,0x0f,1,0,0,0,0
        dw 1514,0
        db 0
        db 6,0x24,0x1a,0,1,9
        db 7,5,0x81,3,8,0,8
        db 9,4,5,0,0,0x0a,0,1,0
        db 9,4,5,1,2,0x0a,0,1,0
        db 7,5,2,2,64,0,0
        db 7,5,0x83,2,64,0,0
.bytes = $-descriptors

ntb:
        db 'NCMH'
        dw 12,0,.end-ntb,.first-ntb
.first: db 'NCM0'
        dw 20,.second-ntb,.a-ntb,14,.b-ntb,14,0,0
.second: db 'NCM1'
        dw 16,.first-ntb,.c-ntb,18,0,0
.a:     db 'A',13 dup 0
.b:     db 'B',13 dup 0
.c:     db 'C',17 dup 0
.end:

section '.data' data readable writeable
xhci_retire_trb: dq 0
xhci_current_device:    dq 0
xhci_port_protocol:     dw 0,2
xhci_doorbells:         dq 0
xhci_dma_delta:         dq 4096
xhci_control_index:     dd 0
xhci_control_cycle:     dd 1
xhci_retained_slots:    dd 0
xhci_current_id:        dd 0
xhci_current_revision: dw 0
xhci_current_serial_index: db 0
xhci_config_count:      db 1
control_count:          dd 0
dequeue_seen:           dd 0
doorbells:              dd 4 dup 0
xhci_tsc_hz:            dq 0
usb_net_tx_buffer:      dq 0
usb_net_rx_buffer:      dq 0
usb_net_tx_trb:         dq 0
usb_net_rx_trb:         dq 0
usb_net_notify_trb:     dq 0
rndis_runtime_trb:      dq 0
rndis_runtime_device:   dq 0
usb_net_pipes:          rb 2*USB_BULK_PIPE_SIZE
usb_net_notify_pipe:    rb CDC_NOTIFY_SIZE
rndis_runtime_index:    dd 0
rndis_runtime_cycle:    dd 0
rndis_runtime_received: dd 0
rndis_runtime_residue:  dd 0
usb_net_control_iface:  dd 0
usb_net_slot:           dd 0
usb_net_ring_owner:     dd 0
cdc_net_data_iface:     dd 0
cdc_net_mac_index:      dd 0
ecm_alt:                dd 0
usb_net_tx_size:        dd 0
usb_net_rx_size:        dd 0
usb_net_rx_capacity:    dd 0
usb_net_kind:           dd 0
ncm_capabilities:       dd 0
ncm_rx_capacity:        dd 0
ncm_tx_capacity:        dd 0
ncm_tx_ndp:             dd 0
ncm_tx_frame_offset:    dd 0
ncm_tx_sequence:        dw 0
rndis_tx_capacity:      dd 0
usb_net_mac:            rb 6
usb_net_failed:         db 0
usb_net_reset_network:  db 0
usb_net_carrier_down:   db 0
usb_net_speed_tail:     db 0
rndis_notification_pending: db 0
rndis_runtime_read:     db 0
rndis_runtime_disabled: db 0
net_ready:              db 0
net_carrier_down:       db 0
net_carrier_recovered:  db 0
net_tx_busy:            db 0
net_driver_kind:        dd 0
net_mac:                rb 6
net_rx_packets:         dq 0
net_tx_packets:         dq 0
net_ops:                dq 0
net_no_ops:             dq 0,0,0
net_tx_frame:           db 'N',1513 dup 0
        align 4096
endpoint_context:       rb 8192
xhci_input_ctx:         rb 4096
xhci_descriptor:        rb 4096
usb_net_rings:          rb 8192
usb_net_notify_ring:    rb 4096
usb_net_notify_data:    rb USB_NET_NOTIFY_BYTES
rndis_runtime_data:     rb RNDIS_RESPONSE_BYTES
        align 4096
usb_net_tx_workspace:   rb 2*USB_NET_DMA_BYTES
usb_net_rx_workspace:   rb 2*USB_NET_DMA_BYTES
