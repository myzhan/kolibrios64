# Kernel drivers

| Directory | Hardware and firmware adapters | Kernel consumers |
| --- | --- | --- |
| `bus` | PCI configuration access, bridge topology, conventional and ARI enumeration, BARs, bridge windows, capability lists and VirtIO transport | VirtIO block, GPU, Ethernet and the native PCI inventory service |
| `platform` | 8259 PIC, I/O APIC, PCI INTx, single-vector MSI and 82576 MSI-X routing, local APIC PIT calibration, ACPI power registers, battery sampling and northbridge bus disconnect | Interrupt routing, desktop timer, BI, APM and KBD |
| `input` | Microsoft serial mice on COM2–4 | Keyboard translation and mouse event queues |
| `i2chid` | PCI-visible Intel LPSS and fixed-address AMD FCH DesignWare masters already powered by firmware. One relative or absolute HID pointer or Precision Touchpad. Tracks up to five contacts, scrolling, taps and drag. Reload [touchpad] settings with tpreload | Desktop input and shared HID decoder |
| `usb` | Full-speed UHCI (up to eight controllers sharing 16 root ports) and OHCI support nested hubs with 16 shared downstream ports. OHCI and high-speed EHCI each support up to eight controllers with 32 root ports per family. All three support per-port BOT storage hotplug. UHCI and OHCI schedule Boot and report keyboards, relative pointers and tablets through periodic queues. They share HID layouts, media keys, button state and key ownership with xHCI. Two PCI xHCI hosts with independent handover, rings, root-port and USB 2.0 hub hotplug. The xHCI hosts support HID, Mass Storage BOT, FT232, CDC-ACM, CDC-ECM, CDC-NCM and RNDIS | Input queues, USB block backend, native serial service and Ethernet |
| `video` | UEFI GOP framebuffer handover and VirtIO GPU scanout | Video primitives and the desktop compositor |
| `block` | PCI NVMe namespaces and controller health, PCI IDE ATA PIO and DMA, SATA AHCI DMA, ATA SMART and power modes, ATAPI data discs through IDE and AHCI, legacy and modern PCI VirtIO block, firmware-backed RAM disks, sparse temporary media and file-backed images | Block API, FAT32 and ISO9660/Joliet |
| `sensors` | AMD K10Temp northbridge, AMD/Hygon SMN root mapping and Intel per-processor DTS | AMD Temperature node data and the CPUID Sensors tab |
| `net` | RTL8029 NE2000, RTL8139/C+, PCI RTL8169/8110/S/SB/SC, DEC 21143 Tulip, Intel PRO/100 (8255x), Intel 8254x, I218-V (2), Cannon Point I219-LM/V (6/7), AMD PCnet and legacy/modern PCI VirtIO Ethernet | Ethernet, ARP, IPv4, ICMP, UDP and TCP |
| `audio` | PIT channel 2, PC speaker gate, ICH/nForce AC’97, Intel-compatible HDA with CORB/RIRB and PCI DMA, and Sound Blaster 16 through ISA DMA | Timed notes, speaker sequences and 48 kHz mono/stereo signed 16-bit PCM |
| `rtc` | CMOS date and time | System calls and the tray clock |
| `serial` | 16550-compatible COM1 boot/panic output and COM2–4 UART service | Kernel diagnostics and process-owned serial I/O |

The kernel statically assembles hardware drivers. [services.inc](services.inc) manages [loadable user-mode driver services](../../drivers/README.md), including their request buffers and lifetime handles. Subsystem assembly files include driver code and state at the existing RX and RW/NX image boundaries. Public interfaces and address-layout checks live with their kernel consumers. Firmware protocol discovery before the EFI handover lives in the boot loader.

[32-bit hardware coverage and verification](../../docs/DRIVER-COMPATIBILITY.md)
