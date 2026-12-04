# 32 位版硬件驱动移植对照

基准为同一工作区的 32 位源码。可装载驱动在 `kolibrios/drivers`，另有 IDE、AHCI、软驱、USB Hub 等实现在 `kolibrios/kernel/trunk`。64 位硬件寄存器访问、探测和 DMA 实现统一放在 `kernel/drivers`。目前驱动随内核静态汇编。

## 以太网

| 32 位驱动 | 64 位已接入型号 | 验证范围 |
| --- | --- | --- |
| `RTL8029.asm` | Realtek RTL8029，`10ec:8029`，16 位端口 I/O | QEMU `ne2k_pci` |
| `RTL8139.asm` | Realtek RTL8139，`10ec:8139`。PCI 修订号 `0x20` 优先使用 C+ 描述符，其他修订沿用传统模式 | QEMU `rtl8139` 已验证 C+ 收发及队列回卷 |
| `RTL8169.asm` | 首代 PCI RTL8169（`10ec:8169`，MAC 版本 1）。接入 64 位 DMA 地址和铜缆 PHY 自动协商 | QEMU 的 RTL8139C+ 覆盖共用的描述符路径。RTL8169 寄存器和 PHY 仍待真机验证，后续 RTL8169/S/SB/SC、RTL8168/8111 等派生型号待移植 |
| `i8254x.asm` | Intel 82540EM、82544GC 铜缆版、82545EM 铜缆版（`8086:100e/100c/100f`），以及 PCIe 82574L 和 82576 铜缆物理功能（`8086:10d3/10c9`） | QEMU `e1000`、`e1000-82544gc`、`e1000-82545em`、`e1000e`、`igb`。82576 使用先进收发描述符和一组队列 |
| `pcnet32.asm` | AMD PCnet-PCI，`1022:2000`，WIO、32 位描述符 | QEMU `pcnet` |
| `i8255x.asm` | Intel EtherExpress PRO/100。沿用原版 42 个 PCI ID，驱动读 EEPROM、设置 MAC，通过 CU/RU 描述符收发。 | QEMU 的 13 种 PRO/100 型号已验证收发，覆盖 82550、82551、82557、82558、82559、82562 和 82801 |
| `dec21x4x.asm` | DEC 21143（`1011:0019`），I/O BAR、SROM MAC、MII 工作模式和 DMA 描述符 | QEMU `tulip`。物理板卡的 PHY 初始化、介质选择及原版其余型号待补 |
| `3c59x`、`R6040`、`ar81xx`、`forcedeth`、`mtd80x`、`rhine`、`sis900` | 待移植 | 待验证 |

网络栈目前使用一块网卡。VirtIO 可用时优先使用，否则按 PCI 枚举顺序绑定支持的设备。网络状态和设置窗口显示实际驱动。每种已列出的 QEMU 型号都使用独立网络对端检查收发、队列回卷和桌面 Ping。PRO/100 的 82557B、82550、82559ER、82801 另测了 DNS、TFTP 和网络设置。物理网卡仍需真机验证。

## 其他设备

