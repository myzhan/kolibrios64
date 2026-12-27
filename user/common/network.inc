; SYS_SYSTEM native IPv4/network status and asynchronous ICMP echo.
SYSTEM_NET_INFO = 18           ; RSI = writable NET_INFO_SIZE record
SYSTEM_NET_PING = 19           ; RSI = four IPv4 octets, first in low byte
; Configurable ICMP echo. RSI destination, RDX 1..65500 data bytes,
; R8 TTL, R10 timeout in 1/100 s. RESULT returns ticks, R8 peer, R9
; reply TTL or ICMP error code. The original PING request stays fixed.
SYSTEM_NET_ECHO = 196
SYSTEM_NET_RESULT = 20         ; RAX result, RDX round-trip ticks on reply
NET_INFO_FLAGS = 0             ; qword flags
NET_FLAG_READY = 1             ; an interface is available
NET_FLAG_LINK_DOWN = 2         ; an attached interface reported loss of carrier
NET_INFO_MAC = 8               ; six wire-order bytes
NET_INFO_CONFLICTS = 14        ; u16 conflicting ARP claims, wraps at 65536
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
NET_CARD_AX88140 = 29
NET_CARD_AN985 = 30
NET_CARD_PNIC = 31
NET_CARD_MX98713 = 32
NET_CARD_MX98715 = 33
NET_CARD_FORCEDETH = 34
NET_CARD_AR81XX = 35
NET_INFO_RX = 24               ; qword count of received Ethernet frames
NET_INFO_TX = 32               ; qword count of transmitted Ethernet frames
NET_INFO_SIZE = 40

; Enumerate active IPv4 interfaces in one snapshot. RSI output, RDX record
; capacity (zero queries count). RAX count or error, never a partial list.
; Each record starts with the unchanged NET_INFO fields. Index 0 is local.
SYSTEM_NET_INTERFACES = 193

; RSI output, RDX byte capacity, R10 interface index. Returns zero or error.
SYSTEM_NET_DIAGNOSTICS = 194
; Physical IPv4 interface. R10 operation, RSI next hop (wire order).
; SET takes MAC octets in low 48 bits of RDX, R8 lifetime in seconds
; (0 = static). ANNOUNCE uses only the configured local addresses.
SYSTEM_NET_ARP = 195
NET_ARP_SET = 4
NET_ARP_REMOVE = 5
NET_ARP_ANNOUNCE = 6
NET_DIAG_MISSED = 0              ; TCP receive queue full / allocation failed
NET_DIAG_DROPPED = 8             ; invalid TCP header or checksum
NET_DIAG_QUEUED = 16             ; pending TCP input segments
NET_DIAG_COUNT = 24              ; active ARP entries, qword
NET_DIAG_TABLE = 32
NET_ARP_IP = 0
NET_ARP_MAC = 4
NET_ARP_STATE = 10               ; word, resolved (1) or pending (2)
NET_ARP_TTL = 12                 ; dword, seconds remaining or -1 for static
NET_ARP_SIZE = 16
NET_ARP_LIMIT = 20
NET_DIAG_SIZE = NET_DIAG_TABLE + NET_ARP_SIZE * NET_ARP_LIMIT
NET_FLAG_LOOPBACK = 4
NET_CARD_LOOPBACK = 36
NET_CARD_I219 = 37
NET_IF_RX_BYTES = 40           ; qword bytes delivered to the stack
NET_IF_TX_BYTES = 48           ; qword bytes submitted to the driver
NET_IF_MASK = 56
NET_IF_GATEWAY = 60
NET_IF_DNS = 64
NET_IF_MTU = 68
; Qword RX/TX pairs, in Netstat tab order.
NET_IF_IP = 72
NET_IF_ARP = 88
NET_IF_ICMP = 104
NET_IF_UDP = 120
NET_IF_TCP = 136
NET_IF_SIZE = 152
NET_IF_CAPACITY = 2            ; loopback and the selected hardware adapter
NET_PING_NONE = 0
NET_PING_PENDING = 1
NET_PING_REPLY = 2
NET_PING_TIMEOUT = 3
SYSTEM_NET_TRACE = 111        ; RSI IPv4 wire order, RDX TTL (1..255)
NET_TRACE_HOP = 4             ; NET_RESULT RDX ticks, R8 responder IPv4
NET_TRACE_UNREACHABLE = 5     ; additionally R9 = ICMP destination-unreachable code

; Process-default UDP endpoint. Receive returns source in RDX / R8.
SYSTEM_NET_UDP_OPEN = 21       ; RSI port (0 selects an ephemeral port)
SYSTEM_NET_UDP_SEND = 22       ; RSI data, RDX length, R10 IPv4, R8 port
SYSTEM_NET_UDP_RECV = 23       ; RSI output, RDX capacity; RAX length
SYSTEM_NET_UDP_CLOSE = 24
; Independent UDP endpoints. OPEN: RSI local port (0 for ephemeral),
; RAX positive handle, RDX actual port. SEND/RECV take the same arguments
; as the default endpoint plus R9=handle. CLOSE takes RSI=handle.
SYSTEM_NET_DGRAM_OPEN = 187
SYSTEM_NET_DGRAM_SEND = 188
SYSTEM_NET_DGRAM_RECV = 189
SYSTEM_NET_DGRAM_CLOSE = 190

