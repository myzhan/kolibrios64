; SYS_SYSTEM native IPv4/network status and asynchronous ICMP echo.
SYSTEM_NET_INFO = 18           ; RSI = writable NET_INFO_SIZE record
SYSTEM_NET_PING = 19           ; RSI = four IPv4 octets, first in low byte
SYSTEM_NET_RESULT = 20         ; RAX result, RDX round-trip ticks on reply
NET_INFO_FLAGS = 0             ; qword flags
NET_FLAG_READY = 1             ; an interface is available
NET_FLAG_LINK_DOWN = 2         ; an attached interface reported loss of carrier
NET_INFO_MAC = 8               ; six wire-order bytes
NET_INFO_IPV4 = 16             ; four wire-order bytes
NET_INFO_DRIVER = 20           ; dword in the existing record padding
NET_CARD_VIRTIO = 1
NET_CARD_RTL8139 = 2
NET_CARD_RTL8029 = 3
NET_CARD_I8254X = 4
NET_CARD_PCNET = 5
NET_CARD_I8255X = 6
NET_CARD_TULIP = 7
NET_CARD_RTL8139_CP = 8
NET_CARD_RTL8169 = 9
NET_CARD_I82574 = 10
NET_CARD_I82576 = 11
NET_CARD_USB_ECM = 12
NET_CARD_USB_RNDIS = 13
NET_CARD_USB_NCM = 14
NET_CARD_RHINE = 15
NET_CARD_R6040 = 16
NET_CARD_MTD80X = 17
NET_CARD_SIS900 = 18
NET_CARD_RTL8168 = 19
NET_CARD_RTL810X = 20
NET_CARD_3C59X = 21
NET_CARD_3C59X_VORTEX = 22
NET_CARD_DEC21040 = 23
NET_CARD_DEC21041 = 24
NET_CARD_DEC21140 = 25
NET_CARD_I82542 = 26
NET_CARD_I8254X_FIBER = 27
NET_CARD_I218 = 28
NET_INFO_RX = 24               ; qword count of received Ethernet frames
NET_INFO_TX = 32               ; qword count of transmitted Ethernet frames
NET_INFO_SIZE = 40
NET_PING_NONE = 0
NET_PING_PENDING = 1
NET_PING_REPLY = 2
NET_PING_TIMEOUT = 3

; One UDP endpoint per process. Receive returns source in RDX / R8.
SYSTEM_NET_UDP_OPEN = 21       ; RSI port (0 selects an ephemeral port)
SYSTEM_NET_UDP_SEND = 22       ; RSI data, RDX length, R10 IPv4, R8 port
SYSTEM_NET_UDP_RECV = 23       ; RSI output, RDX capacity; RAX length
SYSTEM_NET_UDP_CLOSE = 24
NET_UDP_PAYLOAD = 1472
NET_UDP_AGAIN = -12
NET_UDP_UNREACHABLE = -7

; Static IPv4 settings. Values are four wire-order bytes each.
SYSTEM_NET_CONFIG = 25        ; RSI writable NET_CONFIG_SIZE record
SYSTEM_NET_CONFIG_SET = 26    ; RSI readable NET_CONFIG_SIZE record
NET_CFG_ADDRESS = 0
NET_CFG_MASK = 4
NET_CFG_GATEWAY = 8
NET_CFG_DNS = 12
NET_CONFIG_SIZE = 16

; One outbound IPv4 byte stream per process. Connect queues an active open.
; Send/receive return a short byte count or NET_TCP_AGAIN; receive returns
; zero after the peer's FIN and all buffered data, or a negative error.
SYSTEM_NET_TCP_CONNECT = 45    ; RSI IPv4 wire order, RDX remote port
SYSTEM_NET_TCP_SEND = 46       ; RSI input, RDX bytes (nonzero)
SYSTEM_NET_TCP_RECV = 47       ; RSI output, RDX capacity (nonzero)
SYSTEM_NET_TCP_CLOSE = 48      ; release ownership, finish queued sends and FIN
NET_TCP_AGAIN = -12

SYSTEM_NET_TCP_STATUS = 51     ; RAX 0 opening, 1 connected (including buffered EOF), negative on failure

; Independent streams owned by this process, e.g. FTP control and data.
; OPEN takes RSI=IPv4 and RDX=port and returns a positive handle. The
; remaining operations take that handle in R10, with normal TCP buffer
; and result conventions. All remaining handles close on process exit.
SYSTEM_NET_STREAM_OPEN = 52
SYSTEM_NET_STREAM_SEND = 53
SYSTEM_NET_STREAM_RECV = 54
SYSTEM_NET_STREAM_CLOSE = 55
SYSTEM_NET_STREAM_STATUS = 56

; Listener shares the stream handle namespace. Close with STREAM_CLOSE.
SYSTEM_NET_TCP_LISTEN = 66      ; RSI local port (1..65535), RDX backlog (1..7)
SYSTEM_NET_TCP_ACCEPT = 67      ; R10 listener handle; RAX stream or NET_TCP_AGAIN
                              ; On success RDX IPv4 wire order, R8 peer port

; Native DHCP acquisition on the selected interface. Existing static
; settings stay in place until an ACK is validated and applied.
SYSTEM_NET_DHCP_START = 69
SYSTEM_NET_DHCP_STATUS = 70     ; RAX state, RDX acquired lease seconds (0 when absent)
DHCP_IDLE = 0
DHCP_DISCOVER = 1
DHCP_REQUEST = 2
DHCP_BOUND = 3
DHCP_TIMEOUT = 4
DHCP_REJECTED = 5
DHCP_LINK_PROBE = 6            ; Auto is probing an IPv4 link-local address
DHCP_LINK_LOCAL = 7            ; Auto has claimed a link-local address