| 类别 | 64 位已有实现 | 32 位对照与剩余工作 |
| --- | --- | --- |
| 磁盘 | PCI IDE 的 ATA PIO 和总线主控 DMA，SATA AHCI 的 ATA DMA，LBA28/LBA48，及两类控制器的只读 ATAPI 数据光盘、运行时换盘和多会话目录定位。另有启动 RAM 盘、FAT32 临时盘、RAW 文件镜像、只读 ISO9660／Joliet 镜像、VirtIO 和 USB BOT | `trunk/blkdev` 的软驱。AHCI 还缺 NCQ 和设备热插拔。多会话已用 QEMU 注入 TOC 验证，真机仍待验证 |
| USB 主控制器 | PCI xHCI、根端口枚举 | `drivers/usb` 的 UHCI、OHCI、EHCI；`trunk/bus/usb/hub.inc` 的外部 Hub 和下游设备 |
| USB 外设 | 引导协议键鼠、部分报告协议滚轮、BOT 存储 | 完整 `usbhid`、USB CDC/RNDIS 网卡、FTDI 串口、`usbother` 与原版设备绑定接口 |
| 键鼠与串口 | 8042、PS/2、IntelliMouse、串口鼠标，16550 COM1 诊断和 COM2–4 原生串口服务 | `mouse/ps2mouse4d` 中其余型号及设置、USB 串口、DesignWare I²C HID |
| 声音 | PC 扬声器、Intel ICH 与 NVIDIA nForce/MCP 的 AC’97 PCM 输出，含 ICH4–ICH7 的 MMIO 路径。Intel HDA 支持 48 kHz 模拟立体声，耳机和扬声器或线路输出共用一条 PCM 流，具备检测能力时随耳机插拔切换。QEMU 覆盖 ICH6 和 ICH9 播放。Sound Blaster 16 支持 DSP 4.x、ISA DMA 5–7 和 44.1 kHz 立体声输出。AudioPCI 支持 ES1370 播放，并接入 ES1371、CT5880 和 EV1938 的 AC-link/SRC 初始化。CMI8338／CMI8738 支持原生 PCI DMA 和 48 kHz 模拟立体声输出。各 PCM 输出共用持久化主音量和静音 | HDA 的录音、数字输出、多声道和型号专用配置，AC’97 录音与其余控制器，CMI8x38 的数字输出、多声道和录音，Geode A5536、EMU10K1X、ES1371 系列播放待真机验证，ES137x 录音、FM801、SiS、VT823x，以及原版 sound/Infinity 混音服务。实体声卡有待验证 |
| 显示 | UEFI GOP 按显示器首选分辨率和固件提供的 RGBX 或 BGRX 模式自适应，帧缓冲映射预算为 64 MiB。QEMU 另支持 VirtIO GPU | `drivers/video` 的 RDC、Intel 显示、i915、Radeon KMS、VMware SVGA，以及其 DRM、TTM、Gallium 接口；原版 VGA/VESA 显示路径 |
| 平台与总线 | PCI 枚举、PIC、I/O APIC、LAPIC、PIT、CMOS、ACPI 电源操作 | `devman` 的完整 ACPICA 设备树、PCI 资源和中断路由、驱动注册/卸载，`gpio` 中的 86Duino |
| 温度传感器 | AMD K10Temp 的节点 0 Tctl，支持旧北桥直接读取、Family 15h 60h/70h 的索引寄存器和部分 Zen 主桥的 SMN，另有 Intel CoreTemp，通过当前核心的有效 DTS 和 TjMax 计算读数。CPUID 首页显示相应传感器和整数度数。已用模拟寄存器验证访问和换算 | 物理温度尚未验证；Tdie、CCD、多节点、Hygon 及每核枚举待补 |
| SD 主控 | 标准 PCI SDHCI 的 SD 内存卡。支持 SDSC／SDHC／SDXC、FAT32、ADMA2 和 PIO、四线 50 MHz High Speed 及单槽热换卡 | 原版目录含打包的 `sdhci.sys`。UHS 和实体控制器待移植或验证 |

`drivers/old` 另有 AGP、ATI 2D、RadeonHD 和 UART 历史实现。`drivers/unfinished` 中的 AGP、BCM57xx、CardBus 源码与 `drivers/examples` 中的驱动示例应单独核对原版可用性。

## 存储验证范围

QEMU 实测包含 PIIX IDE 主、次通道上的从盘和 ICH9 AHCI 的两个 SATA 端口。测试在超过 128 GiB 字节偏移的位置放置 FAT32 分区，进入桌面，通过 Tinypad 写文件，关机后移动端口再读回。宿主会独立校验镜像内容，并用 QEMU 总线跟踪确认 PCI IDE 读写用了 DMA。隔离夹具通过同一个驱动验证 LBA28 多扇区读取及 DMA 错误后的 PIO 恢复。实体控制器和原生模式 IDE PCI BAR 仍待单独验证。

PCI IDE 和 SATA AHCI 可向 HDD Info 提供 IDENTIFY、SMART 健康结果、属性与阈值，并处理用户确认后的启用或禁用操作。SMART 数据实时读取需要硬盘支持并已启用该功能。实体硬盘和 SSD 的 SMART 行为仍待验证。

另用 ICH9 AHCI 测试了 Ventoy 常见的介质组合：UEFI 预载桌面 RAM 盘，USB 设备没有 FAT32 数据卷，SATA 盘作为外部卷。通过 `1:/` 写入的文件在冷启动后仍可读回。

系统继续使用 FAT32，可挂载整盘、MBR 的 0x0B/0x0C 主分区和逻辑分区，以及 GPT 的 Microsoft Basic Data 分区。UEFI 内存盘可以与多个外部数据盘共存，合计最多挂载四个 FAT32 卷。PCI IDE 和 AHCI 支持同时访问多个盘，AHCI 可枚举多个控制器及端口。VirtIO 和 USB BOT 各使用一个设备实例。各驱动的测试命令和真机反馈格式见[测试文档](TESTING.md#真机反馈)。