; Connect a UDP socket to a unicast peer. R9 handle (0 = default),
; R10 IPv4, R8 port. Both zero disconnect. Changing peer requires an
; empty RX queue and idle transmitter. SEND with R10=R8=0 uses the peer.
; Packets from other addresses or ports never enter a connected queue.
SYSTEM_NET_DGRAM_CONNECT = 198

; PPPoE diagnostic dialer. Only the owner receives control notifications.
SYSTEM_PPPOE_OPEN = 199       ; start discovery on the active Ethernet adapter
SYSTEM_PPPOE_NEXT = 200       ; RAX discovery code or host-order PPP protocol
SYSTEM_PPPOE_CLOSE = 201      ; queue PADT for an established session
PPPOE_OFFER = 0x07
PPPOE_CONFIRMED = 0x65
PPPOE_TERMINATED = 0xa7
PPPOE_LCP = 0xc021
PPPOE_CBCP = 0xc029
PPPOE_PAP = 0xc023
PPPOE_CHAP = 0xc223
PPPOE_IPCP = 0x8021
PPPOE_CCP = 0x80fd

; Original IP_TTL. RSI=1..255 sets, RSI=0 reads. RAX returns the TTL.
; Handle 0 selects the default endpoint. Accepted TCP streams inherit
; the listener value. Multicast keeps its separate one-hop limit.
SYSTEM_NET_DGRAM_TTL = 202    ; R9 UDP handle
SYSTEM_NET_STREAM_TTL = 203   ; R10 TCP stream or listener handle
NET_SOCKET_TTL = 128

; Original MSG_PEEK returns byte counts without copying or consuming.
; Handle zero selects the caller's default socket.
SYSTEM_NET_DGRAM_PEEK = 191   ; R9 handle, first datagram length or zero
SYSTEM_NET_STREAM_PEEK = 192  ; R10 handle, unread bytes, AGAIN if empty, zero at EOF
NET_UDP_PAYLOAD = 1472        ; payload fitting one Ethernet frame
; UDP destinations in 224/4 use the mapped Ethernet group MAC and TTL 1.
; Local port bindings receive matching group frames delivered by the NIC.
NET_UDP_MAX = 65507           ; IPv4 datagram, excluding IP and UDP headers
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
; Send copies into a 128 KiB ring. Its return value counts queued bytes,
; not acknowledgements. Send/receive can return a short byte count or
; NET_TCP_AGAIN when no progress is possible. Receive returns
; zero after the peer's FIN and all buffered data, or a negative error.
; Move the connected default TCP endpoint to a live direct child (RSI PID).
; RAX 0 on success. Neither a missing child nor a busy child changes ownership.
SYSTEM_NET_TCP_TRANSFER = 205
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

; BIND reserves RSI local port (0 = ephemeral), RDX local IPv4 (0 = any).
; RAX = owned handle, RDX = assigned port. Ports use host order.
SYSTEM_NET_STREAM_BIND = 210
SYSTEM_NET_STREAM_LISTEN = 211  ; R10 bound handle, RDX backlog
SYSTEM_NET_STREAM_CONNECT = 212 ; R10 bound handle, RSI peer IPv4, RDX port
SYSTEM_NET_STREAM_ENDPOINT = 213 ; R10 handle, RSI 0 local or 1 peer
                                 ; RAX = IPv4 | (port << 32)
SYSTEM_NET_DGRAM_BIND = 214     ; like STREAM_BIND, returns a DGRAM handle

; Listener shares the stream handle namespace. Close with STREAM_CLOSE.
SYSTEM_NET_TCP_LISTEN = 66      ; RSI local port (1..65535), RDX backlog (clamped to 20)
SYSTEM_NET_TCP_ACCEPT = 67      ; R10 listener handle; RAX stream or NET_TCP_AGAIN
                              ; On success RDX IPv4 wire order, R8 peer port

; Native DHCP acquisition on the selected interface. Existing static
; settings stay in place until an ACK is validated and applied.
; Reload NETWORK.INI with the boot policy. Busy interfaces return -12.
SYSTEM_NET_RECONFIGURE = 153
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

; Read-only native socket snapshot. RSI = buffer, RDX = byte capacity.
; Both zero query the count. Short buffers return -10 without a partial copy.
; UDP diagnostic numbers are local port + 16. TCP IDs start at 65552.
SYSTEM_SOCKET_SNAPSHOT = 129
SOCKET_RECORD_LIMIT = 65535 + 16 ; legacy buffer size, query actual count before allocation
SOCKET_RECORD_SIZE = 16
SOCKET_RECORD_NUMBER = 0       ; u32, 1-based
SOCKET_RECORD_PROTOCOL = 4     ; u8, 17 UDP or 6 TCP
SOCKET_RECORD_STATE = 5        ; u8, UDP transmit state or TCP state
SOCKET_RECORD_PORT = 6         ; u16, local port in host order
SOCKET_RECORD_PID = 8          ; u64, zero for a detached TCP connection
