; Keep each controller's DMA, slot numbers and completion handlers private.
; The network stack binds one adapter at a time, preferring PCI order.
XHCI_HOST_LIMIT = 2
USB1_CHILD_LIMIT = 16      ; pooled full-speed hub ports
OHCI_HOST_LIMIT = 8
OHCI_PORT_LIMIT = 32       ; pooled full-speed root ports
OHCI_ROOT_PORTS = 15       ; OHCI root hub descriptor limit
UHCI_HOST_LIMIT = 8
UHCI_PORT_LIMIT = 16       ; shared among PCI companion functions
UHCI_ROOT_PORTS = 8        ; 32-byte I/O BAR with port registers at 0x10
EHCI_HOST_LIMIT = 8
EHCI_PORT_LIMIT = 32       ; pooled high-speed root ports
USB1_KEY_LIMIT = UHCI_PORT_LIMIT + OHCI_PORT_LIMIT + USB1_CHILD_LIMIT
XHCI_INSTANCE = 0
XHCI_TOTAL_ENDPOINTS = XHCI_HOST_LIMIT * XHCI_HID_ENDPOINTS
include 'xhci.asm'
namespace xhci2
XHCI_INSTANCE = 1
include 'xhci.asm'
end namespace

; Let a second USB adapter wait for the active one to disconnect. Keep
; notifications private until its operations table becomes the active one.
; Return ZF when the current network interface belongs to a USB host.
xhci_net_active:
        cmp     qword [net_ops],usb_net_net_ops
        je      .done
        cmp     qword [net_ops],xhci2.usb_net_net_ops
.done:
        ret

xhci_net_bind:
        sub     rsp,40
        call    usb_net_bind
        add     rsp,40
        jmp     xhci2.usb_net_bind

xhci_hosts_init:
        input_enter
        call    xhci_init
        mov     ebx,eax
        test    eax,eax
        jz      .done
        call    xhci2.xhci_init
        movzx   eax,byte [xhci_online]
        movzx   edx,byte [xhci2.xhci_online]
        add     eax,edx
        mov     [xhci_host_count],eax
        jz      .done
        mov     ebx,XHCI_READY
        call    xhci_merge_devices
.done:
        mov     eax,ebx
        input_leave
        ret

xhci_merge_devices:
if defined K64_USB_DIAG
        ; A new endpoint can share the same host-wide HID bit as a sibling.
        mov     byte [app_window_dirty],1
end if
        mov     al,[xhci_host_devices]
        or      al,[xhci2.xhci_host_devices]
        cmp     dword [usb1_pointer_count],0
        je      .keys
        or      al,INPUT_DEVICE_POINTER
.keys:
        cmp     dword [usb1_typing_count],0
        je      .merged
        or      al,INPUT_DEVICE_KEYBOARD
.merged:
        mov     [input_usb_devices],al
        ret

include 'usb12-bot.inc'
include 'usb12-pci.inc'
include 'ehci.inc'
include 'uhci.inc'
include 'ohci.inc'
include 'usb1-hub.inc'
include 'usb1-hid.inc'
include 'usb1-keyboard.inc'

; One contiguous writable, non-executable region in the kernel image.
include 'xhci-data.inc'
include 'ehci-data.inc'
include 'uhci-data.inc'
include 'ohci-data.inc'
        align 4096
usb1_children: db USB1_CHILD_LIMIT*USB_BOT_DEVICE_BYTES dup 0
usb1_poll_due: dq 0
usb1_cursor:   dd 0
usb1_ports:    dd 0
usb1_booting:  db 1
namespace xhci2
include 'xhci-data.inc'
end namespace
