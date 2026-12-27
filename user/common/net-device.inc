; EAX = NET_INFO_DRIVER, return the display name in RCX.
net_device_name:
        lea     rcx,[net_name_loopback]
        cmp     eax,NET_CARD_LOOPBACK
        je      .out
        lea     rcx,[net_name_ar81xx]
        cmp     eax,NET_CARD_AR81XX
        je      .out
        lea     rcx,[net_name_forcedeth]
        cmp     eax,NET_CARD_FORCEDETH
        je      .out
        lea     rcx,[net_name_vortex]
        cmp     eax,NET_CARD_3C59X_VORTEX
        je      .out
        lea     rcx,[net_name_3c59x]
        cmp     eax,NET_CARD_3C59X
        je      .out
        lea     rcx,[net_name_rtl8168]
        cmp     eax,NET_CARD_RTL8168
        je      .out
        lea     rcx,[net_name_rtl810x]
        cmp     eax,NET_CARD_RTL810X
        je      .out
        lea     rcx,[net_name_sis900]
        cmp     eax,NET_CARD_SIS900
        je      .out
        lea     rcx,[net_name_mtd]
        cmp     eax,NET_CARD_MTD80X
        je      .out
        lea     rcx,[net_name_r6040]
        cmp     eax,NET_CARD_R6040
        je      .out
        lea     rcx,[net_name_rhine]
        cmp     eax,NET_CARD_RHINE
        je      .out
        lea     rcx, [net_name_ecm]
        cmp     eax, NET_CARD_USB_ECM
        je      .out
        lea     rcx, [net_name_rndis]
        cmp     eax, NET_CARD_USB_RNDIS
        je      .out
        lea     rcx, [net_name_ncm]
        cmp     eax, NET_CARD_USB_NCM
        je      .out
        lea     rcx, [net_name_rtl_cp]
        cmp     eax, NET_CARD_RTL8139_CP
        je      .out
        lea     rcx, [net_name_rtl8169]
        cmp     eax, NET_CARD_RTL8169
        je      .out
        lea     rcx, [net_name_tulip]
        cmp     eax, NET_CARD_TULIP
        je      .out
        lea     rcx,[net_name_dec21040]
        cmp     eax,NET_CARD_DEC21040
        je      .out
        lea     rcx,[net_name_dec21041]
        cmp     eax,NET_CARD_DEC21041
        je      .out
        lea     rcx,[net_name_dec21140]
        cmp     eax,NET_CARD_DEC21140
        je      .out
        lea     rcx,[net_name_ax88140]
        cmp     eax,NET_CARD_AX88140
        je      .out
        lea     rcx,[net_name_an985]
        cmp     eax,NET_CARD_AN985
        je      .out
        lea     rcx,[net_name_pnic]
        cmp     eax,NET_CARD_PNIC
        je      .out
        lea     rcx,[net_name_mx98713]
        cmp     eax,NET_CARD_MX98713
        je      .out
        lea     rcx,[net_name_mx98715]
        cmp     eax,NET_CARD_MX98715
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
        lea     rcx, [net_name_i82542]
        cmp     eax, NET_CARD_I82542
        je      .out
        lea     rcx, [net_name_intel_fiber]
        cmp     eax, NET_CARD_I8254X_FIBER
        je      .out
        lea     rcx, [net_name_i82574]
        cmp     eax, NET_CARD_I82574
        je      .out
        lea     rcx, [net_name_i82576]
        cmp     eax, NET_CARD_I82576
        je      .out
        lea     rcx, [net_name_i219]
        cmp     eax, NET_CARD_I219
        je      .out
        lea     rcx, [net_name_i218]
        cmp     eax, NET_CARD_I218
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
net_name_rtl8168 db 'Realtek RTL8168/8111', 0
net_name_rtl810x db 'Realtek RTL810x', 0
net_name_rtl8139 db 'Realtek RTL8139', 0
net_name_rtl8029 db 'Realtek RTL8029', 0
net_name_ar81xx db 'Atheros AR81xx Ethernet',0
net_name_forcedeth db 'NVIDIA nForce Ethernet',0
net_name_sis900  db 'SiS 900/7016 Ethernet', 0
net_name_3c59x   db '3Com EtherLink XL', 0
net_name_vortex  db '3Com Fast EtherLink Vortex', 0
net_name_mtd     db 'Myson MTD80x Ethernet', 0
net_name_r6040   db 'RDC R6040 Ethernet', 0
net_name_rhine   db 'VIA Rhine Ethernet', 0
net_name_tulip   db 'DEC 21143 Tulip', 0
net_name_dec21040 db 'DEC 21040 Tulip',0
net_name_dec21041 db 'DEC 21041 Tulip',0
net_name_dec21140 db 'DEC 21140 Tulip',0
net_name_ax88140 db 'ASIX AX88140',0
net_name_an985   db 'ADMtek AN985',0
net_name_pnic    db 'Lite-On LC82C168 PNIC',0
net_name_mx98713 db 'Macronix MX98713/A',0
net_name_mx98715 db 'Macronix MX98715',0
net_name_eepro   db 'Intel PRO/100', 0
net_name_pcnet   db 'AMD PCnet-PCI', 0
net_name_i8254x  db 'Intel 8254x Ethernet', 0
net_name_i82542  db 'Intel 82542 Fiber', 0
net_name_intel_fiber db 'Intel 8254x 1000BASE-X', 0
net_name_i82574  db 'Intel 82574L Ethernet', 0
net_name_i82576  db 'Intel 82576 Ethernet', 0
net_name_i219    db 'Intel I219 Ethernet', 0
net_name_i218    db 'Intel I218-V Ethernet', 0
net_name_virtio  db 'VirtIO Ethernet', 0
net_name_ecm     db 'USB CDC-ECM', 0
net_name_rndis   db 'USB RNDIS', 0
net_name_ncm     db 'USB CDC-NCM', 0
net_name_loopback db 'Loopback', 0
