; EAX = NET_INFO_DRIVER, return the display name in RCX.
net_device_name:
        lea     rcx, [net_name_rtl_cp]
        cmp     eax, NET_CARD_RTL8139_CP
        je      .out
        lea     rcx, [net_name_rtl8169]
        cmp     eax, NET_CARD_RTL8169
        je      .out
        lea     rcx, [net_name_tulip]
        cmp     eax, NET_CARD_TULIP
        je      .out
        lea     rcx, [net_name_eepro]
        cmp     eax, NET_CARD_I8255X
        je      .out
        lea     rcx, [net_name_pcnet]
        cmp     eax, NET_CARD_PCNET
        je      .out
        lea     rcx, [net_name_i8254x]
        cmp     eax, NET_CARD_I8254X
        je      .out
        lea     rcx, [net_name_i82574]
        cmp     eax, NET_CARD_I82574
        je      .out
        lea     rcx, [net_name_i82576]
        cmp     eax, NET_CARD_I82576
        je      .out
        lea     rcx, [net_name_rtl8139]
        cmp     eax, NET_CARD_RTL8139
        je      .out
        lea     rcx, [net_name_rtl8029]
        cmp     eax, NET_CARD_RTL8029
        je      .out
        lea     rcx, [net_name_virtio]  ; includes earlier kernels with zeroed padding
.out:
        ret
net_name_rtl_cp  db 'Realtek RTL8139C+', 0
net_name_rtl8169 db 'Realtek RTL8169', 0
net_name_rtl8139 db 'Realtek RTL8139', 0
net_name_rtl8029 db 'Realtek RTL8029', 0
net_name_tulip   db 'DEC 21143 Tulip', 0
net_name_eepro   db 'Intel PRO/100', 0
net_name_pcnet   db 'AMD PCnet-PCI', 0
net_name_i8254x  db 'Intel 8254x Ethernet', 0
net_name_i82574  db 'Intel 82574L Ethernet', 0
net_name_i82576  db 'Intel 82576 Ethernet', 0
net_name_virtio  db 'VirtIO Ethernet', 0
