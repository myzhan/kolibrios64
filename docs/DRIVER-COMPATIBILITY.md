# 32 位版硬件驱动移植对照

基准为同一工作区的 32 位源码。可装载驱动在 `kolibrios/drivers`，另有 IDE、AHCI、软驱、USB Hub 等实现在 `kolibrios/kernel/trunk`。64 位硬件寄存器访问、探测和 DMA 实现统一放在 `kernel/drivers`。硬件驱动随内核静态汇编。原版 examples 的 asm_drv、c_drv 和 test_drv 已移植为[独立加载的原生服务](../drivers/README.md)，支持按需启动、控制请求和卸载。

在 Shell 运行 `lsmod` 可查看这次启动实际绑定的原生驱动、类别和实例数。[测试文档](TESTING.md#原生驱动清单)

在“运行”中输入 `acpinfo` 查看启动时的 ACPI 表头、处理器和中断映射，按 F2 导出 `/ACPI.LOG`。报告可用于核对固件声明的硬件，运行中的驱动绑定情况仍以 `lsmod` 为准。

## 北桥总线断开

KBD 使用[原版 24 个 PCI ID](../user/common/bridge-models.inc)和[独立平台驱动](../kernel/drivers/platform/bus-disconnect.inc)。i440 只有识别信息，其余型号按原版寄存器表操作。VIA KT266 的检查使用模拟寄存器。AMD K7 专用分频设置不适用于 64 位目标，未接入。

## 以太网

UDP 组播已在 QEMU 的 VirtIO、E1000、E1000E、PCnet、RTL8029、RTL8139 C+ 和 DEC Tulip 上验证。网卡接收组播帧，内核核对 IPv4 目的地址和组播 MAC，再按 UDP 端口分发。尚未实现 IGMP。RTL8169 和旧版 RTL8139 的接收过滤设置仍需实机验证。

| 32 位驱动 | 64 位已接入型号 | 验证范围 |
| --- | --- | --- |
| `RTL8029.asm` | Realtek RTL8029，`10ec:8029`，16 位端口 I/O | QEMU `ne2k_pci` |
| `RTL8139.asm` | 原版 NetConfig 的 19 个 PCI ID。Realtek `10ec:8139` 修订号 `0x20` 优先使用 C+ 描述符，可通过端口或 MMIO 访问寄存器。其余型号使用传统四发送槽和接收环，支持唤醒、自协商和载波检测 | QEMU `rtl8139` 验证 C+。RTL8138 和 D-Link 的 PCI 夹具覆盖两代唤醒、传统 DMA 收发和载波恢复。实体网卡待验证 |
| `RTL8169.asm` | PCI RTL8169／8110 的六种 MAC 修订，接入原版的 `10ec:8169`、`10ec:8167`、`16ec:0116`、`1186:4300`。PCIe RTL8168／8111（`10ec:8168`）和 RTL810x（`10ec:8136`）按 MAC 签名识别，优先通过 MMIO 访问寄存器，支持 PHYAR、两种 OCP 通道、自动协商和链路状态 | 收发环各 32 项，支持乱序发送完成回收。QEMU 夹具模拟 PHY 寄存器，使用 RTL8139C+ 执行描述符 DMA。实体板卡待验证，个别修订的专用 PHY 固件和板级初始化待补 |
| `i8254x.asm` | Intel 82542、82543GC、82544EI、82545EM／GM、82546EB／GB 光纤及 GM／GB 内部 SerDes（9 个 PCI ID），82540EM／EP、82541EI／ER／GI／PI、82543GC、82544EI／GC、82545EM／GM、82546EB／GB、82547EI／GI 铜缆版（29 个 PCI ID），以及 PCIe 82574L 和 82576 铜缆物理功能（`8086:10d3/10c9`） | QEMU `e1000`、`e1000-82544gc`、`e1000-82545em`、`e1000e`、`igb`。夹具覆盖光纤和 SerDes、82543GC 的 GPIO MDIO、82541／82547 的 IGP PHY、82544 PCI-X 发送对齐、82547EI 半双工 FIFO 及双口 MAC 分配。实体板卡待验证。82576 使用先进收发描述符和一组队列 |
| `i8254x.asm` | Intel I218-V (2)（`8086:15a1`）通过独立的 PCH 初始化接入原有 Intel 收发引擎，支持从 PCH Flash 回读站点地址和板级 PHY 配置表 | QEMU `e1000e` 夹具覆盖 D0、SMBus 恢复、PCH Flash 回退、PHY 分页和固件信号量，以及 ARP、Ping、持续收发和载波切换。实体板卡待验证 |
| Intel PCH 扩展 | [Cannon Point I219-LM/V (6)、(7)](NEC8.md#cannon-point-有线网卡)，四个 PCI ID 共用 Intel DMA 队列，支持集成闪存回读和链路参数调整 | QEMU e1000e 与模拟 PCH、MDIO 和 NVM 验证收发及载波切换。实机待验证 |
| `pcnet32.asm` | 原版 NetConfig 的三个 PCI ID，包括通用 PCnet（`1022:2000`）、FAST III（`1022:2625`）和 Home（`1022:2001`）。按 CSR 芯片版本配置 FIFO、片内 SRAM 和 MII，支持 WIO、DWIO、32 位描述符和 PCI 收发中断。发送请求保留 CSR0 的 IENA 位。Home 使用 10BASE-T | QEMU `pcnet` 验证原有 PCI II 收发。FAST III 和 Home 夹具覆盖扩展寄存器、端口宽度、收发和载波切换。HomePNA 电话线模式和实体板卡待验证 |
| `i8255x.asm` | Intel EtherExpress PRO/100。沿用原版 42 个 PCI ID，驱动读 EEPROM、设置 MAC，通过 CU/RU 描述符收发。已接入收发、接收资源耗尽和命令完成中断，每批发送请求一次通知。发送环有 16 个槽，i82559c 和 i82557a 已在 QEMU 核对跨回卷的 18 帧。 | QEMU 的 13 种 PRO/100 型号已验证收发，覆盖 82550、82551、82557、82558、82559、82562 和 82801 |
| `dec21x4x.asm` | DEC 21040（`1011:0002`）、21041（`1011:0014`）、21140（`1011:0009`）和 21143（`1011:0019`）。21040 和兼容模式的 21041 使用字节 PROM，其余使用 6 位或 8 位地址的 SROM。21040／21041 支持 10BASE-T。21140 支持 SROM 的 MII 初始化与协商和固定 10BASE-T／100BASE-TX 模式，21142／21143 支持外置 MII、内置 NWay、固定 SIA 介质和 CSR15 板级复位，21143 支持固定 SYM 介质 | 四槽 DMA 发送环支持满环检测、按序回收和回绕。CSR5 和 CSR7 用于收发及异常中断，PNIC 保留链路轮询。QEMU `tulip` 验证 21143，寄存器夹具覆盖 21143 的 MII、SIA、SYM 和 NWay 以及 21040、21041 和 21140。实体板卡、BNC／AUI／光纤动态切换和兼容芯片仍待验证或移植 |
| 原版 NetConfig 的 `DEC21X4X` 兼容型号 | ASIX AX88140（`125b:1400`）和 ADMtek AN985（`1317:0985`）。AX88140 读取板级 SROM 并通过 CSR9 访问外置 PHY。AN985 读取片内 MAC 和 PHY 寄存器，启用发送欠载恢复。两款均直接设置接收过滤寄存器 | QEMU 夹具验证寄存器写入、PHY 协商和收发 DMA。实体板卡待验证 |
| `dec21x4x.asm` 的 Lite-On PNIC | LC82C168（`11ad:0002`）使用自己的 EEPROM 和 MII 命令寄存器，支持外置 PHY 和内置 NWay。接收 FIFO 勘误导致的跨描述符帧可在验证 FCS 后恢复 | QEMU 夹具覆盖外置 MII、内置 NWay、远端故障重协商、大帧收发及 FIFO 勘误恢复。实体板卡待验证 |
| `dec21x4x.asm` 的 Macronix | MX98713／MX98713A（`10d9:0512`）和 MX98715（`10d9:0531`）。按修订版选择外置 MII 或内置 NWay，使用 SROM 中的 MAC 地址指针 | QEMU 夹具覆盖三种芯片路径、断链重协商、旧式 10BASE-T 和收发 DMA。实体板卡待验证 |
| `usbnet/usbcdc.asm` | USB CDC-ECM 与 CDC-NCM，支持 1500 字节 MTU 和载波通知。NCM 使用 NTB16，每个接收块可含多帧 | ECM 以 QEMU `usb-net` 验证收发及热插拔，NCM 和载波变化以 QEMU 控制器夹具验证。实体设备和 NCM 1.1 扩展待补 |
| `usbnet/usbrndis.asm` | USB RNDIS，控制握手、MAC 查询、帧封装、1500 字节 MTU、载波通知和设备端 Keepalive 应答 | QEMU `usb-net` 收发、桌面联网及热插拔，运行时通知由 QEMU 夹具验证。真机待验证 |
| `rhine.asm` | VIA Rhine I、II、III，原版 PCI ID `1106:3043`、`1106:6100`、`1106:3065`、`1106:3106`、`1106:3053`。端口 I/O、32 位链式 DMA、各 32 项收发环、MII 链路及双工检测、收发和链路中断、发送下溢与接收停滞恢复 | 五款 PCI 型号均通过 QEMU 寄存器夹具，覆盖 VT3043 专用 MII 设置和 Rhine II/III EEPROM 重载等待。实体板卡待验证 |
| `R6040.asm` | RDC R6040（`17f3:6040`），端口 I/O、32 位链式 DMA、自动发现 PHY、直连自动协商、IC Plus 交换芯片配置、双工切换、16 项独立发送缓冲、收发与链路变化中断、轮询回退和超时恢复 | QEMU 寄存器模型验证 MDIO 超时、IC Plus 初始化、强制速率及双工、队列回收、链路恢复和异步复位后重新启用中断。实体 NIC 和交换芯片待验证 |
| `mtd80x.asm` | Myson MTD800、MTD803、MTD891（`1516:0800`、`1516:0803`、`1516:0891`）。端口 I/O、链式 DMA、6 项独立发送缓冲、片内 PHY 与外接 MDIO、速率协商、收发及异常中断、复位恢复 | QEMU PCI、MDIO 与 DMA 夹具。实体网卡待验证 |
| `sis900.asm` | SiS 900／7016（`1039:0900`、`1039:7016`），支持 EEPROM、APC 地址重载及共享 EEPROM 仲裁，原生 MII、32 位链式 DMA 和 4 项独立发送缓冲，处理收发、接收停滞和 DMA 异常中断，支持复位恢复与轮询回退 | QEMU PCI、串行总线和 DMA 夹具覆盖代表性修订。实体板卡待验证 |
| `3c59x.asm` | 原版表中的全部 37 个 3Com PCI ID。Vortex 使用 FIFO 端口收发，上接已启用的 EISA 3c592／3c597 插槽。EtherLink XL 使用链式 DMA，发送环 16 项、接收环 32 项，支持固件已枚举的 CardBus 网卡 | QEMU 覆盖 PCI Vortex、原生 EISA 插槽和七种 EtherLink XL。CardBus 桥接器热插拔和实体网卡仍待推进 |
| `forcedeth.asm` | NVIDIA nForce，原版驱动及 NetConfig 列出的 40 个 PCI ID。BAR0 MMIO、两代 32 位 DMA 描述符、MII 与 RGMII、链路轮询、四项发送队列、MSI / INTx 收发中断和超时复位后重新启用中断。中断绑定失败时回退到轮询 | QEMU 寄存器夹具覆盖 `10de:01c3`、`10de:0066`、`10de:0268`、`10de:03e5` 和 `10de:0d7d`，包括 Cicada PHY 配置和断链后半双工恢复。实体设备待验证 |
| `ar81xx.asm` | Atheros L1C、ALX 和 Killer，匹配原版 13 个 PCI ID。BAR0、PHY 自协商、各 128 项的收发环、批量接收回收、收发队列与链路变化中断、中断合并、轮询回退与超时复位 | QEMU 寄存器模型覆盖 `1969:2062` 和 `1969:1091`，实体网卡待验证 |

网络栈目前使用一块网卡。VirtIO 可用时优先使用，其次按 PCI 枚举顺序绑定支持的设备，最后尝试 USB CDC-ECM、CDC-NCM 或 RNDIS。网络状态和设置窗口显示实际驱动。QEMU 虚拟网卡用独立网络对端检查收发、队列回卷和桌面 Ping。PRO/100 的 82557B、82550、82559ER、82801 另测了 DNS、TFTP 和网络设置。物理网卡仍需真机验证。

## 其他设备

HDA 耳机插孔的主动测量已通过寄存器模型验证。检测超时保留当前音频输出，实体编解码器的测量延迟仍需确认。

| 类别 | 64 位已有实现 | 32 位对照与剩余工作 |
| --- | --- | --- |
| 磁盘 | PCI IDE 的 ATA PIO 和总线主控 DMA，SATA AHCI 的 PCI 内存解码恢复、BIOS 所有权交接、控制器复位、ATA DMA、单命令 NCQ、冷启动链路恢复和端口热插拔，LBA28/LBA48，及两类控制器的只读 ATAPI 数据光盘（逻辑块 512、1024、2048 或 4096 字节）、运行时换盘和多会话目录定位。另有启动 RAM 盘、FAT32 临时盘、按物理连续区间合并读写的 RAW 文件镜像、只读 ISO9660／Joliet 镜像、VirtIO 和 USB BOT | AHCI 多命令队列待实现。AHCI 冷启动链路恢复、热插拔和 ATAPI 多会话已用 QEMU 夹具验证，真机仍待验证 |
| 软驱 | [主控制器](../kernel/drivers/block/fdc.inc) 用 ISA DMA 通道 2 将 1,440 KiB 固件镜像按磁道写入 A 或 B 盘并回读。RDsave 的 `/fd/1` 和 `/fd/2` 会覆盖整张盘，写入中途失败可能留下不完整的数据。 | 对应原版 `blkdev/fdc.inc` 的函数 16。已用 QEMU 双软驱验证。普通软盘文件访问和 USB 软驱尚未实现，实体软驱尚未验证。 |
| USB 主控制器 | UHCI、OHCI、EHCI 各支持最多八块控制器，已接入 BOT 存储，UHCI 和 OHCI 另有 HID 和 Hub 支持。按 PCI 枚举顺序支持两块 xHCI 的 HID、Hub、BOT、USB 串口与网卡，根端口和 USB 2.0 Hub 下游的枚举、热插拔、挂起唤醒及端口禁用恢复。USB 2.0 端口上的 HID 唤醒超时后可重新枚举一次，不重置上游 Hub。支持从 PCI 低功耗状态恢复到 D0，在控制器复位前向固件申请控制权 | `drivers/usb` 的其余设备绑定路径，第三块及后续 xHCI、真机高速 Hub 的事务转换验证 |
| USB 外设 | 引导协议键鼠、支持 Boot 的多键无冲键盘自动选择报告模式、同一 HID 接口上的组合键鼠输入和键盘指示灯、每块控制器最多四把 USB 键盘和四个 USB 指针接口并用（可来自同一设备）、同一接口内共享或分用报告 ID 的多个指针集合、18 个 Consumer Control 多媒体键（含 Boot 键盘同接口的组合报告）、报告协议指针的 1–32 位坐标、32 键位图与数组选择值、跨 Report ID 的按键合并和双轴滚轮、HID 笔与单点触摸及其压力采样、BOT 存储、FTDI 和 CDC-ACM USB 串口、CDC-ECM、CDC-NCM 与 RNDIS 网卡 | 多点触摸手势及其他通用 `usbhid` 用法、同一控制器的多路 CDC-ACM 设备及通知端点恢复的真机验证、FTDI 多通道及定制产品 ID、`usbother` 与原版设备绑定接口 |
| I²C HID | 已由固件开启的 Intel LPSS 和 AMD FCH DesignWare 控制器，支持指针及精密触摸板的轻触、滚动和拖动 | 仅绑定一个设备。ACPI 隐藏控制器、挂起恢复及真机验证待补 |
| 键鼠与串口 | USB HID 键鼠、侧键和双轴滚轮、串口鼠标，16550 COM1 诊断、COM2–4、FTDI COM5／7 和 CDC-ACM COM6／8 原生串口服务。COM2–8 支持分别控制 DTR、RTS 和 BREAK。FTDI 增加延迟读写、事件及错误字符、单向清队列，FT232AM 不支持延迟调节。COM2–5 和 COM7 可查询调制解调器信号，COM6／8 可接收 DCD、DSR、RI 及线路错误通知，支持通知端点停顿后自动重试一次 | FTDI 和 CDC-ACM 真机验证 |
| CD-DA | IDE / SATA ATAPI 音轨表、播放、停止、暂停、恢复。CDP 跳过数据轨 | 要求光驱支持 MMC 音频播放及对应输出线路。未实现数字抓轨，实体播放待验证 |
| 声道增益 | 统一的 PCM 软件混音，HDA 分开调节左右声道，AC97 和 VIA AC97 联动。每步 1.5 dB，独立于总音量和静音 | QEMU HDA 与 AC97 的 WAV 输出已验证。实体编解码器的独立硬件增益仍待核对 |
| DP 音频 | [Coffee Lake 单流输出](NEC8.md#dp-独立播放与镜像)自动探测镜像或独立播放。VMODE 的 F7 开关 DP 音频，F8 试听左右声道。要求 Cannon Point HDA、Intel 8086:280b 和支持 48 kHz 的屏幕 | 模拟覆盖 AUX、最多 255 个 EDID 扩展、后续 CTA、转换器、纯数字首段播放、断开重连和错误清理。实机出声待验证，尚未支持 MST |
| PCM 输入 | ICH 兼容 AC’97 与 HDA 支持麦克风和线路输入。[HDA 录音](NEC8-AUDIO.md)支持直连和最多 15 级选择器或可逐输入静音的混音器，48 kHz 双声道。麦克风按引脚能力选择偏置，停止录音时恢复放大器和引脚设置。QEMU 使用静音输入，寄存器模型覆盖 ICH 和 SiS 布局 | 真机采样、噪声和增益待测 |
| 声音 | PC 扬声器、Intel ICH 与 NVIDIA nForce/MCP 的 AC’97 PCM 输出，含 ICH4–ICH7 的 MMIO 路径。SiS 7012 支持主 AC’97 编解码器和模拟立体声输出。ICH、nForce、SiS、FM801 和 VIA 复用 AD1819A 槽请求及专用采样率设置。Intel HDA 支持 48 kHz 模拟立体声，耳机和扬声器或线路输出共用一条 PCM 流，具备检测能力时随耳机插拔切换。原版 94 个控制器 ID 已纳入 HDA PCI 初始化，QEMU 覆盖 ICH6 和 ICH9 播放。Sound Blaster 16 支持 DSP 4.x、ISA DMA 5–7 和 44.1 kHz 立体声输出。AudioPCI 支持 ES1370 播放，ES1371、ES1373、CT5880 和 EV1938 已用寄存器模型验证 AC-link 初始化、DAC2 采样率设置、重复启停及超时处理。CMI8338／CMI8738 支持原生 PCI DMA 和 48 kHz 模拟立体声输出。ForteMedia FM801 支持主 AC’97 编解码器读写、AD1819A 专用设置、双缓冲 DMA 和 48 kHz 模拟立体声输出。VIA VT82C686／VT823x 支持 AC-link 冷复位、编解码器软复位、VRA 配置、PCM 增益、描述符 DMA 和 48 kHz 模拟立体声输出。Creative EMU10K1X（CT0200）支持前置模拟 48 kHz 立体声和 28 位 DMA。初始化三路 IEC-958 状态，启停保留其他通道的触发位。初始化时检查 AC’97 ID，配置标准 VRA 或 AD1819A 采样率，支持耳机输出。Geode CS5535／CS5536 支持 AD1819A 或 AC’97 编解码器、PRD 循环和模拟立体声。各 PCM 输出共用持久化主音量和静音。SOUND 提供主音量与 DMA 帧位置，INFINITY 支持 libsound 客户端跨进程混音、静态播放、流式输出及环形补数 | HDA 多级输入路由、数字输出、多声道和型号专用配置，AC’97 实体输入与其余控制器，CMI8x38 的数字输出、多声道和录音，Geode 的录音及其他输出，EMU10K1X 多声道、S/PDIF 及录音，ES1371 系列播放待真机验证，ES137x 录音、FM801、SiS 和 VIA 的录音及次级编解码器、VIA 多声道和 S/PDIF，以及原版 SOUND 驱动内回调和绕过 INFINITY 的客户端之间的混音。实体声卡有待验证 |
| 显示 | UEFI GOP 读取基础 EDID 和 CTA 首选时序，支持 RGBX、BGRX 及同布局的 32 位 PixelBitMask，帧缓冲映射预算为 64 MiB；首帧后按变化的行区间更新。QEMU 另支持 VirtIO GPU。Video Mode 的 F6 可将逻辑桌面匹配到输出尺寸，QEMU 已验证 3840×2160 | `drivers/video` 的 RDC、Intel 显示、i915、Radeon KMS、VMware SVGA，以及其 DRM、TTM、Gallium 接口；原版 VGA/VESA 显示路径 |
| 平台与总线 | PCI 枚举、PIC、I/O APIC、LAPIC、PIT、CMOS；低 4 GiB 内可完整映射的 UEFI `ResetSystem` 用于关机和重启，另保留原有的有限 ACPI 回退 | `devman` 的完整 ACPICA 设备树、PCI 资源和中断路由、驱动注册/卸载，`gpio` 中的 86Duino；运行时映射超出低 4 GiB 或不支持 `EfiResetShutdown` 的固件仍可能无法关机 |
| 温度传感器 | AMD K10Temp 支持旧北桥多个直接访问节点、Family 15h 60h／70h 的索引寄存器及部分 Zen 和海光型号的多节点 SMN。AMD Temperature 通过原生 [k10temp.sys](../drivers/sensors/k10temp.asm) 服务显示 Tctl、支持型号的 Tdie 和 CCD、旧北桥上限和启用的硬件临界及滞回温度。Intel CoreTemp 由各逻辑处理器读取本地 DTS 和 TjMax，CPUID 分页显示 | 模拟寄存器已验证访问和换算。多节点根桥映射和跨核调度已用模拟设备验证。实体读数和其他 Zen 型号待验证 |
| 板载监控 | ITE IT8705F／SiS950、IT8712F、IT8716F。IT8712F 修订版 8 起和 IT8716F 可读取固件启用的第 4、5 路风扇，寄存器与换算参照 [Linux it87 驱动](https://github.com/torvalds/linux/blob/master/drivers/hwmon/it87.c)。Winbond W83627HF、W83627THF／THF-A、W83637HF、W83697HF、W83687THF、W83627EHF／EHG 和 W83627DHG／DHG-P。Abit uGuru 第 1／2 代通过 SMBIOS 确认厂商后读取 LPC 监控寄存器。三类驱动均沿用固件设置 | 寄存器夹具覆盖 IT87 风扇通道独立开关、停转与无效计数、THF 与 THF-A 区分、温度、电压、转速、通道有效性和 uGuru 超时恢复。实体芯片及主板电压分压配置待验证，uGuru 第 3 代待补 |
| NVMe | PCI 01:08:02，按控制器枚举活动命名空间。支持独立根盘、附加卷、512 至 4096 字节逻辑块、MBR、GPT、读写与刷新。HDD Info 可查命名空间和控制器健康信息 | 同步队列，每条命令最多 4 KiB，最多六个物理介质槽位。依赖固件分配的 BAR 和可直接 DMA 的内存，不支持内联元数据、保护信息、热拔插或多路径去重。[验证方法](TESTING.md#pci-nvme) |
| SD 主控 | 标准 PCI SDHCI 的 SD 内存卡。支持 SDSC／SDHC／SDXC、FAT32、ADMA2 和 PIO、四线 50 MHz High Speed 及单槽热换卡 | 原版目录含打包的 `sdhci.sys`。UHS 和实体控制器待移植或验证 |

`drivers/old` 另有 AGP、ATI 2D、RadeonHD 和 UART 历史实现。`drivers/unfinished` 中的 AGP、BCM57xx、CardBus 源码与 `drivers/examples` 中的驱动示例应单独核对原版可用性。

HDA 耳机插拔通知由 `check-hda-jack.py` 的寄存器模型验证，覆盖响应环回卷、命令回复与插孔事件交错、无关标签、溢出重采和轮询回退。QEMU 的播放与采集测试不代表已验证实体耳机插拔。

## 存储验证范围

PCI IDE 总线主控 DMA 的固定缓冲为 64 扇区，可按需扩展到 LBA28 的 256 扇区或 LBA48 的 512 扇区。QEMU 覆盖 258 扇区跨页读写、低内存回退和 DMA 故障恢复。

QEMU 的 SATA 光驱测试覆盖 AHCI 多页 READ(10)、60 KiB 分批上限、内存不足时单页回退及换盘。实体控制器和光驱仍需实测。

AHCI 磁盘支持 16 页 PRDT。QEMU 双盘实测每盘 137 个扇区的连续读或写各使用两条命令，模拟无法分配额外页时读取使用 18 条命令。启动和热插拔探测还会尝试唤醒 Partial 和 Slumber 链路，唤醒时序只在 EFI 寄存器模型上验证。

AHCI 非排队读写失败时，驱动向调用者返回错误并恢复端口，不自动重放请求。若错误状态仍未清除，下一笔请求先使用普通 DMA，成功后再恢复 NCQ。已在 QEMU ICH9 上验证越界读取后的正常读盘，尚未验证实体控制器。

QEMU 实测包含 PIIX IDE 主、次通道上的从盘和 ICH9 AHCI 的两个 SATA 端口。测试在超过 128 GiB 字节偏移的位置放置 FAT32 分区，进入桌面，通过 Tinypad 写文件，关机后移动端口再读回。宿主会独立校验镜像内容，并用 QEMU 总线跟踪确认 PCI IDE 读写用了 DMA。隔离夹具通过同一个驱动验证 LBA28 多扇区读取及 DMA 错误后的 PIO 恢复。实体控制器和原生模式 IDE PCI BAR 仍待单独验证。

PCI IDE 和 SATA AHCI 可向 HDD Info 提供 IDENTIFY、SMART 健康结果、属性与阈值，并处理用户确认后的启用或禁用操作。SMART 数据实时读取需要硬盘支持并已启用该功能。实体硬盘和 SSD 的 SMART 行为仍待验证。

[APM](TESTING.md#qemu-apm) 通过 PCI IDE 和 SATA AHCI 查询硬盘电源模式，可请求立即待机或空闲。QEMU 验证命令顺序和返回状态。实体硬盘的机械停转和恢复时间仍需实测。[BI 和 APM](TESTING.md#qemu-acpi-电池) 可读取 ACPI NVS 电池字段，支持只读整数换算、位运算、条件返回、局部变量及临时状态包。另支持在标准端口 0x62 和 0x66 上读取私有 PNP0C09 嵌入式控制器的电池字段。支持跨 DSDT 和 SSDT 的前向引用及命名资源缓冲区。已用模拟 NVS 和端口检查 x86-64 代码。共享控制器、动态资源、通用 AML 方法及整机待机尚未接入，实体 EC 待验证。

另用 ICH9 AHCI 测试了 Ventoy 常见的介质组合：UEFI 预载桌面 RAM 盘，USB 设备没有 FAT32 数据卷，SATA 盘作为外部卷。通过 `1:/` 写入的文件在冷启动后仍可读回。

系统继续使用 FAT32，可挂载整盘、MBR 的 0x0B/0x0C 主分区和逻辑分区，以及 GPT 的 Microsoft Basic Data 分区。UEFI 内存盘可以与多个外部数据盘共存，合计最多挂载四个物理卷。EXT 支持整盘、MBR 0x83 分区和 GPT Linux Filesystem Data 分区。干净、无日志的 EXT 卷支持覆盖已经分配的文件数据块。PCI IDE、AHCI、VirtIO 和 USB BOT 支持多个盘，AHCI 可枚举多个控制器及端口，USB BOT 可在同一接口发现多个 LUN，带可移除介质标记的读卡器槽位支持运行时换卡。各驱动的测试命令和真机反馈格式见[测试文档](TESTING.md#真机反馈)。
