# 32 位版硬件驱动移植对照

基准为同一工作区的 32 位源码。可装载驱动在 `kolibrios/drivers`，另有 IDE、AHCI、软驱、USB Hub 等实现在 `kolibrios/kernel/trunk`。64 位硬件寄存器访问、探测和 DMA 实现统一放在 `kernel/drivers`。目前驱动随内核静态汇编。

在 Shell 运行 `lsmod` 可查看这次启动实际绑定的原生驱动、类别和实例数。[测试文档](TESTING.md#原生驱动清单)

## 以太网

| 32 位驱动 | 64 位已接入型号 | 验证范围 |
| --- | --- | --- |
| `RTL8029.asm` | Realtek RTL8029，`10ec:8029`，16 位端口 I/O | QEMU `ne2k_pci` |
| `RTL8139.asm` | Realtek RTL8139，`10ec:8139`。PCI 修订号 `0x20` 优先使用 C+ 描述符，可通过端口或 MMIO 访问寄存器。其他修订沿用传统模式 | QEMU `rtl8139` 用于验证 C+ 收发及队列回卷 |
| `RTL8169.asm` | PCI RTL8169／8110 的六种 MAC 修订，接入原版的 `10ec:8169`、`10ec:8167`、`16ec:0116`、`1186:4300`。PCIe RTL8168／8111（`10ec:8168`）和 RTL810x（`10ec:8136`）按 MAC 签名识别，优先通过 MMIO 访问寄存器，支持 PHYAR、两种 OCP 通道、自动协商和链路状态 | QEMU 夹具模拟 PHY 寄存器，使用 RTL8139C+ 执行实际的描述符 DMA。实体板卡待验证，个别修订的专用 PHY 固件和板级初始化待补 |
| `i8254x.asm` | Intel 82542、82543GC、82544EI、82545EM／GM、82546EB／GB 光纤及 GM／GB 内部 SerDes（9 个 PCI ID），82540EM／EP、82541EI／ER／GI／PI、82543GC、82544EI／GC、82545EM／GM、82546EB／GB、82547EI／GI 铜缆版（29 个 PCI ID），以及 PCIe 82574L 和 82576 铜缆物理功能（`8086:10d3/10c9`） | QEMU `e1000`、`e1000-82544gc`、`e1000-82545em`、`e1000e`、`igb`。夹具覆盖光纤和 SerDes、82543GC 的 GPIO MDIO、82541／82547 的 IGP PHY、82544 PCI-X 发送对齐、82547EI 半双工 FIFO 及双口 MAC 分配。实体板卡待验证。82576 使用先进收发描述符和一组队列 |
| `i8254x.asm` | Intel I218-V (2)（`8086:15a1`）通过独立的 PCH 初始化接入原有 Intel 收发引擎，支持从 PCH Flash 回读站点地址和板级 PHY 配置表 | QEMU `e1000e` 夹具覆盖 D0、SMBus 恢复、PCH Flash 回退、PHY 分页和固件信号量，以及 ARP、Ping、持续收发和载波切换。实体板卡待验证 |
| `pcnet32.asm` | AMD PCnet-PCI，`1022:2000`，WIO、32 位描述符 | QEMU `pcnet` |
| `i8255x.asm` | Intel EtherExpress PRO/100。沿用原版 42 个 PCI ID，驱动读 EEPROM、设置 MAC，通过 CU/RU 描述符收发。 | QEMU 的 13 种 PRO/100 型号已验证收发，覆盖 82550、82551、82557、82558、82559、82562 和 82801 |
| `dec21x4x.asm` | DEC 21040（`1011:0002`）、21041（`1011:0014`）、21140（`1011:0009`）和 21143（`1011:0019`）。21040 和兼容模式的 21041 使用字节 PROM，其余使用 6 位或 8 位地址的 SROM。21040／21041 支持 10BASE-T。21140 支持 SROM 的 MII 初始化与协商和固定 10BASE-T／100BASE-TX 模式，21142／21143 支持外置 MII、内置 NWay、固定 SIA 介质和 CSR15 板级复位，21143 支持固定 SYM 介质 | QEMU `tulip` 验证 21143，寄存器夹具覆盖 21143 的 MII、SIA、SYM 和 NWay 以及 21040、21041 和 21140。实体板卡、BNC／AUI／光纤动态切换和兼容芯片仍待验证或移植 |
| `usbnet/usbcdc.asm` | USB CDC-ECM 与 CDC-NCM，支持 1500 字节 MTU 和载波通知。NCM 使用 NTB16，每个接收块可含多帧 | ECM 以 QEMU `usb-net` 验证收发及热插拔，NCM 和载波变化以 QEMU 控制器夹具验证。实体设备和 NCM 1.1 扩展待补 |
| `usbnet/usbrndis.asm` | USB RNDIS，控制握手、MAC 查询、帧封装、1500 字节 MTU、载波通知和设备端 Keepalive 应答 | QEMU `usb-net` 收发、桌面联网及热插拔，运行时通知由 QEMU 夹具验证。真机待验证 |
| `rhine.asm` | VIA Rhine I、II、III，原版 PCI ID `1106:3043`、`1106:6100`、`1106:3065`、`1106:3106`、`1106:3053`。端口 I/O、32 位链式 DMA、MII 链路及双工检测、发送超时恢复 | QEMU PCI 寄存器夹具。实体板卡和 EEPROM 差异待验证 |
| `R6040.asm` | RDC R6040（`17f3:6040`），端口 I/O、32 位链式 DMA、自动发现 PHY、双工切换和发送超时恢复 | QEMU PCI 与寄存器夹具。实体 NIC 和 IC Plus 交换芯片路径待验证 |
| `mtd80x.asm` | Myson MTD800、MTD803、MTD891（`1516:0800`、`1516:0803`、`1516:0891`）。端口 I/O、链式 DMA、片内 PHY 与外接 MDIO、速率协商及收发恢复 | QEMU PCI、MDIO 与 DMA 夹具。实体网卡待验证 |
| `sis900.asm` | SiS 900／7016（`1039:0900`、`1039:7016`），支持 EEPROM、APC 地址重载及共享 EEPROM 仲裁，原生 MII 和 32 位链式 DMA | QEMU PCI、串行总线和 DMA 夹具覆盖代表性修订。实体板卡待验证 |
| `3c59x.asm` | 原版表中的全部 37 个 3Com PCI ID。Vortex 使用 FIFO 端口收发，上接已启用的 EISA 3c592／3c597 插槽。EtherLink XL 使用链式 DMA，支持固件已枚举的 CardBus 网卡 | QEMU 覆盖 PCI Vortex、原生 EISA 插槽和七种 EtherLink XL。CardBus 桥接器热插拔和实体网卡仍待推进 |
| `ar81xx`、`forcedeth` | 待移植 | 待验证 |

网络栈目前使用一块网卡。VirtIO 可用时优先使用，其次按 PCI 枚举顺序绑定支持的设备，最后尝试 USB CDC-ECM、CDC-NCM 或 RNDIS。网络状态和设置窗口显示实际驱动。QEMU 虚拟网卡用独立网络对端检查收发、队列回卷和桌面 Ping。PRO/100 的 82557B、82550、82559ER、82801 另测了 DNS、TFTP 和网络设置。物理网卡仍需真机验证。

## 其他设备

| 类别 | 64 位已有实现 | 32 位对照与剩余工作 |
| --- | --- | --- |
| 磁盘 | PCI IDE 的 ATA PIO 和总线主控 DMA，SATA AHCI 的 ATA DMA、单命令 NCQ、冷启动链路恢复和端口热插拔，LBA28/LBA48，及两类控制器的只读 ATAPI 数据光盘、运行时换盘和多会话目录定位。另有启动 RAM 盘、FAT32 临时盘、RAW 文件镜像、只读 ISO9660／Joliet 镜像、VirtIO 和 USB BOT | `trunk/blkdev` 的软驱和 AHCI 多命令队列待实现。AHCI 冷启动链路恢复、热插拔和 ATAPI 多会话已用 QEMU 夹具验证，真机仍待验证 |
| USB 主控制器 | PCI xHCI，根端口和 USB 2.0 Hub 下游的枚举与热插拔；先向固件申请控制权，再探测物理 PS/2 | `drivers/usb` 的 UHCI、OHCI、EHCI，多 xHCI 控制器及真机高速 Hub 的事务转换验证 |
| USB 外设 | 引导协议键鼠、报告协议指针的 1–32 位坐标、32 键掩码及跨 Report ID 的双轴滚轮、HID 笔与单点触摸、BOT 存储、FT232 和 CDC-ACM USB 串口、CDC-ECM、CDC-NCM 与 RNDIS 网卡 | 笔压、多点触摸及其他通用 `usbhid` 用法、CDC-ACM 通知与多路设备、FTDI 其他型号、`usbother` 与原版设备绑定接口 |
| 键鼠与串口 | 8042、PS/2、IntelliMouse、Explorer 侧键和双轴滚轮、可选旧式双滚轮编码、串口鼠标，16550 COM1 诊断、COM2–4、FT232 COM5 和 CDC-ACM COM6 原生串口服务 | Explorer 与旧式双滚轮真机验证、DesignWare I²C HID、CDC-ACM 真机验证 |
| 声音 | PC 扬声器、Intel ICH 与 NVIDIA nForce/MCP 的 AC’97 PCM 输出，含 ICH4–ICH7 的 MMIO 路径。SiS 7012 支持主 AC’97 编解码器和 48 kHz 模拟立体声输出。Intel HDA 支持 48 kHz 模拟立体声，耳机和扬声器或线路输出共用一条 PCM 流，具备检测能力时随耳机插拔切换。QEMU 覆盖 ICH6 和 ICH9 播放。Sound Blaster 16 支持 DSP 4.x、ISA DMA 5–7 和 44.1 kHz 立体声输出。AudioPCI 支持 ES1370 播放，并接入 ES1371、CT5880 和 EV1938 的 AC-link/SRC 初始化。CMI8338／CMI8738 支持原生 PCI DMA 和 48 kHz 模拟立体声输出。ForteMedia FM801 支持主 AC’97 编解码器、双缓冲 DMA 和 48 kHz 模拟立体声输出。VIA VT82C686／VT823x 支持 AC-link、描述符 DMA 和 48 kHz 模拟立体声输出。各 PCM 输出共用持久化主音量和静音 | HDA 的录音、数字输出、多声道和型号专用配置，AC’97 录音与其余控制器，CMI8x38 的数字输出、多声道和录音，Geode A5536、EMU10K1X、ES1371 系列播放待真机验证，ES137x 录音、FM801、SiS 和 VIA 的录音及次级编解码器、VIA 多声道和 S/PDIF，以及原版 sound/Infinity 混音服务。实体声卡有待验证 |
| 显示 | UEFI GOP 按显示器首选分辨率和固件提供的 RGBX 或 BGRX 模式自适应，帧缓冲映射预算为 64 MiB；首帧后按变化的行区间更新。QEMU 另支持 VirtIO GPU | `drivers/video` 的 RDC、Intel 显示、i915、Radeon KMS、VMware SVGA，以及其 DRM、TTM、Gallium 接口；原版 VGA/VESA 显示路径 |
| 平台与总线 | PCI 枚举、PIC、I/O APIC、LAPIC、PIT、CMOS；低 4 GiB 内可完整映射的 UEFI `ResetSystem` 用于关机和重启，另保留原有的有限 ACPI 回退 | `devman` 的完整 ACPICA 设备树、PCI 资源和中断路由、驱动注册/卸载，`gpio` 中的 86Duino；运行时映射超出低 4 GiB 或不支持 `EfiResetShutdown` 的固件仍可能无法关机 |
| 温度传感器 | AMD K10Temp 支持旧北桥多个直接访问节点、Family 15h 60h／70h 的索引寄存器及部分 Zen 的节点 0 SMN。AMD Temperature 显示 Tctl、支持型号的 Tdie 和 CCD、旧北桥上限和启用的硬件临界及滞回温度。Intel CoreTemp 按当前核心的有效 DTS 和 TjMax 计算读数 | 模拟寄存器已验证访问和换算。实体传感器、Zen 多节点、Hygon、其他 Zen 型号和 Intel 每核枚举待补 |
| SD 主控 | 标准 PCI SDHCI 的 SD 内存卡。支持 SDSC／SDHC／SDXC、FAT32、ADMA2 和 PIO、四线 50 MHz High Speed 及单槽热换卡 | 原版目录含打包的 `sdhci.sys`。UHS 和实体控制器待移植或验证 |

`drivers/old` 另有 AGP、ATI 2D、RadeonHD 和 UART 历史实现。`drivers/unfinished` 中的 AGP、BCM57xx、CardBus 源码与 `drivers/examples` 中的驱动示例应单独核对原版可用性。

## 存储验证范围

QEMU 实测包含 PIIX IDE 主、次通道上的从盘和 ICH9 AHCI 的两个 SATA 端口。测试在超过 128 GiB 字节偏移的位置放置 FAT32 分区，进入桌面，通过 Tinypad 写文件，关机后移动端口再读回。宿主会独立校验镜像内容，并用 QEMU 总线跟踪确认 PCI IDE 读写用了 DMA。隔离夹具通过同一个驱动验证 LBA28 多扇区读取及 DMA 错误后的 PIO 恢复。实体控制器和原生模式 IDE PCI BAR 仍待单独验证。

PCI IDE 和 SATA AHCI 可向 HDD Info 提供 IDENTIFY、SMART 健康结果、属性与阈值，并处理用户确认后的启用或禁用操作。SMART 数据实时读取需要硬盘支持并已启用该功能。实体硬盘和 SSD 的 SMART 行为仍待验证。

另用 ICH9 AHCI 测试了 Ventoy 常见的介质组合：UEFI 预载桌面 RAM 盘，USB 设备没有 FAT32 数据卷，SATA 盘作为外部卷。通过 `1:/` 写入的文件在冷启动后仍可读回。

系统继续使用 FAT32，可挂载整盘、MBR 的 0x0B/0x0C 主分区和逻辑分区，以及 GPT 的 Microsoft Basic Data 分区。UEFI 内存盘可以与多个外部数据盘共存，合计最多挂载四个物理卷。EXT 支持整盘、MBR 0x83 分区和 GPT Linux Filesystem Data 分区。干净、无日志的 EXT 卷支持覆盖已经分配的文件数据块。PCI IDE、AHCI、VirtIO 和 USB BOT 支持多个盘，AHCI 可枚举多个控制器及端口，USB BOT 可在同一接口发现多个 LUN，带可移除介质标记的读卡器槽位支持运行时换卡。各驱动的测试命令和真机反馈格式见[测试文档](TESTING.md#真机反馈)。
