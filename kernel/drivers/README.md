# Kernel drivers

| Directory | Hardware and firmware adapters | Kernel consumers |
| --- | --- | --- |
| `bus` | PCI configuration access, BDF enumeration and VirtIO PCI capabilities | VirtIO block, GPU, Ethernet and the native PCI inventory service |
| `platform` | 8259 PIC, I/O APIC, local APIC PIT calibration and ACPI power registers | Interrupt routing and desktop timer |
| `input` | 8042 controller, independent PS/2 device probes, IRQ byte acquisition and Microsoft serial mice on COM2–4 | Keyboard translation and mouse event queues |
| `usb` | PCI xHCI handover, rings, root-port and USB 2.0 hub enumeration and hotplug, HID, Mass Storage BOT, FT232, CDC-ACM, CDC-ECM, CDC-NCM and RNDIS | Input queues, USB block backend, native serial service and Ethernet |
| `video` | UEFI GOP framebuffer handover and VirtIO GPU scanout | Video primitives and the desktop compositor |
| `block` | PCI IDE ATA PIO, SATA AHCI DMA, ATAPI data discs through IDE and AHCI, legacy and modern PCI VirtIO block, firmware-backed RAM disks, sparse temporary media and file-backed images | Block API, FAT32 and ISO9660/Joliet |
| `sensors` | AMD K10Temp northbridge, Zen SMN and Intel on-core DTS | Tctl and core temperature syscalls in the CPUID information window |
| `net` | RTL8029 NE2000, RTL8139/C+, PCI RTL8169/8110/S/SB/SC, DEC 21143 Tulip, Intel PRO/100 (8255x), Intel 8254x, AMD PCnet and legacy/modern PCI VirtIO Ethernet | Ethernet, ARP, IPv4, ICMP, UDP and TCP |
| `audio` | PIT channel 2, PC speaker gate, ICH/nForce AC’97, Intel-compatible HDA with CORB/RIRB and PCI DMA, and Sound Blaster 16 through ISA DMA | Timed notes, speaker sequences and 48 kHz mono/stereo signed 16-bit PCM |
| `rtc` | CMOS date and time | System calls and the tray clock |
| `serial` | 16550-compatible COM1 boot/panic output and COM2–4 UART service | Kernel diagnostics and process-owned serial I/O |

The kernel statically assembles drivers. Subsystem assembly files include driver code and state at the existing RX and RW/NX image boundaries. Public interfaces and address-layout checks live with their kernel consumers. Firmware protocol discovery before the EFI handover lives in the boot loader.

[32-bit hardware coverage and verification](../../docs/DRIVER-COMPATIBILITY.md)
