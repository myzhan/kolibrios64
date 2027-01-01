# KolibriOS 32 → 64 位移植变更史

> 本文档由项目「变更史官」角色维护，记录从 32 位 KolibriOS 到 64 位实现的主要变化。
> 每项变化按四段式记述：**32 位做法 → 64 位做法 → 变更理由 → 证据文件**。
> 第 43 节记录 FAT32 切换。更早章节保留当时的存储实现和验证结果。
> 只记录已验证事实：以两个仓库的当前源码、契约断言与构建/测试脚本为准；
> 无法在仓库内核实的内容明确标注「待核实」，不作臆断。
>
> 路径约定：`kolibrios64/…` 相对 64 位仓库根（本仓库），`kolibrios/…` 相对
> 32 位基线仓库根（`../kolibrios/`，只读对照）；`fasm2/…` 相对 `../fasm2/`。

## 1:1 复刻验收范围

[量化验收表](PORTING-SCORE.md)按五组共 50 项抽样追踪进度，保留每项的证据和未通过原因。

以同一工作区内的 32 位版源码、发行配置和实际行为为基准。1:1 指功能对等，容量、尺寸等参数可按原生环境合理调整，记录影响用户的差异。目标是用 fork 的 fasm2 构建原生 x86-64 系统，保留 FAT32、UEFI 和 Ventoy 启动、SMP 以及自适应显示。系统、驱动服务和应用统一编译为 x86-64。排除 32 位应用兼容层、纯 32 位执行环境和 FAT16。交叉编译工具本身也使用原生 64 位 ABI。应用优先移植编译器和工具链。原版 C 应用保留 C 源码，生成的汇编包含文件随源码和生成器维护。原本用 C-- 编写的程序优先保留 C-- 源码，明确记录仍依赖的 C 和汇编后端。

| 范围 | 验收依据 |
| --- | --- |
| 内核和系统服务 | 对照系统调用、进程线程、内存、文件、网络及图形服务，核对正常结果、错误返回与并发行为 |
| 桌面和应用 | 从原路径启动，逐项核对布局、资源、键鼠交互、文件格式、配置和跨应用调用 |
| 驱动 | 按设备型号比对实际初始化和读写行为。[硬件对照表](DRIVER-COMPATIBILITY.md) 区分仿真、宿主模型和真机证据 |
| 交付 | 按模块集中回归，最终执行[完整测试](TESTING.md)，核实 QEMU 和 Ventoy 启动及真机反馈。未验证项继续保留 |

路径命中、编译通过、占位程序和启动器只能说明对应阶段的进展。下面各节按实现与测试证据记录，不用程序数量换算整体完成率。

## 里程碑提交锚点

| 仓库 | 提交 | 内容 |
| --- | --- | --- |
| kolibrios64 | `ead8369` | stage-1 启动链 + CPU 描述符/异常模块（已验证） |
| kolibrios64 | `dde7da1` | 已验证的 QEMU 启动调试工作流（gdbstub + ELF64 符号） |
| kolibrios64 | `028f27f` | MM 子系统 PMM/VMM/heap（冻结契约 K64-FOUNDATION-v1，复验） |
| kolibrios64 | `553a031` | CPU+MM 内核基础集成（QEMU 验证） |
| kolibrios64 | `983111c` | IRQ-v1 LAPIC 定时器闭环 + GOP 交接（QEMU 验证） |
| kolibrios64 | `7b2c4b7` | GUI-G1 GOP framebuffer 图形闭环（QEMU 验证） |
| kolibrios64 | `227c7dd` | docs：GUI-G1 提交哈希补录 |
| kolibrios64 | `ddad22d` | IRQ-v2 IOAPIC + PS/2 键鼠输入闭环（QEMU 验证，见 §8） |
| kolibrios64 | `ef6a29b` | docs：IRQ-v2 提交哈希补录 |
| kolibrios64 | `2bd897b` | 桌面壳：最小交互桌面（QEMU 验证，见 §9） |
| kolibrios64 | `7080025` | FONT-FIX 字体位序修复 + 独立 oracle 门禁（QEMU 验证，见 §7.10） |
| kolibrios64 | `e2bcbe7` | docs：FONT-FIX 提交哈希补录 |
| kolibrios64 | `424fed2` | FS-v1：virtio-blk + 只读 FAT16 + 文件 syscall 4..9（QEMU 验证，见 §10；含 APP-v1 轨一 CPU/MM 用户态前置，收口文件不可拆分裁决） |
| kolibrios64 | `3b1617d` | docs：FS-v1 提交哈希补录 |
| kolibrios64 | `31d342c` | APP-v1：首个用户程序 CHIP-8（Ring 3 + SYSCALL + FS 装载，QEMU 验证，见 §11） |
| kolibrios64 | `8997110` | DESKTOP-v2：壁纸、开始菜单、CHIP-8 重启与光标残影复验（QEMU 验证，见 §12） |
| fasm2 | `0253b7f` | macOS x64 自举工作流收口（自举里程碑，含 `aad830d` 自举宿主与自宿主测试） |

以上锚点已用 `git log --oneline` 核对。本文档随后续里程碑一并提交，不单独入库。

---

## 1. 启动

### 1.1 加载路径：Legacy BIOS 自定义加载 → UEFI PE32+ 应用

- **32 位做法**：自定义 BIOS 启动链。内核文件头部即 16 位入口
  （`use16` / `org 0`，`'KolibriOS '` 签名 + 版本字符串），由引导扇区装入后
  从实模式进入保护模式；`build.sh` 用 FASM1 分别汇编 `bootbios.asm` 与
  `kernel.asm`，再经 `kpack` 压缩为 `kernel.mnt`。机器描述（内存大小等）靠
  内核自身探测（`detect/`、`memmap.inc`）。
- **64 位做法**：加载器是标准 UEFI 应用 `BOOTX64.EFI`（`format pe64 efi`，
  PE32+，machine 0x8664，subsystem 10），由固件（验证环境为 OVMF）直接加载。
  它经 SimpleFileSystem 读入 `KERNEL64.BIN`、校验头部、建页表、填 BootInfo、
  ExitBootServices 后跳入内核。机器描述不再探测，而是复制 UEFI GetMemoryMap
  的结果交给内核。
- **变更理由**：x86-64 内核无法从实模式引导，UEFI 是长模式启动的标准路径；
  固件内存图取代手工探测，消除 e820 解析等历史脆弱点；标准 PE32+ 使加载器
  可被任何 UEFI 固件/调试工具识别。
- **证据文件**：`kolibrios/kernel/trunk/bootbios.inc`（16 位入口与签名头）、
  `kolibrios/kernel/trunk/kernel.asm`、`kolibrios/kernel/trunk/build.sh`；
  `kolibrios64/kernel/boot/bootx64.asm`、`kolibrios64/build_fasm2.sh`。
  （注：`build.sh` 引用的 `bootbios.asm` 在 trunk 下未见，见文末待核实。）

### 1.2 交接契约：隐式约定 → 40 字节内核头 + 208 字节版本化 K64BOOTINFO

- **32 位做法**：引导扇区与内核之间的交接是隐式寄存器/内存布局约定，
  无版本化结构，无签名校验。
- **64 位做法**：契约集中定义在 `boot/bootinfo.inc`，加载器与内核共同 include：
  - `KERNEL64_HEADER`（40 字节，汇编期断言）：magic `'KERNEL64'`、
    `entry_point_offset`（相对 VIRT_KERNEL_BASE）、`stack_size`、
    由加载器回填的 `phys_start/phys_end`；
  - `K64BOOTINFO`（208 字节，签名 `'K64BOOTI'`，version 1）：内存图副本
    地址/大小/描述符步长（40 字节）/版本/个数、内核与栈物理区间、GOP/RSDP/
    initramfs 字段。特性 flags 只允许置位真实提供的数据（首版仅
    MEMORY_MAP=0x01；FRAMEBUFFER=0x02 随 IRQ-v1 启用，见 §6.5），
    未实现特性显式置零，绝不伪造；
  - 内核入口逐字段校验（签名、版本、struct_size、flags、memmap、区间包含
    关系），任何不符走 `K64-BOOT-FAIL <原因>` 报告后停机。
- **变更理由**：版本化 + 签名 + 显式零值使交接成为可断言、可演进的接口；
  加载器与内核共享单一定义源，杜绝两侧结构漂移；预留字段为 GOP/ACPI/
  initramfs 后续里程碑留出无破坏扩展空间。
- **证据文件**：`kolibrios64/kernel/boot/bootinfo.inc`、
  `kolibrios64/kernel/kernel64.asm`（k64_entry 校验链与失败消息）、
  `kolibrios64/kernel/mm/api.inc`（208 字节独立副本 + 偏移断言）、
  `kolibrios64/tools/check-boot-contract.py`。

### 1.3 ExitBootServices：一次调用 → stale-key 重试 + 失败路径守卫

- **32 位做法**：无对应阶段（不存在固件服务退出问题）。
- **64 位做法**：`exit_boot_services` 过程最多重试 4 次
  （`EXIT_BOOT_SERVICES_RETRIES = 4`）：返回 `EFI_INVALID_PARAMETER`
  （内存图 key 过期）时重新 GetMemoryMap 并重新发布整个 BootInfo 内存图
  描述后再试。自首次调用起 `boot_services_state` 置
  `EXIT_ATTEMPTED`，此后一切失败路径只允许走 COM1（固件控制台已不可信），
  且串口等待有界（`COM1_SPIN_LIMIT`），缺 UART 不得挂死无固件的机器。
- **变更理由**：UEFI 规范允许 GetMemoryMap 与 ExitBootServices 之间 key
  失效，重试是合规必需；「首次尝试后固件即不可信」是保守而正确的守卫，
  静态检查器证明没有任何失败路径在该状态后仍能到达 UEFI 控制台。
- **证据文件**：`kolibrios64/kernel/boot/bootx64.asm`
  （exit_boot_services、boot_fail/boot_fail_status）、
  `kolibrios64/tools/check-boot-contract.py`（检查 2、3）。

### 1.4 地址空间交接：单映射 → identity/高半区双映射 + 独立栈

- **32 位做法**：内核固定链接在 `OS_BASE = 0x80000000`，两级页表递归
  自映射（详见 §4），启动与运行共用同一套映射思路。
- **64 位做法**：加载器建两套映射后才 `mov cr3`：
  - 低 4 GiB 临时 identity 映射（2 MiB 页），覆盖加载器自身代码、当前栈、
    全局变量、内存图副本与 BootInfo（契约常量
    `K64_IDENTITY_MAP_LIMIT = 0x100000000`）；
  - 内核映像 + 栈按 4 KiB 页映射到 `VIRT_KERNEL_BASE = 0xFFFFFFFF80000000`
    （PML4[511]/PDPT[510]/PD[0]，汇编期断言索引），页表页取自固定 16 页
    P1 池，映射页数有界、不会回绕覆盖；
  - 切 CR3 后 `jmp VIRT_KERNEL_BASE + entry_point_offset`，RCX = BootInfo
    物理地址（仍在 identity 映射内可读）；内核入口立即把 RSP 换算为
    高半区栈顶（映像末尾之后，16 字节对齐），从此不再使用固件/加载器栈。
- **变更理由**：只建高半区映射会让 `mov cr3` 的下一条指令失去有效映射
  ——这是本项目早期真实的三重故障来源（提交 `2d7bef6`、`0c16a5f` 记录了
  该过程）；双映射 + 目标 RIP 用高半区地址 + 独立栈三者缺一不可，
  单独修任何一处都无法完成交接。
- **证据文件**：`kolibrios64/kernel/boot/bootx64.asm`（建表与交接段）、
  `kolibrios64/kernel/boot/bootinfo.inc`（交接规则注释）、
  `kolibrios64/kernel/kernel64.asm`（RSP 换算）、
  `kolibrios64/kernel/const.inc`。

### 1.5 早期诊断：屏幕输出 → COM1 串口唯一通道

- **32 位做法**：启动早期即有引导画面/屏幕字符串（`boot/bootstr.inc` 等）。
- **64 位做法**：COM1（0x3F8，115200 8N1）是唯一贯穿全程的控制台。加载器
  在首次 ExitBootServices 尝试后自行驱动 UART；内核入口先做 UART 回环
  自检（发 0xAE 必须原样收回），失败即停机；成功路径输出唯一里程碑
  `K64-BOOT-OK` 及 bootinfo/memmap/kernel/stack 详情行，全部 ASCII。
- **变更理由**：ExitBootServices 之后固件控制台不复存在，GOP 尚未接管，
  串口是唯一可被宿主脚本无歧义匹配的观测通道；回环自检保证「没有输出」
  与「没有控制台」可区分。
- **证据文件**：`kolibrios64/kernel/boot/bootx64.asm`（com1_init）、
  `kolibrios64/kernel/kernel64.asm`（com1_init/com1_puts/kmsg_*）、
  `kolibrios64/tools/run-qemu-debug.py`（serial.log 判据）。

---

## 2. 构建工具链

### 2.1 汇编器：FASM 1.x → fasm2（fasmg 核心）+ macOS x64 首代宿主自举

- **32 位做法**：FASM 1.x 直接汇编（`fasm -m 65536 kernel.asm kernel.mnt`），
  依赖发行版预编译宿主。
- **64 位做法**：全部 64 位源码用 fasm2（fasmg 引擎）汇编。开发宿主是
  macOS（Darwin arm64 上经转译运行 x64 工具链），fasm2 官方无 macOS x64
  宿主，`fasm2/tools/bootstrap-macos.sh` 实现两阶段首代自举：
  1. FASM1 汇编 `source/macos/x64/bootstrap-fasm1.asm` 得低地址 ELF64
     映像（Darwin 裸 syscall，无 dyld）——FASM1 无法处理 CALM 宏源码，
     故首代必须绕开；
  2. `tools/elf64_to_macho64.py` 把 ELF64 包装成可直接运行的静态
     Mach-O64；该自举宿主再汇编原生 `fasmg.asm` 得第二代原生宿主；
     `--selfhost` 要求第二代与第三代产物逐字节一致。
  权威 fasm2 来源为个人 fork `git@github.com:myzhan/fasm2.git`
  （已核对 `git remote -v`）。
- **变更理由**：fasmg 的 CALM 宏能力是 64 位宏库（原生 struct/proc64）的
  前提；自举链保证工具链可在无官方二进制的宿主上从零重建，且自宿主
  一致性测试证明引擎自译稳定。
- **证据文件**：`fasm2/tools/bootstrap-macos.sh`、
  `fasm2/tools/elf64_to_macho64.py`、`fasm2/source/macos/x64/`、
  `fasm2/.github/workflows/macos-x64-bootstrap.yml`；
  `kolibrios/kernel/trunk/build.sh`（32 位对照）。

### 2.2 产物生成：压缩内核映像 → 两次汇编、无链接器、40 字节自定义头

- **32 位做法**：`kernel.mnt` 经 kpack 压缩，由引导链解压装载。
- **64 位做法**：`build_fasm2.sh` 只做两次汇编调用，无任何链接器：
  - `kernel/boot/bootx64.asm` → `BOOTX64.EFI`（`format pe64 efi` 直接产出
    完整 PE32+）；
  - `kernel/kernel64.asm` → `KERNEL64.BIN`（平坦二进制，
    `org VIRT_KERNEL_BASE`，文件头 40 字节即 §1.2 的 KERNEL64_HEADER，
    入口 VA = VIRT_KERNEL_BASE + 头偏移 8 处的 offset）。
  脚本将 FASMG/FASM2_DIR/FASM1/OUTDIR 全部规范为绝对路径（自举脚本会
  cd 进 fasm2 源码树，相对路径会静默指错）；自举输出目录与内核产物目录
  严格分离；产物为空即报错退出。
- **变更理由**：无链接器意味着布局完全由源码与汇编期断言控制，任何字节
  偏移都可被宿主静态门禁直接断言；自定义头让加载器无需理解 ELF/PE
  即可装载内核，同时把「入口在哪、要多少栈」变成显式契约。
- **证据文件**：`kolibrios64/build_fasm2.sh`、
  `kolibrios64/kernel/kernel64.asm`（kernel_header 与 sizeof 断言）、
  `kolibrios64/tools/check-boot-contract.py`（检查 4：OUTDIR 隔离）。

### 2.3 宏库：FASM1 花括号宏 → fasm2 原生宏 + 兼容层

- **32 位做法**：`struct.inc`/`proc32.inc` 为 FASM1 花括号宏与转义写法。
- **64 位做法**：`kernel/fasm2_compat.inc` 加载 fasm2 原生
  `macro/struct.inc` 与 `macro/proc64.inc`；补齐 UEFI 所需的最小环境：
  TCHAR 固定 2 字节（CHAR16）、`DN fix dq`（原生指针宽）、`fstcall`
  转发到 fasm2 `fastcall`（fasm2 不允许把宏发布为别名，只能宏转发；
  fasm2 fastcall 恒保留 32 字节 shadow space 并维持 RSP 16 字节对齐，
  恰为 UEFI x64 调用约定所需）。旧 FASM1 宏库原样留在树内不改动。
- **变更理由**：fasmg 完全不接受 FASM1 花括号宏，兼容层是唯一出路；
  保持旧文件不动使仍以 FASM1 汇编的源码不受影响。
- **证据文件**：`kolibrios64/kernel/fasm2_compat.inc`、
  `fasm2/include/macro/struct.inc`、`fasm2/include/macro/proc64.inc`；
  `kolibrios/kernel/trunk/struct.inc`、`kolibrios/kernel/trunk/proc32.inc`
  （32 位对照）。

---

## 3. CPU

### 3.1 描述符与特权状态：32 位 GDT/IDT/TSS → 64 位 GDT/TSS/IST

- **32 位做法**：8 字节中断门 IDT（`build_interrupt_table` 以 `movsw/stosd`
  拼装，0x40 号外另拷 DPL3 trap gate 供 `int 0x40` 系统调用）；TSS 用
  `_esp0` 承接 Ring3→Ring0 栈切换（`kernel.asm`）。
- **64 位做法**（`kernel/cpu/`，契约 K64-FOUNDATION-v1）：
  - GDT 40 字节：null / code 0x08（`0x00AF9A000000FFFF`，L=1）/ data 0x10 /
    TSS 0x18；TSS 描述符 16 字节，运行时按真实 `cpu_tss` 地址重建；
  - TSS 104 字节：RSP0 + IST1..IST7 槽位；本阶段 5 条 16 KiB 栈
    （IST1=DF、IST2=NMI、IST3=MC、IST4=测试向量，另加 panic 栈）；
    IOMAP base 置于 limit 之外表示无位图；
  - 装载顺序冻结：LGDT → `retfq` 远返回重载 CS → 重载 DS/ES/SS →
    清 FS/GS/LDTR → LTR；LGDT 到 LIDT 之间零控制台输出；
  - IDT 256 × 16 字节门，type 0x8E（present、DPL0、64 位中断门），
    LIDT 前逐门校验选择子/类型/IST/目标 stub 区间；
  - `cpu_init` 前置环境检查：Ring0、IF=0、EFER.LMA、CR4.PAE、CR0.PG、
    CET 未启用；8259 双片全屏蔽（0xFF），此后 IDT 拥有全部向量。
- **变更理由**：长模式下分段基本失效，但 GDT（L 位）与 TSS 仍是必须的
  ——RSP0/IST 是硬件唯一的异常栈切换机制，DF/NMI/MC 必须落在独立好栈
  上才可能留下诊断；冻结装载顺序与「半切换状态零输出」防止用半张旧表
  打印证据（bring-up 内核丢失现场的经典方式）。
- **证据文件**：`kolibrios64/kernel/cpu/api.inc`、
  `kolibrios64/kernel/cpu/gdt_tss.inc`、`kolibrios64/kernel/cpu/cpu.asm`、
  `kolibrios64/kernel/cpu/data.inc`；
  `kolibrios/kernel/trunk/core/sys32.inc`、
  `kolibrios/kernel/trunk/kernel.asm`（tss._esp0，32 位对照）。

### 3.2 两个硬件置位陷阱：TSS busy 0x8B 与 GDT Accessed 位掩码

- **32 位做法**：无对应断言体系（描述符不做运行时字节级比对）。
- **64 位做法**：契约显式编码两个 CPU 行为：LTR 会把 TSS 描述符 type 从
  0x89（available）置为 0x8B（busy），断言按 0x8B 期望；CPU 装载段时置
  Accessed 位（qword bit 40），镜像构建时该位清零，一切运行时比对必须先
  用 `CPU_GDT_DESC_RUNTIME_MASK` 掩掉该位。两条规则均有汇编期断言
  （`0x8B = 0x89 | 2`、构建值 Accessed 必须为 0）。
- **变更理由**：这是「静态期望值 vs 硬件运行后置位」的固有差异；不写进
  契约并掩码，自测会在完全正确的内核上误报失败。
- **证据文件**：`kolibrios64/kernel/cpu/api.inc`
  （CPU_TSS_DESC_TYPE_BUSY、CPU_GDT_DESC_RUNTIME_MASK 及断言）、
  `kolibrios64/tests/stage2-cpu/check.py`（独立重复同一规则）。

### 3.3 调用约定：自定义宏约定 → MS x64 ABI + 统一 128 字节栈帧

- **32 位做法**：内核用自定义 proc32 宏约定（stdcall/自定义 fastcall），
  系统调用经 `int 0x40` 直接寄存器传参；上下文用 `pushad` 全压栈、
  `iretd` 返回（`core/sched.inc`、`core/taskman.inc`）。
  （32 位 fastcall 的确切寄存器顺序不在 trunk 本地宏库内定义，见文末待核实。）
- **64 位做法**：全内核统一 Microsoft x64 整数 ABI：RCX/RDX/R8/R9 传参，
  调用方留 32 字节 shadow space、call 前 RSP mod 16 = 0，无 red zone；
  RBX/RBP/RSI/RDI/R12..R15 callee-saved；EAX 返回带符号状态码
  （0 成功，-1..-12 冻结错误码），RDX 返回主结果；DF=0、IF 不变。
  每个导出函数统一 `push rbp / mov rbp,rsp / sub rsp,128 / … / leave / ret`
  帧：128 = 32 shadow + 局部变量，且使嵌套调用天然对齐，无需逐点记账。
- **变更理由**：与 UEFI 边界同一约定，消除加载器/内核两套约定的翻译成本；
  统一帧让「每个函数都满足 ABI」成为可逐字节静态断言的性质，而不是
  逐函数人工审查。
- **证据文件**：`kolibrios64/kernel/cpu/api.inc`（约定注释与
  CPU_STACK_FRAME=128）、`kolibrios64/kernel/mm/api.inc`、
  `kolibrios64/kernel/core/contracts.inc`；
  `kolibrios/kernel/trunk/core/sched.inc`、
  `kolibrios/kernel/trunk/core/taskman.inc`（pushad/iretd，32 位对照）。

### 3.4 异常处理：手写 handler → 184 字节统一 trap frame + 精确匹配自测

- **32 位做法**：各异常独立 handler（e0..e19、page_fault_exc），
  `EXCEPT_STACK` 等专用小结构，异常主要面向杀进程/停机，不可编程断言。
- **64 位做法**：256 个汇编期生成的 stub 把每个向量归一为 184 字节
  trap frame：CR2@0、R15..RAX@8..120、vector@128、error@136、
  硬件帧 RIP/CS/RFLAGS/RSP/SS@144..176（无错误码向量补哑元，压栈顺序
  即布局）。自测 API 四参数精确匹配：
  `cpu_trap_expect(rcx=向量, rdx=期望保存 RIP, r8=恢复 RIP, r9=CPU_EXPECT*或0)`
  仅接受向量 0/3/6/14/0xF0/0xF1；dispatcher 比对向量、保存 RIP、掩码后
  错误码与掩码后 CR2，**全匹配才接受**（拷贝整帧、改写返回 RIP、消费
  arming），任何偏差直接 panic；`cpu_trap_finish` 恰好消费一次结果。
  布局由独立 virtual 块逐偏移断言，任何漂移是构建失败而非静默错位。
- **变更理由**：把「异常」变成可布防、可精确断言、可恢复的事件，是自测
  覆盖 DE/BP/UD/PF/IST 路径的前提；精确匹配（而非宽容匹配）保证错误的
  异常不可能伪装成预期异常混过门禁。
- **证据文件**：`kolibrios64/kernel/cpu/api.inc`（CPU_FRAME_*、
  CPU_EXPECT_*）、`kolibrios64/kernel/cpu/idt_traps.inc`、
  `kolibrios64/kernel/cpu/selftest.inc`、
  `kolibrios64/tests/stage2-cpu/check.py`（逐字节重建 256 个 stub）；
  `kolibrios/kernel/trunk/core/sys32.inc`（EXCEPT_STACK，32 位对照）。

---

## 4. MM（内存管理）

### 4.1 分页结构：两级递归自映射 → 四级页表 + 高半区

- **32 位做法**：非 PAE 两级 32 位分页，`page_tabs = 0xFDC00000`，
  `master_tab = page_tabs + (page_tabs shr 10)` 递归自映射，内核固定
  链接 `OS_BASE = 0x80000000`。
- **64 位做法**：四级页表（PML4/PDPT/PD/PT），内核高半区
  `0xFFFFFFFF80000000`。stage-2 VMM **沿用加载器装入的 CR3**，不自建
  地址空间：页表页经 identity 映射访问，故一切表页限低 4 GiB；叶子
  物理地址则允许 CPUID 报告的全物理宽度（`pa_mask` 按实际位宽导出）。
  walk 支持 4 KiB/2 MiB/1 GiB 叶子，有效权限按路径合成：RW/US 取 AND、
  NX 取 OR；PML4 保留 PS 位、非规范地址、表页出 identity 窗口均显式拒绝。
- **变更理由**：x86-64 长模式强制四级分页，递归自映射的 32 位技巧不再
  成立；沿用 CR3 避免早期再造一次「切 CR3 丢映射」事故；表页限低 4 GiB
  是 identity 窗口的诚实约束，叶子全宽度则不浪费真实物理内存。
- **证据文件**：`kolibrios64/kernel/mm/vmm.inc`（mm_vmm_resolve 及
  模块头注释）、`kolibrios64/kernel/mm/bootmap.inc`（mm_cpu_phys_bits）；
  `kolibrios/kernel/trunk/const.inc`（page_tabs/master_tab）、
  `kolibrios/kernel/trunk/core/memory.inc`（32 位对照）。

### 4.2 物理分配：单 bitmap + cli → 三 bitmap PMM（eligible/allocated/pinned）

- **32 位做法**：单一 `sys_pgmap` 位图，`alloc_page` 用 `bsf/btr` 扫描，
  全程 `pushfd/cli` 关中断保护全局状态。
- **64 位做法**：三张位图各 128 KiB，覆盖低 4 GiB 全部 1M 个 PFN：
  - eligible：可发放（仅 UEFI conventional 且 WB、剔除
    RUNTIME/RP/RO/WP/NV 属性）；
  - allocated：公共分配器当前持有；
  - pinned：永不发放、永不经公共接口释放（固件保留区、BootInfo/内存图、
    CR3 表页等）。
  初始化顺序冻结：eligible=0、allocated=0、pinned=全 1 → 合法 conventional
  页置 eligible 并解 pin → 各保留区重新 pin。空闲 = eligible ∧ ¬allocated
  ∧ ¬pinned；分配为全 1M PFN 空间 next-fit，新页经 identity 映射清零。
  计数增量维护，`pmm_get_stats` 重数位图并交叉校验
  `total = free + allocated + reserved` 不变量。低 1 MiB 永久保留，
  加载器映像+栈上限 32 MiB。本阶段单核 IF=0，无锁需求。
- **变更理由**：「可分配」「已分配」「绝不可动」是三种正交状态，单 bitmap
  无法表达固件保留与表页 pin 的语义；冻结初始化顺序 + 重数校验使 PMM
  状态可被宿主模型与 QEMU 双重审计。
- **证据文件**：`kolibrios64/kernel/mm/pmm.inc`、
  `kolibrios64/kernel/mm/bootmap.inc`、`kolibrios64/kernel/mm/api.inc`、
  `kolibrios64/kernel/core/contracts.inc`（K64_LOW_RESERVED_END/K64_IMAGE_MAX）；
  `kolibrios/kernel/trunk/core/memory.inc`（alloc_page，32 位对照）。

### 4.3 映射策略：统一 RW → public 窗口 + W^X + boot_protect

- **32 位做法**：内核页普遍可写可执行，无 NX（32 位非 PAE 无 NX 位），
  无按区域的权限收紧。
- **64 位做法**：公共映射只允许落在
  `[0xFFFFC00000000000, 0xFFFFC20000000000)`（2 TiB 窗口，规范高半区，
  汇编期断言）；`vmm_map` 仅接受两种权限组合：只读可执行或可写不可执行
  （`MM_MAP_ALLOWED = RW | NX`，RW+可执行、任何 cache 属性一律拒绝），
  恒 present + supervisor。缺表离线分配、在新零页内链接、经**单次存储**
  发布进已存在的上级表；失败回滚全部新表页。`vmm_boot_protect` 仅供
  集成阶段使用：只接受当前内核+栈高半区范围内的既有 4 KiB 叶子，
  先整段验证后首次存储，把 CPU/MM/core 数据区收紧为 RW/NX。
- **变更理由**：W^X 消除「可写又可执行」的内核攻击面/自伤面；单存储发布
  保证并发观察者（以及故障路径）看不到半成品映射；boot_protect 范围
  白名单防止早期集成代码误改任意映射。
- **证据文件**：`kolibrios64/kernel/mm/vmm.inc`（映射规则、
  vmm_boot_protect）、`kolibrios64/kernel/mm/api.inc`、
  `kolibrios64/kernel/core/foundation.inc`（数据区 RW/NX 收紧调用）。

### 4.4 早期内存池：malloc/slab → 16 MiB bump heap（无 free、失败全回滚）

- **32 位做法**：内核 heap（`core/heap.inc`）+ slab（`core/slab.inc`）
  通用分配器。
- **64 位做法**：public 窗口基址处固定 16 MiB bump heap：初始映射
  64 KiB，按 4 KiB 页惰性增长（RW/NX），bump 指针分配、调用方给 2 的幂
  对齐（16..4096，0 视为 16），**没有 free**。增长中任何一次映射失败：
  逆序 unmap 本次新增页并把数据页归还 PMM；新建页表页有意保持 pin
  （与 VMM 回滚契约一致，不回收表页）。
- **变更理由**：早期阶段只需要单调增长的少量内存，bump 指针无元数据、
  无碎片、失败语义简单到可以完整回滚并被失败注入验证；通用分配器
  留待后续里程碑。
- **证据文件**：`kolibrios64/kernel/mm/heap.inc`、
  `kolibrios64/kernel/mm/api.inc`（MM_HEAP_*）；
  `kolibrios/kernel/trunk/core/heap.inc`、
  `kolibrios/kernel/trunk/core/slab.inc`（32 位对照）。

### 4.5 可测性：无 → 失败注入钩子（第 N 次分配失败）

- **32 位做法**：无失败注入机制，分配失败路径不可主动触发。
- **64 位做法**：`mm_pmm_hook` 倒计数钩子：`mm_test_fail` 置 N 使第 N 次
  表页分配返回 ENOMEM，`mm_test_fail_hits` 记录命中次数。实现要点被
  写成注释与静态断言：分支必须测试 dec 后 EAX 中的倒计数，而非 hits
  inc 的 flags（历史缺陷：`inc` 覆盖 flags 致 `jnz` 误判、钩子永不触发）。
  QEMU 集成判定冻结 `hook_hits = 3`。
- **变更理由**：PMM/VMM/heap 的卖点是失败回滚，而回滚路径在真机上几乎
  不会自然发生；确定性注入使「第 N 次失败必须完整回滚」成为可重复断言。
- **证据文件**：`kolibrios64/kernel/mm/pmm.inc`（mm_pmm_hook）、
  `kolibrios64/tests/stage2-mm/check.py`（钩子 flags 顺序静态断言）、
  `kolibrios64/tools/run-qemu-debug.py`（EXPECTED_COUNTERS）。

---

## 5. 验证体系

### 5.1 总体：宿主直接运行测试 → 分层验证（静态门禁 + QEMU 唯一真实执行）

- **32 位做法**：`runtests.py` 等宿主侧测试直接运行程序/内核相关测试，
  执行环境即宿主。
- **64 位做法**：两层分工明确——
  - **宿主静态门禁**（原生 arm64 python3，不执行任何 guest 机器码）：
    `tests/stage2-cpu/check.py`、`tests/stage2-mm/check.py`、
    `tools/check-boot-contract.py`；
  - **QEMU TCG 全系统模拟**：唯一真实执行环境，
    `tools/run-qemu-debug.py` 统一入口（调试/冒烟双模式）。
- **变更理由**：内核代码需要 CR3/EFER/CPUID/真实物理内存等特权状态，
  宿主用户态无法诚实提供；静态门禁在字节级抓布局与契约漂移，QEMU
  提供可信 CPU 语义且崩溃完全隔离在 guest 内。
- **证据文件**：`kolibrios64/tests/stage2-cpu/check.py`、
  `kolibrios64/tests/stage2-mm/check.py`、
  `kolibrios64/tools/run-qemu-debug.py`；
  `kolibrios/kernel/trunk/runtests.py`（32 位对照）。

### 5.2 宿主静态门禁的四根支柱

- **32 位做法**：无对应机制。
- **64 位做法**：
  1. **双 ORG 汇编**：`tests/*/layout.asm` 按内核 include 方式包进探针，
     check.py 各汇编两次（org 0 与 org 0xFFFFFFFF80000000）：org 0 供
     宿主模型按物理地址读 fixture；高半区证明模块可链接于内核基址且
     相对布局不变、数据区严格封尾。
  2. **契约独立副本**：check.py 内的契约常量**刻意重复**而非 import
     汇编源（CPU/MM 模块内部也各持 CPU_*/MM_* 私有副本，
     `core/contracts.inc` 汇编期证明三份一致）；任何一侧漂移必须显式
     修另一侧，而不是自动「达成一致」。
  3. **字节级断言**：GDT/TSS/GDTR/IDTR、256 个 IDT 门、256 个 stub 逐字节
     重建比对（含哑元错误码规则、压栈顺序、16 字节对齐、shadow space、
     iretq 尾部）；导出函数统一 128 字节帧逐个验证；MM 侧由纯 Python
     主机模型直接从汇编产物字节中读页表/BootInfo/内存图，与 layout.asm
     内**手写** fixture 期望比对（模型漂移会失败而非自洽）。
  4. **负向 fixture**：对故意破坏的源码副本重跑整条流水线，要求每一个
     都必须失败（fail-closed）。
  另有 `check-boot-contract.py`：解析 include 图并构建跨文件控制流图，
  结构化解码调用/跳转与寄存器证明，验证 ExitBootServices 重试重新发布
  内存图、首次尝试后无路径可达 UEFI 控制台、COM1 路径真实存在于产物、
  自举 OUTDIR 与内核 OUTDIR 隔离。
- **变更理由**：不运行机器就能覆盖「布局、契约、控制流」三类最容易
  静默漂移的性质；独立副本 + 手写期望 + 负向 fixture 三招合起来防止
  「测试与实现一起错」。
- **证据文件**：`kolibrios64/tests/stage2-cpu/layout.asm`、
  `kolibrios64/tests/stage2-cpu/check.py`、
  `kolibrios64/tests/stage2-mm/layout.asm`、
  `kolibrios64/tests/stage2-mm/check.py`、
  `kolibrios64/kernel/core/contracts.inc`、
  `kolibrios64/tools/check-boot-contract.py`、
  `kolibrios64/tools/test-boot-contract-checker.py`。

### 5.3 QEMU TCG：唯一真实执行环境

- **32 位做法**：无强制模拟环境约定。
- **64 位做法**：`tools/run-qemu-debug.py`（Darwin arm64 宿主，QEMU x86_64
  仅 TCG）：私有产物目录构建 + vvfat ESP（EFI/BOOT/BOOTX64.EFI、
  EFI/KERNEL64.BIN、startup.nsh）+ 仓库自带 OVMF.fd + COM1 落 serial.log
  + gdbstub 仅绑定 127.0.0.1。默认 `-S` 冻结调试（lldb 经
  `tools/gen-kernel-symbols.py` + `tools/kernel64-elf.asm` 产出的符号
  ELF 下硬件断点；TCG 无 watchpoint）；`--no-freeze` 冒烟模式判定冻结：
  十个里程碑 `K64-BOOT-OK → K64-CPU-OK → K64-PMM-OK → K64-VMM-OK →
  K64-HEAP-OK → K64-IRQ-OK → K64-INPUT-OK → K64-GUI-OK →
  K64-DESKTOP-OK → K64-FOUNDATION-OK` 各恰好一次且按序
  （K64-IRQ-OK 随 IRQ-v1、K64-INPUT-OK 随 IRQ-v2、K64-GUI-OK 随
  GUI-G1、K64-DESKTOP-OK 随桌面壳插入，见 §6/§7/§8/§9），禁止
  `K64-CPU-PANIC`/`K64-BOOT-FAIL`，CPU 自测 passed = 0x5FF（串口报告行），
  十六计数器 `mm_mask = 0`、`hook_hits = 3`、`core_mask = 0`、
  `irq_mask = 0`、`irq_test_ticks = 11`、`input mask = 0`、
  `kbd_count = 6`、`mouse_count = 6`、`stage = 6`、
  `video_selftest_mask = 0`、`desktop mask = 0`、`desktop stage = 5`、
  `keys = 2`、`cursor = (557,411)`、`gui_frame_stage = 3`（成功路径
  不打印，经 gdbstub 从 guest 内存读取；irq 两项随 IRQ-v1、video
  一项随 GUI-G1、input 四项随 IRQ-v2、desktop 六项随桌面壳新增，
  ticks 终值 10→11 的推导见 §8.7，kbd/mouse 2/3→6/6 与 desktop
  计数推导见 §9.5）。冒烟循环另驱动 IRQ-v2 输入握手与桌面壳握手：
  经 gdbstub 轮询 input_test_stage / desktop_test_stage、按 stage 经
  monitor 注入 sendkey/mouse_move/mouse_button（见 §8.8/§9.6）；
  GUI 帧取证窗口经 gdb_write_mem 'M' 包写 RELEASE 放行 guest 有界
  自旋（§9.5）。像素判定为**三帧取证**：screen-gui.ppm（28 探针）+
  screen-echo.ppm（回显帧）+ screen.ppm（终帧），另有 -d int 向量
  交付计数断言（ok 模式 v21=6 / v2c=18，skip 模式 2/9），见 §9.6；
  `--gui-skip` 回退判定模式（随 GUI-G1 新增，桌面壳扩展为
  GUI-SKIP + DESKTOP-SKIP 级联，见 §7.6/§7.8/§9.7）。默认 CPU
  `qemu64,+popcnt`（裸 qemu64 缺 MM 所需 POPCNT）。QEMU 进程组随退出/中断整体清理，不留 stray 进程。
  注意：QEMU TCG 自行翻译 guest 指令，**与宿主 Rosetta 无关**；正常启动
  在 `-d cpu_reset` 下有 2 次复位（上电 + OVMF 平台复位），判异常须排除。
- **变更理由**：TCG 提供确定性的特权级全系统环境，失败即 guest 内三重
  故障/panic，可观测、可复现、与宿主完全隔离；冻结数值判据使「跑通」
  变成可回归的硬门禁而非目测。
- **证据文件**：`kolibrios64/tools/run-qemu-debug.py`、
  `kolibrios64/tools/gen-kernel-symbols.py`、
  `kolibrios64/tools/kernel64-elf.asm`、`kolibrios64/OVMF.fd`、
  `kolibrios64/kernel/core/foundation.inc`（里程碑发射顺序）。

### 5.4 决策记录：弃用 Rosetta 进程内执行验证

- **32 位做法 / 曾经的 64 位尝试**：早期 stage2-mm 门禁含进程内执行层：
  宿主 Python 以 `arch -x86_64`（Rosetta 转译）经 ctypes mmap arena
  直接执行 fasm2 产出的裸机器码，配跳转桩重定位与 `--exec-child` 子进程。
- **64 位现行做法**：该执行层已**整体删除**（不留双轨），check.py 仅在
  原生 arm64 python3 下运行静态字节断言 + 纯 Python 主机模型，无任何
  `arch -x86_64` 调用；行为覆盖由模型夹具 + 静态断言承接，端到端 CPU
  语义验证全部迁移至 QEMU 集成阶段（§5.3）。
- **变更理由（决策记录）**：
  1. Rosetta 是不可控黑盒：低 4 GiB 保留、翻译行为不透明，无法诚实
     模拟内核所需地址空间；
  2. 进程内执行使每次探针失败都变成宿主 Python 崩溃与 macOS
     ReportCrash 弹窗，惊扰用户并污染诊断报告；
  3. 被否方案：子进程隔离 + Mach EXC_CRASH 崩溃报告抑制 + 预期故障
     returncode 断言——技术上已实证可行，仍被判定为不必要的复杂化而
     弃用。
  失效条件：将来引入可控 x86-64 原生宿主或用户级模拟器（如 Unicorn）
  可重新评估。该决策已写入仓库（check.py 第 7 节注释），非仅口头约定。
- **证据文件**：`kolibrios64/tests/stage2-mm/check.py`（section 7，
  「behavioural coverage lives in the QEMU integration stage」注释完整
  记录删除原因与承接方案）、`kolibrios64/tools/run-qemu-debug.py`。
  （历史崩溃次数、检查计数 1403→1309 等细节来自项目决策记录，仓库内
  无计数存档，标注为决策记录口径。）

---

## 6. IRQ-v1：LAPIC 定时器闭环（提交 `983111c`）

> 状态：已通过独立验证与收口审查（含两项必改修复：ISR 降序冲刷、GOP
> 命中标记守卫），已随提交 `983111c` 入库。提交范围：kernel/irq 新模块、
> mm 的 vmm_map_mmio 与 bootmap 放宽、cpu 异步分发、boot GOP 交接、
> core 集成、tools 扩展、tests/stage2-irq 及 cpu/mm 测试扩展、本文档；
> **不含** kernel/video 与 tests/stage2-fb（GUI 轨当时未集成，后随
> GUI-G1 收口提交，见 §7）。

### 6.1 中断控制器：PIC 兜底 + APIC 可选双轨 → 纯 LAPIC xAPIC MMIO

- **32 位做法**：`irq_mode` 变量在 IRQ_PIC/IRQ_APIC 间切换，PIC_init 兜底、
  APIC_init→LAPIC_init 可选升级；LAPIC_init 的 ISR 冲刷为**升序**
  ISR0→ISR7（`add edx, 0x10`）。
- **64 位做法**：纯 LAPIC xAPIC，冻结顺序：vmm_map_mmio 把架构物理地址
  0xFEE00000 映射到固定 VA 0xFFFFC00002000000（PCD|RW|NX 单 4 KiB 页）→
  8259 完整 ICW1-4 重映射 0x20/0x28 + OCW1 全屏蔽并**读回验证**（端口
  0x80 posted-write 延迟）→ IA32_APIC_BASE MSR 0x1B 验证 base 与 bit 11
  并显式写回 → TPR=0、SVR=0x1FF（使能 + spurious 0xFF）、四个 LVT 全
  屏蔽 → ISR **降序** ISR7→ISR0 冲刷固件残留在服位，每个快照位一次
  EOI，上界 8×32=256 次，无无界等待。
- **变更理由**：单 CPU 首阶段不需要 IOAPIC/双轨；EOI 的硬件语义是清
  **最高**在服向量而非软件正在看的位——升序扫描会把 EOI 耗在更高位
  上、低位永留在服（32 位代码恰为升序，此为收口审查必改修复点）；
  读回/MSR 验证把「以为屏蔽了」变成证据。
- **证据文件**：`kolibrios64/kernel/irq/api.inc`、`lapic.inc`、`irq.asm`；
  `kolibrios/kernel/trunk/core/apic.inc`（PIC_init/APIC_init/irq_mode、
  升序冲刷，32 位对照）。

### 6.2 时钟：PIT 100Hz tick + HPET/PIT refresh 校准 → LAPIC periodic + PIT ch2 校准

- **32 位做法**：PIC 模式下 PIT channel 0 mode 2（0x34）100Hz tick；
  APIC 模式 LAPIC timer 用 divide=1、最大初值 + delay_ms(640) 校准，
  delay_ms 优先 HPET get_clock_ns，否则端口 0x61 refresh 位轮询。
- **64 位做法**：LAPIC timer periodic，vector 0x20，10 ms/100 Hz 冻结
  契约。校准用 PIT channel 2 mode 0（gate 开、speaker 关），0xFFFF 窗口
  （约 54.9 ms @1.193182 MHz），有界轮询 0x61 的 OUT2 位；divide=16，
  三轮取中值，±5% sanity（标称 62.5 MHz = TCG 固定 1 GHz 总线钟/16），
  显式除零守卫。periodic 初值 = 实测 irq_calib_hz/100，**非硬编码**
  （标称 625000 仅作 sanity 锚点，汇编期断言推导关系）；tick 计数为
  64 位 qword（irq_tick_count 终身计数 / irq_test_ticks 每腿复位）。
- **变更理由**：实测推导使频率在 ±5% 带内漂移时 tick 仍为 10 ms；中值
  抑制单轮抖动；PIT mode 0 的 +1 周期 quirks 为 1/65536 量级，远低于
  sanity 带，显式记录后忽略；所有循环有界。
- **证据文件**：`kolibrios64/kernel/irq/calib.inc`、`api.inc`、
  `selftest.inc`；`kolibrios/kernel/trunk/core/apic.inc`（0x34/100Hz、
  delay_ms 校准）、`kolibrios/kernel/trunk/kernel.asm`（delay_ms 的
  HPET/PIT refresh 双路，32 位对照）。

### 6.3 IRQ 分发：56 槽 handler 链表 → 单回调 + dispatch 异步分支

- **32 位做法**：`IRQ_RESERVED = 56` 槽 irqh_tab handler 链表 + 池分配，
  中断到来逐槽 ack 认领，统一 EOI。
- **64 位做法**：`cpu_irq_set_handler` 单回调注册（handler 须高半区
  规范地址、Ring0、IF=0；已注册非零再注册报 EALREADY，传 0 注销）。
  `cpu_trap_dispatch` **先**走 armed-expect 四事实精确匹配（逐字节不
  变），未匹配才进异步分支：vector ≥ CPU_IRQ_VECTOR_MIN(0x20) 且有
  注册 handler，以 RCX=frame 调用。`irq_dispatch`：0x20 增 tick 计数、
  记录 ISR/IF 证据后写 EOI（先于 stub 的 iretq）；0xFF 只计 spurious
  数**不 EOI**（LAPIC 契约）；未知向量在 handler 内直接 cpu_panic。
- **变更理由**：单 CPU 首阶段最小化；复用既有 256 stub/184 字节 frame/
  统一 128 字节帧，零新增异常机械；expect 优先保证自测语义不被异步
  分支吞掉；EOI 先于 iretq 避免同向量重入风暴。
- **证据文件**：`kolibrios64/kernel/cpu/idt_traps.inc`、
  `kolibrios64/kernel/irq/dispatch.inc`；
  `kolibrios/kernel/trunk/core/irq.inc`（32 位对照）。

### 6.4 MMIO 映射：PG_NOCACHE 直接映射 → vmm_map_mmio 公开 API

- **32 位做法**：map_io_mem + PG_NOCACHE（PG_PCD+PG_PWT）直接映射
  LFB/LAPIC/HPET，无所有权区分。
- **64 位做法**：`vmm_map_mmio(rcx=VA, rdx=PA)`：叶子固定 PCD|RW|NX，
  无 flags 参数，仅 public 窗口内 4 KiB 页；PA **负向判定**——目标页
  不得 eligible（conventional 内存必须走 vmm_map_page），MMIO/保留页
  豁免所有权检查（GOP framebuffer 实测缺席全部 memmap 描述符，故不
  做物理范围/重叠检查）；heap 范围与 core 测试 PML4 槽拒绝 EPERM，
  既有叶子 EALREADY；表页仍经 mm_pmm_alloc_table，pin/核算不变量不破。
  bootmap 的 flags 校验从「仅 MEMORY_MAP」放宽为掩码规则（未知位拒绝、
  MAP 必需、FRAMEBUFFER 可选），GOP 块按 flag 条件校验：无 flag 全零，
  有 flag 逐字段验证。
- **变更理由**：MMIO 与 RAM 的所有权语义相反，正向 eligible 检查会拒绝
  合法设备页；条件校验使 BootInfo v1 零结构变更地容纳可选特性。
- **证据文件**：`kolibrios64/kernel/mm/vmm.inc`（vmm_map_mmio）、
  `kernel/mm/bootmap.inc`、`kernel/mm/api.inc`；
  `kolibrios/kernel/trunk/const.inc`（PG_NOCACHE）、
  `kolibrios/kernel/trunk/kernel.asm`（map_io_mem 调用，32 位对照）。

### 6.5 GOP 交接：VESA/BIOS → UEFI GOP（随 IRQ-v1 提交 `983111c`）

- **32 位做法**：引导期 VESA/BIOS 设置显示模式（`boot/bootvesa.inc`）。
- **64 位做法**：加载器 LocateProtocol(GOP) → 有界 QueryMode 扫描
  （MaxMode 与 GOP_MAX_MODES=64 双重上界）找 1024x768 精确匹配；
  **命中标记守卫**：仅精确匹配路径置 gop_match=1，未命中路径（预算
  耗尽/QueryMode 失败/空 Info）绝不 SetMode（收口审查必改修复点）；
  SetMode 失败保留当前模式；BltOnly 无线性帧缓冲拒绝；Mode/Info 为
  EfiBootServicesData，必须在 EBS 前拷贝；帧缓冲须落在 identity 低
  4 GiB 内；一切失败非致命，BootInfo GOP 字段置零 + flag 清零回退。
  BootInfo 仅预留字段填值，208 字节结构零变更（8 字节对齐断言守住，
  见 §6.7 回归记录）。
- **变更理由**：未验证的 mode 号调 SetMode 是野固件调用；GOP 失败不得
  阻断启动（串口仍是主控制台）；EBS 前拷贝避免访问已死固件内存。
- **证据文件**：`kolibrios64/kernel/boot/bootx64.asm`（gop_handover）、
  `kernel/boot/bootinfo.inc`、`kernel/mm/bootmap.inc`；
  `kolibrios/kernel/trunk/boot/bootvesa.inc`（32 位对照）。

### 6.6 IF 纪律与自检：很晚 sti 常开 → 全程 IF=0 + 唯一有界 STI 窗口

- **32 位做法**：初始化大部完成后才 sti（`kernel.asm`），此后中断长期
  常开，无窗口化纪律。
- **64 位做法**：foundation 全程 IF=0；本次提交范围内全内核**唯一一条
  sti** 在 `irq/selftest.inc` 的 irq_sti_wait 助手内，助手返回前必 cli，
  无路径泄漏 IF=1。九腿自检：PIC 读回/SVR/one-shot 恰 1 tick/periodic
  恰 20 tick/mask 窗口冻结/skip-EOI 阻塞证明/IF 证据对（handler 当前
  RFLAGS.IF=0 + 被中断帧 IF=0x200）/校准带内/final 恰 10 tick。退出时
  timer 屏蔽、IF=0、irq_test_ticks=10、mask=0，冻结供 gdbstub 门禁。
  （ticks=10 为 IRQ-v1 退出口径；IRQ-v2 input 补证腿后全程终值为 11，
  见 §8.7。末腿 mask 的运行时证据缺口当时未闭合，后由 IRQ-v2
  masked-oneshot 腿补证，见 §8.7。IRQ-v2 延续本纪律：input 模块零
  STI，窗口全走 irq_sti_wait。桌面壳起全内核为**两个**合法 STI
  拥有者：irq_sti_wait 与 desktop_run 常驻循环，见 §9.4。）
- **变更理由**：有界窗口使中断行为完全可断言；IF 证据对证明中断门
  语义（handler 内 IF=0）与窗口上下文（IF=1）同时成立。
- **证据文件**：`kolibrios64/kernel/irq/selftest.inc`、
  `kernel/core/foundation.inc`、`tools/run-qemu-debug.py`；
  `kolibrios/kernel/trunk/kernel.asm`（sti 位置，32 位对照）。

### 6.7 验证口径更新（本次撰写时本地重跑实测，全部 0 失败）

- **门禁计数**：stage2-cpu 524、stage2-mm 1688、stage2-irq 295
  （时为 IRQ-v1 计数；IRQ-v2 扩至 317，见 §8.9）、
  stage2-fb 430（时为 GUI 轨独立交付计数，不在 IRQ-v1 提交内；该轨
  现已集成收口并扩至 449，见 §7.8）；check-boot-contract
  106 项 PASS；其负向变异测试 62/62 夹具 + 57/57 寄存器模型查询 +
  2/2 清理检查。
- **冒烟口径**：7 标记按序各恰一次（新增 K64-IRQ-OK），passed=0x5FF，
  五计数器（新增 irq_mask=0、irq_test_ticks=10，经 gdbstub 读取）。
  （此为 IRQ-v1 收口时口径；GUI-G1 起为 8 标记/六计数器，IRQ-v2
  起为 9 标记/十计数器，桌面壳起为 10 标记/十六计数器，见
  §5.3/§7.8/§8.9/§9.7。）
- **收口审查修复记录**：① ISR 降序冲刷（§6.1）；② GOP 命中标记守卫
  （§6.5）；③ BootInfo 8 对齐回归——GOP 字段填值不得破坏 208 字节
  布局的 8 字节对齐，`bootinfo.inc` 的 `sizeof mod 8` 汇编期断言守住。
- **证据文件**：`kolibrios64/tests/stage2-irq/`、`tests/stage2-cpu/`、
  `tests/stage2-mm/`、`tests/stage2-fb/`、`tools/check-boot-contract.py`、
  `tools/test-boot-contract-checker.py`、`tools/run-qemu-debug.py`、
  `kernel/boot/bootinfo.inc`。

---

## 7. GUI-G1：图形输出闭环（提交 `7b2c4b7`）

> 状态：已通过独立验证与收口审查（2 必改 + 3 建议全采纳），已随
> 提交 `7b2c4b7` 入库。
> 提交范围：kernel/video 新模块、core 集成（contracts.inc /
> foundation.inc / kernel64.asm include 顺序）、tools/run-qemu-debug.py
> 冒烟判定扩展、tests/stage2-fb（含 check-gui-judge.py）及本文档。
> GOP 交接的加载器改动已随 IRQ-v1 提交 `983111c` 入库，本章仅作
> 上下文简述（§7.1，详见 §6.5）。

### 7.1 GOP 交接上下文（已随 IRQ-v1 入库，详见 §6.5）

- **32 位做法**：引导期 VESA/BIOS 设置显示模式（`boot/bootvesa.inc`）。
- **64 位做法**：加载器 LocateProtocol(GOP) → 有界 QueryMode 枚举
  （MaxMode 与 GOP_MAX_MODES=64 双重上界）→ 仅精确 1024x768 命中
  （gop_match=1 守卫）才 SetMode；BltOnly 无线性帧缓冲拒绝。一切失败
  非致命：未命中保留固件 live mode（OVMF 默认 800x600，--gui-skip
  场景实测 mode 0x2）仍如实置 FLAG_FRAMEBUFFER。BootInfo GOP 字段
  偏移 @88（fb PA）/96（size）/104（width）/108（height）/112（format）/
  116（pitch），208 字节结构零变更、8 字节对齐断言守住。本轮冒烟
  实测：BootInfo @0x405158，GOP fb PA 0x80000000，1024x768 BGRX
  （mode 0x6）。
- **变更理由**：GOP 失败不阻断启动、live mode 如实交接，是 §7.4
  GUI-SKIP 回退路径的前提（完整理由见 §6.5）。
- **证据文件**：`kolibrios64/kernel/boot/bootx64.asm`（gop_handover）、
  `kernel/boot/bootinfo.inc`、`kernel/video/api.inc`（GOP 字段偏移
  私有副本 + 断言）；实测数字来自本轮冒烟 serial.log（build/ 产物
  目录，不入库）。

### 7.2 显示体系：VESA/LFB + 自有驱动 → 直接消费 GOP 物理 framebuffer

- **32 位做法**：VESA/LFB 加自有显示驱动体系（`drivers/video/`、
  `kernel/trunk/gui/`），LFB 经 map_io_mem + PG_NOCACHE 直接映射
  （§6.4）。
- **64 位做法**：首阶段不建显示驱动，直接消费 UEFI GOP 交接的物理
  framebuffer。FB 窗口 `FB_VA = 0xFFFFC00001000000` 恰起于 heap
  limit、PML4 slot 384，上界严格低于 LAPIC VA 0xFFFFC00002000000，
  得 16 MiB / 4096 页映射预算（全部汇编期断言）；1024x768x4 = 3 MiB
  参考帧经 `vmm_map_mmio` 逐 4 KiB 页映射 768 页（PCD|RW|NX）。
  PA 走 mm 的**负向判定**：framebuffer 实测缺席全部 UEFI memmap
  描述符，非 eligible 即放行（§6.4）。几何上限 2560x1600、仅 BGRX、
  size ≤ 16 MiB、pitch ≥ width、PA 页对齐；模块对外唯一依赖是
  vmm_map_mmio。栈帧为模块自有 video_enter/leave（8 push + sub 40：
  32 shadow + 第五参数槽），与 §3.3 同一 MS x64 ABI，帧形与 CPU/MM
  的 128 字节帧不同，门禁按模块宏逐函数断言。
- **变更理由**：直接消费 GOP 交接绕开实模式 VESA 与驱动枚举，是最短
  图形闭环；FB 窗口夹在 heap 与 LAPIC 之间使「不重叠、有预算」成为
  可静态断言的性质。
- **证据文件**：`kolibrios64/kernel/video/api.inc`（窗口/预算断言与
  video_enter 宏）、`kernel/video/fb.inc`（video_init）、
  `kernel/mm/vmm.inc`（vmm_map_mmio）；
  `kolibrios/drivers/video/`、`kolibrios/kernel/trunk/gui/`（32 位对照）。

### 7.3 像素格式与集成期抓修的两个真实缺陷

- **32 位做法**：无字节级颜色顺序断言，无外部像素真值判定。
- **64 位做法**：BGRX（B 在低字节，X 字节写 0）；0x00RRGGBB 的小端
  存储恰为 B,G,R,X 字节序，故 `video_bgrx` 仅 `and eax, 0x00FFFFFF`
  丢弃 alpha，掩码即全部转换。集成期抓修两个真实缺陷：
  ① **bswap 双重转换**：颜色路径多一次 bswap 使存储变 R,G,B,X，
  屏幕上红蓝互换——串口全绿无法发现，由 screendump 探针抓出
  （draw.inc 注释记录在案，负向夹具 bgrx-byteswap 钉死）；
  ② **几何寄存器被破坏**：width/height/pitch/format 暂存
  caller-saved r8-r11，被 768 次 vmm_map_mmio 调用破坏后发布垃圾
  几何；修复为映射完成后从 r12 持有的 BootInfo 重载再发布
  （负向夹具 stale-geometry 钉死）。
- **变更理由**：两个缺陷都是「调用序列成功但结果错」类真实 bug，
  其中 bswap 缺陷只能靠像素真值（§7.6）抓住；修复后均以负向
  夹具固化，防回退。
- **证据文件**：`kolibrios64/kernel/video/draw.inc`（video_bgrx 及其
  注释）、`kernel/video/fb.inc`（.mapped 重载段）、
  `tests/stage2-fb/check.py`（bgrx-byteswap/stale-geometry 夹具）。

### 7.4 几何门与失败语义（冻结口径）

- **32 位做法**：无对应分级失败语义。
- **64 位做法**：ENOTSUP **只**来自几何门——video_init 的格式/
  宽高上限/size 窗口，与 video_selftest 的非精确 1024x768 拒绝——
  foundation 视为非致命，发 `K64-GUI-SKIP` 后继续；
  FLAG_FRAMEBUFFER 缺失同样 SKIP。映射中途任何一次 vmm_map_mmio
  失败 → `VIDEO_EIO(-9)` → panic，**绝不透传原始 MM 状态**
  （MM_ENOTSUP 若透传会被 foundation 误读为几何 skip）；
  mapped_pages 在每条退出路径保留精确进度供诊断。该口径在
  api.inc 状态码注释与 foundation.inc 冻结，负向夹具
  map-fail-passthrough 钉死。
- **变更理由**：结构性 MM 故障若伪装成可跳过的几何不匹配，会静默
  吞掉真实缺陷；错误码语义分区使 SKIP 路径可信。
- **证据文件**：`kolibrios64/kernel/video/api.inc`、`fb.inc`、
  `kernel/core/foundation.inc`（.gui_skip 分支）、
  `tests/stage2-fb/check.py`。

### 7.5 字体：charUni.mt 全量字体 → 95 字形子集嵌入 + sha256 双重冻结

- **32 位做法**：`kernel/trunk/gui/charUni.mt` 全量字体文件，按码点
  索引字形。
- **64 位做法**：提取 0x20..0x7E 共 95 字形 × 16 字节 = 1520 字节
  嵌入 `font.inc`（每行 1 字节，LSB 为最左像素；源文件 GPLv2，与本
  仓库 LICENSE 一致）。sha256 双重冻结：stage2-fb/check.py 与
  check-gui-judge.py 各钉同一哈希；32 位基线文件不可达时，judge 从
  模块内嵌字节回退推导字体，仍必须过同一 sha256（收口建议修复，
  回退推导与冻结子集逐字节相等有专项断言）。
- **变更理由**：复用基线字体避免手绘漂移；双重冻结 + 回退推导使
  「字体漂移」在两侧门禁都必然失败，且基线缺席不会静默改变渲染帧。
- **证据文件**：`kolibrios64/kernel/video/font.inc`、
  `tests/stage2-fb/check.py`（FONT_SHA256）、
  `tests/stage2-fb/check-gui-judge.py`（font_bytes/derived_font）；
  `kolibrios/kernel/trunk/gui/charUni.mt`（32 位基线）。
- **勘误（FONT-FIX）**：本节原表述「MSB 为最左像素」有误，正确约定
  为 **LSB-first（bit0 = 最左像素）**，与 32 位基线 drawChar 的 bsf
  渲染一致。转录数据自始逐字节正确（sha256 冻结值未动），错在解码
  约定：text.inc 渲染器按 MSB-first 解码，且探针期望与渲染模型从
  同一错误约定派生，锁步同错自洽全绿，掩盖了全部文字逐字形水平
  镜像的缺陷（K→ꓘ 形态），直至用户实测常驻桌面才暴露。修复与
  独立 oracle 门禁见 §7.10。

### 7.6 draw-only 自检与像素真值裁决（验证口径显式声明）

- **32 位做法**：无自检画面判定机制。
- **64 位做法**：`video_selftest` 为 **draw-only（无 readback）**，
  冻结图案四层按序：8 色条各 128 列（红绿蓝黄青品红白黑）→ 1px
  白边框 → 中央 (412,284)-(611,483) 200x200 0x808080 矩形 → 左上
  (8,8) "K64 GUI-G1" 白色文本（8x16，10 字形）。图案 spec 冻结在
  api.inc 顶部表格，坐标绝对不缩放（仅接受 1024x768）；失败层号
  记入 video_selftest_mask（1 bars / 2 border / 3 rect / 4 text）。
  **像素真值由外部裁决**：冒烟在终止标记后经 QEMU monitor
  screendump 采帧到 screen.ppm，run-qemu-debug.py 以纯 Python 解析
  PPM P6，比对 28 个冻结探针（时为 GUI-G1 计数；FONT-FIX 真值化并
  扩至 32，见 §7.10）。**验证口径：串口标记 + 计数器全绿
  ≠ 画面正确**——串口证据只证明绘制调用序列与状态，像素正确性
  只能由 screendump 探针裁决。
- **变更理由**：无 readback 使 FB 保持只写证据、语义最简；外部像素
  裁决补上「画成功但画错」的检测缺口（能力边界见 §7.9）。
- **证据文件**：`kolibrios64/kernel/video/api.inc`（spec 表）、
  `kernel/video/selftest.inc`、`tools/run-qemu-debug.py`
  （PPM_PROBES 与 P6 解析）、`tests/stage2-fb/check-gui-judge.py`。

### 7.7 收口审查修复记录（2 必改 + 3 建议全采纳）

- **必改① size 上界守卫**：取整前 `cmp size, 16 MiB`——size≈2^64 时
  `add 4095` 回绕成 0 页，绕过页预算门在未映射 VA 上发布 ready=1；
  该守卫同时使 pitch*4 远离 32 位 stride 回绕（负向夹具
  size-wrap-unguarded）。
- **必改② blit 源行距补偿**：源行恒按**原始 w** 紧密打包，右缘部分
  裁剪后每行源指针补偿 `(orig_w - clipped_w) * 4`，修复第二行起读错
  源像素的缺陷（负向夹具 blit-src-stride）。
- **建议③ 映射故障 EIO 区分**：见 §7.4（负向夹具
  map-fail-passthrough）。
- **建议④ judge 字体基线缺失容错**：回退推导仍过 sha256 冻结，见
  §7.5。
- **建议⑤ foundation.inc 尾换行**：文件尾补换行（卫生项）。
- **证据文件**：`kolibrios64/kernel/video/fb.inc`、`draw.inc`
  （修复点注释）、`tests/stage2-fb/check.py`（三个新负向夹具）、
  `tests/stage2-fb/check-gui-judge.py`、`kernel/core/foundation.inc`。

### 7.8 集成与验证证据（实测，全部 0 失败）

- **foundation 顺序**：core_selftest 之后 video_init →
  vmm_boot_protect（video 数据区 RW|NX 恰 1 页）→ video_selftest →
  `K64-GUI-OK` → `K64-FOUNDATION-OK`。GUI 有意放在 leg7 表页核算
  基线之后：冻结的 3/3/3 表页 delta 不受影响（FB 映射仅新增 PT 页）。
- **宿主静态门禁**（原生 arm64 python3，不执行 guest 机器码）：
  check-boot-contract FAILURES 0；其负向变异测试 62/62 夹具 +
  2/2 清理检查 + 57/57 寄存器模型查询；stage2-cpu 524、stage2-mm
  1688、stage2-irq 295（时为 GUI-G1 时计数；IRQ-v2 扩至 317，见
  §8.9）、stage2-fb 449（11 负向夹具全部被抓，含
  size-wrap-unguarded / blit-src-stride / map-fail-passthrough；
  桌面壳扩至 493，见 §9.7；FONT-FIX 扩至 508，见 §7.10）；
  check-gui-judge 21（时为 GUI-G1 计数，judge 纯函数正基线 + 12
  负向变异全部被抓；IRQ-v2 扩至 35，见 §8.9；桌面壳扩至 92，
  见 §9.7；FONT-FIX 扩至 96，见 §7.10）。
- **QEMU TCG 冒烟**（唯一真实执行环境，禁 Rosetta 口径延续 §5.4）：
  128/256 MiB 多轮；8 串口标记按序各恰一次（K64-GUI-OK 位于 IRQ 与
  FOUNDATION 之间）；passed=0x5FF；6 计数器经 gdbstub 读取全为冻结
  值（mm_mask=0、hook_hits=3、core_mask=0、irq_mask=0、ticks=10、
  video_selftest_mask=0；ticks=10 为 GUI-G1 时口径，IRQ-v2 起为 11，
  见 §8.7）；screendump 1024x768，28 探针全绿（时为当时口径；该
  全绿后经 FONT-FIX 证明含锁步自洽成分，探针真值化并扩至 32，
  见 §7.10）。
- **--gui-skip 回退场景**（GOP_MAX_MODES=0 加载器）：保留固件 live
  mode 800x600，`K64-GUI-SKIP` + `K64-FOUNDATION-OK`，无 panic、
  无像素断言。
- **独立验证者复核**：全帧 786432 像素（1024x768）与冻结 spec 模型
  逐一比对，0 差异。
- **坏内核 panic profile**：变异内核触发 #UD，rip 精确命中变异 VA，
  证明 panic 诊断路径有效。
- **证据文件**：`kolibrios64/kernel/core/foundation.inc`、
  `kernel/video/data.inc`（恰 1 页数据区断言）、
  `tests/stage2-cpu/`、`tests/stage2-mm/`、`tests/stage2-irq/`、
  `tests/stage2-fb/`（check.py + check-gui-judge.py）、
  `tools/check-boot-contract.py`、`tools/test-boot-contract-checker.py`、
  `tools/run-qemu-debug.py`；冒烟实测数字来自本轮 build/ 产物
  （g1-final-128 / g1-smoke-256 / g1-skip 等，不入库）。

### 7.9 已知遗留（如实记录，不粉饰）

- `draw.inc` 文件尾无换行（卫生项，下次顺手；本轮实测文件以 ret
  结尾无 0x0A）。（此项已随桌面壳改动修复，见 §9.7；本节保留
  当时口径。）
- draw-only 自检的数据变异（如颜色常量漂移）依赖外部 screendump
  探针检测——这是**能力边界而非漏检**：串口/计数器无法区分「画对」
  与「画错」，口径已在 §7.6 显式写明。
- 末腿 timer mask 的运行时证据缺口当时留待 IRQ-v2；现已由 IRQ-v2
  masked-oneshot 腿补证收口（见 §8.7）。

### 7.10 FONT-FIX：字体位序锁步缺陷与独立 oracle 门禁（勘误补录）

> 状态：修复已通过独立验证（7/7）与收口审查（无阻断、无必改）；
> 已随提交 7080025 入库。本节是对 §7.5/§7.6 的勘误补录：
> GUI-G1 当时的全绿结论在当时的约定下真实成立，错的是约定本身。

- **32 位做法**：`kolibrios/kernel/trunk/gui/font.inc:316-323`
  drawChar 用 `bsf eax, edx` 找出行位图的最低置位、乘像素间距落点
  ——即 **LSB-first：bit0 = 最左像素**。这是字体位序的唯一渲染
  oracle，charUni.mt 的真值位序由它确定。
- **64 位做法（缺陷与修复）**：charUni.mt 提取的 95 字形子集数据
  逐字节正确（FONT_SHA256 `a61bf766…` 冻结值修复前后未动），但
  text.inc 渲染器按 MSB-first 解码（`test 0x80`/`shl`），且全部
  探针期望与 Python 渲染模型从同一错误约定派生 → 渲染器、模型、
  探针**锁步同错而自洽**：spec 模型探针 22/22、GUI 28 探针、
  judge 92 项曾全过，而实际全部文字逐字形水平镜像（K→ꓘ 形态），
  由用户实测常驻桌面发现。修复取方案 A（渲染器改 LSB，数据不动）：
  - `text.inc`：`test r9b, 0x01` / `shr r9b, 1`（静态钉改
    `41 F6 C1 01` / `41 D0 E9`）；font.inc/api.inc 仅改正注释；
  - check.py 与 check-gui-judge.py 渲染模型改
    `glyph[row] & (1 << col)`；
  - 探针真值化并补镜像敏感点：GUI 28→32、common 15→27。真值化
    并非全盘翻转：新增 20 点中实测 17 点对镜像敏感；旧 h/i 6 点
    期望本身是镜像版，按 charUni.mt 真值重推。对称行无鉴别力
    （如 '1' row3=0x18），实现期真值纠偏一例：'1' 的镜像敏感旗在
    row4=0x14（探针 (130,12) 亮 / (133,12) 灭），而非初选 row3；
  - **新增独立 oracle 门禁**（check_font_oracle）：手抄 K/1 原始
    真值 32 字节 + sha256 `2aa1d9ca…` 钉，直对 charUni.mt 逐字节
    比对（基线不可达时 pinned 副本顶替），并断言 LSB/MSB 解码在
    鉴别像素上必然相异——真值不再从渲染器/模型派生；
  - 负向加固：check.py 新增 `msb-bitorder` 源码 fixture（渲染器
    回 MSB，静态钉 + 镜像敏感探针必抓）；judge 新增镜像帧负向
    （逐字节 bit-reverse 渲染 GUI/echo/final 三帧必 FAIL，并断言
    镜像模型与真值确实相异）。
- **关键差异与教训**：
  - **探针期望必须从独立真值源派生**。§7.6 的外部像素裁决补上了
    「串口全绿 ≠ 画面正确」的缺口，但本例暴露更深一层：当期望
    本身从被测实现（或与之共享约定的模型）派生时，渲染器与模型
    可锁步同错，像素裁决退化为自证，产生全绿假象。
  - **oracle 门禁是防锁步的结构性手段**：真值直接钉在 32 位基线
    原始字节上（独立于 64 位渲染器与 Python 模型），加上「LSB/MSB
    解码必然相异」的鉴别断言，使任何一侧回退到错误约定都立即
    失败。
  - 数据 sha256 冻结只能防「数据漂移」，防不了「解码约定错」——
    两者正交，本例数据自始正确。
- **验证证据**（宿主门禁 + QEMU TCG，全部 0 失败）：
  - 门禁：stage2-fb 493→508、check-gui-judge 92→96；其余不变
    （cpu 524 / mm 1688 / irq 317 / input 402 / desktop 386）。
  - QEMU 128/256 MiB 各 2 次：137 [ok] / 0 FAIL。
  - 独立真值比对：两轮 ok 的三帧文字区域逐像素比对 charUni.mt
    LSB 解码，11776 像素 0 mismatch，其中 1224 像素可判别旧镜像
    （旧 MSB 解码下这些像素必错）。
  - 三个自制变异全被抓：渲染器 shl 回归（mutA，fb 门禁 FAIL）、
    模型 MSB 回归（mutB，fb 门禁 FAIL）、真实帧字形镜像（mutC，
    judge 三帧 FAIL）。
  - SKIP 与 panic profile 不回归（K64-DESKTOP-SKIP 40 [ok]；坏内核
    panic reason/message 照旧命中）。
  - 证据文件：`kolibrios64/kernel/video/text.inc`（修复点注释）、
    `font.inc`、`api.inc`（注释改正）、`tests/stage2-fb/check.py`
    （ORACLE_TRUTH/ORACLE_SHA256、check_font_oracle、msb-bitorder
    fixture）、`check-gui-judge.py`（mirror_font 负向）、
    `tools/run-qemu-debug.py`（32/27 探针）；
    `kolibrios/kernel/trunk/gui/font.inc`（drawChar bsf oracle）、
    `gui/charUni.mt`（真值源）；实测数字来自 build/fontfix-*、
    build/qa109/（gate-*.log、ok128/ok256、ppm-truth.log、
    truth-check.log、mutA/B/C 与 mut-replay.log、skip128*.log、
    fontfix-panic.log；build/ 产物不入库）。
  - 收口审查：无阻断、无必改；建议项 S1（text.inc/api.inc 补
    pre-existing 尾换行）由提交环节顺手落实。

---

## 8. IRQ-v2：输入闭环（提交 `ddad22d`）

> 状态：已通过独立验证（8/8）与复验（6/6），收口审查（1 必改 +
> 5 建议全采纳）完成，已随提交 `ddad22d` 入库。（「1 必改」定性
> 后有勘误，见 §8.4 勘误注。）提交范围：kernel/input 新模块、
> irq dispatch 纯增量与向量契约、mm IOAPIC VA 契约、core 集成
> （contracts.inc / foundation.inc / kernel64.asm include 顺序）、
> tools/run-qemu-debug.py 注入编排与判定扩展、tests/stage2-input
> 新门禁及 stage2-irq / fb-judge 扩展、本文档。

### 8.1 32 位基线对照：保留语义、丢弃实现

- **32 位做法**：PIC+APIC 双轨（`kernel.asm` 顺序 PIC_init→PIT_init→
  APIC_init，irq_mode 切换，见 §6.1）；56 槽 irqh_tab handler 链表
  （§6.3）；键盘 `hid/keyboard.inc` 以 set1 keymap（`data32.inc`
  keymap/keymap_shift 行）+ 修饰键状态机解码；鼠标
  `drivers/mouse/ps2mouse4d` 走 0xA8 启鼠标口→0xFF 复位→0xF4 启报告
  序列，支持 3/4 字节包（滚轮）；`hid/mousedrv.inc` 做光标
  save/restore；事件经 EVENT_KEY=0x02 / EVENT_MOUSE=0x20 掩码
  （`const.inc`）送达 top-window 进程。
- **64 位做法**：保留语义——set1（translated）keymap 索引、修饰键 +
  break 0x80 + 0xE0 前缀、3 字节包 bit3 sync 校验 + 符号扩展；丢弃
  实现——OS_BASE 绝对布局（高半区契约取代）、多键盘链表/mutex（单
  键盘单回调）、locale/hotkey（冻结 en_US 双 map）、滚轮/加速度
  （首版仅 3 字节包）、用户态事件投递（首版事件留在内核态缓冲，
  桌面壳里程碑再消费）。
- **变更理由**：语义对齐使 32 位 keymap 行可直接对照复核，丢弃的
  都是多任务/多设备/本地化设施——单核首阶段没有它们的宿主，提前
  搬运会引入无法验证的复杂度。
- **证据文件**：`kolibrios/kernel/trunk/kernel.asm`（PIC_init/PIT_init/
  APIC_init）、`core/irq.inc`、`hid/keyboard.inc`、`data32.inc`、
  `hid/mousedrv.inc`、`const.inc`（EVENT_KEY/EVENT_MOUSE）、
  `drivers/mouse/ps2mouse4d/ps2mouse.asm`（0xA8/0xFF/0xF4）；
  `kolibrios64/kernel/input/keyboard.inc`（keymap 语义对照注释）、
  `mouse.inc`。

### 8.2 IOAPIC bring-up：间接窗口 + 派生 RTE 索引（含规格笔误纠错）

- **32 位做法**：APIC_init 只管 LAPIC，外部中断走 PIC 兜底，无
  IOAPIC RTE 管理（§6.1）。
- **64 位做法**：IOAPIC PA 0xFEC00000 经 `vmm_map_mmio` 映射到 VA
  0xFFFFC00003000000——严格高于 LAPIC VA、间距 16 MiB（同时越过
  整个 FB 窗口）、2 MiB 对齐、同 PML4 slot 384，全部汇编期断言
  （mm/api.inc），**零 MM API 改动**；IOREGSEL/IOWIN 间接读写叶子；
  VER 寄存器实测 sanity（version ≥ 0x10 且 ≠ 0xFF、项数 ≥ 13，
  实测值记入证据而不硬编码假设）；RTE pin1 向量 0x21、pin12 向量
  0x2C，索引按 **0x10+2n 汇编期派生**（0x12/0x13、0x28/0x29）；
  Fixed/Physical/active-high/edge，先写高 dword（dest 0）后写低
  dword，bringup 一律 mask=1（0x10021/0x1002C），四个 dword 全部
  读回精确比对；8259 保持全屏蔽（§6.1 口径延续）防双中断。
- **规格笔误纠错（如实记录）**：规格曾把鼠标 RTE 索引写成
  0x38/0x39——按派生公式 0x10+2n 这对应 **pin 20** 而非 pin 12。
  实施期以派生公式修正为 0x28/0x29，api.inc 汇编期断言「RTE 索引
  必须从引脚号派生」+ 负向夹具 mouse-rte-index-drift（变异回 0x38
  必须汇编失败）双重钉死。
- **变更理由**：派生公式 + 断言使「索引对不上引脚」这类规格/实现
  漂移在汇编期即失败；bringup mask=1 防止固件噪声在配置完成前
  竞态触发；VER sanity 用实测下限而非硬编码版本，换 QEMU 版本不
  静默失效。
- **证据文件**：`kolibrios64/kernel/input/ioapic.inc`、`api.inc`
  （派生断言）、`kernel/mm/api.inc`（MM_MMIO_IOAPIC_VA 六条断言）、
  `kernel/core/contracts.inc`（K64_*/MM_*/INPUT_* 三副本比对）、
  `tests/stage2-input/check.py`（ioapic-rte-mask-removed /
  mouse-rte-index-drift 夹具）。

### 8.3 8042 bring-up：冻结序列 + 全有界 + 致命失败语义

- **32 位做法**：ps2mouse4d 驱动内直接操作端口，无统一有界原语层，
  失败语义不分级。
- **64 位做法**：冻结序列——禁双口（0xAD/0xA7）→ flush（上界 64，
  返回 drain 数）→ 读 CCB（0x20）确认 **translation bit6=1**（SET
  0x43 / CLEAR 0x30，CPU 侧见 set1，与 32 位 keymap 语义对齐）→
  KIE/MIE → 启双口（0xAE/0xA8）→ 0xD4 前缀 + 0xFF 复位（ACK 0xFA +
  0xAA + ID 必须 0x00）→ 0xF6 默认参数 → 0xF4 启报告 → 尾 flush。
  一切等待有界；0xFE 重发 ≤ 5 次；**零预算立即失败**（防 dec/jnz
  回绕成 2^32 次自旋）。初始化失败 = 致命 panic：IOAPIC/8042 是
  强制平台设备，**没有 skip**（区别于 GUI 的 ENOTSUP 可跳过，
  §7.4）。
- **变更理由**：translation 位决定 CPU 看到的码制，不确认就复用
  set1 keymap 是静默错译；有界 + 重发上限 + 零预算兜底使 bring-up
  在设备缺席/异常时确定性失败而非挂死；强制设备失败若可跳过，
  后续自检会在无输入硬件的假环境上「通过」。
- **证据文件**：`kolibrios64/kernel/input/ps2.inc`（原语与序列注释）、
  `input.asm`（input_init）、`kernel/core/foundation.inc`（panic
  分支）；`kolibrios/drivers/mouse/ps2mouse4d/ps2mouse.asm`
  （32 位对照）。

### 8.4 dispatch 纯增量与 bit5 来源过滤（收口审查必改）

- **32 位做法**：irq 链表逐槽 ack 认领（§6.3），无来源过滤概念。
- **64 位做法**：单回调契约不变；`.keyboard`/`.mouse` 分支放在
  leave/ret **之后**纯增量——timer/spurious 的冻结字节序列不动
  （门禁断言单 ret、恰两个 EOI 写点、`.input_eoi` 直跳回 `.done`）；
  EOI 归 dispatch（`.input_eoi`），handler 是 IF=0 叶子（无 heap、
  无串口、无 EOI、无无界等待）。**bit5（AUX）来源过滤**：键盘叶子
  不消费鼠标字节（bit5 置位即返回），鼠标叶子不消费键盘字节
  （bit5 清零即返回），均不读 0x60 不动计数；未消费字节保持 OBF
  满 → 8042 保持另一口 IRQ 线 asserted（masked RTE 在 IOAPIC IRR
  锁存边沿），由对方叶子在自己的交付中消费——防双流互吞，此为
  收口审查**必改修复**。两个守卫极性相反（键盘 jnz / 鼠标 jz），
  各以独立负向夹具钉死（keyboard-aux-check-removed /
  mouse-aux-check-removed），共享钉桩无法证明两侧。
- **变更理由**：冻结字节不动使 IRQ-v1 的全部门禁断言原样回归；
  来源过滤把「谁消费哪个字节」变成硬件状态位裁决而非时序假设，
  双流同时 live 时计数仍精确。
- **证据文件**：`kolibrios64/kernel/irq/dispatch.inc`、`api.inc`
  （IRQ_VEC_KEYBOARD/MOUSE 冻结 + 排序断言）、
  `kernel/input/keyboard.inc`、`mouse.inc`（来源过滤注释）、
  `tests/stage2-irq/check.py`（two_eoi_sites / input_eoi_jmps_to_done
  等）、`tests/stage2-input/check.py`。
- **勘误注（桌面壳收口审查 I1，如实记录；上方历史正文不改写）**：
  本节把 bit5 来源过滤定性为「必改修复」系 over-claim——8042 输出
  缓冲为单字节 OBF，IRQ 仅在字节进入 OBF 时 assert，单 CPU +
  handler IF=0 下正常流量的键鼠 misrouting 不可能发生。bit5 过滤的
  实际定性是**防御性硬化**（phantom 交付 + flush 组合的理论路径），
  而非修复真实可触发缺陷；实现与两侧负向夹具本身不受影响，
  仍然有效。后续章节与记录以本注定性为准。

### 8.5 键盘解码与缓冲：set1 语义对齐 + 消费字节数口径

- **32 位做法**：`hid/keyboard.inc` set1 解码 + `data32.inc` keymap，
  多键盘链表/mutex、locale/hotkey 设施。
- **64 位做法**：en_US set1 双 keymap 各 128 字节（语义跟随
  data32.inc keymap/keymap_shift 行，汇编期长度断言）；修饰键状态机
  （LShift/RShift/Ctrl/Alt set-clear，Caps 仅 make 翻转且只翻字母）；
  0xE0 前缀（扩展键 raw|0x100、ascii 0）；**0xE1 Pause 吞掉两个
  payload**（否则 E1 1D 会污染 CTRL，负向夹具
  pause-e1-guard-disarmed）；break 0x80 保留 raw、ascii 0；空 OBF
  的 phantom 交付忽略（masked RTE 残留边沿无害化）。缓冲
  **120 × 16B**（ascii + raw 双存），KBD_BUF 数据区偏移 **168**
  （汇编期断言）；满则丢弃计数，绝不覆盖。**计数口径**：
  input_test_kbd_count 为「消费字节数」——含 E1 吞码、E0 前缀、
  修饰键与 break（信息性口径，api.inc 明示），不是「按键事件数」。
- **变更理由**：keymap 语义对齐使 32 位基线可逐行对照；吞码/前缀
  状态机保证修饰键状态不被控制序列污染；双存缓冲让桌面壳既能拿
  ascii 也能拿原始码；口径明示防止把字节数误读成事件数。
- **证据文件**：`kolibrios64/kernel/input/keyboard.inc`、`api.inc`、
  `data.inc`（偏移断言）、`tests/stage2-input/check.py`；
  `kolibrios/kernel/trunk/hid/keyboard.inc`、`data32.inc`
  （32 位对照）。

### 8.6 鼠标包状态机：sync 强制 + 溢出整包丢弃

- **32 位做法**：ps2mouse4d 支持 3/4 字节包（滚轮），mousedrv.inc
  做光标 save/restore 与加速度。
- **64 位做法**：3 字节包状态机，一次交付最多消费一字节；byte1
  **bit3 sync 强制**（缺失即坏包：丢弃、计数、状态机复位）；
  **bit6/7 溢出标志任一置位 → 整包丢弃**（移动计数器饱和，delta
  不可信，负向夹具 mouse-overflow-check-removed）；bit4/5 符号扩展
  （delta = byte - 256）；按键位 OR 累积；坐标屏幕空间 x += dx、
  **y -= dy**（PS/2 Y 向上为正），clamp 到冻结 1024x768 几何；
  完整有效包才进计数。此处不绘制——光标绘制属桌面壳里程碑。
- **变更理由**：sync/溢出裁决使坏包不可能污染坐标与计数；符号
  扩展与 Y 轴翻转是 PS/2 协议语义，显式注释防「修反」。
- **证据文件**：`kolibrios64/kernel/input/mouse.inc`、`api.inc`
  （SYNC/SIGN/OVERFLOW/clamp 常量）、`tests/stage2-input/check.py`
  （packet-bit3-check-removed 等夹具）；
  `kolibrios/drivers/mouse/ps2mouse4d/`、`kernel/trunk/hid/mousedrv.inc`
  （32 位对照）。

### 8.7 timer mask 补证：IRQ-v1 遗留缺口收口，ticks 10→11

- **遗留背景**：IRQ-v1 末腿 mask 窗口只证明「屏蔽期间无 tick」，
  无法区分「mask 生效」与「到期恰好没来」（§6.6/§7.9 记录的运行时
  证据缺口）。
- **64 位做法**：input 自检 leg5 **masked-oneshot**：masked LVT 下
  arm one-shot，IF=1 窗口内若到 tick 即失败；unmask + re-arm 恰交付
  1 tick。**ticks 终值 10→11 是确定性推导而非观测**：IRQ-v1 退出值
  10 + 补证腿恰 1；两种 QEMU masked-expiry 行为下均确定——(a) 到期
  丢弃 → re-arm 交付 1 tick；(b) 到期锁存 IRR → unmask 交付 phantom
  为 tick 11，mode-0 等待数条指令内退出并 mask LVT，远早于 re-arm
  的 10 ms 倒计时可能交付第 12 个。one-shot 每次 arm 至多 fires 一次，
  不依赖任何时序窗口。**变量分离**同 leg2 键盘 masked 腿：以 drain
  计数 ≥ 2（make+break 均被抽出）作到达证据，证明 kbd_count=0 是
  mask 生效而非按键缺席。**四处同步冻结**：input/api.inc
  （INPUT_IRQ_TICKS_FINAL = BASE + 1）、contracts.inc
  （K64_INPUT_TICKS_FINAL = 11 含推导注释）、run-qemu-debug.py
  （EXPECTED_COUNTERS ticks=11）、check-gui-judge.py（期望 11 +
  ticks 漂移负向夹具）；负向夹具 timer-final-drift（BASE+2 必须
  汇编失败）。
- **变更理由**：把「mask 生效」从缺席证据升级为到达证据 + 确定性
  计数推导，缺口在两种模拟行为下都闭合，不靠运气。
- **证据文件**：`kolibrios64/kernel/input/selftest.inc`（leg5 论证
  注释）、`api.inc`、`kernel/core/contracts.inc`、
  `tools/run-qemu-debug.py`、`tests/stage2-fb/check-gui-judge.py`、
  `tests/stage2-input/check.py`（timer-final-drift）。

### 8.8 宿主注入编排：gdbstub 握手 + HMP 注入

- **32 位做法**：无对应机制（runtests.py 不驱动 guest 输入）。
- **64 位做法**：guest 发布 `input_test_stage`（0..6），host 在
  K64-IRQ-OK 之后经 gdbstub 轮询（不干扰 OVMF 与早期内核阶段），
  按 stage 经 QEMU monitor 注入：sendkey b（masked 腿）→ sendkey a
  （live 腿）→ mouse_move 5 3 → mouse_button 1（press）；**release
  仅在 mouse_count ≥ 2 后发送**，QEMU 不可能把 press+release 合并成
  一包。超时 = 腿失败 panic，绝不静默通过。inject 识别 monitor
  Error/unknown 回复记 FAILED 并在后续轮次重试，不记假 sent；
  gdb_read_mem **每条退出路径都发 detach（finally）**——E 错误回复
  后裸关 socket 会把 VM 永久挂起（input 早期 stage 的 VA 可能尚未
  映射，此路径真实存在）。QEMU 11.1.3 `-display none` 下 PS/2 鼠标
  实测在（mouse_move/mouse_button 有效）。input 计数失配时杀 QEMU
  前经 gdbstub 读 7 个取证符号（原始包/坐标/状态机）留诊断。
- **变更理由**：握手把「宿主注入」与「guest 消费」变成双向可断言
  协议；press/release 分离与 Error 重试消除 QEMU 合并/拒收两类
  假失败；detach 修复的是编排自身挂起 VM 的真实缺陷。
- **证据文件**：`kolibrios64/tools/run-qemu-debug.py`
  （INPUT_STAGE_INJECT / inject / gdb_read_mem）、
  `kernel/input/selftest.inc`（握手注释）、`api.inc`（stage 常量）。

### 8.9 集成与验证证据（实测，全部 0 失败）

- **foundation 顺序**：core_selftest 之后插入 input 阶段（IRQ 与 GUI
  之间）：input_init → vmm_boot_protect（input 数据区 RW/NX）→
  input_selftest → `K64-INPUT-OK`。leg7 表页核算 **3/3/3 不变**：
  IOAPIC 映射在核算基线之后，仅新增 PT 页（与 GUI 同一手法，§7.8）。
- **宿主静态门禁**：check-boot-contract FAILURES 0；其检查器自测
  62/62 夹具 + 2/2 清理检查 + 57/57 寄存器模型查询；stage2-cpu 524、
  stage2-mm 1688、**stage2-irq 317**（12 负向夹具：新增
  dispatch-kbd-branch-removed / dispatch-input-eoi-removed /
  keyboard-vector-drift，原 dispatch-eoi-removed 以 jne .done 上下文
  钉住受守卫的 timer 写点）、stage2-fb 449、**stage2-input 402**
  （13 负向夹具全部被抓）、**check-gui-judge 35**（新增 INPUT 标记
  3 负向 + 5 计数器漂移负向 + 结构钉）。
- **QEMU TCG 冒烟**（唯一真实执行环境，禁 Rosetta 口径延续 §5.4）：
  128/256 MiB 多轮；**9 串口标记**按序各恰一次（K64-INPUT-OK 位于
  IRQ 与 GUI 之间）；passed=0x5FF；**10 计数器**经 gdbstub 读取全为
  冻结值：mm_mask=0、hook_hits=3、core_mask=0、irq_mask=0、
  **ticks=0xb**、input mask=0、**kbd=2、mouse=3、stage=6**、
  video_selftest_mask=0；GUI 28 探针全绿。
- **-d int 向量计数口径**：v21=2 / v2c=9 / v20=36，五轮运行
  （128/256 MiB）跨运行一致。**口径注释**：irq_test_ticks 为
  per-leg 计数（每腿复位），36 为全程总交付（IRQ-v1 各腿 + input
  补证腿），两种口径不矛盾。
- **panic profile 双证据**：BIN 变异（直接改产物字节）与源码变异
  （改 ps2.inc 重建）均触发 K64-CPU-PANIC，冒烟 judge 均 FAIL——
  证明失败路径与判定器两侧都有效。
- **独立验证与复验**：独立验证 8/8、复验 6/6（复验产物：4 负向夹具
  + 128/256 MiB 冒烟各一轮，全 PASS/全被抓）。
- **收口审查**：1 必改（bit5 来源过滤，§8.4）+ 5 建议，全部修复。
  （「必改」定性后有勘误：bit5 过滤实为防御性硬化，见 §8.4
  勘误注。）
- **证据文件**：`kolibrios64/kernel/core/foundation.inc`、
  `contracts.inc`、`kernel/input/`、`tests/stage2-input/`、
  `tests/stage2-irq/`、`tests/stage2-fb/check-gui-judge.py`、
  `tools/run-qemu-debug.py`、`tools/check-boot-contract.py`、
  `tools/test-boot-contract-checker.py`；实测数字来自本轮 build/
  产物（qa95 门禁与冒烟日志、irq2-t94-128/256、irq2-smoke-*、
  qa90 panic 双证据等，不入库）。

### 8.10 已知遗留与推迟（如实记录，不粉饰）

- judge 的 -d int 向量计数断言（v21/v2c/v20）**推迟到桌面壳**里程碑
  与双流常驻一并落地；本轮仅以跨运行一致性记录（§8.9）。
  （已随桌面壳落地：v21=6 / v2c=18 进 judge 硬判定，见 §9.6。）
- 右 Ctrl/Alt（E0+break）**不跟踪**：已文档化的简化（E0 扩展键直接
  入缓冲不进修饰键状态机），桌面壳按需扩展。
- `draw.inc` 文件尾换行仍缺（GUI-G1 遗留卫生项，§7.9）。（已随
  桌面壳改动修复，见 §9.7。）
- `build/ps2.inc.panic-backup` 为实现者遗留备份（gitignored，
  非交付物）。

---

## 9. 桌面壳：最小交互桌面（提交 `2bd897b`）

> 状态：已通过独立验证（期间发现并修复 D1/D2/GUI 帧证据丢失三个
> 真实缺陷，见 §9.6）与收口审查（**无阻断、无必改**；建议 S1 尾
> 换行 / S3 GPL 头 / I3 不变量注释已落实，修复前后 KERNEL64.BIN
> sha256 相同，证明语义零改动），即将提交。提交范围：
> kernel/desktop 新模块（七文件）、video_readback_rect 读回原语、
> core 集成（contracts.inc / foundation.inc / kernel64.asm include
> 顺序）、tools/run-qemu-debug.py 三帧取证 + gdb 写握手 + 向量
> 断言、tests/stage2-desktop 新门禁及 stage2-fb / stage2-irq 扩展、
> 本文档。

### 9.1 32 位基线对照：窗口系统 → 内核态最小桌面

- **32 位做法**：完整窗口系统——`gui/window.inc` 窗口链表/焦点/
  遮挡与按窗口选光标；事件掩码常量 EVENT_KEY=0x02 /
  EVENT_BUTTON=0x04 / EVENT_MOUSE=0x20（`const.inc`），
  `gui/event.inc` 事件队列，get_event 的键/按钮事件只投递
  WIN_STACK 栈顶窗口（栈位置必须等于 thread_count，hotkey 缓冲
  例外）；`hid/mousedrv.inc` 光标 save/restore：draw_mouse_under
  按 X_UNDER/Y_UNDER 恢复旧图、save_draw_mouse 保存背景并按光标
  下窗口选光标，__sys_draw_pointer 的 .redrawmouse 在 pushfd/cli
  下执行 restore→save→draw。
- **64 位做法**：首版为**内核态最小桌面**，无用户态进程/窗口
  管理器。保留语义——光标 save/restore（§9.3）与键鼠事件消费
  模型（handler 只写缓冲/计数，主循环消费重绘，§9.4）；丢弃
  实现——窗口链表/焦点/遮挡、按窗口选光标、用户态事件投递
  （均为后续里程碑，§9.8）。
- **变更理由**：单核无调度首阶段窗口系统没有宿主；保留光标
  save/restore 与事件消费语义使 32 位基线可直接对照，丢弃窗口
  设施避免引入无法验证的复杂度。
- **证据文件**：`kolibrios/kernel/trunk/const.inc`（EVENT_* 掩码）、
  `gui/event.inc`（.Keys/.Buttons top-window 判定）、`gui/window.inc`、
  `hid/mousedrv.inc`（draw_mouse_under/save_draw_mouse/
  __sys_draw_pointer）；`kolibrios64/kernel/desktop/api.inc`
  （契约头注释）。

### 9.2 桌面帧与键盘回显（DESKTOP-v1 冻结契约）

- **32 位做法**：桌面背景/标题栏由用户态程序绘制，无内核冻结帧
  契约。
- **64 位做法**：kernel/desktop 七文件（api.inc / cursor.inc /
  data.inc / desktop.asm / desktop.inc / echo.inc / selftest.inc）。
  帧契约冻结：背景 0x1A2B3C 全屏、标题栏 0x2C3E50
  (0,0,1024,32)、"K64 Desktop v0.1" (8,8) 白色 16 字符（字节长度
  断言）。回显区 (16,64) 126 列 × 44 行，**精确铺满剩余屏幕**
  （16+126*8=1024、64+44*16=768 汇编期断言）：可打印 0x20..0x7E
  绘制并计数（keys），Enter 换行，Backspace 以背景色擦除字符格
  （col>0 守卫）；满行 wrap，**屏满停止并计 drops，不滚动**；
  **row≥44 ⟹ col==0 不变量**以注释钉住（wrap 与 Enter 均置
  col=0，屏满 drop 不进 col，未来滚动支持必须保持）。回显经
  私有 desktop_kbd_consumed 索引消费 input_kbd_buf，**input 模块
  零改动**；selftest 先快照 input 退出 fill level，input 自测的
  'a' 永不被重回显。契约沿用三副本模式：DESKTOP_* 私有副本、
  K64_DESKTOP_* 共享副本（contracts.inc 汇编期比对）、
  stage2-desktop/check.py 独立副本。
- **变更理由**：精确铺满断言使「文本区几何漂移」成为构建失败；
  私有消费索引使桌面与 input 解耦（IRQ-v2 冻结字节不动）；
  屏满停止而非滚动是首版冻结策略，使回显状态机及其不变量
  可静态断言。
- **证据文件**：`kolibrios64/kernel/desktop/api.inc`、`echo.inc`
  （不变量注释）、`kernel/core/contracts.inc`（DESKTOP-v1 段）、
  `tests/stage2-desktop/check.py`。

### 9.3 光标 save/restore 与 video_readback_rect（含 D2 缺陷修复）

- **32 位做法**：mousedrv.inc save/restore（§9.1），背景读回由
  显示驱动完成，无统一读回原语契约。
- **64 位做法**：12×18 光标图块中的箭头与尾柄共用一条经过热点的 45° 轴线。每像素一字节
  （0 透明/1 黑/2 白）共 216 字节，像素和 SHA-256
  （4c660cc2…dd780b8）由 stage2-desktop 门禁校验。移动协议
  冻结：**先 restore 旧位**（video_blit_rect 写回 save 缓冲）→
  save 新位背景（video_readback_rect）→ composite（透明保留
  背景）→ blit draw 缓冲；hotspot clamp 1012/750 保 sprite 全在
  屏内；位置不变不重绘。`video_readback_rect` 是**内核唯一
  sanctioned FB 读路径**，与 video_blit_rect 精确镜像：源行按 FB
  stride 推进（右缘裁剪补偿）、目的按原始 w 紧密打包、raw BGRX
  无颜色转换；null dst EINVAL、未 ready ENOTREADY、全裁剪
  silent no-op。**仅运行时 cursor save 使用读回；video_selftest
  保持 draw-only**（§7.6 能力边界不变）。
- **D2 缺陷（独立验证发现，已修复）**：readback src/dst 角色静态
  钉缺口——xchg rsi/rdi 变异曾被 fb/desktop 两门禁**双漏检**
  （qa97 回放：fb 469 项、desktop 378 项均 PASS）。修复补 5 条
  静态钉（rdi 取自目的缓冲、rsi 取自 fb_va、copy 前先建立
  rdi=buffer 再 rsi=FB+stride、永不 xchg、rsi 先按 stride 推进
  再 rdi 按打包 w 推进）+ readback-src-dst-swap 负向夹具；
  qa103 回放同一变异 fb 门禁 2 项 FAIL，抓住。
- **变更理由**：save/restore 语义与 32 位基线对齐；读回与 blit
  镜像使「读/写方向」成为可字节级断言的性质；D2 证明「模型
  自洽」不等于「方向正确」，角色钉必须两侧独立钉死。
- **证据文件**：`kolibrios64/kernel/desktop/cursor.inc`（sprite +
  sha256 注释）、`kernel/video/draw.inc`（video_readback_rect）、
  `tests/stage2-fb/check.py`（5 静态钉 + 夹具）、
  `tests/stage2-desktop/check.py`（SPRITE_SHA256）；
  `kolibrios/kernel/trunk/hid/mousedrv.inc`（32 位对照）；
  D2 双漏检与抓住回放日志在 build/qa97、build/qa103 产物
  （不入库）。

### 9.4 常驻事件循环：第二合法 STI 拥有者

- **32 位做法**：内核初始化后 sti 常开（§6.6），osloop 按事件
  重绘光标/窗口，无 STI 所有权纪律。
- **64 位做法**：`desktop_run` 常驻循环——cli → **先 mask LVT
  timer 再 STI**（irq_test_ticks 永冻结 11，循环只被键鼠唤醒）→
  两 RTE 置 live → `sti / hlt / cli / desktop_pump` 无限循环，
  永不返回（host 取证后关 QEMU）。这是**全内核第二合法 STI
  拥有者**（第一是 irq_sti_wait 自测窗口），desktop 模块恰含一条
  STI；STI 中断影子覆盖 hlt，**无丢失唤醒**。重绘全在主循环
  IF=0（desktop_pump = echo_pump + cursor_sync），IRQ handler
  只写缓冲/计数。自测等待走 desktop_wait_count：每轮**先 pump
  再 irq_sti_wait**（host 观察的计数在等待内推进），64 轮有界
  超时 EIO；模块无私有 STI。stage2-irq 源码扫描更新为两拥有者
  白名单（kernel/desktop/desktop.inc + kernel/irq/selftest.inc），
  任何第三条 STI 即门禁失败。
- **变更理由**：常驻循环是桌面的正常终态，但 STI 所有权必须
  保持冻结可枚举；mask 先于 STI 使「ticks=11」是确定性推导
  而非时序运气；pump 先于 wait 消除「计数到了但没人重绘」的
  握手死锁。
- **证据文件**：`kolibrios64/kernel/desktop/desktop.inc`、`api.inc`
  （STI 所有权注释）、`kernel/core/contracts.inc`、
  `tests/stage2-irq/check.py`（kernel_sti_sites 两拥有者断言）、
  `tests/stage2-desktop/check.py`（desktop-sti-leak /
  timer-unmask-drift 夹具）。

### 9.5 foundation 集成与 GUI 帧取证窗口

- **32 位做法**：无对应分阶段 bring-up 与取证窗口。
- **64 位做法**：GUI-OK 之后、桌面重绘之前插入 **GUI 帧取证
  窗口**：foundation 置 desktop_gui_frame_stage=READY(1)，pause
  有界自旋（64 轮 × 0x2000000，IF=0，**无新 sti**）等 host
  screendump screen-gui.ppm 后经 gdbstub 写 RELEASE(2)，guest 置
  DONE(3) 才放行 desktop_init 重绘；**超时 EIO 走标准致命路径，
  绝不挂起**（skip 路径不进窗口，slot 保持 0）。随后
  desktop_init（FB ready + 1024x768 几何门，ENOTSUP → 非致命
  `K64-DESKTOP-SKIP`）→ vmm_boot_protect（desktop 数据区 RW/NX）
  → desktop_selftest（六腿：BG/TITLE/CURSOR/ECHO/MOUSE/FINAL，
  失败位 bit0..5）→ `K64-DESKTOP-OK` → `K64-FOUNDATION-OK`
  （**仍为终止判定标记，先于常驻循环打印**）→ desktop_run
  （desktop_state=0 → cpu_halt_forever）。GUI SKIP 级联
  DESKTOP-SKIP，非致命。leg7 表页核算 **3/3/3 不变**：desktop
  不映射自有 MMIO（复用 FB/LAPIC/IOAPIC 窗口），sprite 与
  save/draw 缓冲在数据区。
- **确定性计数推导**（汇编期断言，非观测）：cursor
  (512,384) → input 注入 (5,-3) → (517,387) → desktop 注入
  (40,24) → (557,411)；kbd=6（input 退出 2 + h/i make+break 4）、
  mouse=6（3 + move/press/release 3）、keys=2（仅可打印 h/i）、
  ticks=11（常驻循环 mask timer）。**四处同步冻结**：
  desktop/api.inc、core/contracts.inc、tools/run-qemu-debug.py
  （EXPECTED_COUNTERS）、tests/stage2-desktop/check.py（独立
  推导）。
- **变更理由**：GUI 图案帧会被桌面重绘覆盖，串口标记无法证明
  「图案曾经画对」（§7.6 像素真值口径），取证窗口在不引入新
  STI 的前提下恢复 GUI-G1 真机像素断言；计数推导使整条注入链
  可审计。
- **证据文件**：`kolibrios64/kernel/core/foundation.inc`（GUI 帧
  窗口与 desktop 阶段）、`kernel/desktop/selftest.inc`（六腿与
  推导注释）、`api.inc`、`kernel/core/contracts.inc`
  （K64_GUI_FRAME_*）、`tools/run-qemu-debug.py`。

### 9.6 验证体系演进：三帧取证 + 向量断言 + gdb 写握手

- **32 位做法**：无对应机制。
- **64 位做法**：
  - **三帧取证模型**：screendump 从单帧扩为三帧——
    `screen-gui.ppm`（GUI-G1 图案帧，取证窗口内捕获，**28 探针
    恢复 GUI-G1 图案真机断言**）、`screen-echo.ppm`（回显帧，
    desktop stage 3 先采帧再注入 move，光标仍在 (517,387)）、
    `screen.ppm`（终帧，光标 (557,411) 且**旧位背景已恢复**）。
    探针集：28 GUI + 15 桌面公共 + 3 回显 + 7 终帧。
  - **judge 向量断言落地**：-d int 交付计数进 judge 硬判定——
    ok 模式 v21=6（2+4）、v2c=18（9+9）；skip 模式 2/9。
    **IRQ-v2 推迟项就此闭环**（§8.10）。
  - **gdb_write_mem 'M' 包写握手**：host 经 gdbstub 向 guest 内存
    写 RELEASE，与读同套 detach 纪律（每条退出路径 finally 发
    D，VM 绝不留在 paused）。
  - **注入编排扩展**：desktop stage 1/2/3 注入 sendkey h /
    sendkey i / mouse_move 40 24；stage 4 press/release 分离
    （release 仅在 mouse_count≥5 后发送，QEMU 不可能合并包）。
- **独立验证发现并修复的三个真实缺陷（如实记录）**：
  - **D1**：run-qemu-debug.py judge 扩展为三帧后，
    check-gui-judge.py 未同步重写，运行即崩溃；修复为同步重写
    judge 门禁（现 92 项，§9.7）。
  - **D2**：readback src/dst 静态钉缺口，xchg 变异曾双漏检，
    现 5 静态钉 + 夹具抓住（§9.3）。
  - **GUI 帧证据丢失**：desktop 重绘覆盖 GUI 图案帧，GUI-G1
    真机像素断言丢失；修复为三帧握手（§9.5 取证窗口 +
    screen-gui.ppm）。
- **变更理由**：单帧取证只能证明「最后一帧对」，三帧模型使每
  阶段像素证据独立可裁决；向量断言把「跨运行一致」升级为硬
  判定；写握手复用读侧 detach 教训，不重蹈挂 VM 缺陷。
- **证据文件**：`kolibrios64/tools/run-qemu-debug.py`（三帧探针 /
  EXPECTED_VECTORS / gdb_write_mem / DESKTOP_STAGE_INJECT）、
  `tests/stage2-fb/check-gui-judge.py`（三帧正基线 + 负向样本）、
  `kernel/core/foundation.inc`。

### 9.7 集成与验证证据（实测，全部 0 失败）

- **宿主静态门禁**：check-boot-contract FAILURES 0；其检查器自测
  62/62 夹具 + 2/2 清理检查 + 57/57 寄存器模型查询；
  stage2-cpu 524、stage2-mm 1688、stage2-irq 317、**stage2-fb 493**
  （readback 5 静态钉 + 新负向夹具）、stage2-input 402、
  **stage2-desktop 386**（7 负向夹具全部被抓：desktop-sti-leak /
  timer-unmask-drift / cursor-restore-removed /
  echo-backspace-removed / sprite-data-drift /
  desktop-final-count-drift / cursor-clamp-x-removed）、
  **check-gui-judge 92**（36 正向基线/结构钉 + 56 负向样本全部
  被抓，覆盖标记/三帧像素/计数器漂移/向量漂移/skip 模式）。
- **QEMU TCG 冒烟**（唯一真实执行环境，禁 Rosetta 口径延续
  §5.4）：128/256 MiB 多轮，判定 **109 [ok]**；**10 串口标记**
  按序各恰一次（K64-DESKTOP-OK 位于 GUI 与 FOUNDATION 之间）；
  passed=0x5FF；**16 计数器**经 gdbstub 读取全为冻结值（新增
  desktop mask=0、stage=5、keys=2、cursor=(557,411)、
  gui_frame_stage=3；kbd/mouse 退出值 2/3 → 6/6）；三帧探针
  全绿；v21=6 / v2c=18。
- **GUI SKIP 场景**：8 标记 + K64-GUI-SKIP + K64-DESKTOP-SKIP，
  判定 **40 [ok]**，desktop 计数器全零、gui_frame_stage=0、
  向量 2/9，无 panic、无像素断言。
- **panic profile**：① echo 计数断言删除变异 →
  `K64-DESKTOP-SELFTEST failed legs = 0x8` → K64-CPU-PANIC
  （reason -9 EIO，"foundation: desktop bring-up failed"）；
  ② GUI 帧窗口超时（host 不写 RELEASE）→ EIO panic，**不挂起**。
- **收口审查**：无阻断、无必改；建议 S1 尾换行（draw.inc，
  §7.9/§8.10 卫生遗留就此闭环）/ S3 desktop 新文件 GPL 头 /
  I3 echo 不变量注释已落实——**修复前后 KERNEL64.BIN sha256
  相同**（3e4dee2c…740b），证明语义零改动。
- **证据文件**：`kolibrios64/tests/stage2-desktop/`、
  `tests/stage2-fb/`（check.py + check-gui-judge.py）、
  `tests/stage2-irq/`、`tools/run-qemu-debug.py`、
  `tools/check-boot-contract.py`、`tools/test-boot-contract-checker.py`；
  实测数字来自本轮 build/ 产物（t102-* / t104-* 门禁、qa103
  门禁与 ok128/ok256、desktop-t102-skip / timeout2、qa97 变异
  回放等，不入库）。

### 9.8 已知遗留与后续（如实记录，不粉饰）

- **S2 cursor_sync 返回值防御硬化**：desktop_cursor_sync 未检查
  restore blit / place 的返回值——当前冻结几何与 ready 门下该
  失败路径不可达，记录为防御性硬化建议，独立后续任务。
- **S4 五门禁 assembler 发现口径统一**：既有五门禁 3:2 分裂——
  cpu/irq/input 用 `--fasm2-dir` 参数（+ 同级目录回退），mm/fb
  用 `FASM2_DIR` 环境变量；新 desktop 门禁沿用参数风格。统一
  为独立后续任务。
- 右 Ctrl/Alt 不跟踪：§8.10 已文档化简化延续。
- 用户态窗口系统（窗口链表/焦点/遮挡）与进程调度：路线图
  后续阶段，范围待该里程碑启动时冻结。
- 桌面壳提交哈希待产生后补入锚点表（本次不写未产生的哈希）。

---

## 10. FS-v1：VFS + 块设备 + 文件 syscall（提交 `424fed2`）

> 状态：已通过独立验证（6/6，任务 134）与审查修复复验（8/8 +
> 全量终值 6/6，任务 139，含 214 项独立交叉复核）；收口审查
> W1–W4 / S1–S4 全部修复并复验（§10.8）。提交范围：kernel/blk、
> kernel/fs、kernel/fsys 三个新模块，mm 用户域落地
> （vmm_map_user_page / vmm_unmap_user_page），user/fsprobe 探针，
> core 集成（contracts.inc / foundation.inc / kernel64.asm include
> 顺序），tools/build-fat16-image.py 确定性映像构建器与
> run-qemu-debug.py --fs/--fsprobe 编排，tests/stage2-blk /
> stage2-fs / stage2-fsys 三个新门禁及 stage2-mm / stage2-cpu /
> stage2-desktop 扩展，本文档。提交哈希 `424fed2`（已补入锚点表；
> 含 APP-v1 轨一 CPU/MM 用户态前置，收口文件不可拆分裁决）。

### 10.1 背景与用户裁决：APP-v1 期间插入 FS-v1，先冻结文件契约

- **裁决经过（如实记录）**：APP-v1（首个用户程序 CHIP-8）轨一
  （CPU syscall/Ring 3 地基 + mm 用户域铺垫）进行中，用户
  插入 FS-v1 里程碑：**先做 VFS + 块设备，再回 APP 集成**——避免
  程序加载路径按「ROM 嵌入内核映像」定型后返工；APP-v1 集成
  （kernel/app）挂起，直至 FS 契约冻结。裁决来源为项目决策记录
  （任务历史），仓库内对应事实：user/chip8 的 ROM 仍为嵌入数据
  （api.inc 冻结 sha256 摘要断言），tests/stage2-app 为轨一门禁，
  kernel/app 目录尚未建立。
- **结果**：FS-v1 三里程碑（M1 块设备 / M2 FAT16 / M3 文件
  syscall）收口后契约冻结（§10.7），APP-v1 集成解冻（§10.10）。
- **证据文件**：`kolibrios64/user/chip8/api.inc`（嵌入 ROM 冻结
  摘要）、`tests/stage2-app/`（轨一门禁）；裁决本身无仓库内
  文本，按项目决策记录口径标注。

### 10.2 32 位基线澄清：virt_disk.asm 并非 virtio

- **32 位做法（基线澄清）**：`drivers/disk/virt_disk.asm` 名字
  带 "virt" 但**不是 virtio 驱动**——它是文件映像回环盘：把扇区
  偏移换算成文件偏移后 `invoke FS_Service`（fn70 文件服务，
  子功能 0 读文件 / 3 写文件），无任何 virtqueue/PCI 逻辑。
  真正的参照是两处：`kernel/trunk/blkdev/rd.inc`（ramdisk 后端
  函数表契约：querymedia/read/write/adjust_cache_size 等槽位，
  即「后端接缝」的组织方式）与 `kernel/trunk/fs/fat.inc`
  （FAT 簇链/目录/路径算法）。fn70 是**路径式无状态**接口：
  每次调用携带完整路径 + 偏移，内核不持有句柄。
- **64 位做法**：取**句柄式 syscall 4..9**（OPEN/READ/CLOSE/
  SEEK/STAT/READDIR）：OPEN 返回 fd（0..7 静态表），后续操作按
  fd 引用，路径解析只发生在 OPEN/STAT。块层后端接缝对齐 rd.inc
  的函数表思路但收敛为单指针 `blk_backend`（blk_read 叶子分发，
  §10.4）。
- **变更理由**：口径是**功能契约层对齐**——保留文件服务的功能
  语义（读/定位/目录/属性），不是 32 位二进制兼容（后者需兼容
  模式与 syscall 翻译，独立立项，§5 口径延续）。路径式每次调用
  重复全量路径解析且 32 位实现依赖 APPDATA slot 等地址位技巧；
  句柄式把解析收敛到 OPEN，fd 表成为可静态断言的有界状态。
- **证据文件**：`kolibrios/drivers/disk/virt_disk.asm`（FS_Service
  转调，read file/write file 子功能）、`kernel/trunk/blkdev/rd.inc`
  （ramdisk_functions 函数表）、`kernel/trunk/fs/fat.inc`；
  `kolibrios64/kernel/fs/api.inc`（句柄式 API 头注释）、
  `kernel/blk/blk.inc`（blk_read 接缝注释）。

### 10.3 路线裁决：legacy PIO + 轮询 + 只读 FAT16

- **64 位做法（冻结路线）**：后端取 **virtio-blk-pci-transitional
  的 legacy PIO 窗口 + 轮询单 virtqueue**（只读 T_IN），文件系统
  取**只读 FAT16 8.3 短名**，用户接口取句柄式 syscall 4..9。
- **被否方案与理由（裁决记录）**：
  - **AHCI**：32 位有 `blkdev/ahci.inc` 可参照，但 command list/
    FIS/端口 bring-up 复杂度远超首版需要；
  - **modern virtio**：virtio 1.0 modern PCI 需解析 capability 链
    与 64 位队列地址，legacy PIO 窗口在 transitional 设备上免费
    可得，首版取简；
  - **可写 FS**：写路径与一致性语义无法在首版闭环验证；
  - **自定义 FS**：失去与 32 位 fat.inc 算法及标准映像工具的
    互操作性；
  - **纯 ramdisk 主线**：rd.inc 式内存盘不能满足 APP 从真实磁盘
    读文件的语义，只保留为 blk_backend 回退接缝（BootInfo
    initramfs 字段预留），不作主线。
- **轮询而非中断的理由**：irq_dispatch 冻结字节不动（§8.4 纯
  增量纪律），不新增向量（未知向量走 CPU panic 路径），IF 纪律
  与 STI 所有权枚举（§6.6/§9.4）完全不受影响；blk 模块从不
  接入任何中断。
- **v2 坑位**：virtio modern、FAT12/32、LFN、可写支持均列 v2，
  首版显式拒绝（modern-only 设备拒认、非 FAT16 簇数 EIO、
  LFN 属性项跳过、写标志 EPERM）。
- **证据文件**：`kolibrios64/kernel/blk/api.inc`（transitional
  PCI 身份与 legacy PIO 寄存器表冻结）、`kernel/blk/blk.inc`
  （revision 0 only / modern-only 拒认注释）、`kernel/fs/api.inc`
  （FAT16 簇数范围 4085..65524、LFN 掩码）、
  `kernel/fsys/api.inc`（写访问 EPERM 映射）；
  `kolibrios/kernel/trunk/blkdev/ahci.inc`（被否方案对照）。

### 10.4 M1 kernel/blk：virtio-blk legacy PIO 后端

- **32 位做法**：无 virtio 驱动（§10.2 澄清）；后端组织参照
  rd.inc 函数表。
- **64 位做法**：五文件模块（api.inc / blk.asm / blk.inc /
  data.inc / selftest.inc）。PCI 枚举走冻结 **CF8/CFC 机制**
  （bus 0、dev 0..31、function 0），身份四重匹配
  1AF4:1001 + 子系统 0x0002 + revision 0；BAR0 取 legacy PIO
  窗口（bit0=IO，掩码 0xFFFC），COMMAND 置 IO|BUS_MASTER。
  单 virtqueue（queue PFN 写入、QUEUE_NOTIFY 踢门、used ring
  轮询），vring/DMA bounce 页/请求 scratch 页全在模块数据区，
  经 BootInfo.kernel_phys_start 换算为 identity 域物理地址。
  公开接缝 **blk_read(rcx=LBA, rdx=buf, r8=扇区数)** 是叶子分发器
  （jmp blk_backend），未来 initramfs ramdisk 以同 ABI 替换。
  自检七腿（容量/BPB 签名/ROM 前缀**读回验证**/参数与范围拒绝/
  末 LBA/多 chunk 拷贝/请求计数），blk_test_reads 退出值 7。
- **变更理由**：读回验证使「设备声称完成」必须落到字节真值；
  单指针后端接缝把「换后端」收敛为一次指针替换而非接口改造；
  全静态数据区 + 有界轮询使模块无 heap、无中断、无挂死路径。
- **证据文件**：`kolibrios64/kernel/blk/blk.inc`（PCI/PIO/
  virtqueue 与 blk_read 接缝）、`api.inc`（契约冻结 + 三副本
  断言）、`selftest.inc`、`tests/stage2-blk/check.py`、
  `tests/stage2-blk/virtqueue_model.py`（三环模型 18 项自测）。

### 10.5 M2 kernel/fs：只读 FAT16 单挂载

- **32 位做法**：`fs/fat.inc` FAT 算法 + 多挂载/写路径/LFN
  （`fs/fs_lfn.inc`）设施。
- **64 位做法**：五文件模块，单静态挂载。init 解析 LBA0 BPB
  （仅 512B 扇区，FAT16 簇数范围校验，spf ≤ 32 否则 EIO），
  **整个第一 FAT 在 init 缓存（16 KiB = 4 页）**；根目录/数据扇区
  走**单扇区直映射缓存**——任何调用序列的 IO 模式确定，门禁
  mirror 可逐字节复现。簇链遍历（越界/坏簇 0xFFF7/保留值/跳数
  预算耗尽 = EIO）、固定根目录 512 项、8.3 大小写不敏感路径
  解析（0xE5 Kanji 转义折叠）、**8 槽 × 64B 静态 fd 表**、路径
  预算 128B。**零 heap**：全部状态为模块静态数据；从不 panic、
  从不 STI、无任何写路径。自检八腿（几何/IBM 全读+EOF/TETRIS/
  seek 边界/拒绝路径+readdir/BIG 跨簇/stat/扇区计数），
  fs_test_reads 退出值 24（plain）/48（big）。
- **变更理由**：只读 + 8.3 使 FAT 算法可与 32 位 fat.inc 及独立
  Python oracle（fat16_model.py）双向对照；双缓存策略把 IO
  计数变成确定性推导而非观测；零 heap 使 fs 不依赖 mm heap 的
  失败语义，错误纪律与 blk 一致（signed EAX，绝不挂死）。
- **证据文件**：`kolibrios64/kernel/fs/fs.inc`（缓存/簇链/路径
  解析）、`api.inc`（BPB 偏移表与几何冻结断言）、`selftest.inc`、
  `tests/stage2-fs/check.py`、`tests/stage2-fs/fat16_model.py`
  （独立 oracle 15 项自测）；`kolibrios/kernel/trunk/fs/fat.inc`
  （32 位算法对照）。

### 10.6 M3 kernel/fsys + mm 用户域 + user/fsprobe

- **32 位做法**：fn70 经中断门进入，路径指针直接在内核解引用；
  无用户域页表契约（§10.2）。
- **64 位做法**：
  - **kernel/fsys 适配层**（四文件）：syscall handler 从 184B
    trap frame 取参（RDI@72/RSI@80/RDX@104/RAX@120，偏移汇编期
    互断言），把 fs 的 **EAX 状态/RDX 结果约定适配为 RAX 单寄存器
    返回**；错误经 13 项 fsys_errmap 映射到 K64 五码集（§10.7）。
    载荷一律经 **4 KiB bounce 页**中转（≤4 KiB chunk 拷贝）；
    **用户指针全区间校验**：copy_path 逐字节 mm_vmm_resolve
    （要求 4 KiB 叶 + 有效 US，越界字符串在第一个未映射字节即
    EFAULT，绝不进入 fs）；copy_to_user 逐 chunk 同规则解析。
    数据区三页：状态/bounce/syscall 栈。
  - **mm 用户域落地**：VA 域冻结 **[0x100400000, 0x100800000)**
    （PML4 slot 0 / PDPT[4]，复用 identity PDPT 空槽，不分裂任何
    identity 2 MiB 叶）；code 16 KiB US+RX、data 2 MiB US+RW+NX、
    栈顶 16 KiB；**+3 表预算**（1 PD + 2 PT；原 +4 草案重复计
    identity PDPT，裁决修正并冻结）；vmm_map_user_page 首映射
    置 PML4[0] US（anchor 0，单向），identity PDPT/PD 保持
    supervisor，低 4 GiB identity 有效权限不变。
  - **user/fsprobe**：首个经 FS syscall 的 Ring 3 探针，9 叶页
    足迹（4 code + 1 data + 4 stack），**11 腿**（open/read/EOF/
    seek 三 whence + W1 大偏移/close/stat/readdir/ENOENT/EFAULT/
    EINVAL/ENOTSUP），probe_mask=0x7FF，8 个证据 qword；全程
    IF=0，GDT 方案 A 选择子（CS 0x33/SS 0x2B）；每条退出路径
    执行用户域 teardown（§10.7 W3）。
- **变更理由**：bounce + 全区间解析使「用户指针」成为逐页可裁决
  的安全契约而非信任假设；EAX/RDX→RAX 适配把内核内部 ABI 与
  用户 ABI 显式解耦；teardown 使探针不留足迹，为 APP-v1 退出
  路径提供地基。
- **证据文件**：`kolibrios64/kernel/fsys/fsys.inc`（handler/
  bounce/copy_path/copy_to_user）、`api.inc`（域镜像互断言）、
  `kernel/mm/api.inc`（用户域裁决注 + map/unmap 契约）、
  `kernel/mm/vmm.inc`、`user/fsprobe/fsprobe.asm`、`api.inc`、
  `tests/stage2-fsys/check.py`、`tests/stage2-mm/check.py`。

### 10.7 契约冻结清单（FS-v1 冻结面）

- **SYS_CALL_MAX=16 两处同步**：cpu/api.inc CPU_SYS_CALL_MAX ↔
  contracts.inc K64_APP_SYS_CALL_MAX 互断言；0..3 保持 APP-v1
  冻结集，4..9 归 FS；fsys/api.inc 断言 READDIR(9) < MAX。
- **错误映射表（不照搬 32 位码值）**：fs 的 FS_E* 经 fsys_errmap
  13 项映射到 K64 五码集（EINVAL/ENOENT/ENOTSUP/EIO/EFAULT）：
  EPERM→ENOTSUP（只读 v1）、ENOMEM/ENOTREADY/EBUSY→EIO、
  EEXIST/EALREADY/EOVERFLOW→EINVAL、EFAULT→EFAULT，其余→EIO；
  contracts.inc 与门禁独立副本三方一致。
- **S2 POSIX 部分读口径（审查裁决冻结）**：READ/READDIR 只计
  已交付字节（copy_to_user 成功后才推进总数）；N>0 后遇 EIO/
  EFAULT 返回 N 而非 -errno；首字节交付前失败才返回负 errno；
  EOF 返回计数（新 EOF 为 0）。
- **W1/S1 全宽返回（审查裁决冻结）**：READ/READDIR/SEEK 成功
  结果以 **RAX 全 64 位**返回（≥2 GiB 偏移原样返回，探针以
  SEEK_SET 0x100000000 腿实证）；movsxd 符号扩展只服务负 errno
  路径，成功结果绝不经过它。
- **W3 用户域 teardown 契约（APP-v1 退出路径地基）**：
  vmm_unmap_user_page 只服务冻结域，清叶 + invlpg 后自底向上
  回收全零 PT/PD（mm_pmm_drop_table，table_drops 由调用方计）；
  identity PDPT/PML4 永不回收，anchor 0 US 单向保持；域外 EPERM/
  未对齐 EINVAL/无叶 ENOENT（幂等容忍）/大叶 ENOTSUP；成功 rdx
  返回释放物理地址（帧仍归调用方，经 pmm_free_page 释放）。
  完整 map+unmap 周期后 allocs-drops 回到基线、恰释放 +3 表。
  fsys_probe 每条退出路径执行 teardown，证据页先快照进 bounce
  页再拆域（QEMU judge 字节证据不丢）。
- **GDT 方案 A 沿用**：用户数据 0x28/代码 0x30（加载值 0x2B/
  0x33），TSS 保持 0x18——APP-v1 轨一裁决经 FS-v1 M3 落地冻结，
  未重排 GDT。
- **证据文件**：`kolibrios64/kernel/core/contracts.inc`（FS-v1
  M3 段 + task 138 冻结修订尾 append）、`kernel/cpu/api.inc`、
  `kernel/fsys/api.inc`、`fsys.inc`（errmap）、`kernel/mm/api.inc`、
  `user/fsprobe/api.inc`、`tests/stage2-fsys/check.py`。

### 10.8 缺陷与修复史（三层验证价值的实证）

- **实现期真缺陷三例（如实记录）**：
  - **PCI 写端口覆写 edx**：blk_pci_cfg_write 以 `mov dx, port`
    装端口号，dx 是 edx 低半——待写值被端口号覆写，IO 使能写
    失效。修复：值先 push rdx 暂存、pop rax 后写出（注释钉住
    「值必须活过端口装载」）。
  - **fs_read rbp 双重推进**：.cbyte 逐字节循环内已 inc rbp，
    循环外又 add rbp, r9，每扇区光标走 2×chunk。单扇区文件
    （IBM/TETRIS 单 chunk）不暴露故 **plain 映像全绿**；跨簇
    BIG.BIN 8229B 奇数块留零且越界写坏相邻数据区，由 **QEMU
    big 映像腿捕获**（fs_test_mask=0xA0）。修复删除循环外 add；
    门禁补 read.cursor_single_advance 静态钉（read 区禁
    4C 01 CD）。Python mirror 按切片语义建模，无法复现此类
    寄存器双重推进——QEMU 是唯一权威执行（§5.4 口径再证）。
  - **copy_path 二次叠加页偏移**：resolve 记录 rec+48 已含页内
    偏移，实现又叠加一次 cursor 偏移，读到页内 2×offset 处。
    **宿主门禁曾编码同一错误序列**（期望与实现锁步同错，静态
    全绿），由 QEMU 真机暴露（task-133 catch，与 FONT-FIX
    §7.10 锁步教训同型）。修复后门禁改负向断言
    path.no_double_page_offset（禁 4C 89 E0 25 FF 0F 00 00）。
- **收口审查 W1–W4 / S1–S4 全部修复并复验（任务 138/139）**：
  - **W1/S1**：SEEK/READ/READDIR 32 位截断 → 全宽 RAX 返回
    （§10.7），字节钉 48 89 D0 / 4C 89 E0 + seek-truncation
    负向夹具 + 探针大偏移腿真机通过。
  - **W2**：fs_init 缺 clusters↔spf 覆盖守卫，坏 BPB 可致 FAT
    缓存越界 → 补 `clusters+2 <= spf*256` 守卫（违反 EIO 且
    fs_ready 保持 0），模型/mirror 同步同式 +
    spf_clusters_mismatch 夹具（BPB spf=16 必抓）。
  - **W3**：探针无 teardown，用户域足迹残留阻塞 APP 集成 →
    vmm_unmap_user_page 契约冻结 + 探针全退出路径 teardown
    （§10.7）；teardown-unmap/free-removed 双夹具；同址再映射
    抽查 25 项 PASS（再映射前须重新 alloc 帧，否则 EPERM——
    属正确所有权规则，首轮 FAIL 为探针自身缺帧，已修正复跑）。
  - **W4**：desktop 门禁 file_set 绊线弱化（名字过滤式使陌生
    文件静默通过）→ 改白名单式：仅目录项与 wallpaper.inc
    （DESKTOP-v2 轨）豁免，其余陌生文件必 FAIL；沙箱三态实测
    （真实形态 PASS / 注入 foreign.txt FAIL / 陌生目录豁免），
    desktop 386 判定不变。
  - **S2**：部分读口径冻结（§10.7）+ 字节钉 + 模型 EOF 腿。
  - **S3**：fsys_probe 失败路径 RSP0 恢复（3 次 cpu_set_rsp0 /
    2 处恢复分支，rsp0-restore-removed 夹具被抓）。
  - **S4**：foundation 头注释补 FS-v1 M1/M2/M3 阶段叙述。
- **证据文件**：`kolibrios64/kernel/blk/blk.inc`（写端口修复
  注释）、`kernel/fs/fs.inc`、`kernel/fsys/fsys.inc`、
  `tests/stage2-fsys/check.py`（no_double_page_offset 注释）、
  `tests/stage2-fs/check.py`、`tests/stage2-mm/check.py`、
  `tests/stage2-desktop/check.py`（W4 白名单注释）；实测回放
  来自 build/stage2-fsys-fix/、build/stage2-fs-reverify/
  （w3-remap-spot / w4-tripwire，不入库）。

### 10.9 集成与验证证据（实测，全部 0 失败）

- **foundation 顺序**：desktop 之后插入三阶段——blk_init →
  boot_protect → blk_selftest → `K64-BLK-OK`；fs_init →
  boot_protect → fs_selftest → `K64-FS-OK`；fsys_init →
  boot_protect → fsys_probe（Ring 3 腿，含 teardown）→
  `K64-FSPROBE-OK`；三者均**强制、无 skip**（区别于 GUI/
  desktop 的 ENOTSUP 可跳过）。include 序 desktop → blk → fs →
  fsys → core 收口。leg7 早期表页核算 **3/3/3 不变**（用户域
  +3 预算在核算基线之后，自计账）。
- **宿主静态门禁终值**（独立重跑，15 个 rc=0）：**stage2-fsys
  528（19 负向夹具全执行全被抓）**、**stage2-fs 530**、
  **stage2-mm 2188（25 夹具）**、stage2-cpu 689、**stage2-blk
  481**、stage2-irq 317、stage2-input 402、stage2-fb 508、
  stage2-desktop 386、check-gui-judge 96、boot-contract
  FAILURES 0、check-wallpaper 12 PASS；模型自测 virtqueue 18 /
  fat16 15。
- **映像确定性**：tools/build-fat16-image.py 两遍逐字节一致——
  plain（8 MiB，512B 扇区/spc 2/reserved 1/双 FAT/spf 32/根 512
  项/总扇区 16384，/ROMS/ 两 ROM + /PROGRAMS 空目录）sha256
  `e9e83dad…bc42b`；big（manifest 追加 BIG.BIN 8229B，冻结公式
  ((i*7+3)&0xFF)，sha `f799e250…`）sha256 `a8102805…00543`；
  与实现者 build/fs-v1/disk.img、disk-big.img 逐字节相同。
- **QEMU TCG 端到端矩阵**（唯一真实执行环境，§5.4 口径延续）：
  **128/256 MiB × plain/big 四组合全 PASS**（独立验证端口
  12631..12634、复验 12641..12644，均用验证侧自建新映像）。
  每组合：**13 串口标记**按序各恰一次（BOOT/CPU/PMM/VMM/HEAP/
  IRQ/INPUT/GUI/DESKTOP/BLK/FS/FSPROBE/FOUNDATION）；
  blk_test_reads=34(plain)/58(big)、fs_test_reads=24/48、mask
  全 0、capacity=0x4000；**probe_mask=0x7FF**、exit_code=0、
  **table_delta=3**、8 证据 qword + stat/dirent/四 errno 全真；
  **teardown 收据**四组合全 [ok]：用户 VA（code/data/栈顶）读
  均失败、fsys_pages_held=0、fsys_pages 72B 全零、
  fsys_table_released=3、净 allocs-drops 回基线、**PDPT[4]==0**、
  anchor 0 US 保持；ROM/BIG 缓冲经 gdbstub 与源逐字节比对，
  独立侧另以自写 FAT16 解析器从 backing 映像提取比对；冻结
  判定值四组合不变（CPU 0x5FF、ticks 0xb、kbd/mouse 6/6、
  cursor (557,411)、v21=6/v2c=18、三帧 PPM 像素断言全 [ok]、
  无 triple fault）。
- **独立验证与复验**：独立验证 **6/6**（任务 134，cross-check
  142 项）；审查修复复验 **8/8 + 全量终值 6/6**（任务 139，
  cross-check **214 项**全 PASS）。两轮均纯验证零修改、不采信
  实现者日志。
- **证据文件**：`kolibrios64/kernel/core/foundation.inc`、
  `contracts.inc`、`kernel/blk|fs|fsys/`、`user/fsprobe/`、
  `tests/stage2-blk|fs|fsys/`、`tools/build-fat16-image.py`、
  `tools/run-qemu-debug.py`；实测数字来自
  build/stage2-fs-verify/REPORT.md、build/stage2-fs-reverify/
  REPORT.md 及其 gates/、images/、qemu-* 产物（不入库）。

### 10.10 已知遗留与展望（如实记录，不粉饰）

- **APP-v1 集成解冻**：FS 契约已冻结，kernel/app 从 FS 读
  chip8.bin（build-fat16-image.py --manifest 追加，映像 sha 随之
  变化属预期）；user/chip8 嵌入 ROM 改走 **/ROMS/** 文件路径；
  W3 teardown 契约即 APP 退出路径地基；READDIR 为桌面菜单
  （程序列表）预留。范围待 APP-v1 集成里程碑启动时冻结。
- **v2 坑位**：virtio modern、FAT12/32、LFN、可写 FS（§10.3）；
  blk_backend 的 initramfs ramdisk 回退接缝已预留未启用。
- **只读限制**：写标志 EPERM、modern-only 设备拒认、非 512B
  扇区/非 FAT16 几何 EIO——均为显式冻结拒绝而非静默降级。
- FS-v1 提交哈希 `424fed2`（已补入锚点表）。

---

## 11. APP-v1：首个用户程序 CHIP-8（提交 `31d342c`）

> 状态：已通过独立验证（**10/10**，任务 116）与审查修复复验
> （**六大项 6/6**，任务 142）；收口审查 W1 / S1–S5 与门禁污染、
> GdbSession 双缺陷全部修复并复验（§11.6）。提交范围：kernel/app
> 宿主装载器新模块，user/chip8 FS 化（含 roms/），core 集成
> （contracts.inc APP 段 + task 141 尾追加裁决段 / foundation leg /
> kernel64.asm include 序），fs selftest leg4 第三态，build_fasm2.sh
> chip8.bin / disk-app.img 衔接，tools/run-qemu-debug.py --app 编排
> 与 GdbSession 修复，check-boot-contract.py OUTDIR fixture 沙箱化，
> tests/stage2-app 新门禁及 stage2-fs / blk / fsys / irq 扩展，
> 本文档。提交哈希 `31d342c`（已补入锚点表）。

### 11.1 背景与用户裁决：FS 先行装载 + 用户 VA 域方案 B

- **裁决经过（如实记录）**：APP-v1 轨一（CPU syscall/Ring 3
  地基 + mm 用户域铺垫）进行中，用户插入 FS-v1（§10.1）——
  **APP 装载必须走文件系统**，避免「ROM 嵌入内核镜像」路径
  定型后返工；FS 契约冻结后 APP 集成解冻（§10.10），本章即
  该集成里程碑的收口记录。
- **用户 VA 域方案 B 裁决（独立高位域）**：用户域取
  **[0x100400000, 0x100800000)**，既非 32 位「应用装载地址零」
  布局，也不与 identity 域共享——经 FS-v1 M3 落地冻结
  （§10.6）；user/chip8 完成方案 B VA 重定位，api.inc sha
  注释即重定位后终值。
- **GDT 方案 A 裁决**：冻结草案用户选择子 0x20/0x28 与 0x18
  处 16 字节 TSS 描述符（占 0x18..0x27）重叠，56 字节 GDT 容
  不下——裁决用户段对后移至 TSS 之后：数据 0x28 / 代码 0x30，
  内核选择子不动（§11.5）。两处偏差在 contracts.inc 注释中
  如实记录（reported pending adjudication → 冻结）。
- **证据文件**：`kolibrios64/kernel/core/contracts.inc`（APP-v1
  段 GDT/VA 裁决注释）、`user/chip8/api.inc`（scheme B VA
  relocation 注释）、本文档 §10.1/§10.6/§10.10；裁决经过本身
  无仓库内文本，按项目决策记录口径标注。

### 11.2 32 位基线：MENUET01 可执行格式 + int 0x40 系统调用

- **32 位做法**：用户程序为 MENUET01 头可执行映像（'MENUET01'
  魔数 + 入口/内存布局字段），内核 taskman 装载时校验 'MENU'
  签名后按头字段建立进程；系统调用走 **int 0x40** 中断门
  （core/syscall.inc 调用面），programs/ 目录应用皆此格式
  （仓库内参照 core/test_malloc.asm：MENUET01 头 + int 0x40）。
- **64 位做法（最小形态）**：**Ring 3 + SYSCALL/SYSRET**（无
  int 门）；首个程序取**无格式头 flat binary**（chip8.bin），
  经 **/PROGRAMS/CHIP8.BIN 文件 syscall 路径**装载到冻结 VA，
  无格式解析、无重定位。
- **变更理由**：口径仍是功能契约层对齐（§5/§10.2 延续）——
  保留「程序从磁盘装载 + syscall 服务」的功能语义，不是
  MENUET01 二进制兼容；flat binary 使装载器可逐字节验证
  （尺寸门禁 + sha 冻结），格式头/重定位留待后续里程碑。
  32 位「装载地址零 + 地址位提取 slot」假设不照搬。
- **证据文件**：`kolibrios/kernel/trunk/core/taskman.inc`
  （'MENU' 头校验）、`core/syscall.inc`（int 0x40 调用面）、
  `core/test_malloc.asm`（MENUET01 + int 0x40 仓库内参照）；
  `kolibrios64/kernel/app/app.inc`（FS 装载路径）、`user/chip8/`。

### 11.3 kernel/app 宿主装载器：516 页装载与握手/退出协议

- **32 位做法**：taskman 按 MENUET01 头建立进程地址空间，
  常驻多进程（对照，不照搬）。
- **64 位做法**：五文件模块（api.inc / app.asm / app.inc /
  data.inc / selftest.inc），include 于 fsys 之后 contracts
  之前。app_launch 走**内核内部 fs API**（fs_stat/fs_open/
  fs_read/fs_close，EAX 状态/RDX 结果）读 /PROGRAMS/CHIP8.BIN，
  尺寸门禁 0 < size ≤ 16 KiB；**516 页装载**（4 code RX+US +
  512 data RW+NX+US 覆盖整个 2 MiB 域，16 KiB 栈位于 data 域
  顶部、无额外叶帧），**+3 表预算**（1 PD + 2 PT）。握手四阶段
  app_stage：IDLE → IBM_READY（首 BLIT 交付，host 截屏）→
  EXIT_REQ（host 写退出请求）→ DONE；键队空且 stage=EXIT_REQ
  时 READ_KEY **伪造一次 ESC make**（rax=27 / rdx=0x01，不
  推进 consumed/key_count），未修改的用户 key_drain 走真实
  sys_exit(0)。**每条快照后退出路径**（EXIT / Ring 3 fault /
  注册失败）全量 teardown：516 叶经 vmm_unmap_user_page
  （部分失败容忍 ENOENT）、恰释放 +3 表、帧释放、数组清零、
  app_pages_held=0、fd 泄漏清扫、桌面完整重绘 + 光标按桌面
  自身坐标重置。**fault seam**：cpu_user_fault_set_handler 把
  Ring 3 故障泊入 app_fault_vector（向量+1，0=无），EIO 裁决
  走 teardown；RSP0 纪律沿 S3 先例（每条失败路径恢复已保存
  的 foundation TSS.RSP0）。**ENOENT 非致命裁决**：plain/big
  磁盘无 CHIP8.BIN → `K64-APP-SKIP`（不 panic），13 标记口径
  不变。**fs/blk 冻结计数器快照恢复**：app 数据区 21→22 页
  （新增 app_fs_snapshot 页，launch 入口 rep movsq 快照
  fsys_bounce），避免探针/APP bounce 复用冲突；fsys 三页冻结
  不动。内核由此 856064→**860160 B**（+4096）。
- **变更理由**：hosted 语义（launch 注册 syscall 0..3、每条
  退出路径注销）使 APP 调用面非常驻，4..9 fsys 适配器常驻供
  chip8 读 ROM；快照恢复保住 M1/M2 冻结终值可判定；全退出
  路径 teardown 是 W3 契约（§10.7）的 APP 级复用。
- **证据文件**：`kolibrios64/kernel/app/api.inc|app.inc|data.inc|
  selftest.inc`、`kernel/core/contracts.inc`（task 115 段
  A1–A6 裁决注释）、`foundation.inc`（app leg / K64-APP-OK /
  K64-APP-SKIP）、`kernel/fs/selftest.inc`（leg4 第三态）；
  实测回放 build/stage2-app-int/progress.md（不入库）。

### 11.4 user/chip8 FS 化与 interactive pacing（A7/A8）

- **FS 化**：删两处内嵌 ROM 数据段，改 sys_open/sys_read/
  sys_close 包装从 **/ROMS/** 读取（IBM.CH8→RAM+0x200，Enter
  后 TETRIS1.CH8）；ROM sha256 常量保留为门禁期望。chip8.bin
  由 build_fasm2.sh 产出，尺寸/sha 常量链四处同步
  （selftest.inc / stage2-fs / stage2-app / runner）。
- **interactive pacing 冻结语义（A7/A8，W1 裁决见 §11.6）**：
  user 每轮固定 **IPS_PER_TICK=5** 条指令预算 + 按轮累加
  **TIMER_HZ=60** 进 acc、**TIMER_ACC_BASE=100** 分频（~417
  ips），不再消费 POLL r8d tick 快照；kernel interactive
  POLL：LVT timer mask → KBD/MOUSE RTE live → **单一 sti…cli
  窗口内 APP_IPOLL_CHUNK=0x40000 有界 pause 自旋** → RTE
  re-mask。A8 取代 A1 的 sti;hlt;cli（gdbstub 键注入无法唤醒
  HLT，LVT masked 下无其他唤醒源）；A1 IRQ 口径不动：
  irq_test_ticks 恒 11、13 标记冻结终值不变、模块内仍恰一个
  STI owner。IBM leg（interactive=0）保持 IF=0
  APP_POLL_CHUNK=0x2000000 pause 窗，**字节行为不变**。
- **证据文件**：`kolibrios64/user/chip8/chip8.asm`（固定预算
  循环）、`api.inc`（IPS/TIMER 常量）、`kernel/app/app.inc`
  （interactive 分支与注释）、`kernel/core/contracts.inc`
  （A7/A8 + K64_APP_IPOLL_CHUNK 双向断言）。

### 11.5 契约冻结清单（APP-v1 冻结面）

- **GDT 方案 A**：用户数据 **0x28** / 代码 **0x30**（加载值
  0x2B/0x33），TSS 保持 **0x18**，GDT **56 B**；
  **STAR=(0x20<<48)|(0x08<<32)**，SFMASK=0x300 清 IF 和 TF，
  SYSRET CS 0x33 / SS 0x2B 按 SDM 规则从 STAR 基派生
  （汇编期断言）。
- **VA 域与足迹**：[0x100400000, 0x100800000)（PML4 slot 0 /
  PDPT[4]），code 16 KiB RX+US / data 2 MiB RW+NX+US / 栈顶
  16 KiB；**516 叶 + 3 表**；vmm_map_user_page /
  vmm_unmap_user_page teardown 收据 **released=3 /
  pages_held=0**。
- **syscall 面**：0..3 = **EXIT(0) / BLIT(1) / READ_KEY(2) /
  POLL(3)**（语义以 contracts.inc APP 段为准），
  **SYS_CALL_MAX=16**；0..3 仅程序运行期注册，4..9 常驻 fsys；
  Linux 风格 ABI（RAX 号，RDI/RSI/RDX/R10/R8/R9 参数，
  RCX/R11 由 SYSCALL 本身破坏）。
- **BLIT 几何与握手**：dst (192,224)、640×320；stage 0..3；
  ESC 伪造 ascii 27 / make 0x01，ENTER make 0x1C。
- **pacing 常量**：IPS_PER_TICK=5 / TIMER_HZ=60 /
  TIMER_ACC_BASE=100；APP_IPOLL_CHUNK=0x40000 双向等值 +
  < APP_POLL_CHUNK 上界断言（尾追加零删除行）。
- **终值冻结**：chip8.bin **3255 B** sha256
  `9da19f2d0b537ac85cfb758e9615f0a111f32b96c125150b91218bb8ff630f82`；
  disk-app.img sha256
  `aec9f70167e6e18170a638bf4af3d5bf28817cf2ff37d6fec5a137cec12f3170`；
  plain/big FAT16 映像 sha **不变**（`e9e83dad…bc42b` /
  `a8102805…00543`）；内核 KERNEL64.BIN **860160 B**
  （sha `c13518b5…`）；kernel app 数据区 **22 页**（含
  app_fs_snapshot）。
- **证据文件**：`kolibrios64/kernel/core/contracts.inc`（APP
  段 + task 141 尾追加段）、`kernel/app/api.inc`、
  `user/chip8/api.inc`、`tests/stage2-app/check.py`、
  `build_fasm2.sh`。

### 11.6 缺陷与修复史（三层验证与门禁卫生的实证）

- **draw_sprite 位循环偏移丢 col（两段修复，如实记录）**：
  首段 `lea ecx,[rdi+rax]` 误用移位后 sprite 值作像素偏移 →
  改 `[rdi+r8]`（位索引）只对一半（chip8.bin 3311→3312 B）；
  运行时取证（state 页 dump V 寄存器正确 + 双侧 trace 传参
  col/row/n 正确）推翻 V[0]≡0 假设，真根因：col+bit 算在 eax
  后被 sprite 字节覆盖，偏移只剩 row*64+bit → **6 字符全部
  叠在 col=0 XOR**。正确修复：裁剪后 `mov r9d,eax` 保存
  col+bit，偏移改 `lea ecx,[rdi+r9]`（3312→3315 B）；门禁
  升级 r9 列保存**正反断言**（source.chip8_draw_bit_index，
  r9→r8 变异被抓）。临时 trace 全部移除还原。
- **收口审查 W1（interactive pacing 死路，裁决修复而非
  遗留）**：tetris interactive 循环消费冻结 irq_test_ticks
  （LVT_MASK 口径下恒 11）→ tick-delta 恒 0 → **Enter 后 0
  条指令，不可玩**。修复两侧：kernel interactive POLL 改
  A8 有界 pause 自旋（§11.4）；user 改 A7 固定预算 + 按轮
  累加分频，**不触碰冻结 IRQ 口径**（irq_test_ticks 恒 11、
  13 标记冻结终值不变），**IBM 冻结分支字节不变**；
  contracts.inc 尾追加 A7/A8 裁决段 + K64_APP_IPOLL_CHUNK
  断言（单一 hunk 零删除行，严格尾追加）。chip8.bin
  3315→**3255 B** 终值。
- **门禁污染真缺陷（门禁卫生实证）**：check-boot-contract.py
  OUTDIR fixture 伪造 fasmg host（printf x > "$out"）跑真实
  build_fasm2.sh，S3/M3 之后脚本写真实仓库 build 树——真实
  chip8.bin/fsprobe.bin 被覆写为 1 字节 'x'，S3 步骤把污染
  chip8.bin 烘进 disk-app.img（10795aec…）。实证二分定位
  真凶。修复：fixture 改跑**沙箱副本**（copy2 脚本+builder+
  api.inc+ROMs+桩源+manifest 全落 tmp，root 按 __file__
  定位），新增正断言 "OUTDIR fixture **leaves the real
  chip8.bin untouched**"（只增不弱化）。修复后 boot 门禁
  107 PASS / FAILURES:0，跑前/跑后三工件 sha 逐字节不变
  （复验专项回归）。
- **GdbSession 双缺陷（runner，非产品）**：(A) _recv_reply
  O-skip 把 b'OK' 当 console-output 吞掉 → 改 fullmatch hex
  判定（'K' 非 hex，OK 通过）；(B) QEMU TCG hbreak 停在断点
  时 'c' 立即重触发 → continue_ 加 GDB 式 **step-over
  （z1/s/Z1）**；_drain 改 select 有界窗口。前段
  「deferred reply/nudge」误判完整撤销。
- **S1–S5 全部落实**：S1 user/chip8/api.inc sha 注释更新为
  终值（非发射记录）；S2 kernel/app/api.inc + data.inc
  「21 page」→22 pages 对齐（含 22*4096 err 断言）；
  S3 build_fasm2.sh chip8.bin 后追加 disk-app.img 构建步骤
  （入库）；S4 run-qemu-debug.py --app/--app-interactive
  help 注明先跑 tests/stage2-app/check.py；S5 ESC 伪造注释
  对齐实现（每次空读伪造，无 one-shot 标志，不推进
  consumed/key_count）。
- **证据文件**：`kolibrios64/kernel/app/app.inc`、
  `user/chip8/chip8.asm|emu.inc|api.inc`、
  `kernel/core/contracts.inc`、`tools/check-boot-contract.py`、
  `tools/run-qemu-debug.py`、`tests/stage2-app/check.py`；
  实测回放来自 build/stage2-app-int/（progress.md + logs/）、
  build/stage2-app-reverify/（REPORT-142.md + mutation-*.log，
  不入库）。

### 11.7 集成与验证证据（实测，全部 0 失败）

- **foundation 顺序**：fsys_probe 之后插入 app leg——launch
  gates（ring 0 / IF=0 / app+fsys+fs+desktop+video ready /
  desktop_echo_row=0 / stage IDLE，通过前零分配）→ IBM leg →
  teardown + 桌面重绘 → `K64-APP-OK`；ENOENT →
  `K64-APP-SKIP`（非致命）。--app 时 FSPROBE 与 FOUNDATION
  之间插入 APP，**14 标记**按序各恰一次；skip 腿 13 标记 +
  K64-APP-SKIP 在序。include 序 fsys → app → contracts。
  leg7 早期表页核算不变（用户域 +3 自计账，§10.9 口径延续）。
- **fs selftest leg4 第三态**：app 映像 /PROGRAMS 非空触发
  冻结自检 bit4（QEMU 128 首跑 FAIL 根因）→ .prog_empty 增
  CHIP8.BIN 合法分支（尺寸+名双校验），plain/big 字节路径
  不变；stage2-fs **530→540**（纯追加 10 项），manifest 同步。
- **宿主静态门禁终值**（任务 142 独立重跑）：**stage2-app
  724/0（24 负向 fixture 全执行全被抓，含 poll-remask-removed /
  poll-hlt-regression / interactive-tick-delta-regression）**、
  fs 540、fsys 528、mm 2188、cpu 689、blk 481、irq 317、
  input 402、fb 508、desktop 386、judge 96、boot
  **FAILURES:0（107 PASS）**、wallpaper PASSED；chip8_model
  **16 checks**（含 tetris 固定预算步进帧 20/67/68/69/71 轮
  探针）；virtqueue 18 / fat16 15 自测不变。
- **构建确定性与干净重建**：KERNEL64.BIN/BOOTX64.EFI/
  chip8.bin/disk-app.img 移走后 build_fasm2.sh 全部从源码
  再生（disk-app.img 自动产出，S3）；baseline/post-rebuild/
  final 三次 sha 一致：chip8.bin 3255 B `9da19f2d…`、
  disk-app.img `aec9f701…`、plain `e9e83dad…` / big
  `a8102805…` 不变、内核 860160 B `c13518b5…`、fsprobe
  `c770e33f…`。污染回归专项：boot 门禁跑前/跑后真实 build
  树 chip8.bin 与 disk-app.img sha 逐字节不变。
- **QEMU TCG 矩阵**（唯一真实执行环境，复验端口
  1264/1265/1266）：**128/256 MiB interactive 各 259 ok/0**
  （interactive=1、key_count=4、poll=72、blit=58；stop 诊断
  poll 1→2→3 真实递增；IBM@20 帧（2400 lit）与 tetris@71-key
  帧（7800 lit）均与纯 Python 模型独立重放派生**逐像素一致**
  （1024×768 PPM 中 (192,224) 640×320 矩形），key7 帧 ≠
  no-key 参照；ESC teardown 收据全 [ok]：VA 不可读 / 帧数组
  清零 / released=3 / pages_held=0 / PDPT[4] 清除 / anchor0
  US 保留）；**frozen --app 255 ok/0**（IBM 腿字节行为与
  任务 115 终值一致）；**无 --app 185 ok/0 + K64-APP-SKIP
  在序**（ENOENT 非致命）。
- **ring3 实证**（独立验证自跑 gdbstub 硬件断点采样）：用户
  sys_poll RIP=0x100400b55 **CS=0x33 CPL=3**、
  RSP=0x1007fffd8（用户栈域）；内核 app_h_poll **CS=0x8
  CPL=0**；ud2 负向冒烟：**v=06 cpl=3** 捕获、
  app_fault_vector=7（向量+1）、全量 teardown（3/3/0）、
  桌面重绘帧与基线字节相同、**无 triple fault**（Reset=2
  仅正常上电+OVMF）。
- **独立验证与复验**：独立验证 **10/10**（任务 116，端口
  1254..1256，在 687 门禁 / 3315 B 形态上进行，含 IBM 帧独立
  派生、ring3/ud2 实证、变异抽查 3/3 被抓）；W1/S1–S5 修复后
  复验 **6/6 大项**（任务 142：全门禁 / 构建 / QEMU 矩阵 /
  独立帧比对 / 变异抽查 / 卫生零失败），变异抽查 M1
  tick-delta 回退 / M2 IPS_PER_TICK=0 / M3 映像翻 bit 全被
  抓——门禁非恒真证明。两轮均纯验证零产品源码修改、不采信
  实现者日志。
- **证据文件**：`kolibrios64/kernel/core/foundation.inc`、
  `contracts.inc`、`kernel/app/`、`user/chip8/`、
  `kernel/fs/selftest.inc`、`tests/stage2-app/`、
  `tests/stage2-fs/`、`build_fasm2.sh`、
  `tools/run-qemu-debug.py`；实测数字来自
  build/stage2-app-verify/REPORT.md、
  build/stage2-app-reverify/REPORT-142.md 及其 gates/qemu/
  frame 产物（不入库）。

### 11.8 已知遗留与展望（如实记录，不粉饰）

- **N1 用户故障终态口径（显式裁决）**：fault seam 在 CPL3
  捕获 #UD 后完成全量 teardown + 桌面重绘（帧与基线字节
  一致），无 triple fault；但 APP 裁决为 EIO，foundation 按
  冻结注释（"a failure is a real fault that panics"）走
  **K64-CPU-PANIC**（"foundation: app bring-up failed"），
  桌面不常驻恢复——此为 v1 冻结行为（实现与门禁自洽，非
  产品缺陷）；**桌面常驻故障恢复列 APP-v2**。
- **仓库自包含（FS-v1 教训）**：收口提交必须完整纳入
  kernel/app/、user/chip8/（含 roms/）、tests/stage2-app/
  全部新文件及全部已修改文件——FS-v1 提交曾因缺 user/chip8
  契约文件致干净检出构建失败，本次一并修复（独立验证 N2
  风险项）。
- **单程序 hosting**：launch gates 要求 stage IDLE、
  desktop_echo_row=0，一次仅一个 hosted 程序；多程序/窗口
  系统集成属路线图后续（§12）。
- APP-v1 提交哈希 `31d342c`（已补入锚点表）。

---

## 12. DESKTOP-v2：常驻桌面、原生应用与窗口输入

截至 2026-11-27，普通版本可以在 QEMU TCG 上独立启动到桌面。CHIP-8 和只读 FAT16 浏览器 Files 可通过协作式调度同时运行，支持切换焦点、后台运行和独立的窗口操作。拖动 QEMU 窗口可经 VirtIO GPU 调整客户机扫描输出，桌面保持 4:3。§12.1–§12.4 保存里程碑 `8997110` 的验收基线，§12.5 起记录此后的实现和验证。

### 12.1 桌面绘制与单程序启动

- **32 位做法**：桌面绘制依赖窗口背景与重绘系统，应用由内核的程序加载入口启动（见 §9.1、§11.2）。壁纸源图为 `data/common/wallpapers/T_Home.png`。
- **64 位里程碑基线**：桌面通过 GOP framebuffer 绘制 1024×768 BGRX 壁纸、顶部任务栏、开始按钮和菜单。菜单打开时保存覆盖区，关闭时还原。选择 CHIP-8 后由常驻桌面消费启动请求，从 FAT16 装载程序。验收基线在程序运行期间挂起光标并点亮运行指示，退出后按壁纸、任务栏、回显、光标的顺序恢复画面。普通版本的可操作应用窗口见 §12.6–§12.8。
- **变更理由**：在现有 APP-v1 单程序契约上接入鼠标启动和连续重启，复用已验证的装载、释放和回显保存路径。APP-v1 的开机探针故障终态见 §11.8。
- **证据文件**：`kernel/desktop/{wallpaper,taskbar,menu,desktop}.inc`、`kernel/app/app.inc`、`tests/stage2-desktop/`、`tests/stage2-app/`。

### 12.2 静止光标残影（DEFECT-1）

- 光标停在开始按钮时，旧的 `desktop_pump` 静止分支跳过背景恢复。菜单和光标的读回缓冲区把仍在 framebuffer 上的光标像素当作背景，关闭菜单或启动程序时又把这些像素写回。
- `desktop_pump` 在处理菜单和回显前统一恢复旧光标位置的背景，并在最后重放光标。独立的 APP POLL 路径继续使用 `desktop_cursor_sync`。
- QEMU runner 在 `--menu` 的 launch、close 帧和 `--five` 的 game、game2 帧检查 13 个固定探针及整个 12×18 残影盒。菜单两帧各自与首次开菜单前的画面比较，游戏两帧各自与退出重绘后的画面比较。合成夹具覆盖完整光标和多帧共有单像素残影。

### 12.3 实帧与独立模型

- `tests/stage2-fb/check-gui-judge.py --five-art-dir DIR` 以冻结壁纸、字体、桌面几何和独立 CHIP-8 模型生成期望图像，与 `screen-five-game.ppm` 和 `screen-five-game2.ppm` 分别比较全部 786432 个 RGB 像素，覆盖回显行及光标残影盒。运行前由 `tests/stage2-app/check.py` 生成模型画面。
- 两轮实帧均通过全帧比对。在两张实帧的副本中分别注入一个位于 `(32,17)` 的黑色光标像素，比对均失败并报告该坐标及实际、期望 RGB 值。

### 12.4 宿主门禁与 QEMU 复验

14 项宿主门禁通过。desktop 629、judge 190、app 752、fb 508、fs 540、
fsys 528、mm 2188、cpu 689、blk 481、irq 317、input 402、壁纸 12、
CHIP-8 模型 16 项断言均无失败，boot contract 为 FAILURES: 0。
另有 virtqueue 模型 18 项通过。boot checker 的完整运行夹具补齐了其引导沙箱所需的 FAT16 构建器和 ROM 输入。

| 模式 | 通过断言 |
| --- | ---: |
| `--five --fs --fsprobe` | 381 |
| 默认模式 `--fs --fsprobe` | 185 |
| `--app --fs --fsprobe` | 255 |
| `--app-interactive --fs --fsprobe` | 259 |
| `--menu` | 246 |

五腿均在 macOS arm64 上以 QEMU 11.1.3 TCG 运行，分别使用从冻结映像复制并校验的 FAT16 副本。内核为 4034560 字节，SHA-256 为
`cdcd7b7abe8ce9b66bb600106836103d23362bfeec7aa738fdb175a4456c659f`。
本地日志和截帧位于 `build/desktop-v2-resume/`。

### 12.5 普通启动与常驻输入修复

- **独立启动**：`build_fasm2.sh` 默认生成可独立启动的内核，初始化键鼠和显示后直接绘制桌面，CHIP-8 由用户从菜单启动。宿主输入、截帧 RELEASE 和开机自动运行 CHIP-8 移到 `K64_SMOKE_TEST=1`，由原 QEMU 验证入口选用。
- **真实键盘输入**：常驻桌面保留键鼠中断路由。等待首键的 APP POLL 在关中断下复查队列，再用 `sti; hlt` 等待设备中断。进入游戏后有界 POLL 仍允许输入中断。退出后桌面继续接收键鼠。
- **常驻输入缓冲**：保留 120 个槽位和原始事件计数，键盘队列按读写序号取模。消费释放槽位，桌面与应用切换时同步读序号。
- **多行回显**：普通桌面保存每行字符，应用启动接受任意回显行。退出时先重绘壁纸和任务栏，再重绘所有回显，最后恢复光标。
- **真实输入复验**：用 `python3 tools/run-qemu-debug.py --desktop --display none --art-dir DIR` 启动普通版本，在另一个终端运行 `python3 tests/stage2-desktop/check-runtime.py DIR`。用例通过虚拟 PS/2 设备发出 140 个按键事件，再验证多行回显覆盖下的菜单启动、Enter 进游戏、Esc 返回、原回显重绘及继续输入。macOS 可用 `--desktop` 直接打开 Cocoa 窗口。

### 12.6 双倍输出与游戏按键

- 普通启动优先选 2048×1536 GOP 模式，缺少该模式时再找 1024×768。高分辨率下每个 1024×768 逻辑像素绘成 2×2，鼠标命中、回显布局和 CHIP-8 坐标继续使用同一套逻辑坐标。诊断启动选 1024×768，便于逐像素核对既有基线。
- 本阶段使用 QEMU Cocoa 的 `zoom-to-fit` 缩放固定 GOP 画面。§12.11 增加了客户机运行时调整扫描输出。
- CHIP-8 通过 PS/2 扩展扫描码识别 ↑ 旋转、↓ 加速下落、←/→ 移动。方向键和对应数字键分别记忆按住状态，释放只清除对应来源，Esc 退出。
- 普通应用宿主绘制带最小化、最大化/还原和关闭按钮的标题栏。应用绘制写入由内核保留的客户区，最小化后的任务栏入口恢复原窗口状态。截至本节的单窗口实现已由 §12.10 扩展。

### 12.7 原生应用菜单与 Files

- 开始菜单按应用表绘制标签并传递所选条目。装载器从该表读取 FAT16 路径和窗口标题，CHIP-8 与 Files 共用 Ring 3 装载、窗口与退出回收路径。
- 默认桌面映像 `disk-desktop.img` 提供两个程序和 `README.TXT`。普通启动挂载 FAT16 并注册文件 syscall。固定测试盘的 blk、fs 和 fsprobe 检查仍在诊断启动中运行。
- Files 以只读方式浏览 8.3 目录，支持键盘选择、翻页、进入子目录和返回父目录。文件预览显示前 160 字节的十六进制和 ASCII。
- 普通 QEMU 回归实测了从菜单打开 Files、进入 `/ROMS` 和 `/PROGRAMS`、返回根目录，再打开 `README.TXT` 对照实际文件内容。

### 12.8 窗口拖动与客户区输入

- 普通窗口可拖动标题栏。内核跟踪抓取点并限制窗口范围，使标题栏和客户区留在任务栏下方。最大化、最小化和还原共用窗口状态，普通位置保持为最后拖动的位置。
- 输入 IRQ 在完整 PS/2 包后记录左键边沿坐标和时间。普通应用运行期间使用已有 LAPIC 校准开启 100 Hz 时钟，退出时关闭。窗口壳优先消费标题栏和任务栏事件，客户区的按下事件按顺序交给应用。32 槽队列溢出时放弃积压边沿并取消拖动，以避免漏掉释放后卡在拖动态。
- 普通应用可用 `POLL(rdi=0x434C4E54)` 请求客户区坐标。返回 `RAX=x|y<<16`，客户区之外为 `-1`。`RDX` 位 8 表示新的左键按下，`R8` 返回事件或采样时刻的 10 ms 节拍。最大化时坐标反算到原始应用画布。Files 单击选择。同一行且相隔最多 500 ms、每轴位移最多 4 个逻辑像素的两次按下会打开条目。

### 12.9 单窗口阶段验证与复现

- 普通桌面回归直接经 QEMU 的虚拟 PS/2 键鼠输入，覆盖 2048×1536 输出、键盘队列复用、窗口拖动与屏幕边界、最大化与最小化后的原位置、Files 慢速连点与双击、最大化后点击坐标，以及文件内容和预览恢复。结果见 `build/window-input/runtime.log`。
- 诊断路径复跑 `--five --fs --fsprobe` 通过 381 项，`--app-interactive --fs --fsprobe` 通过 259 项。两张 `--five` 游戏实帧也再次通过 §12.3 的全帧比对。各运行保留独立 FAT16 副本。宿主 INPUT、APP 和 DESKTOP 门禁分别通过 402、754、629 项，均含负向夹具。
- 用 `python3 tools/run-qemu-debug.py --desktop` 打开普通桌面。自动复验可在一个终端用 `python3 tools/run-qemu-debug.py --desktop --display none --art-dir build/runtime-check` 启动默认盘，再在另一终端运行 `python3 tests/stage2-desktop/check-runtime.py build/runtime-check`。

### 12.10 协作式多任务与双窗口

- 普通桌面可同时运行 CHIP-8 和 Files，每个应用表条目对应一个任务槽。已打开的应用从开始菜单或任务栏再次选中时会置顶。第二个窗口初始错开摆放，点击露出的窗口可切换焦点，关闭或最小化前景窗口时焦点转到另一个可见窗口。最小化保留窗口位置、模式和客户区。
- 单核调度器在应用调用 `POLL` 时接回控制权，由现有的 100 Hz LAPIC 时钟安排后续时间片。轮流运行前景、背景和最小化的任务。任务分别持有 Ring 3 代码、数据、栈、系统调用栈、文件描述符和 x87/SSE 状态。同一用户虚拟地址通过切换 `PDPT[4]` 映射到不同物理页，切换后刷新 TLB。桌面接回控制权时解除该用户映射。
- 键鼠按窗口顺序分发。鼠标优先命中任务栏、开始菜单及最上层窗口。焦点改变后，内核为原应用已按下的键补发释放事件。客户区按层次重绘，最后合成菜单和光标。用户态退出或故障仍走既有 APP 页表、物理页和文件描述符回收路径，只回收当前任务。
- QEMU 普通桌面回归用 PS/2 打开两个应用，验证窗口遮挡、切换焦点、Tetris 在 Files 前景时继续运行、Files 保留目录、最小化还原，以及关闭任一应用后另一应用继续接收输入。验证入口仍为 §12.9 所列的 `check-runtime.py`，本轮画面和日志位于 `build/multitask/dual/` 和 `build/multitask/dual-check.log`。

### 12.11 QEMU 宿主窗口与客户机输出联动

- 普通 QEMU 启动改用 `virtio-vga`。GOP 绘制开机画面，桌面常驻后初始化 VirtIO GPU 2D 控制队列。当后端报告尺寸变化时，客户机清除显示事件并用 `GET_DISPLAY_INFO` 获取新尺寸，绘制并上传新的 scanout，然后替换旧资源。Cocoa 传入以宿主像素计的尺寸。普通桌面的初始无界面输出仍为 2048×1536。
- 桌面在保留的 1024×768 画布上合成任务栏、应用窗口、菜单和光标，再按比例采样至新输出。超出 4:3 画布的空间填黑。窗口位置、应用客户区和键鼠命中继续使用逻辑坐标。单次申请最大 4096×3072，底层页按需增长。没有 VirtIO GPU 时使用启动时的 GOP 输出。
- Cocoa 将连续拖动合并，在窗口尺寸约一秒未变时通知客户机。原生 AppKit 窗口改到 700×525、900×675 和 640×480 时，客户机输出都跟随，三张双窗口画面通过全帧比对。[QEMU 显示通知代码](https://github.com/qemu/qemu/blob/master/ui/console.c)
- `check-runtime.py --vnc-socket` 可以在双窗口打开时发出 RFB 尺寸请求，并按独立生成的期望帧逐像素比对。用 `python3 tools/run-qemu-debug.py --desktop --display vnc=unix:resize-vnc.sock --art-dir build/resize-check` 启动后，运行 `python3 tests/stage2-desktop/check-runtime.py build/resize-check --vnc-socket build/resize-check/resize-vnc.sock`。
- 实测 1280×800、901×677、1600×900、4096×3072 及返回 2048×1536 的双窗口帧均与预期一致，缩放后焦点、后台运行和关闭、还原也通过回归。日志为 `build/resize/final-check.log`。
- 本轮 APP 与 DESKTOP 门禁分别通过 754 和 629 项，含负向夹具。FB 布局检查通过 493 项。QEMU 的 `--five --fs --fsprobe` 和 `--app-interactive --fs --fsprobe` 均通过，`--five` 的两张 CHIP-8 实帧再次通过全帧比对。另用标准 VGA 验证了普通内核的 2048×1536 GOP 回退。

### 12.12 本阶段留下的范围

进程调度和 FAT16 写入已在 §13 接续实现。

- 双窗口调度需要应用主动调用 `POLL`。抢占式调度、多实例启动和通用窗口列表属于后续阶段（§9.1、§9.8）。
- 存储目前为只读 FAT16（§10.10）。VirtIO GPU 承担 QEMU 的运行时输出调整，原生显卡的运行时切换各需对应驱动。
- APP-v1 的故障注入结论属于开机诊断路径（§11.8）。普通宿主发生应用错误时走常规回收，恢复语义仍需独立故障验收。右 Ctrl/Alt 跟踪的简化见 §8.10。

## 13. 原生进程、线程和可写 FAT16

测试入口、完整回归命令和失败定位见 [测试使用指南](TESTING.md)。

- 普通内核的 LAPIC 计时中断可在 Ring 3 抢占线程。每个线程持有独立的用户栈、内核栈与 x87/SSE 上下文。线程共享所在进程的地址域和描述符。调度为单核轮转，最多六个进程槽、每进程四个线程，菜单应用各预留一个槽。运行中的程序仍可通过 `POLL` 交回控制权。
- 原生执行文件在固定加载地址以 `K64APP01`、32 位头长度、32 位入口偏移和八字节保留字段开头。当前头长为 24 字节，保留字段置零。入口收到 `RDI` 参数字符串、`RSI` PID 和 `RDX` 线程号。工作线程入口的 `RDI` 为创建时传入的值，退出调用线程退出操作。原 CHIP-8 的固定路径继续支持旧裸二进制。
- 系统调用 10 的 `RDI` 为子操作。编号 0 至 9 依次为按路径启动、查询 PID/线程号、建线程、退线程、按节拍休眠、收取子进程退出状态、发送、接收、写剪贴板和读剪贴板。启动和建线程分别在 `RSI` 传入路径或入口，在 `RDX` 传参。休眠和收取退出状态在 `RSI` 传入节拍数或子 PID。退出状态在 `RDX` 返回，运行中的子进程返回 `EBUSY`。发送在 `RSI`、`RDX`、`R10` 传入目标 PID、缓冲和长度。接收及剪贴板操作使用 `RSI` 缓冲和 `RDX` 长度。消息及剪贴板各支持 128 字节。子进程启动返回 PID，镜像或路径装载错误可随后收取。
- 系统调用 11 的 `RDI` 为子操作。编号 0 至 5 依次为整文件写入、建目录、删除、移动或重命名、复制、仅新建文件。`RSI` 是路径，`RDX` 为第二个路径或写入缓冲，写入长度放在 `R10`。普通挂载支持 FAT16 的 8.3 名称。整文件写入受调用方连续用户缓冲区限制。复制按扇区传输，跨目录移动普通文件采用先复制后删除，两者受卷容量限制。覆盖先写新数据并更新 FAT 镜像，再更新目录项。仍有打开描述符的条目和非空目录受保护。
- 系统调用 11 的子操作 6 至 9 分别为开始、追加、提交和取消分块写入。开始使用 `RSI` 路径和 `RDX` 模式（0 允许覆盖，1 仅新建），追加使用 `RSI` 数据缓冲和 `RDX` 长度。每进程可暂存一个文件，支持任意块边界，大小受 FAT16 卷容量限制。提交时重新解析路径并检查打开的描述符，提交前旧文件仍可读。路径或占用冲突时可以重试提交或取消。取消、追加失败和进程退出会触发暂存链回收。FAT 镜像或目录扇区写入失败后，内核暂停该卷的后续写入。覆盖需容纳新旧数据两条链，元数据写入失败或突然断电后需检查文件系统。
- Files 可用 F2 移动或重命名、F4 新建一行文本文件、F5 复制、F7 建目录、F9 启动带参数的原生程序，Delete 删除。预览以 160 字节为一页显示十六进制和 ASCII，左右方向键或 Page Up / Page Down 翻页，Home / End 跳到首尾，底部显示页起始偏移。默认桌面使用每次开机生成的磁盘副本。通过 `--disk` 传入用户自己的 FAT16 镜像可保留跨重启修改。
- 普通桌面回归覆盖启动、焦点、后台执行和多种输出尺寸。原生探针通过 Files 启动，验证多个实例、参数、无系统调用忙循环中的抢占、线程 SSE 状态、IPC、剪贴板和坏镜像退出状态。存储用例覆盖多簇文件、复制、移动、删除、打开文件保护、跨扇区的目录结束标记、FAT 镜像和 Files 实际创建的内容。最终磁盘副本通过只读 `fsck_msdos -n` 检查。
- 宿主集中运行 17 组检查。修正 FB 负向夹具和三组过时的中断开关断言后，仅复验了受影响的组。普通桌面、原生探针及 QEMU 的 `--five`、`--app-interactive` 诊断路径通过。工件和日志位于 `build/native-test/`。
- 分块写入回归校验 98,317 字节的整文件写入、复制和跨目录移动，以及 294,955 字节的非对齐分块覆盖，覆盖取消、进程退出回收和打开文件后的提交重试。近满磁盘另测空间耗尽回滚，原文件内容保持原样，两份 FAT 一致，暂存簇全部回收。两份磁盘通过 `fsck_msdos -n`。普通桌面、缩放和两条 QEMU 诊断路径也通过，日志位于 `build/stream-test/qemu/`。
- 本轮补充了装载头字段拒绝、NX 故障后回收、进程和线程槽耗尽与复用、x87/SSE、IPC 缓冲边界、跨进程打开文件保护、目录边界及 Files 翻页和操作确认。17 组宿主检查、6 条 QEMU 诊断及 3 条普通运行场景通过。近满镜像的目录跨扇区用例复验通过。日志位于 `build/coverage/`。
- 用 `K64_NATIVE_TEST=1 ./build_fasm2.sh` 生成 `build/native-test/disk.img`，将它复制到测试目录后，以 `python3 tools/run-qemu-debug.py --desktop --display none --disk <副本> --art-dir <工件目录>` 启动。另一个终端运行 `python3 tests/stage2-desktop/check-native.py <工件目录> <副本>`，探针会写入这个副本并结束 QEMU。
- 继续对标的范围包括通用重定位和动态库、32 位应用兼容、长文件名、FAT12/32 和其他文件系统。


## 14. MBR 分区与多卷 FAT16

- 普通内核先尝试挂载 LBA 0 上的 FAT16 裸卷。若引导扇区不符合 FAT16 约束，则扫描带签名的 MBR，按分区表顺序挂载有效的 FAT16 主分区（类型 `04h`、`06h`、`0Eh`）。挂载前检查磁盘边界、分区交叠和 BPB 读写范围。一个 VirtIO 块设备提供启动磁盘，最多挂载四个卷。
- 每卷各自保存 FAT、几何和写故障状态。目录和数据扇区缓存按物理 LBA 标记。文件描述符固定到打开时的卷，暂存写入固定到开始时的卷。两者可以和其他卷的读取、写入交替执行。
- 路径以 `0:/`、`1:/` 等选择挂载卷，原有路径形式使用卷 0。系统调用 12 返回挂载卷数。菜单程序从卷 0 的 `/PROGRAMS` 装载。
- Files 多卷模式在路径下方显示卷号，可单击卷号或按 F6 切换。复制时可用 F5 输入带卷号的目标路径，例如 `1:/COPY.BIN`。Files 提示框内的 `/目录` 表示当前卷的根路径。跨卷移动返回 `FS_ENOTSUP`，跨卷复制仍先写入完整数据和 FAT，再发布目标目录项。
- 双分区 QEMU 验证了无效分区拒绝、同名文件交替读取、分块写入卷绑定、Files 双向复制与 MBR 完整性，两卷都通过了 FAT16 一致性检查。全量回归含 17 组宿主检查和 10 个 QEMU 场景。更新 FAT16 静态检查后单独复验该组。最终结果见 `build/volumes/summary-final.log`。
- 当前适用单个 VirtIO 磁盘、主分区及 512 字节扇区，每卷每份 FAT 最多 32 个扇区。GPT、扩展分区、FAT32 和多块设备仍待实现。


## 15. 普通桌面键盘输入

普通桌面将键盘事件交给有焦点的应用。桌面无焦点窗口或开始菜单接管输入时，消费积压事件，避免它们在应用恢复焦点后被误读。键盘回显由开机诊断构建使用。


## 16. Calendar 和 CPU 应用移植

- 将原版 Calendar 的公历月视图、按日导航、翻月翻年和 Today 操作迁移为原生 `K64APP01` 应用。通过 CMOS RTC 获取启动日期，支持 BCD 和二进制两种日期字段。Calendar 使用英文界面。
- 将原版 CPU 的进程列表和终止操作迁移为 Processes。列表定期刷新，显示 PID、应用名、线程数和窗口状态，支持点击或方向键选择，Delete 后按 Enter 确认终止。选择和确认以 PID 为准，目标进程经统一退出路径回收。
- 开始菜单增加 Calendar 和 Processes，保留各自的应用槽，总槽位从六个增至八个，其中四个可用于按路径启动。文本绘制在 Files 和两款新应用之间复用。
- 系统调用 13 使用 `RDI` 选择操作。操作 0 返回 `YYYY << 16 | MM << 8 | DD`。操作 1 接收 `RSI` 输出缓冲和 `RDX` 字节容量，返回记录数，每条记录 48 字节，包含 8 字节 PID、32 字节 NUL 结尾的名称、4 字节线程数和 4 字节窗口状态。状态 0 至 3 分别表示普通、最大化、最小化和关闭中。操作 2 在 `RSI` 接收目标 PID，请求终止目标进程。当前进程的终止请求返回 `EPERM`，自身退出使用系统调用 0。
- 固定 RTC 的 QEMU 用例通过闰日、非闰年日期收缩、跨年翻月、鼠标操作、进程列表和终止确认检查。原生探针覆盖记录缓冲区、线程计数和系统调用错误。17 组宿主检查和 11 条 QEMU 场景通过。菜单诊断初次有鼠标事件超时，单项复验通过。日志位于 `build/ports/summary-final.log`。
- Calendar 的系统日期设置和本地化见第 579 节。原版 CPU 的使用率统计当时尚未移植。


## 17. 原版英文桌面布局、Run 和 Tinypad

- 参考使用官方英文 32 位镜像 0.7.7.0-9262-g11397828，校验下载散列后以 QEMU 运行并截取 1024×768 启动桌面。64 位普通构建使用同一 Home 壁纸的原图裁切、四角 36 个快捷方式、Shkvorka 配色的底部任务栏，以及原版数据中的 15 组菜单。桌面快捷方式双击打开，菜单子组在右侧展开。原生进程槽增至十个，其中六个留给菜单应用。任务栏可切换窗口、隐藏全部窗口，时钟读取 RTC，单击时钟打开 Calendar。
- 资产生成器为 `tools/gen-classic-desktop.py`。输入包括原版 `icon.ini`、`menu.dat`、Home 壁纸、图标表和 6×9 字体。Home 壁纸在原版素材说明中归属 Rand 和 Robyn Miller。生成物只用于普通启动，诊断构建的原有布局可继续用于冻结检查。
- 开始菜单的 Run 支持程序短名、绝对或带卷号的路径、引号及参数。双击 TINYPAD 可编辑 8 KiB 以内的 ASCII 文本，用 F2 保存、F3 打开、F4 另存为。保存时统一使用 LF 换行，另存只创建新文件。打开失败、保存失败和正在编辑时退出会显示相应提示。
- KFM2、EOLITE、KFAR 的桌面入口接到现有 Files。Run、Tinypad、Calendar、Processes 和 CHIP-8 可实际启动。未完成移植的原版入口保留名称，选择时显示未移植状态。游戏快捷方式使用通用图标，菜单悬停、原版应用窗口皮肤及完整应用移植仍待完成。
- 最终 17 组宿主检查和 12 条 QEMU 场景通过。调整桌面静态检查和光标行的像素断言后，单独复验受影响的用例。Tinypad 保存的内容逐字节匹配，磁盘通过只读 FAT16 一致性检查。64 位启动截图更新于 `docs/desktop-current.png`，原版实拍与验收日志位于 `build/desktop-parity/`。


## 18. Shell、Terminal 和原生字符通道

- 原版 Shell 与 Terminal 的开始菜单项和桌面 Shell 快捷方式现在打开 Terminal。Terminal 启动原生 `SHELL.BIN`，Shell 作为无窗口子进程运行。它可在 Processes 里看到，窗口状态为 `Console`。系统共有十一个进程槽，七个留给菜单应用。
- Shell 支持 `help`、`ver`、`pwd`、`cd`、`ls`、`cat`、`echo`、`mkdir`、`rm`、`cp`、`mv`、`run`、`clear`、`exit`。支持带卷号路径、相对路径和引号参数。文件操作走现有 FAT16 接口，命令行上限为 63 字节。Terminal 支持 128 行回滚，Page Up / Page Down 翻页，Shell 退出后显示状态，可按 Enter 重启会话。
- 系统调用 10 的子操作 10 使用与普通启动相同的路径和参数创建字符通道子进程。子操作 11 阻塞等待指定子进程，唤醒后按原有格式返回退出状态。普通轮询等待的语义延续原接口。
- 系统调用 14 的 `RDI` 为读、写或状态查询（0、1、2）。读写使用 `RSI` 缓冲、`RDX` 长度和 `R10` 标志，标志 0 阻塞，1 非阻塞。两个方向各缓冲 1024 字节，返回实际传输量。缓冲为空或写满时，阻塞线程让出 CPU，由对端读写或退出唤醒。非阻塞模式返回 `EBUSY`。子进程退出后可继续取走已写输出，读完返回 0。关闭 Terminal 会回收它的 Shell 子进程。
- 17 组宿主和 13 个 QEMU 场景最终通过。首轮发现进程列表加密行距后，高亮未覆盖完整字形，调整后复验进程管理与字符通道用例。Shell 复制、重命名、超通道容量输出、等待 GUI 子进程、会话重启和阻塞子进程回收均通过，磁盘通过 FAT16 一致性检查。日志位于 `build/console/summary-final.log`。
- 这批覆盖本地命令解释器和字符流。原版 Shell 的重定向、脚本和更多命令，以及 Terminal 的 ANSI 序列与串口后端仍待移植。

## 19. Timer、Base Converter 与原生事件等待

- Timer 对应 **Other → Timer**。按原版行为显示系统开机时长，格式为 `HH:MM:SS`，小时可以超过两位。窗口每秒更新，Esc 或关闭按钮退出。
- Base Converter 对应 **Development → Base Converter**。输入支持正负号和 `B`、`D`、`H` 后缀，省略后缀时按十进制解析。Enter 或 OK 执行转换，同屏显示二进制、无符号十进制、有符号十进制和十六进制。移位按钮提供左移、逻辑右移和算术右移。错误及溢出提示保留上一次结果。输入与移位统一使用 64 位。本阶段输入框支持追加、退格和清空。后续编辑功能见 §21。
- 新程序通过各自的 `K64APP01` 文件独立装载。它们使用四个通用进程槽，保留既有菜单程序的专用槽位。重复点击同一菜单项会切回已打开的窗口。
- 原生系统调用 15 在 `RDI` 接收事件掩码（1 为键盘，2 为客户区鼠标左键点击，可组合），在 `RSI` 接收相对超时。时钟为 100 Hz。0 表示立即查询，-1 表示无限等待，其余有效范围为 1 到 `0x7fffffff`。成功时 `RAX` 返回就绪事件位或 0（超时），`RDX` 返回系统单调计数。输入保留在队列中，由已有键盘与鼠标调用读取。
- 调度器直接检查被挂起线程的事件条件。Timer 按秒边界休眠，Base Converter 等待键鼠输入。进程关闭沿用统一路径，控制台和子进程的唤醒只作用于对应的等待状态。
- 全量回归最终通过 17 组宿主检查和 14 个 QEMU 场景。首轮桌面场景所用镜像打包了更新前的 README，重新打包后单项复验通过。诊断内核与上轮产物逐字节一致，汇总见 `build/event-apps/summary-final.log`。


## 20. RTC 双时钟和键盘扫描码工具

- **Other → Analog clock** 显示 RTC 时、分、秒指针与月日。**Other → Binary clock** 把时、分、秒拆成六个十进制数字，每列显示对应的四个 BCD 位。两个窗口按秒重画，Esc 或关闭按钮退出。
- 系统调用 13 的操作 3 返回二进制 `HH << 16 | MM << 8 | SS`，处理 CMOS 的 BCD、二进制和 12/24 小时模式，并检查读取时是否跨过秒边界。桌面托盘共用相同服务。
- **Development → Key SCAN-codes** 保存最近 16 个事件，显示 Set 1 扫描码、E0 扩展、按下与释放，以及内核输入层提供的可打印字符。
- Analog clock 使用现有的通用窗口尺寸。原版的 `w`、`h`、`x`、`y` 命令行窗口参数仍待接入。扫描码工具当前显示可打印字符，原版键名称表仍待移植。
- 17 组宿主检查和 15 个 QEMU 场景通过。二进制时钟首轮用例的采样坐标落在灯格外，修正后单项通过。汇总见 `build/clocks-input/summary-final.log`。


## 21. 剪贴板历史和 Clipboard Viewer

- **System → Clipboard viewer** 显示历史条目的序号、大小、类型与内容。可翻页、打开纯文本或十六进制明细、删除最后一项或清空历史。
- 系统调用 13 的操作 4 到 8 提供历史计数与变更序号、按索引读取、追加、删除最后一项和清空。索引从最早的条目起算。支持文本、图像和原始字节三种类型标记。每项按需分配一页，最多 1024 项、每项最多 4096 字节。读取采用调用者提供的缓冲，也可以只查询大小和类型。原有进程剪贴板接口仍可读写最新一项。
- Base Converter 支持鼠标定位、方向键与 Home/End 移动、Shift 选区，以及 Ctrl+A/C/X/V。粘贴先检验字符和长度，保留符合当前进制输入规则的编辑操作。
- 该阶段的 Clipboard Viewer 提供文本与十六进制查看。
- 17 组宿主检查和 16 个 QEMU 场景通过。新增探针首轮误用了大文件测试数据，改用独立跨页缓冲后原生用例通过。汇总见 `build/clipboard/summary-final.log`。


## 22. 桌面取样与截图工具

- **System → Accessibility → Screen magnifier** 取指针周围的 40×30 像素，每个采样点放大成带网格的 8×8 单元。贴近屏幕边缘时移动采样区域使其保持完整。按住鼠标左键暂停更新。
- 系统调用 13 的操作 9 到 11 返回逻辑桌面尺寸、读取 BGRX 矩形和查询全局指针。像素矩形最多 4096 点，越界或无效写入缓冲直接报错。显示缩放由桌面输出链路处理，读取使用逻辑像素。
- **Other → Screenshooter** 按 Enter 隐藏自身窗口并在可调延迟后截图，恢复窗口时显示预览，F2 保存 24 位 BMP。**Other → Easyshot** 按 Enter 截图并保存 PNG，F2 开关定时连续截图。文件以 `/SHOT0001.BMP` 和 `/EASY0001.PNG` 的形式递增编号。
- 系统调用 13 的操作 12 到 15 提供稳定全桌面快照、按矩形读取快照、释放快照和设置自身窗口的隐藏状态。当前最多有一个被应用持有的快照，应用退出自动释放。两个保存工具均通过 FAT16 暂存写入流创建文件。
- 原版可配置的保存目录与命名模板、全局 PrintScreen 快捷键、区域截图及多种截图模式仍待移植。
- 全量通过 17 组宿主检查和 18 个 QEMU 场景。截图用例从 FAT16 直接解码 BMP、PNG 并与桌面像素比较。结果见 `build/capture/results/summary.log`。


## 23. Screen keyboard

- **System → Accessibility → Screen keyboard** 提供 US 布局的主键盘区、功能键、导航键和小键盘。Shift、Ctrl 和 Alt 作用于下一键，Caps 保持到再次点击。
- 系统调用 13 的操作 16 注册独立的输入面板，操作 17 向当前普通窗口的输入队列提交一组 Set 1 按下与释放事件。输入面板置于普通窗口之上，最小化、恢复或点击面板时保留目标窗口的键盘焦点。
- QEMU 验证了无输入目标时的提示、Tinypad 接收大小写与 E0 方向键、物理键继续送达目标，以及面板最小化和恢复。受影响的其他回归通过，见 `build/keypanel/results/summary.log`。
- 原版的扫描码/ASCII 模式切换、特殊按键完整序列和键盘布局切换仍待移植。

## 24. Calculator 与 Calculator+

- **Data processing → Calculator** 支持十进制小数和四则运算、十六进制与二进制整数显示，以及原计算器的取整、倒数、平方、平方根、三角函数、反三角函数和 π。F3 切换进制，F2 清空。
- **Data processing → Calculator+** 使用有溢出检查的 64 位整数表达式，支持括号、绝对值、余数、右结合乘方及 `abs`、`inc`、`dec`、`sqr`。窗口保留最近八条成功运算，支持方向键或点击重用，桌面 CALC+ 快捷方式可启动。
- QEMU 验证了两款计算器的键盘和鼠标输入、进制转换、科学函数、表达式优先级、历史和失败恢复。经典桌面用例改用目前尚未移植的 NetSurf 验证不可用提示。
- Calculator 的小数显示最多九位小数。Calculator+ 当前表达式上限为 72 字符，原版的较长表达式显示与编辑行为仍待移植。

## 25. Hex editor 与 Diff Tool

- **Data processing → Hex editor** 和桌面 HEXEDIT 打开原生十六进制编辑器，支持 Hex/ASCII 两列编辑、插入与覆盖、按十六进制偏移跳转和字节搜索、选区及系统剪贴板、另存和原文件写回。
- **Development → Diff Tool** 和桌面 DIFF 打开原生双栏文本比较器。可输入左右文件路径，或在启动参数传入两个引号内的路径。比较接受 CR、LF、CRLF，定位附近的增删并高亮差异，F7/F8 导航。
- Hex editor 编辑上限为 512 KiB。Diff Tool 每侧上限为 128 KiB 或 4096 行，当前用 16 行前瞻对齐。原版代码页切换、图形文件选择器和 Diff 控制台输出仍待移植。


## 26. Search 文件名查找

- 主菜单 **Search** 递归遍历 FAT16 目录，按不区分大小写的文件名片段查找文件和目录。可编辑起始路径，包括 `1:/` 等卷路径。在工作线程执行遍历，Esc 可取消。
- F9 将结果的完整路径交给 Files。目录直接进入，普通文件直接打开二进制预览，Backspace 回到所在目录。搜索最多保存 512 条结果并遍历 4096 个目录，到达限制会显示结果不完整。
- QEMU 覆盖分层目录、文件名匹配、打开结果、返回父目录和无效起始路径。首轮修复了工作线程恰好结束时窗口可能留在搜索中的刷新竞态，随后单项通过，见 `build/search/search-recheck/summary.log`。

## 27. VirtIO Ethernet、Ping 与 Network status

- 普通内核可发现 transitional VirtIO PCI 网卡。采用轮询的 RX/TX split virtqueue，处理以太网帧、ARP、IPv4 和 ICMP 回显。本阶段采用 QEMU 用户网络的静态地址 `10.0.2.15/24` 和网关 `10.0.2.2`，启动选项 `--desktop --network` 启用网卡。参照 [OASIS VirtIO 1.2](https://docs.oasis-open.org/virtio/virtio/v1.2/virtio-v1.2.html)。
- 系统调用 13 的操作 18 到 20 返回网卡状态、MAC、IPv4、收发帧计数，提交 IPv4 回显请求和取得结果。当前全局最多一个等待中的 Ping，发起应用退出时释放。
- **Network → Clients → Ping** 可输入 IPv4 地址，显示回复时间或超时。**Network → Network status** 显示网卡、地址和收发计数。隔离 QEMU 链路验证了 ARP、ICMP 双向通信、奇数字节校验和、错误报文拒绝、菜单操作及超时。
- UDP、DNS 和静态配置在 §28 补齐。DHCP、TCP、IPv6 和物理网卡驱动仍待实现。


## 28. UDP、DNS lookup、TFTP 与 Network devices

- 系统调用 13 的操作 21 到 24 提供 UDP 绑定、发送、接收和关闭。每个进程可独立占用一个默认端点，支持按需分配本地端口、校验和、返回来源地址和端口，以及进程退出清理。每个端点缓存一份待发和最多十份待收数据报。参照 [RFC 768](https://www.rfc-editor.org/rfc/rfc768.html)。
- **Network → Clients → DNS lookup** 查询配置的 DNS 服务器，显示 IPv4 A 记录，处理压缩名称、域名不存在、服务器错误和超时。当前通过 UDP 查询 A 记录，截断响应会提示。参照 [RFC 1035](https://www.rfc-editor.org/rfc/rfc1035.html)。
- **Network → Clients → TFTP** 按原协议上传和下载字节文件，支持服务端动态传输端口、分块、重传、重复包和取消。下载通过 FAT16 暂存事务写入，收到完整文件后发布。当前实现 octet 模式和 512 字节分块。参照 [RFC 1350](https://www.rfc-editor.org/rfc/rfc1350.html)。
- **Network → Network devices** 可编辑会话中的 IPv4 地址、掩码、网关和 DNS，系统调用 13 的操作 25 和 26 提供读取与更新。设置检查掩码连续性和网关可达性，有活动 UDP 端点或 Ping 时返回忙。启动时仍使用 QEMU 默认参数。
- 私有链路用例同时模拟 DNS 与 TFTP 服务。用例验证坏包与错误掩码被拒绝、非本地 DNS 经网关转发、上传重传，以及取消下载后原文件完整。

## 29. Charsets Viewer

- **Development → Charsets Viewer** 提供 16×16 字符页、CP866 6×9 与 8×16、UTF-16 与 UTF-8 模式、字符放大、UTF-8 字节和原始键码。原版字形取自 `kernel/trunk/gui/char.mt`、`programs/develop/heed/cp866-8x16` 与 `kernel/trunk/gui/charUni.mt`。
- Unicode 字库覆盖原版所带的 1419 个字形。可浏览 BMP 码点并查看编码，字库范围外使用原版缺字字形。


## 30. 驱动目录

- 硬件代码归入 `kernel/drivers`。按 PCI 总线、平台中断与计时、输入、视频、块设备、网络、RTC 和串口划分。VirtIO 的设备发现、寄存器访问、队列和 DMA 状态同置于各自的驱动目录。
- 输入模块处理键鼠数据和事件，视频模块负责绘制，块设备模块发布读写接口，网络模块处理 ARP、IP 和传输协议。应用层只提供系统调用入口。PCI 配置空间访问由块设备、显卡和网卡驱动共用。
- 当前驱动随内核静态汇编。代码和数据沿用原有内核映射边界，运行时驱动加载和卸载仍待实现。[驱动目录说明](../kernel/drivers/README.md)
- 普通内核和诊断内核与拆分前逐字节一致。17 组宿主检查全部通过，25 组 QEMU 场景均通过验证。其中应用诊断首轮未收到模拟鼠标释放事件，单独重跑通过。


## 31. PCI 枚举和设备查看器

- `kernel/drivers/bus/pci-config.inc` 通过 CF8/CFC 遍历 PCI 段 0 的 BDF，覆盖 256 条总线、PCI 桥后的设备及多功能设备。VirtIO 块设备、GPU 和网卡复用这个枚举器，各自保留设备和传输层匹配条件。当前使用固件配置的桥和地址窗口。
- 新增原生系统调用 13 子功能 27，供应用按 BDF 读取设备和厂商 ID、版本、类别以及 IRQ 信息。驱动初始化仍在内核中执行。
- 在 **Run** 输入 `pcidev` 可启动原生 **PCI Device Enumerator**。方向键和翻页键浏览，F5 重新扫描，F2 保存 `/PCI.TXT`。厂商名称来自原版 PCIDEV 表。当前沿用 64 位桌面的统一窗口尺寸。**System Panel → Diagnostics** 入口见 §32。另存为对话框和可选的 uMMIO 功能仍待移植。
- QEMU 夹具把启动盘挂到 PCI 桥后，配置一个稀疏多功能设备，验证翻页、重扫以及保存覆盖。导出的 19 个 BDF 和设备、厂商 ID 均与 QMP `query-pci` 一致。
- 17 组宿主检查和 26 组 QEMU 场景均通过验证。CPU 宿主检查首轮仍预期旧的驱动 include 顺序，更新断言后单独复测通过。

## 32. System Panel 和 CPU Info

- 桌面原版 **SYSPANEL** 图标和开始菜单 **System panel** 都能启动原生面板。面板沿用原版 `syspanel.ini` 的 Configuration、Monitoring、Diagnostics 三组、在精简盘上显示的条目及原版图标。640×320 客户区采用七列和滚动。可通过方向键和 Enter 操作，Page Up/Page Down 和右侧滚动条用于浏览。
- 已连通 Date&Time、Network Devices、Processes、Network Status、PCI Devices 和 CPU Info。尚未移植的工具保留在原版分组中，点击会显示当前状态。
- CPU Info 在用户态运行 CPUID，提供厂商、内部名称、家族、型号、步进、逻辑处理器字段、虚拟机标识、指令特性和缓存几何。缓存优先使用确定性 CPUID 叶，支持 AMD 扩展叶作为后备。原版的型号数据库、频率和倍频测量及详细拓扑仍待移植。
- FAT16 镜像生成器按目录项数分配簇链，允许 `/PROGRAMS` 和嵌套子目录跨簇。默认镜像与旧生成器逐字节一致。独立验证读取了嵌套目录的第 65 个文件，`fsck_msdos -n` 对新桌面镜像和嵌套测试镜像通过。
- QEMU 实测两处原版入口、图标渲染、滚动、PCI 和 CPU Info 启动，以及 CPUID 的厂商、FPU 特性和 L1 缓存显示。
- 17 组宿主检查和 27 组 QEMU 场景均通过。桌面回归首轮按固定行号打开文件，新增 `/SYSTEM` 后选中了其他目录；改为按文件名识别后单独复测通过。

## 33. 全屏合成与 Display Test

- 原生系统调用 13 子功能 28 为前台窗口提供独占全屏。应用按顺序提交完整逻辑扫描线，整帧收齐后才显示。独占期间背景窗口继续运行，桌面控件暂停接收鼠标边沿。最小化和进程退出沿用窗口清理路径，自动恢复桌面。
- **System Panel → Diagnostics → Display Test** 包含原版顺序的 17 个图案，覆盖画面定位、网格、几何、扫描线、灰阶与色彩。空格和左右键切换，I 切换说明，C 切换光标，D 重绘，Esc 返回桌面。线条与颜色按 1024×768 逻辑画布绘制，VirtIO GPU 继续根据宿主窗口尺寸缩放。当前测试图案未经真实显示器的物理像素和时序对照。
- 17 组宿主检查和 28 组 QEMU 场景均已验证。应用诊断首轮未收到模拟鼠标按下事件，诊断内核与上一版逐字节一致，单独复测通过。

## 34. HDD Info 和块设备信息

- **System Panel → Diagnostics → HDD Info** 提供 Live、IDENTIFY 和 SMART 页面。Live 显示启动设备的容量、访问模式、VirtIO 队列和各 FAT16 卷的起始 LBA、容量及簇大小。序列号经块设备驱动的 `GET_ID` 队列请求获取。没有序列号时显示空值。原生调用入口为系统调用 13 子功能 29。[QEMU VirtIO 块设备实现](https://github.com/qemu/qemu/blob/master/hw/block/virtio-blk.c)
- F3 和 F4 分别打开原版保存的 512 字节 IDENTIFY 与 1024 字节 SMART 双扇区备份。支持 48 位容量、SMART 属性和阈值、校验和错误提示。F2 按原文件字节另存。可使用 `/DISK.NFO` 和 `/DISK.SMT` 这样的短文件名。原生 ATA 诊断见第 162 节。[smartmontools ATA 结构定义](https://github.com/smartmontools/smartmontools/blob/main/include/smartmon/ata.h)
- 17 组宿主检查和 29 组 QEMU 场景均通过。HDD Info 测试核对设备序列号、双分区几何、SMART 校验和、原文件逐字节另存和连续读盘。

## 35. 无串口启动与固件 RAM 磁盘

- 普通内核把 COM1 当作可选诊断输出，初始化失败或发送超时后继续启动。VMM 可用且 GOP 映射成功时，启动失败画面显示阶段和十六进制状态码。诊断内核保留原有串口判据。
- UEFI 在 ExitBootServices 前可从 EFI 分区加载 `EFI/RAMDISK.IMG`。镜像须为非空、512 字节对齐，最大 32 MiB。引导器把镜像放入低位 EfiLoaderData，PMM 核对边界及内存描述符后保留该范围。块层通过独立 RAM 磁盘驱动读写，磁盘修改只在当次运行中有效。未提供镜像时继续使用原来的 VirtIO 路径。
- HDD Info 通过原有磁盘信息接口报告 RAM 磁盘类型。用于实机的介质结构、反馈清单和本地复现命令见[测试文档](TESTING.md#真机反馈)。仍需实机验证固件 GOP 和 8042 输入。NVMe、AHCI 和 USB 控制器驱动待移植。
- 17 组宿主检查和 30 组 QEMU 场景均通过。桌面缩放检查排除了会自行跳分的时钟文字范围，块层负例匹配了新增的写入入口。两组更新后单独复测通过。

## 36. GOP 宽屏和 RGBX 输出

- 普通内核在统一的 1024×768 BGRX 画布上绘制，GOP 和 VirtIO GPU 共用等比最近邻输出。输出层按固件的物理行距写入，四周空出的区域填黑。RGBX 设备只在输出时交换红蓝通道，截图和应用缓冲仍使用 BGRX。[UEFI GOP 规范](https://uefi.org/specs/UEFI/2.10/12_Protocols_Console_Support.html)
- 普通引导器允许 GOP 帧缓冲由内核映射到高于 4 GiB 的物理地址，并按实际可见行距和高度映射所需字节。诊断内核保留原有 BGRX 路径。此阶段使用 16 MiB 的 GOP 映射窗口，正式版的新窗口见第 161 节。位掩码格式与 BltOnly 模式仍待适配。
- QEMU 标准 VGA 的 GOP 在 800×600 和 1920×1080 下验证了等比缩放、黑边和桌面静态像素。另一个夹具向内核声明 RGBX，并在同一套 BGRX 仿真硬件上检查物理输出字节是否正确交换。实机 RGBX 和高地址帧缓冲仍待验证。
- 17 组宿主检查和 31 组 QEMU 场景最终通过。帧缓冲负例更新定位点后单独复测通过，诊断内核与上一版逐字节一致。


## 37. 可选 PS/2 输入设备

- 普通内核在独立的 8042 驱动中分别探测键盘和鼠标，只解开应答设备对应的 IOAPIC 路由。键盘配置为发送 Set 2 扫描码，由 8042 转译成现有事件解析使用的 Set 1。诊断内核沿用原来的固定键鼠初始化序列。
- 缺少输入设备时，GOP 桌面仍会启动并显示检测结果。只有 PS/2 键盘工作时，左 Alt 加方向键移动指针，左 Alt+Enter 生成一次左击。原生 USB 输入、原版 MouseMul 应用的 NumLock 数字键盘控制与真机设备验证仍待完成。
- QEMU 实际禁用 8042 的场景使用普通构建，单设备失联场景使用临时内核模拟握手超时。复现命令见[测试文档](TESTING.md#ps2-缺失与单设备回归)。
- 17 组宿主检查和 32 组 QEMU 场景全部通过。键鼠齐全的常规桌面交互通过，两个单设备场景均打开了开始菜单。诊断内核与上一版逐字节一致。


## 38. xHCI 控制器与真机 LAPIC 频率

- `kernel/drivers/usb` 使用现有 PCI 枚举器发现 xHCI。驱动验证 BAR0 和寄存器边界，按需接管固件所有权，复位控制器并配置 DCBAA、Scratchpad、命令环和事件环。轮询检查完成事件的 TRB 地址、结果和 Slot ID。PCI bus master 在发布 ERSTBA 前开启。[Intel xHCI 规范](https://cdrdv2-public.intel.com/625472/625472_xHCI_Rev1_2b.pdf) [QEMU 控制器实现](https://github.com/qemu/qemu/blob/master/hw/usb/hcd-xhci.c)
- 普通内核在没有可用 PS/2 设备时才接管一个 xHCI 控制器，保留已有的固件 USB legacy 输入。No Op、Enable Slot 和 Disable Slot 成功后报告 `K64-XHCI-OK`。控制器初始化失败时报告 `K64-XHCI-UNAVAILABLE`，桌面继续启动。根端口枚举和 Boot HID 输入见 §39、§40。多控制器支持仍待移植。带 Scratchpad 的实机控制器仍待验证。
- 普通内核用 PIT 测出的 LAPIC 频率生成 100 Hz 调度节拍和 xHCI 轮询期限，并检查计数可表示。62.5 MHz ±5% 的 TCG 判据用于诊断构建。复现命令见[测试文档](TESTING.md#xhci-枚举与-usb-键鼠)。
- 17 组宿主检查和 33 组 QEMU 场景最终通过。四组源码检查调整独立驱动的 include 顺序断言后定向复测通过。诊断内核与上一版逐字节一致。

## 39. USB 根端口设备枚举

- xHCI 驱动根据 Supported Protocol 标记 USB 2 和 USB 3 根端口。启动时对已连接设备复位，分配临时 Slot，建立对应的 32 或 64 字节 Context，并通过 EP0 读取 Device Descriptor 和 Configuration Descriptor。全速设备可用 Evaluate Context 更新 EP0 最大包长。[Intel xHCI 规范 §4.3、§4.6、§4.11](https://cdrdv2-public.intel.com/625472/625472_xHCI_Rev1_2b.pdf)
- 驱动核对描述符边界和控制传输完成事件，按接口描述符识别 HID Boot 键盘、HID Boot 鼠标和大容量存储接口。串口 `K64-USB-DEVICE` 记录端口、VID、PID 与类型位。位 `01`、`02`、`04`、`08` 分别代表键盘、鼠标、大容量存储和 Hub。枚举完成后释放 Slot，确认释放后才复用 DMA 缓冲。
- 启动枚举覆盖根端口、标准速度 ID 和第一组配置。Boot HID 输入报告见 §40。USB BOT 存储见 §41。USB 2.0 Hub 下游枚举见 §185。可用 PS/2 路径仍由普通内核优先保留。
- QEMU 场景核对 USB 2 根端口上的键盘、鼠标和普通 HID 平板，以及 USB 3 根端口上的 UAS 大容量存储接口。实机、64 字节 Context 和非默认全速 EP0 包长仍待验证。[QEMU HID 描述符](https://github.com/qemu/qemu/blob/master/hw/usb/dev-hid.c) [QEMU UAS 描述符](https://github.com/qemu/qemu/blob/master/hw/usb/dev-uas.c)

- 17 组宿主检查和 33 组 QEMU 场景最终通过。PS/2 单鼠标场景首轮出现一次 IRQ 初始化失败，定向复测通过，原因尚未定位。诊断内核与上一版逐字节一致。

## 40. 原生 USB 键盘和指针

- xHCI 在已寻址设备的第一组配置中查找 Boot 键盘和鼠标的中断 IN 端点，配置 Endpoint Context，发送 Set Configuration 和 Set Protocol，并保留成功设备的 Slot。普通构建优先保持已经可用的 PS/2 路径。纯 USB 场景支持直连根端口上的一套键盘和鼠标，可来自同一复合设备或两个设备。[USB HID 1.11 §7.2、附录 B](https://www.usb.org/sites/default/files/hid1_11.pdf)
- 桌面循环消费 xHCI 完成事件，复用现有键盘解码和鼠标事件队列。键盘支持修饰键、方向键和长按重复，鼠标支持相对移动与按键。检测到设备移除时清理其状态并刷新桌面提示。鼠标移除且键盘可用时，左 Alt 加方向键和左 Alt+Enter 继续提供指针控制。
- QEMU 定向验证覆盖纯 USB 启动、鼠标双击打开 Tinypad、带 Shift 和方向键的文本编辑、传输环和事件环回绕，以及鼠标移除后的键盘指针控制。PS/2 保留路径和 xHCI 初始化失败回退仍在同一测试中验证。根端口和 Hub 下游设备的热插拔见 §185，多控制器及实机验证仍待完成。滚轮见 §101，绝对坐标见 §183。[测试文档](TESTING.md#xhci-枚举与-usb-键鼠)

## 41. USB Mass Storage BOT 只读磁盘

- xHCI 为直连 SCSI Transparent Bulk-Only 接口配置两个 Bulk 端点。驱动发送 CBW、读取数据并验证 CSW 签名、Tag、残留长度和状态。通过 Read Capacity(10) 识别 512 字节扇区，Read(10) 按块层请求分批读取。识别阶段支持 LUN 0 并尝试用 Request Sense 清除可重试的命令错误。[USB Mass Storage BOT 规范](https://www.usb.org/sites/default/files/usbmassbulk_10.pdf)
- 固件 RAM 磁盘及 VirtIO 块设备沿用原有优先级。当两者都缺失时，USB 磁盘可作为主 FAT16 块设备。现有应用可以从该盘装载及读取文件。HDD Info 增加 USB BOT 类型和只读状态。介质移除或传输故障会撤销块设备的就绪状态，文件系统缓存读取随后也返回失败。
- Bulk 等待使用启动时校准的 TSC，桌面 LAPIC 节拍保持运行。等待期间分发已完成的键鼠及端口事件。当前支持一块直连 BOT 磁盘、LUN 0、512 字节扇区及 Read(10) 地址范围。USB 控制器启动条件沿用 §40。USB 写入见 §42。额外盘符、多个 LUN、完整 Reset Recovery、UAS 数据传输和真机验证仍待完成。[验证入口](TESTING.md#usb-bot-磁盘)

- QEMU 定向通过了纯 USB FAT16 启动、应用装载、文件读取、只读保存拒绝和拔出后的重新打开失败。磁盘文件逐字节一致。xHCI 键鼠用例也通过。全量回归留待本批功能完成后统一执行。

## 42. USB BOT 写入与落盘

- BOT 扩展为支持数据 OUT 和无数据命令，通过 MODE SENSE(6) 或 MODE SENSE(10) 读取介质的 WP 位。只有写保护关闭且 SYNCHRONIZE CACHE(10) 成功时，块层才开放写入。文件自己的 FAT16 只读属性仍生效。[SCSI Block Commands 工作草案](https://t10.org/ftp/t10/document.05/05-344r0.pdf)
- WRITE(10) 分批提交 512 字节扇区，块层报告成功前同步设备缓存。FAT16 继续沿用已有的写入、提交和失败清理路径。数据阶段或第一次状态阶段发生 Bulk STALL 时，驱动清除端点暂停并恢复 xHCI 出队位置。完整 BOT Reset Recovery、写入故障注入和真机测试仍待完成。[USB Mass Storage BOT 规范](https://www.usb.org/sites/default/files/usbmassbulk_10.pdf)
- QEMU 定向验证了只读介质上的拒绝保存和拔盘，以及可写介质上覆盖文件、另存新文件和冷启动后重新读取。macOS 的 `fsck_msdos -n` 检查了修改后的 FAT16 镜像。另一个夹具让 MODE SENSE(6) 请求失败，QEMU 跟踪确认驱动转用 MODE SENSE(10)，文件仍能保存。全量回归留待本批功能完成后统一执行。[验证入口](TESTING.md#usb-bot-磁盘)

## 43. 仅支持 FAT32

- 从 32 位原版的 FAT 文件系统中移植 FAT32 卷结构。64 位内核移除了 FAT16 的固定根目录和 16 位簇链。64 位系统支持整盘 FAT32，以及 MBR 类型为 `0x0B` 和 `0x0C` 的 FAT32 主分区。
- 根目录使用簇链。目录项保留簇号的高低两部分。内核按需加载 FAT 扇区，写入遵循 BPB 的镜像设置并保留 FAT 项的高四位。应用继续通过原生文件系统调用访问 8.3 短文件名。
- 桌面和诊断数据盘由 `tools/build-fat32-image.py` 生成，默认 34 MiB。QEMU 通过同一生成器制作 FAT32 EFI 系统分区。旧镜像生成器和宿主模型已移除。已有旧盘的文件可以在宿主导出，再复制到新卷。
- QEMU 定向验证了 GOP 与固件 RAM 磁盘启动、MBR 双卷互拷、诊断内核跨簇读取、Ring 3 的文件调用和 CHIP-8 装载。70 MiB USB 卷通过高簇号文件读取、覆盖、另存和冷启动重读，旧 FAT16 镜像在挂载阶段被拒绝。宿主 FS、BLK 和 APP 基线检查通过。全量回归留待本批功能完成后统一执行。[验证入口](TESTING.md)

## 44. FAT32 分配与 USB 磁盘恢复

- 原版 FAT32 分配器从上次扫描位置继续查找，写入时更新 FSInfo。64 位版为各卷分别保留分配游标，扫描最多绕卷一圈。首次修改 FAT 前，将有效主副 FSInfo 的空闲簇数和下一空闲簇置为未知，避免宿主在写入中断后继续使用旧提示。
- USB BOT 收到无效状态包或阶段错误时，驱动先停止 Bulk 管道，再发 BOT 类复位、清除两端点的暂停状态并恢复 xHCI 出队位置。触发恢复的操作返回 I/O 错误，恢复成功后承接后续请求。
- QEMU 定向检查覆盖近满卷回滚、MBR 双卷互拷、USB 冷启动持久化和损坏状态包后的下一次读取。磁盘用例核对有效 FSInfo 只清除提示字段，并保留无法识别的备份扇区。[验证入口](TESTING.md#usb-bot-磁盘)

## 45. FAT32 长名称路径查找

- FAT32 路径解析接收 UTF-8，按原版规则折叠 ASCII 和西里尔字母的大小写。长名称可以通过多个 UTF-16 目录项跨扇区或簇存放。解析时校验序号、类型、填充和短名称校验和，既能按有效长名称查找，也能按 8.3 别名查找。
- 原生打开文件、查询元数据和程序装载共用该解析路径。原生路径继续沿用现有的 128 字节缓冲区，其中包括 NUL 终止符。
- 原生探针覆盖了跨簇的长目录名、UTF-16 代理对、原版大小写折叠、校验和与目录项序列错误、无效 UTF-8 和短名称回退。[验证入口](TESTING.md#qemu-原生程序和可写-fat32)

## 46. Files 长文件名浏览

- 原版 FAT32 枚举可以返回长文件名。64 位原生 ABI 增加系统调用 13 子功能 30，返回带 UTF-8 名称的目录记录。系统调用 9 保留 32 字节短名称记录，两个入口沿用同一目录描述符游标。长名称损坏或超出记录容量时仍可通过短别名访问。
- Files 分页显示长名称，并用于进入目录、预览文件和提交运行路径。路径超过现有缓冲区容量时尝试短别名。字体直接绘制现有资产覆盖的 ASCII 和西里尔字形，其余字符用问号占位。创建、改名等磁盘写操作仍沿用短名称接口。
- QEMU 验证了跨目录簇和跨系统调用中转页的枚举、损坏目录项的回退、长名称列表与西里尔字形的像素、进入长名目录和文件预览。原生短名操作回归与宿主 FS、FSYS 基线检查通过。[验证入口](TESTING.md#qemu-原生程序和可写-fat32)

## 47. FAT32 长名称写入

- 原生文件操作可创建长名称文件和目录，按长名称保存、复制、改名和删除普通文件。写入保留长名称的大小写，遇到短别名冲突时尝试下一个别名。覆盖内容时保留现有目录项及其长名称。
- 新建长名称时，内核寻找连续的空闲目录槽，必要时扩展目录簇链。提交时先写 UTF-16 长名槽，再发布短目录项。删除先撤下短目录项，再回收与之匹配的长名槽。
- 长名称文件改名沿用先复制、再删除的路径，因此需要临时数据空间。长名称目录改名、只改变大小写的改名和跨目录移动目录待补。
- 原生探针检查跨簇创建、短别名冲突、覆盖、复制、改名、删除及非空目录保护，宿主直接核对 UTF-16 目录项和 FAT 镜像。Files 用同一组系统调用提交长名称。[验证入口](TESTING.md#qemu-原生程序和可写-fat32)

## 48. FAT32 目录项改名

- 原版改名沿用已有数据簇。64 位版的同卷文件改名和跨目录移动也直接迁移目录项，保留文件簇链。同目录可改长名目录的名字。长名仅改变大小写时，在原有槽位更新 UTF-16。短名改为混合大小写时可保存为 VFAT 长名。
- 先准备目标长名槽，之后切换短目录项。源和目标短目录项位于同一扇区时合并为一次写入。跨扇区先撤下源项，再发布目标项。写入返回错误时重读磁盘，确认目标仍隐藏后恢复源项。磁盘状态无法确认时禁止该卷继续写入。跨扇区切换仍存在断电窗口。
- 近满卷探针将大于剩余空间的文件往返改名，核对首簇和分配集合保持一致。长名夹具覆盖目录子项访问、大小写及 Files 操作。故障夹具在撤下源项后拒绝发布目标项，核对源路径恢复及暂存长名槽回收。跨目录移动目录见 §49。[验证入口](TESTING.md#qemu-原生程序和可写-fat32)

## 49. FAT32 同卷移动目录

- Files 和原生移动调用可在同一 FAT32 卷内移动非空目录。内核沿目标父目录的 `..` 链检查祖先，拒绝移进自身或子树，并拒绝循环或无效的父项链。
- 切换目录项时先撤下源名称，更新被移动目录的 `..`，再发布目标名称。移到根目录时，父簇字段写零。子目录和文件继续使用原来的簇链。
- 目标发布失败且仍不可见时，恢复旧的 `..` 和源名称。跨扇区操作仍存在断电窗口。递归复制见 §50，跨卷移动见 §51。
- QEMU 核对了父子路径、子文件内容、根目录往返、自树拒绝和 Files 界面操作。两个故障夹具分别模拟目标名称发布失败，以及父项落盘后报告错误。[验证入口](TESTING.md#qemu-原生程序和可写-fat32)

## 50. FAT32 目录递归复制

- Files 的 F5 和原生复制调用可以递归复制目录，包括长名称、空目录、零字节文件和跨簇目录。目标重新分配数据簇并生成自己的 `.` 与 `..`。复制支持同卷和跨卷。内核拒绝覆盖已有目标，也拒绝复制到源目录的子树。
- 内核逐扇区处理目录记录，在整棵树复制完成后才发布目标目录项。空间不足时释放暂存的文件和目录簇。若目标发布错误导致磁盘状态不明确，保留可能已发布的簇，由卷的写入保护阻止后续变更。
- 测试覆盖 Files F5、长名称、多簇目录、跨卷内容一致性及近满盘回滚。断电后清理未发布的簇仍待补。[验证入口](TESTING.md#qemu-原生程序和可写-fat32)

## 51. FAT32 跨卷移动

- Files 的 F2 和原生移动调用可在已挂载的 FAT32 卷之间移动普通文件及非空目录。目标重建卷内簇链和 `..`，保留长名称、FAT 属性和时间戳。
- 发布目标之前检查源端只读属性、打开的描述符，以及被移动目录树中的重叠簇链。目标发布后才撤下源名称并回收源簇。目标盘空间不足时释放暂存簇，源文件维持原状。
- QEMU 验证跨卷双向移动、Files 操作、属性及父项保留、只读与打开文件拒绝、重叠簇链拒绝和近满目标卷回滚。跨卷切换期间断电，可能保留两个副本或留下未回收的簇。[验证入口](TESTING.md#qemu-mbr-双卷)

## 52. FAT32 目录递归删除

- 原版 KFM 会递归读取并删除子项。64 位 Files 在删除目录时显示整棵树的确认提示，通过系统调用 11 操作 10 提交。操作 2 保留普通文件和空目录删除语义。
- 内核先扫描整棵树，检查只读项、打开的描述符、循环和重复簇链。通过 `.` 等路径打开的目录也会阻止其簇被回收。检查成功后撤下最外层目录项，再回收目录和文件簇。
- QEMU 验证了根路径、只读子项、打开目录别名和重叠簇链的拒绝路径。Files 确认提示经过像素核对。取消时 FAT 分配保持一致，确认后核对回收的簇及未选中的目录副本。
- 撤下目录项后的断电或写入失败仍可能留下未回收的簇。[验证入口](TESTING.md#qemu-原生程序和可写-fat32)

## 53. Heed 代码页与 EntropyView

- HEXEDIT 的字符列使用原版 Heed 字库显示 CP866、CP1251 和 KOI8-R 的高位字节。反引号在 CP866 与 CP1251 间切换，波浪号进入 KOI8-R，再按一次回到之前的代码页。切换只改变显示，编辑和保存继续按原始字节处理。
- 原版 EntropyView 按 256 种字节值统计文件，并以 `7 × log₂(计数)` 绘制柱高。原生版将文件分块读完，用 64 位计数保留该直方图，并显示总字节数。可在 Run 输入 `entropyv /路径`，也可按 F3 输入路径。读取失败时保留上一份图。
- QEMU 逐像素核对了三套高位字形、代码页切回、EntropyView 的柱高、总字节数、读取错误和空文件。原有 Heed 写盘和 Diff Tool 对齐用例也通过。[验证入口](TESTING.md)

## 54. KRuler、Mousepos 与小尺寸窗口

- KRuler 按原版以 5 像素间隔交替绘制长短刻线，保留黄色背景和 360 像素宽度。Mousepos 置顶显示全局坐标、鼠标下的窗口 PID 和相对窗口外框的坐标。两者可从 Run 输入 `kruler` 或 `mousepos` 启动。
- 原生系统调用 13 子功能 31 允许进程设置自身窗口的位置、尺寸和置顶标志。客户区宽度为 128 至 640 像素，高度为 1 至 320 像素。合成、拖动和输入命中使用实际尺寸，最大化按客户区比例缩放。
- 子功能 32 查询同一个屏幕位置的坐标、窗口所有者和窗口内坐标。窗口命中与点击共享实现，按绘制层次查找，桌面或菜单返回 PID 0。[验证入口](TESTING.md#qemu-屏幕工具和小尺寸窗口)

## 55. 菜单选择与 Pipet 屏幕取色

- 原版菜单在指针移动到当前面板的行时高亮该行，父面板保留已打开的分支。64 位菜单也可用上下方向键循环选择，回车执行或进入子菜单，右方向键打开子菜单，左方向键或 Esc 返回上一级。
- **Graphics → Pipet** 以置顶小窗口显示原版的 7×7 取样格。点击桌面冻结样本，点击格子可改选其中一个像素。P 重新取样，C 和 R 分别复制六位十六进制色值及三组补零的十进制分量。
- 原生系统调用 13 子功能 33 返回鼠标附近的正方形像素和最近的左键按下记录。取样采用按下时的坐标，读取时用鼠标指针下保存的像素补全结果。屏幕边缘将整个取样格移入桌面范围。[验证入口](TESTING.md#qemu-菜单选择与-pipet)

## 56. Palitra 与桌面背景合成

- **Graphics → Palitra** 提供原版六套调色板、主副色、RGBA 滑块、交换颜色和桌面取色。主副色可分别用鼠标左键和右键选取。Run 的 `N` 模式可指定初始色，`H` 和 `B` 分别在后台应用渐变和噪点背景。
- 渐变、噪点、棋盘和丝纹通过系统调用 13 子功能 34 更新桌面背景。原生调用接受 BGRX 平铺图块或 2×2 渐变角点。窗口、任务栏和带透明度的快捷方式继续由桌面合成。首次设置背景时才从内核堆分配工作缓冲，后续更新复用缓冲。
- 背景恢复及 `D` 模式标题见第 57 节。[验证入口](TESTING.md#qemu-palitra-与桌面背景)

## 57. Palitra 背景跨重启恢复

- 原版由 `system.ini` 记录背景程序与参数。原生系统用启动 FAT32 卷上的 `/K64BG.BIN` 保存模式、尺寸和 BGRX 图块，重启时由桌面校验并恢复。噪点图块也逐像素保留。记录不存在或尺寸、长度校验失败时使用内置墙纸。
- 系统调用 13 子功能 34 的 `BACKGROUND_PERSIST` 标志请求保存。写入沿用 FAT32 暂存发布流程。写入失败时当前会话仍显示新背景，窗口显示应用或保存失败提示。跨重启恢复需要保留同一可写镜像。
- Palitra 的 `D` 模式显示原版 `Hidden` 标题。系统调用 13 子功能 35 可修改自身窗口标题，长度为 0 时恢复启动标题。[验证入口](TESTING.md#qemu-palitra-与桌面背景)

## 58. Kolibri Image Viewer

- **Graphics → Kolibri Image Viewer** 打开 BMP 和二进制 PGM、PPM。可用 F3 输入路径，也可在 Run 输入 `kiv /路径`。支持带调色板的 1、4、8 位 BMP、未压缩的 24、32 位 BMP，以及每通道最多 16 位的 PGM、PPM。图像按行读取，单边最多 8192 像素。
- 左右键按文件名在同目录循环浏览。F 切换适应窗口和 1:1，原尺寸下方向键平移，Page Up 和 Page Down 继续浏览。H 和 V 翻转，S 播放幻灯片，F11 全屏查看。
- W 把当前图像拉伸为墙纸。启动参数 `\T /路径` 和 `\S /路径` 可后台平铺或拉伸。背景保存在 FAT32 启动卷。平铺保留最多 256×256 像素的原图块，拉伸使用最多 256×256 像素的采样图块。
- JPEG 和 XBM 见 §184，其他图像格式仍按原版清单逐项移植。PNG、GIF、TGA、Netpbm P1 至 P6、ICO、CUR、PCX、WBMP、旋转、另存及裁剪见第 59 至 67 节。[验证入口](TESTING.md#qemu-kolibri-image-viewer)

## 59. KIV 原生 PNG 解码

- KIV 按行解码非交错 PNG，支持灰度、RGB、索引色以及带透明度的灰度和 RGB。支持这些色型各自允许的 1、2、4、8 或 16 位采样深度。16 位颜色取高字节，透明像素合成到黑色底。Adam7 交错见 §178。动画帧播放仍待移植。
- 解码器逐块校验 CRC、连接连续 IDAT 并验证 zlib 的 Adler-32。支持存储块、固定和动态 Huffman 编码，并重建 PNG 的五种行滤波。校验通过后才切换当前文件。垂直翻转时逆序绘制输出行，使文件继续按原顺序解码。全屏接口增加自底向上的连续批次上传。[PNG 规范](https://www.w3.org/TR/png/) · [RFC 1950](https://www.rfc-editor.org/info/rfc1950/) · [RFC 1951](https://www.rfc-editor.org/info/rfc1951/)
- `.PNG` 参与同目录浏览，可使用现有全屏、适应窗口、平移与墙纸入口。[验证入口](TESTING.md#qemu-kiv-png)

## 60. KIV 原生 GIF 与进程工作区

- KIV 可打开 GIF87a 和 GIF89a，包括交错图像、局部与全局调色板以及透明像素。LZW 解码器跨子块读取 3 至 12 位码，支持字典满后继续解码。动画按帧延迟、有限或无限循环及背景清除和上一画面恢复方式合成。窗口和全屏均可播放。[GIF89a 规范](https://www.w3.org/Graphics/GIF/spec-gif89a.txt)
- 原生系统调用 13 子功能 36 在既有代码与数据之间按需分配私有读写工作区。页面不可执行，进程退出时归还。GIF 用它保存逻辑画布及还原画布，当前画布上限见第 62 节，可覆盖 640×480。首帧校验失败时保留当前图，后续损坏帧会停止播放。[验证入口](TESTING.md#qemu-kiv-gif)

## 61. KIV 旋转与 BMP 另存

- 工具栏的 CCW 和 CW 按钮或 L、R 键将当前图像逆时针或顺时针旋转 90°，可与水平、垂直翻转组合。全屏、墙纸及 GIF 动画使用旋转后的像素。GIF 旋转需同时容纳合成和恢复画布，当前像素上限见第 62 节。
- Save 按钮或 F2 将当前图像或 GIF 当前帧按完整尺寸另存为 32 位 BMP。编码按行写入 FAT32 暂存事务，成功后发布新文件。已存在的目标保持原样，写入失败时撤销暂存。[验证入口](TESTING.md#qemu-kiv-图像编辑)

## 62. KIV 选区裁剪与原生程序加载

- 在图像上拖动鼠标框选，再按 C、回车或点 Crop 应用。Esc 取消选区。裁剪后的视图可继续旋转、翻转、全屏、设为墙纸或另存 BMP。GIF 在选区确认后继续播放。
- 普通内核的原生程序代码区从 16 KiB 扩到 64 KiB。私有工作区容量调整为 1,984 KiB，KIV 静态图旋转、GIF 画布、GIF 旋转的像素上限分别为 677,205、338,602 和 225,735。
- QEMU 定向验证了选区边界、取消、重复裁剪、与旋转和翻转组合、BMP 另存及全屏。BMP、PNM、PNG、GIF 和普通桌面多窗口用例也通过。[验证入口](TESTING.md#qemu-kiv-图像编辑)

## 63. KIV 原生 TGA 解码

- KIV 可打开未压缩及 RLE 的真彩图、索引色和灰度 TGA。支持 15/16 位 BGR555、24/32 位 BGR、8/16 位灰度和最多 256 项的色表。按头部描述处理图像的水平和垂直方向。真彩和灰度像素带有效透明度时合成到黑色底。交错行仍待支持。
- 载入前检查数据长度、RLE 包和色表索引。按扫描行记录压缩包偏移，可以在原尺寸平移、翻转和旋转时按需读行。TGA 文件参与同目录浏览，读取失败时保留当前图像。
- QEMU 用例覆盖 BGR555、灰度透明度、非零色表起点、从右下角存储、跨行 RLE、输入缓冲换页和损坏文件。测试也验证了 TGA 旋转后的像素及打开坏文件后对旧图进行翻转。[验证入口](TESTING.md#qemu-kolibri-image-viewer)

## 64. KIV 原生 Netpbm P1 至 P6

- 在已有二进制 PGM、PPM 的基础上，加入 ASCII 和二进制 PBM，以及 ASCII PGM、PPM。PBM 按最高位在前读取并忽略行末填充。PGM、PPM 按声明的最大值缩放，支持每通道最多 16 位。
- ASCII 解码先校验所需样本，再按扫描行索引读取，长注释和数字可跨输入缓冲。与 TGA 共用文件缓冲和两套扫描行索引。截断文件或非法样本不会替换当前图像。
- `.PBM` 参与同目录浏览。用例覆盖二进制头与光栅的分隔、ASCII 反向读行、翻转、全屏和旋转。[验证入口](TESTING.md#qemu-kolibri-image-viewer)

## 65. KIV 另存 PNG、PGM 和 RAW

- F2 和 Save 支持原版界面列出的 BMP、PNG、PGM 和 RAW。按路径扩展名选格式，省略扩展名仍输出 BMP。新文件沿用 FAT32 暂存提交，已有文件保持原样。
- 输出采用裁剪、翻转和旋转后的全分辨率画面。PNG 以 RGB8 和 DEFLATE 存储块输出，沿用查看器将透明像素合成到黑底的规则。PGM 输出 P5，按 Rec. 601 权重将彩色像素转为 8 位灰度。RAW 逐行输出紧凑 RGB24 字节，和原版一样没有文件头。
- 对垂直翻转且尚未旋转的 PNG，另存为需要自顶向下写入的格式时，复用壁纸缓冲按条带正向解码，再反序写入。QEMU 用例通过独立解码器或字节比对核对四种格式，并验证宽度上限、拒绝未知扩展名和写入后重新打开。[验证入口](TESTING.md#qemu-kiv-图像编辑)

## 66. KIV 原生 ICO 与 CUR

- 多条目图标按原版方式从左到右拼成一幅图，顶部对齐，条目间隔一个像素。合成结果可翻转、旋转、裁剪、全屏或另存。ICO 和 CUR 参与目录浏览。
- 支持旧式位图核心头、Windows DIB 的 1、4、8、16、24、32 位无压缩像素及 16、32 位位域。AND 遮罩和有效 Alpha 通道合成到白底。嵌入 PNG 使用同一套原生解码器，读取范围限制在各自条目内。
- 损坏条目会跳过，全部无效时保留旧图。单个条目最大 256×256，横向拼图宽度最多 8192，条目最多 1024。DIB 的 RLE 压缩仍待支持。
- QEMU 用例核对混合尺寸拼图、多个嵌入 PNG 的偏移、透明度、RGB565、ICO 和 CUR 的相邻浏览、旋转及损坏文件后的旧图。[验证入口](TESTING.md#qemu-kiv-图像编辑)

## 67. KIV 原生 PCX 与 WBMP

- PCX 支持 1、2、4 位打包像素，最多四个 1 位索引平面，8 位索引或灰度，以及三平面 RGB。使用每平面声明的行跨度，支持未压缩像素和 PCX RLE。调色板支持头部色表和文件末尾的 256 色表。单色图使用黑白，无色表的旧版低位深彩色图使用默认 EGA 色表。[ZSoft PCX 技术参考](https://www.neperos.com/article/rntibjd550e697a4)
- RLE 可在同一行内跨平面，解码器会拒绝跨行、零长度、截断或读入尾部色表的包。逐行索引在整张图校验后安装，使翻转和编辑可以随机读行。
- 支持 WBMP Type 0 的多字节像素尺寸、每行末尾填充及黑白位序。PCX 和 WBMP 均参与同目录浏览，打开失败时保留旧图。[WAP Type 0 规范](https://www.openmobilealliance.org/release/Browsing/V2_1-20021101-C/WAP-237-WAEMT-20010515-a.pdf#page=11)
- QEMU 用例核对 RGB 平面、索引和灰度色表、缓存边界上的 RLE 包、非法包后反向读取旧图、单像素 WBMP 及多字节宽度。[验证入口](TESTING.md#qemu-kolibri-image-viewer)

## 68. 原生 Unarchiver Unz

- 英文桌面从 **Data processing → Unarchiver Unz** 启动，也可在 Run 输入 `unz /路径.zip`。F3 打开 ZIP，F4 选择已有的 FAT32 目标目录，F2 解包选中条目，F5 按列表顺序解包整包。方向键、翻页和鼠标可选择条目。
- 支持单卷 ZIP 的 Store 和 DEFLATE，包括延后记录尺寸的成员、空文件、嵌套目录及 ASCII 或标记为 UTF-8 的名称。KIV 和 Unz 共用原生 DEFLATE 核心，分别处理 zlib 封装和 ZIP 原始流。[PKWARE ZIP 文件格式规范](https://pkware.cachefly.net/webdocs/casestudies/APPNOTE.TXT)
- 输出文件在校验解压尺寸和 CRC32 后才由 FAT32 提交，已有文件保持原样。批量操作遇到错误会停止，已经提交的文件会保留。归档内路径仅在选定目标内解析，符号链接等特殊文件类型会被拒绝。
- 当前最多索引 2048 个成员，目标完整路径最多 127 字节。原版命令行批处理见第 69 节。ZIP 文件名编码见第 71 节。7z 及共享内存接口仍待移植。ZIP64 见第 70 节。多卷和加密成员仍待支持。[验证入口](TESTING.md#qemu-unarchiver-unz)

## 69. Unz 命令行批处理

- 支持 `unz -h -o /目标目录 -f "成员 文件.txt" -f 子目录/文件 /归档.zip`。最后一个参数是归档路径。双引号可包住含空格的路径。一次 `-f` 也可列出多个成员，重复请求同一成员只解包一次。
- `-o` 指向已有目录。省略时使用归档旁的同名目录，去掉扩展名，在第一次实际解包时创建。带选择条件的批处理先校验全部成员。打开窗口时可看到这些选择，F5 应用该子集。
- `-h` 直接批处理并退出，Shell 可读取退出状态。0 表示成功，1 表示打开归档、选择或解包失败，2 表示参数无效。参数总长沿用原生启动 ABI 的 127 字节上限。[验证入口](TESTING.md#qemu-unarchiver-unz)

## 70. Unz 单卷 ZIP64

- 读取 ZIP64 目录结束记录和定位器，也支持只有成员本地头使用 ZIP64 尺寸的归档。成员的 64 位大小、头部偏移和起始磁盘按扩展字段顺序解析。归档和解包后的单个文件仍受 FAT32 的 4 GiB 减 1 字节限制，索引最多 2048 个成员。[PKWARE ZIP 文件格式规范](https://pkware.cachefly.net/webdocs/casestudies/APPNOTE.TXT)
- 带延后尺寸标记的成员在写入前核对数据描述符的 CRC 及压缩前后尺寸。传统和 ZIP64 描述符均支持可选签名。解压完成后仍校验实际字节数和 CRC，再提交文件。
- 夹具覆盖携带最大长度注释的 ZIP64、仅本地头使用 ZIP64、偏移单独扩展时的无签名宽描述符、超出 FAT32 上限、扩展字段截断、多卷标记和不匹配的数据描述符。[验证入口](TESTING.md#qemu-unarchiver-unz)

## 71. Unz ZIP 文件名编码

- ZIP 文件名按 UTF-8 标志、有效的 Info-ZIP Unicode Path 扩展、CP437 的顺序解码。Unicode Path 扩展须有有效版本、匹配原始名称的 CRC 和合法 UTF-8。扩展失效时使用原始名称。解包仍逐字节比对本地头和中央目录的原始名称。[PKWARE ZIP 文件格式规范 §4.6.9](https://pkware.cachefly.net/webdocs/casestudies/APPNOTE.TXT)
- 列表、`-f` 和解包目标使用解码后的名称。FAT32 保存相应的 VFAT 长文件名。UTF-8 无效或名称超出缓冲时会显示不可用，提取该成员会失败。列表使用已有 Unicode 字形，字体未收录的字符显示为问号。其他旧 OEM 代码页的选择仍待实现。
- 用例核对 CP437 双字节和三字节转换、ZIP UTF-8 标志、Unicode Path 及 CRC 失效回退，顺带检查实际 VFAT 长文件名和西文、西里尔字形。[验证入口](TESTING.md#qemu-unarchiver-unz)

## 72. 原生 MyKey 与桌面全局快捷键

- 从 **System → Hotkeys** 打开。选一行后按 F1 捕获按键或 Ctrl、Alt、Shift 组合，F2 填写原生程序绝对路径，F3 填写启动参数，F4 保存并立即应用。Delete 清除一行，F5 重新读取当前生效配置。左右修饰键和键名显示见第 73 节，绑定容量见第 75 节。
- PS/2 与 USB 共用的输入解码器在首次按下时匹配，全局快捷键的主键、重复及释放不会传给前台应用。启动由桌面循环处理。捕获状态只在编辑器有焦点时生效。有键盘指针回退时，Alt 加方向键及 Alt+Enter 继续控制指针。
- FAT32 上的 `/MYKEY.DAT` 保存原生表，启动时校验后恢复。重复组合会拒绝提交并保留当前绑定。原版 INI 导入及用户自定义绑定名称见第 74 节。
- QEMU 验证了桌面菜单、配置写入、重复绑定拒绝、应用有焦点时启动带参数程序，以及使用纯 USB 键盘的冷启动恢复和删除。[验证入口](TESTING.md#qemu-mykey-全局快捷键)

## 73. MyKey 左右修饰键与键名

- F1 捕获精确的左右 Ctrl、Alt、Shift。F6 捕获同组修饰键任一侧都可使用的组合。精确绑定优先于同一个键的任一侧绑定。以前保存的 `/MYKEY.DAT` 继续按任一侧匹配。
- 常用字母、数字、标点、功能键、方向键和小键盘按键显示键名。未知键继续显示 Set 1 扫描码。列表使用美式键位名称。
- QEMU 用例覆盖在同一个键上分别绑定左右 Ctrl、精确绑定优先、任一侧回退、旧磁盘配置恢复、纯 USB 冷启动及清除。[验证入口](TESTING.md#qemu-mykey-全局快捷键)

## 74. MyKey 自定义名称与原版 INI 导入

- F7 可为选中快捷键输入名称，留空时列表显示程序路径。选中行下方同时显示完整路径和参数。原生配置升级为 `KHK2`，保留原有绑定字段并增加 12 个名称。启动仍能读取此前生成的 `KHK1` 文件。
- F8 读取 `/MYKEY.INI` 或指定文件。按原版 `[main]` 和 `[hotkeyN]` 的序号读取名称、十进制扫描码、左右修饰键、程序和参数。已移植的文件管理器入口可映射到 Files。导入跳过重复组合以及找不到原生程序的条目，只保留前 12 条可用绑定。
- 导入结果会替换编辑器中待保存的配置，F4 保存并应用。没有可用条目或文件无法读取时，保留编辑器中的现有内容。当前接受 ASCII 和 UTF-8 文本，名称上限为 31 字节。15 条容量与 OEM 编码转换见第 75 节。
- QEMU 定向验证通过了名称保存、旧格式导入、F4 提交后按左右 Ctrl 分别启动程序、纯 USB 冷启动恢复，以及旧 `KHK1` 磁盘配置恢复。[验证入口](TESTING.md#qemu-mykey-全局快捷键)

## 75. MyKey 15 条绑定与 CP866 配置

- 原生表扩展为原版的 15 条。方向键在列表中滚动，Home 和 End 跳转到首末条。新格式 `KHK3` 保留扩容前的原生 `KHK1` 和 `KHK2` 配置读取能力。旧版原生编辑器仍通过原有系统调用操作前 12 条。
- F8 导入时校验 UTF-8，带 BOM 的文件按 UTF-8 读取，无 BOM 且 UTF-8 校验失败时按 CP866 转换整份配置。名称、参数和路径统一转成 UTF-8。名称字段扩至 96 字节，可保存原版编辑器输入的 31 个 CP866 字符。程序路径和参数仍各受原生 127 字节上限约束。
- QEMU 定向用例涵盖 16 条配置取前 15 条、第 15 条编辑与启动、CP866 名称和参数，以及既有原生配置恢复。用原版随附的 `mykey.ini` 实测导入 3 条文件管理器快捷键，跳过 4 条当前无目标程序的配置。Unz 的文件名用例也复验了共享的 UTF-8 校验代码。[验证入口](TESTING.md#qemu-mykey-全局快捷键)

## 76. 原生 Debug Board 与系统消息缓冲

- **Development → Debug Board** 启动原生程序。默认显示应用消息，Tab、空格或单击顶部切换内核消息，Page Up 和 Page Down 翻页，End 回到最新消息。桌面 **DBGBOARD** 快捷方式见第 245 节。
- 系统调用 13 子功能 38 和 39 读取诊断快照和写入应用消息。内核保留最近 8192 个带来源的字节，回绕后按时间顺序读取。内核的 COM1 消息同时进入缓冲，应用可一次写入最多 1024 字节。
- Debug Board 自动把近期内容保存到 `/BOARDLOG.TXT`，也可给程序传入另一个路径。F4 立即保存，F2 保存后用 Tinypad 打开。日志正文保留原始字节。CP866 字形和窗口布局见第 77 节。
- QEMU 定向验证通过了双消息页、无 COM1 启动时的内核日志、回绕后逐字节核对 FAT32 日志、F2 打开 Tinypad，以及从原版 MyKey 配置导入 System Message Board 后通过左 Alt+S 启动原生程序。[验证入口](TESTING.md#qemu-debug-board)

## 77. Debug Board 的原版小字库与纵向窗口

- Debug Board 使用原版 6×9 CP866 字库，按 10 像素行距显示 45 行。399×495 客户区靠桌面右上方放置。单击 User 或 Kernel 按钮、按 Tab 或空格均可切换消息来源。
- 每行保留 80 个字符。超长行延续原版的末列覆盖行为，直到遇到换行。左右方向键可查看被窗口宽度遮住的列。保存文件时保留全部原始字节。
- 原生窗口定位调用现在按实际像素数校验进程的窗口缓冲容量，可容纳较窄的纵向窗口。本阶段单个窗口受 204800 像素、桌面可用区域及 BLIT 坐标范围约束。
- Tinypad 可打开从 Debug Board 保存的 CP866 文本，使用原版 8×16 字形显示高位字节。插入 ASCII 字符再保存时保留已有的 CP866 字节，原生编辑缓冲上限为 8 KiB。
- QEMU 在有、无 COM1 两种配置下通过上述用例，核对了字形、分页、末列覆盖和 Tinypad 另存文件。另行复验了标尺窗口的拖动、最大化、还原和最小化。[验证入口](TESTING.md#qemu-debug-board)

## 78. Plasma 和 UnvWater 二维演示

- 从英文开始菜单的 `2D Demos` 可启动两个原生程序。Plasma 在 640×400 客户区叠加两个方向的正弦纹理，通过轮换 255 项调色板产生动画。UnvWater 在 590×400 客户区从左上角的扰动开始，按原版顺序就地更新 3×3 邻域，显示蓝色波纹。两者均支持 Esc 和标题栏关闭。
- 每个任务的窗口缓冲容量增加至 256000 像素。11 个进程槽合计多占约 2.15 MiB，默认客户区仍为 640×320。演示共用索引色转 BGRX 的显示循环。当前最大化由合成器等比缩放画面，原版拖动窗口边缘后按新客户区重算纹理的行为仍待移植。
- 集中回归覆盖 10 组宿主模块、7 组辅助检查。修正应用测试夹具遗漏的公共接口、FAT32 参考模型及 READDIR 对齐夹具后，失败项均已复验通过。4 组 QEMU 桌面回归通过，覆盖新演示、经典桌面、Debug Board 和紧凑窗口操作。[演示用例](TESTING.md#qemu-二维演示)

## 79. MoveBack 和 Tube 二维演示

- MoveBack 在 590×400 客户区显示 64 级灰度纹理。按照原版的 256 项正弦表，横向和纵向以 2:1 的相位步长移动异或图案。按 Esc 可退出。
- Tube 在 590×390 客户区用 x87 计算两次空间旋转和柱面纹理坐标，按有符号字节衰减上一帧，保留原版的蓝绿色拖影。按任意键或点击关闭按钮退出。
- 两者复用现有原生窗口和索引色显示接口。最大化沿用窗口合成器的等比缩放。QEMU 已验证四个演示均能从原版英文菜单启动并正常退出。新演示各取至少两幅不同画面，与独立计算的纹理采样值核对通过。[演示用例](TESTING.md#qemu-二维演示)

## 80. 二维演示菜单与首批三维演示

- Tinyfrac 保留了 16 位定点 Mandelbrot 计算、方向键平移、加减号缩放、R/G/B 选色、O/I 调色循环和 W 平铺桌布。Firework 使用 150 个定点粒子、饱和衰减与原版按八像素就地模糊。TranTest 每批画 100 个随机三角形。
- Web 与 Spiral 使用 1024×768 独占全屏。Web 绘制圆周两组端点间的白色线段。Spiral 按 72.5° 转向描绘 710 条逐渐加长的彩线，然后循环色相。普通菜单启动和退出已验收。空闲屏保的启动和重新计时见第 82 节。
- Eyes 使用原版 30×30 灰度素材，两个瞳孔追踪桌面坐标，点击眼睛可退出。为了保留统一的窗口按钮，64 位版采用有标题栏的小窗口，外轮廓仍与原版异形窗口有差异。
- Buddhabrot 使用原版固定种子、单精度逃逸轨迹和 1 亿个样本。先显示预览，最终按原版公式归一化蓝色通道，F8 拉伸为桌布。Cube 使用原版顶点、面索引、定点旋转及鼠标纵向深度控制，Waved area 使用原版投影绘制旋转波面。
- 大于 256000 像素的客户区按需借用独立缓冲，窗口缩小或关闭后缓冲可供其他窗口复用。最大面积为 360000 像素。桌布服务可平铺或拉伸至多 600×600 的图像。新增查询当前客户区屏幕位置和显示尺寸的系统调用，供拖动及最大化后的指针换算使用。

## 81. 开发菜单的 Example.asm

- Example.asm 入口把示例源码路径传给 Tinypad。FAT32 镜像同时提供可编辑的原生源码 `/EXAMPLE.ASM` 和使用项目 fasm2 构建的 `/PROGRAMS/EXAMPLE.BIN`。示例可单独编译，包含原版英文提示和 6×9 字形。

## 82. 三维演示、迷宫与空闲屏保

- Crown 使用原版 11 组 x87 点阵、6144 个点和灰度深度着色，在 480×480 区域旋转，每 1024 帧切换图形。Ray tracing 在 500×500 客户区投射光线，显示旋转的球体、六个光源和带纹理的平面。两者在 QEMU 中均已检查画面变化和退出。
- Labyrinth 使用 FREE3D 的 32×32 关卡、八张原版贴图和定点射线步进。键盘方向键和客户区鼠标均可行走或旋转，遇墙停止。QEMU 对照独立模型核对贴图取样、距离明暗、转动、行走和碰撞。
- 桌面读取 FAT32 上的 `/SETTINGS/SYSTEM.INI`。默认空闲 10 分钟后带 `@ss` 启动 Spiral。支持 Crown、Web、Spiral 的原版路径及原生程序路径。一次有效键鼠输入重置计时，屏保退出后重新读取配置并开始下一轮。QEMU 使用一分钟配置连续触发 Web 两次，分别以单像素鼠标移动和普通按键唤醒。
- Debug Board 的探针循环 16 次在 600×600 和 128×64 之间切换，验证大窗口缓冲回收复用。前一批集中宿主回归的 10 组模块和 7 组辅助检查全部通过。
- [桌面与应用交互验证](TESTING.md#qemu-二维演示)

## 83. Toy Piano、Game 15 和 Game Center

- 多媒体菜单的 Toy Piano 保留原版两排彩键、256 字节的 `/PROGRAMS/PIANO.MAP`、鼠标黑白键和 Shift 升四个八度。Esc 打开独立帮助窗口。PC 蜂鸣器驱动在 `kernel/drivers/audio/` 管理 PIT 通道 2，使用原版音符分频表和 100 Hz 时钟结束定长音符。QEMU 的 WAV 输出已测到键盘 C、Shift-C 和鼠标点击的升 C。macOS 桌面启动命令加 `--speaker-audio coreaudio` 即可试听。
- Game 15 可从桌面上的「15」启动。支持原版三种目标排列、400 次合法滑动洗牌、方向键、点击移动、步数和完成锁定。QEMU 已实玩从移动到复原并切换题目。
- 原版 Game Center 启动器把 `/sys/settings/games.ini` 传给 System Panel。原生菜单也复用 System Panel，从 FAT32 的 `/SETTINGS/GAMES.INI` 读取栏目、名称、图标、程序路径及参数。随盘配置包含四组共 56 项，Game 15 和 Flood-it 已接入。QEMU 已分别从原版列表启动游戏、从自定义配置带参数启动 Tinypad，也复验了普通 System Panel。
- 普通窗口宽度可达虚拟桌面宽度，仍按实际像素面积和桌面可用位置校验。Toy Piano 的 720 像素键盘和 Game Center 的 750 像素客户区均使用此接口。

## 84. Flood-it 和大棋盘窗口

- 移植了原版六色棋盘、Q/W/E 和 A/S/D 换色、F2 重开、F1 帮助、25 回合的小棋盘与 50 回合的大棋盘。可从原版桌面快捷方式或 Game Center 的 Logical 组启动。
- 大棋盘为 28×28 格。用户程序按行上传，不必分配整幅 820×682 像素画面。内核按三种容量复用窗口缓冲，支持最大 1024×684 的普通客户区。切换尺寸时先取得新缓冲，再释放旧缓冲。
- QEMU 根据截图计算连通区域，校验一次点击的精确边界，然后实际走到失败和胜利两种结局，再切换到大棋盘并打开帮助。Debug Board 的探针在三种窗口容量之间循环 16 次。

## 85. Gears

Gears 以原版三个齿轮的轮齿、尺寸、材质和光照参数生成网格，使用原生软件光栅化和深度缓冲绘制。QEMU 检查覆盖三个齿轮的色阶、联动、暂停、方向键旋转和缩放。该程序使用自己的绘图代码，通用 TinyGL 接口仍待移植。

## 86. View3DS、模型关联和 MineSweeper

View3DS 从 FAT32 读取原版房屋的未压缩 3DS 文件。支持多对象 3DS、3D Studio ASC、文本及二进制 STL，按对象重定位顶点索引。原生查看器提供 512×512 视区、平面着色、Gouraud 着色、点、线框、旋转、移动、缩放、背面剔除、镜像、坐标轴交换和模糊。Files 中用 Enter 或双击模型可直接打开，F3 仍能查看原始字节。单文件上限为 512 KiB，最多 8192 个顶点及 16384 个面。原版的纹理、光线投影、玻璃效果和顶点编辑器仍待实现。

MineSweeper 支持原版三种尺寸与雷数、首次点击保护、右键三态标记、双键翻开周围格子、计时和自动标旗。QEMU 在首次落子后存档，分别实玩失败与胜利，并根据揭晓的雷位独立核对所有数字。原版 Mine 桌面快捷方式和 Game Center 共用此程序。

## 87. Pong、Pong3、Gomoku 和 Just Clicks

- 原版桌面上名为「PONG」的图标启动 Pong3。方向键移动球拍，空格触发重力区，下方球拍由电脑控制。Game Center 另有独立的双人 Pong v1.1，以 Q/A 和上下键控制两侧球拍，先到 20 分获胜。两款游戏均使用原版精灵。
- Gomoku 保留 19×19 棋盘、原版 X/O 字形、手动对电脑、自动对局和红色胜线。电脑对四个方向的 1020 个五格区段评分。QEMU 独立计算选点分数，并核对自动对局结束时的五格胜线。
- Just Clicks 提供 9×9、12×12、16×16 三档棋盘与原版五色图块。点击同色相邻块后，上方图块下落，空列向左合并。F2 重新开局。

## 88. Sudoku

原生数独保留原版的九宫格、位图数字、十级出题、计时、手工录题、检查和求解。打开、保存题目与保存答案使用独立的文件名窗口，通过进程消息传递结果。在 FAT32 上按原版九行数字和 `#` 格式读写。QEMU 用已知题面检验唯一解，并读取实际保存的两份文件核对内容。

## 89. 关机菜单、RDsave 与跨设备 FAT32 卷

- 「Shut down」读取原版 254×155 图形。QEMU 实测关机、取消和冷重启，重启后重新进入桌面。EFI 加载器传递 ACPI 根指针，平台驱动检查内存范围、校验和及寄存器描述。关机已验证于 QEMU PC，通用 AML 关机、原版的单独重载内核及实机关机尚待完成。
- 「Save」打开 RDsave。RAM 盘启动时保留启动卷编号，再探测一块 VirtIO 或 USB 存储设备，最多挂载四个 FAT32 卷。Files 支持在这些卷间操作，HDD Info 可用 F6 切换设备。
- RDsave 按块保存 EFI 加载的完整 RAM 镜像，检查源盘写入代数，成功后才发布目标文件。QEMU 将 35,651,584 字节镜像保存到另一块 FAT32 盘，由宿主逐字节核对。程序也能从原版桌面快捷方式与 System 菜单启动。

## 90. Lights 与 Memory Blocks

Game Center 的 Lights 使用原版 5×5 灯阵、颜色和胜利条件。Memory Blocks 包含原版 30 张索引图和调色板，60 张牌成对分布，选择第三张时结算上一对，F2 可以重新发牌。

## 91. 2048、RtfRead 与 Red Square

- 2048 支持四向合并、计分、最高分和原版 72 字节存档。从 Game Center 启动实测合并顺序、分数和关窗后的棋盘恢复。
- RtfRead 使用原版 LITT 矢量字体，在 Other 菜单或 Files 打开 RTF。支持段落对齐、字体大小、粗体、斜体、下划线、颜色、滚动、缩放和原版俄文帮助。QEMU 按字形像素核对 CP1251 和 Unicode 西里尔字母。单份文件上限 256 KiB，嵌入图片、表格和其他字体仍待支持。
- Red Square 使用原版 21 关的压缩数据、49×49 循环棋盘和红黑细胞演化规则。可用方向键移动红方块、空格推进一代、P 暂停、H 查看帮助。QEMU 将第一关手动移动和定时推进后的全部 2,401 格与独立模型比对。

## 92. Pipes 与 Magical Square

- Pipes 可从原版桌面图标或 Game Center 启动。沿用原版管道图集、旋转顺序、三档倒计时、水流速度与交叉管计分。QEMU 实玩困难档碰撞以及简单档接通终点并进入第二关。
- Magical Square 保留原版数字字模、2×2 至 10×10 棋盘、两位数输入和四边的行列合计。测试输入洛书、检查行列均为 15，并验证缩小再放大后原来的格子仍在。

## 93. FB2 Reader 与文件选择窗口

FB2 Reader 从原版桌面快捷方式、Other 菜单和 Files 的 `.fb2` 文件关联启动。Files 也可作为独立选择窗口，通过进程消息把选中的 UTF-8 路径交回调用者；RtfRead 的 File → Open 共用该窗口。

阅读器直接读取原版 KF 字体，以原版字宽和边缘平滑算法显示正文。支持 UTF-8、Windows-1251、XML 实体、目录、书籍描述、内部注释链接、页内历史、查找、字号与日夜配色。QEMU 实测目录与注释前后跳转、搜索、错误文件和原版字形。目前单份输入上限 640 KiB，正文上限 384 Ki 字符。内嵌插图、双栏、外部网址和跨进程阅读进度仍待补齐。

## 94. Graph 函数与折线绘制

Data processing 菜单和 Files 的 `.grf` 文件关联可启动原生 Graph。输入原版的四个坐标边界，再给出 `=表达式` 或按横坐标递增的点列，即可绘制曲线。编辑框支持光标定位与插删，Edit 按钮在 Tinypad 中打开当前文件，返回 Graph 后按 F5 重读。QEMU 用独立计算的坐标检验三角函数、定义域缺口、带逗号小数的插值及文件关联。当前单文件上限 128 KiB，最多 16,384 个数据点。

## 95. TCP 主动连接与 HTTPGet

Network → Clients → HTTPGet 可下载普通 HTTP 文件，支持 IPv4、DNS 主机名、自定义端口和目标路径。正文按 Content-Length、chunked 或连接关闭分段写入 FAT32，收齐后发布。下载失败或取消会释放暂存的簇并保留原文件。支持同协议相对或绝对重定向，最多跟随四次；HTTPS 仍待实现。

TCP 位于 `kernel/net/tcp.inc`，通过现有网卡驱动收发 IPv4 包。活动连接按需分配，握手、超时重传、按序交付、对端 MSS 和窗口、半关闭与退出回收均有实现。每条连接接收缓冲默认 8 KiB，窗口缩放协商成功后为 128 KiB，同时最多一个未获确认的发送段。选择确认与完整拥塞控制仍待实现。

QEMU 实际连接宿主回环 HTTP 服务，检查跨接收窗口的二进制文件、分块尾部、短响应回滚和错误状态。另用独立以太网对端核对 DNS、SYN/数据重传、部分确认、序号回绕和重复/乱序段，最终逐字节比对 FAT32 文件。

## 96. DocPack 与 CEdit

DocPack 使用原版三组按钮、英文快捷键和九份本地文档。桌面图标及 Documentation 菜单均能启动；在线资源缺少浏览器时可复制原网址。CEdit 从 Data processing 菜单、桌面图标、Files 文本关联或 DocPack 启动。文件原始字节可在 Files 中按 F3 预览。

编辑器保留原版工具栏图标、深色正文、行号和标签。支持四个标签、每份 320 KiB，处理 UTF-8、CP866 和三种行尾；可查找替换、跳行、书签、剪贴、撤销重做，并事务保存到 FAT32。QEMU 从原版系统调用手册跳到第 1500 行，另建标签编辑并核对保存字节。原版全部语言规则、主题配置与构建工具链尚待补齐。

## 97. Download Manager、跨设备复制与 USB 存储

原版 Network → Clients → Downloader 现在启动原生 `DL.BIN`。窗口、下载速度、进度、自动关闭、再次下载、打开文件和所在目录按原 C-- 下载器移植。`-i URL|路径` 用于后台写入指定路径；`-e`、`-eo` 分别在完成后退出、打开再退出。默认下载到首个 FAT32 卷的 `/Downloads`。自动命名使用最终响应的合法附件名或 URL 文件名；两个进程下载同名文件时，后提交者用同一条暂存链改名。ZIP 下载完成后交给原生 Unz 解压。7z 和 HTTPS 代理配置仍待支持。[32 位 C-- 源码](https://git.kolibrios.org/KolibriOS/cmm_apps/src/commit/d8a5b5d16d0b94a5c8103af1b562bc676172b529/downloader/dl.c)

USB 存储现在可与独立的 PS/2 键鼠共存。固件仍拥有 xHCI 且已有可用 PS/2 输入时保留固件控制。FAT32 写权限改按操作目标卷检查；跨物理设备复制时，由源设备读取每个扇区，目标设备分配并写入。此前在同一磁盘的两个分区之间测试不会暴露读错设备的问题。QEMU 已核对只读 USB 到 RAM 的文件和递归目录复制、拒绝反向写入和跨卷移动、并发命名冲突后的数据完整性，以及 TCP 零窗口恢复。

## 98. WebView 与 Welcome

原版英文开始菜单的 Welcome 直接把发行版自带的 HTML 交给 `WEBVIEW.BIN`。同一程序也从 WEBVIEW 桌面图标、Network → Clients 以及 Files 的 HTM/HTML 关联启动。首页、系统图标、字库和署名 PNG 均取自原发行版。文档按标签和可用宽度排版，支持标题、预格式文本、缩进、颜色、链接、锚点和简单表格，以及四个标签页、前进后退、搜索和 Files 打开对话框。[原版 WebView 源码](https://git.kolibrios.org/KolibriOS/cmm_apps/src/commit/d8a5b5d16d0b94a5c8103af1b562bc676172b529/browser/WebView.c)

浏览器通过 DNS/TCP 读取 HTTP 页面，并在后台逐个获取内嵌图片。PNG、JPEG 和 GIF 共用原生解码器，见 §194 和 §196。图片重定向保留文档本身的地址。QEMU 已对照原字库和署名图片检查实际屏幕像素，并从宿主测试站点打开重定向页面、页面内图片和相对链接。HTML 正文有 256 KiB 限制，单份网络图片最多 1 MiB。CSS 完整布局、表单提交、更多图片格式、缓存与 HTTPS 仍需补齐。

## 99. Snake、Tetris、Floppy Bird 与桌面游戏图标

桌面和 Game Center 均可启动这三个原生游戏。Snake 移植了经典棋盘、36 个障碍关卡、原版菜单与图案，支持反转、暂停、碰撞重生、速度与配色配置、缩放和独立的两套纪录。Tetris 1.62 使用原程序的 17×27 棋盘、七类方块及旋转表；每落定一块加 1 分，每消一行加 50 分。Floppy Bird 保留原版精灵、三个循环管道、重力和计分，1/2 选快慢，空格跳跃或重新开始。

桌面图标按英文发行版 `icon.ini` 逐个从 `icons32.png` 取图。QEMU 对 14 个游戏图标逐一检查了实际扫描输出。已更新 README 引用的开机截图。窗口位置现在覆盖底部任务栏上方的完整工作区；此前遗留的 32 像素顶部保留区会使原版 Tetris 在请求 y=25 时立即退出。已验证窗口最大化、应用间切换与五种宿主分辨率。游戏测试从真实快捷方式启动，完成了消行计分以及飞过管道、碰撞、重新开始等操作。

## 100. Sea War 与鼠标按键事件

Sea War 0.4 已接入桌面和 Game Center。可手动布置十艘舰船，左键竖放、右键横放，也可自动布舰。人机对局支持击中后继续射击、整舰击沉以及胜负判定。电脑仅从已公开的射击记录选择目标，优先沿受损舰船方向搜索。QEMU 已完成一整局，核对了边界和舰船间距、两种布舰方式、隐藏敌舰、交替射击和重新开局。独立的原版局域网程序 SW_LAN 尚未移植。

内核在完整的鼠标报告到达时记录三个按键的按下边沿、当时的按住组合、坐标和时刻。应用可通过 `EVENT_AUX_POINTER` 等待右键或中键；原有左键调用约定保留。Mine 也使用新事件，已验证右键标记和组合键开格。

## 101. MouseCfg 与滚轮输入

系统面板的 Mouse 打开原生 Mouse Configuration Utility 1.71。设置写入 FAT32 的 `/SETTINGS/SYSTEM.INI`，保留其他节。已从实际窗口验证三键、速度、灵敏度配置界面、双击间隔、NumLock 小键盘模拟、边缘环绕和重启后恢复。串口驱动独立位于 `kernel/drivers/input`，探测 COM2–4，跳过鼠标标识后的 PnP 描述，再解析移动和按键。QEMU 已验证串口三键及移动后点击设置项。

PS/2 在普通鼠标协议和 IntelliMouse 四字节报告之间协商。USB 驱动检查 HID 描述符中按钮、相对 X/Y 和滚轮的布局，匹配时启用报告协议，其余设备使用引导协议。窗口管理器把滚动步数和坐标交给光标下的客户区。鼠标面板会短暂点亮滚轮，WebView 支持双向滚页。两种输入设备均已通过 QEMU 验证。

## 102. Dino 与原生程序装载

Dino 已接入原版桌面快捷方式和 Game Center。移植保留原版 C 源码中的动画、碰撞框、计分、障碍物和精灵图。日常构建直接用项目的 fasm2 汇编；同步上游逻辑时可用 `tools/gen-dino.py` 从本地原版源码重新生成汇编。空格或上键跳跃，下键下蹲，碰撞后回车重开。QEMU 已核对起跳、落地入场、下蹲和松键、障碍碰撞、重开与最高分。

Dino 的程序镜像超过旧的 64 KiB 上限。装载器现在按每个文件的实际页数分配只读可执行页，上限为 2 MiB。可写工作区从镜像后面的页边界开始，小程序仍使用原工作区起点。原生 ABI 探针已执行位于 64 KiB 边界以外的函数，并检查工作区增长、越界拒绝和进程退出回收。

## 103. Telnet

Network → Clients → Telnet 打开原版布局的 80×25 控制台，可输入主机名或 IPv4 地址以及可选端口，默认端口为 23。连接使用原生 DNS 和 TCP。客户端按字节解析跨 TCP 分段的 IAC 命令，处理 ECHO 和 SUPPRESS-GO-AHEAD 协商，支持基本 ANSI 颜色与光标定位。对端关闭连接后返回提示符。QEMU 在宿主本地服务上核对了协商的实际回包、键盘输入、回车、文本颜色、光标位置和连接关闭。

## 104. FTP 客户端与进程内多条 TCP 连接

Network → Clients → FTP 启动原生 `FTPC.BIN`。独立的 TCP 句柄让同一进程同时持有控制和数据连接，进程退出时内核会回收两者。客户端支持域名和 IPv4、登录参数、二进制上传和下载、EPSV/PASV，以及 MLSD 和 Unix LIST 目录。下载收到数据 EOF 和服务器完成回复后才提交 FAT32 暂存文件。双栏窗口可浏览目录、筛选远端条目、建目录、删除、查看和复制会话日志。原版主动模式、独立 CLI 及 INI 落盘日志仍待移植。

QEMU 在宿主回环网络上验证了上传与下载的内容一致，覆盖 PASV、LIST 回退、覆盖确认、远端建目录和删除、筛选、日志和中途断开回滚。

## 105. Reversi 黑白棋

Game Center → Logical → Reversi 使用原版 C 源码的八方向翻子、走法评分和白方选点。窗口按原版绘制 40 像素方格、黑白方块棋子和实时比分。QEMU 从 Game Center 实际启动，在一局中核对黑白双方每一步翻子的结果，直至双方无棋可走，再用 New 还原开局。

## 106. Xonix 与 Kosilka

两个桌面图标和 Game Center 条目均已接入。Xonix 沿用原版 C++ 地图、敌人、占地算法、道具、关卡和高分文件格式。Kosilka 沿用原版七关、调色板、行走动画、撤销和重试，支持从程序目录读取可选的 `KOSLEVEL.PAK`。两款游戏共享原生键盘、绘图、计时和内存分配实现。C++ 初始化数据和构造函数表由 fasm2 汇编，运行时每个进程拥有独立的可写数据。

QEMU 实际启动两个桌面图标，验证 Xonix 的场地宽度、移动轨迹、暂停、继续和高分文件跨进程读写。Kosilka 验证了第一关全部 400 格、移动与撤销、耗尽机会重试和外部关卡包通关。

## 107. KPack 与进程私有堆

KPack 接入原版开始菜单和桌面图标。普通文件使用原版 LZMA 4.32 编码器，在无过滤、CALL/JMP 和条件跳转过滤三种格式中选择最短结果。解包时校验输入长度、输出大小和过滤表。程序先写入临时 FAT32 簇链，成功后才替换目标，可直接覆盖可写的输入文件。原版专用于 32 位内核的打包模式尚未移植。

新增的 `SYSTEM_HEAP_RESIZE` 按页扩缩每个进程的私有堆，单进程上限为 64 MiB。堆页可读写，禁止执行。Ring 3 探针覆盖跨页系统调用、缩容、释放后的指针、重新分配清零，以及父子进程同一虚拟地址的数据隔离。QEMU 中，宿主 LZMA 解码器还原了原生 KPack 输出，原生 KPack 解开了原版字体及两种带分支过滤的文件。损坏输入和只读目标均保留原文件。

## 108. C4 四子棋

Game Center 的 Logical 分组可启动 C4。界面使用原版红蓝 PCX 棋子，保留双人、八级电脑、键盘数字和鼠标落子。电脑沿用原版的列搜索顺序、位置评分、胜负估值和 Alpha-Beta 搜索。QEMU 核对了四级电脑应手、两张完整棋子位图、横竖斜线获胜、列满处理以及新局。

## 109. ANIMAGE 图形编辑器与图像剪贴板

桌面及 Graphics 菜单可以打开 ANIMAGE。初始画布为 640×400，菜单、工具栏和缩放图标沿用原版布局与素材。可绘制笔迹、线条、矩形、圆和椭圆，使用填充、喷绘、取色、选区、镜像、两步撤销与重做。支持 BMP 和 PNG 文件，PNG 编解码共用 KIV 的扫描行实现。画布单边最多 4096 像素，总计最多 2097152 像素。更多原版图像解码格式和工具专用鼠标光标仍待补齐。

系统剪贴板按需分配链式物理页，图像条目最多 8 MiB。ClipView 可按偏移读取当前显示的部分。文本、原始数据和已有的整项读取接口保留原约定。QEMU 中，ANIMAGE 完成整幅画布复制粘贴、BMP 和 PNG 读写及修改新建图像尺寸。宿主用 Pillow 将导出图像与预期像素独立比较。

## 110. 在桌面上用 fasm2 编译原生程序

开发菜单和桌面快捷方式可启动 Flat Assembler。构建时从 `FASM2_DIR` 指定的 fork 生成原生 x86-64 汇编引擎，并把同一份宏库放入 FAT32 的 `/FASM`。编译窗口可以修改源文件、输出名和工作目录，查看编译诊断，并直接运行生成的 K64APP01 程序。调试器和调试符号导出仍待移植。

QEMU 内编译的 `/EXAMPLE.ASM` 与宿主产物逐字节一致，生成的程序可启动。测试另行验证多槽长文件名 include、SIMD 指令、相对跳转、错误时保留旧输出及修正后重新编译。

## 111. APP+ 和附加系统目录

桌面 APP+ 读取原版 `/SETTINGS/APP_PLUS.INI`，用 600 像素宽的窗口和 73×71 像素单元格显示 Media、3D Tools and Demos、Misc 三组软件。缺少附加目录时可以直接打开面板，或者通过 Files 的文件夹选择器指定目录。QEMU 已验证原版图标、从面板启动 FTPC、手动选目录后通过 `/k` 和 `/kolibrios` 两种路径启动原生程序，以及带参数打开编辑器。独立 FAT32 卷的用例验证了自动发现目录和装载外部原生程序。

系统调用 13 的子功能 59 把这两个路径绑定到一个已经存在的 FAT32 目录，所有进程共享该绑定。显式卷号仍能访问底层物理路径。原生 ABI 测试覆盖两种别名之间复制文件，以及绑定失败后继续使用原目录。

## 112. Donkey 0.8

Game Center 的 Donkey 使用原版 C 游戏代码、gblib 绘图函数、车辆和驴子图像以及标题字模。空格开局和换道，Enter 暂停或继续，Esc 返回标题。PC 扬声器驱动加入有时长的 PIT 分频值序列，游戏沿用原版碰撞和换道音效参数。QEMU 已核对标题、左右车道中的原版车图、碰撞计分和暂停恢复；录制的音频包含换道音调和三段碰撞音调。

## 113. Notes 便笺

APP+ 的 Misc 分组可打开 Notes。笔记本沿用原版的 13 行布局、纸张边缘、复选框和文本格式。可逐行编辑、用鼠标或 Ctrl+Space 勾选、右键删除，也可接收指定文件路径。默认文档位于 `/SYS/NOTES.TXT`，编辑后以暂存写入方式保存到 FAT32。QEMU 已验证从 APP+ 打开、修改前两行、保存重开及删除后其余条目保持原样。

## 114. AC’97 数字音频、PlayNote 和 Beat

`kernel/drivers/audio` 新增 Intel 82801AA AC’97 输出驱动。系统子功能 61 提交 48 kHz、16 位小端 PCM，支持单声道和立体声。子功能 62 查询待播缓冲数。32 个 DMA 描述符由内核持有；一个进程播放期间，其余进程可以检测到设备忙。QEMU 已验证跨越整圈描述符的连续播放、左右声道的单声道复制，以及原版 KPCK 打包样本的实际输出波形。尚待真实声卡验证。

PlayNote 可播放 FAT32 上的原始 PCM 和普通 KPCK 压缩的采样文件。APP+ 的 Media 分组可启动 Beat 节拍器，沿用原版的速度预设、拍号、重音按钮和两份原版采样。QEMU 用键鼠改变速度、拍号和重音，并从宿主音频中验证了强拍和弱拍交替。

## 115. Color Lines 0.3 与 ATAKA 1.0

游戏中心的 Logical 分组现在可以启动 Color Lines。9×9 棋盘沿用原版七种颜色、初始五子和三子预告。点击棋子后只能沿上下左右连通的空格移动，同色五子或更多可以横、竖、对角消除。交叉的线按实际消去的棋子数计分。F2 重开并保留本次运行的纪录。

Arcade 分组的 ATAKA 沿用原版索引背景、四向盾牌、动画位置、七档速度和 PC 扬声器。按 1 开始，用 4、1、6、3 切换盾牌，P 暂停，2 继续。界面文本取自英文发行版，其中继续项沿用原版俄文。原版失败提示中的两个音符超出音阶表，移植版用相邻八度的有效音高代替。QEMU 已验证格挡加血、漏接扣血、失败返回菜单及两种交互音效。

## 116. FreeCell 1.0

Casual 分组的 Freecell 对应原版发行清单中的 `games/max-freecell`。原生版沿用 720×540 牌桌、52 张牌的洗牌与发牌顺序、牌面字模和四种花色。鼠标可拖单张或整叠牌。空闲单元和空列决定一次能搬走多少张，基础牌堆按花色从 A 收至 K。非法落点会让牌回到原位，R 重新发牌。

QEMU 从桌面进入游戏，逐张识别了开局的 52 张牌，并验证拖入空闲单元、错误花色回退、单元间转移和重新发牌。宿主规则用例覆盖叠牌数量限制与胜局判定。

## 117. TinyHashView 2.6.2

APP+ 的 Misc 分组可启动 TinyHashView。无参数时从 Files 选择文件，也可以传入路径。三个按钮分别用原版 libcryptal 的 MD5、SHA-1 和 SHA-256 实现分块读取 FAT32 文件。可复制摘要到系统剪贴板，粘贴或输入校验值，再点 Compare 查看匹配结果。比较结果用输入框文字颜色和桌面通知同时显示，复制、粘贴和文件选择错误也会触发相应的通知。

QEMU 从 APP+ 进入文件选择器，对镜像内跨越多个读取块的 `EXAMPLE.ASM` 计算三种摘要。结果均与宿主独立计算值相同，并验证三种摘要的剪贴板往返和修改一位后的比较结果。本批还纠正了 Color Lines 与 ATAKA 的 8×16 字模位序。

## 118. 保持键盘焦点的桌面通知

原生系统调用 13 的子功能 63 接受一行 CP866 文本和可选的 Notify 3 图标。合成器在右上角显示通知，每条独占一个位置，可单击关闭，六秒后自动消失。通知可在发送进程退出后继续显示。窗口焦点和任务栏由原应用保留。多行排版、进度条及外部控制见第 159 节。

## 119. Cubeline 与 N-Sider

APP+ 中的 Cubeline 使用原版立方体线段定义，以软件投影、深度测试和颜色插值绘制。F 在 400×400 窗口和全屏之间切换，Esc 退出。Game Center 的 N-Sider 使用原版关卡、角色碰撞、位图字形和关卡编辑器。原版布局的 `PROFILE.BIN` 和编辑器导出的 `LEVEL2D.TXT` 通过原生文件系统读写。

## 120. Ventoy 真机启动镜像

`./build_fasm2.sh --ventoy` 生成一个含 FAT32 EFI 系统分区的 `KolibriOS64.img`。UEFI 引导器在退出固件服务前将桌面盘载入内存，随后内核在 RAM 中挂载 FAT32。测试通过 QEMU 模拟 USB 盘，从 Ventoy 1.1.18 的 x86-64 UEFI 菜单启动到桌面。启动步骤见 [测试文档](TESTING.md#真机反馈)。

## 121. 原版 PCI 网卡与 ATA 磁盘控制器

DEC 21143 通过 SROM 读取 MAC，以硬件目的地址表接收本站和广播帧。QEMU `tulip` 验证收发、环形队列回卷、桌面 Ping、DNS 和 TFTP。原版 `dec21x4x` 的其他 PCI ID 与物理板卡介质初始化仍待补。

64 位驱动新增 RTL8029、RTL8139、Intel 8254x、Intel PRO/100 和 AMD PCnet。PRO/100 在 QEMU 的 12 个型号上通过收发和桌面 Ping，环形接收队列在持续流量下可重复使用描述符。它们与原有 VirtIO 驱动共用网络栈，用户程序可查询当前网卡类型。PCI IDE 通过任务文件端口收发 ATA 命令，AHCI 通过命令表、FIS 和内核持有的 DMA 缓冲访问 SATA 磁盘。HDD Info 显示对应传输方式、容量和 ATA 序列号。AC’97 加入原版 Intel ICH 和 NVIDIA nForce/MCP 的控制器匹配，以及 ICH4–ICH7 的 MMIO 路径。QEMU 82801AA 的 PlayNote 与 Beat 录音检查通过。CPUID 能通过原生系统调用显示受支持 AMD 北桥的节点 0 控制温度（Tctl），寄存器测试覆盖三条读取路径。Intel CoreTemp 使用 DTS 与 TjMax，遇到不可读的可选 MSR 时返回无数据。各型号和验证范围见[驱动兼容性对照](DRIVER-COMPATIBILITY.md)。

## 122. Color Reference 与 Realtek 描述符网卡

Color Reference 已原生移植。通过 Run 输入 `colorref`，可用左右键在 72 个色样中分别取色，对照 RGB 十六进制值和色名。H 切换帮助，Esc 关闭。

RTL8139C+ 和首代 RTL8169 共用 16 字节收发描述符。QEMU 已验证 RTL8139C+ 的队列回卷、近 MTU 流量及 DNS/TFTP。首代 RTL8169 的 PHY 和寄存器路径需要实机确认。另补上 QEMU 的 Intel 82801 PRO/100 回归覆盖。

## 123. GPT FAT32 数据卷

系统识别 GPT 的 Microsoft Basic Data 分区，复用原生 FAT32 的读写接口。设备探测和挂载使用同一个 GPT 解析器，检查主备表头、分区表 CRC、磁盘边界和分区重叠。主表无效时读取备份表。EFI、只读、隐藏和禁止自动挂载的分区跳过。每份分区表最多 32 KiB，逻辑扇区为 512 字节，整盘 FAT32 与 MBR 主分区仍可用。

## 124. 原生线程 futex

系统调用 10 的子功能 12、13 提供进程内 futex 等待和限量唤醒。线程在有效、可写且按四字节对齐的用户字上比较并阻塞，可指定相对超时或无限等待。另一线程在更新状态字后可唤醒同一进程中的等待者。堆页解除映射后，有关等待返回地址错误。共享内存上的 futex 接口见第 126 节。Ring 3 探针覆盖参数检查、实际超时、限量唤醒、进程隔离和地址回收。

## 125. 进程共享内存

系统调用 10 的子功能 14、15 接受非零 64 位键，打开或创建一个共享数据页，并可按映射地址关闭。同一键的映射指向同一物理页，每个进程只持有一份引用。显式关闭、正常退出和故障退出共用回收路径。最后一份映射释放后交还物理页并删除键。新页清零，映射为可写、不可执行。

目前全系统最多 16 个共享对象，每个对象 4 KiB。键由进程自行约定，可由知道键的进程打开。

## 126. 跨进程 futex

系统调用 10 的子功能 16、17 支持在已映射的共享内存页上等待和限量唤醒，沿用进程内 futex 的参数、超时和返回值。唤醒匹配同一共享页的同一字偏移，以及共享作用域。关闭映射会取消本进程在该页上的等待，其他进程可继续使用该页。Ring 3 探针启动两个独立进程，对同一个共享字分别唤醒一次，并检查私有操作、其他偏移和已关闭的映射。

## 127. TCP 服务端

系统调用 13 的子功能 66、67 提供 IPv4 监听和非阻塞接受连接。监听器按本地端口绑定，可限制等待接受的连接数。内核处理入站握手、SYN 重传和等待接受超时。已接受的连接使用现有流句柄发送、接收和关闭。监听器关闭或所属进程退出时，内核清理尚未接受的连接。

监听器和连接按需分配，单个监听器的 backlog 上限与原版相同，为 20。QEMU 用独立网段检查握手、积压限制、随第三次握手到达的数据、关闭监听器后保持已接受连接，以及 FIN 握手。现有客户端用例继续覆盖重传、部分确认与零窗口。

## 128. 原生进程间管道

原版 POSIX 层通过 `pipe2`、文件描述符和 4 KiB 环形缓冲传递字节流。64 位版在原生进程系统调用 10 的子功能 18–22 提供创建、读、写、关闭和向直接子进程移交端点。每个端点在所属进程的线程间可用，进程退出时自动关闭。缓冲为空或空间不足时可以等待，也可以请求立即返回。关闭写端后可读完剩余数据再收到 EOF，读端关闭后写入返回管道断开错误。

内核按需分配管道。每个缓冲为 4096 字节，单次不超过 4096 字节的写入要么写完，要么等待或返回。原生接口和返回约定见 [pipe.inc](../user/common/pipe.inc)。

## 129. 原生库装载

系统调用 10 的子功能 23–25 支持从文件打开、按序号解析导出函数和关闭 `K64LIB01` 模块。装载器检查文件大小和导出偏移，再把位置无关的 x86-64 代码映射成进程私有、只读可执行的页面。进程退出时释放映射。同一进程最多同时装载 4 个模块，每个最多 16 KiB。

模块格式见 [library.inc](../user/common/library.inc)。可写数据段、重定位及按名称查找见第 310 节。

## 130. 多个物理磁盘与 HDD Info

启动卷保留在 `0:/`。系统继续探测支持的 VirtIO、USB、AHCI 和 PCI IDE 数据盘，按发现顺序为可挂载 FAT32 卷分配盘符。切换磁盘时恢复介质的块设备状态和 ATA 参数，保护各盘的容量、序列号、寻址方式和写入故障状态。HDD Info 可以用 F6 循环查看已发现的磁盘，RAM 盘保存工具可以选用任一可写外部数据卷。

本阶段最多挂载 4 个 FAT32 卷。一个兼容模式 PCI IDE 控制器上的多个盘可以同时使用。当时 VirtIO、USB BOT 和 AHCI 各使用一个设备实例。[测试入口](TESTING.md#pci-网卡和-ata-磁盘)

## 131. MBR 扩展分区与逻辑 FAT32 卷

原版存储层遍历 MBR 和 EBR 链。64 位版现在使用同一套分区遍历代码进行 ATA/AHCI 数据盘探测和实际挂载，先处理 FAT32 主分区，再处理扩展分区内的 FAT32 逻辑卷。它识别原版的 `05h`、`0Fh`、`C5h`、`D5h` 容器类型，检查磁盘和容器边界。后续 EBR 必须向前，链长有上限。声明的范围覆盖下一个 EBR 的逻辑卷会被跳过。

## 132. AHCI 多端口与多控制器

原版 AHCI 驱动枚举控制器和端口。64 位版现在会继续扫描已发现的控制器、其余有效 SATA 端口和后续控制器，将每块可用磁盘绑定到独立介质槽。每个介质槽具有独立的命令列表、接收 FIS、命令表和 DMA 缓冲，端口错误不会停用其他已经初始化的磁盘。无法停止的探测端口会保留原 DMA 页，后续 AHCI 探测停止。

存储层仍最多挂载 4 个 FAT32 卷，AHCI 命令采用轮询和非 NCQ 传输。[测试入口](TESTING.md#pci-网卡和-ata-磁盘)

## 133. ASCIIVju 字符表

APP+ 的 ASCII View 可启动原生 x86-64 ASCIIVju。它保留原版两页 CP866 字符、两种系统字形、16 × 8 网格、鼠标选字、方向键循环移动和十进制及十六进制显示。第二种字体沿用原版按钮文案 `Font2 8x14`，实际字形来自原版 8 × 16 系统字体。大型字符沿用原版 CP866 到系统字形的映射，缺失的制表符号显示为下划线。当前以位图绘制字形，原版字体平滑算法仍待移植。Tab 在两个页面之间切换并保留当前格，Esc 关闭窗口。

## 134. SNTP 客户端与 RTC 校时

移植原版 `sntp` 命令，支持 IPv4 地址或 DNS 主机名、`-tz [+|-]hh[:mm]` 和三种校时模式。默认只查询。 `-s` 更新日期和时间，`-st` 保留日期，`-ss` 保留日期和小时。程序在 Shell 输出文本，也可从 Run 启动并显示结果。

原生系统调用 13 子功能 68 校验日期和时间，保留 RTC 的二进制／BCD 和 12／24 小时模式。SNTP 客户端校验源地址、源端口、响应版本和请求对应的时间戳，并用 RTC 日期展开 2036 年后回卷的 NTP 秒数。客户端显示 GMT 偏移和毫秒，以 100 Hz 单调计时估算往返耗时，扣除服务端处理时间后按对称延迟校正。写入 RTC 时舍入到最近的整秒。

## 135. DHCP 自动获取 IPv4 配置

原版 Zeroconf 可通过 DHCP 获取接口地址、子网掩码、网关和 DNS。64 位版的 Network devices 增加 **DHCP (F4)**，在当前网卡上执行 Discover、Offer、Request、ACK。仅在确认租约后一次性更新四项设置。超时、服务器拒绝或手动接管时可保留或继续使用静态设置。原生系统调用 13 的子功能 69 和 70 分别启动获取和报告状态。

该阶段使用用户触发的一次性获取。启动自动获取、IPv4 链路本地地址回退和后台续租分别见后续章节。

## 136. IPv4 开机模式与 NETWORK.INI

启动时读取启动卷的 `/SETTINGS/NETWORK.INI`。选中的网卡使用原版的 `[ip1]`，该节没有模式时读取 `[ip?]`。识别静态 IPv4、DHCP、自动配置和禁用 IPv4。`dns_type=static` 可保留手工 DNS。标准模拟器镜像使用静态配置，NEC8 镜像默认 DHCP。仅显式配置的有效静态地址可在等待 DHCP 时用作后备。

Network devices 的 F6 选择开机模式，F5 保存到 INI 并保留其它节和注释。静态模式同时保存四个 IPv4 字段。现有 F2 和 F4 操作在当前会话生效。从可写磁盘启动时保存结果可跨重启。固件 RAM 盘内的文件修改随 RAM 盘生命周期保留。后台续租见 §180。

## 137. 原生 16550 串口服务

参考原版 serial 服务，为 COM2–4 提供原生打开、重配、缓冲读写、查询和关闭。进程独占所打开的端口，退出时释放。串口鼠标在探测和使用期间保留自己的 UART，双方互斥。COM1 继续提供引导和内核诊断。每端口的收发环形队列由 UART 中断和桌面轮询服务，支持原版 16550 的波特率除数以及位宽、校验和停止位设置。

原生接口见 [serial.inc](../user/common/serial.inc)。传统 ISA UART 的实现见本节，USB 串口的实现见 §187 和 §190。

## 138. 桌面 Terminal 串口模式

桌面 Terminal 默认打开本地 Shell。按 F2 切换到串口设置，也可在 Run 中输入 `term serial`。设置页支持 COM2–4、波特率、数据位、停止位、校验和本地回显。流控使用原版提供的 None。串口会话以 80×25 单元格显示 CP866，并与 Telnet 共用 ANSI 光标、颜色和清屏实现。Esc 排空发送队列并关闭串口，再按 Esc 回到本地 Shell。

QEMU 检查把 COM2 接到宿主字节流，验证设置错误、键盘字节、屏幕字形及颜色、端口重开和 Shell 恢复。串口端口映射和电气连接仍需真机验证。

## 139. Auto 模式与 IPv4 链路本地地址

Network devices 的 F6 菜单可选择并保存 Auto。Auto 开机先尝试 DHCP，超时或收到拒绝后从 `169.254.1.0–169.254.254.255` 选择地址，发送三次 ARP 探测和两次地址通告。探测撞址时换地址，已分配地址撞址时立即撤销旧地址并重新探测。连续冲突达到阈值后限制探测频率。普通 DHCP 模式沿用原有静态后备配置。

链路本地地址使用 `/16`，网关与 DNS 均为空。涉及链路本地地址的 IPv4 流量直接在本链路查找下一跳。DHCP 成功时继续使用租约和已设置的 DNS 覆盖。链路本地地址撤销时，现有 TCP 流结束，监听和 UDP 端口绑定保留。流程参考 [RFC 3927](https://www.rfc-editor.org/rfc/rfc3927.html)。

## 140. 多个 PCI VirtIO 块设备

传统 PCI VirtIO 块驱动按 BDF 继续枚举后续设备。每块盘持有独立的 DMA 队列、数据页和请求页，切盘时恢复队列索引、PCI 地址、容量和只读属性。从 RAM 盘启动或从外部 VirtIO 数据盘启动时，都能继续挂载后续设备。引导盘选择会跳过没有可用 FAT32 卷的 VirtIO 盘。跳过的设备须确认复位后才能复用其 DMA 空间，无法确认时停止后续 VirtIO 探测。

HDD Info 的 F6 按实际设备显示各盘的序列号、容量、队列大小和只读属性。此阶段支持传统 PCI I/O 接口，文件系统最多挂载四个 FAT32 卷。

## 141. 现代 PCI VirtIO 块设备

块驱动可在仅提供现代 PCI 接口的设备上启动和挂载 FAT32，也可与传统 PCI I/O 的 VirtIO 盘并用。现代传输通过 PCI capability 定位配置和通知寄存器，协商 VirtIO 1.x 与只读特性，继续使用每盘独立的 split virtqueue。读取容量时检查配置代数，移除未挂载的设备时先确认复位，再释放 MMIO 映射和复用 DMA 空间。

HDD Info 通过原有磁盘信息记录中的标志显示 `VirtIO block (PCI MMIO)`。块驱动和 GPU 共用 PCI capability 解析及 MMIO 映射。传统块驱动、原有介质编号和最多四卷的 FAT32 上限沿用。传输参考 [VirtIO 1.2](https://docs.oasis-open.org/virtio/virtio/v1.2/virtio-v1.2.html)。

复用传输代码时将 GPU 像素缓冲区移入独立的 48 MiB 虚拟地址范围，避开 xHCI 和 Intel 8254x 网卡的 MMIO。QEMU 在 256 MiB 内存并挂载这两类设备时，验证了从 901×677 到 4096×3072 的尺寸切换和逐像素重绘。

## 142. 现代 PCI VirtIO 网卡

现代 VirtIO Ethernet 通过 PCI capability 发现公共配置、MAC 和收发队列的通知寄存器，协商 VirtIO 1.x 和 MAC 特性。驱动以轮询方式使用一对 split virtqueue，按传输接口使用 10 或 12 字节的报头。传统 PCI I/O 网卡仍可使用原有驱动。系统当前选择一个活动接口，未启用多队列或卸载特性。

QEMU 的 `--network` 参数默认添加仅提供现代接口的 VirtIO 网卡。自动测试分别以现代和传统设备连接隔离的对端，覆盖 ARP、IPv4、近 MTU 双向流量及上层应用。传输依据 [VirtIO 1.2](https://docs.oasis-open.org/virtio/virtio/v1.2/virtio-v1.2.html)。

## 143. Clipboard Viewer 图像预览和文本编辑

Clipboard Viewer 可预览 ANIMAGE 写入的原生 BGR24 图像。预览保留宽高比，小图保持原尺寸，大图缩到窗口中。Tab 在图像和十六进制之间切换，Esc 回到历史列表。查看器校验条目长度、图像尺寸和像素载荷，完成绘制后释放图像快照。

在文本详情按 F4，或点击底部的 Open in Tinypad，可将所选历史条目作为新文档打开，无需写入临时文件。Tinypad 在读取前后校验历史版本，过期的索引会显示错误。导入沿用 Tinypad 的原生文本字节和换行处理，保存时可指定路径。

## 144. Tinypad 选区、剪贴板与查找替换

Tinypad 支持鼠标拖选，以及 Shift 配合方向键、Home、End 和翻页键建立选区。Ctrl+A 全选，Ctrl+C、X、V 使用系统文本剪贴板。输入、粘贴和删除作用于选区。粘贴会验证文本、规范换行，并在整个结果能放入 8 KiB 文档缓冲区时才提交。剪切受 4096 字节的文本剪贴板上限约束，复制失败时保留原文。

Ctrl+F 按 ASCII 和 CP866 的大小写规则查找，F3 或 F5 从光标继续并可回绕。Ctrl+H 输入查找项和替换项，每次替换一个匹配，替换项可以为空。原生 F2、F3、F4 文件快捷键继续使用，Ctrl+O 和 Ctrl+S 也可打开和保存。

## 145. Tinypad 多标签和窗口关闭事件

Tinypad 每个窗口最多同时打开八份文档，每个标签保留自己的文本、文件名、光标、选区、滚动位置和查找词。Ctrl+N 新建标签，Ctrl+Tab 与 Ctrl+Shift+Tab 循环切换，也可点击标签。打开文件时复用初始空标签，已有文档则保留在各自的标签中。找不到文件、文本校验失败或标签已满时保留当前文档。

Ctrl+F4 关闭当前标签。按 Esc 或窗口关闭按钮会逐份处理未保存的文档，S 保存，Enter 丢弃，Esc 取消。批量关闭中取消会保留此前选择丢弃的内容。保存失败会保留相关文档和保存提示。

原生系统调用 13 的子操作 72 允许窗口订阅标题栏关闭请求。订阅后，系统调用 15 的 `EVENT_WINDOW_CLOSE` 交给应用处理并消费这次请求。普通窗口沿用立即关闭行为，系统强制终止进程也沿用原路径。

## 146. 桌面文件关联与打开方式

Files、HTTPGet 和 DL 在打开文件时读取 `/SETTINGS/ASSOC.INI`。配置沿用原版 `[Assoc]` 的扩展名键和 `$节名`、`exec`、`next` 写法。已移植应用的常见 `/sys/...` 路径映射到镜像内的原生程序。找不到配置中的程序时继续尝试后续候选，Files 最终可以回到字节预览。

Files 选中文件后按 F8 可选择打开方式，按 F4 输入原生程序路径。启用 `Always use this program` 后，Files 等内核确认应用已装载，再更新该扩展名的默认关联，只改动对应配置键。配置写入启动卷。使用固件 RAM 盘启动时，改动随 RAM 盘保留。需要跨重启保留时使用可写 FAT32 启动卷，或用 RDsave 导出 RAM 盘。

## 147. 等待原生程序装载结果

原生系统调用 10 的子操作 26 接受 `RSI` 路径和 `RDX` 可选参数。调用线程阻塞到子进程完成装载并准备进入用户态，返回 PID 或装载错误。子进程快速退出时仍能返回 PID，退出状态随后可照常收取。装载失败直接返回错误并回收对应的退出记录。普通后台启动继续使用子操作 0。

Run、Files 的 F9 和共享文件关联使用这个入口。文件关联可以按顺序跳过内核拒绝的程序，Files 也在同一条件下决定是否写回默认关联。程序自行退出或在运行时出错仍由退出状态反映。

## 148. Sound Blaster 16 数字音频

原生 Sound Blaster 16 驱动通过 DSP 版本和混音器寄存器识别 ISA 声卡及 16 位 DMA 通道。驱动在桌面启动阶段取得低于 16 MiB、按 16 KiB 对齐的双缓冲，按 DSP 完成状态与 DMA 位置补充已经播放的一半。系统优先选择 AC’97，可在仅有 SB16 的机器上继续通过同一系统调用播放。

用户态继续提交 48 kHz、16 位单声道或立体声 PCM。驱动保持跨缓冲的插值状态，将其转换为 44.1 kHz 立体声。QEMU 验证了两种 ISA 端口和 DMA 通道组合，录音覆盖反复补充缓冲的八个音高及原版 KPCK 采样。实体声卡有待验证。 [Creative 硬件编程手册](https://pdos.csail.mit.edu/6.1810/2017/readings/hardware/SoundBlaster.pdf)

## 149. Table processor 原生表格

原版英文菜单的 Data processing → Table processor 进入 `TABLE.BIN`。Files 可以按 `.TBL` 与 `.CSV` 文件关联打开。网格提供 99×99 个数据单元格，支持键盘和鼠标选择、F2 编辑、区域复制剪切粘贴、Ctrl+F 切换公式显示、调整行高列宽，以及从单个单元格拖填。粘贴和拖填会修正相对引用，保留 `$` 标记的绝对坐标。

公式支持单元格引用、算术、比较、聚合和常用数学函数，循环引用与无效公式显示 `#`。`.TBL` 沿用原版的签名、列宽行高和带坐标的单元格记录。CSV 支持逗号或分号分隔及双引号转义，导出计算结果。加载先验证整份文件，保存通过 FAT32 暂存提交。

## 150. Virtual disks 与 FAT32 临时盘

英文 System 菜单中的 Virtual disks 可创建、浏览和卸载 `/tmp0/` 到 `/tmp9/`。每个编号固定，可独立卸载，容量范围为 33 MiB 到 1 GiB。新盘由内核格式化为 FAT32，物理页按写入分配，尚未写入的扇区读取为零。Files 的 F6 可在物理卷和已创建的临时盘之间切换。容量下限由本实现的扇区布局和 FAT32 的最小簇数决定。 [Microsoft FAT32 规范](https://www.pcjs.org/documents/papers/microsoft/MS_FAT_OVERVIEW_103-2000-12-06.pdf#page=15)

原生系统调用 13 的子操作 73 提供列表、容量查询、创建和卸载。文件句柄或暂存写入仍引用某个临时盘时，卸载返回忙。卸载成功后回收数据页和索引，使用同一编号重新创建会得到空盘。临时盘数据只保存在内存中。

## 151. RAW 文件镜像挂载

在 Virtual disks 按 F7 进入 Disk images，或从 Files 打开 `.IMG`／`.IMA`。可按 F2 指定路径，按 F4 选择只读或读写。原生 `VIRTDISK.BIN` 提供 `-a`、`-d`、`-i`、`-l` 操作。每次可挂载最多四个镜像，每镜像最多四个 FAT32 卷。Files 用 `/vdN/1/` 等路径访问各卷，F6 可切换。挂载接受整盘 FAT32 以及 MBR、GPT 中的 FAT32 分区。

镜像保留在源文件中，块驱动通过挂载时建立的簇映射定位扇区，支持源文件存在碎片。挂载期间会锁定源文件，防止移动、删除和覆盖。内部卷存在打开的句柄或暂存写入时，卸载返回忙。读写模式下修改的扇区保存在源文件中。GPT 扫描沿用物理盘规则，跳过 EFI 系统分区。FAT32 镜像使用 512 字节扇区。

## 152. Intel HDA 模拟音频输出

原生 HDA 驱动根据 PCI 类别查找控制器，使用 CORB/RIRB 枚举编解码器及其音频功能组。从模拟线路输出、扬声器或耳机端点查找一路可用的立体声 DAC，配置路径上的选择器和放大器。PCM 仍使用现有系统调用，驱动将 48 kHz、16 位单声道扩展为双声道，或直接播放双声道数据。输出通过循环 DMA 播放，且在队列耗尽后停止。系统按 AC’97、HDA、SB16 的顺序选择可用设备。

QEMU 用 ICH6 线路输出和 ICH9 扬声器编解码器录制 PlayNote 的连续音频及 KPCK 原版采样。耳机插拔和双路模拟输出见 §177。

## 153. ISO9660 和 Joliet 镜像

Files 可以打开 `.ISO` 并交给 Disk images 挂载，也可运行 `virtdisk -a /disc.iso -s 2048`。内核将镜像上的 2048 字节逻辑块映射到现有块驱动，识别 ISO9660 并优先使用有效的 Joliet 目录树。镜像始终以只读卷挂载，可浏览目录、读取和预览文件，以及将文件或目录树复制到可写 FAT32 卷。

当前支持单卷。Joliet 文件名在路径操作和复制时保留 Unicode，Files 字库缺少的字形仍显示为问号。

## 154. IDE 和 AHCI 光驱

PCI IDE 和 SATA AHCI 可识别 ATAPI 光驱，查询已插入数据盘容量，通过 512 字节块接口向 ISO9660／Joliet 读取层提供数据。光盘会作为只读物理卷出现在 Files 的 F6 列表，也可通过 `/cd0/1/` 或 `/sr0/1/` 访问。HDDInfo 显示相应的 ATAPI 传输方式。

启动时发现已连接的光驱。可以浏览和复制启动时已插入的光盘。实体光驱仍待验证。

## 155. 光驱运行时插盘和换盘

对启动时发现的光驱，可在运行中弹出并更换数据盘。Files 的 F6 会重新查找可挂载的光盘，访问光驱路径也会检查介质状态。空托盘首次读到可挂载光盘时分配卷号，之后换盘沿用该卷号。内核在弹出或读盘失败时更新介质代次，旧文件和目录句柄返回 I/O 错误，重新打开路径即可访问新盘。

## 156. 多会话数据光盘

IDE 和 AHCI 光驱使用 ATAPI READ TOC 获取最后一个完整数据会话的起始位置。ISO9660／Joliet 从该会话的卷描述符打开目录树，按光盘绝对块地址读取文件，允许最后一会话的目录引用前面会话写入的数据。无有效会话位置时从起始会话读取，换盘会重新查询会话位置。

QEMU 原生光驱只报告单会话。专项用例替换实际 ATAPI 命令返回的 TOC 数据，验证跨会话读取、非法地址回退和换盘复位，实体多会话光盘仍待验证。[QEMU ATAPI 实现](https://gitlab.com/qemu-project/qemu/-/blob/master/hw/ide/atapi.c)

## 157. ISO9660 多区段文件

ISO9660 和 Joliet 将同一文件的连续目录记录合并为一项，支持列目录、查询大小、跨区段读取、随机定位，以及复制文件或目录树。文件偏移按各区段的实际字节数计算，跳过物理块填充。内核保留 64 位的文件总长度，复制到 FAT32 时检查目标格式的文件大小上限。文件区段须位于同一卷，交错区段见第 254 节。[ECMA-119 §7.5 与 §10.2](https://ecma-international.org/publications-and-standards/standards/ecma-119/)

## 158. CD Tray 光驱托盘控制

原生 CD Tray 可从 App Plus 的 Misc 分类启动。每台 IDE 或 AHCI ATAPI 光驱有独立的装载与弹出按钮，空光驱也会列出。方向键切换光驱，F2 装载，Delete 弹出，F5 刷新，Esc 关闭窗口。

原生 `SYSTEM_OPTICAL_TRAY` 系统调用按物理盘编号控制托盘。操作成功后内核使旧的光盘文件与目录句柄失效，并清除对应卷的缓存和会话位置。重新打开路径时探测当前介质。接口定义见 [disk.inc](../user/common/disk.inc)。

QEMU 已验证从桌面操作 IDE 和 AHCI 光驱、开关空托盘，以及重新装载同一张光盘后读取数据。实体光驱待验证。

## 159. Notify 3 多行通知与外部控制

原生 `/sys/@notify` 支持原版的单双引号、`\n` 换行、11 种图标，以及标题、进度条、常驻和禁止点击关闭。可在 Run 或 Shell 中输入 `@notify "Update\nCopying files" -dtp40I`，其中 `p40` 显示 40% 进度。省略 `d` 时，每行正文或进度条为通知增加六秒显示时间。每条通知最多 8 行正文，正文最多 256 字节。

原生系统调用 13 的子功能 76 至 78 提交、更新和关闭通知。提交返回 64 位句柄，控制进程可据此更新整条通知或关闭。Shell 会显示新通知的句柄，可用 `@notify -u ID "Text" -p80` 更新、`@notify -x ID` 关闭。卡片优先保留原位置，扩展高度时避开其他卡片。接口定义见 [notify.inc](../user/common/notify.inc)。

## 160. PCI IDE 总线主控 DMA

PCI IDE 在固件已为 ATA 硬盘选定 UDMA 或多字 DMA 模式时探测 BAR4 总线主控寄存器。驱动先比较 DMA 与 PIO 读取的首扇区，再为该盘使用 DMA。LBA28 和 LBA48 读写共用 ATA 任务文件，DMA 每次传 64 个扇区以内，由固定的内核页和 PRD 表承载。HDDInfo 会显示每台盘实际使用 `ATA DMA` 还是 `ATA PIO`。ATAPI 光驱继续用各自已有的命令路径。

DMA 失败会停止引擎并向调用方返回错误，后续请求使用 PIO。已完成的读数据才会从内核缓冲复制给调用方，失败的写入由调用方决定是否重试。有必要时执行 ATA 通道复位，并撤销同通道设备的 DMA 模式。[Intel ICH7 IDE 控制器规范](https://www.intel.la/content/dam/doc/datasheet/i-o-controller-hub-7-datasheet.pdf#page=187)

## 161. 真机 GOP 分辨率自适应

普通引导器先读取对应 GOP 设备的活动 EDID，取不到首选分辨率时尝试同一输出的固件探测 EDID。优先选择显示器的首选分辨率，其次选择不超过它的最大可用模式。没有有效 EDID 时，优先沿用满足桌面尺寸的固件当前模式。如果固件从更小的默认模式启动，优先选择可用的最大整数缩放模式。候选必须满足像素格式、最小尺寸和行距要求。`SetMode` 失败或实际帧缓冲过小时，继续尝试其他模式。分辨率由固件支持的模式和 64 MiB 帧缓冲映射预算决定。预算包含行距填充与首个 4 KiB 页内的偏移。

桌面及应用继续使用 1024×768 逻辑坐标，输出等比缩放，宽屏左右留黑边。合成器逐行只输出可见像素，避免重复清理已绘制区域及覆盖固件行填充。诊断构建保留 1024×768 流程。真机 GOP 在启动时选定模式，QEMU 的 VirtIO GPU 可在运行中调整输出。Intel 原生驱动和加速仍待移植。

## 162. HDD Info 原生 ATA 与 SMART 诊断

HDD Info 可查看 PCI IDE 和 SATA AHCI 硬盘探测时取得的 IDENTIFY 数据，以及实时查询的 SMART 健康结果、厂商属性和阈值。F5 重新读取 SMART，F6 切换磁盘，F7 在 SMART 页请求启用或禁用，按 Enter 确认。识别和读取操作不会自动改动硬盘的 SMART 配置。F2 保存原版字序的 IDENTIFY 或 SMART 双扇区备份，仍可通过 F3 与 F4 导入备份。

新接口 `SYSTEM_ATA_DIAG` 只接受列出的 ATA 诊断操作。PCI IDE 使用 PIO 任务文件，AHCI 使用寄存器 FIS 和驱动专用缓冲。两次读盘成功后才向调用进程提交 SMART 数据。AHCI 恢复可重启的诊断命令拒绝后，继续提供原来的块读写服务。[原生 ABI](../user/common/disk.inc) · [QEMU 的 ATA SMART 命令](https://github.com/qemu/qemu/blob/master/hw/ide/core.c)

## 163. FTP Server

原版 **Network → Servers → FTP** 启动原生 `FTPD.BIN`。服务端通过原生 TCP 监听接口接收连接，每个会话独立维护登录、工作目录和数据连接，最多同时处理三个客户端。支持原版的 USER/PASS、PWD/CWD/CDUP、LIST、RETR/STOR、MKD、DELE、RMD 和 PORT/PASV，也支持 EPSV、MLSD 与 NLST。

`/SETTINGS/FTPD.INI` 配置监听端口、连接数、PASV 端口范围和公告地址。`/SETTINGS/FTPUSERS.INI` 配置各账户的密码、根目录和权限位，分别为列目录 1、读 2、写 4、删除 8、切换目录 16。默认匿名账户可浏览和读取 `/FTP`。数据连接校验来源地址，所有请求路径都限制在登录账户的根目录内。上传用 FAT32 暂存写入，完整接收后替换目标，关闭服务会取消未提交上传。

## 164. TCP 连续连接和 TIME_WAIT

原生 TCP 活动套接字按需分配。主动关闭完成后，内核把连接四元组、序列号及应答状态移到独立的 256 项 TIME_WAIT 表，继续在 120 秒内识别并应答重发的 FIN。这样即可回收收发缓冲，让 FTP 重用被动端口并持续接受新连接。预留表用尽时，现有记录及等待时间会得到保留。

## 165. Volume 和 PCM 主音量

System Panel 的原版 Volume 入口启动原生 `VOLUME.BIN`。弹窗复用原版六格扬声器图和十段音量条。左右方向键、Page Up/Down 和滚轮调节音量，点击扬声器以及 Down 或 End 切换静音，Up 或 Home 取消静音，Esc 或闲置关闭。Run 可传入原版的 `+`、`-`、`m` 参数。

默认音量为 5，音量和静音保存到 `/SETTINGS/VOLUME.DAT`，沿用原版两个小端 32 位整数的格式。AC’97、HDA 和 SB16 在提交新的 16 位 PCM 采样时应用 4.79 dB 档位和静音。设备中已经排队的缓冲按提交时的音量播放。PC 扬声器走独立路径。

全局 Ctrl+Alt+左、右、下键分别降低、提高音量和切换静音。数字键盘对应键沿用原版扫描码规则。MyKey 的自定义绑定优先，旧版配置中的 `/sys/@volume` 可导入并保留参数。长按原版组合可重复调节。桌面队列负责修改音量，Volume 通过原生等待事件刷新已有弹窗。应用槽位用满时，音量仍然生效。

## 166. Ensoniq AudioPCI

原生 PCM 增加 PCI AudioPCI DAC2 输出。ES1370 使用 AK4531 编解码器和 44.1 kHz 时钟，与 SB16 共用连续重采样。ES1371、CT5880、EV1938 使用 AC-link 和 48 kHz SRC，移植了原版的复位、SRC RAM 初始化和编解码器访问时序。内核分配低于 4 GiB 的连续 16 KiB DMA 环，轮询播放位置、清理已消费数据并在队列耗尽时停止。输出沿用 PlayNote、Beat 和 Volume 的原生接口。 [QEMU ES1370 实现](https://github.com/qemu/qemu/blob/master/hw/audio/es1370.c) · [AudioPCI 参考驱动](https://github.com/torvalds/linux/blob/master/sound/pci/ens1370.c)

QEMU 使用 ES1370 验证 DMA 连续播放。ES1371 系列的硬件初始化、输出和录音仍需真机验证，原版多路混音也待移植。

## 167. MP3 Info

原版 MP3 Info 0.7 已移植为原生 `MP3INFO.BIN`。可在 Run 输入 `mp3info /path/file.mp3`，也可用 F3 或窗口的 Open 按钮从 Files 选择文件。它显示 MPEG 1、2、2.5 的层、声道模式、采样率、码率、帧长、帧数、时长、首帧偏移、填充和 CRC 标志。遇到 Xing 或 Info 时，按其中的帧数和数据长度计算时长和平均码率。 [MPEG 帧头参考](https://github.com/FFmpeg/FFmpeg/blob/master/libavcodec/mpegaudiodecheader.c)

ID3v1.0 和 1.1 显示标题、作者、专辑、年份、流派编号、评论和可用的音轨编号。ID3v2 显示版本并跳过标签数据和可选页脚。程序按块扫描，支持首帧跨块，并在有后续数据时核对下一帧的版本、层和采样率。 [ID3v2.4 格式](https://id3.org/id3v2.4.0-structure)

## 168. AC97snd 的 MP3、WAV、XM 和 M3U 播放

原生 `AC97SND.BIN` 使用 32 位源码树 `contrib/media/minimp3` 随附的解码器，以 x86-64 构建。播放器分块读取 MPEG 音频和 8/16 位 RIFF PCM WAV，保留左右声道，并连续重采样到内核的 48 kHz PCM 接口。XM 1.04 和原版示例采用的 XMStrip 布局由原生 libxm 合成到同一 PCM 接口，支持普通差分采样与 ModPlug 4 位 ADPCM 采样。应用在私有堆中载入模块并检查声明的段长度，切换曲目时释放。M3U 和 M3U8 支持 UTF-8 BOM、注释与相对路径，最多列出 96 首，可以混合上述格式。Files、Run 和播放器的 F3 文件选择器均可启动播放。 [libxm 源码与移植说明](../user/ac97snd/libxm/UPSTREAM.md)

窗口提供播放、暂停、停止、进度跳转、前后曲目和音量控制。`R` 开启整表循环，末曲结束后回到首曲，单文件按单曲循环。WAV 按样本帧跳转，MP3 按字节位置近似跳转并重新同步帧头，XM 按曲目的乐段顺序跳转。PCM 停止接口允许提交音频的进程清空自己的驱动队列，用于停止、跳转和关闭窗口。

按 `P` 打开可独立移动和关闭的播放列表窗口。它作为原生子进程运行，通过两条进程所有的管道接收曲目与当前选中项，并将选曲、播放控制和音量操作发回播放器。两个窗口都支持用 `Delete` 向左、`Page Down` 向右调整声道平衡。播放器沿用 Infinity Sound 的衰减曲线，平衡设置在换曲时保留。原版用线程 IPC 通知窗口重绘，原生实现依靠管道传输状态和检测进程退出。

在 Run 输入 `ac97snd -h /path/file.xm` 可隐藏播放，音频耗尽后自行退出。传入 M3U 时播放第一首后退出。原生窗口服务 `SYSTEM_WINDOW_VISIBLE` 可以撤下调用者的窗口和任务栏按钮，之后也可恢复显示，进程与 PCM 在撤下期间继续工作。

QEMU 录音验证了混合播放列表、两种 XM 采样编码及乐段跳转。另从 Files 直接打开原版 uFMOD 随附的 `mini.xm`，确认 XMStrip 解码产生了实际 PCM 输出。

## 169. IPC 与子进程事件等待

原生 `SYS_WAIT_EVENT` 可同时等待窗口输入、进程邮箱、指定管道可读或可写和指定子进程退出。无数据时线程交回 CPU。邮箱消息、管道数据和子进程退出码继续通过原有接口读取。管道写端关闭时，读端也会收到可读事件，以便取到 EOF。等待指定管道或子进程前，内核验证端点所有权和父子关系。[原生事件接口](../user/common/events.inc)

AC97snd 主窗口和播放列表在空闲时通过事件等待通信。文件选择器提交路径时由邮箱唤醒播放器，取消时由子进程退出事件唤醒。播放期间继续按 PCM 队列补充音频。

## 170. Intel PCIe 千兆以太网

原生 Intel 千兆网卡驱动加入 82574L 和 82576 铜缆物理功能。82574L 与原版 8254x 路径共用传统收发描述符。82576 通过单队列的先进描述符传输，接收描述符被硬件写回覆盖后重新填入 DMA 缓冲地址。两个 PCIe 型号在复位前先阻止新的总线主控请求，并在有限时间内确认旧请求已结束。82576 复位后通过 MDIC 重启铜缆自动协商。Network status 和 Network devices 显示实际绑定的控制器。当前路径使用轮询，物理网卡仍待验证，82576 多队列及 SR-IOV 仍待移植。 [Intel 82576EB 规格](https://www.intel.com/content/dam/www/public/us/en/documents/datasheets/82576eb-gigabit-ethernet-controller-datasheet.pdf) · [QEMU 82574L 实现](https://github.com/qemu/qemu/blob/master/hw/net/e1000e_core.c)

## 171. PCI SDHCI 与 FAT32 SD 卡

原生 PCI SDHCI 驱动枚举标准控制器，识别 SDSC 的字节地址与 SDHC／SDXC 的块地址，从 CSD 计算容量，并检查主控写保护和 CSD 写保护。SD 卡可作为固件 RAM 盘之外的数据卷，也可在缺少固件 RAM 盘时作为 FAT32 根卷。

支持 ADMA2 且能访问内核 DMA 缓冲的控制器，每条命令最多读写 64 个连续扇区。多块命令使用 Auto CMD12 结束传输。其他控制器使用逐扇区 PIO，HDD Info 显示所用方式。DMA 的读数据在相应命令完成后才复制到调用方。超时或卡被拔出时，驱动使当前介质失效，重置命令和数据线并撤销 DMA 总线主控权限。

驱动读取 SCR，通过 ACMD6 为支持四线的卡配置四线总线。卡与控制器都支持 SD High Speed 时，通过 CMD6 查询支持情况并确认切换结果，再将时钟提高到最高 50 MHz。协商传输失败时，驱动将卡断电重启，以单线默认速率重新枚举。 [SD Association 规范](https://www.sdcard.org/downloads/pls/)

桌面轮询一处标准 PCI SDHCI 插槽，支持启动时空槽、拔卡和重新插卡。拔卡时清除卷几何和缓存，旧文件句柄返回 I/O 错误并可关闭，未提交的文件写入会中止，依赖该卡的虚拟磁盘会卸载。新卡根据自己的分区表挂载，优先复用该插槽已有的卷号。卡槽数、分区数和块设备数仍受现有内核表容量限制。UHS 与真机热插拔仍待验证。

Files 运行时刷新 SD 卷选择器。正在浏览的卡被拔出时，Files 退出旧预览并返回可用卷。换卡会取消打开的文件编辑、复制、移动和删除对话框。Files 提交这些操作时带上当前介质代次，内核拒绝介质变化前发起的请求。系统调用 12 保留原有的已分配卷数查询，新选择器返回可用卷位图与介质代次。 [接口定义](../user/common/volumes.inc)

## 172. IconEdit

原版 **Graphics → IconEdit** 已连接到原生 `ICONEDIT.BIN`。支持编辑 32×32 的 24 位 BMP、四块渐变调色板、左键画笔、右键擦除及实时预览。可清空图像、水平和垂直翻转、同时翻转两个方向，也可将图像平铺为桌面背景。F4 输入路径，F3 加载，F2 保存。支持正向和倒向 BMP 行序，加载失败会保留当前画布。

## 173. Image Filtering

原版 **Graphics → Image Filtering** 启动原生 `IMGF.BIN`。支持通过 Files 选择图像、输入路径、预览及保存 BMP 或 PNG。内置 16 种滤镜，包括反色、灰度、棕褐色、边缘检测、镜像、波纹、旋涡和鱼眼。开启「Reset before filtering」时，每次从原图开始计算，关闭后可以连续叠加滤镜。

BMP 和 PNG 编解码管线同 ANIMAGE 共用。单边上限 2048 像素，总像素上限 1048576。原版的 Valet、Fluo 和外部滤镜模块仍待移植。已接入滤镜的参数与原版输出还需逐项对照。

## 174. IRC 客户端

原版 **Network → Clients → IRC** 启动原生 `IRCC.BIN`。通过 `/server host[:port]` 连接，默认端口 6667，支持 IPv4 和 DNS。支持频道及私聊标签页、主题、成员列表、入退频道、昵称变化、普通消息和 `/me` 动作。未识别的斜杠命令可直接发给服务器。客户端保留每个标签页的聊天记录，可用 Tab 切换，也可点成员名开启私聊。

客户端通过原生非阻塞 TCP 处理分段、合并和过长的 IRC 行。服务器握手、PING/PONG 和注销走同一发送队列。默认使用 UTF-8，原版 `/code cp866`、`/code cp1251`、`/code utf8` 可切换收发编码。界面和已显示的历史继续使用 UTF-8。TLS、SASL 和 DCC 仍待移植。 [IRC 客户端协议](https://www.rfc-editor.org/rfc/rfc2812)

收到针对本机昵称的 CTCP `PING`、`VERSION` 或 `TIME` 请求时，通过 `NOTICE` 返回原始令牌、客户端版本或系统时钟。频道请求、CTCP 回复和不完整的帧不会触发自动回复。

## 175. MidAMP

原版 **Multimedia → MidAMP** 启动原生 `MIDAMP.BIN`。通过 PC 扬声器播放单声部 MIDI，支持使用每拍脉冲数计时的标准 MIDI 格式 0、1 和 2，包括格式 1 的速度轨、运行状态、延音踏板和选轨选声道。用户可从 Files 加入文件、播放或暂停、停止、切歌、移调、静音、单曲循环及随机播放。播放列表保存到 `/SETTINGS/MIDAMP.LST`。

扬声器驱动增加了按进程查询待播时长及取消队列的接口。MidAMP 通过该接口保留暂停位置，并以短批次续播。播放期间若有其他进程正使用扬声器，MidAMP 等待设备空闲。目录批量添加和 SMPTE 计时见第 383 节。原版皮肤和卡拉 OK 歌词显示尚未实现。 [MIDI 文件规范](https://midi.org/standard-midi-files)

## 176. C-Media CMI8338／CMI8738

原生声卡驱动支持 CMI8338 A/B 与 CMI8738 A/B 的前置模拟输出。使用通道 0 和 16 KiB DMA 环输出 48 kHz、16 位立体声。单声道输入会复制到左右声道，仍使用系统主音量和静音。驱动轮询 DMA 剩余帧数，检测到游标停滞、无效计数或采样间隔太长时停止 DMA。下一次提交可重新启动。

QEMU 的隔离寄存器夹具覆盖 PCI 枚举、声卡编程、单声道展开、回卷、无效游标和立体声恢复。实体声卡的模拟输出、录音、S/PDIF 和多声道仍待验证或移植。 [Linux CMI8x38 驱动](https://github.com/torvalds/linux/blob/master/sound/pci/cmipci.c)

## 177. Intel HDA 耳机插拔与扬声器静音

同一音频功能组内，为一处扬声器或线路输出及一处耳机建立模拟路由，共用同一条立体声 PCM 流。耳机路径沿用已配置的共享混音器或选择器输入。驱动根据编解码器能力设置耳机放大和外部放大器供电。

耳机插孔支持检测且固件启用该能力时，桌面每 100 ms 读取一次插入状态。插入时启动耳机输出并关闭扬声器或线路输出，拔出时恢复。音频 DMA 保持运行。单端点正常输出，无检测能力时已配置的两个端点均保持开启。录音、数字输出、多声道、型号专用配置和实体声卡验证仍待补齐。[Intel HDA 规范 §7.3.3.15](https://www.intel.com/content/dam/www/public/us/en/documents/product-specifications/high-definition-audio-specification.pdf#page=168)

## 178. PNG Adam7 交错解码

KIV、ANIMAGE、Image Filtering 和 WebView 共用原生 PNG 解码器。Adam7 的七个阶段分别计算行宽和滤波起点，跳过空阶段。调色板、透明度和 16 位采样沿用原有转换规则，嵌在 ICO／CUR 中的 PNG 继续使用白色底。WebView 可以在重建各阶段时直接缩采样。[PNG 规范 §8.1](https://www.w3.org/TR/png/#8InterlaceMethods)

KIV 在私有堆中重建完整图像，校验全部数据后才替换原图。两张交错图像切换时，暂存图像与原图共用 64 MiB 的进程堆上限。非交错图片继续按行读取。

## 179. FAT32 文件属性与时间戳

原版 FAT32 的文件信息读取和修改已有原生入口。系统调用 11 的子功能 12 和 13 按路径写入或读取 FAT32 文件和目录的属性、创建时间、访问日期和修改时间。设置时可以单独选择要写入的字段。更新只写对应的短目录项，保留名称、簇链、目录类型与 VFAT 长名。Files 按 F10 查看这些信息，可切换只读、隐藏、系统和归档属性。 [原生结构](../user/common/file-info.inc) · [原版系统调用 70](../user/docpack/sysfuncs.txt)

已打开的文件与已挂载的镜像会保护本卷目录项。句柄匹配同时使用卷号、扇区和目录项偏移，或使用本卷文件首簇识别别名。在两个几何相同的 RAM 盘上打开文件时，一个卷上的文件句柄不会阻止另一个卷修改对应位置的文件。

原版 KFAR 在数据复制后复制源文件属性和时间戳。64 位 FAT32 复制在发布新目录项时一并写入这些字段，适用于单文件和递归复制的根目录。目录树内部继续沿用源目录项的属性和时间戳，同时重建目标卷的簇链。

## 180. DHCP 有限租约维护

有限租约在 T1 向原服务器单播续租，T2 后广播重绑定。驱动处理选项 58 和 59，缺省值分别为租期的 1/2 和 7/8。续租和重绑定期间继续使用当前地址。续租 ACK 可省略已知的掩码、网关和 DNS，保留用户配置的静态 DNS。无限租约没有续租定时器。[RFC 2131 §4.4.5](https://datatracker.ietf.org/doc/html/rfc2131#section-4.4.5)

租约到期或维护期间收到有效 NAK 后，内核撤销旧地址及相关连接并重新获取租约。QEMU 用短租约检查单播续租、广播重绑定、服务器切换、续租 NAK 和旧地址撤销。

## 181. 辅助处理器启动与核间中断

普通内核在每次启动时读取 ACPI MADT，按表大小分配处理器记录，枚举并去重已启用的本地 APIC 和 x2APIC 条目。CPU 支持 x2APIC 时使用 32 位物理 APIC ID，旧平台继续使用 xAPIC 的 0–254 号目标。启动处理器用 INIT／SIPI 逐个唤醒辅助处理器。辅助处理器从低内存引导页进入长模式，建立各自的内核栈、异常栈、GDT 和 TSS，加载共享 IDT，再应答定向核间中断。每个处理器通过应答才计入在线数。串口 `K64-SMP` 和 CPUID 的 `Online OS processors` 显示结果。单个辅助处理器启动超时后，启动处理器会继续尝试剩余条目。

设备中断目前通过传统 I/O APIC 投递给启动处理器，因此它的 APIC ID 须在 0–254 范围内。其他处理器可使用更大的 x2APIC ID。QEMU q35 已验证 256 和 288 个逻辑处理器全部上线，并通过每核用户态和 TLB 自检。

辅助处理器独立初始化并校验系统调用 MSR。运行内核在系统调用入口短暂使用 `SWAPGS`，通过当前 CPU 的暂存区和 TSS 切换到内核栈，随后恢复原来的 GS 基址再分派。每个原生进程有自己的 PML4 和低地址 PDPT，保留独立的用户页表并共享内核映射。切换进程时加载其 CR3，返回桌面后才回收退出进程的页表根。

启动处理器解除共享内核页映射后，会向各在线辅助处理器发出定向 TLB 失效请求，收到全部应答才返回可回收的物理页。超时会恢复原映射并返回 I/O 错误。多核启动自检让每个辅助处理器先读取旧页，再从同一个虚拟地址读取替换后的物理页。`K64-SMP-TLB-OK` 表示所有辅助处理器都通过了检查。

多核启动时，每个辅助处理器在自己的 CR3 和用户栈上运行一个用户态探针。探针执行 `SYSCALL` 并检查 `SYSRET` 后的返回值和栈。每核本地 LAPIC 定时器各抢占一次，保存中断现场后切入该核的空闲栈，再用定向中断唤醒并恢复用户态。探针按每批最多八个辅助处理器运行。所有探针都返回后才回收页表和栈，串口报告 `K64-SMP-USER-OK`。

普通原生应用的用户态时间片已接入辅助处理器。同一进程的多个线程可以在不同核心上同时运行。每个辅助处理器有独立的待运行槽、本地定时器和中断栈，切换时保存通用寄存器、x87／SSE 和 FS／GS 状态。系统调用和用户异常由运行该线程的核心捕获，再将现场交回启动处理器，由它执行现有内核服务。

启动处理器在服务进程前会等该进程所有辅助核心退出其 CR3。随后才能修改映射、释放内存或结束进程，重派线程时重新装入 CR3。内存、文件系统和设备服务继续在启动处理器上串行执行。其他进程的用户线程仍可在辅助核心运行。2 核和 4 核 QEMU 均观测到同一 CR3 下的两个用户线程在不同核心同时运行，并验证一个线程重映射共享页后另一个线程读到新映射。原版 32 位内核只在特定平台唤醒辅助处理器进入空闲循环，应用并行调度属于 64 位版新增能力。

## 182. zSea 图像查看器

原版 Graphics 菜单的 **zSea Image Viewer** 启动原生 `ZSEA.BIN`。它与 KIV 共用图像解码及渲染，带独立的浏览工具栏。Page Up／Down 浏览目录中的图像，Home／End 跳到首尾，`0` 适应窗口，`/` 显示 100%，`+`／`-` 按原版的 1% 至 5000% 档位调节。方向键移动放大的视图，Enter 在窗口和全屏间切换。按 `I` 查看文件路径、字节数、原始宽高和解码色深。按 `S` 可选择名称、类型、日期、大小四种目录排序，默认按类型，主排序键相同时按名称。FAT32 使用最后写入时间，ISO 9660 使用目录记录的本地时间。JPEG 和 XBM 解码见 §184。

按 `O` 可调整幻灯片间隔、方向键步长、预览文件名叠加及双线性缩放。方向键或鼠标选项，Enter 或 OK 应用，Esc 或 Cancel 放弃。排序和这些选项使用原版的 `Variables` 键名，保存到 64 位版的 `/SETTINGS/ZSEA.INI`。双线性缩放覆盖预览和全屏。原版的外部插件仍待移植。

## 183. USB HID 绝对坐标

xHCI 可以接管报告模式指针，包括 QEMU 的 `usb-tablet`。驱动从 HID 描述符识别无 Report ID 的按钮字节、16 位绝对 X/Y 和可选滚轮，用当前输出尺寸和合成器共用的缩放计算将坐标映射到桌面。已有 PS/2 和 USB Boot 鼠标继续沿用各自的输入路径。QEMU 在禁用 8042 和 USB 相对鼠标的场景下，在 1280×768 的输出中用绝对坐标跨过左右留边，双击打开 Tinypad。

报告模式指针也支持带 Report ID 的布局。驱动按 ID 分别累计输入字段偏移，支持按钮字节加 8 位相对轴或 16 位绝对轴，以及可选滚轮。读取时核对包首 ID，跳过同接口的其他报告。QEMU 夹具给平板加入第二个报告 ID，验证无关报告不移动指针、正确 ID 仍能双击打开 Tinypad。任意位偏移与更宽字段见 §228。

USB Boot 键盘通过异步控制 OUT 报告更新 Caps Lock、Num Lock 和 Scroll Lock 指示灯。锁定状态跨普通按键和键盘重接保留。QEMU 验证了三盏指示灯的组合变化及设备对输出报告的确认。

## 184. 原生 JPEG 和 XBM 解码

KIV、zSea、ANIMAGE 和 Image Filtering 共用原生 JPEG 解码器，覆盖 8 位灰度、RGB／YCbCr、CMYK／YCCK、基线及渐进扫描。`JPG`、`JPE` 和 `JPEG` 文件关联到 KIV，两个查看器也可翻页浏览这些扩展名。解码在各进程的私有堆中完成，文件完整读入且解码成功后才替换旧图，错误时收回临时堆空间。

解码器来自原版源码树中 MuPDF 随附的 Independent JPEG Group libjpeg 9d。移植添加了原生文件读取、堆分配和错误处理，生成配置去掉了桌面应用未使用的内部 IDCT 缩放、快速／浮点 IDCT 和调色板量化。日常构建使用已生成的 x86-64 汇编，由 fasm2 汇编。修改绑定后用 `python3 tools/gen-jpeg.py` 重新生成。授权随源码和镜像提供。[IJG 原始说明](../user/common/jpeg/README.ijg)

QEMU 校验了基线、渐进、灰度和 CMYK 图像的像素，覆盖超出单次读取的 JPEG 注释段、损坏文件回退、zSea、ANIMAGE 转出 BMP 和 Image Filtering 滤镜处理。

KIV 和 zSea 也可打开、浏览和缩放 XBM。解码支持 X11 字节数组与 X10 短整数数组，按每行边界跳过填充位。`XBM` 文件关联到 KIV。QEMU 逐像素核对两种数组的输出，并验证截断数据保留旧图。修改解码器后用 `python3 tools/gen-xbm.py` 重新生成。

## 185. xHCI 的 USB 2.0 Hub 枚举

开机读取 Hub 描述符，为下游端口供电并等待去抖，再复位已连接端口。xHCI 保留各 Hub 的设备上下文和 EP0 控制环，按级联拓扑给下游设备填写 Route String 和根端口号。高速 Hub 后面的低速或全速设备携带事务转换器的 Hub Slot ID 和端口号。现有 HID 和 Mass Storage BOT 驱动沿用原来的绑定流程。 [Intel xHCI 规范](https://cdrdv2-public.intel.com/625472/625472_xHCI_Rev1_2b.pdf)

本版同时支持最多四个 USB 2.0 Hub，覆盖每个 Hub 的 1–15 号下游端口。QEMU 验证了两个带独立端口供电的级联全速 Hub，键盘、鼠标和 FAT32 BOT 磁盘可在同一拓扑下使用。测试用鼠标打开 Tinypad，用键盘修改磁盘文件，退出后直接核对磁盘镜像中的写入。USB 3.x Hub 尚待移植，高速 Hub 的事务转换尚待真机验证。

桌面运行中，驱动通过控制器端口事件处理根端口变化，用异步 EP0 请求轮询各 Hub 的下游端口。每个 Hub 有自己的 DMA 状态缓冲区。设备或级联 Hub 拔出时，驱动按根端口和路由前缀撤销对应分支的输入和存储后端，保留兄弟分支。控制器确认 Disable Slot 后才释放设备上下文，先释放子设备，再释放其 Hub。新设备经去抖、复位和枚举后绑定可用的 HID 或 BOT 驱动，运行时接入的 Hub 也会扫描其下游。

USB 磁盘拔出时，文件系统撤销卷、缓存和旧句柄。插入替换磁盘后重新识别 FAT32，优先复用所撤销的物理槽和卷号。QEMU 覆盖了 Hub 持续轮询、级联 Hub 拔出和同级键盘保留、根端口热插拔、新 Hub 下游鼠标接入、替换磁盘读回，以及 USB 磁盘与 RAM、VirtIO 盘共存。[测试文档](TESTING.md#usb-20-hub)

卷快照会标记空的 USB 和 SD 卷槽。USB、SD、临时盘及文件镜像的挂载变动会更新介质序号，使用快照的文件管理器据此作废待确认操作，避免把旧盘的文件请求作用于替换介质。QEMU 验证了 Files 从被拔出的 USB 卷退回系统卷，SD 更换仍能复用原卷号。

## 186. 多页共享内存与 Shared resources

系统调用 10 的子功能 27、28 打开和关闭按 64 位键命名的共享区。创建独占键名，最大 1 MiB，共有 16 个对象槽。创建者有写权限，其他进程以只读方式访问，所有映射均禁止执行。打开时返回虚拟基址和实际字节数。显式关闭、正常退出和异常退出都撤销映射，最后一个引用释放时归还物理页。原有单页共享内存及其 futex 继续使用原接口。

Development 菜单的 **Shared resources** 启动原生查看器。首次打开会按需启动隐藏的后台发布进程。它将原版的 `ICONS32`、`ICONS18`、`ICONS18W`、`CHECKBOX` 和 `RESHMETA` 发布到共享区。查看器可用鼠标或 Tab 切换资源，关闭查看器后服务继续运行。当前工作色来自原生桌面配色。资源通过 `python3 tools/gen-reshare-assets.py` 从原版工作树重生成。[测试文档](TESTING.md#shared-resources)

## 187. FT232 USB 串口

xHCI 识别单接口 FT232（`0403:6001`），以 COM5 提供给 Terminal 和已有的原生串口系统调用。支持波特率、数据位、校验、停止位和进程独占。驱动用异步 USB bulk 传输接收和发送，接收时解释 FTDI 的两个状态字节，软件队列沿用原生串口接口。关闭拥有者时撤销挂起的接收，防止上一个进程的接收占用新会话。拔出时使打开的端口失效，等控制器释放旧设备槽后才复用传输环。当前支持一只 FT232。

QEMU 验证了运行时接入、超过队列容量的双向传输、帧格式、独占、进程退出重开、关闭后收到的新数据，以及拔出后由替换设备接管同一端口。真机 FTDI 和其他芯片型号仍待验证和移植。[测试文档](TESTING.md#原生串口)

## 188. Classic KFM 双栏文件管理器

System → File Managers → **Classic KFM** 启动独立的原生程序。左右栏保留各自目录、光标和排序方式。Tab 切换活动栏，Alt+F1／F2 选择物理卷、临时盘或文件镜像，Ctrl+F3 至 F6 依次按名称、类型、大小和修改日期排序，Insert 标记条目。Enter 使用系统文件关联打开，F4 用 Tinypad 编辑。F5、F6 将文件或目录树复制、移动到另一栏，F7 新建文件夹，F8 和 Delete 先确认再删除。

Alt+Enter 统计所选条目的大小、文件数和目录数，Shift+W 与 Ctrl+W 分别请求 KIV 平铺、拉伸壁纸。当前每栏显示至多 1024 个条目，目录统计递归到第八层。QEMU 从原版菜单进入，验证两栏浏览、选卷和排序、目录统计、复制标记文件、移动目录树、新建与确认删除。原版尚有其他交互和样式细节待对照。[测试文档](TESTING.md#classic-kfm)

选盘菜单同时列出 PCI IDE 和 AHCI 上的 ATAPI 光驱。按 Insert 关闭托盘，Delete 弹出光盘，Enter 尝试打开光驱对应的挂载卷。QEMU 验证了从 KFM 操作 IDE 光驱，并在托盘重新装入后打开其卷。

## 189. USB CDC-ECM 以太网

xHCI 从 USB 配置描述符查找 CDC-ECM 接口，通过 Union 描述符选择对应的数据接口，再从 USB 字符串读取网卡的 MAC。收发通过异步 bulk 传输接入现有 IPv4 栈，支持 1500 字节 MTU 和整包长度的 USB 短包终止。网络状态和设置窗口显示 USB CDC-ECM。系统择一使用网卡，启动时优先绑定可用的 PCI 网卡。

拔出 USB 网卡会让现有网络会话失效。xHCI 禁用设备槽后才回收 DMA 传输环，新网卡接入时重新读取网络设置。QEMU 验证了 ARP、ICMP、整包长度、连续近 MTU 收发、桌面 Ping、DNS、TFTP、静态网络设置和网卡替换。链路通知见 §193。[测试文档](TESTING.md#usb-网卡)

## 190. CDC-ACM USB 串口

xHCI 从 CDC Union 描述符选择 ACM 控制接口对应的数据接口，并将串口注册为 COM6。Terminal 和原生串口系统调用可设置波特率、数据位、停止位和校验，打开时置位 DTR 和 RTS，关闭时撤销。COM5 上的 FT232 与 COM6 共用串口收发实现，每路各有独立的控制端点游标、软件队列和 DMA 缓冲。进程退出或设备拔出时收回串口所有权。

QEMU 夹具验证了 CDC 接口选择、xHCI 控制请求和数据阶段、双向 bulk 数据、队列回卷及关闭时撤销接收。QEMU 也验证了 FT232 的原有收发和热插拔，以及 Terminal 的 COM2 行为。当前接入一路 CDC-ACM。CDC 串口通知、多路设备及实物仍待支持或验证。[测试文档](TESTING.md#原生串口)

## 191. USB RNDIS 以太网

xHCI 识别原版支持的三类 RNDIS 控制接口，使用第一个支持的 USB 网络配置。驱动经控制端点完成初始化、读取当前 MAC、打开定向和广播接收。设备经 USB 传来的以太网帧经过长度和偏移检查后交给原生 IPv4 栈。RNDIS 与 CDC-ECM 共用 DMA 传输和热拔插处理，PCI 网卡仍优先。

QEMU 验证了 USB 包边界、连续近 MTU 收发、桌面 Ping、DNS、TFTP、静态网络设置和更换 USB 网卡。CDC-ECM 的原有收发和热插拔也通过。实体 USB 网卡和手机 USB 网络共享仍待验证，链路通知及设备端 Keepalive 见 §193。[测试文档](TESTING.md#usb-网卡)

## 192. USB CDC-NCM 以太网

xHCI 识别 CDC-NCM，读取 MAC，协商 NTB16 和输入块容量，再启用数据接口。接收可在一个最多 64 KiB 的块中解析链式数据报表，将多帧以太网数据逐帧交给 IPv4 栈。发送沿用原版每块单帧的路径，并按设备要求对齐数据报及其指针表。

QEMU 夹具执行真实驱动，验证枚举、控制请求、物理 DMA 对齐、包边界终止、多帧接收及越界和循环表处理。CDC-ECM 与 RNDIS 的虚拟网卡收发、桌面 Ping 和热插拔回归通过。CDC-NCM 的实体设备与 NCM 1.1 扩展仍待验证或移植。[测试文档](TESTING.md#usb-网卡) [USB-IF NCM 规范](https://www.usb.org/sites/default/files/NCM11.pdf)

## 193. USB 网卡链路状态

CDC-ECM、CDC-NCM 和 RNDIS 共用独立的 xHCI 中断 IN 端点。前两者处理 CDC 载波通知，RNDIS 在收到通知后异步读取控制端点消息，处理介质连接、断开和设备发起的 Keepalive。

网卡仍连接而载波断开时，Network status 保留网卡名称并显示 `Link down`。内核暂停收发与 DHCP，保留已有 IP 配置。载波恢复后恢复收发，尚未完成的 DHCP 获取重新发起。QEMU 夹具可注入载波变化和 RNDIS 控制消息。实体拔插网线、USB 手机共享和连接速率显示仍待验证或移植。[测试文档](TESTING.md#usb-网卡) [Microsoft RNDIS 保活协议](https://learn.microsoft.com/en-us/windows-hardware/drivers/network/remote-ndis-keepalive-cmplt)

## 194. WebView 内嵌 JPEG

WebView 的 `<img>` 支持本地和 HTTP JPEG，以文件签名识别图片，兼容无扩展名的 URL。浏览器沿用原生 IJG 解码器，按剩余缓存容量保留像素样本，并使用原图比例排版。成功后才发布缓存条目，损坏文件继续显示替代文本。HTTP 图片上限从 128 KiB 提高到 1 MiB。

QEMU 从桌面启动 WebView，验证损坏图片后的本地渐进 JPEG，以及超过旧上限的 HTTP JPEG。原 Welcome 页面、远程 PNG、重定向、相对链接和浏览历史继续通过。[测试文档](TESTING.md#jpeg-和-xbm-解码)

## 195. WebView 排版与纯文本

补齐原版有序列表、删除线、代码文本、水平分隔线和正文颜色。已知的段落与文字元素可设置行内前景色、背景色、粗体、斜体、下划线、保留空白与文字对齐。自动换行可以在连字符后断开，链接和图片继续使用排版后的坐标。[原版 WebView 标签实现](https://raw.githubusercontent.com/KolibriOS/kolibrios/1df7b2fd4c07b92141e0afeb94aec341e4df2004/programs/cmm/browser/TWB/set_style.h)

本地非 HTML 文件与 `Content-Type: text/plain` 的 HTTP 响应按纯文本显示，保留换行，并原样显示标签与实体。CSS 样式表和复杂布局仍待移植。[测试文档](TESTING.md#webview-排版与纯文本)

## 196. WebView 延迟加载与内嵌图片

图片地址按原版顺序查找 `data-large-image`、`data-src` 和 `src`。支持 Base64 内嵌的 PNG、JPEG 和 GIF，按文件签名选择解码器。内嵌图片使用单独缓冲，页面重排时可以继续解码已下载的图片。GIF 与 KIV 共用 LZW、调色板和交错行代码，WebView 显示首帧，透明区域显示页面底色。[原版 WebView 图片实现](https://raw.githubusercontent.com/KolibriOS/kolibrios/1df7b2fd4c07b92141e0afeb94aec341e4df2004/programs/cmm/browser/TWB/set_style.h)

QEMU 验证本地、HTTP 和内嵌 GIF，无填充的 Base64 PNG、损坏 Base64 的替代文本以及延迟加载地址的优先级。KIV 的动画、有限与无限循环、透明度、交错扫描和全屏播放回归通过。[测试文档](TESTING.md#webview-排版与纯文本)

## 197. WebView 字符编码

WebView 可以按 UTF-8、CP866、Windows-1251、KOI8-R、KOI8-U 和 ISO-8859-5 解码正文、标签页标题与图片替代文本。自动模式依次检查 UTF-8 BOM、HTTP Content-Type 参数、HTML meta 或 XML 声明，再验证 UTF-8，最后回退到 CP866。HTML 声明在文档开头的 1024 字节内识别。CP866 框线字符复用原版字库，图片和链接地址仍取自页面原始字节。[原版 WebView 编码处理](https://raw.githubusercontent.com/KolibriOS/kolibrios/1df7b2fd4c07b92141e0afeb94aec341e4df2004/programs/cmm/browser/TWB/set_style.h#L133-L158)

点击窗口右下角的编码标签可切换编码或恢复自动识别。页面在原滚动位置重排，手动设置随当前标签页的历史条目保存。WebView、HTTPGet 和 Downloader 的 QEMU 定向用例全部通过，更新后的 Ventoy 镜像通过 EFI 分区与桌面 RAM 盘检查。[测试文档](TESTING.md#webview-排版与纯文本)

## 198. WebView 源代码、框架链接与 Internet Shortcut

主菜单的 View source 和 Ctrl+U 在独立标签页打开当前文件或 HTTP 页面的原始文本。启动参数 `-source <地址>` 可以直接进入源代码视图。源代码视图使用页面编码、保留标签和换行，历史项记录当前显示模式。编码菜单补齐 Windows-1252，页面与标题可以显示欧元符号及西欧常见标点。[原版 WebView 菜单与源代码入口](https://raw.githubusercontent.com/KolibriOS/kolibrios/1df7b2fd4c07b92141e0afeb94aec341e4df2004/programs/cmm/browser/WebView.c#L773-L823)

iframe 按原版显示为 IFRAME 链接，通过页面地址解析相对路径。Files 可将 `.url` 交给 WebView，浏览器读取 InternetShortcut 的 URL 并在同一个历史项里打开目标。连续跟随四次后停止，避免文件之间循环跳转。原版已禁用 HTML meta refresh，当前版本保持该行为。[原版 iframe](https://raw.githubusercontent.com/KolibriOS/kolibrios/1df7b2fd4c07b92141e0afeb94aec341e4df2004/programs/cmm/browser/TWB/set_style.h#L104-L117) · [原版 Internet Shortcut](https://raw.githubusercontent.com/KolibriOS/kolibrios/1df7b2fd4c07b92141e0afeb94aec341e4df2004/programs/cmm/browser/WebView.c#L491-L509) · [原版跳转逻辑](https://raw.githubusercontent.com/KolibriOS/kolibrios/1df7b2fd4c07b92141e0afeb94aec341e4df2004/programs/cmm/browser/WebView.c#L707-L726)

QEMU 的 WebView 和 Files 关联用例通过，更新后的 Ventoy 镜像通过 EFI 分区与桌面 RAM 盘检查。[测试文档](TESTING.md#webview-排版与纯文本)

## 199. WebView 链接菜单

右键链接可在新标签页或新窗口打开、复制解析后的地址，或将普通 HTTP 下载交给原生 Downloader。中键直接打开新标签页，菜单可用方向键、Enter 和 Esc 操作。正文、iframe 链接及带链接的图片共用命中检测。下载图片引发页面重排时，菜单继续使用打开时解析出的地址。[原版 WebView 链接菜单](https://raw.githubusercontent.com/KolibriOS/kolibrios/1df7b2fd4c07b92141e0afeb94aec341e4df2004/programs/cmm/browser/WebView.c#L758-L771)

跨文档链接和新标签页可定位目标页面的锚点。复制地址使用系统剪贴板，下载保留相对链接解析出的 HTTP 主机和路径，并在调用 Downloader 前编码其参数分隔符。这一批沿用当时的 127 字节进程启动参数上限，第 200 节补充了长参数支持。

WebView、剪贴板和 Downloader 的 QEMU 定向用例通过，核对了复制出的地址、独立窗口、图片链接的目标锚点及下载后的 FAT32 文件。更新后的 Ventoy 镜像通过结构与应用载荷检查。[测试文档](TESTING.md#webview-排版与纯文本)

## 200. 原生进程长启动参数

系统调用 10 的进程启动操作逐页复制 NUL 结尾的参数，读取到终止符即结束。声明 `K64APP01` 程序头偏移 16 的位 0 后，启动参数最多 4095 字节加一个 NUL，入口仍从 RDI 读取参数。未声明该位的程序及原有 CHIP-8 装载路径沿用 127 字节上限。超过容量或跨入无效用户页返回错误，路径与进程消息沿用各自的原有容量。

WebView 和 Downloader 声明该标志。浏览器可以把长链接完整传给新窗口和 Downloader，下载仍按 HTTP 客户端的 2047 字节 URL 容量检查编码后的地址。[测试文档](TESTING.md#qemu-原生程序和可写-fat32)

四核 QEMU 原生探针通过跨页、边界和兼容性用例。WebView 与 Downloader 的定向用例也通过，宿主 HTTP 服务核对了完整的长查询参数，下载文件从 FAT32 读回一致。Ventoy 镜像已更新并通过结构和应用载荷检查。

## 201. Run 长命令与剪贴板

桌面 Run 对话框使用第 200 节的长启动参数接口。Ctrl+V 粘贴单行 UTF-8 文本，Ctrl+A 可整行替换。方向键、Home、End、Backspace 和 Delete 按字符边界编辑，输入框会随光标横向滚动。可输入带引号的路径和参数，程序名仍可简写。Run 本身也接受命令参数并尝试直接启动。

程序路径最多 127 字节，目标应用声明支持长参数时可接收最长 4095 字节的参数。WebView 和 Downloader 的 QEMU 定向用例通过，覆盖剪贴板替换后启动长地址以及原有短命令。Ventoy 镜像已更新并通过结构检查。[测试文档](TESTING.md#webview-排版与纯文本)

## 202. Terminal 与 Shell 长命令

Terminal 的本地 Shell 会话支持 Ctrl+V 粘贴单行 UTF-8 文本。输入通过原有的非阻塞 console 接口分批送入，Shell 回显和 Terminal 读取输出可同时推进。Shell 命令行可容纳带引号的程序路径和 4095 字节参数，超过命令行容量时丢弃该行并给出提示。

本地会话的 UTF-8 解码状态跨 console 读取保存，显示按字符换行，Backspace 按字符回退。串口会话继续使用其 ANSI 和 CP866 渲染路径。[测试文档](TESTING.md#qemu-shell-与-terminal)

QEMU 用例通过了超过 1 KiB 的剪贴板命令、跨读取边界的 UTF-8 字形、Shell 文件操作与退出状态，以及 COM2 串口 Terminal 的回归检查。Ventoy 镜像已更新并通过结构与应用载荷检查。

## 203. Shell 长文件名与命令历史

`ls` 通过 UTF-8 目录枚举显示长文件名，旧的 8.3 名称用于没有长名的目录项。默认按 Terminal 的可见宽度排列多列，`ls -1 [目录]` 启用单列。Shell 可将带空格的路径放在引号中交给 `cat`、`cd`、`cp`、`mv` 等命令。

Shell 最多保存十条不同的非空命令，可用上、下方向键调出后编辑或执行，也可用 `history` 从旧到新查看。Terminal 把方向键通过本地 console 输入传给 Shell，回显擦除按 UTF-8 字符和换行处理。[测试文档](TESTING.md#qemu-shell-与-terminal)

QEMU 本地控制台用例通过了西里尔字母文件名、带空格路径、单列和多列表格、方向键召回及修改后执行。原有文件操作、输出滚动、会话重启和 COM2 串口用例继续通过。Ventoy 镜像已更新并通过结构及应用载荷检查。

## 204. Shell 批处理

Shell 可直接执行以 `#SHS` 开头的脚本，`run 路径` 也支持该格式。脚本按行读取，支持 UTF-8 BOM、LF、CRLF、CR、注释和末尾无换行的命令。脚本与调用者共享当前目录，文件按流读取，最多同时嵌套六层。无效文本或超长命令会终止当前脚本并给出错误。

裸命令依次查找当前目录、`/sys`、`/k/PROGRAMS` 和镜像根目录的 `/PROGRAMS`。Shell 和 Terminal 可转交启动命令。空启动先查找 `PROGRAMS/.shell`，再查找 `SETTINGS/.shell`，两者都支持 `/k` 绑定和镜像根目录。[测试文档](TESTING.md#qemu-shell-与-terminal)

QEMU 通过了启动配置、混合换行、嵌套、当前目录共享、末行执行和启动参数转交检查。非法行没有执行，递归脚本在第六层停止继续嵌套。原有 Shell 操作和 COM2 串口用例均通过，Ventoy 镜像已更新并核对应用载荷。

## 205. Shell echo 文件重定向

按原版语法，`echo 文本 > 文件` 覆盖文件，`echo 文本 >> 文件` 追加到原内容。引号内的 `>` 按普通字符输出，目标路径可用引号包住。文件输出沿用原版的 LF CR 行尾，交互显示沿用 Terminal 换行。脚本和交互命令使用同一实现。

系统调用 11 的子操作 14 按路径追加到 FAT32 文件，或创建缺失的目标。现有 FAT 链经校验后复制到暂存链，追加的数据写入同一条暂存链。新内容提交前保留旧链、目录项和文件属性，空间不足时回收暂存链。[测试文档](TESTING.md#qemu-shell-与-terminal)

QEMU 控制台用例通过了文件创建、覆盖、跨扇区追加、只读拒绝和脚本重定向。近满 FAT32 用例核对追加失败后旧文件内容、已分配簇和两份 FAT。更新后的 Ventoy 镜像已核对内核和 Shell 载荷。

## 206. Shell 系统查询

`date` 显示 RTC 日期和时间，`uptime` 读取系统启动后的单调节拍，`sleep` 沿用原版的百分之一秒单位。`free` 显示页分配器管理的总量、空闲量和已用量。`ps [名称]` 显示 PID、进程名和私有用户内存，名称过滤忽略 ASCII 大小写。

系统调用 13 增加子操作 85 和 86。85 在 RAX 与 RDX 返回受管理和空闲的物理字节数。86 按 56 字节返回扩展进程快照，新增字段为私有用户内存 KiB，计入代码、数据、堆、工作区和原生库页。进程控制块、页表和共享映射不计入该字段。原进程查看器继续使用子操作 1 的 48 字节快照。[测试文档](TESTING.md#qemu-shell-与-terminal)

QEMU 控制台用例通过了五个查询与休眠命令及原有 Shell 行为。四核原生探针核对了内存接口、扩展进程快照的缓冲区错误，以及堆增减一页时的私有内存计数。更新后的 Ventoy 镜像已核对内核和 Shell 载荷。

## 207. Shell 文件维护命令

`mkdir PATH` 逐层创建缺失的目录，接受原版的两种路径分隔符。`ren PATH NAME` 在原目录内改名，支持带空格的长文件名。`rmdir PATH` 只删除空目录，内核在同一次操作中检查对象类型。`touch FILE` 创建空文件，或原地更新现有文件的访问日期和修改时间，保留文件数据、创建时间和属性。

系统调用 11 增加子操作 15 和 16，分别用于删除空目录和执行 FAT32 文件时间更新。Shell 在子操作 16 中传入按系统时间转换的 FAT 日期和时间。创建空文件时，内核在发布目录项时一并写入时间字段。[测试文档](TESTING.md#qemu-shell-与-terminal)

QEMU Shell 与 Terminal 用例通过。宿主直接读取测试镜像，核对目录结构、长文件名、FAT32 日期字段、现有文件簇号和原始字节。Ventoy 镜像已更新并通过引导分区与载荷检查。

## 208. Shell 进程控制

`kill PID` 请求退出指定进程，`kill all` 向当前 Shell 之外的进程发送退出请求，`pkill NAME` 按忽略 ASCII 大小写的完整进程名请求退出所有匹配项。命令沿用进程查看器的退出接口。

`waitfor [PID]` 每十个系统节拍检查目标是否仍在运行，省略 PID 时使用最近一次后台启动或 `ps NAME` 匹配的 PID。直接输入可执行文件路径以及 `run -b PATH` 均在后台启动并显示 PID。`run PATH` 会等待程序结束并显示退出状态。直接输入脚本路径仍在当前 Shell 执行脚本。[测试文档](TESTING.md#qemu-shell-与-terminal)

QEMU Shell 与 Terminal 用例通过。新增用例确认目标窗口退出后脚本才继续，并用大小写混合的名称结束两个同名进程，同时覆盖已退出 PID、无匹配项和参数溢出。Ventoy 镜像已重新打包并通过载荷检查。

## 209. Shell 别名和文件查看

`alias NAME=COMMAND` 在当前 Shell 会话定义一条别名，`alias` 按定义顺序列出全部条目。别名匹配去掉首尾空白的完整命令行，允许连续展开，遇到循环时报告错误。内置命令先于别名解析。启动配置、脚本和交互输入共用同一张别名表。

`more FILE` 沿用原版的连续文本输出行为。文件经 Shell 的流式读取路径输出，可以用 Terminal 的 Page Up 和 Page Down 回看。[测试文档](TESTING.md#qemu-shell-与-terminal)

QEMU Shell 与 Terminal 用例通过，覆盖启动配置中的别名、完整命令行匹配、多级展开、循环和大文件滚动。Ventoy 镜像已更新，内嵌的 Shell 与本次汇编产物逐字节一致。

## 210. 启动 RAM 盘路径

原生文件接口支持原版的 `/rd/1` 和 `/rd/1/...`。路径按包含启动 RAM 盘的块设备查找实际分区，Shell 生成的 `0:/rd/1/...` 也可使用。直接从 VirtIO 等外部介质启动且未加载 RAM 盘时，访问该路径会返回不存在。RAM 盘读写继续使用同一 FAT32 卷及缓存，改动仅保留在本次运行中。

QEMU 用例通过 `/rd/1` 写入启动 RAM 盘，再从卷 0 回读。未加载 RAM 盘的用例在外部盘放置同名目录，确认该目录不会被当作 RAM 盘。

`/rd` 本身现在也能作为只读设备目录打开和查询。短目录记录与 UTF-8 目录记录均按挂载顺序返回编号分区，编号与文件查找共用同一张挂载表。当前验证覆盖单分区 RAM 盘。

## 211. KIV 的 ZX Spectrum 屏幕文件

KIV 和共用查看器核心的 zSea 可打开 `.z80` 屏幕文件。支持原版的 6912 字节转储及带 17 字节前缀的 6929 字节变体。查看器解码 256×192 的交错位图和字符格色彩属性，支持亮色及周期性交换前景、背景的 FLASH 属性。桌面文件关联与查看器的同目录浏览均识别该扩展名。

QEMU 通过 KIV 核对两种布局、像素颜色、两个 FLASH 相位及损坏文件回退。zSea 的菜单、缩放、全屏和设置专项用例通过。Ventoy 镜像已更新并通过载荷检查。[测试文档](TESTING.md)

## 212. KIV 与 zSea 的 TIFF 解码

两款查看器共用原生 TIFF 解码器，桌面关联 `.tif` 和 `.tiff`。读取经典 TIFF 的首幅图像，支持大小端、条带存储、原始数据、PackBits、LZW 和水平差分还原。可显示灰度、索引色及 RGB 图像，处理平面分离和方向标记。文件越界、条带解压不完整时保留当前图像。[Adobe TIFF 6.0 规范](https://pdfa.org/wp-content/uploads/2020/07/TIFF6.pdf)

分块 TIFF、BigTIFF 和多页浏览尚未实现。

QEMU 已核对三种编码的像素、多条带、水平差分、同目录浏览和损坏文件回退。宿主验证补充覆盖了大端平面 RGB、方向转换和 16 位水平差分。Ventoy 镜像已更新并通过载荷检查。

后续补齐原版的 CCITT 1D 压缩方式。支持两种字节内位序、两种黑白样本解释、逐行字节对齐和连续长游程。条带遇到非法码字、游程超出图宽或读到末尾时会中止装载。[TIFF 6.0 §10](https://www.itu.int/itudoc/itu-t/com16/tiff-fx/docs/tiff6.pdf#page=43)

宿主用 libtiff 编码后逐像素对照两种位序、黑白样本解释和超过 2560 像素的长游程。QEMU 验证了四条带 CCITT 1D 图像和非法码字回退，zSea 专项用例通过。

## 213. IDE 和 SATA 设备路径

原生文件接口支持原版的 `/hdN` 和 `/sdN`。IDE 盘号来自控制器、通道和主从位置，保留空位。SATA 盘按发现顺序编号，ATAPI 光驱单独编号。设备目录列出该盘已挂载的分区，例如 `/hd1/1`。设备路径和原有数字卷路径共用同一个 FAT32 卷、缓存和句柄状态。Shell 在其他卷时也可通过绝对路径进入设备目录。

设备目录中的分区号按当前可挂载分区排列。混有原版可识别而 64 位版尚未支持的文件系统时，分区号可能与原版不同。

QEMU 双拓扑验证通过。混合拓扑核对 `/sd0`、`/hd1`、`/hd3`，双 AHCI 控制器拓扑核对 `/sd0` 至 `/sd2`。两项均验证设备路径写入、数字卷回读、分区目录和实际磁盘内容。RAM 盘启动与 `/rd` 用例通过，Ventoy 镜像已更新。

## 214. USB 存储设备路径

当前 BOT 驱动挂载的 USB 磁盘可通过原版路径 `/usbhd0` 浏览分区，通过 `/usbhd0/1` 访问第一个 FAT32 分区。设备路径和数字卷路径共用卷状态。拔盘时撤销设备路径，并让已打开的文件和设备目录句柄返回 I/O 错误。装入替换盘后重新发布路径，应用重新打开即可读到新盘。

此阶段的实现使用单磁盘 BOT。多盘支持见 §215。

QEMU 通过设备路径写入原盘，拔出后用 Ring 3 探针确认旧文件和目录句柄均返回 I/O 错误，再通过同一路径读回替换盘的不同内容。USB 写保护和冷启动回读用例通过，Ventoy 镜像已更新。

## 215. USB BOT 多盘挂载

每块 USB BOT 磁盘拥有独立的 Bulk 环、命令和状态缓冲区、数据缓冲区及写保护状态。块层按介质槽分发 I/O，文件系统以 `/usbhdN` 发布对应磁盘。拔出一块磁盘时只撤销它的卷和句柄。控制器确认释放该设备槽后，替换盘才可复用对应的 DMA 内存。

驱动可保留四个 BOT 设备上下文，实际挂载数量还受系统的物理介质槽和 FAT32 卷数限制。此阶段只使用 LUN 0，多 LUN 见 §216。

QEMU 验证两块 USB 盘分别落盘、拔掉首盘后次盘仍可读、旧句柄失效及替换盘复用路径。USB 独立启动、只读保护、冷启动回读、BOT 错误恢复及级联 Hub 下游更换均通过。运行时插入用例同时核对 RAM、VirtIO 和 USB 盘，确认 Files 隐藏拔出的卷而保留其余卷。

## 216. USB BOT 多 LUN

驱动用 GET MAX LUN 发现同一 BOT 接口上的逻辑单元，最多检查 LUN 0–15。若设备对该可选请求返回 STALL，恢复默认控制端点后继续探测 LUN 0。每个可用逻辑单元有独立的容量、写保护状态和 `/usbhdN` 名称，同一接口共享 Bulk 环。拔出接口会一起撤销它的逻辑单元及句柄。当前仍受物理介质槽和 FAT32 卷数限制。读卡器空槽和换卡见 §218。UAS 仍待实现。[USB BOT 规范](https://www.usb.org/sites/default/files/usbmassbulk_10.pdf#page=7)

QEMU 验证同一接口的三个 LUN，前两个可独立写入，第三个拒绝写入。拔出接口后旧句柄失效，替换盘可重用路径。独立双盘和 EP0 STALL、BOT 错误恢复专项也通过。Ventoy 镜像已更新并通过载荷检查。

## 217. USB BOT 的 64 位扇区地址

当 READ CAPACITY(10) 返回饱和值时，驱动改用 READ CAPACITY(16) 查询末尾扇区，并以 64 位保存扇区总数。单批传输的最后一个扇区超出 32 位地址范围时，使用 READ(16) 或 WRITE(16)。可用 32 位地址表示的请求继续使用原有命令。当前块层仍使用 512 字节逻辑扇区。[T10 SCSI Block Commands](https://t10.org/ftp/t10/document.05/05-344r0.pdf)

QEMU 从位于 LBA 2³² 之后的 GPT FAT32 分区独立引导，完成文件读取、写入、宿主字节核对和冷启动回读。Ventoy 镜像已更新并通过载荷检查。

## 218. USB BOT 读卡器换卡

驱动按 SCSI INQUIRY 的 RMB 位发现可移除介质，空槽保留 LUN 和 `/usbhdN` 编号。后台轮询 TEST UNIT READY。收到无介质或介质变化的 sense 后，只撤销对应 LUN 的 FAT32 卷和旧句柄。检测到介质就绪后重新检查容量和写保护，再按原编号挂载。读写先遇到介质变化时也会立即撤销该卷。[T10 SCSI ASC/ASCQ 列表](https://www.t10.org/lists/asc-num.htm)

QEMU 验证了同一 BOT 接口的空槽启动、插卡、拔卡和直接换卡。拔卡后旧文件与目录句柄均失效，同接口另一 LUN 的已打开句柄继续可读。三 LUN、只读保护、冷启动回读和 BOT 错误恢复专项均通过。真机读卡器仍待验证。

## 219. 原生 VNC Viewer

经典菜单 **Network → Clients → VNC Viewer** 启动 `/PROGRAMS/VNCC.BIN`。连接地址接受 IPv4 或主机名，可指定 TCP 端口，默认 5900。程序支持 RFB 3.3、3.7、3.8，无认证和原版 VNC 密码认证，支持 Raw、CopyRect、RRE、TRLE 和远端桌面尺寸变化。画面按比例缩放，键盘、指针和滚轮转发给远端，F12 断开并返回地址输入。ZRLE 见 §220。远端光标见 §221。剪贴板同步及 TLS 仍待补齐。[RFC 6143](https://www.rfc-editor.org/rfc/rfc6143.html)

QEMU 验证了经典菜单启动、三个协议版本、DES 响应、四种编码的画面混合、键盘和鼠标报文、远端调整尺寸、异常更新拒绝和重新连接。Ventoy 镜像已更新并通过载荷校验。

## 220. VNC Viewer 的 ZRLE 压缩画面

VNC Viewer 可以与服务端协商 ZRLE。每个连接使用一个增量 zlib 解码流，跨矩形保留 32 KiB 字典；压缩数据可以分多次到达。解码器复用 TRLE 的颜色、调色板和游程处理，按 64×64 像素分块写入。每个矩形单独校验压缩边界及像素数量。[RFC 6143 §7.7.6](https://www.rfc-editor.org/rfc/rfc6143.html#section-7.7.6)

QEMU 专项验证首个 ZRLE 矩形跨 TCP 接收窗口，后续矩形复用字典，并拒绝像素数据之后的额外字节。还用打包镜像内的 VNC Viewer 连接真实 QEMU VNC 服务，逐点核对远端画面。 共用解码器的 KIV PNG、WebView、Shared resources 和 Unz 专项通过。Ventoy 镜像已重建并通过载荷校验。

## 221. 原生窗口光标与 VNC 远端光标

系统调用 13 的操作 87 可为调用者的窗口上传最大 64×64 的 BGRA 指针，设置热点和生效的客户区范围。桌面按窗口层级选择形状，绘制前保存光标下的像素，移动或换形状时恢复原图。Pipet 也使用这份背景取样。

默认光标直接使用 32 位内核加载的 `arrow.cur`。构建时解码原始调色板和透明遮罩，沿用左上角 `(0, 0)` 热点。[原版光标资源](../../kolibrios/kernel/trunk/video/arrow.cur)

VNC Viewer 接收服务端的 Cursor 更新，在远端画面范围内显示其热点和透明遮罩。超过 64×64 的形状围绕热点裁切；空形状隐藏该范围内的指针。指针移出远端画面或会话断开时显示本地箭头。[RFC 6143 §7.8.1](https://www.rfc-editor.org/rfc/rfc6143.html#section-7.8.1)

QEMU 验证了远端光标的热点、透明遮罩、空形状、背景恢复和区域外默认箭头。经典桌面、Pipet、Color Reference 和 zSea 全屏专项通过。Ventoy 镜像已重建并通过载荷校验。

## 222. VIA Rhine PCI 网卡

64 位驱动绑定原版列出的五个 VIA Rhine I、II、III PCI ID。启动时复位控制器、读取 EEPROM 中的 MAC 和 PHY 配置，使用 32 位链式 DMA 描述符收发。驱动通过 MII 轮询链路和双工状态，丢弃不完整或长度异常的接收描述符，发送超时后重建 DMA 环。Network status 和 Network devices 显示实际绑定的 VIA Rhine。[Linux VIA Rhine 驱动](https://raw.githubusercontent.com/torvalds/linux/master/drivers/net/ethernet/via/via-rhine.c)

QEMU 寄存器夹具覆盖 Rhine I、II、III 的代表性修订，验证了 PCI 枚举、MII、异常接收丢弃、描述符回卷、发送超时和链路恢复。DEC Tulip 与 USB RNDIS 的网络回归通过。Ventoy 镜像已重建并通过载荷校验，实体 Rhine 网卡仍待验证。

## 223. RDC R6040 PCI 网卡

原生驱动绑定 `17f3:6040`，用 32 字节链式描述符收发，轮询 MII 并按协商结果更新双工模式。初始化从固件读 MAC 和 MDC 时钟设置，发送挂起六秒后停掉 PCI 总线主控，再复位控制器和重建收发环。Rhine 和 R6040 共用链路协商判定。[Linux RDC R6040 驱动](https://raw.githubusercontent.com/torvalds/linux/master/drivers/net/ethernet/rdc/r6040.c)

QEMU 寄存器夹具验证了非默认 PHY 地址、异常接收丢弃、收发环回卷、看门狗复位及从全双工到半双工的链路重连。三代 Rhine 的共用 MII 回归通过。Ventoy 镜像已重建并通过载荷校验，实体 R6040 网卡仍待验证。

## 224. Myson MTD80x PCI 网卡

原生驱动覆盖原版的 MTD800、MTD803 和 MTD891。三种型号共用 32 字节链式 DMA 描述符，MTD803 读取片内 PHY 状态，MTD800 和 MTD891 通过 Clause 22 MDIO 扫描外接 PHY。MTD891 还启用增强描述符模式并处理千兆协商。DMA 错误或发送超时触发复位和收发环重建。[Linux Myson fealnx 驱动](https://linux.googlesource.com/linux/kernel/git/torvalds/linux/%2B/b341c1176f2e001b3adf0b47154fc31589f7410e/drivers/net/ethernet/fealnx.c)

三种型号均通过 QEMU PCI、MDIO 与 DMA 夹具，覆盖异常帧丢弃、描述符回卷、发送超时复位和断线后重新协商。三代 Rhine 与 R6040 的共用 MII 回归通过。Ventoy 镜像已重建并通过载荷校验。实体 Myson 网卡待验证。

## 225. SiS 900／7016 PCI 网卡

原生驱动绑定 `1039:0900` 和 `1039:7016`，覆盖原版启用的普通 EEPROM、APC 地址重载和共享 EEPROM 仲裁。通过 Clause 22 MDIO 探测 PHY 并更新速率与双工，使用 32 位链式 DMA 描述符收发。DMA 故障及发送超时触发复位与收发环重建。[Linux SiS 900 驱动](https://kernel.googlesource.com/pub/scm/linux/kernel/git/torvalds/linux/+/69050f8d6d075dc01af7a5f2f550a8067510366f/drivers/net/ethernet/sis/sis900.c)

QEMU 夹具通过 `03`、`84`、`91` 三个修订的测试，覆盖三种 MAC 读取路径、MDIO 读写、异常帧丢弃、DMA 回卷和发送超时后的重连。共用 PCI 电源唤醒逻辑的三代 Rhine 回归通过。Ventoy 镜像已重建并通过载荷校验。实体 SiS 网卡待验证。

## 226. e80 ZX Spectrum 模拟器

经典 **Other → Emulators → e80 (ZX Spectrum)** 启动原生 `E80.BIN`。移植复用原版 Z80 解释器和 48K ROM，通过原生窗口与输入接口提供 50 Hz 画面、两倍缩放、边框、亮色、FLASH 和键盘矩阵。Shift、Ctrl 和 Alt 对应原版的 CAPS SHIFT、SYMBOL SHIFT 和两者组合。

Files 关联 `.SNA`，启动参数或 F1 文件选择器可打开 48K 快照。F2 保存 `/BACKUP.SNA`，F3 恢复，F4 导出 `/SCREEN.SCR`，F12 复位。损坏或超出 48K 格式的快照会被拒绝，原运行状态保留。ROM 和解释器授权见随附说明。[e80 源码说明](../user/e80/UPSTREAM.md)

QEMU 验证了经典菜单启动、自制快照执行、键盘按下与释放、无效快照拒绝、备份恢复、SCR 导出和 ROM 复位。Ventoy 镜像已重建并通过载荷校验。

## 227. Uxn／Varvara 模拟器

原生 `UXN.BIN` 可从 Run 用 `uxn /路径/文件.rom` 启动，也可在 Files 打开 `.ROM`。保留原版的四颜色双图层画面、精灵混色、帧回调、F1 缩放和键鼠输入。Uxn 内存可通过 System 扩展端口访问 16 个 64 KiB bank。四路采样音频使用原生 48 kHz PCM，支持包络、循环和结束向量。两个 File 设备支持普通文件读取、写入、追加和删除，目录枚举待补。日期时间从系统 RTC 读取，控制台输出进入系统调试日志。[原版与上游接口](../user/uxn/UPSTREAM.md)

QEMU 验证了 ROM 加载、帧回调、精灵、普通文件读取、键鼠按下与释放、缩放和四路音频结束向量。宿主检查确认 PCM 左右声道独立输出。Ventoy 镜像已重建并通过载荷校验。

## 228. USB HID 指针位字段

xHCI 从 HID Report Descriptor 获取 X、Y、滚轮和前三个按钮各自的位偏移与位宽。坐标支持 1–32 位，相对位移按描述符做符号扩展，绝对 X/Y 分别按各自的逻辑最小值和最大值映射，并保留合成器的留边处理。解析器处理 Global Push／Pop、Usage 列表和范围以及 Report ID。报告模式按端点最大包长接收，忽略其他 ID 和截断报告。Boot 键鼠和 PS/2 保留原有路径。[USB HID 1.11 §6.2.2](https://www.usb.org/sites/default/files/hid1_11.pdf)

QEMU 专项通过，覆盖非字节对齐坐标、独立轴范围、按钮重排、未知 ID 和短包，以及普通相对鼠标、绝对平板、热插拔、键盘指示灯和 PS/2 回退。宿主用例验证了 12 位相对轴、跨字节滚轮和 32 位绝对轴。Ventoy 镜像已重建并通过载荷检查。

跨 Report ID 的指针字段见 §229。

## 229. USB HID 跨报告指针字段

同一个 Mouse Application 下，X、Y、滚轮和前三个按钮可以分属不同 Report ID。驱动只更新当前报告携带的轴和按钮，单轴绝对报告保留另一轴的位置，滚轮或坐标报告保留其他报告送来的按键状态。报告表在指针绑定成功时启用，后续设备枚举使用独立缓冲。其他 HID 应用、未选 ID 和截断包不会改动指针。[USB HID 1.11 §8.1–8.2](https://www.usb.org/sites/default/files/hid1_11.pdf)

QEMU 夹具把同一平板的 X、Y、按钮和滚轮分为四份报告，验证了双击、按键保持、未知 ID 和短包拒绝。宿主用例还覆盖不同应用集合之间的隔离。Ventoy 镜像已重建并通过载荷检查。实体组合设备仍待验证。数字化笔见 §230。

## 230. USB HID 数字化笔与单点触摸

xHCI 支持标准 HID Pen 和 Touch Screen 应用集合。笔的悬停更新坐标，笔尖和侧键映射为桌面指针按钮，离开感应范围时释放按键。单点触摸使用有效接触的位置，抬手时释放按键并保留最后位置。坐标和开关可分不同 Report ID 到达，缺少坐标时延后按下，避免点击旧位置。检测到无效触点时丢弃输入。[USB HID Usage Tables §16](https://usb.org/sites/default/files/hut1_21_0.pdf#page=162)

宿主用例覆盖笔尖和侧键分包、出范围释放、无效触点和延后点击。QEMU 笔与单点触摸夹具均能在宽屏留边模式下打开 Tinypad。Ventoy 镜像已重建并通过载荷检查。

压感、倾角、多指手势、I²C HID 和实体设备验证仍待完成。

## 231. SATA AHCI 运行时插拔

AHCI 保留已接管的控制器，包括启动时没有磁盘的控制器。桌面轮询端口的链路状态和 SATA 错误寄存器。拔盘时撤销受影响的卷及其镜像挂载，旧文件和目录句柄返回 I/O 错误。命令引擎停止后才允许复用 DMA 缓冲区。端口重新连接后分阶段执行 COMRESET 和 IDENTIFY，SATA 磁盘按原来的 `/sdN` 重新发布。另一个端口可以继续使用。[AHCI 1.3.1 规范](https://www.intel.com/content/dam/www/public/us/en/documents/technical-specifications/serial-ata-ahci-spec-rev1-3-1.pdf)

QEMU ICH9 测试夹具模拟链路状态变化，使用 ICH9 的复位、命令和 DMA 执行读写。用例覆盖旧句柄失效、另一块盘上的句柄继续可读、同端口替换后复用数字卷及宿主落盘核对。Ventoy 镜像已重建并通过载荷校验。实体控制器的插拔待验证，NCQ 待实现。[测试入口](TESTING.md#pci-网卡和-ata-磁盘)

## 232. Realtek PCI RTL8169 和 RTL8110 修订

PCI ID `10ec:8169` 按 `TxConfig` 区分原版的六种 MAC 修订。RTL8169S 和 RTL8110S 使用分页面 PHY 初始化并启用模拟 PLL，SB 与两种 SC 各有对应的 PHY 寄存器配置。SC 还根据 PCI 时钟选择队列时序。铜缆继续使用自动协商，首代的 TBI 光纤路径保留。RTL8139C+ 共用 DMA 描述符逻辑。[Linux MAC 配置](https://raw.githubusercontent.com/torvalds/linux/master/drivers/net/ethernet/realtek/r8169_main.c) · [Linux PHY 配置](https://raw.githubusercontent.com/torvalds/linux/master/drivers/net/ethernet/realtek/r8169_phy_config.c)

六种修订均通过 QEMU 定向用例。夹具提供 PHY 和签名寄存器，使用实际的 RTL8139C+ 描述符 DMA 验证 ARP、ICMP、近 MTU 双向传输和桌面驱动名称。独立 RTL8139C+ 网络配置、DNS 与 TFTP 回归通过。Ventoy 镜像已重建并通过载荷校验。实体 PCI 网卡仍待验证，PCIe RTL8168／8111 和 RTL810x 见第 252 节。[测试入口](TESTING.md#realtek-rtl8169-pci-网卡)

## 233. Thread Info 和原生线程快照

从 Run 启动 `tinfo [pid [thread]]`。省略参数时显示当前线程，仅给出其他进程的 PID 时显示它的主线程。窗口每 280 毫秒刷新进程名、线程状态、等待事件、私有内存、代码基址、窗口层级和窗口及客户区几何。目标退出后显示不可用，Esc 关闭。

原生系统调用 13 的操作 88 按 PID 和线程索引返回固定长度记录。BSP 和 AP 在各自执行的调度片上累计 TSC 计数，窗口状态在 BSP 上读取。计数表示该线程已累计的 CPU 调度时间刻度。应用参数和内存输出沿用原生 ABI。[记录定义](../user/common/thread-info.inc) · [测试入口](TESTING.md#thread-info)

单核和双核 QEMU 专项通过，覆盖后台工作线程、等待掩码、调度计数、无效线程、只读输出缓冲区以及 Run 启动后的窗口和不可用状态。四核 SMP 回归通过。Ventoy 镜像已重建并通过载荷校验。

## 234. AMD Temperature 和原生温度快照

在 Run 输入 `amdtemp` 查看 AMD 温度。数字键 0–7 选择北桥节点，Tab 切换简洁和详细显示，Esc 关闭。原生系统调用 13 的操作 89 返回节点快照，记录有效的 Tctl、Tdie、CCD、旧北桥的标称上限以及已启用的硬件临界和滞回温度。旧北桥直接访问可区分多个节点，Family 15h 索引路径和 Zen SMN 当前查询节点 0。早期 Ryzen 和 Threadripper 的 Tdie 按品牌修正偏移，CCD 仅显示硬件标为有效的值。[记录定义](../user/common/amd-thermal.inc) · [Linux k10temp](https://raw.githubusercontent.com/torvalds/linux/master/drivers/hwmon/k10temp.c)

QEMU 寄存器夹具通过传统北桥多节点、Zen Tdie、CCD 负值和无效通道验证。桌面专项通过节点切换、临界值、滞回温度和简洁模式验证。Ventoy 镜像已重建并通过载荷校验。原版驱动对应用导出的是温度及阈值。实体传感器待验证，Zen 多节点待接入。[测试入口](TESTING.md#pci-网卡和-ata-磁盘)

## 235. AMD Temperature 的 Graph 日志

`L` 启停录制，`S` 打开保存路径栏，默认保存到 `/AMDTEMP.GRF`。原版的 `amdtemp -s/path.grf` 启动方式会自动录制并更新目标文件，路径含空格时可用双引号。启动录制时固定采样节点，查看其他节点时仍记录原节点 Tctl。录制开始时取样一次，之后按单调时钟每分钟采样，横轴为经过的分钟数。单次会话保留最多 4096 个采样点，保存失败后保留内存中的数据。

QEMU 用例缩短采样周期，核对手动保存和自动保存的 FAT32 内容、递增横轴以及原节点温度，并用原生 Graph 打开保存文件验证曲线。Ventoy 镜像已重建并通过载荷校验。[测试入口](TESTING.md#pci-网卡和-ata-磁盘)

## 236. Open 关联启动器与 Beep 扬声器诊断

在 Run 输入 `open /路径`，可通过 `ASSOC.INI` 打开文档、在 Files 中浏览目录，或直接启动原生程序。带空格的路径可加双引号。`open ~"/路径"` 打开 Files 的 **Open with** 选择器，沿用原有的程序选择和默认关联保存。找不到可用的关联程序时也会进入选择器。

`beep` 从 Run 启动后在后台使用 PC 扬声器，每 1.5 秒播放一次原版诊断音。它可用于显示故障时确认系统仍在运行。可以从 Shell 执行 `pkill beep.bin` 结束诊断。

QEMU 验证了配置关联回退、强制选择程序、打开目录和启动原生程序。录音中检测到 Beep 的重复诊断音，已有的 Files 关联和默认设置回归通过。Ventoy 镜像已更新并通过载荷校验。[测试命令](TESTING.md#open-和-beep)

## 237. SearchAP 附加软件卷

桌面启动时检查已挂载的卷，找到包含非空 `/kolibrios/res/system/kolibri.lbl` 文件的第一个卷后，将其 `kolibrios` 目录绑定到 `/k` 和 `/kolibrios`。首次未找到时，五秒后再扫描一次。绑定的可移除卷被撤销后，两个别名立即失效，替换盘复用卷号时需要重新绑定。

在 Run 输入 `searchap` 可重新扫描，`searchap -d100` 将失败后的重试间隔设为一秒。也可用 `searchap /usbhd0/1/kolibrios` 或 `searchap 1:/kolibrios` 显式选择目录。显式绑定会取消启动时尚未执行的重试。Shell 将 `cd /k` 保留为 `k:/` 工作目录，使相对路径和程序启动继续通过别名解析。数字卷路径始终访问对应的物理卷。[测试命令](TESTING.md#searchap-附加软件卷)

QEMU 验证了开机发现、延迟插盘重试、别名下的程序启动、拔盘后别名失效、卷号复用和用设备路径重新绑定。APP+ 手动选择目录和第二卷发现回归通过。Ventoy 镜像已重建并通过载荷校验。

## 238. AUTORUN.DAT 启动列表

原生 Launcher 随桌面启动读取 `/SETTINGS/AUTORUN.DAT`，按文件顺序启动原生程序。每行填写程序路径、一个参数字符串和延时。带空格的路径和参数可加双引号，`""` 表示空参数。非负延时以百分之一秒计，负值等到该行启动的进程退出后再继续。注释、空行和无效记录会被跳过。

System Panel 的 **Autorun** 入口用 CEdit 打开这份配置，**Background** 和 **RAM Disks** 也已接到现有原生工具。默认启动列表提供注释示例。系统已有的启动工作继续由各内核组件负责。在 Run 输入 `launcher` 可手动执行列表。[测试命令](TESTING.md#autorun-启动列表)

QEMU 已验证带引号的路径和参数、空参数、正延时、等待子进程退出、跳过无效记录，以及从 System Panel 用 CEdit 打开配置。APP+ 软件卷回归通过。Ventoy 镜像已重建并通过载荷校验。

## 239. ForteMedia FM801 声卡

ForteMedia FM801（PCI `1319:0801`）按原版 `drivers/audio/fm801.asm` 接入 64 位 PCM 服务。驱动复位 AC-link，使用主 AC’97 编解码器与 32 位 PCI 双缓冲 DMA 输出 48 kHz、16 位模拟立体声。单声道样本复制到左右声道，沿用系统主音量、静音和进程队列控制。[Linux FM801 驱动](https://raw.githubusercontent.com/torvalds/linux/master/sound/pci/fm801.c)

QEMU 寄存器夹具已验证 PCI 探测、编解码器初始化、双缓冲切换、连续提交单声道数据、无效 DMA 计数停机和立体声恢复。已有的 C-Media PCM 专项通过。Ventoy 镜像已重建，通过载荷校验和 QEMU 桌面启动测试。录音、次级编解码器及实体声卡验证待完成。[测试命令](TESTING.md#fortemedia-fm801)

## 240. SiS 7012 AC’97 声卡

SiS 7012（PCI `1039:7012`）按原版 `drivers/audio/sis.asm` 接入原生 AC’97 播放队列。驱动通过 I/O BAR 启动主编解码器，经硬件信号量访问混音器并打开模拟输出。48 kHz、16 位立体声沿用系统音量和静音。SiS 路径使用其独有的状态寄存器偏移和以字节计的 DMA 描述符长度。[Linux AC’97 驱动](https://raw.githubusercontent.com/torvalds/linux/master/sound/pci/intel8x0.c)

SiS 寄存器夹具与普通 Intel AC’97 均通过 PlayNote 录音校验，覆盖连续 DMA 补充与原版 KPCK 样本。Ventoy 镜像已重建并通过载荷校验。录音、次级编解码器和真机播放待完成或验证。[测试命令](TESTING.md#sis-7012-ac97)

## 241. VIA VT82C686 和 VT823x AC’97 声卡

按原版 `drivers/audio/vt823x.asm` 接入 PCI `1106:3058` 和 `1106:3059` 的 48 kHz、16 位原生 PCM 播放。驱动建立 AC-link、配置主编解码器并通过描述符环输出模拟立体声。VT82C686 从当前描述符指针计算 DMA 位置，VT823x 使用硬件描述符索引。VT8233A 使用多声道引擎的前置左右输出，VT8251 在环末重新触发 DMA。各变体共用系统主音量、静音和进程 PCM 队列。[Linux VIA AC’97 驱动](https://raw.githubusercontent.com/torvalds/linux/master/sound/pci/via82xx.c)

VT82C686、VT8233A 和 VT8251 的 QEMU 寄存器夹具通过，覆盖 DMA 回卷、单声道展开及故障后恢复立体声。SB16 播放回归通过。Ventoy 镜像已重建并通过载荷校验。VIA 的录音、实体模拟输出、多声道和 S/PDIF 待移植或验证。[测试命令](TESTING.md#via-ac97)

## 242. Pixie Audio 目录播放器

Multimedia 的 **Pixie Audio** 和 Files 的 MP3、WAV、XM 默认关联启动原生 `PIXIE.BIN`。从 Run 可传入文件或目录，`O` 打开文件，`F4` 选择目录。列表按名称排序，指定的文件移到首位并开始播放。Pixie 调用镜像中的原生 AC97snd 后台子进程解码和播放，子进程正常结束后自动换曲。M3U 和 M3U8 继续使用 AC97snd 的独立播放列表功能。[原版 Pixie 源码](https://git.kolibrios.org/KolibriOS/cmm_apps/src/commit/d8a5b5d16d0b94a5c8103af1b562bc676172b529/pixie2)

支持上下一曲、单曲重复、随机次序、音量、静音和 MP3 信息。`Delete` 从当前列表移除曲目，`Shift+Delete` 须确认后才删除磁盘文件。原版位图绘制播放、重复、随机和紧凑模式控件，窗口继续使用系统标题栏。可点皮肤按钮或按 `F2` 切换模式。`/SETTINGS/PIXIE.INI` 保存工作目录、上次模式及普通和紧凑窗口各自的位置，并可读取新增位置字段前的配置。[测试命令](TESTING.md#pixie-audio)

QEMU 录音核对了指定曲目和自动换曲的音调顺序。桌面用例验证菜单、WAV 关联、目录恢复和列表删除操作，并逐像素比对原版播放条与紧凑皮肤，验证拖动后两种模式的位置均能恢复。AC97snd 的混合格式和后台播放回归通过。Ventoy 镜像已重建并通过载荷校验。

## 243. KIV 与 zSea 的 GIMP XCF 解码

两款查看器共享经典 XCF 解码器，支持原版 `file`、`v001`、`v002` 及同布局的 `v003`。读取 RGB、灰度和索引色的原始或 RLE 分块，按图层顺序合成可见图层，处理负偏移、不透明度、蒙版和旧版混合模式。完整栅格通过验证后才替换正在查看的图像。XCF 组、浮动选区、zlib 分块和较新版本的精度及偏移布局仍待支持。[GIMP XCF 规范](https://developer.gimp.org/core/standards/xcf/) · [旧版图层合成](https://developer.gimp.org/core/algorithm/compositing/)

Files 接回 `.xcf` 及原版已有解码实现的 ICO、CUR、PCX、PBM、PNM、TGA、WBMP 关联。同目录浏览包含 XCF。QEMU 已核对两款查看器的 XCF 像素、目录切换和损坏文件回退。已有的 JPEG、TIFF、XBM 和 zSea 回归通过。Ventoy 镜像已重建，内含通过测试的查看器和文件关联。[测试命令](TESTING.md#xcf-图像)

## 244. 原生 System Monitor

System Panel 的 **Monitoring → System Monitor** 启动原生 `SYSMON.BIN`。进程列表显示私有内存和 CPU 百分比，可切换系统进程过滤、打开 Thread Info，并在确认后终止选中的其他进程。右键或中键点击进程行也可打开 Thread Info。按 Space 切换 CPU、内存和磁盘监控面板。窗口位置和面板模式保存在 `/SETTINGS/SYSMON.DAT`。

进程 CPU 数据累计各核心已结束的调度时间片，并按采样间隔及在线逻辑处理器数换算。FAT32 空间查询按批扫描分配表，显示可分配数据区的总量与空闲量。已扫描部分在分配表写入后同步更新，可用于系统盘和已挂载的临时盘。

双核 QEMU 已验证 System Panel 入口、系统盘容量、监控面板切换和右键打开 Thread Info。原生探针比较整机、进程和工作线程的累计时间，检查临时盘在扫描途中分配簇、删除文件及重新创建后的精确空闲字节数。此用例已加入 CI。Ventoy 镜像已重建并通过载荷校验。[测试命令](TESTING.md#system-monitor)

## 245. 原生 Console Board

桌面 **DBGBOARD** 和 System Panel 的 **Monitoring → Console Board** 启动原生 `DBGBOARD.BIN`。原版的 Debug Board 在 Development 和 Monitoring 保留单独入口。Console Board 使用 80×32 大字控制台布局，Tab 在应用、内核和合并视图之间切换，支持滚轮、方向键、翻页和 Home／End。内核消息显示为黄色，应用消息按 `K:`、`L:`、`I:`、`W:`、`E:`、`S:` 前缀着色。两个程序共用原生诊断环，并使用记录的来源字段区分应用和内核。

Console Board 可接收自定义日志路径，默认写入 `/tmp0/BOARDLOG.TXT`，启动时没有临时盘则写入 `/CONSOLE.LOG`。F2 保存后用 CEdit 打开。每次启动从当前诊断环取历史，再追加新的原始字节。重开时仍在环中的消息可再次写入日志。

QEMU 已验证桌面和 System Panel 两个入口、三种过滤模式、消息颜色、分段写入后的 FAT32 日志，以及通过 F2 打开 CEdit。专项已加入 CI。Ventoy 镜像已重建并通过载荷校验。[测试命令](TESTING.md#console-board)

## 246. Hot Angles 与桌面启动手势

System Panel 的 **Configuration → Hot Angles** 打开原生 `HACONFIG.BIN`。每个角可设置程序路径和参数，留空或填 `-` 可禁用该角。F3 调用 Files 选取程序，F4 捕获激活键，F2 保存并立即应用。经典模式在指针进入屏幕角落时启动程序，热键模式要求同时按住激活键，手势模式按住键以后从按下时的位置斜向移动，超过设置的半径后按方向执行一次。

桌面事件循环负责启动程序，按键处理记录手势起点。设置默认关闭，保存到系统盘 `/SETTINGS/HA64.CFG`，启动时恢复。配置采用原生记录格式。窗口处于独占全屏时暂停触发。

QEMU 验证了 System Panel 入口、经典模式的单次触发和重新触发、按住 Shift 触发，以及重启后从手势启动 Tinypad 并传入文件参数。用例覆盖单个角禁用，并已加入 CI。System Monitor 回归通过。Ventoy 镜像已重建并通过载荷校验。[测试命令](TESTING.md#hot-angles)

## 247. 原生 Video Mode

System Panel 的 **Configuration → Video Mode** 显示当前输出尺寸。VirtIO GPU 可选预设或输入自定义宽高，范围为 320×240 到 4096×3072。新模式先预览 12 秒，可以确认或撤回。内核在超时后恢复先前设置，即使配置窗口已经退出。手动模式保留所选尺寸，**Follow host** 恢复按 QEMU 宿主窗口调整。桌面与输入继续使用同一套 4:3 缩放。手动设置作用于当前启动。

UEFI GOP 显示固件设定的输出尺寸，启动时仍按显示器 EDID 和固件支持的模式自适应。GOP 在进入内核后使用已映射的帧缓冲，真机运行时切换分辨率仍需原生显示驱动。

QEMU 验证了手动预览、确认、撤回、超时恢复、跟随宿主与 GOP 模式显示。桌面回归在两个窗口重叠时请求 1280×800、901×677、1600×900、4096×3072 和 2048×1536，按独立计算的输出逐像素核对静态画面。Hot Angles 回归通过。Ventoy 镜像已重建并通过载荷校验。[测试命令](TESTING.md#video-mode)

## 248. Docky 与 Panels 配置工具

System Panel 的 **Configuration → Panels** 启动原生 `BARSCFG.BIN`，可设置 Docky 停靠在上、下、左、右，选择贴边唤出或始终显示，以及紧凑或铺满对应边。底部停靠条位于现有任务栏上方。默认关闭。Docky 随桌面合成，在菜单打开或独占全屏期间隐藏。

Docky 使用原版 32×32 图标与默认快捷方式顺序。快捷方式支持编辑名称、原生程序路径、参数和图标，可添加或删除，最多 16 个。配置保存至 `/SETTINGS/DOCKY64.CFG`，保存后即时生效。原版 KGB 图标从第 557 节起打开 MGB。任务栏设置见第 249 节。

QEMU 验证了四边停靠、自动隐藏、铺满对应边、鼠标提示，以及重启后点击自定义快捷方式打开 Tinypad 文档。专项已加入 CI，System Panel 回归通过。Ventoy 镜像已重建并通过载荷校验。[测试命令](TESTING.md#docky)

## 249. 可配置任务栏与桌面工作区

**Panels → Taskbar** 可启停任务栏、在顶部和底部之间切换，并调整高度、上下边缘渐变、按钮偏移、菜单、时钟、两侧的全部最小化按钮及语言标签。面板高度支持 20–99 个逻辑像素，默认仍是原版底部 28 像素布局。配置写入 `/SETTINGS/TASKBAR64.CFG`，即时生效并在重启后恢复。`Ctrl+Esc` 可在任务栏隐藏时打开主菜单。

窗口最大化、拖动、点击判定、线程窗口快照和 Docky 共用实时工作区。靠顶和靠底的桌面快捷方式分别沿对应工作区边缘移动，自定义背景继续覆盖整个逻辑桌面。

QEMU 验证了顶部 30 像素任务栏、向下展开的菜单及启动项、移动后的桌面快捷方式、避开任务栏的最大化窗口、重启恢复，以及隐藏后的 Ctrl+Esc。Docky、Palitra 背景和默认桌面回归通过。Ventoy 镜像已重建并通过载荷校验。[测试命令](TESTING.md#任务栏)

## 250. 任务栏键盘布局与 CPU 仪表

任务栏语言标签显示当前键盘布局，Caps Lock 开启时显示大写。点击标签或按 `Ctrl+Shift` 在英文和俄文之间切换。左 `Alt+1` 到 `Alt+9` 按原版顺序选择英文、俄文、乌克兰文、德文、法文、爱沙尼亚文、芬兰文、意大利文和白俄罗斯文。内核使用原版 `KEYMAP.KEY` 中的九套映射，向应用提供字符并保留物理键码。CEdit 可以输入并保存高位 CP866 字符。

**Panels → Taskbar** 可设置启动时使用的布局，并启用 CPU 仪表。两项均保存在 `/SETTINGS/TASKBAR64.CFG`。CPU 仪表按启动核心的非空闲时间与其他在线核心已结束的应用时间片估算负载，点击可打开 System Monitor。[测试命令](TESTING.md#任务栏)

双核 QEMU 已验证布局切换、CEdit 保存俄文字节、启动布局恢复，以及仪表随负载变化和打开 System Monitor。任务栏布局回归和宿主输入检查通过。Ventoy 镜像已重建并通过载荷校验。

## 251. 原版全局快捷键和 MouseMul

按一下 Win 打开主菜单，Win+R 打开或切换到 Run，Win+D 最小化窗口或恢复桌面，Alt+F4 沿用标题栏关闭按钮的事件路径，Ctrl+Alt+F12 打开或切换到关机对话框。Alt+Tab 和 Alt+Shift+Tab 按窗口顺序预选，任务栏以橙色标出目标，松开 Alt 后切换焦点并恢复已最小化的窗口。MyKey 已登记的精确或通用绑定优先处理。

Ctrl+Print Screen 按原版向 EasyShot 传入 `DIRECT`。程序隐藏自己的窗口，等桌面合成后保存编号 PNG 并退出。Alt+Shift+NumLock 启动原生 MouseMul，也可从 Run 打开 `/SYS/MOUSEMUL`。NumLock 开启时用数字键盘移动光标，按住数字键盘 5 等同于按住左键。MouseMul 退出时释放占用和模拟按键，MouseCfg 保存的数字键盘设置独立生效。[测试命令](TESTING.md#桌面全局快捷键)

修复了 PS/2 数字键盘移动时覆盖中断分派器 LAPIC 基址的问题。移动后的中断现在仍按原路径发送 EOI，键鼠可以继续接收事件。xHCI Boot 键盘也可发送 Print Screen。

PS/2 和关闭 i8042 后的 xHCI QEMU 专项均通过，并已接入 CI。任务栏布局、MouseCfg、宿主输入及 EasyShot 手动与定时截图回归通过。Ventoy 镜像已重建并通过载荷校验。

## 252. Realtek RTL8168／8111 和 RTL810x

PCIe 网卡按原版 `netcfg` 的 PCI ID 和 `RTL8169.asm` 的 MAC 签名识别。RTL8168／8111 通告千兆全双工，RTL810x 通告 10／100 Mbps。较早的修订用 PHYAR，G 代及后续修订用 OCP，首版 RTL8168DP 使用独立的两阶段 OCP 命令。驱动先停用 DMA，再布置收发描述符，最后重新打开 bus mastering。网络状态窗口显示对应系列和链路状态。PCI RTL8169／8110 同时接回原版登记的三个附加 PCI ID。[Linux r8169 的 PHY 管理实现](https://github.com/torvalds/linux/blob/master/drivers/net/ethernet/realtek/r8169_main.c#L1164-L1187) · [RTL8168DP 的 PHY 管理实现](https://github.com/torvalds/linux/blob/v4.19/drivers/net/ethernet/realtek/r8169.c#L900-L928)

本阶段先接通了端口 I/O，MMIO 见第 253 节。部分修订专用的 PHY 固件和板级初始化仍待补齐，实体设备的收发和断线恢复仍待验证。[驱动对照](DRIVER-COMPATIBILITY.md#以太网) · [测试命令](TESTING.md#realtek-rtl8169-pci-网卡)

PCIe 签名表的 55 项逐项与原版核对。五种 PCIe 夹具通过 PHY 命令和 DMA 顺序检查，并用 QEMU RTL8139C+ 验证 ARP、ICMP、近 MTU 双向传输和桌面驱动名称。旧 RTL8169 的六种修订及独立 RTL8139C+ 回归通过。Ventoy 镜像已重建并通过载荷校验。

## 253. Realtek MMIO 寄存器窗口

RTL8168／8111 和 RTL810x 优先使用第一个可用的 PCI 内存 BAR。没有合适内存 BAR 或映射失败时，使用已分配的 I/O BAR。RTL8169／8110 和 RTL8139C+ 保留端口 I/O 优先级，也可使用仅提供内存 BAR 的配置。PHYAR、OCP、链路状态和 DMA 队列共用支持 8、16、32 位访问的寄存器接口。[Linux r8169 的 BAR 选择](https://github.com/torvalds/linux/blob/master/drivers/net/ethernet/realtek/r8169_main.c#L6435-L6454)

探测 BAR 时暂时关闭 PCI 地址解码和 bus mastering，恢复 BAR 内容后再映射。识别失败时撤下映射，避免将该窗口留给随后枚举到的设备。[测试命令](TESTING.md#realtek-rtl8169-pci-网卡)

QEMU 的 RTL8139C+ 内存 BAR 验证了关闭端口 I/O 解码后的双向收发。五种 PCIe 夹具和六种旧 RTL8169 签名的回归通过，包括内存 BAR 过小后的端口回退。测试核对 ARP、ICMP、近 MTU 帧和桌面驱动名称。Ventoy 镜像已重建并通过载荷校验，实体板卡和 4 GiB 以上的 BAR 仍待验证。[QEMU RTL8139 的 BAR 定义](https://github.com/qemu/qemu/blob/master/hw/net/rtl8139.c#L3179-L3186)

## 254. ISO9660／Joliet 交错区段

光盘镜像与 ATAPI 数据盘共用文件定位逻辑。读取器按目录记录的文件单元和间隙大小换算块地址，跳过交错间隙及扩展属性单元。一个文件可同时包含连续区段和具有不同交错布局的区段。随机定位、复制单个文件、复制目录树均使用同一块地址换算。[ECMA-119 §7.4.3](https://ecma-international.org/wp-content/uploads/ECMA-119_5th_edition_december_2024.pdf#page=16)

解析时检查扩展属性的单元长度和最后一个文件单元的卷边界。测试镜像在间隙、扩展属性和块填充中写入不同内容，从 FAT32 读回复制结果并逐字节核对。[测试命令](TESTING.md#一次构建批量验证桌面应用)

QEMU 的 RAW 磁盘镜像、ISO9660／Joliet 镜像和 ATAPI 多会话回归均通过。ATAPI 用例还通过 IDE 换入交错 Joliet 光盘并读到文件头和末尾。Ventoy 镜像已重建并通过载荷校验。

## 255. AHCI 冷启动链路恢复

BIOS 或 UEFI 交接后，AHCI 能继续探测已检测到设备但尚未建立链路的端口、处于低功耗状态的端口，以及链路已建立但设备签名缺失的端口。内核先安装 FIS 接收区并保持命令引擎停止，再按需发出 COMRESET，等待有效签名与任务文件就绪。超时后继续枚举其他端口。冷启动暂时无法恢复的设备可以由桌面热插拔轮询再次探测。

支持分批起转的控制器会先请求端口起转。冷启动与运行时的恢复共用链路判断、复位和状态清理逻辑。启动阶段通过 PIT 提供有界等待，运行时继续按桌面节拍推进。[测试命令](TESTING.md#pci-网卡和-ata-磁盘)

QEMU 的 ICH9 夹具验证了跳过持续超时的端口、复位后直接从 SATA 系统盘进入桌面，以及从另一块复位后才获得有效签名的磁盘读取 FAT32 文件。AHCI 大盘读写、热插拔、ATAPI 光盘多会话回归和 Ventoy 镜像载荷校验通过。热插拔用例使用与桌面启动器相同的 256 MiB 内存，原 128 MiB 配置下固件无法为该用例分配启动 RAM 盘。

## 256. 3Com EtherLink XL 网卡

原生 `3c59x` 驱动接入原版的 22 个 3Com EtherLink XL PCI ID，覆盖 Boomerang、Cyclone 和 Tornado 的全总线主控路径。驱动通过窗口化端口 I/O 访问寄存器，从 EEPROM 读取 MAC 和板卡能力，按板卡配置选择物理介质。MII 与 NWay 型号读取 Clause 22 PHY 链路和协商结果，再更新 MAC 双工配置。[Linux 3c59x 驱动](https://github.com/torvalds/linux/blob/master/drivers/net/ethernet/3com/3c59x.c)

接收环和发送描述符使用 32 位物理地址。内核在挂接 DMA 环前停止固件可能遗留的总线主控，丢弃错误或越界的接收描述符，发送超时和主机总线错误触发引擎重置。桌面网络状态显示 `3Com EtherLink XL`。CardBus 扩展见第 257 节。[驱动对照](DRIVER-COMPATIBILITY.md#以太网)

3c900、3c905B 和 3c555 的 QEMU 夹具验证了 ARP、ICMP、错误接收、接收环回卷、发送超时及重新连线。3c905B 还验证了通过 Clause 22 从全双工切换到半双工。QEMU RTL8139C+ 的双向收发、DNS、TFTP 和网络设置回归通过。[测试命令](TESTING.md#3com-etherlink-xl-pci-网卡)

## 257. 3Com CardBus 网卡和笔记本型号

加入 3c575、3c556／3c556B 与 3CCFE575／656 系列的九个 PCI ID。固件已枚举的板卡沿用原生链式 DMA。需要 CardBus 功能寄存器的型号单独映射 BAR2，初始化、轮询完成事件后清除功能状态。3c556B 按偏移读取 EEPROM 并启用收发器供电。复位后按型号恢复 LED 和 MII 供电极性，指定型号在碰撞次数超限时只重置发送接口并保留下载链路。[Linux 3c59x 的板卡能力与功能寄存器](https://raw.githubusercontent.com/torvalds/linux/master/drivers/net/ethernet/3com/3c59x.c)

3Com 和 Realtek 共用 PCI 内存 BAR 大小探测。探测时暂停地址解码与 bus mastering，恢复 BAR 后才继续配置。31 个 PCI ID 已与原版的 Boomerang、Cyclone 和 Tornado 表项逐一比对。Vortex FIFO 见第 258 节。[测试命令](TESTING.md#3com-etherlink-xl-pci-网卡)

七种 3Com 夹具通过，其中 3c556B、3CCFE575CT 和 3CCFE656 使用 QEMU 分配的 64 位 BAR2 并回读功能状态应答。3CCFE575CT 还验证了碰撞超限后保留下载链。Realtek RTL8139C+ 的内存 BAR 与 RTL8105E 的端口回退通过定向回归。Ventoy 镜像已重建并通过载荷校验。

## 258. 3Com Vortex FIFO 网卡

3c590、3c592、3c597 和 3c595 系列的六个 Vortex 标识接入 PCI 探测，`3c59x` 的 PCI ID 表与原版的 37 项逐一对应。早期型号使用 32 位端口 FIFO，沿用窗口化寄存器、EEPROM、物理介质选择和链路维护。设备保持 PCI bus mastering 关闭，并设置 Vortex 的 PCI 延迟定时器。[Linux 3c59x 的 FIFO 实现](https://raw.githubusercontent.com/torvalds/linux/master/drivers/net/ethernet/3com/3c59x.c)

发送在 FIFO 可容纳长度字和完整帧后提交，最后一个 DWORD 的填充清零。接收端保留尚未完整到达的帧，丢弃错误或越界帧。超时由现有看门狗恢复。网络状态显示 `3Com Fast EtherLink Vortex`。EISA 插槽探测见第 259 节。[测试命令](TESTING.md#3com-etherlink-xl-pci-网卡)

3c590 和 3c595-MII 的 QEMU 夹具通过了 FIFO 收发、发送空间不足、坏帧丢弃、超时恢复和重新连线测试。夹具检查延迟定时器写入参数，兼容 QEMU 测试设备上的只读实现。3CCFE575CT 的链式 DMA 与 CardBus 回归通过，Ventoy 镜像已重建并通过载荷校验。

## 259. 原生 EISA 3Com 3c592／3c597

网络初始化在 PCI 网卡扫描结束后检查 EISA 零号主板槽的厂商编码，再读取 1–8 号插槽的产品 ID 和启用位。已启用的 `TCM5920` 和 `TCM5970` 直接用插槽基址访问寄存器，沿用 Vortex 的 EEPROM、FIFO 收发和超时恢复。损坏的 EEPROM 或初始化失败时继续扫描后续槽位。现有 PCI 网卡仍优先绑定，EISA 之后仍可接入 USB 网卡。[Linux EISA 插槽识别](https://raw.githubusercontent.com/torvalds/linux/master/drivers/eisa/eisa-bus.c) · [Linux 3c59x 的 EISA 入口](https://raw.githubusercontent.com/torvalds/linux/master/drivers/net/ethernet/3com/3c59x.c)

两个 EISA 型号的 QEMU 夹具验证了跳过禁用槽、无关设备和 EEPROM 无效的卡，以及绑定可用槽后的 ARP、ICMP、FIFO 和链路恢复。PCI 3c590 定向回归通过。Ventoy 镜像通过载荷校验，并在没有 EISA 主板和网卡的 QEMU 中完成内核启动。实体 EISA 总线和板卡仍待验证。[测试命令](TESTING.md#3com-etherlink-xl-pci-网卡)

## 260. WebView 表格列宽与表头

WebView 在绘制一行之前统计其单元格，按表格和单元格的像素宽度或百分比分配空间，并把剩余宽度分给自动列。每行独立处理列数，表格随父级或自身的对齐方式摆放。表头默认居中和加粗，可以通过行内样式覆盖。[原版 WebView 表格布局](https://raw.githubusercontent.com/KolibriOS/kolibrios/1df7b2fd4c07b92141e0afeb94aec341e4df2004/programs/cmm/browser/TWB/set_style.h#L337-L493)

省略 `tr` 或 `td` 结束标记时可以继续排版。嵌套表格的内容沿外层单元格流动，保留分行。单元格结束时恢复样式，表格结束时恢复父级边距与对齐。过多列会折到后续行。跨行和跨列布局仍待支持。[测试文档](TESTING.md#webview-排版与纯文本)

QEMU 逐像素核对了自动列、混合宽度、表头、嵌套内容及表格后的正文。WebView 的图片、字符编码、链接、HTTP 跳转和下载回归通过，Ventoy 镜像已重建并通过载荷校验。

## 261. 原生窗口层级与跨进程窗口控制

原生系统调用 13 的操作 99 支持按 64 位 PID 查询和设置窗口层级，以及最小化、还原和激活窗口。层级对应原版的桌面、永远在后、普通和永远在前，层内沿用窗口激活顺序。还原保留当前键盘焦点，激活会同时还原并移交焦点。原有窗口创建的置顶参数继续使用同一个顶层。[接口定义](../user/common/screen.inc) · [原版系统调用 18](../../kolibrios/kernel/trunk/docs/sysfuncs.txt)

桌面绘制和鼠标命中共用窗口层级。普通窗口即使取得键盘焦点，也保持在置顶窗口下方，其最大化状态会遮住较低层。Thread Info 的顺序字段按层级和层内顺序计算。[测试文档](TESTING.md#窗口层级与控制)

双核 QEMU 验证了层级变化、同层激活顺序、跨进程最小化与还原，以及最大化后键盘焦点与鼠标命中的分离。Thread Info 和 PS/2 桌面快捷键定向回归通过，Ventoy 镜像已重建并通过载荷校验。

## 262. 原生非矩形窗口

原生系统调用 13 的操作 100 接收调用者窗口的二值遮罩。遮罩按普通窗口的完整外框取样，含标题栏，一个字节覆盖边长为 2 的整数次幂的方块。内核验证并复制遮罩，传入空指针可恢复矩形。窗口移动保留遮罩，调整客户区尺寸会清除旧遮罩，供应用按新尺寸重新上传。[接口定义](../user/common/screen.inc) · [原版系统调用 50](../../kolibrios/kernel/trunk/docs/sysfuncs.txt)

透明区域会露出已合成的下层窗口，并把鼠标命中交给下层。最大化时，按显示外框的宽、高分别映射到原遮罩坐标。遮罩储存按进程槽复用，应用退出或清除后可给后续窗口使用。[测试文档](TESTING.md#非矩形窗口)

双核 QEMU 验证普通和最大化窗口的透明像素、标题栏遮罩、下层点击、无效上传保留旧遮罩和清除后恢复矩形。窗口层级、跨进程窗口控制和 Thread Info 定向回归通过。Ventoy 镜像已重建并通过载荷校验。

## 263. 原生键盘映射读写

原生系统调用 13 的操作 101 可按表读取、替换或恢复普通、Shift、Alt 键盘映射，每张表为 128 个按 Set 1 通码索引的 OEM 字节。替换作用于当前桌面会话，切换内置布局时恢复该布局的原始表。无效的用户地址会保留已有映射。九套内置表来自原版任务栏的 `KEYMAP.KEY`。[接口定义](../user/common/keyboard-layout.inc) · [原版系统调用 21.2 和 26.2](../../kolibrios/kernel/trunk/docs/sysfuncs.txt)

PS/2 和 USB Boot 键盘共用映射入口。替换表保留零字节，Alt 表优先于 Shift。替换的普通表支持 Ctrl 控制码转换，Caps Lock 与 Shift 共同选择普通或 Shift 表。修饰键事件、原始扫描码和桌面快捷键继续沿用原生输入接口。[测试文档](TESTING.md#原生键盘映射)

双核 QEMU 的 PS/2 和 USB 键盘用例均通过。原有任务栏布局切换、CP866 文件写入及重启恢复用例也通过。Ventoy 镜像已重建并通过载荷校验。

## 264. 任务栏 LANG.INI 与 KEYMAP.KEY

桌面启动时从 `/SETTINGS/LANG.INI` 读取默认布局、最多三个轮换项及十个 Alt 数字键绑定。托盘按钮、Ctrl+Shift 和左右 Shift 同按使用同一个轮换表。绑定值 0 禁用对应位置，缺失或无效值沿用默认设置。已保存的 Panels 设置优先决定启动布局。[原版任务栏配置](../../kolibrios/data/en_US/settings/lang.ini)

`/SETTINGS/KEYMAP.KEY` 沿用原版九套布局的二进制格式。桌面只在完整读到九组三张表时加载文件，缺失或长度无效时使用内置表。原生键盘映射查询返回当前文件中的对应表，应用仍可为本次会话临时替换单张表。默认配置和原版映射随镜像一起打包。[测试文档](TESTING.md#原生键盘映射)

双核 QEMU 验证了三布局轮换、绑定禁用和重分配、CEdit 将自定义字符存到 FAT32，以及重启时原生设置优先。原有任务栏和 USB 键盘映射专项通过。Ventoy 镜像已重建，载荷校验会核对两份设置的内容及可写属性。

## 265. Keyboard ASCII codes 与 MouseState

Run 可启动两个原生输入诊断工具。`keyascii` 显示最新按下键的 OEM 字节与 Set 1 扫描码，两者均提供十进制和十六进制值。扩展键保留原生的第 8 位标志，释放事件保留当前显示，Esc 作为普通测试键。`mstate` 显示左、中、右键的实时按下状态及二进制、十六进制掩码，也可从原版 `/SYS/DEVELOP/MSTATE` 路径启动。[原版 Keyboard ASCII codes](../../kolibrios/programs/develop/keyascii/keyascii.asm) · [原版 MouseState](../../kolibrios/programs/develop/mstate/mstate.asm)

QEMU 从打包的桌面启动两个工具，核对 Shift、俄语 CP866、扩展键和 Esc 的读数，以及三键单独和同时按下与释放时的数值和颜色。Ventoy 镜像已重建并核对两份原生应用载荷。[测试文档](TESTING.md#输入诊断工具)

## 266. Period 元素周期表

Run 输入 `period` 或原版路径 `/kolibrios/utils/period` 可启动原生周期表。应用保留原版的七周期、镧系和锕系布局，并随选中元素显示序号、俄文和英文名称、原子质量、密度、氧化态、电负性、熔点、沸点、地壳丰度及发现者。可点击全部 118 个元素。镧、镥、锕和铹按各自符号打开对应资料，114 号元素使用符号 Fl。资料沿用原版内置数据。[原版源码](../../kolibrios/programs/other/period/period.asm) · [测试文档](TESTING.md#period-元素周期表)

QEMU 验证了主表、两个分离系列、118 号元素、俄文与英文资料和空白格行为。Ventoy 镜像已重建并通过载荷校验。

## 267. FAT32 调整文件长度

原生系统调用 11 的操作 17 可按路径收缩或扩展 FAT32 文件，支持最长 4 GiB 减 1 字节。收缩时先发布新长度，再回收尾部簇。扩展保留原数据，将新增字节清零，空间不足时发布已成功扩展的部分并返回 `-2`。调整保留原目录项、VFAT 长名和已有属性，拒绝修改目录、只读文件及仍被打开或挂载的文件。[原生接口](../user/common/file-write.inc) · [原版系统调用 70.4](../../kolibrios/kernel/trunk/docs/sysfuncs.txt)

双核 QEMU 的调整长度用例验证了同簇和跨簇操作、部分扩展、满盘收缩后重新分配及两份 FAT 的一致性。既有近满卷写入回滚、重命名和目录复制回归通过。Ventoy 镜像已重建并通过载荷校验。[测试文档](TESTING.md#fat32-调整文件长度与按偏移写入)

## 268. FAT32 按文件偏移写入

原生系统调用 11 的操作 18 支持向现有 FAT32 文件的指定字节偏移写入，保留写入范围之外的数据。越过原文件尾时复用长度调整逻辑，将空隙填零。调用返回状态和已写入的字节数，磁盘空间不足时仍可写入落在可用范围内的前缀。零字节写入使用 RTC 更新访问日期和修改时间，保留文件长度与内容。[原生接口](../user/common/file-write.inc) · [原版系统调用 70.3](../../kolibrios/kernel/trunk/docs/sysfuncs.txt)

双核 QEMU 验证了跨扇区覆盖、EOF 后零填充、满盘短写计数、时间戳和两份 FAT 的一致性。更新后的 Ventoy 镜像已通过载荷校验。[测试文档](TESTING.md#fat32-调整文件长度与按偏移写入)

## 269. PS/2 IntelliMouse Explorer

PS/2 驱动在 IntelliMouse 协商后尝试 Explorer 协议。普通三字节鼠标和 ID 3 竖向滚轮仍可使用。ID 4 的普通滚轮包同时更新两个侧键，带轴标记的滚轮包保留侧键状态。侧键通过 `SYSTEM_SCREEN_POINTER` 查询，MouseState 显示完整按键掩码。横向滚轮使用独立的 `EVENT_HSCROLL` 和 `SYSTEM_POINTER_HSCROLL`，返回窗口客户区坐标和有符号步数。[原版 PS/2 驱动](../../kolibrios/drivers/mouse/ps2mouse4d/ps2mouse.asm) · [Explorer 报告格式](https://github.com/torvalds/linux/blob/master/drivers/input/mouse/psmouse-base.c#L148-L179)

双核 QEMU 验证了两个侧键、横滚时保持按键状态、左右方向、连续两步竖滚及窗口坐标。原生输入诊断工具回归通过。只协商 ID 3 的夹具通过原有鼠标设置和重启恢复用例。Ventoy 镜像已重建并通过载荷校验。Explorer 实体设备仍待验证。[测试文档](TESTING.md#输入诊断工具)

## 270. 旧式 PS/2 双滚轮

Mouse 设置面板的 `Legacy PS/2 dual-wheel encoding (F3)` 可立即启用旧式双滚轮编码，并通过 `/SETTINGS/SYSTEM.INI` 的 `[mouse] ps2_legacy_wheels` 设置保存。启用后，Explorer ID 4 的无轴标记包按原版驱动解释，奇数位移保持竖向，偶数位移减半并作为横向滚动。带轴标记的 Explorer 包继续按其轴处理，其它设备沿用各自的报告格式。标准 Explorer 解码是默认值。[原版双滚轮解码](../../kolibrios/drivers/mouse/ps2mouse4d/ps2m_irqh.inc)

QEMU 验证了标准和旧式模式的滚动方向、侧键和客户区坐标，以及 Mouse 设置保存和重启恢复。Ventoy 镜像已重建并通过载荷校验，旧式双滚轮实体设备仍待验证。[测试文档](TESTING.md#输入诊断工具)

## 271. USB HID 鼠标横滚和完整按键掩码

xHCI 鼠标报告解析器识别相对 Consumer AC Pan 字段，并从同一鼠标应用集合读取编号 1–32 的按键。横滚、竖滚、运动和按键可分布在不同的报告 ID 上。USB、PS/2 和串口鼠标分别保存按键状态，桌面合并后发布。移除 USB 鼠标时清除该设备的按键。应用通过现有指针查询获得 32 位掩码，MouseState 以八位十六进制显示。横向滚轮仍使用窗口的 `EVENT_HSCROLL` 和 `SYSTEM_POINTER_HSCROLL`。[原版 USB 鼠标驱动](../../kolibrios/drivers/usb/usbhid/mouse.inc)

双核 QEMU 的 xHCI 夹具验证第 32 键、分离报告、双轴方向和在按住按键时拔出设备。PS/2 Explorer、USB 键盘和笔输入回归通过。Ventoy 镜像已重建并通过载荷校验。[测试文档](TESTING.md#输入诊断工具)

## 272. Tinypad 长行和双轴滚动

Tinypad 按换行符划分文本行，长行通过横向视口查看。横滚每步移动三列，竖滚每步移动三行，界面提供可点击和拖动的滚动条。每个标签页独立保存两个视口偏移。鼠标定位和选择考虑当前偏移，键盘移动、查找和编辑会把光标带回可见区域。[原版 Tinypad 滚轮处理](../../kolibrios/programs/develop/tinypad/tp-mouse.asm)

QEMU 验证了滚轮、滚动条拖动、标签页恢复、光标自动定位及滚动后编辑保存的 FAT32 字节。原有标签页、保存与关闭流程的定向回归通过。Ventoy 镜像已重建并校验。[测试文档](TESTING.md#tinypad-长行滚动)

## 273. Tinypad 编辑区缩放

Tinypad 支持按住左或右 Ctrl 滚动竖向滚轮，或按住 Ctrl 使用等号、减号或数字键盘的加减键，以八档整数倍缩放编辑区。文字、光标、选区、鼠标定位和滚动条使用缩放后的字符尺寸。窗口、标签页和提示栏保持原有尺寸。[原版 Tinypad 缩放](../../kolibrios/programs/develop/tinypad/tp-key.asm)

双核 QEMU 逐像素核对了两倍字形和行距，验证右 Ctrl 滚轮、键盘缩放、放大后的鼠标定位以及还原后的滚动和保存。PS/2 键盘专项通过，Ventoy 镜像已重建并通过载荷校验。[测试文档](TESTING.md#tinypad-长行滚动)

## 274. Tinypad 按词导航和源码编辑快捷键

Ctrl+左右方向键按原版的标点分隔词语，配合 Shift 扩展选区。Ctrl+Y 删除当前行并尽量保持列位置，Ctrl+D 在当前行前插入原版注释分隔线。Insert 切换覆盖模式，输入普通字符时可覆盖该位置的字符，行尾输入会保留换行。[原版 Tinypad 键盘操作](../../kolibrios/programs/develop/tinypad/tp-key.asm)

双核 QEMU 验证了新增编辑操作和 FAT32 保存字节。滚动用例通过点击标签页验证视口恢复，独立标签页用例覆盖键盘切换和取消关闭。Ventoy 镜像已重建并通过载荷校验。[测试文档](TESTING.md#tinypad-长行滚动)

## 275. Shell 系统摘要和电源命令

原生 Shell 增加 `about`、`ver cpu`、`ver kernel` 和 `kfetch`。系统调用 13 的子操作 103 从内核返回当前原生程序格式标识。系统摘要在原版字符图案旁显示系统、ABI、单调运行时间、实际扫描输出尺寸、CPU 厂商及物理内存用量，沿用本地 Terminal 的文字配色。

`shutdown` 和 `reboot` 分别通过现有 ACPI 接口关机和整机重启。内核会核对前台窗口与调用方的控制台关系，并检查是否还有未提交的 FAT32 流式写入。原版 `reboot kernel` 所需的内核单独重启路径仍待移植。[原版 Shell 命令](../../kolibrios/programs/system/shell/cmd) · [测试文档](TESTING.md#qemu-shell-与-terminal)

QEMU 核对了系统摘要字段，并验证 Shell 和原有桌面电源对话框都能触发关机和整机重启。Ventoy 镜像已重新打包并通过载荷校验。

## 276. Shell 命令帮助与本地 Terminal 彩色输出

`help` 从命令表生成三列内置命令清单，`help COMMAND` 显示指定命令的参数和说明。未知命令会给出提示并列出可用命令。

本地 Terminal 在 UTF-8 回滚缓冲里为每个字符保留前景色与背景色。支持 ANSI SGR 的基本色、亮色、粗体色、反显及复位，转义序列可跨 console 读取。Shell 的 `kfetch` 恢复原版字符图的颜色。串口模式仍使用其原有的 CP866 渲染路径。[测试文档](TESTING.md#qemu-shell-与-terminal)

Shell 与 Terminal 的双核 QEMU 专项通过，覆盖命令帮助、彩色系统摘要、跨数据块的 SGR 序列及回滚后的颜色。COM2 和 FT232 COM5 的串口终端专项也通过。Ventoy 镜像已更新，并逐字节核对了内嵌的 Shell 和 Terminal。

## 277. 原生驱动清单与 Shell lsmod

`lsmod` 从内核读取当前绑定的原生驱动，按驱动汇总设备实例。系统调用 13 的子操作 104 在 `RSI` 接收输出缓冲，在 `RDX` 接收字节容量，在 `RAX` 返回记录数。两个参数均为零时仅查询数量。每条记录依次包含 4 字节类别、4 字节实例数及 32 字节以 NUL 结尾的名称。清单根据显示、输入、存储、网络、音频、USB、串口及 ACPI 子系统的运行状态生成。多块同类磁盘会汇总到一行，USB 设备被移除后在下一次查询中消失。

原版 `lsmod` 遍历已装载的驱动服务链表。本节记录静态链接硬件驱动的初版查询能力。第 725 节新增原生服务的运行时装载、控制与卸载。[驱动对照](DRIVER-COMPATIBILITY.md) · [测试文档](TESTING.md#原生驱动清单)

双核 QEMU 验证了两块 VirtIO 磁盘汇总计数、Intel 网卡显示及 FT232 插入后出现、拔出后消失。Shell 关机和重启专项继续通过，Ventoy 镜像已重建并通过载荷校验。

## 278. 原生 Fplay Video

原版 Multimedia 菜单中的 **Fplay Video**、Files 的 `.avi` 关联和 `fplay /路径.avi` 均可启动原生播放器。支持 AVI 的 MJPEG 与无压缩 24／32 位 RGB 视频，以及 8／16 位单声道或立体声 PCM 轨道。图像解码复用原生 JPEG 模块，PCM 重采样到 48 kHz 并送入内核音频队列。支持文件选择、播放和暂停、进度条定位、方向键前后跳转，以及音量和静音。

本阶段实现独立的 AVI 读取和播放，原版 FFmpeg 支持的其他容器、编解码器、全屏行为和完整皮肤仍待移植。[原版 Fplay 源码](../../kolibrios/contrib/media/fplay) · [测试文档](TESTING.md#fplay-视频播放器)

QEMU 验证了菜单和文件关联、RGB／MJPEG 画面、按时钟推进、暂停与跳转、损坏文件报错，并在 48 kHz 输出录音中检出了源自 AVI 的 32 kHz PCM 音调。Ventoy 镜像已重新打包并校验。

## 279. Fplay 全屏和原版播放面板

Fplay 保留原生窗口标题栏，播放面板使用原版的播放、暂停、停止、进度条和音量素材。按 Enter、鼠标中键或面板全屏按钮可切换全屏，Esc 先返回窗口。全屏按视频宽高比放大，使用逻辑屏幕扫描线接口提交完整画面。

按住进度条可预览目标帧，拖出客户区时仍可定位到起点或终点。拖动期间暂停音频，松开后根据拖动前的播放状态恢复。停止按钮回到首帧，滚轮调节窗口模式下的音量。[原版播放面板源码](../../kolibrios/contrib/media/fplay/winlib/panel.c) · [测试文档](TESTING.md#fplay-视频播放器)

QEMU 逐像素核对了播放图标、全屏画面和黑边、窗口恢复以及拖动时的预览帧，并复测了带音频的 AVI 播放。Ventoy 镜像已重打包并核对 Fplay 载荷。

## 280. Fplay 的 AVI YUV 视频和 MP3 音轨

AVI 播放器增加 YUY2、UYVY、I420／IYUV、YV12 和 NV12。打包及平面 YUV 按自顶向下的行顺序读取，并依照 BT.601 转换为桌面像素。AVI 的 MPEG Layer III 音轨复用原生 minimp3，允许音频帧跨越容器的数据块。跳转按 MPEG 帧索引定位，提前解码一小段以恢复解码器状态，再重采样到 48 kHz 输出。

QEMU 验证了 UYVY、NV12、缺省标准 Huffman 表的 MJPEG、跨数据块的 MP3 及跳转后的声音。用 FFmpeg 生成的 UYVY／44.1 kHz MP3 AVI 也从 Run 打开，画面和录音频率均已核对。其他容器和视频编解码器仍待移植。[测试文档](TESTING.md#fplay-视频播放器)

## 281. Fplay 的 QuickTime MOV

Files 的 `.mov` 关联使用原生 Fplay。播放器可读取带常规采样表的自包含 MOV，按 `stts` 时间表播放和定位可变帧率视频，按 `stsc`、`stsz`、`stco` 或 `co64` 读取媒体样本。支持 JPEG、raw RGB 和 `2vuy` 视频，以及 PCM 和 MPEG Layer III 音轨。16 位大端 PCM 在播放时转换，单段音频编辑可跳过开头样本。

此阶段的容器支持限于本地、未分片的媒体和单段编辑。[测试文档](TESTING.md#fplay-quicktime-mov)

QEMU 的 MOV 与 AVI 专项均通过。另从 Run 播放了 FFmpeg 生成的 fast-start MOV，核对了 MJPEG 画面和 32 kHz 大端 PCM 的输出音调。Ventoy 镜像已重建并通过载荷校验。

## 282. Fplay 的 H.264 Baseline MP4 和 MOV

Files 的 `.mp4` 关联使用原生 Fplay。播放器从 `avcC` 读取参数集和 NAL 单元长度，调用 x86-64 h264bsd 解码 I 帧和 P 帧，并按参数集的可见区域裁剪宏块边缘。跳转使用 `stss` 同步样本表定位关键帧，再向前解码到目标帧。解码内存随影片关闭释放。

H.264 支持 Baseline、逐行 4:2:0 和最大 2048 × 2048 的编码画面。Main、High、AAC、分片容器及多段编辑待补齐。[h264bsd 来源与许可证](../user/fplay/h264bsd/UPSTREAM.md) · [测试文档](TESTING.md#fplay-h264-baseline)

QEMU 通过 H.264 MP4、H.264 MOV 及原 AVI/MOV 专项。更新后的 Ventoy 镜像通过 EFI 分区和桌面载荷校验。

## 283. Fplay 的 MPEG-4 AAC-LC 音轨

MP4/MOV 可播放 MPEG-4 AAC-LC 的单声道和立体声音轨。Fplay 从 `esds` 读取 AudioSpecificConfig，并按 `stsc`、`stsz` 和 `stts` 分别读取和定位访问单元。定点 FAAD2 解码后的 PCM 沿用已有的 48 kHz 输出队列、音量控制和媒体编辑。跳转时重新初始化解码状态，并从目标前两个访问单元预解码以恢复重叠缓冲。

解码调用使用独立的 64 KiB 用户栈，容纳 FAAD2 的变换临时缓冲区。汇编生成器保留 Clang `.zero` 指令的显式填充值，使 Huffman 表在生成的 x86-64 应用中保持原始字节布局。

此阶段支持每访问单元 1024 个样本、最后一单元可缩短的 AAC-LC。HE-AAC、960 样本帧和多声道仍待补齐。[FAAD2 来源与许可证](../user/fplay/faad2/UPSTREAM.md) · [测试文档](TESTING.md#fplay-h264-baseline)

QEMU 验证了 MP4 单声道和 MOV 立体声 AAC-LC 的播放及跳转后音频，AVI 与既有 MOV 专项通过。Ventoy 镜像已重建并通过载荷校验。

## 284. Fplay 的 HE-AAC 与 960 样本 AAC-LC

MP4/MOV 通过 AudioSpecificConfig 区分 AAC-LC、HE-AAC v1 和带参数立体声的 HE-AAC v2。容器媒体时钟、AAC 核心采样率和输出 PCM 采样率分别处理。Fplay 按配置和样本表读取每帧 960、1024、1920 或 2048 个输出样本，单段编辑仍可修剪编码器延迟或结尾填充。

定点 FAAD2 复原 SBR 高频和参数立体声。HE-AAC 双倍采样率音轨跳转时最多预解码 24 个访问单元，为重建滤波器和立体声状态留出时间。解码调用使用独立的 160 KiB 用户栈，以容纳参数立体声的变换缓冲。多声道、AAC-LD 和 xHE-AAC 仍待移植。[测试文档](TESTING.md#fplay-h264-baseline)

QEMU 验证了 HE-AAC v1/v2 的 MP4 播放和跳转、v2 左右声道电平差异，以及 960 和 1024 样本 AAC-LC。原 AVI 与 MOV 专项通过。Ventoy 镜像已重建并通过载荷校验。

## 285. Fplay 的多声道 AAC

Fplay 从 MPEG-4 声道配置或 Program Config Element 读取最多八个源声道，并使用 FAAD2 返回的声道位置混成立体声。前置左右声道保留各自方向，中置进入两侧，侧环绕和后环绕进入相应一侧。混音按权重和统一留出余量，LFE 权重为零，再沿用系统的 48 kHz 双声道队列、音量和跳转行为。原版 Fplay 也通过 libswresample 将多声道解码结果转换成双声道。[原版音频输出](../../kolibrios/contrib/media/fplay/audio.c) · [测试文档](TESTING.md#fplay-h264-baseline)

PCE 的位置表按编码元素顺序生成，支持前置左右声道对排在中置之前的排列。FFmpeg 生成的 5.1 PCE 将低频单声道写为侧组的单个元素，原生解码按这类布局还原低频位置。[FFmpeg AAC 编码器源码](https://github.com/FFmpeg/FFmpeg/blob/n8.0.1/libavcodec/aacenc.c#L174)

QEMU 回放验证了 5.1 PCE 和 7.1 编号配置的中置分配、LFE 抑制和跳转后的左右环绕路由。更新后的 Ventoy 镜像通过载荷校验。

## 286. Fplay 的分片 MP4

Fplay 从本地文件的 `moov` 读取轨道、原有采样表和 `trex` 默认值，再将各 `moof` 中的 `tfhd`、`tfdt` 和 `trun` 合入原有视频及音频索引。支持相对 `moof`、绝对文件位置以及继承前轨末尾的寻址。每个分片分别核对媒体区边界，H.264 跳转按分片样本同步标志重新解码。

此阶段支持同一文件内的初始化区和媒体区、连续解码时间以及单段编辑。独立媒体段、加密、分片内重排序和跨分片解码时间缺口仍待移植。[ISO BMFF 分片寻址说明](https://www.w3.org/TR/mse-byte-stream-format-isobmff/#media-segments) · [测试文档](TESTING.md#fplay-分片-mp4)

QEMU 验证了 48 段相对寻址 MP4、绝对寻址 MP4、混合采样表文件及非法偏移。另用含 32 kHz 大端 PCM 的分片 MOV 核对播放和跳转。更新后的 Ventoy 镜像通过载荷校验。

## 287. 原生文件系统长路径

普通运行版的原生文件路径缓冲扩到 4096 字节，包含结尾的 NUL，与原版文件系统接口的路径预算一致。FAT32 单个名称仍按 VFAT 限制为 255 个 UTF-16 单元。系统调用 13 的子操作 105 提供 1024 字节的 UTF-8 目录记录，Files 和 Shell 通过该入口读取完整名称。原有的短目录记录及 256 字节 UTF-8 记录继续使用各自的 ABI。

Files 和 Shell 的导航、复制、移动和预览路径缓冲随之扩展。使用旧消息接口的文件选择对话框仍按 127 字节路径返回，虚拟磁盘的旧路径查询也沿用固定 128 字节输出。[原版文件系统入口](../../kolibrios/kernel/trunk/fs/fs_lfn.inc) · [测试文档](TESTING.md#原生文件系统长路径)

QEMU 核对了 4095 字节路径的创建、改名和读回、跨用户页读取、超长路径拒绝，以及新旧目录记录对同一 VFAT 文件的读取。Files 预览、Shell 文件操作和 ISO 虚拟盘专项通过。Ventoy 镜像已重建并通过载荷校验。

## 288. Run 启动错误和长路径

Run 发起启动请求后，内核会为缺失的程序返回 `ENOENT`。此前下一次空键盘读取会清除提示。现在程序会保留提示，直到用户实际修改命令或重新提交。方向键移动光标以及无关按键也会保留提示。

Run 的可执行文件路径上限扩到 4095 字节，与原生文件系统一致。QEMU 通过桌面菜单核对了缺失程序提示、按键后的提示保留和有效应用的启动。长路径探针也确认 Run 可以启动位于 4095 字节 FAT32 路径上的原生程序。Ventoy 镜像已重建并通过载荷校验。[测试文档](TESTING.md#原生文件系统长路径)

原生 ABI 探针改用短参数程序验证参数长度限制，并把非法事件位移到横向滚轮事件之后。4 核 QEMU 的原生 ABI 检查通过。

## 289. 原生文件选择器的长路径返回

APP+ 和 Fplay 的文件选择流程通过原生进程管道接收 Files 返回的 UTF-8 路径。调用进程创建管道并将写端转交给 Files。Files 一次写入完整路径及结尾的 NUL，调用者通过管道结束识别取消。管道容纳 4095 字节路径和结尾的 NUL。两款应用的直接启动参数也接受整个参数页。仍使用旧消息协议的应用接收最多 127 字节路径。

长路径探针从 Files 选择 756 字节 UTF-8 路径的 VFAT 文件，并逐字节核对调用者收到的路径。QEMU 验证了 Fplay 取消选择后重开并播放文件、APP+ 选择目录并通过两个系统目录别名启动程序，以及旧消息模式下的 RTF Reader。APP+ 的测试镜像会按场景移除主盘自带的发行目录，覆盖手动绑定和从第二块盘发现目录两条路径。Ventoy 镜像通过载荷校验。[测试文档](TESTING.md#原生文件系统长路径)

## 290. Shell 的长路径规范化

Shell 在默认卷上直接使用绝对路径，给文件系统保留完整的 4095 字节路径预算。相对路径沿用当前目录的寻址方式。显式卷号和系统目录别名保留各自的寻址方式。提示符继续显示默认卷号，`pwd` 输出可以直接用作参数的实际路径。

QEMU 验证了 4095 字节绝对路径和显式卷路径的复制、深目录内通过 `..` 访问上一级、相对路径启动原生程序和超长路径拒绝。常规 Shell 回归覆盖文件命令、脚本和进程生命周期。无 VirtIO 的 RAM 磁盘启动测试也验证了 `/rd` 设备目录和分区访问。Ventoy 镜像已重建并通过载荷校验。[测试文档](TESTING.md#原生文件系统长路径)

## 291. 临时盘、镜像盘和光盘的卷根路径

文件系统接受有无末尾斜杠的 `/tmpN`、`/vdN`、`/vdN/P`、`/cdN` 和 `/srN`。镜像盘的设备名指向第一个分区，分区号可以显式指定。IDE 和 SATA 光盘的 `/1` 指向同一光盘根目录。Shell 从显式选择的物理卷切换到这些路径时，仍按全局设备别名解析。

QEMU 验证了 Shell 从镜像盘两个分区复制文件、从已选择的数字卷进入 IDE 和 SATA 光盘，以及介质更换后的重新挂载。4 核原生 ABI 探针确认无末尾斜杠的临时盘路径在挂载时返回目录，卸载后返回找不到。Ventoy 镜像通过载荷校验。[测试文档](TESTING.md#临时盘镜像盘和光盘路径)

## 292. 原生 PasswordGen

PasswordGen v0.2 已移植到原生 x86-64，可从 APP+ 或 Run 启动。保留 1 至 253 字符的长度设置、大小写字母、数字和符号选择，以及编辑结果和复制到剪贴板。生成时先检测 CPU 的 `RDRAND` 能力，检查每次取样的返回标志，并用拒绝采样消除字母表映射的取模偏差。CPU 未提供该指令或连续取样失败时，应用显示错误。[原版源码](../../kolibrios/programs/other/PasswordGen/passwordgen.c) · [Intel 指令指南](https://www.intel.com/content/www/us/en/developer/articles/guide/intel-digital-random-number-generator-drng-software-implementation-guide.html)

两种 QEMU CPU 配置分别验证了 APP+ 启动、字符集与长度限制、剪贴板文本长度为 253 字节，以及 CPU 随机数功能缺失时的提示。更新后的 Ventoy 镜像通过载荷校验。[测试文档](TESTING.md#passwordgen)

## 293. 原生 TinyBasic 和 Terminal 程序模式

原版 TinyBasic 的 IL 解释器及内置 IL 以原生 x86-64 编译。APP+ 和 Run 可以启动交互控制台。`-i` 可以读取 BASIC 输入文件，`-b` 可以选用外部 IL 文本清单，`-o` 可以把会话记录写到 FAT32。输入支持 CRLF 和结尾没有换行的脚本。解释器限制 IL 清单大小，并检查对 64 KiB 虚拟内存的索引。交互时用 Ctrl+D 正常结束并提交会话记录。[原版解释器](../../kolibrios/programs/develop/tinybasic/TinyBasic.c)

Terminal 增加 `--exec <程序路径> [参数]` 模式，可以给原生程序附加控制台，带空格的程序路径可加引号。程序退出后，Enter 使用原有参数再启动一次。QEMU 验证了标准脚本、外部 IL 和会话记录，也通过了默认 Shell、COM2 串口和电源操作回归。Ventoy 镜像通过载荷校验。[测试文档](TESTING.md#tinybasic)

## 294. DEC 21040 和 21041

DEC 21040 和 21041 接入原生 Tulip 驱动，使用现有的 32 位 DMA 描述符。21040 通过字节 PROM 获取网卡地址，21041 根据兼容模式选择字节 PROM 或串行 EEPROM。串行读取也用于 21143，识别 6 位和 8 位字地址，并处理早期板卡的重复 MAC 布局。21040 和 21041 配置 10BASE-T，通过各自的 SIA 状态检测载波。驱动在描述符准备完毕后启用总线主控。[原版驱动](../../kolibrios/drivers/ethernet/dec21x4x.asm) · [Linux Tulip 驱动](https://kernel.googlesource.com/pub/scm/linux/kernel/git/history/history/%2B/refs/tags/2.3.36pre2/drivers/net/tulip.c)

QEMU 的原生 21143 通过收发、桌面 Ping、DNS 和 TFTP 回归。21040 和 21041 的四种启动路径通过寄存器夹具和 Tulip DMA 验证，覆盖网卡名称和连续近 MTU 帧。实体板卡与 BNC／AUI 介质仍待验证。Ventoy 镜像已重建并通过载荷校验。[测试文档](TESTING.md)

## 295. DEC 21140 的板载介质配置

DEC 21140 接入 Tulip DMA 收发。驱动读取 SROM 介质表，校验各记录长度，并按板卡配置写入 GPIO 方向、PHY 复位和初始化序列。MII 路径通过 Clause 22 选择响应的 PHY，结合板卡声明与 PHY 能力配置自动协商。链路状态轮询会根据协商结果更新 MAC 的双工与发送门限。固定 10BASE-T 和 100BASE-TX 配置使用 SROM 提供的 GPIO 状态和链路检测位。[原版驱动](../../kolibrios/drivers/ethernet/dec21x4x.asm) · [Linux Tulip 介质初始化](https://raw.githubusercontent.com/torvalds/linux/master/drivers/net/ethernet/dec/tulip/media.c)

固定 100BASE-TX 和 MII 两个 QEMU 夹具均通过桌面 Ping、网卡识别、ARP、ICMP 和连续近 MTU 帧验证。MII 夹具检查第二个响应的 PHY 以及协商后 MAC 的 100 Mbps 全双工配置。21040／21041 的四个夹具及原生 QEMU 21143 回归通过。Ventoy 镜像已重建并通过载荷校验，实体板卡有待验证。[测试文档](TESTING.md#pci-网卡和-ata-磁盘)

## 296. DEC 21142／21143 的外置 PHY

同一 Tulip 驱动解析 21142／21143 的 3 型 SROM 介质记录，经 CSR15 高 16 位按顺序写入板级复位和初始化序列，再通过 Clause 22 选择外置 PHY 并跟踪链路速率和双工。没有介质表时可探测标准外置 PHY。QEMU Tulip 的 MDIO 模型会提前移出响应首位，驱动用 PCI 子系统 ID 和 PHY 寄存器特征识别该模型，再校正后续读取。[Linux Tulip 的介质配置](https://raw.githubusercontent.com/torvalds/linux/master/drivers/net/ethernet/dec/tulip/media.c) · [QEMU Tulip 的 MDIO 模型](https://raw.githubusercontent.com/qemu/qemu/master/hw/net/tulip.c)

原生 QEMU 21143 通过桌面 Ping、DNS、TFTP、网络设置和连续近 MTU 帧验证。包含 21143 CSR15 初始化在内的七个 Tulip 夹具均通过。Ventoy 镜像已重建并通过载荷校验。[测试文档](TESTING.md#pci-网卡和-ata-磁盘)

## 297. DEC 21142／21143 的固定 SIA 和 SYM 介质

21142／21143 可以按 SROM 的 2 型记录配置 10BASE-T、BNC 或 AUI。显式 SIA 参数覆盖芯片的默认值。21143 的 4 型记录提供 100 Mb/s SYM 媒体设置、双工和板载链路信号的极性。5 型记录的板级复位在选择介质前执行。固定双绞线可从 SIA 链路位读取状态，有板载活动信号的 SYM 介质从 CSR15 读取状态。[Intel 21X4 SROM 格式](https://bitsavers.trailing-edge.com/components/intel/ethernet/21X4_Serial_ROM_Format_199903.pdf) · [DEC 21143 寄存器参考](https://manualzz.com/doc/37144430/digital-equipment-21143-reference-manual)

三个新增夹具检查显式 10BASE-T、默认 BNC、板级复位后的活动低 SYM 链路，均通过桌面 Ping 和描述符 DMA 验证。其他七个 Tulip 夹具和原生 QEMU 21143 回归通过。Ventoy 镜像已重建并通过载荷校验。[测试文档](TESTING.md#pci-网卡和-ata-磁盘)

## 298. DEC 21142／21143 内置 NWay

驱动为 SROM 自动介质模式收集板卡声明的铜缆能力。外置 MII 可用时优先使用外置 PHY，否则启动内置 NWay。协商后按双方能力选择速率和双工，切换时先停止 DMA 引擎，再沿用原有描述符环。链路断开会重新协商，传统 10BASE-T 可通过链路脉冲选为半双工，超时后可探测板卡支持的固定 100BASE-TX 半双工。显式固定介质仍按 SROM 选择。BNC、AUI、光纤之间的动态自动切换和实体板卡验证仍待完成。[DEC 21143 寄存器参考](https://manualzz.com/doc/37144430/digital-equipment-21143-reference-manual) · [Linux NWay 实现](https://raw.githubusercontent.com/torvalds/linux/master/drivers/net/ethernet/dec/tulip/21142.c)

QEMU 寄存器夹具依次验证 100 Mbps 全双工协商、断链后检测旧式 10BASE-T 半双工、协商超时后检测固定 100BASE-TX 半双工。随后通过桌面 Ping、ARP、ICMP 和连续近 MTU 帧。其余十个 Tulip 夹具和原生 QEMU 21143 回归通过，Ventoy 镜像已重建并通过载荷校验。[测试文档](TESTING.md#pci-网卡和-ata-磁盘)

## 299. WebView 源文件编辑和快捷键

F2 和菜单里的 Edit source 可从 WebView 启动原生 CEdit。浏览本地文件时直接打开该文件。浏览 HTTP 页面时，将完整响应正文按原始字节存到 FAT32 的 `/TMP/WV-*.HTM`，每次创建独立副本，同名文件保留。F11 切换当前浏览器窗口的图片显示，重新加载当前页面。隐藏时仍显示替代文本，并跳过图片读取、解码和 HTTP 请求。Ctrl+N 打开新浏览器窗口，Ctrl+J 打开下载管理器。[原版 WebView 快捷键和源文件编辑](https://raw.githubusercontent.com/KolibriOS/kolibrios/1df7b2fd4c07b92141e0afeb94aec341e4df2004/programs/cmm/browser/WebView.c)

QEMU 验证了本地源文件、两份 HTTP 源文件副本、图片请求开关、新窗口和下载管理器。WebView、CEdit 和 Downloader 定向回归通过，Ventoy 镜像已重建并通过载荷校验。[测试文档](TESTING.md#webview-排版与纯文本)

## 300. WebView 浏览历史

Ctrl+H 和主菜单的 History 打开当前标签页的 `WebView:history`，按访问顺序列出历史地址，过滤历史页自身。地址中的 HTML 特殊字符会安全显示，点击、复制及在新标签页打开时使用完整原地址。历史页可通过前进和后退重访。Shift+Tab 切到上一个标签页，Ctrl+方向键左右对应后退和前进。沿用每个标签页现有的八条导航记录。[原版 WebView 内部页面和快捷键](https://raw.githubusercontent.com/KolibriOS/kolibrios/1df7b2fd4c07b92141e0afeb94aec341e4df2004/programs/cmm/browser/WebView.c)

QEMU 验证了标签页历史隔离、访问内部主页、通过 Internet Shortcut 打开历史页，以及重访带长查询参数的 HTTP 页面。宿主服务器收到的地址与首次访问一致。Ventoy 镜像已重建并通过载荷校验。[测试文档](TESTING.md#webview-排版与纯文本)

## 301. WebView 打开 DOCX 文档

WebView 可以通过地址栏和原生文件关联打开本地 DOCX。沿用原版读取 `word/document.xml` 的路径，经原生 Unz 校验并提取该成员，读取后清理专用临时目录。Unz 的 `-m` 参数限制单个成员的解包大小，WebView 使用与正文缓冲一致的 256 KiB 上限。正文显示段落、连续文本片段、换行和制表符。Ctrl+U 查看主 XML，F2 将 XML 副本交给 CEdit。Word 的图像、样式继承和完整页面布局有待移植。[原版 WebView 的 DOCX 入口](https://raw.githubusercontent.com/KolibriOS/kolibrios/1df7b2fd4c07b92141e0afeb94aec341e4df2004/programs/cmm/browser/WebView.c#L590-L600) · [WordprocessingML 文档结构](https://learn.microsoft.com/en-us/office/open-xml/word/structure-of-a-wordprocessingml-document)

Unz 声明支持 4095 字节的原生启动参数，源和目标路径仍分别限制在 127 字节，足以从 WebView 传入带空格的文档路径和提取选项。QEMU 验证了两种 ZIP 压缩方式、原生文件关联、XML 副本字节一致、失败后临时目录清理。WebView、文件关联和 Unz 定向回归通过。Ventoy 镜像已重建并通过载荷校验。[测试文档](TESTING.md#webview-排版与纯文本)

## 302. WebView 的 DOCX 行内格式和表格

WebView 读取 Word 正文中直接设置的粗体、斜体、下划线、删除线和 RGB 文字颜色，识别显式关闭格式的值，样式随文本片段结束而重置。段落支持左对齐、居中和右对齐。表格复用现有页面排版，按 `tblGrid` 的相对列宽分配空间，缺失网格时平分逻辑列。横向合并的单元格占据其所跨的网格列，后续单元格与相邻行对齐。[WordprocessingML 文档结构](https://learn.microsoft.com/en-us/office/open-xml/word/structure-of-a-wordprocessingml-document) · [WordprocessingML 表格与网格](https://learn.microsoft.com/en-us/office/open-xml/word/working-with-wordprocessingml-tables)

QEMU 逐像素验证了直接格式、格式重置、段落右对齐、三列不等宽和横向合并。WebView 的 HTML 表格、DOCX 打开、图片、浏览历史和下载定向回归通过。Ventoy 镜像已重建并通过载荷校验。[测试文档](TESTING.md#webview-排版与纯文本)

## 303. WebView 的 DOCX 纵向合并

DOCX 表格按逻辑列及横向跨度识别 `vMerge` 的起点和续接。续接单元格保留所在列的位置，其内容由合并起点提供。合并区域内的多行文字可占用后续行的高度，普通单元格的行距照常计算，合并结束后正文从区域底部继续。缺失起点或跨度不一致的续接按普通单元格显示，保留其中的内容。[WordprocessingML 的纵向合并](https://learn.microsoft.com/en-us/dotnet/api/documentformat.openxml.wordprocessing.verticalmerge?view=openxml-3.0.1)

QEMU 像素用例验证了横纵组合并、合并延伸到末行的情况，以及紧接表格的正文位置。WebView 定向回归通过，Ventoy 镜像已重建并通过载荷校验。[测试文档](TESTING.md#webview-排版与纯文本)

## 304. AHCI 的 FPDMA 读写和错误恢复

AHCI 同时检查控制器和 SATA 盘的 NCQ 能力。在双方支持时用 READ／WRITE FPDMA QUEUED 传输，按 AHCI 规定先提交 PxSACT，再写 PxCI。数据就绪后才复用 DMA 缓冲区。现有同步块设备接口每端口使用一个 tag，普通 DMA 和 ATAPI 沿用各自路径。端口命令发生不可恢复的错误时，注销受影响的卷，通过 COMRESET 重新探测及挂载。已失败的写入由调用者决定是否重试。[Intel AHCI 1.3.1 §§5.4.1、5.6.4、6.2.2](https://www.intel.com/content/dam/www/public/us/en/documents/technical-specifications/serial-ata-ahci-spec-rev1-3-1.pdf)

QEMU 验证了高位 LBA 的实际 NCQ 指令、普通 DMA 回退、越界命令错误后的重新挂载、冷启动和热插拔，以及 ATAPI 光驱回归。Ventoy 镜像已重建并通过载荷校验。多命令并发及实体控制器验证待完成。[测试文档](TESTING.md#pci-网卡和-ata-磁盘)

## 305. 原生 ScrV 和 FillScr

ScrV 0.2 从 Run 读取 6912 字节的 ZX Spectrum 屏幕文件，或带 17 字节头的 6929 字节屏幕文件。沿用原版 256×192 的显示区域、调色板和 Esc 退出键。ScrV 和 KIV 共用屏幕行解码，ScrV 显示原版的静态相位，KIV 继续显示 FLASH 动画。[原版 ScrV](../../kolibrios/programs/media/scrv/scrv.asm)

FillScr 接受逗号分隔的 RGB 三元组和 `rnd`。最多使用 36 个颜色，按原版取可组成的最大正方形，铺展到当前桌面。在 Run 输入 `fillscr` 或原版路径 `/sys/media/fillscr` 均可启动。背景在当前会话生效，无效参数保持现有背景。[原版 FillScr](../../kolibrios/programs/media/FillScr/fillscr.asm)

QEMU 检查两种屏幕文件、无效长度、Esc、RGB 背景和随机背景。Ventoy 镜像已重建并通过载荷校验。[测试文档](TESTING.md#scrv-与-fillscr)

## 306. 原生 FLI Player

FLI Player v0.31 接入 Run 和 Files 的 `.fli`、`.flc` 文件关联。窗口保留路径输入和播放、暂停、停止按钮，播放区为 320×200，较大的 FLC 按比例缩放。按 Enter 开始播放，Esc 退出。播放器按帧读取 8 位索引动画，支持 6 位和 8 位调色板、BRUN、LC、SS2、COPY 和 BLACK 块，按 FLI 的 1/70 秒单位或 FLC 的毫秒单位计时。文件尺寸、帧和行的写入范围均在解码前检查。[原版播放器](../../kolibrios/programs/media/fliplayer/fliplayer.asm) · [Autodesk Animator 格式文档](https://files.mpoli.fi/unpacked/software/programm/general/fli.zip/flidoc.txt) · [FLC 扩展说明](https://steve.hollasch.net/cgindex/formats/fli.html)

QEMU 验证了调色板与增量帧、暂停、停止、循环和损坏帧提示。Ventoy 镜像已重建并通过载荷校验。[测试文档](TESTING.md#fli-player)

## 307. Intel 82542、82543GC 和 82544EI 光纤网卡

接入原版 NetConfig 列出的三种千兆光纤型号 `8086:1000/1001/1009`。82542 使用早期的接收地址、散列表和收发队列寄存器布局，初始化时禁用 PCI Memory Write and Invalidate（MWI），在接收器复位期间写入地址过滤器。82544EI 通过 PCI I/O 窗口发出复位。三种型号均读取 Microwire EEPROM 的硬件地址，配置 1000BASE-X 全双工自动协商，并在收包长度中扣除 FCS。网络状态显示实际绑定的驱动和载波状态。[原版 NetConfig PCI 列表](../../kolibrios/programs/network/netcfg/drivers.inc) · [Linux Intel e1000 硬件驱动](https://github.com/torvalds/linux/blob/master/drivers/net/ethernet/intel/e1000/e1000_hw.c)

QEMU 夹具复用 e1000 的 EEPROM 与描述符 DMA，覆盖三种早期初始化路径、ARP、Ping 和连续近 MTU 收发。夹具转接了 82542 的寄存器地址及 82544EI 的 I/O 复位写入。物理光学链路和其他原版 Intel PCI ID 仍待验证或移植。[测试文档](TESTING.md#intel-82542-82543gc-和-82544ei-光纤网卡)

## 308. Intel 8254x 铜缆型号

Intel 千兆驱动补齐 82540EM／EP 板载及低功耗版、82544EI／GC 板载版、82545GM 和 82546EB／GB 铜缆版的 11 个 PCI ID。较早型号通过 PCI I/O 窗口复位，82545GM 和 82546GB 通过 CTRL_DUP 复位。驱动通过 Microwire 读取 MAC，支持两种 EEPROM 地址宽度和访问仲裁。双口 82546 根据硬件功能号生成第二端口的地址。MDIC 配置 10／100 半双工与全双工及 1000BASE-T 全双工自协商，桌面通过链路状态显示断开和恢复。[原版 NetConfig PCI 列表](../../kolibrios/programs/network/netcfg/drivers.inc) · [Intel 8254x 开发手册](https://www.intel.com/content/dam/doc/manual/pci-pci-x-family-gbe-controllers-software-dev-manual.pdf) · [FreeBSD e1000 的 PCI 变体](https://github.com/freebsd/freebsd-src/blob/main/sys/dev/e1000/e1000_82540.c)

验证分为原生 QEMU 82540EM、82544GC、82545EM 和四种变体夹具。夹具转发 I/O 和影子寄存器复位，复用模拟器的 Microwire、MDIC 与描述符 DMA。Ventoy 镜像已重建并校验载荷。实体 PHY、双口板卡及剩余原版 PCI ID 待验证或移植。[测试文档](TESTING.md#intel-8254x-铜缆网卡)

## 309. Intel 82545／82546 光纤与内部 SerDes

接入原版 NetConfig 列出的 82545EM、82546EB、82545GM、82546GB 光纤型号及 GM／GB 内部 SerDes 变体，共六个 PCI ID。EM／EB 通过 I/O 寄存器发出复位，GM／GB 使用 CTRL_DUP。驱动复用 Microwire 仲裁、双口 MAC 分配、地址过滤和普通描述符 DMA。GM／GB 的光纤路径调整 PHY 的 VCO 控制位并恢复原页，内部 SerDes 另从 EEPROM 读取输出幅度。PCS 使用 1000BASE-X 全双工自协商。[Intel 82545／82546 链路模式](https://www.intel.com/content/dam/doc/application-note/82545-82546-dynamically-changing-link-modes-appl-note.pdf) · [Linux e1000 光纤初始化](https://github.com/torvalds/linux/blob/master/drivers/net/ethernet/intel/e1000/e1000_hw.c)

QEMU 夹具核对了 SerDes 幅度、VCO 的 MDIC 指令顺序和原页恢复，模拟复位寄存器及双口功能号。通过 QEMU 的 EEPROM 与 DMA 执行 ARP、桌面 Ping、持续近 MTU 收发及链路变化验证。原版 NetConfig 的 I8254X 项列出 39 个 PCI ID，现有原生驱动可识别其中 23 个。模拟器未覆盖实际光学信号和板级误码表现。[测试文档](TESTING.md#intel-8254x-光纤和-serdes-网卡)

## 310. 原生库的可写数据、重定位与命名导出

`K64LIB02` 把库的可执行前缀和可写数据按页分开。文件中未存储的数据尾部在装载时清零。装载器检查导出偏移、符号名和每个 64 位重定位位置，在内核暂存区将相对偏移转换为进程地址，然后映射代码和数据。代码页可读和执行，数据页可读写并禁止执行。进程系统调用 10 的子功能 29 可按区分大小写的符号名查找导出。旧版 `K64LIB01` 及按序号查找的 ABI 继续可用。[原生库格式](../user/common/library.inc) · [原版库装载器](../../kolibrios/kernel/trunk/core/dll.inc)

每进程仍可同时装载四份模块，每份映射包含最多 16 KiB 的代码、数据和零填充区。QEMU 探针覆盖同一库的两份独立实例、跨进程的数据隔离、卸载后地址复用与清零、非法重定位、过期句柄及代码与数据页权限。进程间共享代码页见第 311 节，模块间自动导入见第 312 节。[测试文档](TESTING.md#qemu-原生程序和可写-fat32)

## 311. 跨进程共享原生库代码页

`K64LIB01` 和 `K64LIB02` 的只读可执行页可在不同进程及不同装载地址之间复用。内核在重定位和页尾清零后按页计算哈希，再逐字节确认内容相同才复用物理页。重定位后字节发生变化的代码页保留独立映射，可写数据与零初始化数据继续由各库实例独占。卸载、进程退出和装载回滚都会释放引用，最后一个引用释放后归还物理页。进程的私有内存统计排除由库缓存管理的只读页。

4 核 QEMU 用例读取两个进程的页表，比较不同槽位下的物理页及权限，并验证其中一个进程卸载、退出后另一进程仍能调用库函数。[测试文档](TESTING.md#qemu-原生程序和可写-fat32)

## 312. 原生库的依赖装载和符号导入

`K64LIB03` 可以声明依赖库的绝对路径，以及需要写入模块的命名导出地址。装载器递归解析依赖，在同一次打开中按路径复用已装载的模块，并在创建最终页映射前填入导入地址。循环依赖、缺失符号或槽位不足会中止本次打开并回收已装载的依赖。应用通过原有的打开、解析和关闭接口管理根库。关闭根库会释放本次打开的依赖，分别打开的根库拥有独立的可写数据。依赖计入每进程四个库槽位。[原生库格式](../user/common/library.inc)

4 核 QEMU 探针用两个分支共享一个底层库的调用结果验证依赖复用，并覆盖循环拒绝、缺失符号后的槽位回收、超过库槽位容量、按名称和序号解析以及关闭后重新装载。[测试文档](TESTING.md#qemu-原生程序和可写-fat32)

## 313. 原生可执行文件的启动时导入

`K64APP01` 新增可选导入表，程序入口执行前复用原生库装载器解析依赖及命名符号。导入表及字符串放在映像第一页，导入地址可写入映像中任意已初始化且对齐的零值槽。`K64LIB03` 还可导出初始化数据和 BSS 符号。程序退出或启动失败时统一释放进程持有的库，未启用导入表的程序仍使用原有 24 字节头。[可执行文件格式](../user/common/process.inc) · [库格式](../user/common/library.inc) · [原版依赖装载器](../../kolibrios/programs/develop/libraries/dll/dll.asm)

4 核 QEMU 验证了位于映像第二页的函数和 BSS 导入槽、重新启动时 BSS 清零，以及启动前返回缺失符号和非法导入槽错误。原生程序探针及跨进程共享代码页专项均通过。[测试文档](TESTING.md#qemu-原生程序和可写-fat32)

## 314. 原生 libunicode 与桌面程序导入

桌面镜像新增 `/LIB/UNICODE.K64`，通过 64 位 ABI 提供原版的码点计数、字素计数和单字符有效性检查，并增加整段 UTF-8 校验。字素计数沿用原版对组合附加符和零宽连接符的规则。MyKey 导入旧快捷键配置和 WebView 检测未声明编码的文档时，均调用启动时导入的 `utf8.validate`。[原版 libunicode](../../kolibrios/programs/develop/libraries/libunicode/libunicode.asm) · [原生实现](../user/libunicode/libunicode.asm)

4 核 QEMU 原生探针核对了四个导出。MyKey 的导入用例覆盖 UTF-8 与 CP866 的显示和落盘。WebView 的本地与 HTTP 浏览用例通过，涵盖自动编码识别、手动切换和文档导航。Ventoy 镜像已重建并通过载荷校验。[测试文档](TESTING.md#qemu-原生程序和可写-fat32)

## 315. Intel 82543GC 铜缆网卡

接入原版 NetConfig 列出的 `8086:1004`。驱动通过 MMIO 复位 MAC，通过 Microwire 读取硬件地址，并用 GPIO 复位和控制外置 Marvell M88E1000 PHY。线缆接入后，驱动按 PHY 协商出的速率和双工设置 MAC。收发沿用传统描述符，接收时由软件扣除 FCS。原版 NetConfig 列出的 39 个 I8254X PCI ID 中，已有 24 个接入原生驱动。[原版 PCI 列表](../../kolibrios/programs/network/netcfg/drivers.inc) · [Intel e1000 驱动中的 82543 实现](https://github.com/torvalds/linux/blob/master/drivers/net/ethernet/intel/e1000/e1000_hw.c)

QEMU 夹具从 GPIO 时钟边沿和数据方向解码 Clause 22 帧，并用模拟网卡执行 Microwire 和描述符 DMA。用例覆盖 ARP、Ping、持续近 MTU 流量和载波恢复。实体板卡的 PHY 时序和协商仍待真机验证。[测试文档](TESTING.md#intel-8254x-铜缆网卡)

## 316. Intel 82541 IGP 铜缆网卡

接入原版 NetConfig 列出的 82541EI、ER、GI、PI 及移动和板载变体，共七个 PCI ID。驱动用 PCI I/O 复位 MAC，从 EEPROM 自动装载的 RAL0／RAH0 取站点地址，通过 MDIC 分页校准 IGP PHY。早期 PHY 使用固定 MDI，第二版启用自动 MDI／MDIX。收发复用传统描述符，链路状态由 MAC 报告。原版 I8254X 清单中的 39 个 PCI ID 已接入 31 个。[8254x 开发手册](https://www.intel.com/content/dam/doc/manual/pci-pci-x-family-gbe-controllers-software-dev-manual.pdf) · [Intel e1000 的 IGP 初始化](https://github.com/torvalds/linux/blob/master/drivers/net/ethernet/intel/e1000/e1000_hw.c)

QEMU 分别用早期 82541EI 和第二版 82541GI 夹具检查分页访问、校准和恢复 PHY 发射，再经模拟网卡验证收发。实体板卡的 PHY 校准、长线缆协商及不同供电状态仍需真机验证。[测试文档](TESTING.md#intel-8254x-铜缆网卡)

## 317. Intel 82547EI／GI 铜缆网卡

接入 82547EI、EI Mobile 和 GI 的三个 PCI ID，原版 NetConfig 的 I8254X 清单已有 34／39 个接入。驱动通过 MMIO 复位 MAC，按 30 KiB 接收和 10 KiB 发送分配片上缓冲。EI 使用早期 IGP 校准，按备用熔丝状态决定是否应用软件模拟熔丝修正。早期型号在半双工发送可能跨越 FIFO 边界的大帧时，会保留原帧并等待描述符和 FIFO 排空，复位 FIFO 指针后再提交。GI 使用第二版 IGP 初始化。[8254x 开发手册](https://www.intel.com/content/dam/doc/manual/pci-pci-x-family-gbe-controllers-software-dev-manual.pdf) · [Intel e1000 FIFO 规避实现](https://github.com/torvalds/linux/blob/master/drivers/net/ethernet/intel/e1000/e1000_main.c)

QEMU 的 EI 夹具验证了模拟熔丝修正，以及半双工跨界时暂缓提交并完整发送原帧。EI 和 GI 夹具均验证 ARP、Ping、近 MTU 数据和载波恢复。实体半双工 FIFO 与 PHY 协商待真机验证。[测试文档](TESTING.md#intel-8254x-铜缆网卡)

## 318. Intel 8254x 铜缆变体与 82544 PCI-X 发送

按原版 NetConfig 清单接入 82540EM（`100a`）、82546GB（`105b`）以及 82544EI／GC 的 MAC 默认 ID（`1107`、`1112`）。82546GB 复用 CTRL_DUP 复位与双端口 MAC 地址分配。82544 铜缆和光纤型号在 PCI-X 模式下按帧长选择 DMA 缓冲起点，使最后一个字节落在奇数 DWORD，规避 82544 的发送勘误。原版清单已有 38／39 个 ID 接入，I218-V（`15a1`）仍待移植。[原版 PCI 列表](../../kolibrios/programs/network/netcfg/drivers.inc) · [8254x 开发手册](https://www.intel.com/content/dam/doc/manual/pci-pci-x-family-gbe-controllers-software-dev-manual.pdf#page=108) · [Intel e1000 的 PCI-X 发送规避](https://github.com/torvalds/linux/blob/master/drivers/net/ethernet/intel/e1000/e1000_main.c)

四个 ID 使用 QEMU 夹具验证。82546GB 夹具模拟第二功能号并检查其 MAC 和载波。82544 用例模拟 PCI-X 状态，逐帧核对 DMA 的末字节位置，并实际收发变长近 MTU 帧。PCI-X 总线和实体板卡仍待真机验证。[测试文档](TESTING.md#intel-8254x-铜缆网卡)

## 319. Intel I218-V (2) PCH 铜缆网卡

接入原版 NetConfig I8254X 清单的最后一个 PCI ID `8086:15a1`。D0 初始化用 PCH 软件信号量协调 PHY 访问，复位 MAC，继续使用固件提供的站点地址和板级校准，支持 PHY 从 SMBus 恢复。设备通过 I218 的分页 MDIO 配置 MDI／MDIX 和 10／100／1000 自协商，并复用原有 Intel 描述符收发。Network status 显示实际驱动型号。原版清单的 39 个 ID 现均有对应驱动入口。[原版 PCI 列表](../../kolibrios/programs/network/netcfg/drivers.inc) · [Linux e1000e 的 PCH 初始化](https://github.com/torvalds/linux/blob/master/drivers/net/ethernet/intel/e1000e/ich8lan.c)

两个 QEMU 夹具验证 D0、SMBus 恢复、ARP、Ping、持续近 MTU 流量和载波切换，已加入 CI。实体 PCH 的 PHY 供电时序和管理固件共用待验证。PCH Flash 启动回退见第 320 节。[测试文档](TESTING.md#intel-8254x-铜缆网卡)

## 320. I218-V 的 PCH Flash 启动回退

I218-V 在固件装载的站点地址不可用时，可通过 PCI BAR1 的硬件序列器读取 GbE Flash。驱动检查两个 bank 的签名和基础区校验和，从有效 bank 读取 MAC。硬件启用软件 PHY 配置时，驱动按 bank 边界读取并暂存板级配置表，持有 PHY 信号量时应用分页寄存器设置。固件持有管理功能时继续使用固件配置。Flash 访问仅发出读周期。PHY 和 NVM 底层错误经进位标志传给初始化，失败时释放信号量与临时 Flash 映射。[Linux e1000e 的 PCH Flash 实现](https://github.com/torvalds/linux/blob/master/drivers/net/ethernet/intel/e1000e/ich8lan.c)

QEMU 夹具模拟首 bank 校验失败、第二 bank 读错误后重试，以及回放板级 PHY 配置。用例以恢复的 MAC 发送和接收流量。实体板卡的 Flash 布局和板级配置仍待真机验证。[测试文档](TESTING.md#intel-8254x-铜缆网卡)

## 当前对标概况

移植目标是用原生 x86-64 实现原版 KolibriOS 的应用行为、系统能力和硬件覆盖。用户态程序和系统组件使用 64 位 ABI。原版 32 位可执行文件及 32 位运行环境不在兼容范围内。

普通桌面镜像打包了 157 个原生 x86-64 程序。按英文桌面生成的目录计数，15 个菜单页包含 14 个进入子菜单的条目和 102 个末级条目，其中 89 个末级条目已路由到原生程序。去掉 64 位版增设的 CHIP-8，原版菜单覆盖 88/101，其中 2D Demos 为 11/11，3D 菜单为 7/7。在 36 个桌面快捷方式中，34 个已有路由。Game Center 的 56 个原版条目中有 28 个能启动对应游戏。文件管理器等入口会共享实现。应用行为、界面和硬件覆盖需分别验收。

- 桌面具备原版英文入口布局、窗口管理、文件编辑和终端。窗口皮肤、许多快捷方式和应用仍待逐项对照。
- 应用差距包括 WebView 的完整排版、NetSurf、多媒体播放器、更多图像格式、7z 与其他归档功能、开发工具及大量游戏和演示。
- 内核已有原生进程、线程、进程间管道、程序与位置无关库装载、可写 FAT32 与 IPv4 基础网络。原版的更多磁盘控制器、更多网络服务和协议特性、显卡与声卡驱动、USB 外设及驱动装卸机制仍待移植。

## 321. 原生 EXT 数据卷

64 位内核可只读挂载整盘 EXT、MBR 0x83 主分区和逻辑分区，以及 GPT Linux Filesystem Data 分区。Files 和 Shell 可按区分大小写的路径浏览、打开文件，并将普通文件复制到 FAT32。内核支持 1、2、4 KiB 块、直接和多级间接块、EXT4 extent 树和稀疏文件。HDD Info 显示 EXT 卷的起始 LBA 和块大小。需要重放日志的卷会在探测时跳过。[EXT 磁盘格式](https://www.kernel.org/doc/html/latest/filesystems/ext4/index.html)

本阶段验证 EXT2 和常见 EXT4 磁盘布局。[测试命令](TESTING.md#ext-数据卷)

## 322. EXT 符号链接与目录复制

原生路径解析会跟随 inode 内联和数据块中的符号链接。绝对目标从同一 EXT 卷的根目录查找，相对目标从链接所在目录查找，路径末尾尚未处理的部分会继续解析。内核限制每次查找最多跟随 40 个链接。目录枚举保留链接属性，Files 可以进入指向目录的链接。[EXT inode 块格式](https://www.kernel.org/doc/html/latest/filesystems/ext4/ifork.html)

EXT 与 ISO9660 共用只读目录树复制逻辑。复制到 FAT32 时展开链接目标并保留原链接在目录中的名称。遇到失效链接、目录循环或复制错误时撤销本次创建的目标目录树。EXT 日志重放仍待移植。[测试命令](TESTING.md#ext-数据卷)

## 323. EXT 元数据校验

读取带 `metadata_csum` 的卷时，内核验证超级块、块组描述符、inode、外部 extent 节点、目录叶块及 HTree 索引块。支持用卷 UUID 派生 CRC32C 种子、使用超级块保存的种子，以及旧式 `gdt_csum` 块组描述符的 CRC16。损坏的挂载元数据会阻止挂载，后续读取遇到校验错误会返回 I/O 错误。[EXT4 校验格式](https://www.kernel.org/doc/html/latest/filesystems/ext4/checksums.html)

目录查找仍按块枚举 HTree 的叶节点。位图和扩展属性尚未进入读取路径，日志重放和写入仍待移植。[测试命令](TESTING.md#ext-数据卷)

## 324. EXT 文件属性和链接目标读取

原生 `SYS_MUTATE` 操作 19 读取最后一个符号链接存储的目标字符串，路径前面的链接照常解析。调用返回实际复制的字节数，非空缓冲区总会留一个字节写入 NUL。Shell 的 `readlink PATH` 通过该接口读取目标，包括目标已经不存在的链接。

Files 属性窗口读取 EXT 文件的最后访问日期、修改时间和 inode 中存在的创建时间。原生 `STAT` 与扩展目录记录也返回修改时间。时间按 UTC 转换为现有的 FAT 打包格式，超出其表示范围的时间显示为未知。带扩展时间字段的 inode 可以表示 2038 年以后的日期。[EXT inode 时间字段](https://www.kernel.org/doc/html/latest/filesystems/ext4/inodes.html)

此阶段的 EXT 修改操作在系统调用入口拒绝。[测试命令](TESTING.md#ext-数据卷)

## 325. EXT 已分配数据块的原位写入

原生 `MUTATE_WRITE_AT` 可以覆盖干净、无日志、可写介质上的 EXT 普通文件。写入前先验证整个请求范围，遇到文件尾、空洞或未初始化的 extent 会在写入任何字节前返回错误。RTC 可读时，成功写入会更新 inode 时间和相应的元数据校验值。设备写入失败时，接口返回已写入的字节数。[EXT4 超级块状态和特性](https://www.kernel.org/doc/html/latest/filesystems/ext4/super.html)

Hex editor 用 F2 保存已经打开的等长文件时，可以通过原位写入保存发生变化的字节区间。带日志的卷、标记为只读的卷以及受 inode 标志保护的文件继续拒绝写入。创建、删除、重命名、扩容、空洞分配和日志重放仍待实现。[测试命令](TESTING.md#ext-数据卷)

## 326. EXT 稀疏扩容与文件长度更新

原生 `MUTATE_RESIZE_FILE` 在可写的 EXT 卷上支持稀疏扩容。内核跳过空洞和未初始化的 extent，清零扩容区间内已初始化的块，再一次写入 inode 的长度、时间和校验字段。EXT 文件格式允许时可扩容至 4 GiB 以上。缩短文件时，若被裁掉的范围只含空洞，可以更新长度。需要释放块的缩短请求仍会被拒绝。[EXT4 inode 与块映射](https://www.kernel.org/doc/html/latest/filesystems/ext4/ifork.html)

`MUTATE_WRITE_AT` 可在请求范围已经映射的情况下跨原文件尾写入。内核清零写入起点与原文件尾之间的间隔，成功写完后发布新长度。活动文件句柄会同步新长度并保留当前位置。这一阶段处理文件长度和已分配的数据块。[测试命令](TESTING.md#ext-数据卷)

## 327. EXT 文件数据块分配

`MUTATE_WRITE_AT` 可以在干净、无日志且不使用配额的 EXT 卷上填充空洞。当前支持 EXT2 inode 的直接块和 EXT4 inode 内的叶级 extent，顺序分配的相邻块可合并为一个 extent。分配器从已初始化的块位图查找空闲块，检查位图校验和已知元数据范围，初始化整块数据，再更新位图、超级块与块组空闲计数、inode 块数和校验值。[EXT 块位图](https://www.kernel.org/doc/html/latest/filesystems/ext4/bitmaps.html) · [EXT 块组描述符](https://www.kernel.org/doc/html/latest/filesystems/ext4/group_descr.html)

每个新块先写入超级块的非干净状态，再提交分配信息和 inode，最后恢复干净状态。设备写入失败后，本次挂载拒绝继续修改该卷。空间耗尽时返回已提交的字节数。块回收、创建与删除文件、重命名、更新间接块或外部 extent 树、转换已预分配但未写入的 extent，以及日志重放仍待实现。[测试命令](TESTING.md#ext-数据卷)

## 328. EXT 缩短文件时回收数据块

`MUTATE_RESIZE_FILE` 支持回收 EXT2 文件末尾的直接块，以及 EXT4 内联 extent 中被截掉的块。已初始化块和未写入的预分配块都可回收。内核先提交缩短后的 inode 长度、块映射和块数，再清除块位图并更新空闲计数和校验值。设备错误会停止后续写入，每个已经回收的块都处于可见文件尾之外。[EXT 块映射](https://www.kernel.org/doc/html/latest/filesystems/ext4/ifork.html)

外部 extent 树和间接块的回收仍待实现。这两类文件可以缩短纯空洞的尾部。文件创建、删除、重命名和日志重放也仍待移植。[测试命令](TESTING.md#ext-数据卷)

## 329. 在 EXT 目录中创建普通文件

干净、无日志且未启用配额的 EXT 卷支持通过原生文件写入和 Shell 的 `touch`、`echo >` 创建普通文件。内核从已初始化的 inode 位图选择空闲 inode，更新块组和超级块的空闲 inode 计数，写入 inode 后发布目录项。带元数据校验的卷会同步更新位图、inode 和目录块的校验值。[EXT4 目录项](https://www.kernel.org/doc/html/latest/filesystems/ext4/directory.html) · [EXT4 块组描述符](https://www.kernel.org/doc/html/latest/filesystems/ext4/group_descr.html)

创建需要线性目录的现有块内有空间。创建完成后，文件数据通过原生偏移写入提交，追加现有文件也走这条路径。写入中途失败时，已经提交的内容仍可读回。覆写现有路径、扩展目录、更新 HTree、创建目录、删除和重命名仍待实现。[测试命令](TESTING.md#ext-数据卷)

## 330. EXT 普通文件与符号链接的重命名和删除

可写 EXT 卷的线性目录支持普通文件和符号链接的同目录重命名。名称变长时，可移到目录中已有的空位。操作保留原 inode，完成目录项更新后重算目录校验值。[EXT4 目录项](https://www.kernel.org/doc/html/latest/filesystems/ext4/directory.html)

删除符号链接时移除链接自己的目录项。删除有多个硬链接的文件时减少 inode 的链接计数，其余名称仍可访问原文件。删除最后一个链接会回收支持的数据块和 inode。当前仅回收直接映射及内联 extent，打开的文件描述符会阻止删除。跨目录重命名、目录删除、HTree 更新和日志重放仍待移植。[测试命令](TESTING.md#ext-数据卷)

## 331. EXT 同卷跨目录移动

普通文件、符号链接及线性目录可以在同一可写 EXT 卷的线性目录之间移动。移动保留 inode 和文件数据。移动目录时更新该目录的 `..`、两个父目录的链接计数和受影响的目录块校验值。内核沿目标父目录的祖先链查找，拒绝把目录移到自己的子树中。[EXT4 目录项](https://www.kernel.org/doc/html/latest/filesystems/ext4/directory.html)

目标目录需要有可用的目录项空间。带索引的目录跨父目录移动、目标覆盖、跨卷移动、目录删除及日志恢复仍待实现。[测试命令](TESTING.md#ext-数据卷)

## 332. EXT 新建目录和删除空目录

Shell 的 `mkdir` 和 `rmdir` 可操作符合现有写入条件的 EXT2 和 EXT4 卷。新目录分配首块，写入 `.`、`..` 和所需的 EXT4 校验尾，并更新父目录链接数、块组目录计数和空闲计数。删除前验证目录为空且没有打开的描述符，删除后归还目录 inode 和数据块。[EXT4 目录项](https://www.kernel.org/doc/html/latest/filesystems/ext4/directory.html)

父目录需要是线性目录且有可用的目录项空间。空目录回收覆盖直接块和内联 extent。递归删除、HTree 修改和日志恢复仍待移植。[测试命令](TESTING.md#ext-数据卷)

## 333. EXT 线性目录扩容

普通文件创建、`mkdir` 和同卷移动会先复用已有目录项空间。没有空位时，内核为线性父目录追加一个有效的目录块，再发布新目录项。EXT4 目录块包含校验尾。父目录扩容后，已打开的目录描述符也能读取新块。父目录和子目录都需要分配块时，`mkdir` 会先检查两个可用块和一个可用 inode。

扩容适用于直接块和可继续插入的内联 extent。间接块追加、extent 树分裂、HTree 写入和日志恢复仍待实现。[测试命令](TESTING.md#ext-数据卷)

## 334. EXT 一级间接块写入和回收

使用传统块映射的可写 EXT 卷可在 12 个直接块之后继续写入一级间接块。首次写入需要同时有间接表块和数据块的空间。内核先清零并分配间接表，再分配数据块、发布间接指针和文件长度。截断和删除会回收一级间接数据块，表清空后也释放表块，并更新 inode 的块计数。使用传统映射的线性目录扩容共用该分配路径。

二级、三级间接块的读路径保持可用，分配和回收仍待移植。带日志恢复需求的卷仍按现有只读规则处理。[测试命令](TESTING.md#ext-数据卷)

## 335. EXT 二级和三级间接块写入和回收

可写 EXT 卷的传统块映射现可分配一级、二级和三级间接块。读取和分配共用逻辑块索引的计算。新增一个分支前，内核先检查空闲空间是否足以容纳缺失的间接表和数据块，再逐级写入清零后的表。截断从最大的逻辑块回收数据，向上释放空表，保留截断边界以内的映射。最后一个链接删除和目录回收也使用这条路径。

现有写入条件继续适用。外部 extent 树的写入、HTree 更新和日志恢复仍待移植。[测试命令](TESTING.md#ext-数据卷)

## 336. EXT 递归删除

Files 的递归删除和 Shell 的 `rm -r` 已接入可写 EXT 卷。内核先遍历整棵线性目录树，验证目录的父子关系和链接计数，检查占用、不可变标记和受支持的回收映射。通过检查后，从叶到根删除目录项。符号链接只删除链接本身，树外仍有硬链接的文件继续保留。遍历帧和删除列表使用页分配，目录深度不占用系统调用栈。

操作复用逐项提交的 EXT 写入路径。介质写入错误可能使树只删除一部分。索引目录的递归修改、外部 extent 树写入和日志恢复仍待实现。[测试命令](TESTING.md#ext-数据卷)

## 337. EXT 创建符号链接和硬链接

Shell 的 `ln -s TARGET LINK` 和 `ln TARGET LINK` 已接入原生文件系统调用。符号链接原样保存目标，支持相对路径、卷内绝对路径和暂时不存在的目标。短目标保存在 inode 中，较长目标使用一个数据块。[EXT4 inode 布局](https://www.kernel.org/doc/html/latest/filesystems/ext4/ifork.html#symbolic-links)

硬链接可指向同一卷的普通文件或符号链接 inode。创建时增加 inode 的链接计数并更新状态变更时间。目的名称已存在时会拒绝覆盖。目标父目录需要符合现有 EXT 写入条件。索引目录修改仍待实现。[测试命令](TESTING.md#ext-数据卷)

## 338. EXT4 外部 extent 叶节点分配

可写 EXT4 文件可在已有外部 extent 叶节点内为稀疏区分配数据块。新映射可以并入相邻的已初始化 extent，也可以插入有剩余空间的叶节点。内核沿原索引定位叶节点，检查现有范围和校验值，分配数据后更新叶校验、inode 长度和块数。[EXT4 extent 树格式](https://www.kernel.org/doc/html/latest/filesystems/ext4/ifork.html#extent-tree)

本阶段要求保留索引键。叶节点分裂、索引键回写、外部树的块回收和未写入 extent 的转换仍待实现。[测试命令](TESTING.md#ext-数据卷)

## 339. EXT4 未写入 extent 转换

偏移写入可以复用未写入 extent 的物理块。内核先补零本次写入未覆盖的字节，提交数据后再发布已初始化的映射。其余区间保持未写入状态。可合并的相邻已初始化区间会合并。转换适用于内联和外部叶节点，保留索引键、块位图和 inode 块数。[EXT4 extent 格式](https://www.kernel.org/doc/html/latest/filesystems/ext4/ifork.html#extent-tree)

叶内拆分需要可用记录槽位。叶节点分裂和外部树的块回收仍待实现。[测试命令](TESTING.md#ext-数据卷)

## 340. EXT4 外部 extent 树回收

截断和最后一个链接的删除可以回收外部 extent 树。内核从最大的逻辑块开始，缩短或移除已初始化和未写入的 extent，释放空叶及空索引节点。保留的映射仍可读取。最后一个索引项被移除后，inode 恢复为空的内联 extent 根。更新后的节点重新计算校验值。[EXT4 extent 格式](https://www.kernel.org/doc/html/latest/filesystems/ext4/ifork.html#extent-tree)

回收期间保持超级块未清洁，直到本次树更新完成。叶节点分裂、写入时改变索引键和日志恢复仍待移植。[测试命令](TESTING.md#ext-数据卷)

## 341. EXT4 extent 树增长与索引键更新

内联 extent 根写满后可提升到外部节点。外部叶节点或其上层索引节点缺少空间时，内核从有空间的父节点向下拆分，并发布新右侧节点的索引项。写入落在原首键之前时会沿路径更新受影响的索引键。未写入 extent 的转换也能使用这条增长路径取得记录槽位。[EXT4 extent 树格式](https://www.kernel.org/doc/html/latest/filesystems/ext4/ifork.html#extent-tree)

增长仍受 EXT4 最大树深度和卷剩余空间限制。HTree 目录更新和日志恢复仍待移植。[测试命令](TESTING.md#ext-数据卷)

## 342. EXT4 HTree 目录条目写入

已有 HTree 索引的可写目录支持创建文件和链接、移动、改名及删除条目。内核用 Legacy、Half-MD4 和 TEA 哈希定位目标叶，按超级块配置解释字节符号。跨哈希范围改名时将名称迁入对应叶块。移动有索引的目录时更新其 `..` 和根节点校验值。[EXT4 HTree 格式](https://www.kernel.org/doc/html/latest/filesystems/ext4/directory.html#hash-tree-directories)

写入需要目标叶已有可用空间。叶分裂、索引节点增长和日志恢复仍待移植。[测试命令](TESTING.md#ext-数据卷)

## 343. EXT4 HTree 分裂和索引增长

已有索引的目录在目标叶写满时会按名称哈希重新分配条目，向目录文件追加叶块并写入新的分界键。分界两侧有相同哈希时会记录延续位。满根可以提升到内部节点，满内部节点可以在父节点有空间时分裂。改名遇到同目录分裂时会重新查找旧条目。[EXT4 HTree 格式](https://www.kernel.org/doc/html/latest/filesystems/ext4/directory.html#hash-tree-directories)

提交期间保持超级块未清洁，直到新叶和索引全部写入。普通线性目录自动转 HTree、LARGEDIR 扩展以及日志恢复仍待移植。[测试命令](TESTING.md#ext-数据卷)

## 344. EXT4 线性目录自动转换与 LARGEDIR

启用目录索引的卷在单块线性目录写满时，可以在同一次修改中把首块转成 HTree 根，并将原条目迁入一到两个叶块。根节点采用超级块指定的哈希版本。超级块在根和叶提交前保持未清洁。

识别 LARGEDIR 卷并读取其 64 位目录长度。这类卷可以把 HTree 提升到两层内部索引。普通卷沿用原来的索引深度限制。日志恢复仍待移植。[测试命令](TESTING.md#ext-数据卷)

## 345. EXT4 内部 JBD2 日志恢复

挂载带恢复标志的卷时，内核先扫描内部 JBD2 环形日志。支持无校验日志、CRC32C v2 和 v3，以及 32 位和 64 位块号。按事务提交记录选取要恢复的块，处理撤销和转义，并保护日志区域。所有待重放记录校验通过后才开始写回。写回普通块、清空日志和清除 EXT 恢复标志之间通过块设备刷新隔开。VirtIO 块设备在传统和现代 PCI 路径上协商并发送刷新请求。[JBD2 磁盘格式](https://www.kernel.org/doc/html/latest/filesystems/ext4/journal.html)

恢复后，带日志的卷以只读方式挂载。外置日志、异步提交、快速提交和孤儿 inode 清理仍待实现。恢复需要底层介质提供持久化刷新。[测试命令](TESTING.md#ext4-内部日志恢复)

## 346. USB 磁盘日志恢复与 JBD2 校验 v1

通过写入能力探测的 USB BOT 逻辑单元向块层开放显式刷新。挂载恢复用该接口发送同步的 SCSI SYNCHRONIZE CACHE，沿用原有 LUN 选择、写保护检查和命令失败处理。定向用例通过 QEMU xHCI 恢复 EXT4 分区，并在同一 USB 磁盘上确认损坏分区保持原样。[测试命令](TESTING.md#ext4-内部日志恢复)

JBD2 v1 使用事务级 CRC32，依次累计描述符及其数据块，提交记录必须带有匹配的类型、长度和值。校验失败的事务不会写回。带 v1 标志但提交记录未填校验字段的旧记录仍会被拒绝。[JBD2 恢复实现](https://github.com/torvalds/linux/blob/master/fs/jbd2/recovery.c)

## 347. EXT4 异步提交恢复

内部 JBD2 日志支持带校验的异步提交。扫描遇到校验错误时会检查日志中是否还有更晚的提交。错误只出现在尾部时，先前通过校验的事务仍可重放。发现后续提交时，恢复会失败，磁盘内容保持原样。同步日志仍要求其提交记录和数据通过校验。

CRC32C 提交块若保有完整头部，可以在其余字节视为零时重新检查校验值，兼容提交头已落盘而块尾保留旧字节的情形。无校验的异步日志、快速提交和外置日志仍不支持。[Linux JBD2 恢复实现](https://github.com/torvalds/linux/blob/master/fs/jbd2/recovery.c) · [测试命令](TESTING.md#ext4-内部日志恢复)

## 348. 原生 exFAT 数据卷读取

整盘和数据分区可挂载 512 字节逻辑扇区、单 FAT 的 exFAT 卷。驱动校验主引导区，必要时使用备份。文件查找使用卷内的大小写转换表，目录读取校验完整目录项集，并向原生文件接口提供 UTF-8 名称、64 位长度和时间戳。连续分配和 FAT 簇链均可读取，文件初始化长度之后按零返回。

文件和目录可以复制到 FAT32。本阶段先提供只读挂载，原版 `kernel/trunk/fs/exfat.inc` 中的删除和元数据修改见第 349 节。[exFAT 格式](https://learn.microsoft.com/en-us/windows/win32/fileio/exfat-specification) · [测试命令](TESTING.md#exfat)

## 349. exFAT 元数据修改与删除

原生文件接口支持修改 exFAT 文件和目录的属性及时间戳，`touch` 可以更新时间戳。修改后重算目录项集校验值。删除普通文件或空目录时，先检查打开的描述符、目录是否为空、簇链长度和分配位图，再撤销目录项并回收簇。连续区域清除位图位，碎片化区域同时清理 FAT 链。删除限于包含标准流记录和文件名记录的目录项集。

写入需要通过校验的主引导区、干净的卷和支持持久化刷新的块设备。写入前设置卷的 dirty 标志，撤销目录项后刷新再释放簇，最终刷新成功才清除标志。用备份引导区挂载的卷继续只读。[exFAT 格式](https://learn.microsoft.com/en-us/windows/win32/fileio/exfat-specification) · [测试命令](TESTING.md#exfat)

## 350. 原生 NTFS 数据卷读取

NTFS 卷以只读方式挂载。驱动读取 MFT 簇映射，检查 FILE 和 INDX 记录的扇区更新序列，并在首个 MFT 记录损坏时尝试镜像。目录扫描覆盖驻留索引根和由位图标记的索引块。文件名称按卷内 `$UpCase` 表比较，DOS 别名可用于查找。原生应用可查询文件长度和时间戳、读取驻留及非驻留数据，以及复制目录到 FAT32。稀疏区和未初始化的文件尾读为零。

本阶段适用 512 字节逻辑扇区。跨 MFT 记录的属性列表见第 351 节。压缩、加密、重解析点及写入功能仍待移植。[MFT 记录和属性](https://learn.microsoft.com/en-us/windows/win32/devnotes/master-file-table) · [测试命令](TESTING.md#ntfs)

## 351. NTFS 属性列表与扩展记录

通过驻留或非驻留的 `$ATTRIBUTE_LIST` 查找普通文件的无名 `$DATA`，以及目录的 `$I30` 索引根、索引分配和位图。卷的 `$UpCase` 表也可经扩展记录读取。读文件和目录时按虚拟簇选择扩展记录，验证记录序号、所属基记录、属性实例号和区间边界。稀疏区及未初始化尾部保持原有的读零语义。

本阶段的属性列表缓冲上限为 256 KiB。MFT 自身的跨记录映射见第 352 节。命名数据流仍待移植。[NTFS 属性类型](https://learn.microsoft.com/en-us/openspecs/windows_protocols/ms-fscc/a82e9105-2405-4e37-b2c3-28c773902d85) · [测试命令](TESTING.md#ntfs)

## 352. NTFS 分段 MFT 引导

MFT 的无名数据属性可以分布在基记录和多个扩展记录中。内核先解析首个 MFT 记录或其镜像，再按虚拟簇顺序加载各个记录。加载过程中只允许读取已映射范围内的记录，并检查连续覆盖、记录归属和序号。已验证的簇映射保存在按需分配的页中，切换卷或加载失败时回收。

QEMU 夹具把后一个扩展记录放在前一个扩展刚映射的区域，并从映射占用第二页的范围读取文件记录。指向尚未映射区域的引导引用会被拒绝。[MFT 格式](https://learn.microsoft.com/en-us/windows/win32/devnotes/master-file-table) · [测试命令](TESTING.md#ntfs)

## 353. NTFS 原位覆写

原生文件覆写接口可改写已有的驻留数据和已分配、已初始化的簇。内核在写前验证整个请求的簇映射。写入驻留属性时，内核重建并递增所属 MFT 记录的更新序列，包含数据位于扩展记录的情况。完成后刷新块设备。

写入要求主 MFT 可用、卷标记正常、日志最近的重启页状态干净，且没有检测到 Windows 休眠。卷元数据、`$Extend` 子树和只读文件受写入保护。新增文件、扩容、填补稀疏洞、时间戳更新和日志回放仍待移植。[原版 NTFS 驱动](../../kolibrios/kernel/trunk/fs/ntfs.inc) · [测试命令](TESTING.md#ntfs)

QEMU 核对了跨簇和跨更新序列位置的写入、拒绝请求后的源盘完整性，以及通过桌面 Shell 导出的文件字节。exFAT 和 EXT 存储专项通过。

## 354. NTFS 分配位图与空日志

容量查询读取 MFT 第 6 号记录的 `$Bitmap` 数据流，支持驻留数据、非驻留游程和属性扩展记录。系统分批统计有效簇，短位图和含稀疏洞的位图返回错误，末字节的填充位不参与统计。原生容量接口可查询只读 NTFS 卷。[NTFS 元数据记录](https://raw.githubusercontent.com/tuxera/ntfs-3g/edge/include/ntfs-3g/layout.h) · [测试命令](TESTING.md#ntfs)

原位覆写允许使用已清空的 `$LogFile`。内核检查所有可能的重启页位置，确认对应扇区均为 `0xff`，并继续检查卷状态和休眠标志。只有首个页头被擦除的日志仍会阻止写入。[NTFS-3G 日志检查](https://raw.githubusercontent.com/tuxera/ntfs-3g/edge/libntfs-3g/logfile.c)

## 355. NTFS 已初始化长度与故障保护

已有文件可在逻辑长度内写入已分配区域中尚未初始化的字节。写入前检查整个目标区和需要补零的间隙。补零时跳过稀疏洞，数据刷盘后才更新无名数据属性的已初始化长度。属性扩展记录和跨游程路径沿用同一规则。

修改 MFT 前，内核在主 `$Volume` 和 `$MFTMirr` 中的副本设置待修复标记。成功刷盘后先清除镜像标记，再清除主记录标记。当前写入要求两份卷记录可读取且序列号与卷标记一致，并要求镜像的首个游程连续覆盖前四个记录。[测试命令](TESTING.md#ntfs)

## 356. NTFS 文件扩容和簇分配

原生文件长度接口支持 MFT 记录内的驻留数据改长，以及普通非驻留数据扩容。扩容计划可以从多个空闲区选簇，并写入新的映射对。空间不足时保留原始记录与分配位图。新增区在实际写入前按未初始化数据读为零。

扩容先刷盘 `$Bitmap`，再提交文件记录、`$FILE_NAME` 以及父目录 `$I30` 中的长度。提交中断后，卷保持待修复状态，已分配的簇仍保留。长度更新要求数据和文件名属性位于基记录。目录索引和多文件名布局见第 360、361 节。[测试命令](TESTING.md#ntfs)

## 357. NTFS 截短和磁盘空间回收

截短可切分最后一个保留的游程并回收余下的簇。内核先核对待释放簇已在 `$Bitmap` 中分配，并拒绝同一数据流中重复引用待释放簇的游程。文件记录和父目录索引刷盘后才清除分配位。截到零长度会转为空的驻留数据属性。重新增长时，新增长度仍按未初始化数据读为零。

释放位图时发生 I/O 错误，卷保留待修复标记。重挂载后可读取已提交的较短文件，尚未释放的簇继续保留。[测试命令](TESTING.md#ntfs)

## 358. NTFS 驻留文件转为非驻留

文件增长超过 MFT 记录可用空间时，内核把原来的驻留值暂存，规划可分散的簇游程，并保留同一记录内的后续属性。内核先刷盘簇分配位图，再复制并刷盘原有内容。文件记录及目录长度更新完成后，新增区按未初始化数据读为零。空驻留文件转换时也遵循该规则。

复制阶段发生块写错误时，转换保留原驻留记录和两份待修复标记。重新挂载可读取原始文件，转存所用的簇仍保持占用，等待恢复。日志回放仍待移植。[测试命令](TESTING.md#ntfs)

## 359. NTFS 写入越过文件尾

原生 `MUTATE_WRITE_AT` 可以扩展普通 NTFS 文件。驻留数据能在同一记录内增长，也可以转存到新分配的簇。非驻留文件扩展时保留原来的预分配簇，需要额外空间时再追加游程。内核先验证可分配空间，补零写入起点与原已初始化长度之间的间隙，再刷盘并提交新文件长度。待更新的数据和文件名属性须位于基记录。

扩展前的空间不足不会改变原文件或位图。数据 I/O 在提交新长度前失败时，调用返回原已初始化范围内已写入的字节数，旧文件尾保持有效。卷保留待修复标记，以及未发布游程的分配位。[测试命令](TESTING.md#ntfs)

## 360. NTFS 外部分配目录索引写入

文件长度变更可同步位于基记录、MFT 扩展记录或 `$INDEX_ALLOCATION` 中的 `$I30` 目录键。内核按文件引用、父引用、文件名和命名空间匹配目录键。对于 `INDX` 块，先解析并校验每段物理映射，再重建更新序列并写回。一个索引块可以分布在不同的数据游程和属性扩展记录中。

文件记录刷盘后再提交目录索引。如果索引块只写入一部分，主卷与镜像保留待修复标记。再次挂载时，读取会拒绝更新序列不一致的块。[测试命令](TESTING.md#ntfs)

## 361. NTFS 多文件名和现有硬链接的长度同步

截短、扩容和写入越过文件尾会更新基记录内的每个 `$FILE_NAME`，以及对应父目录中的索引键。长文件名、DOS 短文件名和各硬链接按完整引用与命名空间逐一校验。属于同一个索引容器的修改合并写回。跨页索引块的暂存页在完成或失败后都会回收。

缺失或过期的索引引用，以及修复数组与目录键重叠的索引块，都会在写盘前阻止整个请求。创建和删除 NTFS 硬链接仍待移植。[测试命令](TESTING.md#ntfs)

## 362. NTFS 新建普通文件和目录

`mkdir`、`touch` 和文件写入可以在可写 NTFS 卷的驻留叶目录索引中创建条目。内核从已初始化的 MFT 区域分配记录，更新驻留或非驻留的 `$MFT::$BITMAP`。复用记录会换用新的引用序列。创建的 `FILE` 记录使用父目录的安全描述符 ID，目录键按卷的 `$UpCase` 顺序插入。

先刷盘待修复标记和 MFT 分配位，再刷盘新记录和父目录索引。中途写入失败时保留待修复状态。MFT 扩容和目录索引分裂仍待移植。[测试命令](TESTING.md#ntfs)

## 363. NTFS 覆盖保存已有文件

文件写入的覆盖模式可替换基记录中的未压缩、非稀疏、未加密的未命名数据流，包括同长度替换、缩短和清空。其他命名数据流保留，长文件名、短文件名和已有硬链接共享新内容及长度。新的非驻留数据写入独立的簇，待新 MFT 记录及其目录索引刷盘后才释放旧簇。

空间不足会在写盘前返回。发布文件记录前发生数据写入故障，旧文件仍可读，卷保留待修复标记和新簇的分配位。[测试命令](TESTING.md#ntfs)

## 364. NTFS 删除文件名和驻留空目录

删除命令可以从驻留索引或外部索引的叶节点摘除目录键。可唯一配对的 Win32 长名和 DOS 短名一起删除，其他硬链接继续访问同一文件。删除最后一个链接时，先刷盘目录索引，再回收文件记录和普通数据簇。驻留索引为空的目录也可以删除。已打开的对象会阻止删除。

这一阶段覆盖基记录内的普通数据流及驻留属性。外部空目录、稀疏和命名数据流回收、内部索引键删除见第 373–376 节。一般树重平衡、递归删除、扩展记录回收和 NTFS 硬链接创建仍待移植。[测试命令](TESTING.md#ntfs)

## 365. NTFS 文件属性和时间

文件属性接口可修改只读、隐藏、系统、归档标志及创建、修改、访问时间。内核校验日历字段，把原生时间格式转换成 NTFS 的 UTC 时间，同时更新 `$STANDARD_INFORMATION`、各个 `$FILE_NAME` 和目录索引键。创建时间的小数部分可以往返读取。

`touch` 可以更新已有文件的修改和访问时间，也可按传入时间创建空文件。零字节写入只更新时间。现有项的元数据更新要求相关标准信息和完整文件名列表位于基记录，打开的描述符仍会阻止修改。[测试命令](TESTING.md#ntfs)

## 366. NTFS 外部目录索引中新建条目

新建路径使用卷的 `$UpCase` 表比较名称，按分隔键逐层选择叶节点。现有 `$INDEX_ALLOCATION` 块有空位时，可在其中插入文件或目录键。内核会检查子块分配位、虚拟簇号和更新序列。驻留索引根位于 MFT 扩展记录时，写回实际持有索引的记录。

外部叶节点可能跨不同的数据游程。文件记录刷盘后，内核重建索引块的更新序列并按区段写入。子块无效或空间不足会在写盘前返回。直接挂在驻留根下的满叶节点可以分裂，见第 368 节。[测试命令](TESTING.md#ntfs)

## 367. NTFS 驻留目录索引扩容

驻留索引的新增键放不进 MFT 基记录时，内核可以把原有键和新增键迁到第一个外部 `INDX` 块。父记录新增 `$INDEX_ALLOCATION` 和 `$I30` 位图，索引根指向新块。分配可以跨多个游程，父记录后续属性保留。

先刷盘新块及其分配位，再切换父记录的索引根。若新块写入中断，重启后仍可读取原有驻留索引，卷保持待修复状态。当前扩容要求全部键能放入一个外部块，且索引根与新属性能放在基记录中。[测试命令](TESTING.md#ntfs)

## 368. NTFS 驻留根直属叶节点分裂

驻留根直接指向的外部叶节点写满后，内核按键字节数选择分隔键，把两半写入新索引块。两块刷盘后，同一次 MFT 基记录写入发布分隔键、新子块和位图，并把旧叶节点的位图位清零。写入新块中断时，旧叶及父索引仍可读取，卷保持待修复状态。

当前要求驻留根、索引分配和位图位于同一个 MFT 基记录。驻留根增高和外部父节点分裂分别见第 370 节和第 372 节。[测试命令](TESTING.md#ntfs)

## 369. NTFS 分裂时复用索引空槽

分裂时优先从现有索引流的位图选择未使用的槽位，两个槽位可以不相邻。内核会核对复用位置的物理映射，避免稀疏或互相重叠的游程。还缺一个槽位时只追加一个块，两个槽位都可复用时索引流长度和卷分配位图保持原样。

原叶节点保持占用到父记录发布。写入复用块发生故障时，重启仍可读取当前有效的目录索引。两个新槽位都刷盘后，父记录才同时发布新引用和旧槽的释放状态。[测试命令](TESTING.md#ntfs)

## 370. NTFS 满索引根增高

直属叶节点分裂时，如果驻留根或其后续属性放不进 MFT 基记录，内核把分隔键和原根的子引用迁到新的外部分支块。缩小后的驻留根只保留指向该分支的入口。原有兄弟节点保持原来的引用，创建路径能继续向下一层查找和插入键。

新叶和分支全部刷盘后才发布父记录。分支写入故障时，原索引树仍可读取。当前要求分隔键及原根所有键能放入一个外部分支块。[测试命令](TESTING.md#ntfs)

## 371. NTFS 多层索引中的叶节点分裂

已有外部分支的子叶写满时，如果直接父节点还有空间接收分隔键，内核会分裂该叶节点，并从下往上写出替换后的外部祖先节点。旁支保留原引用。新路径全部刷盘后，一次写入 MFT 基记录切换驻留根和索引位图，再允许复用旧路径的槽位。

任意新节点写入失败时，旧路径仍可读取。当前要求驻留根、索引分配和位图位于同一基记录。[测试命令](TESTING.md#ntfs)

## 372. NTFS 多层索引向上分裂

叶节点和外部父节点同时写满时，分隔键继续向上提升。内核从下往上准备分支快照，为新叶和外部分支选择空槽或分配新簇。已经接纳分隔键的分支以上只需替换子引用。驻留根空间不足时仍可增高。

写入过程中，旧叶、旧分支和旁支保持可读。新路径全部刷盘后，父记录一次发布新根入口及索引位图。新节点写入失败时卷保留待修复标记，重启仍能读取原目录。当前要求索引根、索引分配和位图位于同一 MFT 基记录。[测试命令](TESTING.md#ntfs)

## 373. NTFS 删除带外部索引的空目录

`rmdir` 可删除仍保留外部索引的空目录。内核沿终止键验证每层索引，并核对位图的全部占用位。仍有文件名、引用未分配块或出现游离索引块时会拒绝删除。

提交前检查索引流和非驻留位图的游程、簇重叠及卷分配位。先刷盘父目录和已退役的文件记录，再释放簇和 MFT 位图。回收写入中断时保留卷待修复标记。当前回收要求索引属性位于目录的 MFT 基记录，且父目录中的名称可从叶节点摘除。[测试命令](TESTING.md#ntfs)

## 374. NTFS 稀疏文件和命名数据流回收

删除文件的最后一个链接时，内核可回收 MFT 基记录内多个数据流的分配，包括稀疏的默认流、普通命名流和稀疏命名流。内核独立校验虚拟长度和磁盘簇数，只把实际映射的簇加入释放计划。全空洞的文件可直接回收文件记录。

所有数据流共享同一份释放计划。游程重叠、分配计数错误或簇在卷位图中未分配时，内核会在摘除目录键前返回错误。压缩、加密和通过属性列表跨 MFT 记录的流仍待支持。[测试命令](TESTING.md#ntfs)

## 375. NTFS 删除目录索引内部键

要删除的名称位于索引根或外部分支时，内核会尝试从左侧子树的末端叶节点提取前驱。左侧没有可用键或父节点放不下时，可改用右侧子树的后继。替代键保留原分隔位置的子引用，驻留根后续属性随索引长度调整而移动。

新分隔键先刷盘，替代项再从原叶节点移除。第二次写入失败时保留卷的待修复标记，替代项在两个位置均可见，原文件记录仍占用。没有可用叶键时可尝试摘除空子树，见第 376 节。替代键需要继续扩容及一般树重平衡的情况仍待补齐。[测试命令](TESTING.md#ntfs)

## 376. NTFS 删除分隔键时回收空子树

相邻叶节点都没有可用键时，内核会检查相邻子树。仅由终止项组成的分支链可直接摘除，另一侧的子树保留。目录可复用摘除后的索引槽。验证范围包括各层子引用、分配位、块头及终止项。

驻留索引根和位图同在父记录时一起发布。外部分支先刷盘，再清除位图；位图写入故障时空槽仍占用，卷保留待修复标记。此路径要求索引位图驻留在目录的 MFT 基记录。[测试命令](TESTING.md#ntfs)

---

## 377. Fplay 的紧凑采样尺寸表

原生 Fplay 可读取 MOV 和 MP4 的 `stz2`，支持 4、8、16 位采样尺寸。紧凑表与 `stsz` 共用轨道样本索引、媒体范围校验和跳转逻辑。分片文件首段使用普通采样表时，也可由 `stz2` 提供尺寸。[原版 FFmpeg 解复用器](../../kolibrios/contrib/sdk/sources/ffmpeg/ffmpeg-2.8/libavformat/mov.c) · [测试命令](TESTING.md#fplay-quicktime-mov)

QEMU 验证了紧凑表的 MJPEG 帧、跨缓存的 PCM、变帧率跳转、音频编辑及截断拒绝。混合分片 MP4 用例覆盖首段采用紧凑表的 AAC 音轨及后续分片的播放和跳转。

## 378. Fplay 的 G.711 音轨

原生 Fplay 可播放 AVI 中的 A-law／μ-law，以及 QuickTime MOV 的 `alaw`／`ulaw` 音轨。解码保留单声道或交错双声道，输出使用现有 48 kHz PCM 队列。MOV 音轨沿用媒体时间和编辑列表，跳转按源采样位置重新读取。[ITU-T G.711](https://www.itu.int/rec/T-REC-G.711/en) · [QuickTime 声音格式](https://developer.apple.com/documentation/quicktime-file-format/sound_sample_data) · [测试命令](TESTING.md#fplay-视频播放器)

两种格式的各 256 个编码值与 FFmpeg 的线性 PCM 输出一致。QEMU 的 AVI 和 MOV 用例核对左右声道、PCM 幅值及跳转后的音调。用 FFmpeg 生成的分片 MOV 也通过 8 kHz 单声道 A-law 播放检查，两侧输出一致。

---

## 379. PCI IDE 与 ATAPI 的命令截止时间

PCI IDE 启动时用 PIT 校准 TSC。ATA 的任务文件、总线主控 DMA、缓存刷新和 ATAPI 数据阶段在等待设备时使用经过时间，运行期间继续允许屏蔽中断。缓存刷新有单独的 30 秒预算。启动校准失败时沿用有界的轮询次数。[测试命令](TESTING.md#pci-ide-总线主控-dma)

QEMU 8.2.2 验证了限速 IDE 盘写入后冷启动读回、DMA 出错后回退到 PIO、实时 SMART 和 ATAPI 换盘。此前云端的 IDE 保存超时仍待复验。

---

## 380. XFS 只读卷

64 位内核接入 XFS v4 和 v5 的只读挂载，支持整盘和 Linux 数据分区。目录可读取 inode 内联条目或目录数据块。文件可通过 inode 内的 extent 表读取，跨 allocation group 的地址按实际组长度换算，空洞和未写入区段返回零。XFS 名称按字节区分大小写，Files 和 Shell 共用原生目录接口，也可复制到 FAT32。

v5 超级块、inode 和目录块会校验 CRC32C。日志重放和实时设备仍待处理。[原版只读驱动](../../kolibrios/kernel/trunk/fs/xfs.asm) · [XFS 数据结构](https://github.com/torvalds/linux/blob/v6.12/fs/xfs/libxfs/xfs_format.h) · [测试命令](TESTING.md#xfs)

## 381. XFS 外部 extent B 树

文件和目录的 extent 表可以从 inode 内的根节点延伸到多层磁盘块。内核根据逻辑块号选择分支，按实际 allocation group 位置读取叶节点，并用后继键限定跨叶空洞的零填充范围。v4 和 v5 均检查节点层级、计数、键顺序和叶节点起点。v5 还校验块地址、归属 inode、元数据 UUID 和 CRC32C。[XFS B 树块布局](https://github.com/torvalds/linux/blob/v6.12/fs/xfs/libxfs/xfs_bmap_btree.h) · [测试命令](TESTING.md#xfs)

## 382. XFS 目录哈希索引

打开文件和解析路径组件时，XFS 可查询目录块内嵌的叶索引、独立叶索引和多层目录树。索引条目仍通过现有 extent 映射读取，命中哈希后会核对数据块中的名称原始字节。同哈希的候选可跨相邻叶节点查找，已废弃的条目会跳过。原生目录枚举继续按数据块顺序返回条目。[XFS 目录块布局](https://github.com/torvalds/linux/blob/v6.12/fs/xfs/libxfs/xfs_da_format.h) · [测试命令](TESTING.md#xfs)

## 383. MidAMP 目录导入和 SMPTE 计时

按 F5 可用 Files 选择文件夹，并将该目录下的 `.MID` 和 `.KAR` 文件一次加入播放列表。扩展名不区分大小写。原生 MIDI 播放也接受 24、25、30 fps 和 29.97 fps drop-frame 时间基准。SMPTE 播放按文件头的帧率和每帧刻度计算，曲中的速度事件只影响每拍脉冲数计时。 [原版目录导入](../../kolibrios/programs/media/midamp/event.inc) · [MIDI 文件规范](https://midi.org/standard-midi-files) · [测试命令](TESTING.md#midamp)

## 384. MidAMP 播放列表多选和剩余时间

MidAMP 的列表支持 Shift 选择一段、Ctrl 点击切换单项、Ctrl+A 全选和 Delete 批量删除。删除后会保存列表。若当前曲目留在列表中，其播放或暂停位置随曲目一起保留。双击曲目按系统的双击间隔启动播放，点击时间可在已播和剩余时间之间切换。 [原版播放列表操作](../../kolibrios/programs/media/midamp/event.inc) · [测试命令](TESTING.md#midamp)

## 385. RTL8139 的 OEM 网卡

RTL8139 的 PCI 绑定补齐原版 NetConfig 列出的 19 个 ID。OEM 型号使用传统的连续接收环和四个发送槽，按芯片代际恢复时钟和电源状态。驱动在缓冲地址初始化后开启 PCI 总线主控，并配置 10／100 Mbps 自动协商。Network status 随链路断开和恢复更新。 [原版 PCI 设备表](../../kolibrios/programs/network/netcfg/drivers.inc) · [Linux RTL8139 初始化](https://github.com/torvalds/linux/blob/v6.12/drivers/net/ethernet/realtek/8139too.c) · [测试命令](TESTING.md#rtl8139-oem-网卡)

## 386. ASIX AX88140 和 ADMtek AN985

接入原版 NetConfig 列出的 `125b:1400` 和 `1317:0985`。AX88140 从 SROM 读取站点地址和介质配置，经 CSR9 控制外置 PHY，并通过索引寄存器写入接收过滤表。AN985 通过片内寄存器读取 MAC 和 PHY，启用发送欠载自动恢复。两款网卡直接设置地址过滤寄存器，共用 Tulip DMA 队列。Network status 会显示各自型号。 [原版 PCI 设备表](../../kolibrios/programs/network/netcfg/drivers.inc) · [Linux Tulip 初始化](https://github.com/torvalds/linux/blob/v6.12/drivers/net/ethernet/dec/tulip/tulip_core.c) · [测试命令](TESTING.md#pci-网卡和-ata-磁盘)

## 387. Lite-On LC82C168 PNIC

接入原版 NetConfig 的 `11ad:0002`，使用 PNIC 专用寄存器读取 EEPROM 和访问外置 MII PHY。装有内置 PHY 的板卡使用 NWay，远端故障时重新协商，恢复后更新速率、双工和载波状态。接收 FIFO 勘误导致帧跨多个描述符时，驱动按末描述符给出的长度恢复帧，并校验以太网 FCS 后交给网络栈。 [原版 PCI 表](../../kolibrios/programs/network/netcfg/drivers.inc) · [Linux PNIC 链路初始化](https://github.com/torvalds/linux/blob/v6.12/drivers/net/ethernet/dec/tulip/pnic.c) · [FreeBSD FIFO 勘误](https://github.com/freebsd/freebsd-src/blob/main/sys/dev/dc/if_dc.c#L2542) · [测试命令](TESTING.md#pci-网卡和-ata-磁盘)

## 388. Macronix MX98713 和 MX98715

接入 `10d9:0512` 和 `10d9:0531`，至此原版 NetConfig 的 DEC21X4X 列表中 9 个 PCI ID 均有原生 64 位驱动入口。初版 MX98713 使用外置 MII，访问 PHY 时暂时切换 CSR6 的端口选择位。MX98713A 和 MX98715 使用内置 NWay，支持 10/100 Mbps 双工协商、断链重协商，以及无法协商双工的旧式对端连接。驱动按芯片修订版配置扩展寄存器，并优先使用 SROM 指针指向的 MAC 地址。 [原版 PCI 表](../../kolibrios/programs/network/netcfg/drivers.inc) · [FreeBSD 芯片修订版](https://github.com/freebsd/freebsd-src/blob/main/sys/dev/dc/if_dc.c#L2018) · [FreeBSD NWay 寄存器操作](https://github.com/freebsd/freebsd-src/blob/main/sys/dev/dc/dcphy.c#L277) · [Linux CSR20 配置](https://github.com/torvalds/linux/blob/v6.12/drivers/net/ethernet/dec/tulip/tulip_core.c#L423) · [测试命令](TESTING.md#pci-网卡和-ata-磁盘)

## 389. AMD PCnet/FAST III 和 PCnet/Home

接入 `1022:2625` 和 `1022:2001`，覆盖原版 NetConfig 的全部三个 PCnet PCI ID。驱动按 CSR 芯片版本配置 FAST 系列的 FIFO、片内 SRAM 和 MII 协商，也可使用 Home 的 10BASE-T PHY。端口支持 WIO 和 DWIO，站点 PROM 无效时可读取 CSR 中的 MAC。DMA 环准备好后才启用 PCI 总线主控。 [原版 PCI 表](../../kolibrios/programs/network/netcfg/drivers.inc) · [AMD PCnet/Home 数据表](https://www.amd.com/content/dam/amd/en/documents/archived-tech-docs/datasheets/22206.pdf) · [Linux 芯片版本和 SRAM 配置](https://github.com/torvalds/linux/blob/v6.12/drivers/net/ethernet/amd/pcnet32.c#L1517) · [测试命令](TESTING.md#pci-网卡和-ata-磁盘)

## 390. 原生窗口卷起与 MidAMP 启动参数

应用可为自己的窗口启用标题栏卷起按钮。卷起时保留标题栏、焦点和画面缓冲，隐藏客户区并让下方窗口接收该区域的指针事件。展开后恢复原有窗口状态。Thread Info 报告已卷起的状态和零客户区高度。MidAMP 支持原版的 `W` 加载后等待、`P` 立即播放和 `H` 卷起播放并在曲目结束后自动退出。 [原版 MidAMP 说明](../../kolibrios/programs/media/midamp/midamp.txt) · [窗口测试](TESTING.md#窗口层级与控制) · [MidAMP 测试](TESTING.md#midamp)

## 391. WebView 地址栏、标签页和停止加载

地址栏接受省略协议的主机名或 IP，也接受带端口的地址，并自动补上 `http://`。中键与关闭按钮都可以关闭任一标签页。关闭后台标签页时，当前页的内容、滚动位置和网络传输得以保留。HTTP 页面或图片正在加载时，刷新按钮、F5 和 Ctrl+R 可停止加载，再操作一次可重新请求页面。 [原版 WebView 地址栏、刷新及标签页操作](https://github.com/KolibriOS/kolibrios/blob/1df7b2fd4c07b92141e0afeb94aec341e4df2004/programs/cmm/browser/WebView.c) · [测试文档](TESTING.md#webview-排版与纯文本)

## 392. Shell 的复制和移动目录目标

`cp` 和 `mv` 接受两个路径。目标为现有目录时沿用源文件或目录的名称，支持带引号的长文件名、UTF-8、尾部斜杠和卷根目录。Shell 在调用原生文件系统之前检查拼接后的路径长度。 [原版 cp](../../kolibrios/programs/system/shell/cmd/cmd_cp.c) · [原版 mv](../../kolibrios/programs/system/shell/cmd/cmd_mv.c) · [测试文档](TESTING.md#qemu-shell-与-terminal)

QEMU 文件操作用例从 FAT32 镜像核对复制后的内容、移动后的目录树，以及多余参数被拒绝时的源文件和目标目录。

## 393. FAT32 文件覆盖与移动

Shell 的 `cp` 和 `mv` 通过 `SYS_MUTATE` 子操作 22 和 23 覆盖已有的可写 FAT32 文件。内核校验数据链，先写完整的新链，再提交目标目录项并释放旧链。覆盖移动在目标提交后摘除源目录项。源摘除失败时会返回错误，已提交的目标仍然可用。原有子操作保留遇到同名目标时拒绝覆盖的契约。QEMU 验证了同卷和跨卷覆盖，近满卷验证空间耗尽后源文件、旧目标和 FAT 簇分配均保持一致。其他文件系统的同名覆盖仍待补齐。 [原生接口](../user/common/file-write.inc) · [测试文档](TESTING.md#qemu-shell-与-terminal)

## 394. NTFS 同卷复制

Shell 的 `cp` 可在同一个可写 NTFS 卷内创建目标文件或覆盖已有文件。驻留数据直接读入暂存的 MFT 记录，非驻留数据分块写入新分配的簇。数据刷盘后才提交目标长度和各文件名索引。目标的硬链接和命名数据流保留，同一文件的别名不能用作它自己的复制目标。 [测试文档](TESTING.md#ntfs)

## 395. 跨卷复制与从 FAT32 移动到 NTFS

跨卷 `cp` 使用内核文件描述符读取源数据，每次读取后恢复目标 NTFS 卷，再写入暂存记录或簇链。FAT32 普通文件可经 `mv` 移到 NTFS，支持新建与同名覆盖。内核在目标提交后才摘除 FAT32 源目录项。 [测试文档](TESTING.md#ntfs)

## 396. 从 NTFS 跨卷移动普通文件

不含命名数据流或重解析点的 NTFS 普通文件可经 `mv` 移到 FAT32 或另一 NTFS 卷。内核先在内存中验证源目录索引、文件记录与簇释放计划，再写目标文件。目标提交成功后才从源卷摘除目录项，支持缓存刷新的 FAT32 设备会在摘除源之前执行刷新。跨卷迁移命名流与向 NTFS 复制目录树仍待补齐。 [测试文档](TESTING.md#ntfs)

## 397. NTFS 同卷重命名

Shell 的 `ren` 和 `mv` 支持 NTFS 普通文件改名、跨目录移动和仅修改大小写，也支持在原父目录内给子目录改名。内核暂存 `$FILE_NAME` 与 I30 叶节点更新，保留原 MFT 记录、未移动的硬链接、数据簇和命名流。通过 DOS 短名改名时移除旧的长短名对，并写入新的 Win32 名称。 [测试文档](TESTING.md#ntfs)

## 398. NTFS 目录跨父目录移动

Shell 的 `mv` 可在同一 NTFS 卷内移动目录树。内核沿目标父目录的 `$FILE_NAME` 逐级核对 MFT 引用、序列号和父目录 I30 键，拒绝将目录移入自身或后代，也拒绝记录不一致的祖先链。移动更新源目录的父引用和两边的目录键，子项的父引用仍指向原目录记录。 [测试文档](TESTING.md#ntfs)

## 399. NTFS 扩展 MFT 记录中的祖先名称

目录移动时可以通过 `$ATTRIBUTE_LIST` 读取祖先的 `$FILE_NAME`，包括放在扩展 MFT 记录中的名称。内核核对扩展记录的序列号、基记录归属和属性实例，并要求长短名称引用同一个父目录。核对失败时，暂存的目录索引修改会被丢弃。 [测试文档](TESTING.md#ntfs)

## 400. NTFS 改名导致目录索引扩容

目标目录索引容纳不下新名称时，`ren` 和 `mv` 可提升驻留 I30 根或分裂已满的外部叶节点。内核用暂存叶节点计算分裂，搬迁后的索引包含新键并保留其他条目。规划失败时旧名称仍可访问。 [测试文档](TESTING.md#ntfs)

## 401. USB 复合接收器的指针接口

xHCI 收集默认备用设置中的 HID 中断输入端点，并优先选择 Boot 鼠标。没有 Boot 鼠标时，按顺序读取各候选的报告描述符，跳过仅含 Consumer Control 等非指针用途的接口。可选请求使控制端点停滞时，驱动复位端点并继续探测。如果选中的指针使用另一个中断端点，驱动在提交首个输入请求前切换端点上下文，保留已配置的键盘端点。QEMU 夹具覆盖控制端点停滞、非指针描述符和后续指针的实际输入。 [测试文档](TESTING.md#xhci-枚举与-usb-键鼠)

## 402. Classic KFM 新建空文件

按 F9 或点击底部的 File 按钮，在当前栏的目录新建空文件。输入名称后按 Enter 创建，按 Esc 取消。通过仅创建模式提交，遇到同名文件时保留其内容并显示提示。 [原版 F9 处理](../../kolibrios/programs/fs/kfm/key.inc) · [测试文档](TESTING.md#classic-kfm)

## 403. NTFS 内部索引键改名与移动

`ren` 与同卷 `mv` 可以移动驻留根和外部分支上的分隔键。内核先暂存前驱或后继替换，目标查找使用暂存的目录树。目标叶节点满时，分裂计划包含已修改的祖先节点，并保留磁盘上仍被旧树使用的槽位，直到新索引发布。QEMU 用例覆盖同目录改名、仅改大小写、跨目录移动、目标冲突和满叶分裂，核对原文件引用、相邻条目以及索引位图。 [测试文档](TESTING.md#ntfs)

## 404. NTFS 同卷覆盖移动

`mv` 在同一 NTFS 卷上覆盖普通文件或空目录时，保留源文件的 MFT 引用、数据流和其他名称。内核先验证目标的目录类型、目录是否为空以及待释放的分配，再暂存目录索引改动。覆盖移除目标的最后一个链接时，待索引和文件记录写入后回收目标记录及物理簇。若目标还有其他硬链接，对应文件和数据流继续可访问。同一个文件的不同硬链接和 DOS 别名可以安全地作为目标。普通 `ren` 仍对已有目标报告冲突。 [测试文档](TESTING.md#ntfs)

## 405. NTFS 扩展 FILE 记录中的目录索引分裂

索引根、分配属性和驻留位图位于同一扩展 FILE 记录时，创建和改名可分裂已满的叶节点，并在新节点落盘后提交正确的扩展记录。分配属性横跨多个记录时，驱动核对各段的 VCN 和所有者，将映射合并到内存供分裂使用。已有空槽足够时可分裂跨游程的叶节点，原有分配记录保持原样。 [测试文档](TESTING.md#ntfs)

## 406. NTFS 跨记录分配映射追加簇

目录分裂需要新槽时，驱动可向属性列表指向的末段映射追加簇，并在首段更新分配长度、数据长度和已初始化长度。新节点先落盘。如果旧位图不足以覆盖新增槽位，先扩展旧位图并用零填充，保留旧根和原占用位。映射和长度落盘后，再提交新根和新的占用位。创建及改名用例覆盖这一流程，故障用例验证首段或根记录写入失败后，重启仍可读取旧名称。 [测试文档](TESTING.md#ntfs)

## 407. NTFS 索引根与驻留位图分开发布

创建和改名分裂索引节点时，根与驻留位图可位于不同 FILE 记录。新节点刷盘后，内核先发布同时占用新旧槽位的位图，再提交映射与新根，最后清除旧槽位。目录查找和枚举从索引根验证槽位可达性，因此即使写盘中途停止，也只会看到已发布索引树中的目录项。跨记录的分配映射追加和位图与映射首段共用记录也纳入用例。 [测试文档](TESTING.md#ntfs)

## 408. NTFS 映射末段写满时新建扩展记录

目录已有驻留属性列表时，如果分配映射的末段 FILE 装不下追加的游程，内核可分配一个新的 MFT 扩展记录。新段的映射从自身的 VCN 开始，首个 LCN 从零计算。创建文件时，新映射记录避开已为子文件暂存的槽位。驱动先写入并刷盘新扩展记录，再提交属性列表和索引元数据。创建和改名都覆盖了该路径，属性列表写入故障后重启仍可读取旧目录。[测试文档](TESTING.md#ntfs)

## 409. NTFS 目录属性列表转为非驻留

索引分裂需要增加映射段，而基 FILE 记录装不下新的驻留属性列表时，驱动将列表写到卷上的新簇。已有非驻留列表也通过写时复制扩容。驱动先分配并刷盘新列表，再提交指向它的 FILE 记录。最终目录索引刷盘后，驱动才归还旧列表占用的簇。每个列表仍由一个映射属性描述，受基 FILE 的空间和 256 KiB 列表上限约束。 [测试文档](TESTING.md#ntfs)

## 410. NTFS 一次分裂追加多个映射段

目录分裂需要的物理游程超过单个 MFT 扩展记录的容量时，驱动按 VCN 顺序将完整游程分配到多个新记录。每段重新以零为基准编码首个 LCN。新记录依次分配并刷盘，随后才一次更新属性列表。第二个扩展记录写入失败时，旧列表和目录树保持可读。分裂仍受内存中 64 KiB 合并映射缓冲区及卷上可用 MFT 槽位约束。 [测试文档](TESTING.md#ntfs)

## 411. Zeroline 屏保

移植原版 Zeroline 的彩线、`ZERO` 黑屏和 `ASSM` 源码打字模式。彩线保留两端反弹、历史线条和原版的颜色递增规则，源码模式读取镜像内原版的 `MACROS.INC`。可以从 Run 启动 `zeroline`，也可以在 `/SETTINGS/SYSTEM.INI` 中将屏保程序设为 `/sys/demos/zeroline`。空闲启动后，按键或移动鼠标可恢复桌面。 [原版源码](../../kolibrios/programs/demos/zeroline/zeroline.asm) · [测试文档](TESTING.md#qemu-空闲屏保)

## 412. GenFiles 批量生成测试文件

从 Run 输入 `genfiles` 或打开 `/sys/develop/genfiles`，填写目标目录和数量后按 Start。原生版本沿用 32 位工具的倒序 36 进制文件名和零字节写入，同名可写文件会被截断。生成分批处理，界面显示进度并接受 Esc 取消。目录不存在、数量超过 32 位无符号整数范围或磁盘写入失败时会显示对应状态。 [原版源码](../../kolibrios/programs/testing/genfiles/GenFiles.asm) · [测试文档](TESTING.md#一次构建批量验证桌面应用)

## 413. Mad Mouse 屏幕边缘跳转

在 Run 输入 `madmouse` 或打开 `/sys/madmouse`，即可在后台启用原版边缘跳转。指针触及边界时落在对边向内一像素处，遇到角落时优先处理左右两边。相对鼠标、绝对指针和键盘模拟鼠标共用这一规则。退出 Mad Mouse 进程后，恢复 MouseCfg 中原有的环绕设置。 [原版源码](../../kolibrios/programs/other/madmouse/madmouse.asm) · [测试文档](TESTING.md#一次构建批量验证桌面应用)

## 414. LOD 按扩展名选择文件并启动程序

从 Run 输入 `lod *txt,log*/sys/tinypad`，即可用扩展名列表筛选文件，再将所选完整路径作为原生命令参数交给 Tinypad。也可从原版路径 `/sys/lod` 启动。筛选按最后一段扩展名匹配，ASCII 大小写等价，目录保留用于导航。Files 按筛选后的条目分页，通过管道返回完整路径，支持含空格的文件名。取消选择时结束 LOD。 [原版源码](../../kolibrios/programs/fs/lod/lod.asm) · [测试文档](TESTING.md#一次构建批量验证桌面应用)

## 415. ColorDialog 原生选色对话框

已移植原版色相条、明暗区域、RGB 滑块、十六进制输入和最近十次选色。ColorDialog 可从 Run 以 `colrdial` 启动，也可通过原版路径 `/sys/colrdial` 打开。ANIMAGE 点击工具栏色块时启动该对话框，并通过原生进程返回值应用选色。每个编辑器实例用共享数据页保留选色历史。 [原版源码](../../kolibrios/programs/system/colrdial/color_dialog.asm) · [测试文档](TESTING.md#一次构建批量验证桌面应用)

## 416. File Speed 文件读写测速

在 Run 输入 `fspeed` 后可用原生文件选择器指定测试文件。保留原版从 512 B 到 64 MiB 的 18 档传输块和每档 16 秒的采样时间，以 KiB/s 分列显示读写速率。默认只读，显式勾选写入测试后会覆盖所选文件中的测试区间。可按 Esc 或 Stop 停止。写入路径会在每次请求时校验介质代次，防止测试继续写入热切换后的卷。 [原版源码](../../kolibrios/programs/testing/fspeed/fspeed.asm) · [测试文档](TESTING.md#一次构建批量验证桌面应用)

## 417. 扩展 FTDI USB 串口型号

COM5 支持常见原厂 ID 的 FT232AM/BM/R、FT2232C/D、FT2232H、FT4232H、FT232H 和 FT-X UART。xHCI 保留设备版本以区分共用产品 ID 的芯片，并从第一接口读取 bulk 端点，支持 64 字节和高速设备的 512 字节数据包。驱动按型号编码波特率和控制通道，高速型号在低于 1200 baud 时使用传统时钟。多通道芯片目前只开放第一路，FT232AM/BM 版本误报的处理见 §427，新增型号待实物验证。 [原版驱动](../../kolibrios/drivers/usb/usbftdi/usbftdi.asm) · [Linux FTDI 驱动](https://kernel.googlesource.com/pub/scm/linux/kernel/git/torvalds/linux.git/+/9621c81fd2eb7db4b647814b7b6e537744831e60/drivers/usb/serial/ftdi_sio.c) · [测试文档](TESTING.md#原生串口)

## 418. Newton fractal 原生演示

从 Run 输入 `newfract` 可打开窗口，保留原版牛顿迭代、分形调色板及关于实轴的对称渲染。输入 `/demos/newfract @ss` 可全屏运行，也可在 `/SETTINGS/SYSTEM.INI` 中把屏保程序设为 `/demos/newfract`。屏保隐藏指针，键盘或鼠标活动恢复桌面。 [原版源码](../../kolibrios/programs/demos/newton_fractal/newfract.asm) · [测试文档](TESTING.md#qemu-空闲屏保)

## 419. QJulia 四元数分形

从 Run 输入 `qjulia` 或原版路径 `/kolibrios/demos/qjulia` 打开 800×600 演示。原生 SSE2 渲染保留四元数距离估计、原版视角、地面、两盏光源的软阴影和环境光遮蔽。渲染和显示阶段均可按 Esc 退出。 [原版源码](../../kolibrios/programs/demos/qjulia/QJULIA.ASM) · [测试文档](TESTING.md#一次构建批量验证桌面应用)

## 420. Life2 黑白生命游戏

从 Run 输入 `life2` 或原版路径 `/kolibrios/demos/life2`，也可在 APP+ 中打开 Life 或在 Files 中打开 `.lif` 文件。支持 Life 1.05 分块文本、LifeBin 2.0 和常用未压缩 BMP 图样。棋盘可连续或单步演化，支持随机扰动、水平和垂直环绕、绘线、擦除及平移。按 M 显示原版图标工具栏，X、Y 和 F 分别编辑棋盘宽度、高度和演化速率。发布镜像收录原版四个示例。

当前使用按字节存储的双缓冲棋盘，宽高各最多 1024 格，初始演化目标为每秒 50 代。窗口最大化沿用原生窗口缩放，使用 W 可按初始客户区重置棋盘。 [原版源码](../../kolibrios/programs/demos/life2/life2.cpp) · [测试文档](TESTING.md#一次构建批量验证桌面应用)

## 421. Life Screen 与 Color Slider

从 Run 输入 `life` 或 `/demos/life` 启动 Life Screen。它保留 512×512 黑底蓝色棋盘、原始两组种子和 ASCL 随机初始场，每 5 个系统时钟节拍自动演化。原生 SSE2 每次计算 16 格，棋盘边缘使用固定死细胞。窗口按钮或 Esc 可关闭。 [原版源码](../../kolibrios/programs/demos/life/life.asm)

从 Run 输入 `cslide` 或原版路径 `/kolibrios/develop/examples/cslide` 启动 Color Slider。三个纵向滑块在 0–255 范围内分别设置红、绿、蓝通道，色块实时预览，并显示组合 RGB 的十进制值。 [原版源码](../../kolibrios/programs/demos/cslide/cslide.asm) · [测试文档](TESTING.md#一次构建批量验证桌面应用)

## 422. Transparent 演示与窗口合成

从 Run 输入 `transp` 或 `/demos/transp` 可打开演示。原生窗口服务 `SYSTEM_WINDOW_COMPOSITE` 支持普通客户区和 RGB 按位 OR 合成。应用提交原版的 `0x4e4e4e` 色罩，窗口管理器用当前背景和下层窗口重新合成客户区，标题栏仍由窗口管理器绘制。最大化、还原和关闭均沿用原生窗口按钮。 [原版源码](../../kolibrios/programs/demos/transp/transp.asm) · [测试文档](TESTING.md#一次构建批量验证桌面应用)

## 423. Latency test 与 3D shaking waved spiral

从 Run 输入 `latency` 可查看原版 CPU 延迟直方图。原生版本使用完整 64 位 TSC，保留 `log10(cycles)` 和 `log2(count)` 坐标，并在窗口中显示样本总数和最大间隔。样本包含测量循环开销，窗口支持 Esc 和标题栏关闭。 [原版源码](../../kolibrios/programs/testing/latency/latency.asm)

从 Run 输入 `3dspiral` 或 `/3d/3dspiral` 可运行 616×420 的波动螺旋。保留 200 层深度、椭圆截面变化、横向摆动和透视投影。绘制前按帧缓存椭圆截面，并将投影点限制在客户区内。 [原版源码](../../kolibrios/programs/demos/3dspiral/3dspiral.asm) · [测试文档](TESTING.md#一次构建批量验证桌面应用)

## 424. USB 数位笔与单点触摸的压力采样

xHCI HID 解码器读取 Digitizer 页的 Tip Pressure 字段，按设备声明的逻辑范围转换为 0–65535，兼容坐标、接触和压力分属不同 Report ID 的设备。松开、离开感应范围或有效性丢失时报告零压力，拔掉设备会清除整个采样。原生 `SYSTEM_DIGITIZER_SAMPLE` 提供最新采样和设备、接触及压力能力标志。仍使用一路 USB 指针和单个触点，实体设备待验证。 [USB HID Usage Tables](https://www.usb.org/sites/default/files/hut1_3_0.pdf#page=173)

## 425. Creative EMU10K1X 模拟立体声播放

原生 PCM 支持 Dell OEM Sound Blaster Live! CT0200（`1102:0006`）的前置模拟双声道。驱动初始化 AC’97 输出，使用位于低 256 MiB 的 DMA 描述符和双周期缓冲，轮询时核对周期与字节游标，检测异常后停机并允许下次提交重新启动。共用原生进程所有权、主音量和 48 kHz PCM 接口。多声道、数字输出及录音仍待移植，实体声卡待验证。 [原版驱动](../../kolibrios/drivers/audio/emu10k1x.asm) · [Linux EMU10K1X 驱动](https://kernel.googlesource.com/pub/scm/linux/kernel/git/torvalds/linux/+/8934827db5403eae57d4537114a9ff88b0a8460f/sound/pci/emu10k1/emu10k1x.c)

## 426. Geode CS5535 与 CS5536 音频

原生 PCM 支持 Geode CS5535（`100b:002e`）和 CS5536（`1022:2093`）的 48 kHz 模拟立体声。驱动按 PCI BAR 使用端口 I/O 或 MMIO，初始化 AD1819A 或标准 AC’97 编解码器，并通过 PRD 跳转条目循环播放。与 EMU10K1X 共用 PCM 队列、游标超时处理和重启逻辑。录音、其他输出和实体设备仍待完成或验证。 [原版驱动](../../kolibrios/drivers/audio/a5536/geode.c) · [AMD CS5536 数据手册](https://www.amd.com/content/dam/amd/en/documents/archived-tech-docs/datasheets/33238G_cs5536_db.pdf#page=93)

## 427. FTDI 高速波特率与早期 FT232BM 探测

COM5 按芯片型号验证波特率。高速型号的常规分频覆盖至 6 Mbaud，8 和 12 Mbaud 使用各自的专用编码。Terminal 支持手输高于 115200 的波特率，打开时由所选串口校验。对于报告 AM 版本且无序列号字符串的设备，驱动读取延迟计时器来识别早期 FT232BM。设备拒绝请求时，驱动恢复 xHCI 控制端点并按 FT232AM 配置。QEMU 夹具覆盖控制请求、分频及端点恢复，真机高速收发待验证。 [FTDI AN_120](https://www.ftdichip.com/Documents/AppNotes/AN_120_Aliasing_VCP_Baud_Rates.pdf#page=11) · [Linux FTDI 驱动](https://kernel.googlesource.com/pub/scm/linux/kernel/git/torvalds/linux.git/+/9621c81fd2eb7db4b647814b7b6e537744831e60/drivers/usb/serial/ftdi_sio.c)

## 428. TCPServ 与 UDPServ 网络示例

从 Run 输入 `tcpserv` 或 `udpserv` 可启动原生示例。两者使用原版默认的 23 号端口和独立的 80×25 文本窗口。TCPServ 接收一个连接，发送原版问候语并显示客户端文本，对端关闭后释放监听端口。UDPServ 将收到的报文显示在窗口中，按 Esc 退出并释放端口。两个程序随普通桌面镜像分发。 [原版 TCPServ](../../kolibrios/programs/network/tcpserv/tcpserv.asm) · [原版 UDPServ](../../kolibrios/programs/network/udpserv/udpserv.asm) · [测试文档](TESTING.md#tcp-服务端)

## 429. WHOIS 域名查询

在 Run 输入 `whois example.com`，也可从 Shell 执行 `run /PROGRAMS/WHOIS.BIN example.com`。客户端通过原生 IPv4 DNS 和 TCP 43 号端口查询 IANA，再按返回的字段查询注册局及注册商。各站点的回复都带来源名称，可在 Terminal 查看，或通过 `-f "/WHO IS.TXT"` 保存到文件。文件保留回复原始字节，全部查询成功后提交。仅给出文件名时，路径从系统卷根目录计算。 [原版 WHOIS](../../kolibrios/programs/network/whois/whois.c) · [RFC 3912](https://www.rfc-editor.org/rfc/rfc3912) · [测试文档](TESTING.md#whois)

## 430. MPU-401 UART 与 MIDI TEST

从 Run 启动 `midiplay` 可通过原版的两个按钮复位设备或播放音符示例。驱动访问传统 MPU-401 的 `0x330/0x331`，处理 UART 状态下首次复位可能无应答的设备，并在确认复位应答后进入 UART 模式。MIDI 通道 16 由当前进程独占，播放结束或进程退出时发送 All Sound Off。端口缺失与超时均返回错误。外接 MIDI 音源与其他端口地址待真机验证或移植。 [原版 MIDI TEST](../../kolibrios/programs/media/midiplay/midiplay.asm) · [Microchip LPC47M112 数据手册](https://ww1.microchip.com/downloads/en/DeviceDoc/00002516A.pdf#page=72) · [测试文档](TESTING.md#mpu-401-与-midi-test)

## 431. MiniZip 创建和追加压缩包

在 Run 输入 `minizip -o /BACKUP.ZIP "/MY DOCS/NOTES.TXT"`。应用支持传统单卷 ZIP32，`-o` 覆盖已有归档，`-a` 保留旧成员并追加，`-0` 直接存储，`-1` 至 `-9` 调节固定 Huffman DEFLATE 的匹配搜索深度，`-p` 使用传统 ZipCrypto。可以读取带空格的路径和空文件。归档及中央目录写入完成后一次提交，发生错误时丢弃暂存内容。追加保留旧成员和归档注释。 [原版 MiniZip](../../kolibrios/programs/fs/minizip/minizip.c) · [PKWARE ZIP 格式](https://pkware.cachefly.net/webdocs/casestudies/APPNOTE.TXT) · [RFC 1951](https://www.rfc-editor.org/rfc/rfc1951) · [测试文档](TESTING.md#minizip)

## 432. Shell 前台进程共享控制台

`run -c PATH [ARGUMENTS]` 在当前 Terminal 里运行命令行应用，例如 `run -c /PROGRAMS/MINIZIP.BIN -a /BACKUP.ZIP /NOTES.TXT`。原生 `PROC_SPAWN_FOREGROUND` 仅允许当前占用控制台的进程启动前台子进程。Terminal 保留输入和输出队列，子进程退出或装载失败后恢复上一级进程的控制台访问，Shell 返回子进程退出状态。关闭 Terminal 会结束仍占用控制台的嵌套进程。 [测试文档](TESTING.md#qemu-shell-与-terminal)

## 433. 可执行文件路径查询与 wrap_open

原生 `PROCESS_EXEC_PATH` 返回当前进程的启动路径，支持先查询所需长度。缓冲区不足时返回错误并保留缓冲区。将镜像内的 `/PROGRAMS/WRAP_OPEN.BIN` 复制到目标同目录，给名称加上 `_OPEN`，例如以 `VIEWER_OPEN.BIN` 启动同目录的 `VIEWER.BIN`。扩展名可省略。包装程序把文件路径作为一个带引号的参数传给目标，支持长参数和已经有外层引号的输入。 [原版 wrap_open](../../kolibrios/programs/fs/wrap_open/wrap_open.asm) · [测试文档](TESTING.md#wrap_open-启动包装程序)

## 434. xHCI HID 协议切换与复合鼠标枚举

HID 的 `SET_PROTOCOL` 返回 STALL 时，xHCI 复位控制端点并恢复传输队列。带有效报告描述符的 Boot 鼠标在 Report 模式请求被拒绝时会尝试 Boot 模式。两种请求都被拒绝时，驱动用已验证的描述符解码复位后的默认 Report 格式。缺少可用解码器的接口只撤销自身未提交传输的中断端点，同槽的可用鼠标或键盘继续枚举。 [USB HID 1.11 §7.2.6](https://www.usb.org/sites/default/files/hid1_11.pdf#page=64) · [测试文档](TESTING.md#xhci-枚举与-usb-键鼠)

## 435. 高速 USB Hub 的每端口事务转换器

xHCI 在高速 Hub 声明支持 Multi‑TT 时请求切换接口。设备确认后设置 Slot Context 的 MTT 位，低速和全速子设备沿用对应的 TT Slot 和 Port。经过全速 Hub 时保留最近一级高速 Hub 的 TT 信息，供冷启动和运行时重新枚举使用。切换请求返回 STALL 时恢复控制端点，继续使用默认的共享 TT。实体高速 Hub 的分割事务时序仍待验证。 [Linux USB Hub 驱动](https://raw.githubusercontent.com/torvalds/linux/master/drivers/usb/core/hub.c) · [Linux xHCI Slot Context](https://raw.githubusercontent.com/torvalds/linux/master/drivers/usb/host/xhci-mem.c) · [测试文档](TESTING.md#usb-20-hub)

## 436. Refresh Screen 整屏刷新

在 Run 输入 `refrscrn` 可重新合成并提交整个桌面。原生 `SYSTEM_REFRESH_SCREEN` 通过正常桌面循环提交帧。GOP 作废上一帧的像素比较缓存，重写整个输出。VirtIO GPU 重新上传当前帧。窗口布局、输出模式和视口设置由原有状态决定。 [原版 Refresh Screen](../../kolibrios/programs/system/refrscrn/refrscrn.asm)

## 437. Tracert IPv4 路由追踪

在 Run 输入 `tracert example.com`，或从 Shell 用 `run -c /PROGRAMS/TRACERT.BIN example.com` 在当前 Terminal 查询。原生 UDP 探针逐跳增加 TTL，核对 ICMP 错误内嵌的源地址、目标地址、IP 标识和 UDP 头。应用显示每跳地址、往返时间、可用的 PTR 名称以及超时和不可达状态。未指定地址时进入交互输入模式，最多探测 30 跳。 [原版 Tracert](../../kolibrios/programs/network/tracert/tracert.asm) · [RFC 792](https://www.rfc-editor.org/rfc/rfc792)

## 438. ScreenRuler 屏幕测距

在 Run 输入 `screenruler` 打开原版的屏幕测距工具。窗口通过原生 `SYSTEM_SCREEN_READ_CLEAN` 读取去除指针叠层的矩形，将指针周围 48×30 个逻辑像素放大四倍，并保留中心四点和屏幕边缘的黑色补位。按 Space 记录起点，移动指针即可查看终点坐标、水平距离、垂直距离和对角线长度。 [原版 ScreenRuler](../../kolibrios/programs/demos/ScreenRuler/ScreenRuler.asm) · [测试文档](TESTING.md#screenruler)

## 439. Keyboard Indicators 锁定键状态

在 Run 输入 `keybi` 查看 Num Lock、Caps Lock 和 Scroll Lock。系统通过原生 `EVENT_KEY_LOCKS` 唤醒订阅线程，由应用读取当前状态，因此失去焦点后窗口仍会更新。PS/2 解码器对同一次按住的锁定键只切换一次。 [原版 Keyboard Indicators](../../kolibrios/programs/system/keybi/keybi.asm) · [测试文档](TESTING.md#keyboard-indicators)

## 440. ListPlay 播放列表

Files 关联 `.lap` 和 `.kpl`，也可在 Run 输入 `listplay /path/to/playlist`，或在窗口内按 F3 选择列表。点击曲目或用方向键选中后按 Enter 开始播放，随后按列表次序换曲并回绕。列表与 AC97snd 共用原生 MP3、WAV、XM 解码和 PCM 队列。列表最多 96 首。 [原版 ListPlay](../../kolibrios/programs/media/listplay/listplay.asm) · [测试文档](TESTING.md#listplay)

旧列表支持 Windows-1251、反斜杠和 DOS 盘符。相对路径从列表所在目录解析，DOS 绝对路径从系统卷根目录解析。M3U/M3U8 和带 BOM 的列表按 UTF-8 读取。允许手动打开旧式 `.asf` 文本列表。

## 441. Startmus 启动旋律

在 Run 输入 `startmus` 可通过 PC 扬声器播放原版的 36 段旋律，包括休止和原有音符时值。应用以后台方式运行，原生扬声器队列一次接收完整旋律。队列容量由 32 增至 64 段。扬声器被另一进程占用时，本次启动返回错误。 [原版 Startmus](../../kolibrios/programs/media/startmus/STARTMUS.ASM) · [测试文档](TESTING.md#cobj-和-startmus)

## 442. cObj 原生库导出表

在 Run 输入 `cobj /lib/unicode.k64` 可在 Terminal 查看原生库的导出名。未命名的条目显示序号。新的 `PROCESS_LIBRARY_EXPORT_NAME` 接口按序号读取已加载模块的导出名，覆盖 K64LIB01、K64LIB02 和 K64LIB03。接口检查目标缓冲区长度，逐项复制名称，程序关闭前释放模块句柄。 [原版 cObj](../../kolibrios/programs/develop/cObj/cObj.asm) · [测试文档](TESTING.md#cobj-和-startmus)

## 443. Ghost Monitor

在 Run 输入 `gmon` 可查看 CPU 负载、内存使用率及 CPU 温度曲线，并在 Info、Tests、Config 和 About 四个标签页之间切换。采样间隔和每条曲线的颜色可在窗口中调整。新增的 `SYSTEM_RUNTIME_CLOCK` 读取 TSC、各核累计应用执行时间和在线 CPU 数，无需遍历进程表。温度来自现有 Intel DTS 和 AMD Tctl。 [原版 Ghost Monitor](../../kolibrios/programs/system/gmon/gmon.asm) · [测试文档](TESTING.md#ghost-monitor)

Tests 页用独立原生线程执行整数、x87、SSE2 和内存读写压力测试，逐批核对结果，界面可继续采样并停止测试。原版 Winbond、ITE 和 Abit uGuru 的板载传感器、风扇和电压监控，以及针对 P5、P6、K6、K7 的原始测试程序仍待移植。

## 444. IT87 板载传感器

内核通过 Super I/O 枚举 ITE IT8705F／SiS950、IT8712F 和 IT8716F，从固件已启用的监控单元读取有符号温度、风扇转速和 ADC 输入电压。驱动使用资源寄存器公布的 I/O 基址，核对芯片签名及监控启动位，兼顾旧式分频计数和 16 位风扇计数。采样保留固件的通道、阈值及风扇控制设置。 [原版 Ghost Monitor](../../kolibrios/programs/system/gmon/hwm_it87.inc) · [Linux IT87 驱动文档](https://docs.kernel.org/hwmon/it87.html)

Ghost Monitor 在探测到板载芯片后新增 Board 标签。禁用通道显示 N/A，电压显示 ADC 引脚毫伏值。主板各路电源的外部分压比例需按板型另行配置。实体芯片、Winbond 和 Abit uGuru 待验证或移植。 [测试文档](TESTING.md#ghost-monitor)

## 445. Winbond 板载传感器

Ghost Monitor 的 Board 页面支持 W83627HF、W83627THF、W83637HF、W83697HF、W83687THF、W83627EHF／EHG、W83627DHG／DHG-P。驱动通过 Super I/O 取得监控基址并核对 Winbond 厂商签名，采样后恢复寄存器页选择。温度保留半度和负值，风扇读数使用固件设置的分频及引脚复用。扩展型号可显示风扇 4、风扇 5 和第 10 路 ADC 输入。 [原版 Ghost Monitor](../../kolibrios/programs/system/gmon/hwm_wb.inc) · [Linux 早期型号文档](https://docs.kernel.org/hwmon/w83627hf.html) · [Linux 扩展型号文档](https://docs.kernel.org/hwmon/w83627ehf.html)

板载传感器系统调用保留 72 字节记录，容量至少 88 字节时返回额外通道。Winbond 与 IT87 均沿用固件设置，电压按芯片计量单位显示毫伏值。板级分压、单独的 W83627THF-A 标识和实体芯片待验证，Abit uGuru 待移植。 [测试文档](TESTING.md#ghost-monitor)

## 446. Abit uGuru 板载传感器

UEFI 加载器校验 SMBIOS 2.x／3.x 入口及 Type 2 主板厂商字段，只向内核传递 Abit 主板标记。驱动仅在该标记存在且 LPC 端口签名吻合时读取 uGuru 第 1／2 代传感器。各阶段轮询有上限，超时后下一次采样重新进行握手。采样只发送温度、电压和风扇读命令。 [SMBIOS 规范](https://www.dmtf.org/sites/default/files/standards/documents/DSP0134_3.8.0.pdf) · [uGuru 驱动文档](https://docs.kernel.org/hwmon/abituguru.html)

Ghost Monitor 的 Board 标签按原版通道表显示 3 路温度、5 路风扇和 11 路电压。传感器接口新增 96 字节记录，72 和 88 字节调用保持原有布局。原版通道映射和实际主板的对应关系待真机验证。第 3 代使用独立协议，仍待移植。 [原版 Ghost Monitor](../../kolibrios/programs/system/gmon/hwm_uguru.inc) · [测试文档](TESTING.md#ghost-monitor)

## 447. Rainbow 命名色样

在 Run 输入 `rainbow` 可按原版次序查看 148 个 CSS 命名色样。窗口居中显示色名，按背景亮度切换黑色或白色文字。方向键和 Page Up／Down 可循环翻页。F5 切换全屏，Esc 从全屏返回同一色样，再按 Esc 关闭窗口。全屏通过原生合成器的扫描行上传接口绘制。 [原版 Rainbow](../../kolibrios/programs/other/rainbow/rainbow.asm) · [测试文档](TESTING.md#rainbow)

## 448. Services 与 Font Converter

在 Run 输入 `services` 可查看当前已绑定的原生驱动，列表每两秒刷新，支持方向键、Page Up／Down 和鼠标滚轮。带路径启动可导出快照，例如 `services /drivers.bin`。导出使用原生 40 字节驱动记录，字段为设备类别、实例数和驱动名。 [原版 Services](../../kolibrios/programs/other/drv_view/SERVICES.ASM) · [原生记录 ABI](../user/common/drivers.inc)

`fontconv` 从程序所在目录读取原版格式的 `char.txt` 与 `char2.txt`，生成 `char.mt` 与 `char2.mt`。分别保留 5×9 定宽点阵和变宽点阵的字节布局，接受 CRLF、LF 与末行无换行的输入。两张字形表均经解析后才开始写出。 [原版 Font Converter](../../kolibrios/programs/other/font_conv/fontconv.asm) · [测试文档](TESTING.md#services-与-font-converter)

## 449. FHT4A 快速 Hartley 变换示例

在 Run 输入 `fht4a` 可运行原版的 16 样点基准。输入采用原版注释定义的衰减余弦函数，64 位例程通过两级基四蝶形完成变换。计时区间只包含变换，变换后核对一个参考系数，再向 Debug Board 输出 TSC 周期数。由 Terminal 启动时，同一结果也显示在当前控制台。 [原版 FHT4A](../../kolibrios/programs/other/fft/FHT4A.asm) · [测试文档](TESTING.md#fht4a)

## 450. FT232 Control Center

在 Run 输入 `ft232cc`，可在 COM5 上配置八个引脚的输入或输出方向。Apply 切换到异步 Bit Bang 模式，点击输出引脚或按 1–8 改变输出电平，输入电平通过控制传输读取。设备沿用串口的进程独占，关闭窗口或进程退出时恢复 UART。已确认的 FT232AM 不启用此模式。 [原版 FT232 Control Center](../../kolibrios/programs/other/ft232cc/ft232cc.asm)

寄存器夹具验证方向掩码、引脚采样、暂停串口接收及退出复位。QEMU 现有 FT232 模型拒绝 Bit Bang 请求，桌面用例验证错误提示、控制端点恢复和重新打开串口。实体引脚电平仍待验证。 [测试文档](TESTING.md#原生串口) · [QEMU FTDI 模型](https://github.com/qemu/qemu/blob/master/hw/usb/dev-serial.c)

## 451. FTDI GPIO 退出时撤销发送

GPIO 所有者退出时，内核先停止仍有传输的 USB OUT 端点，清理 DMA 环并丢弃软件队列中的 GPIO 字节，再恢复 UART 模式。停止端点失败时，端口记为 I/O 故障，不在传输状态不明时切回 UART。普通 UART 的在途发送仍按原来的方式完成。FTDI 夹具覆盖停止成功和失败两条路径，COM5 双向收发、热插拔和 FT232 Control Center 定向用例均通过。 [测试文档](TESTING.md#原生串口)

## 452. System Settings、系统语言和 PC 扬声器

System Panel 的 System Settings 恢复为可用入口，Run 也可直接执行 `setup`。已接通原版八种系统语言标记与 PC 扬声器静音。可分别应用或全部应用，保存时更新 `SYSTEM.INI` 的 `[system]` 段，冷启动自动恢复。语言标记可由原生应用查询，桌面及应用文案的本地化仍需逐项接入。 [原版 Setup](../../kolibrios/programs/system/setup/setup.asm)

静音立即关闭扬声器输出，音符和旋律队列继续按原时钟推进。 [测试文档](TESTING.md#system-settings)

## 453. System Settings 的窗口标题字体

System Settings 增加字号和字体平滑。字号范围为 9–24 像素，字体平滑提供关闭、灰度和子像素三种模式。应用设置后合成器刷新现有窗口标题，字号仍使用固定 8 像素字符宽度，默认沿用 16 像素且关闭平滑。保存使用原版 `[system]` 的 `font height` 与 `font smoothing` 键，冷启动读取两项设置。 [原版 Setup](../../kolibrios/programs/system/setup/setup.asm) · [测试文档](TESTING.md#system-settings)

当前设置作用于原生窗口标题。应用自行绘制的客户区字体及系统菜单仍待接入。

## 454. 跳过 PS/2 探测的 USB 键鼠诊断镜像

使用 `K64_NO_PS2=1` 构建时，桌面内核在 xHCI 枚举前和启动时均跳过 8042 探测，键鼠中断路由保持屏蔽。USB 键盘可直接绑定，USB 鼠标沿用原生 HID 路径。该选项与 `K64_USB_DIAG=1` 可组合生成 Ventoy 镜像，诊断行显示 USB 设备匹配及鼠标收包状态。普通镜像仍探测物理 PS/2 键鼠。 [构建与验证](TESTING.md#xhci-枚举与-usb-键鼠)

QEMU 保留 i8042 并用 USB 键鼠操作 Tinypad，验证键盘输入、拔掉鼠标后的键盘指针控制，以及替换鼠标和新插入 Hub 下游设备的枚举。打包镜像另通过分区及载荷校验，并在同样保留 i8042 的 QEMU 中直接启动到桌面。实体主机仍待验证。

## 455. xHCI 复位和根端口供电诊断

接管主控后记录复位前和复位后的 PORTSC.PP 端口数。主控启动并确认 `HCHalted` 清零后，驱动才写 PORTSC，为支持端口电源控制的主控恢复缺少 PP 的端口。报告过流的端口跳过补电。枚举前使用已校准的 TSC 等待端口稳定，并检查 PP、连接和过流状态。桌面诊断行的 `P` 与串口的 `K64-USB-RESET-POWER` 保留复位前后的两次采样。 [Intel xHCI PORTSC 规范](https://www.intel.com/content/dam/www/public/us/en/documents/technical-specifications/extensible-host-controler-interface-usb-xhci.pdf#page=405) · [真机反馈](TESTING.md#xhci-枚举与-usb-键鼠)

QEMU 夹具在复位后清除八个端口的 PP 位，模拟主控停止时忽略补电，验证主控启动后八个端口全部恢复，再用 USB 键鼠操作 Tinypad 并测试鼠标热插拔。NEC 真机的端口供电和枚举结果仍待确认。

## 456. System Settings 的低层访问开关

System Settings 读取和保存原版 `[low-level]` 的 `PCI` 和 `LBA`。关闭 PCI 后，原生用户态枚举与配置空间读取返回权限错误，PCI Device Enumerator 显示关闭原因。原生 `SYSTEM_PCI_READ` 支持 PCI 基础配置空间的字节、字和双字读取，并检查设备地址、偏移及对齐。该设置只作用于用户态接口，内核驱动继续访问硬件。LBA 作为可保存的旧设置保留，原版内核已经移除了相应的读扇区接口。 [原版系统调用说明](../../kolibrios/kernel/trunk/docs/sysfuncs.txt) · [测试入口](TESTING.md#system-settings)

## 457. PCI 基础配置空间写入

原生 `SYSTEM_PCI_WRITE` 按字节、字或双字写入 PCI 基础配置空间。读写共用 PCI 访问开关、设备地址与对齐检查，硬件访问由总线驱动按指定宽度发出。返回成功表示已发出写入，寄存器是否接收数据由设备决定。 [原生 ABI](../user/common/pci.inc) · [原版系统调用说明](../../kolibrios/kernel/trunk/docs/sysfuncs.txt)

## 458. PCIe 扩展配置空间

原生 PCI 配置接口将偏移 `0x100–0xFFF` 的访问交给 ECAM。总线驱动通过校验过的 ACPI MCFG 表定位段 0 上当前总线的窗口，按 BDF 映射一个设备功能的 4 KiB 页。基础 256 字节继续走 CF8/CFC。超出覆盖总线范围或缺少有效 MCFG 时返回不支持，原有 PCI 访问开关同样控制扩展访问。 [MCFG 地址规则](https://kernel.org/doc/html/v6.5/PCI/acpi-info.html) · [原生 ABI](../user/common/pci.inc)

## 459. RunOD 文件选择与启动

在 Run 输入 `runod` 可打开 Run with OpenDialog。Browse 或 Insert 启动原生 Files，选择的完整路径通过进程管道返回。路径有空格时自动加引号，取消选择保留当前命令。可在路径后继续输入参数，用 Run 按钮或 Enter 启动。成功或失败后窗口保持打开并显示结果。两个启动器共用命令行编辑与原生程序装载，显式路径保留原有大小写。 [原版 RunOD](../../kolibrios/programs/system/RunOD/RunOD.asm) · [测试入口](TESTING.md#runod)

## 460. CPU Speed 与启动时 TSC 校准

在 Run 输入 `cpuspeed` 可查看启动时测得的 TSC 频率，沿用原版的 MHz 显示。内核在既有 PIT 校准窗口内同时采样 LAPIC 与 TSC，分别保存三次测量的中值。关闭 PIT 门电路时保留先前读取的完整 LAPIC 计数。原生 `SYSTEM_TSC_FREQUENCY` 返回以 Hz 表示的测量值，应用显示的是 TSC 频率，实时核心频率与睿频另行测量。 [原版 CPU Speed](../../kolibrios/programs/develop/examples/cpuspeed/cpuspeed.asm) · [测试入口](TESTING.md#cpu-speed)

## 461. SPEDump 二进制检查器

运行 `spedump <文件路径>` 可在原生 Terminal 查看未压缩的 Stripped PE 文件。报告包括文件头、节表、导入描述符、按名字或序号导入的符号，以及导出表和符号名称。解析前检查文件和节范围，按 RVA 定位有实际文件数据的区域，并检查符号表和字符串边界。应用按只读方式打开文件，最大支持 64 MiB。 [原版 SPEDump](../../kolibrios/programs/develop/SPEDump/SPEDump.pas) · [原版格式定义](../../kolibrios/programs/system/os/pe.inc) · [测试入口](TESTING.md#spedump)

## 462. LAPIC 自检的待处理中断

LAPIC 定时器向量进入 IRR 后，屏蔽 LVT 仍需要处理已经排队的请求。原生内核在定时器屏蔽观察和 EOI 自检开始前读取 IRR，如果上一阶段已有定时器请求，先让常规处理程序接收并应答，再采集本阶段的基线。各阶段仍使用原有的有界等待，屏蔽期间新增请求仍会导致自检失败。 [Intel APIC 手册](https://cdrdv2-public.intel.com/835754/253668-sdm-vol-3a.pdf) · [测试入口](TESTING.md#lapic-定时器屏蔽与待处理中断)

QEMU 在屏蔽前等真实的虚拟定时器到期，并确认 IRR 置位。去掉屏蔽观察前的处理可稳定复现原来的失败码 `0x10`。启用处理后，xAPIC 与 x2APIC 均通过待处理中断夹具和桌面启动，原生内核普通启动及 IRQ 布局检查亦通过。

## 463. xHCI SuperSpeed 根端口和 Bulk 突发

启动和热插拔共用根端口枚举。已训练完成的 SuperSpeed 链路直接枚举，已连接但链路未就绪的端口发起 Warm Reset 并等待 WRC。USB 2.0 端口继续执行总线复位和恢复等待。枚举前复查端口供电、连接和过流状态。 [原版 xHCI SuperSpeed](../../kolibrios/drivers/usb/xhci/xhci_ss.inc)

SuperSpeed Bulk 端点从紧随端点描述符的 Companion Descriptor 读取 `bMaxBurst`，写入 Endpoint Context，供 BOT、USB 串口及 USB 网卡共用。QEMU 验证了 SuperSpeed 磁盘冷启动、热插拔 Warm Reset、两只 Bulk 端点的突发长度和实际读取。BOT 只读、写入持久化、错误恢复、FT232 串口及 CDC-ECM 网卡的定向用例也通过。SuperSpeed 用例已纳入存储 CI。USB 3.x Hub 仍待实现。 [测试入口](TESTING.md#usb-bot-磁盘)

## 464. FlatWav 三维波面

通过 `/3D/FLATWAV` 或 Run 输入 `flatwav` 可启动原生程序。沿用原版的正弦波面、双轴旋转、斜投影和 54 个三角形的深度绘制次序。Color 在深度色和红白旗色之间切换，Speed 在逐帧等待和连续绘制之间切换。窗口使用原生标题栏和输入事件，并支持 Esc 关闭。QEMU 用例覆盖原版路径、旋转、两种配色和速度切换，已接入桌面 CI。 [原版 FlatWav](../../kolibrios/programs/demos/flatwav/FLATWAV.ASM) · [测试入口](TESTING.md#flatwav-三维波面)

## 465. EXT 文件时间写入

原生文件信息调用支持设置 EXT inode 的访问日期和修改时间，沿用原版的可编辑时间字段。内核校验 UTC 日期和时间，按 inode 布局写入秒数与 EXT4 扩展纪元位。128 字节 inode 的有符号 32 位范围之外返回溢出错误。带元数据校验的 inode 更新校验和，日志保护卷和不可变 inode 拒绝修改。QEMU 检查了经符号链接写入后从同一 inode 读回、2038 年边界、无效闰日和镜像逐字节一致性。EXT 存储套件和复用日期解析的 NTFS 元数据用例均通过。 [原版 EXT 驱动](../../kolibrios/kernel/trunk/fs/ext.inc) · [EXT4 inode 布局](https://www.kernel.org/doc/html/latest/filesystems/ext4/inodes.html#inode-timestamps) · [测试入口](TESTING.md#ext-数据卷)

## 466. EXT 与 exFAT 卷容量查询

原生容量接口从已校验的 EXT 超级块读取总块数和空闲块数，对已提交的分配和回收即时反映。exFAT 沿 FAT 链以每次最多 64 个扇区的预算读取分配位图，保留各卷的扫描位置，跳过末尾填充位。删除后重扫，遇到循环链或越界簇时返回错误。NTFS 的分配位图查询共用位计数逻辑。 [EXT 超级块](https://www.kernel.org/doc/html/latest/filesystems/ext4/super.html) · [exFAT 分配位图](https://learn.microsoft.com/en-us/windows/win32/fileio/exfat-specification#715-allocation-bitmap) · [测试入口](TESTING.md#exfat)

System Monitor 的磁盘面板显示外部卷和临时盘的容量。QEMU 存储用例覆盖 EXT 的分配与回收、exFAT 的分批扫描与删除，以及 NTFS 的位图统计。exFAT 用例已接入存储 CI。

## 467. 原生卷标与 Files 显示

Files 在卷号一行显示当前路径所在卷的卷标。原生 `SYSTEM_VOLUME_LABEL` 支持 FAT32 的引导记录卷标、EXT 与 XFS 超级块卷标、exFAT 根目录卷标、NTFS 的 `$VOLUME_NAME`，以及光盘当前会话的 ISO 9660／Joliet 卷标。FAT32 按原版的 CP866 转换，UTF-16 卷标转为 UTF-8。EXT 与 XFS 保留磁盘上存储的字节。查询结果按挂载缓存，卷几何重新发布时失效。 [原生接口](../user/common/disk.inc) · [测试入口](TESTING.md#文件系统卷标)

卷标用例已纳入存储 CI，另跑了 exFAT 文件读写和 ATAPI 多会话回归。

## 468. DeskCfg 停靠条配置

在 Run 输入 `deskcfg` 可打开原版 Desktop configuration 的 Docky 功能。可切换四个停靠边和满边模式，以及停止、启动或重启停靠条。停靠条停止时可以调整设置，重启系统后仍保持停止并记住所选位置。首次启动且没有保存位置时沿用原版的左边回退位置。

原生 Docky 接口在内核内只修改对应的配置字段，保留快捷方式及参数，并在配置保存成功后应用。停用的位置记在既有 `DOCKY64.CFG` 的标志位中，旧记录仍可读取。 [原版 DeskCfg](../../kolibrios/programs/system/deskcfg/deskcfg.asm) · [测试入口](TESTING.md#deskcfg)

## 469. xHCI 固件交接前的端口供电诊断

xHCI 在请求固件交接前新增一次 PORTSC.PP 采样。桌面诊断行用 `F` 显示读数，串口日志使用 `fw`。结合主控复位前后的 `P` 和最近一次采样的 `PP`，可定位主控报告的端口供电状态在哪一阶段变化。鼠标灯熄灭的真机原因仍待确认。 [真机反馈](TESTING.md#xhci-枚举与-usb-键鼠)

## 470. Fire 与 Fire2

Fire 保留原版 480×200 画面、两种火焰传播方式和三套配色。三个按钮分别切换传播方式、刷新速度和配色。Fire2 保留原版 320×200 五芒星、逐点扩散和衰减，按经过的时钟节拍计算 FPS。两项演示通过原生窗口提交图像，可从 Run 输入 `/DEMOS/FIRE` 和 `/DEMOS/FIRE2` 打开。 [Fire 原版](../../kolibrios/programs/demos/fire/fire.asm) · [Fire2 原版](../../kolibrios/programs/demos/fire2/fire2.asm) · [测试入口](TESTING.md#fire-与-fire2)

QEMU 定向用例验证了两项动画、Fire 的按钮和调色板、Fire2 的 FPS 更新与窗口关闭。用例已接入桌面 CI。

## 471. 原生保存对话框与 Heed

Files 的保存模式通过原生进程管道返回目标路径。用户可在当前目录输入新文件名，或选择已有文件并确认覆盖。Heed 的 Save As 保留路径输入，也可按 F3 调用保存对话框。取消浏览后可继续编辑原先输入的路径，保存仍由 Heed 执行。 [测试入口](TESTING.md#runod)

## 472. Flag 透视波动演示

从 Run 打开 `/KOLIBRIOS/DEMOS/FLAG`。演示使用原版标志字样、透视和逐列波动，显示 FPS。按 P 暂停或恢复，按 Esc 退出。 [原版源码](../../kolibrios/programs/demos/flag/flag.asm) · [测试入口](TESTING.md#flag)

## 473. Files 和文件对话框的目录键盘导航

Files 和打开、保存、选目录对话框支持原版的 Home、End、Page Up、Page Down、上下方向键跨页和 Ctrl+R。刷新保留当前行，目录缩短时把选择限制在仍存在的页面和行。End 在一个目录句柄上向前读取，用一条预读目录项区分下一页和文件末尾。扩展名过滤沿用同一个分页缓冲区。 [原版 OpenDialog 键位](../../kolibrios/programs/fs/opendial/od_keys_eng.txt) · [测试入口](TESTING.md#files-目录键盘导航)

## 474. KMatrix 字符雨

`/KOLIBRIOS/DEMOS/KMATRIX` 保留原版字符段、空段、尾部渐变、全屏配色和速度控制。`@ss` 模式在键盘或鼠标活动时退出，`--shell` 目前使用独立的 80×25 原生窗口。C 源码通过现有 Clang 转换工具生成 fasm2 汇编，默认构建使用仓库中的生成文件。 [原版源码](../../kolibrios/programs/demos/kmatrix/main.c) · [测试入口](TESTING.md#kmatrix)

## 475. XFS 文件属性时间戳

XFS 文件属性提供访问日期、修改时间和创建时间。v5 inode 使用创建字段，可按 inode 标志读取 Bigtime。v4 沿用原版以 inode 状态变更时间填充创建字段的行为。时间以 UTC 转为现有原生元数据格式，创建时间保留百分秒，超出格式范围或无效的时间字段返回零。EXT、NTFS 和 XFS 共用 Unix 时间的打包逻辑。 [原版 XFS](../../kolibrios/kernel/trunk/fs/xfs.asm) · [XFS inode 格式](https://github.com/torvalds/linux/blob/v6.12/fs/xfs/libxfs/xfs_format.h) · [测试入口](TESTING.md#xfs)

## 476. Circle 异形窗口示例

在 Run 打开 `/KOLIBRIOS/DEVELOP/EXAMPLES/CIRCLE`。原版 32×32 掩码以 4×4 像素格呈现 128×128 轮廓，客户区保留配色和蓝色关闭按钮。轮廓上方使用原生标题栏。 [原版源码](../../kolibrios/programs/develop/examples/circle/circle.asm) · [测试入口](TESTING.md#circle)

## 477. FTDI 串口调制解调器信号

原生 COM5 UART 的拥有者可以查询 CTS、DSR、RI 和 DCD，并分别设置 DTR、RTS。查询返回设备提供的线路状态字节，兼容只返回调制解调器信号的短回复。设置请求包含变更掩码，未选中的输出保持原电平。GPIO 模式仍使用独立的引脚接口。 [原版 FTDI](../../kolibrios/drivers/usb/usbftdi/ftdi.inc) · [FTDI 控制请求](https://github.com/torvalds/linux/blob/v6.12/drivers/usb/serial/ftdi_sio.h) · [原生 ABI](../user/common/serial.inc)

## 478. Winbond W83627THF-A 识别

驱动验证 THF 系列 Super I/O 和 Winbond 厂商标识后，读取监控逻辑的芯片标识。原版 Ghost Monitor 使用的 `0x1A/0x1B` 签名在原生接口中表示为 `0x821A`，Ghost Monitor 据此显示 W83627THF-A。监控读数沿用 THF 通道，探测结束恢复逻辑设备和寄存器组选择。普通 THF 和 THF-A 的寄存器夹具已通过，实体芯片待验证。 [原版识别](../../kolibrios/programs/system/gmon/hwm_wb.inc) · [Winbond 数据手册](https://datasheet.octopart.com/W83627THF-Winbond-datasheet-181529822.pdf#page=53)

## 479. FTDI 流控与 Terminal

COM5 UART 支持 None、RTS/CTS、DTR/DSR 和 XON/XOFF。每次打开端口恢复 None，应用可在拥有端口期间切换协议。XON/XOFF 使用 `0x11` 和 `0x13`。Terminal 在 COM5 设置中提供这些选项，打开端口时应用所选模式。 [原版 FTDI](../../kolibrios/drivers/usb/usbftdi/ftdi.inc) · [FTDI 请求格式](https://github.com/torvalds/linux/blob/v6.12/drivers/usb/serial/ftdi_sio.h#L241-L271) · [测试入口](TESTING.md#原生串口)

## 480. xHCI 设备地址切换与枚举重试

设备分配地址后等待 10 ms 再读取描述符。直连 USB 2.0 设备分配地址或识别失败时，驱动确认旧槽已禁用，等待 100 ms，复查连接、供电和过流状态，再复位端口重试一次。桌面诊断行 `R` 和串口 `retry` 保留最近一次重试记录。真机鼠标灯熄灭的原因尚未确认。 [Linux 地址切换等待](https://github.com/torvalds/linux/blob/v6.12/drivers/usb/core/hub.c#L4743-L4746) · [诊断与测试](TESTING.md#xhci-枚举与-usb-键鼠)

## 481. USB 2.0 集线器下游枚举恢复

启动和热插拔共用下游端口绑定逻辑。设备分配地址或识别失败时，驱动恢复父集线器的控制传输位置，等待 100 ms 后重试一次。复位前和复位恢复后都读取端口状态，遇到过流时跳过该端口，状态恢复后由轮询重新发现设备。诊断行 `R` 增加五位路由，便于定位多级集线器上的键鼠。 [集线器用例](TESTING.md#xhci-枚举与-usb-键鼠)

## 482. 多台 USB 指针设备并用

xHCI 可同时接入最多四台独立 USB 指针设备。各自保存中断传输环、报告格式、按键及数字笔状态。桌面合并各设备按键，拔出时只释放该设备持有的按键，最后一个指针断开后才启用键盘代鼠标功能。每台设备仍只选择一个指针接口，USB 引导键盘保留一个位置。 [原版鼠标状态](../../kolibrios/drivers/usb/usbhid/mouse.inc) · [多指针用例](TESTING.md#xhci-枚举与-usb-键鼠)

## 483. 多把 USB 键盘与指示灯同步

xHCI 支持四把 USB Boot 键盘，每把独立保存上次报告、按键重复计时和指示灯控制传输。系统合并修饰键状态，多个键盘按住相同用法时，只在首次按下和最后释放时产生按键变化。拔出键盘会释放其持有的按键。新接入的键盘按当前锁定状态更新指示灯。每台设备仍只选择一个引导键盘接口，PS/2 键盘优先策略保持不变。 [原版键盘驱动](../../kolibrios/drivers/usb/usbhid/keyboard.inc) · [多键盘用例](TESTING.md#xhci-枚举与-usb-键鼠)

## 484. PS/2 和 USB 键盘共存

普通镜像不再因 8042 键盘探测成功而跳过 USB Boot 键盘。USB 直接传入完整 Set 1 事件，PS/2 单独处理 E0 和 E1 字节序列。输入层按扫描码记录来源，合并重复按下和最后一次释放，左右 Ctrl 和 Alt 共同决定应用看到的修饰键状态。USB-only 镜像仍跳过 8042。 [键盘共存测试](TESTING.md#xhci-枚举与-usb-键鼠)

## 485. USB HID 多媒体键与 Fplay

原生驱动映射原版 Consumer Control 的 18 个用法，涵盖音量、播放、程序启动和浏览器按键。支持变量位和数组选择值，按报告编号保存按下状态，断开时释放该设备占用的按键。每台设备可额外选择一个独立多媒体接口，也可处理指针报告中的多媒体集合。系统保留四个独立多媒体端点位置。桌面在应用未注册相应快捷键时处理音量和静音，Fplay 接收播放/暂停与停止键。其余键通过扩展 Set 1 事件交给快捷键或应用处理。 [原版映射](../../kolibrios/drivers/usb/usbhid/multimedia.inc) · [测试入口](TESTING.md#xhci-枚举与-usb-键鼠)

## 486. xHCI 根端口状态与应用多媒体键

诊断镜像增加 `ROOT32` 行，对照前 32 个根端口在固件交接前、主控复位前后和最近一次采样的供电位，另保留连接和过流掩码。QEMU 鼠标热插拔用例核对根端口 6 对应位的变化，固件快照保持不变。真机灯光熄灭的原因仍待确认。 [读数示例](TESTING.md#xhci-枚举与-usb-键鼠)

AC97snd、独立播放列表、ListPlay 和 MidAMP 接收播放/暂停、停止、上一首与下一首。MIDI TEST 用播放键启动或复位演示，停止键复位。WebView 接收浏览器后退、前进、主页、查找、刷新和停止加载键。

## 487. xHCI 桌面接管与根端口恢复

启动扫描经过一个端口后，后续控制传输可能在热插拔启用前消费该端口的连接事件。驱动记录已扫描的连接，在桌面接手时和此后每秒核对实际端口状态。各端口独立等待 100 ms，替换设备继续等待旧设备槽释放。连接保持稳定的设备即使描述符读取失败也不会被周期性重置。 [原版启动端口扫描](../../kolibrios/drivers/usb/xhci/xhci.asm)

主控允许软件控制端口供电时，每个断电根端口在桌面阶段最多补电一次。观察到过流或过流变化的端口禁止自动补电。诊断镜像在 `ROOT32` 行的 `W` 保留写入掩码。QEMU 已验证漏掉连接事件与清除鼠标供电位后的恢复，NEC 真机仍待验证。 [测试方法](TESTING.md#xhci-枚举与-usb-键鼠)

## 488. USB HID 报告模式键盘

非 Boot 键盘和小键盘按报告描述符解析数组和位图，Boot 键盘拒绝切换协议时可回退到默认报告模式。按报告编号保存按键状态，支持键盘、指针和媒体集合共用输入端点。统一使用按键位图合并不同设备的修饰键、重复输入和断开释放。普通 Boot 键盘继续使用固定报告。 [原版键盘输入与指示灯](../../kolibrios/drivers/usb/usbhid/keyboard.inc)

独立键盘端点按描述符生成 Num Lock、Caps Lock 和 Scroll Lock 输出。当前每个输入报告最多记录 12 段连续键位，普通键映射到原版用法 0x66 为止。指示灯选首个可用 LED 输出报告，数据区最多 120 位，不写混有厂商自定义数据的报告。QEMU 已验证非 Boot 接入、协议停滞恢复和锁定灯传输。多键位图及编号输出已通过宿主模型，实体键盘待测。 [测试方法](TESTING.md#xhci-枚举与-usb-键鼠)

## 489. 同一 USB 接收器的多个 HID 接口

原版按接口查找中断输入端点。64 位 xHCI 在每个接口的默认备用设置中选择首个可用的中断输入端点。同一设备可占用多个同类位置，全系统仍有键盘、指针、媒体各四个位置。每个接口独立保存传输环和报告布局，配置变化只更新受影响的端点。接口被拔除后，传输环保留到设备槽释放完成。 [原版 HID 接口枚举](../../kolibrios/drivers/usb/usbhid/usbhid.asm)

同一设备上的键盘接口共用控制端点 0。驱动依次提交指示灯请求，同步生产者位置和周期位，按当前请求所属接口处理完成事件。QEMU 夹具在同一设备槽上验证两个 Boot 接口和一个报告接口的指示灯、组合键与拔出释放。 [用例与模拟范围](TESTING.md#xhci-枚举与-usb-键鼠)

## 490. xHCI 输入端点错误恢复

原版 HID 输入收到传输错误后停止查询该设备。64 位版为停滞和 USB 事务错误增加一次恢复机会。驱动释放故障端点持有的按键和按钮，保留报告布局，在桌面轮询中恢复端点并重新提交中断传输。连续失败时停用该端点，其他端点继续接收输入。各槽共享控制环位置和指示灯请求期限，控制请求停滞后恢复 EP0 供其余接口使用。 [原版 got_input](../../kolibrios/drivers/usb/usbhid/usbhid.asm) · [验证范围与串口读数](TESTING.md#xhci-枚举与-usb-键鼠)

QEMU 用例覆盖指示灯请求停滞、模拟输入错误、重试上限和拔插。鼠标接受清除停滞请求的响应由夹具模拟。此路径要求设备已经完成枚举，NEC 真机鼠标熄灯的原因尚未确认。

## 491. 真机 USB 鼠标熄灯诊断

诊断镜像新增 `LINK32`，记录主控复位前后的连接位、当前已连接端口的启用位和 U3 挂起位，沿用 `ROOT32` 的端口编号。采样复用已有 PORTSC 读取，不改变端口供电或复位操作。QEMU 桌面截图测试覆盖启动、拔出和插回，真机熄灯原因待确认。

## 492. Checkbox、Optionbox 和 Luhna

移植 `programs/develop/examples/checkbox` 和 `radiobutton`。在 Run 中输入 `/kolibrios/develop/examples/checkbox` 或 `/kolibrios/develop/examples/optionbox`。两者使用原版 11×11 方框、5×5 选中标记、6×9 标签和包含文字的点击区域。Checkbox 三项独立，Optionbox 两组各自互斥。使用固定浅色配色，窄标题栏会截断日期。

`/programs/luhna.bin 18` 调用原生通知接口显示 `VALID`。沿用 32 位工具从左侧第一位开始隔位加权的规则，奇数位输入可能与从右侧计算的标准 Luhn 结果不同。空参数直接退出，非数字输入返回 `NOT VALID`，避免越界查表。三个程序均为原生 K64APP01，已加入桌面盘和 QEMU 测试。

## 493. 系统颜色表与跨窗口重绘

对照原版 48.2、48.3 和默认 Shkvorka 皮肤，64 位 `SYS_SYSTEM` 增加 `SYSTEM_GET_COLORS`（120）与 `SYSTEM_SET_COLORS`（121）。RSI 指向缓冲区，RDX 指定表头起始的 0～192 字节，成功时 RAX 为传输字节数。前 40 字节为十个 0x00RRGGBB 色值，偏移见 `user/common/screen.inc`。短写保留尾部，跨页写入先复制到内核临时缓冲区。

调用 `SYSTEM_REFRESH_SCREEN` 后，订阅 `EVENT_REDRAW`（2048）的线程各自收到重绘事件。连续刷新可以合并，未聚焦窗口也能响应。Checkbox 和 Optionbox 已改用工作区、文字、图形三种系统颜色，刷新后保留选择。颜色表仅在本次启动内生效，完整 SKN 皮肤装载和全桌面换肤仍待实现。

## 494. 原版 SKN 标题栏与运行时换肤

桌面启动时安装内嵌的 Shkvorka。前后台窗口分别使用原版左侧、平铺底纹和按钮位图，标题字色使用颜色表的 `SC_GRAB_TEXT`。抗锯齿根据字形下方的实际像素混色。原版两键皮肤增加最大化及还原图标，保留原生窗口的三个 24 像素点击区与可选卷起键。

![QEMU 中前台 Files 与后台 CHIP-8 的标题栏](window-skin.png)

在 Run 输入 `/programs/skin.bin /kolibrios/res/skins/areasq.skn` 切换 AreaSq，输入 `/programs/skin.bin` 恢复 `/sys/default.skn`。Files 关联了 `.skn`。系统调用 `SYSTEM_SET_SKIN`（122）接收 RSI 指向的文件内容和 RDX 字节数，校验完成后替换颜色表、更新标题栏并通知应用重绘。运行时选择重启后复位。

目前支持不超过 64 KiB 的未压缩 SKIN v1，要求两枚右锚定按钮、六张与声明高度一致的 BGR 位图和 40～192 字节颜色表。原图高度映射到 24 像素，不改变客户区坐标。暂未实现压缩格式、自定义边框与标题边距、左侧按钮或完整 SkinCfg 配置界面。使用同级原版仓库运行 `python3 tools/gen-window-skins.py` 可重建随仓库分发的两个 SKN 资源。

## 495. Skin Config 与开机恢复

系统面板的 Skin Config 图标已接入原生 `/sys/skincfg`。支持选择 Shkvorka、AreaSq，或通过命令行参数打开其他未压缩 SKN。预览区平铺活动标题栏底纹，颜色表的十行均可选择后键入六位 RGB 十六进制值。Enter 应用到当前会话，F2 应用并写入 `/SETTINGS/SYSTEM.INI` 的 `[style]` 下的 `skin`，F3 将基础颜色表导出到 `/SETTINGS/COLORS.DTP`。

保存修改后的配色时，程序把完整皮肤另存为 `/SETTINGS/CUSTOM.SKN`，不改动原版资源。后续自定义保存会覆盖此文件。桌面在启动用户程序前读取配置，加载失败时保留内嵌 Shkvorka。使用可写、持久化的 FAT32 系统盘时可以跨冷启动恢复。Ventoy 默认 RAM 盘只保留到关机，F2 保存后会提示这一限制。

目前启动恢复只覆盖 ESkin 的皮肤路径，未移植其背景程序与渐变按钮设置。Skin Config 仍缺原版的文件和颜色对话框，DTP 导出路径固定。

## 496. Skin Config 文件和颜色对话框

Skin Config 通过 Files 的长路径管道打开 SKN（F4）、导入 DTP（F5）和另存 DTP（F6）。打开时按扩展名筛选并保留子目录，另存使用 Files 的覆盖确认。DTP 必须恰好为 40 字节，短文件、超长文件和读取失败均保留原颜色表。F3 仍可快速导出到 `/SETTINGS/COLORS.DTP`。

点击色块或按 F7 打开原生 ColorDialog。子进程通过共享页读取选中颜色并维护最近使用记录，确认时通过退出状态返回颜色值。取消时保留原色。等待对话框期间使用管道和子进程退出事件，主窗口关闭时也结束选择器。

启动参数和文件选择支持最长 4095 字节的路径。保存启动配置时，超出 INI 写入器单值长度或非绝对路径的皮肤会另存到 `/SETTINGS/CUSTOM.SKN`。仍未覆盖 KPCK 压缩皮肤和全局按钮样式。

## 497. KPCK 压缩皮肤

Skin Config 和 `/programs/skin.bin` 复用 KPack 的原生 LZMA 解码器，支持方法 1、65、129。输入和解压后的容量上限各为 64 KiB，用户进程在提交给内核之前还原数据。F2 将压缩皮肤保存为 `/SETTINGS/CUSTOM.SKN` 的未压缩副本，保留原文件。启动时内核仍只读取未压缩 SKN，手工把 SYSTEM.INI 指向压缩文件不能直接恢复。

## 498. 系统按钮样式与跨窗口重绘

按原版内核 `gui/button.inc` 的通道步长、亮边和暗边绘制平面与 3D 按钮。原生程序通过 `SYS_SYSTEM` 的 123、124 号操作读取或设置样式，设置时取 RSI 的最低位并触发 `EVENT_REDRAW`。Skin Config 的 3D 和 Flat 立即写入 `SYSTEM.INI` 的 `[style] buttons_gradient`，独立于 F2 保存皮肤。随镜像提供的配置默认启用渐变，RAM 盘上的修改仅在本次启动有效。

`user/common/button.inc` 提供共享绘制逻辑。当前接入 Skin Config、Setup、DeskCfg、Calendar、TmpDisk、CD Tray 和 FT232 Control Center，其他自行绘制控件的程序仍需逐个核对。

## 499. 原生 ESkin 和启动背景

参照 32 位 `programs/system/eskin`，随镜像提供的 `AUTORUN.DAT` 启动 `/SYS/ESKIN`。程序读 `/SETTINGS/SYSTEM.INI` 的 `[style]`，应用按钮样式，把 `bg_param` 传给 `bg_program`，再用用户态解码器加载 `skin`。内核仍可提前应用未压缩 SKN。通过 ESkin，启动配置也可以直接指向 KPCK 皮肤。对于 KIV 图像和皮肤，首次打开失败后每秒重试一次，最多重试五次。背景图片缺失时仍继续处理皮肤。自定义启动列表需要保留 ESkin 条目才能执行这些用户态操作。

KIV 和 zSea 设置壁纸时更新上述两个背景字段。原版路径 `/sys/media/kiv` 和参数 `\T__/路径`、`\S__/路径` 分别用于平铺和拉伸。双下划线形式只恢复显示，避免每次启动写盘。原生缓存 `/K64BG.BIN` 保留，Palitra 交互设置背景、图片经过裁剪或翻转、源路径无法写入 127 字节配置值时只用缓存恢复。当前 KIV 平铺仍限制为 256×256，默认桌面继续采用内核自带的原版背景和宽屏适配。

## 500. 原版大图壁纸和整屏缓存

随镜像提供的 `/SYS/HOME.PNG` 与原版 `data/common/wallpapers/T_Home.png` 字节一致。KIV 和 zSea 不再将壁纸限制为 256×256。按原版平铺时保留左上角可见区域并重复较短的轴，拉伸时从完整图片取样。超过静态缓冲区容量时，查看器在已解码图像之后临时扩展进程堆，提交后释放临时空间。

系统调用 13 的子功能 34 接收最大 1024×768 的 BGRX 图像，对应当前逻辑桌面。物理输出仍由 GOP 或虚拟显卡适配。内核先按原有 KBG1 格式保存紧凑图像，再从右下角反向展开到同一块内存。整屏输入无需展开，渐变单独保留四个角的颜色。缓存区按需分配约 3 MiB，写盘失败仍显示本次背景。

## 501. 系统面板、网络测速与任务栏配置

System Panel 按原版 `syspanel.ini` 接通 Ghost Monitor、AMDtemp 和 Network Speed。在没有 AMD 传感器的机器上，AMDtemp 显示设备不可用。测量入口传入原版参数 `dl -test`，地址取自上游 `cmm_apps` 的 `downloader/const.h`（d8a5b5d）。也可以执行 `dl -test http://主机/文件`。测速统计 HTTP 正文，从最终响应头结束到正文接收完成计算平均速率，Enter 重试，N 更换地址，Esc 取消或关闭。原版会保存测试下载。默认镜像只有 34 MiB，64 位测速模式直接丢弃已计数的正文，不创建文件或解压 ZIP。普通下载仍使用暂存和原子发布。

启动时从 `/SETTINGS/TASKBAR.INI` 读取 PanelHeight、SoftenHeight、ButtonTopOffset，菜单、时钟、CPU 表、语言、左右最小化按钮和上下柔化开关，以及 `[ApplicationsPaths]` 下 Clock、CpuUsage 的绝对路径。沿用原版默认值，点击 CPU 表启动 GMON，时钟启动 Calendar。合法的 `TASKBAR64.CFG` 优先决定几何、开关及键盘布局。颜色、面板宽度和其余应用路径仍未从 INI 导入。

## 502. Appearance 外观设置

参照 cmm_apps d8a5b5d 的 Appearance 移植原生 64 位程序，系统面板恢复 700 像素宽、每行八项。打开 Configuration 第一行第四项，或执行 /PROGRAMS/APPEAR.BIN。F1、F2、F3 分别切换皮肤、壁纸和屏保。皮肤沿用 SKN 解码器，壁纸由 KIV 设置，随镜像提供原版 12 张壁纸。屏保可预览、禁用或设置 1 到 90 分钟等待时间。Ventoy 内存盘上的设置仅在本次启动有效。

内核新增 SYSTEM_BACKGROUND_ROW 供程序读取逻辑桌面背景生成预览，SYSTEM_RELOAD_SAVER 重新读取屏保配置并重新计时，保留当前鼠标设置。修改 appearance.c 后运行 python3 tools/gen-appearance.py 更新 core.inc。

QEMU 定向验证覆盖系统面板、SkinCfg、任务栏与 Appearance。两种 Ventoy 镜像通过结构检查。尚未逐一验证全部壁纸和屏保组合。

## 503. BirdBench 系统基准测试

从系统面板 Diagnostics 的 Benchmark 启动，也可运行 /SYS/BBENCH。基于 cmm_apps d8a5b5d 的 BirdBench revision 1，原生程序提供六项 CPU、六项图形和五项文件系统测试。支持按组选择、单项选择、选择卷、Enter 运行和 Esc 取消。使用单线程，优先以启动时校准的 TSC 计时，无法校准时使用系统时钟。修改源码后执行 python3 tools/gen-bbench.py 生成汇编和图标。

磁盘测试使用独立临时目录、2 MiB 顺序读写、8 MiB 文件上的 4 KiB 随机读写和文件及目录创建删除。文件操作使用介质代号校验，报告以新建方式写入 /tmp0/、启动卷或选定卷，并由 WebView 打开。HTML 包含速率、分项得分、分组几何平均和原版 CPU 示例对照。原版 cpudb.h 数据是占位值，不能据此推断实际硬件性能。

图形测试使用 64 位窗口和桌面合成接口。Screen Read 读取合成桌面，Surface Write 写入进程私有图像缓冲区，文字使用 8×16 字形。尚未覆盖原版直接写物理显存及双字体子像素测试。QEMU 定向测试确认 17 项均产生非零速率，尚未在物理机上验证性能。

## 504. Driver Installer 与已绑定驱动

系统面板补上 Driver Install，Configuration 恢复原版两行共 16 项。依据 cmm_apps d8a5b5d 的 drvinst 移植风险提示、配置列表、图标、版本、描述、Readme 和安装程序启动。左右键切换 Packages 与 In use，上下键选择，Tab 切换操作，Enter 执行，F5 重新读取。In use 使用 SYSTEM_DRIVER_SNAPSHOT，按内核实际绑定情况显示驱动名、类别及实例数。

Packages 读取 /KOLIBRIOS/DRIVERS/DRVINF.INI，保留原版六个包的描述和四份 Readme。Install 只对有 K64APP01 标头的程序开放，最终装载仍由内核检查。原版 32 位安装器和 DLL 没有加入镜像，原版说明中的硬件支持范围不能作为 64 位兼容性依据。目前六个外部包的 64 位安装程序都未随镜像提供，内置驱动仍由内核静态编译。修改源码后运行 python3 tools/gen-drvinst.py，同步生成原版图标、说明和汇编。

## 505. UEFI 启动服务内存回收

128 MiB QEMU、34 MiB 启动内存盘、2048×1536 VirtIO GPU 同时使用时，旧内核打开系统面板后可用物理内存降至零。启动 Video Mode 返回 APP_ENOMEM。相同测试在 192 MiB 下通过。仅回收启动代码页后可打开 Video Mode，但 BirdBench 的额外工作缓冲区仍受限。

根据 [UEFI 2.7 Errata B 表 30](https://uefi.org/sites/default/files/resources/UEFI%20Spec%202_7_B.pdf#page=230)，运行版内核接管后将 EfiBootServicesCode 和 EfiBootServicesData 中符合 WB 及属性要求的页加入分配器。保留运行时区域、加载器、低 1 MiB、内核、启动记录、内存盘和现行页表。独立冒烟构建继续采用原有的 conventional-only 口径。系统面板现在会明确提示内存或进程槽不足。BirdBench 在运行测试时申请 4 MiB 缓冲，启动 WebView 前归还。

在原 128 MiB 条件下，Video Mode 的自定义预览、取消、确认、超时回滚、手动锁定和跟随宿主均通过。另一次冷启动验证系统面板、BirdBench 内存复制、WebView 报告。stage2-mm --no-fixtures 通过 2166 项，覆盖原布局与行为模型。新回收路径由运行版 QEMU 验证，真机仍需复测。

## 506. xHCI 根端口和 USB 2.0 集线器挂起恢复

桌面接管后，根端口连接和供电状态不变时也会检查链路状态。对已绑定 HID 的 U3 或 Resume 链路，USB 2.0 按 100 Hz 时钟等待三个节拍后请求 U0，USB 3.x 直接请求 U0。恢复期间不阻塞桌面轮询。检测到 U0 后重新通知已有中断传输，不重复提交缓冲区。断开、复位、过流和等待重新枚举时取消恢复。诊断镜像的 LINK32 增加 WAKE 和 OK 两个累计根端口掩码。

USB 2.0 Hub 下游端口通过异步 CLEAR_FEATURE 清除 PORT_SUSPEND，后续状态查询处理 C_PORT_SUSPEND。每次持续挂起只发送一次恢复请求，断开或移除 Hub 时清理标志。控制传输完成时区分有数据的状态查询和无数据的清除请求。

QEMU 分别验证根端口键鼠同时挂起、集线器下游鼠标单独挂起、同组键盘输入、诊断行与插拔、根端口补电、嵌套集线器和过流恢复。USB 3.x 唤醒分支尚未单独验证。真机熄灯是否由挂起引起仍待确认。

---

## 507. xHCI 根端口持续禁用后的设备恢复

已绑定设备仍连接且端口报告供电时，驱动对丢失的启用位延迟约 100 毫秒复查。若仍禁用，先移除旧设备分支，等待旧槽位释放，再重新枚举。每次连接只重试一次，持续故障时撤销失效设备，拔插后重新允许一次恢复。诊断镜像的 LINK32 增加累计掩码 D，表示已安排重试。

QEMU 用例只在端口采样时模拟启用位丢失，覆盖短暂禁用、重新绑定、持续故障及热插拔。设备槽位释放、鼠标打开 Tinypad 和键盘输入均走实际驱动。NEC8 上的鼠标灯灭原因尚待真机确认。

---

## 508. USB 2.0 Hub 下游端口禁用恢复

对照原版 `kernel/trunk/bus/usb/hub.inc` 补上 C_PORT_ENABLE 变化确认。下游端口连续两次报告已连接但未启用时，驱动移除该端口的设备分支，待旧槽位释放后重新枚举。单次异常采样不影响已有设备。每次连接仅安排一次禁用恢复，持续异常时保持轮询，拔插或更换 Hub 后重新允许恢复。首次复位超时或复位后仍未启用的端口也受此限制。

新增 `--hub-disabled-only` 用例，覆盖键盘短暂异常、鼠标持续禁用与拔插、首次复位失败。QEMU 通过集线器控制请求禁用鼠标，键盘短暂异常和首次复位失败由测试内核模拟。此项只覆盖 xHCI 下的 USB 2.0 Hub。

---

## 509. 支持 Boot 协议的 USB 键盘与同接口多媒体键

xHCI 在选择键盘协议前解析报告描述符。普通键盘仍使用 Boot，设备拒绝时保留已解析的默认键盘报告。键盘和 Consumer Control 共用接口时优先请求 Report，遇到 STALL 后恢复 EP0 并尝试 Boot。两个请求都被拒绝时使用复位后的默认报告。解析器支持键盘集合内的 Consumer 页位域和选择数组。

宿主用例覆盖跨字节数组、常量位和截断包。QEMU 通过替换描述符模拟组合键盘，验证按键与“下一曲”同时输入、热插拔和两级协议回退。报告键盘、同槽多接口接收器和指针协议回退用例通过。音量快捷键会唤起桌面音量窗口，同按音量键时原窗口未收到字母的现象尚未单独处理。实体组合键盘仍待验证。

---

## 510. 调节音量时保留当前窗口的键盘输入

第 509 节中发现的丢字来自焦点切换。音量键和字母同处一个报告时，字母已进入输入队列。桌面创建或提升音量窗口时切换了键盘焦点，窗口管理器随即清空旧窗口的输入队列。

窗口管理器现在可以独立调整窗口叠放顺序。专用音量加、减和静音键通过内核内部启动模式显示音量窗口，刷新已有窗口时也保留原焦点。同层窗口覆盖焦点窗口时，重绘按叠放顺序合成。主动点击音量窗口、从系统面板打开或使用原版 Ctrl+Alt 快捷键仍可操作音量窗口。常规焦点切换继续清除旧输入，避免按键误送到其他程序。

组合键盘测试同时检查 Tinypad 文字、音量图标和音量条。窗口控制及音量专项用例另检查焦点、鼠标点击、快捷键覆盖、冷启动设置和 AC97 输出。

---

## 511. Infinity Mixer 与左右声道增益

在 Run 输入 `infinity_mixer` 启动原生 Sound Mixer。沿用[原版 0.2](../../kolibrios/programs/media/infinity_mixer/infinity_mixer.ASM)的双柱布局、配色和 Home、End、Page Up、Page Down 按键。上、下色块增加鼠标调节。左右声道可取 0 到 31，最大值为单位增益，调低一步衰减 1.5 dB。关闭窗口后当前会话保留设置，重启恢复单位增益。

`SYSTEM_PCM_VOLUME` 新增 `PCM_MIXER_GET`、`PCM_MIXER_UP` 和 `PCM_MIXER_DOWN`。RDX 指定左或右声道，返回值的低、高 32 位分别是左右级别。HDA 可单独调节，AC97 和 VIA AC97 联动。内核把单声道数据在暂存区内倒序展开，再合并总音量与通道增益，最后交给 DMA 或重采样。各后端仍按用户提交的字节数确认写入。增益作用于后续提交的 PCM 数据，已经进入硬件队列的音频保持原样。

[专项用例](TESTING.md#infinity-mixer)在总音量第 5 档将左声道调低 9 dB。QEMU 录音的 HDA 左右峰值为 270 和 761，AC97 为 270 和 270。真实声卡仍需实测。

---

## 512. CropFlat 物理输出范围与绝对指针映射

[原版 CropFlat](../../kolibrios/programs/system/cropflat/cropflat.asm) 调用 18.24 调整显示宽高。64 位应用沿用 XS 和 YS 命令行参数，支持省略单轴、大小写混用和 `auto` 恢复。原版授权说明随镜像放在 `/SYS/DOCS/CROPFLAT.TXT`。

`SYSTEM_DISPLAY_MODE` 增加 `DISPLAY_LIMIT_GET` 和 `DISPLAY_LIMIT_SET`。按轴设置从左上角起算的物理输出范围，最小宽高 320×200。超出当前输出尺寸时整次设置失败。宿主窗口变小时按实际宽高取较小值，恢复尺寸后重新使用设定值。Video Mode 显示生效范围，可通过 F4 或面板按钮清除。

GOP 首帧、后续局部重绘、VirtIO 输出与绝对 HID 坐标使用同一个显示矩形。物理行距保持不变，输出范围之外清黑。当前仅实现物理输出限制，逻辑画布和应用窗口布局仍使用 1024×768，与原版更改逻辑屏幕大小存在差异。[测试方法](TESTING.md#cropflat)

---

## 513. 逻辑桌面尺寸、全屏恢复与可变尺寸截图

第 512 节的物理输出限制继续独立生效。新增 `DISPLAY_LOGICAL_SET`，前台程序可通过 `cropflat logical XS800 YS480` 设置应用看到的桌面尺寸，`cropflat logical auto` 恢复默认。Video Mode 的 F5 和 Desktop 按钮支持常用尺寸轮换。设置仅在本次启动生效。

GOP 增量重绘和 VirtIO 输出按可见矩形投影，画布行距保持 1024 像素。任务栏、菜单、快捷方式、窗口最大化与命中、USB 绝对定位、相对指针环绕共用当前尺寸。原生全屏程序首次提交画面时临时使用 1024×768，退出时恢复桌面设置。切换物理模式预览期间禁止更改逻辑尺寸。

`SYSTEM_SCREEN_INFO` 返回当前逻辑宽高。`SYSTEM_SCREEN_CAPTURE` 成功时额外在 RDX 返回快照宽高，读取快照按拍摄时的尺寸校验。Screenshooter 与 EasyShot 按实际宽高生成 BMP 和 PNG，支持奇数宽高和不足四行的末批数据。

当前逻辑范围为 800×480 到 1024×768。高分辨率显示器仍使用缩放输出，大于当前工作区的普通窗口可能被裁剪。扩大原生逻辑画布还需调整桌面、应用后备缓冲区和全屏接口。[测试方法](TESTING.md#cropflat)

---

## 514. 大尺寸逻辑桌面与跟随输出

Video Mode 的 F6 切换桌面跟随模式。GOP 使用固件确定的显示尺寸，VirtIO 跟随宿主窗口调整。逻辑宽高分别限制在 800 至 4096 和 480 至 3072 像素，手动指定尺寸可使用 `cropflat logical XS1920 YS1080`。默认仍为 1024×768。物理模式预览期间沿用原画布，确认后才改变逻辑尺寸。全屏应用仍按 1024×768 交帧。

内核在既有画布放不下桌面时按页映射新缓冲区，宽度按偶数像素对齐。GOP 局部更新另需一份影子画面。VirtIO 复用自己的输出资源。3840×2160 的单帧约占 31.6 MiB。扩大失败时撤回此次新增的映射并保留原尺寸，缩小后释放多余页。截图单独按需分配，释放快照时回收。

壁纸、快捷方式、任务栏、Dock、窗口皮肤与异形窗口使用当前画布的布局或行距。普通应用客户区后备仍受 1024×744 上限约束，最大化时按比例缩放。截图程序分批读取完整行，每次不超过 4096 个像素。BMP 和 PNG 文件大小受目标卷剩余空间限制。

QEMU 的 GOP 和 VirtIO 均通过 3840×2160 逻辑尺寸、最大化与还原、屏幕右侧和底部点击测试。128 MiB 的 GOP 来宾申请 4K 失败后可继续切换到 1920×1080。截图用例读回 1367×793 的 BMP 和 PNG。屏幕放大镜与标尺改为采样时获取边界。NEC8 实机尚待验证。[原生尺寸和回归用例](TESTING.md#video-mode)

## 515. 大尺寸窗口和按桌面尺寸全屏

本节更新 §514 的窗口和全屏限制。应用可在当前逻辑桌面内申请大窗口。小窗口使用任务自带缓冲区，超过 640×400 像素容量时按页分配，缩小或关闭时回收。移动窗口保留内容，桌面缩小时裁剪显示。行宽超过 1024 像素的绘制请求在检查用户地址范围后逐行复制。异形窗口用位图保存遮罩，大窗口可使用缩放遮罩。

KIV、zSea 和 Fplay 通过 `FULLSCREEN_ACQUIRE_NATIVE` 获取当前逻辑宽高，分批上传完整帧。内存不足时退回 1024×768。原全屏调用保持固定尺寸，其他应用仍需逐个适配。

双核 QEMU 通过 1800×960 窗口边界、透明区域、裁剪还原和缩窗回收检查。1367×793 下验证了两款看图程序的正向与翻转显示，以及 Fplay 最后一批视频行。DispTest 的 17 种图案和退出重启检查通过。[测试说明](TESTING.md#大尺寸应用窗口与原生全屏)

## 516. 显示测试、屏保和两款 C 应用按桌面尺寸全屏

DispTest 依据当前逻辑尺寸生成 17 种测试图案，Rainbow 全屏色块的文字保持居中。Web、Spiral、Zeroline 根据实际宽高计算线段和行距。Crown 沿用原版 480×480 点阵，按屏幕中心定位。Newton 分形只保存上半幅调色板索引，按行展开并镜像，奇数高度只生成一个中央行。

Cubeline 每批绘制最多 512 行，颜色和深度缓冲合计最多占用 16 MiB。N-Sider 保持原版 600×600 游戏坐标，小屏幕上等比缩小，按 32 行分批提交。两款应用均通过 SysV 包装函数读取内核返回的全屏尺寸。全屏缓冲申请内存不足时保留原有的 1024×768 回退路径。

双核 QEMU 在 1367×793 和 800×480 下检查九款应用。默认分辨率另行检查全部显示图案、调色板、动画、关卡、编辑器和存档。[专项用例](TESTING.md#qemu-全屏显示测试)

## 517. xHCI 根端口复位与 HID 初始化失败恢复

此前根端口首次复位超时、复位后启用位丢失或速度为零时，已经记录为连接的设备可能一直等不到下一次枚举。USB 2.0 直连设备现在会等待 100 ms 后再检查端口，避免向复位中的端口重复写复位位。已断开、失去供电或出现过流的端口不会继续重试。

HID 设置配置、读取报告描述符和设置协议遇到无法恢复的控制传输错误时，驱动会先停用原槽位，再尝试重新枚举。直连设备和 USB 2.0 集线器下游设备均复用原有重试机制。可恢复的协议 STALL 继续走原有回退路径。诊断阶段增加 `3` 和 `4`。[故障注入和诊断读数](TESTING.md#xhci-枚举与-usb-键鼠)

QEMU 通过直连和集线器故障注入、地址和识别重试、协议回退及 USB-only 热插拔检查。NEC8 真机鼠标灯熄灭的原因仍未确认。

## 518. HID 描述符列表与可选的 SET_IDLE 请求

对照原版 [usbhid.asm](../../kolibrios/drivers/usb/usbhid/usbhid.asm)，xHCI 驱动在读取 HID 报告前向各接口发送 `SET_IDLE`，要求设备仅在数据变化时上报。设备拒绝时先恢复控制端点，再继续读取报告。标准 Boot 键盘和鼠标保留协议回退，其他 HID 接口按报告描述符判定是否支持。

驱动按 HID 描述符中声明的条目数检查边界，允许物理描述符排在报告描述符之前。无有效报告的非 Boot 接口不会提前占用端点号。配置和报告描述符的单次读取上限仍为 4096 字节。[QEMU 故障注入用例](TESTING.md#xhci-枚举与-usb-键鼠)

## 519. QR Tool 二维码识别

从 Run 启动 `qrtool`，也可通过原版路径 `/kolibrios/media/qr_tool` 启动。支持直接传入文件名，例如 `qrtool /code.png`。Open image、Ctrl+O 或 F3 调用 Files 选择文件。左侧以双线性插值缩放到 256×256，右侧列出识别结果，支持鼠标拖选、Shift 配合方向键选择和 Ctrl+A/C/X/V。

沿用 [32 位 QR Tool](../../kolibrios/programs/media/qr_tool/qr_tool.c) 的界面布局和 quirc 库，按源图尺寸转换灰度并识别。图片加载复用已有的 PNG、BMP、JPEG、TIFF、XBM 和 XCF 解码器。宽高各不超过 8192，总像素不超过 4194304。结果区最多保存 2047 字节，内嵌零字节显示为问号，按 CP866 字体显示。沿用原版识别算法的局限，部分高密度二维码仍可能解码失败。

`python3 tools/gen-qrtool.py` 使用同级 kolibrios 源码树和 Clang 重新生成 x86-64 的解码、图像及界面汇编。日常构建直接用 fasm2 编译仓库中的生成文件。[QEMU 测试](TESTING.md#qr-tool)

---

## 520. 3dsHeart

从 APP+ 启动 3dsHeart，或运行 `/kolibrios/3d/3dsheart`。右侧按钮可切换旋转轴、速度、平面着色、Gouraud 着色、环境映射和凹凸映射，也可缩放、平移、调整 RGB 及切换深度缓冲和画家算法。Esc 退出。

`python3 tools/gen-3dsheart.py` 从同级 32 位源码树读取 [原始模型](../../kolibrios/programs/demos/3dsheart/hrt.3ds) 的 861 个顶点和 1717 个三角形，用 Clang 生成 x86-64 代码。常规构建由 fasm2 汇编已生成的 `core.inc`。软件绘制在透视投影前裁剪穿过近裁剪面的三角形，限制缩放和平移范围。浮点重心插值与原版的光栅化实现有差异，边缘像素可能不同。[QEMU 测试](TESTING.md#3dsheart)

---

## 521. Globe 地球仪

APP+ 的 Globe 和 `/kolibrios/3d/textures1` 均启动原生 64 位地球仪。沿用 [TinyGL textures1 示例](../../kolibrios/programs/develop/libraries/TinyGL/asm_fork/examples/textures1.asm) 的 450×400 视口、30 像素工具栏和初始角度。方向键每次转动 3°，加减键或工具栏每次缩放 0.05，范围 0.10 至 5.00。前两个按钮分别显示带经纬网的地球和光滑球面。Esc 退出。

`python3 tools/gen-textures1.py` 从同级 32 位仓库提取地球贴图、工具栏和 KFar 的 8×9 字体，使用 Pillow 和 Clang 生成 `earth.raw` 与 `core.inc`。常规构建只需 fasm2。应用内的球面绘制参照原版 gluSphere 的顶点、纹理坐标和分段数，使用软件深度缓冲和最近邻采样。当前实现只覆盖此示例的绘制需求，通用 TinyGL 库仍待移植。边缘和贴图采样可能与原版有像素差异。[QEMU 测试](TESTING.md#globe)

---

## 522. TinyGL 原生静态库和三个示例

移植 [Fabrice Bellard 的 TinyGL](../../kolibrios/programs/develop/libraries/TinyGL)，保留[原版许可](../user/tinygl/LICENCE)，镜像中可查看 `/KOLIBRIOS/3D/TINYGL.TXT`。本次使用 C 版的矩阵、裁剪、光栅化、深度、纹理、显示列表和 GLU 代码，替换原有窗口后端。与 32 位版分开构建，每个原生应用静态链接同一份 x86-64 汇编。

在 Run 中输入以下名称启动，Esc 退出。

| 命令 | 来源和操作 |
| --- | --- |
| `spin` | Brian Paul 的 Spin。通过显示列表绘制线框，依次绕 X、Y、Z 轴旋转 |
| `texobj` | 原版 TexObj。两个四边形分别旋转，每五帧交换纹理，按 Q 也可退出 |
| `array0` | 由汇编示例 test_array0 移植。方向键绕 Z 和 Y 轴旋转，等号和减号调整缩放 |

执行 `python3 tools/gen-tinygl.py` 从同级 32 位源码树重新生成库和示例汇编，可通过 `--tinygl` 指定 TinyGL 目录。生成器在临时目录适配 BGRX 通道顺序、数组参数、法线和纹理坐标指针提交、显示列表参数计数。原版源文件保持不变。常规构建直接由 fasm2 汇编。新客户端可参照 [array0](../user/array0/array0.asm)，提供窗口尺寸、等待间隔及 ui.h 的绘制和输入回调。

[窗口后端](../user/tinygl/client.inc) 使用 32 位色深、16 位深度缓冲和每个进程独立的 1280 KiB 堆。当前每个程序使用一个固定大小的上下文，内存不足时应用退出。尚未提供与原版可装载库对应的动态接口，原有 Globe 和 Gears 仍使用独立绘制代码。三款示例只验证部分接口，光照、选择模式和其他 GLU 图元仍待专项验证。[QEMU 测试](TESTING.md#tinygl)

---

## 523. GLU 曲面、光照和鼠标旋转

移植原版 [TinyGL 汇编示例](../../kolibrios/programs/develop/libraries/TinyGL/asm_fork/examples) 的 test_glu0、test_glu1 和 test_glu2。在 Run 中输入 `glu0` 查看三个纯色球体，`glu1` 查看带环形端面的圆柱和两个圆台，`glu2` 查看三个有光照的球体。方向键旋转，等号和减号缩放，Esc 退出。后两款支持鼠标左键拖动，工具栏按顺序切换点、线框、填充、放大和缩小。

TinyGL 的 GLParam 在 x86-64 下占 8 字节，材质和环境光改为逐槽读取浮点分量。修正光照参数数量和材质通道顺序，补上曲面对象分配、释放和绘制样式。填充沿用 C 库的三角扇和四边形带，点与线框按各层圆环及纵线生成。[实现](../user/tinygl/quadrics.c)

窗口后端现在可在视口上方保留工具栏。左键按住期间按时钟采样移动，松开后等待事件。堆使用各应用帧缓冲与静态数据之后、栈预留区之前的空间，取代固定的 1280 KiB。重新生成时需要 Pillow 读取原版工具栏和字体。若拖出客户区，系统返回无效坐标，当前实现结束这次拖动。动态库、轮廓线样式和选择模式的验证仍待补齐。[QEMU 测试](TESTING.md#glu)

---

## 524. TinyGL 动态链接与原生库容量

第 522、523 节的六个程序现由系统装载器从 `/LIB/TINYGL.K64` 解析函数。Fabrice Bellard 的 TinyGL 移植版使用 K64LIB02 格式，当前库文件 45104 字节，含 88 个命名导出及 57 处地址重定位。运行 `cobj /lib/tinygl.k64` 可枚举导出。原版 32 位 OBJ 模块不能直接加载。

[生成器](../tools/gen-tinygl.py) 提取各客户端实际调用的符号，生成 K64APP01 首页面内的导入表和跳转桩。库内函数指针保存相对偏移，装载器在映射之前修正地址。上下文、堆状态和可写指针表位于各实例的私有数据页。每个实例仍只有一个当前上下文。原生 SysV AMD64 入口 `tgl_open(pixels, width, height, arena, bytes)` 使用调用者提供的 BGRX 缓冲区和 16 字节对齐的工作区，二者在使用期间都应保持有效。[客户端后端](../user/tinygl/client.inc)

每个进程保留四个原生库槽位，单个模块的文件及映射上限从 16 KiB 增至 64 KiB，包含页对齐和零初始化空间。库区之后的内存区域起点不变。内核四份装载暂存区合计增加 192 KiB，页缓存记录数也随容量增加。实际用户映射按模块声明的跨度分配。[装载器](../kernel/app/library.inc) · [专项检查](TESTING.md#tinygl)

---

## 525. M2View 模型动画查看器

在 APP+ 选择 M2View，或在 Run 输入 `md2view`。默认读取 `/KOLIBRIOS/3D/MD2VIEW/MD2.CFG` 中两组模型，共用动画时钟，按每秒 10 个关键帧循环插值。方向键转动相机，F 切换全屏，T 显示或隐藏文字，S、L、P 分别切换实心、线框和顶点，Esc 退出。64 位版增加空格暂停和继续。

可运行 `md2view /demo.cfg` 或直接打开单个 .md2 文件。配置每行包含模型和可选的 PCX 路径，# 后为注释。模型路径相对配置文件所在目录，开头的斜杠沿用原版的相对目录语义。只指定贴图文件名时在模型目录查找，省略贴图名时尝试模型中记录的首张贴图。没有可用的默认贴图时显示白色几何体。配置行按空白分隔，路径中暂不支持空格。

[原版发行目录](../../kolibrios/data/common/3d/md2view) 提供了 iadn 的打包程序、配置、说明、模型与贴图。工作区未找到该查看器源码。[64 位实现](../user/md2view/md2view.c) 依据配置说明和程序内帮助重写，通过 TinyGL 动态库渲染。随附 Magarnigal 的 Ogro 模型与贴图作者信息见 [Ogro.txt](../user/md2view/md2_model/Ogro.txt)。原版程序不进入 64 位镜像。

当前支持 MD2 v8、单平面 8 位 RLE PCX。配置最多 8192 字节和 8 个模型，每个模型最多 4096 个顶点、8192 个三角形。文件与贴图转换共用 8 MiB 工作区，贴图按最近邻采样为 256×256。全屏按逻辑桌面尺寸申请颜色和深度缓冲，分配失败时保留窗口。和原版的相机、播放速度及逐帧画面尚未做精确比对。[QEMU 测试](TESTING.md#m2view)

---

## 526. Blocks 积木模型查看器

从 APP+ 的 Blocks 打开模型目录，在 Files 里按 Enter 打开 BJS。64 位客户端参照 [blocks.cpp](../../kolibrios/programs/bcc32/games/blocks/blocks.cpp) 实现颜色常量、装配步骤、嵌套变换与光照。拖动鼠标旋转，滚轮缩放，滑块选择步骤，Show active level 只保留当前步骤。F3 可另选模型。

`tools/gen-blocks-geometry.py` 从原版 block.asm 提取 35 种积木的顶点和法线。TinyGL 从 1 开始分配显示列表编号，客户端按需编译并复用积木。随镜像提供原版 17 个模型。单个文件上限 128 KiB、2048 块积木和 32 个颜色常量。只解析声明式模型数据，不执行脚本或播放 model_animat。

宿主机检查覆盖全部模型解析与截断输入。[QEMU 测试](TESTING.md#blocks) 验证了小鸟模型的渲染与操作，其余模型尚未逐一核对画面。

---

## 527. Info3DsPro 与 Info3DsUser

APP+ 中两个原版路径现在分别启动原生 64 位客户端。两者共用 3DS 解析、TinyGL 预览和文件操作。Pro 默认打开 `/3D/HOUSE.3DS`，显示完整结构树、偏移、长度和十六进制内容。User 默认打开 `/3D/MODELS/knight.3ds`，列出对象与材质。另附的模型来自原版 View3DS 的 3ds_objects 目录，连同 House 共 21 个。

- T 切换树的详细程度。上下选择，Enter 折叠或查看顶点、面和纹理坐标。数字键 1、2、3 分别切换十六进制、模型和列表，PgUp、PgDn 翻页。
- 预览区可拖动旋转、滚轮缩放。空格切换实体、线框和顶点，M 切换材质漫反射颜色。选择材质可看色样。
- F3 打开 3DS 或二进制 STL。转换 STL 时每个网格最多 21845 个三角形。Delete 删除选中块并修正父块长度，根、顶点及面数组受保护。F2 另存为 3DS。直接退出会放弃内存修改。
- 文件上限 4 MiB，最多 8192 个块、20 层。独立坐标窗口、平滑光照和 INI 配置见第 528 节。图标尚未与原版对齐，当前不加载材质贴图。

[测试范围与操作](TESTING.md#info3ds)

---

## 528. Info3DS 顶点坐标窗口与显示设置

在完整结构树选择 Vertices list（4110），按 E 或点击 Edit。新窗口左侧是顶点列表，右侧可旋转预览，十字标记当前点和选中点。按 X、Y、Z 或点击底部输入框替换坐标，Enter 应用，Tab 应用并切换到下一轴，Esc 取消输入。空格标记顶点，Clear 取消全部标记，Average X/Y/Z 将至少两个标记点在指定轴上的坐标改为它们的平均值。

主程序通过消息传递本地套接字句柄，向独立子进程发送当前网格的顶点和面索引，再从同一端点接收顶点编号和三个单精度坐标。主程序验证编号和坐标范围后更新原文件缓冲。编辑期间不能删除块或切换文件。Esc 关闭坐标窗口，F2 在主窗口另存为。关闭主窗口也会关闭坐标窗口，未保存修改不会自动写盘。

两个客户端启动时读取 `/KOLIBRIOS/3D/INFO3DS/INFO3DS.INI` 中的显示开关和颜色。主窗口按 L 切换光照，S 切换平滑着色。平滑模式按共享顶点累加相邻三角形的法线，暂未按平滑组拆分。坐标窗口使用当前网格几何数据和配置颜色，不传输材质。

[坐标编辑与保存测试](TESTING.md#info3ds)

---

## 529. VoxelEditor 体素编辑器

在 APP+ 点击 VoxelEditor，或在 Run 输入 `voxel /kolibrios/3d/voxel_editor/house1.vox`。Files 按原版关联打开 .vox。这里使用 KolibriOS buf2d 八叉树格式，不能读取 MagicaVoxel 文件。移植参照 [原版编辑器](../../kolibrios/programs/media/voxel_editor/voxel_editor.asm)，沿用 27 枚工具栏图标和 9 个示例模型。

左侧是三面或两面预览，右侧编辑 X/Z 切面。滚轮、PgUp/PgDn 和预览下方滑条切换 Y 平面。方向键和切面边缘的滚动条移动分区。大模型默认打开当前层级体素最多的分区，并选中该分区中体素最多的切面。加减键改变编辑层级，三轴旋转修改方向表，保存时保留其他层级的数据。

右键取色，点击调色板选择 512 色之一。使用画笔时先定位区域，调节宽高后复制，再选择目标位置粘贴。复制时与当前笔色相同的体素随笔色替换，空白处透明。支持最大 32×32 画笔、翻转、旋转和区域清除。F3 打开，F2 另存为，Esc 直接退出。

`tools/gen-voxel.py` 用 Clang 生成 x86-64 汇编，再由 fasm2 组装。深度明暗、2×2 采样和工具指针见第 530 节。当前最多 524288 个节点、10 层细分。窗口位置、背景色、分区级别和格子大小读取 vox_editor.ini，窗口及预览尺寸采用随附配置的默认布局，文件容量由节点上限决定。[测试说明](TESTING.md#voxeleditor)

---

## 530. VoxelEditor 深度绘制、工具指针和分层编辑

参照 [buf2d/fun_voxel.inc](../../kolibrios/programs/develop/libraries/buf2d/fun_voxel.inc) 的深度绘制流程，分别使用 6×7 和 6×4 两张基础深度表，组合出边长 2、4、8 的体素。原版名为 shadows 的函数按缩放等级修正像素深度，再与黑色混合。开启 2×2 采样时多读一级八叉树，未分区的模型在左上角提供正视缩略图。

铅笔、画笔、橡皮和取色工具通过系统调用 13/87 切换原版指针。工具颜色及透明度来自 cursors.png 和 cursors_gr.png。橡皮热点为 (15,9)，其余为 (9,9)。调色板按原版格雷码顺序显示，画笔框内显示将要粘贴的颜色。

按住 Shift 绘制或擦除时操作上一级体素。细分过的节点在当前层以轮廓显示，粗一级的叶节点会覆盖多个格子。因此删除最后一个子节点后，父节点的颜色会重新出现。方向表和其他层级在文件中保留。

---

## 531. APP+ Guide 和本地文档链接

APP+ 的 Guide 使用原版 [俄文手册](../../kolibrios/data/ru_RU/docs/guide/) 的首页、常见问题和硬件支持页。每页开头标明原文适用于 32 位版本，硬件列表不代表当前 x86-64 驱动覆盖。WebView 优先访问实际的 /kolibrios 目录，找不到文件时才尝试旧版的根目录别名。

三个本地页面中的九种固定链接由 [guide.inc](../user/webview/guide.inc) 分派给原生程序。DocPack 接收 s、d、i、o，CEdit 直接读取随原版许可证安装的 FASM 1.73 手册。硬件相关链接可打开 VMode、DrvInst、TinyPad 的 AUTORUN.DAT 和 Setup。网页内容不能指定任意程序或参数。外部网站仍受 WebView 的网络协议支持范围限制。

---

## 532. CNC_editor 轨迹编辑器

APP+ 的 CncEditor 和 Files 的 .NC 关联都启动原生 64 位程序。窗口使用 [原版](../../kolibrios/programs/other/cnc_editor/) 的工具栏和树节点图标，随程序安装示例 `/KOLIBRIOS/UTILS/CNC_EDITOR/KOLIBRI.NC`。打开文件时显示整体轮廓，点左侧蓝色节点切换到单段，点击 CNC 返回全图。左键拖动平移，右键选点，Shift+右键多选，Ctrl+左键框选，滚轮以指针为中心缩放，Home 重新居中。

单段模式支持框选、方向键逐点选择、Enter 编辑坐标、对齐、调整顺序、选中近似共线点和 Delete 删除。Ctrl+N 创建圆形或矩形，Ctrl+O 打开，Ctrl+S 另存为。PNG 按整幅图的边界及每毫米像素数输出，使用与 KIV 共用的编码器。参数窗口在客户区内显示。

文档模型保留原始行，按指令及后续 X/Y 坐标行分组。未改动的数字、注释、附加字段和换行符原样写回，编辑数值取到小数点后六位。当前上限为 1 MiB、32768 行，PNG 单边最多 4096 像素。仅处理原版的折线坐标子集，不解释完整 G-code，也不连接机床。

重新生成汇编及图标可运行 `python3 tools/gen-cnc-editor.py --toolbar ../kolibrios/programs/other/cnc_editor`。常规镜像构建直接用 fasm2 编译已生成的 core.inc 和入口文件。

---

## 533. fNav 单栏文件管理器

原版随 [fNav 目录](../../kolibrios/data/common/File%20Managers/fNav/) 发布 32 位程序、压缩帮助和素材。原生版本按照 0CodErr 的 [ABOUT.TXT](../user/fnav/ABOUT.TXT) 实现交互，未加载原有 32 位程序。原版 6×9 字体、17×17 文件图标和四幅中键手势指针在生成阶段转换并嵌入程序。窗口的尺寸、配色和控件布局由移植版选定。

经典菜单的文件管理器子菜单、APP+ 和 `/PROGRAMS/FNAV.BIN` 均指向同一个程序。Ctrl+L 输入目录，左右键访问历史，退格返回上级。按住中键向左、右、上移动也可导航。Shift 扩展选区，Ctrl 保留选区，Ctrl+F2 至 F7 按类型、名称、扩展名、大小、时间和属性排序。保留原版 FNAV.SET 和 FNAV.EXT，F5 重新读取。部分关联程序尚未移植，启动失败时尝试系统文件关联。

fNav 与 KFM 共用 [文件系统调用接口](../user/common/file-manager.inc)，变更操作携带介质版本。导航历史最多 64 项，单目录显示前 2048 项，操作路径不超过 127 字节。复制、剪切列表在当前窗口内有效。方向键和组合键使用系统提供的修饰键，左右 Ctrl 均可使用。

重新生成原生汇编和素材可执行 `python3 tools/gen-fnav.py --assets '../kolibrios/data/common/File Managers/fNav'`。日常构建直接用 fasm2。

---

## 534. Dicty 2.4 和 Speech

APP+ 的 Dicty 使用 cmm_apps 的原版英俄词库和扬声器位图。输入时按完整词头查找，忽略大小写。两份 CP866 词库分别包含 58,015 和 55,846 个不同词头，启动及第一次切换方向时建立索引。重复词头取首条有效释义，跳过没有配对释义的残行。原始词库在 `/KOLIBRIOS/UTILS` 下单独存放。

点击箭头或按 Tab 切换方向。俄英方向在英文键盘上按俄文布局输入，也可以粘贴俄文。Ctrl+A 全选，Ctrl+C 在没有选区时复制释义，PageUp、PageDown 或滚轮翻页。可从运行窗口执行 `dicty hello` 查词。窗口沿用原版初始位置和尺寸，调整大小见 §535。

英俄方向可点击扬声器或按 Enter 开始和停止俄文朗读。Dicty 和独立的 `speech /文件路径` 共用 [Marat 语音库读取器](../user/speech/marat.h)，后者接收不超过 64 KiB 的 CP866 文本。按原始采样表选择音节，将 22050 Hz 单声道 PCM 线性重采样后交给系统的 48000 Hz 输出。Dicty 在进程内播放，避免多个窗口共用临时文件。镜像不包含原版 32 位 Speech 程序。

修改 C 源码后运行 `python3 tools/gen-dicty.py`，日常构建由 fasm2 编译两个程序。词库和图标来自 [cmm_apps](https://git.kolibrios.org/KolibriOS/cmm_apps) 的 dicty 目录，语音库来自原版 data/common/media/speech/marat.smp。

---

## 535. 原生应用窗口尺寸变化与重绘

[窗口控制接口](../user/common/screen.inc) 增加两个只针对调用者自身的操作。应用先用 SYSTEM_WINDOW_PLACE 放置窗口，再用系统调用 13/99 的 WINDOW_ALLOW_RESIZE（7）注册最小客户区。R10 的低 16 位是宽，高 16 位是高，不含标题栏。再次调用 PLACE 会清除注册。未注册的窗口保留原有的最大化缩放行为。

按住客户区右下角 12×12 像素区域拖动时，窗口管理器保存普通窗口尺寸。最大化时按逻辑桌面工作区计算客户区，还原时使用之前保存的尺寸。若建议尺寸和已分配的缓冲区不同，等待事件会报告 EVENT_WINDOW_RESIZE（4096）。最小化、卷起和隐藏期间不请求重绘。此事件针对逻辑工作区，宿主机改变扫描输出分辨率而逻辑桌面未变时不会强制重排。

应用用 WINDOW_RESIZE（8）和 R10=0 查询当前建议尺寸，准备用户缓冲区后将同一个尺寸放入 R10 再次调用。若目标发生变化，内核返回忙，应用重新查询。成功时更新窗口缓冲区，应用再按新尺寸绘制。尺寸变化事件在两者一致时自动消失，不累积过期的拖动位置。

[通用 C 接口](../user/common/resize.h) 在应用私有堆的末尾放置画布。Dicty 支持最小 400×140 外框，缩放时重新分行并尽量保留阅读位置。fNav 支持最小 520×256 客户区，随窗口调整名称列、可见行数、滚动条和对话框。两者在最大化时都使用原始字体大小。

## 536. CNC_editor 动态轨迹画布

[原版重绘逻辑](../../kolibrios/programs/other/cnc_editor/cnc_editor.asm) 按窗口大小重建绘图区，并重新计算轨迹比例。64 位版以 598×386 客户区启动，最小客户区 269×96，保留至少 55×55 的绘图区。拖动、最大化和还原都会按当前对象或命令段重新适配，保留选点和输入内容，重置手动平移及缩放。

窄窗口用工具栏右端的箭头翻页。参数框随窗口居中，高度不足时用 Tab 或上下键逐项编辑。PNG 临时像素区紧跟当前窗口画布，导出尺寸仅取决于对象范围和每毫米像素数，导出结束后释放临时区。

## 537. VoxelEditor 窗口配置、分区与粗体素显示

[原版配置](../../kolibrios/programs/media/voxel_editor/vox_editor.ini) 的 Window.w、h、buf_w、buf_h 分别设置窗口和预览区的初始尺寸。原版 h 包含标题栏和边界，随盘配置 930×595 对应 930×570 客户区。缺少配置时使用原版 550×415 窗口、198×231 预览、32 格分区、10 像素网格和白色背景。Options.file_size 按 KiB 指定文件缓冲区初始容量，随盘为 256 KiB，缺省为 64 KiB。打开和保存较大的模型时按需扩容，上限仍为 524,288 个节点和 12 字节文件头。扩容移动画布起点并触发重绘，保留已经解码的八叉树。

窗口可缩至 550×390 客户区。宽度小于 686 时，复制、粘贴、笔刷变换等按钮排到第二行。拖动右下角、最大化和还原时，编辑器一起调整预览区、切片、滑块和鼠标坐标。预览使用最大 390×455 的绘制区，开启抗锯齿时每轴采样两次。较小的窗口等比缩小预览，较大的窗口将其居中。

边长超过 8 格的叶节点递归组合已有的深度图块。叶节点覆盖整个当前分区时，三维图和切片都绘制可见部分。拖动分区滑块期间，鼠标经过网格不会落笔。翻页时光标保留页内位置，调色板模式需点击取色。

## 538. Vox Creator 三视图建模

在 APP+ 选择 VoxCreator，或运行 `vox_creator /cube.vox`。工具栏沿用[原版](../../kolibrios/programs/media/voxel_editor/utilites/vox_creator.asm)的十个图标，依次为新建、打开、保存、加载顶面、侧面、正面、生成、追加、停止和绕 Z 轴旋转。F3 打开模型，F2 另存为，回车生成。生成期间按 Esc 保留当前结果，空闲时按 Esc 退出。

三张纹理必须是边长相同的正方形，支持 3 到 1024 像素的 PNG、BMP、JPEG、TIFF、XCF 和 XBM。黑色表示透明。程序逐层合并三个视图，用连续三层检查六个邻居，跳过完全被包围的内部体素。顶面给每列最上方的有效点着色，侧面给每行最右侧的有效点着色。其余点使用正面颜色。非二次幂尺寸向上选择可容纳整个模型的八叉树深度。

程序与 VoxelEditor 共用八叉树、方向表、投影和 VOX 编解码。预览按原版显示 64 格深度的投影。纹理槽按已加载的最大尺寸扩容，结束或停止时释放三层临时缓冲区。达到 524,288 个节点的上限后停止建模，保留部分结果并提示。保存的模型可以用 VoxelEditor 继续编辑。

## 539. Vox Mover 体素平移

从 APP+ 的 VoxMover 或 Run 的 `vox_mover /kolibrios/3d/voxel_editor/box.vox` 启动。[原版](../../kolibrios/programs/media/voxel_editor/utilites/vox_mover.asm)的 18 个图标和窗口配置随应用安装。右侧六个按钮分别调节 X、Y、Z 的负向和正向偏移。点击移动按钮或按回车预览，工具栏显示 Result。每次移动都从源模型重新计算。改变偏移、层级或方向时返回 Source。F3 打开模型，F2 另存为，尚未生成时先计算当前结果。

平移按当前缩放层级提取节点，使用方向表解析旋转后的坐标，越过边界时按边长回绕。输出采用标准方向表。只保存选定层级，粗于该层的叶节点不会展开，更细的子树也不会写入。选择没有节点的层级会得到空模型。建议另存到新文件。达到节点容量上限时保留源模型并显示错误。

Vox Mover 与 VoxelEditor 共用 [窗口入口](../user/voxel/entry.inc) 和 [预览、切片和文件读写代码](../user/voxel/viewport.h)。支持调整窗口、切换光照和 2×2 采样。滚轮和 PgUp/PgDn 循环切面，左键定位光标，右键取色。

## 540. Vox TGL 多角度体素查看器

从 APP+ 的 VoxTGL 或 Run 的 `vox_tgl /kolibrios/3d/voxel_editor/house1.vox` 启动。原生程序动态导入 `/LIB/TINYGL.K64`，沿用[原版查看器](../../kolibrios/programs/media/voxel_editor/utilites/vox_tgl.asm)的十枚图标、512×512 主视图和两列四行缩略图。每张缩略图由独立的 512×512 投影缩到 128×128，按 180°、225°、270°、315°、0°、45°、90°、135° 排列。逐张绘制，每张之间处理输入。

按方向键每次旋转 3°，或在主视图中按住左键拖动。第一个按钮恢复视角，F3 打开，F2 另存为。加减键调整显示层级，保存时只修改文件头中的层级，原始子树保留。灯泡、线框和自动旋转按钮分别切换光照、外框和每 50 个时钟节拍旋转 3°。信息按钮在工具栏显示体素和可见面数量，最后一个按钮重新生成缩略图。

[网格生成](../user/vox_tgl/mesh.h)遍历八叉树时携带六个面邻居和十二个对角邻居。完全遮挡的面不提交给 TinyGL，边缘和对角邻居参与计算顶点法线。共享 VOX 编解码上限扩展到原版查看器的第 11 层，节点容量仍为 524,288。最大模型的处理时间取决于选定层级和实际提交的面数。

## 541. Simple Paint 和 Pic4

APP+ 的 Media 分组加入 [Simple Paint v0.3](../user/paint/paint.c)，对应原版 `programs/media/paint/PAINT.ASM`。左键选择九种颜色，按住左键画线。画笔为 3×3 像素，白色可用于擦除。画布用独立的调色板索引保存，缩小再放大窗口仍能看到原来的笔迹。和原版一样没有文件保存功能。

Misc 分组加入 [Pic4](../user/pic4/pic4.c)，对应 `programs/media/pic4/pic4.asm`。预览图使用原版九组点阵，像素值取环绕距离平方的最小值除以 24。Apply 三个按钮分别从 BGR 数据的第 0、1、2 字节开始读取。底部可以直接设置 13 种纯色。运行 `pic4 boot` 可直接用第一个图案拉伸覆盖桌面。更改仅在当前会话生效。

四个形状按钮把当前图像重新解释为高 16 像素、宽 512、1024、2048 或 4096 像素的条带。[壁纸服务](../kernel/desktop/background.inc)保留宽条带的原始数据，按当前逻辑桌面尺寸平铺或拉伸，同时为行读取接口生成 1024×768 缓存。重新打开 Pic4 时可直接切换现有壁纸的平铺和拉伸。系统调用 13/126 在行号为 −1 时返回原始尺寸和模式，行号为 65536 加行索引时可取回超过 1024 像素宽的原始条带行。普通位图通过逻辑缓存中每个源像素的首次出现位置还原。

## 542. Image Transform 图像校正

从 APP+ 的 Misc 分组打开 ImgTrans，或运行 `/kolibrios/media/img_transform` 并传入图像路径。程序使用 IgorA 的原版工具栏。Ctrl+O 打开文件，将鼠标移到四个角并依次按 1 至 4，也可以拖动角点、选中后用方向键微调。拖动空白区域平移图像，两轴都超出视口时可点击顶部导航图。H 和 V 切换辅助线。

[变换算法](../user/img_transform/transform.h)按原版 `select_points.inc` 计算四个点的平均中心，分别将四条边和中心构成的三角形映射到目标矩形。64 位实现用整数重心坐标和最近邻采样代替原版 TinyGL 的纹理绘制。第三个按钮切换原图和结果，第四个按钮切换自然尺寸和铺满缓冲区。Ctrl+S 保存整个补齐至 2 的幂次的 PNG 缓冲区，辅助线、标记、文字仅在窗口显示。

与 Vox Creator 共享[图像解码](../user/common/decode-raster.h)和[窗口入口](../user/common/raster-window.inc)，接入 BMP、PNG、JPEG、TIFF、XBM 和 XCF。输入单边上限为 4096，最多 8,388,608 像素，实际可处理尺寸还受解码器、填充后的缓冲区和进程堆剩余空间限制。两程序均通过原生 Files 对话框读写文件。

## 543. LogEl 逻辑电路编辑器

从 APP+ 的 Misc 分组启动 LogEl。也可以在 Run 输入 `log_el /kolibrios/media/log_el/and_2.txt` 打开两输入与门。单击运行按钮或按空格开始模拟，在下方列表的 captions 组选择 x1 或 x2，用第二排的 0、1 设置输入。默认蓝线表示低电平，红线表示高电平，深蓝表示绝缘交叉。停止后清除导线上的信号。

[原生窗口](../user/log_el/log_el.c)使用原版工具栏、对象图标、光标和 `LOG_EL.INI`。F3 打开，F2 保存。第三排可选取对象、绘制水平或垂直导线、设置绝缘交叉、放置元件、添加标签和擦除。元件模式下右键旋转 90°，导线和绝缘模式下右键移除。标签模式用左键添加输入，右键添加说明，名称自动生成。支持移动选中对象和整张电路，视图缩放范围为 1 至 16。

[电路模型](../user/log_el/circuit.h)按原版 `programs/media/log_el` 的 12 种元件、旋转引脚和真值表执行。普通模式每个模拟节拍传播一格，按 signal_moves 的间隔重新计算输出，fast_mode 每次刷新执行整组传播。文件使用 size、elements、captions、points 和 subpoints 段，保存时从导线重新生成关键点，关键点顺序可能变化。镜像包含[原版 16 个示例](../user/log_el/examples)。当前画布上限为 512×512，元件和标签各 1024 个，同时传播的信号为 3000 个，文件上限为 4 MiB。

## 544. GNU UnRTF 0.18.1

移植原版 `programs/media/unrtf` 的 RTF 解析器和六个输出模块。桌面 Run 输入 `unrtf --text /doc.rtf` 可在 Terminal 查看结果。Shell 内使用 `run -c /programs/unrtf.bin --html /doc.rtf -o /doc.html` 将内容写入文件，进度和错误信息留在终端。省略格式时默认输出 HTML，另支持 `--vt`、`--ps`、`--latex`、`--wpml`、`-t`、`--inline`、`--simple`、`--debug` 和 `--dump`。带空格的路径用双引号包裹。

[原生运行库](../user/unrtf/runtime.c)负责参数解析、堆分配、控制台输出和 FAT32 文件操作。输入文件名可省略 .rtf。新增 `-o`，转换成功时提交输出文件。提取的图片保存到输出文件所在目录，自动递增编号避开已有文件。使用 `-n` 或 `--nopict` 跳过图片。为递归转换预留 256 KiB 工作栈，分组嵌套限 128 层，文档树、转换结果和图片共享进程的 64 MiB 堆。字符集、排版和图片格式覆盖范围沿用原版。详细变更见[移植说明](../user/unrtf/PORTING.md)。

## 545. SYSTREE 文件复制工具 CopyR

原版 `programs/fs/copyr` 只复制单个文件。64 位版在 Run 输入 `copyr /src.dat /dst.dat`，含空格的路径用双引号包裹。保留 `/SYS/COPYR` 入口和 SYSTREE 的长度前缀参数解析，文本路径与长度前缀有歧义时优先识别以斜杠或双引号开头的文本。使用原生文件复制系统调用替换可写目标。窗口显示源路径、目标路径和结果，按键或点击路径框关闭。界面只显示每条路径的前 47 个字节，复制时使用完整路径。

## 546. UnImg 软盘镜像解包

对照原版 `programs/fs/unimg/fat12.c` 移植为[原生 64 位程序](../user/unimg/unimg.c)。Run 输入 `unimg /kolibri.img "/output folder" -e`。省略目标目录时使用 `/tmp0/1/kolibri.img`，保留文件扩展名。若临时卷 0 尚不存在，解包前创建按需分配的 96 MiB FAT32 临时盘，已有卷直接复用。临时盘上的文件重启后消失。Terminal 新增 `--exec!`，让带 `-e` 的直接启动在成功时关闭窗口，出错时保留诊断。Shell 中用 `run -c /programs/unimg.bin /kolibri.img /out`。

FAT12 读取仅在 UnImg 进程内执行。镜像上限 64 MiB，目录最多 64 层。先在内存检查几何、目录项、长文件名和簇链，再逐个提交文件。磁盘写满或遇到只读文件时停止，此前已提交的文件会保留。短文件名按 CP866 解码，长文件名从 UTF-16 转换为 UTF-8。修改 C 源后运行 `python3 tools/gen-fs-utils.py` 更新 CopyR 和 UnImg 的汇编文件。

## 547. Files 和 OpenDialog 的磁盘、排序、过滤菜单

对照 [OpenDialog 键位](../../kolibrios/programs/fs/opendial/od_keys_eng.txt) 和 [SortDir](../../kolibrios/programs/develop/libraries/sorter/sort.asm) 补充 Files、打开、保存和选目录对话框。窗口底部可点击菜单提示，或使用以下快捷键。

| 快捷键 | 操作 |
| --- | --- |
| Alt+F1 | 选择物理卷、临时盘或已挂载镜像分区 |
| Alt+F2 | 按名称、类型、修改时间、大小、创建时间或访问日期排序，可反序或恢复盘上顺序 |
| Alt+F3 | 在全部文件和调用者指定的扩展名间切换。选目录时只显示文件夹 |
| Insert | 红色标记或取消当前条目并向下移动 |
| Ctrl+A 或 Ctrl+小键盘加号 | 全部标记，包含其他页 |
| Ctrl+小键盘减号、Ctrl+小键盘星号 | 分别取消所有标记和反选 |

菜单内可用左右切换菜单，上下选项，Enter 确认，Esc 取消。文件标记翻页保留，主动刷新、重新排序、切换目录或过滤后清除。打开、保存、选择目录对话框仍只返回当前路径。Files 对标记的处理见 §548。

默认按盘上顺序流式翻页。选择排序时，[原生排序模块](../user/files/files.c)读取过滤后的完整目录，目录优先，按索引归并，在复制出目标页后释放排序内存。64 MiB 进程堆最多处理 65,027 条记录，超限时可切回原始顺序浏览。字符串排序对 ASCII 和俄文字母忽略大小写。修改 C 源后用 `python3 tools/gen-fs-utils.py` 更新汇编。 [测试方法](TESTING.md#files-目录键盘导航)

## 548. Files 跨页批量复制、移动和删除

在 Files 标记条目后，F5 复制、F2 移动到已有目录，Delete 递归删除。确认时显示条目总数和前九个名称，Esc 取消并保留标记。没有标记时仍可直接输入单个文件的目标路径或新名称。

首次标记保存当前排序下的目录快照，使用与排序相同的 65,027 条上限，取消所有标记时释放。执行前逐项核对源路径、类型、大小、修改时间和目标是否重名，遇到冲突时保留标记。写入时再次检查并传递介质代号。各项分别提交，执行中途失败时显示完成数量和失败名称，已经完成的操作不回滚。快照只覆盖当前目录，不锁定子树，也不能区分同路径、相同元数据的替换文件。 [批量操作测试](TESTING.md#files-批量操作)

## 549. NVIDIA nForce 以太网

对照 [32 位 forcedeth.asm](../../kolibrios/drivers/ethernet/forcedeth.asm) 移植[独立的 64 位驱动](../kernel/drivers/net/forcedeth.inc)。按表匹配 NVIDIA 的 15 个设备 ID，前三个使用第一代描述符，其余使用第二代。读取固件逆序站点地址，扫描 MII 地址，设置自协商和 Cicada PHY。MCP51 的 A3 及后续修订使用对应电源设置。网络设置、网络状态与 Shell 的 `lsmod` 共用设备名称。

控制器以轮询方式运行，使用 16 个接收槽和 4 个发送槽。内核一次只提交一帧。发送长度按 [Linux forcedeth 的发送描述符编码](https://github.com/torvalds/linux/blob/master/drivers/net/ethernet/nvidia/forcedeth.c#L2119) 写入帧长减一。收到错误标志、缺少有效位或帧长超出缓冲区时丢弃并交还描述符。发送超过六秒没有完成时关闭总线主控并复位引擎，确认停止后重建收发环。仍沿用整个网络栈只绑定一块网卡的策略。

[QEMU 验证](TESTING.md#nvidia-nforce-以太网) 采用独立寄存器模型，尚未在实体 nForce 主板验证。板级 PHY 时序、电源状态及其他修订的兼容性仍需实测。

## 550. Atheros AR81xx 以太网

对照 [32 位 ar81xx.asm](../../kolibrios/drivers/ethernet/ar81xx.asm) 移植[原生驱动](../kernel/drivers/net/ar81xx.inc)，匹配 13 个 PCI ID。L1C 的队列寄存器另对照 [Linux atl1c 定义](https://github.com/torvalds/linux/blob/master/drivers/net/ethernet/atheros/atl1c/atl1c_hw.h)。启动时依次尝试固件站点地址、eFuse 和闪存，按型号配置百兆或千兆自协商。

驱动使用单队列轮询，接收缓冲、接收完成和发送三个环各有 16 个槽。发送超时或接收索引错位时，关闭总线主控并复位后重建队列。AR81xx 与 nForce 运行时复位共用基于时间戳计数器的延时，避免占用扬声器的 PIT 通道。

[QEMU 测试](TESTING.md#atheros-ar81xx-以太网) 使用两种寄存器模型。实体设备的 PHY 时序、电源与 DMA 行为仍需验证。

## 551. 同一 USB HID 接口的组合键鼠

[xHCI HID](../kernel/drivers/usb/xhci-hid.inc) 在 Boot 键盘的报告描述符同时包含键盘和指针时，选择报告协议并保留两类输入。只支持报告协议的组合设备也可在指针端点上发送键盘指示灯输出。每个端点单独保存鼠标按钮、数位笔状态、键盘按键和 LED 控制传输，断开和错误恢复时分别释放输入。

[组合键鼠测试](TESTING.md#xhci-枚举与-usb-键鼠) 覆盖开机接入、热插拔、同一报告中的按键和鼠标按钮、指示灯输出和独立鼠标保留。真机鼠标灯熄灭的原因仍需结合 USB 诊断信息确认。

## 552. 同一接收器的多个指针集合

[HID 报告解析器](../kernel/drivers/usb/hid-pointer.c) 逐个启用具备完整坐标的指针应用集合。一个集合的多个报告编号共享其坐标、按钮和笔压状态。不同集合各自保存状态，按键按位合并，同一键在最后一个持有者松开后才释放。鼠标移动不会改变当前笔压采样的来源。端点错误恢复时清除所有集合的输入状态。

[多接口测试](TESTING.md#xhci-枚举与-usb-键鼠) 组合了 QEMU 鼠标和模拟的第二个中断端点。当前要求不同指针集合使用不同报告编号。触摸仍为单点，实体接收器待验证。

## 553. CDC-ACM 串口控制线和状态通知

沿用[原版 USB CDC](../../kolibrios/drivers/usb/usbnet/usbcdc.asm) 的 ACM 接口匹配规则。[COM6 驱动](../kernel/drivers/usb/cdc-acm.inc) 与 CDC 网卡共用中断端点发现和配置逻辑，各自维护传输环。支持独立设置 DTR、RTS，控制请求成功后才更新缓存。按 [CDC SERIAL_STATE 位定义](https://github.com/torvalds/linux/blob/master/include/uapi/linux/usb/cdc.h#L282-L299) 映射载波、数据设备就绪、振铃、Break、帧错误、奇偶校验错误和溢出。该通知不提供 CTS。

[原生串口接口](../user/common/serial.inc) 保留 COM5 旧操作号，新增通用名称供 COM5 和 COM6 共用。本阶段通知端点失效后，批量收发保持可用。自动恢复见第 554 节。[测试](TESTING.md#原生串口) 使用 UEFI 夹具模拟 ACM 设备，实体设备待验证。

## 554. USB CDC 中断通知恢复

[共用通知驱动](../kernel/drivers/usb/cdc-notify.inc) 为 ACM 串口和 USB 网卡处理端点停顿与事务错误。事件分发只记录故障。桌面轮询等待设备槽回收及在途 RNDIS 控制传输结束，再按需清除停顿、复位端点，并从下一个未用的 TRB 继续接收。串口恢复期间查询返回 `SERIAL_AGAIN`。成功完成传输后可再次重试，连续失败则停用该通知端点，保留批量数据通道。

[运行时控制端点复位](../kernel/drivers/usb/xhci-control.inc) 增加设备槽检查，覆盖 CDC、USB 串口与 HID。在等待控制器时收到拔出事件，驱动会停止后续出队指针更新。[串口与网卡测试](TESTING.md#原生串口) 使用 UEFI 夹具模拟故障、环回卷及移除。实体设备的恢复时序仍需验证。

## 555. Terminal 串口控制与线路状态

[Terminal 串口窗口](../user/terminal/serial-mode.inc) 在 80×25 文本区下方显示 DTR、RTS、CTS、DSR、RI 和 DCD。按 F3、F4 或点击底部按钮切换 DTR、RTS。COM5 开启 RTS/CTS 或 DTR/DSR 时，相应的输出显示 Auto，交给硬件控制。COM6 等待第一条状态通知期间显示等待提示，收到通知后用短横线标出设备未提供的 CTS。

[16550 驱动](../kernel/drivers/serial/uart-service.inc) 将 COM2–4 接入已有的调制解调器查询和掩码写入接口。写入保留 OUT2 中断门控位，修改波特率和帧格式时保留手动设置的线路。查询线路状态时把读取消耗的错误位保留给下一次 SERIAL_STATUS。

[原生串口测试](TESTING.md#原生串口) 覆盖 QEMU COM2 和 FT232 COM5 的应用及系统调用。COM6 的通知和控制请求由 UEFI 夹具验证，完整的 COM6 桌面会话仍需实体设备验证。

## 556. man2html 手册页转换与预览

[man2html](../user/man2html/PORTING.md) 沿用原版 C 解析器，由 Clang 生成 x86-64 汇编，再用 fasm2 构建原生程序。镜像同时提供 `/PROGRAMS/MAN2HTML.BIN` 和原版路径 `/KOLIBRIOS/UTILS/MAN2HTML`。指定输出文件时保存 HTML，省略时使用临时盘并打开 WebView。`.man` 文件通过 ASSOC.INI 关联。

[文档转换运行库](../user/common/document-runtime.h) 为 UnRTF 和 man2html 提供堆分配、控制台和文件读写。转换结束后才写入目标文件。[专项测试](TESTING.md#man2html) 覆盖手册页转换与预览，UnRTF 继续校验七组原版输出摘要。

## 557. Kolibri Graphical Benchmark 0.9

[MGB](../user/mgb/mgb.c) 对照原版 `programs/testing/mgb/mgb.asm` 移植。通过 Run 输入 `mgb`、点击默认 Docky 中的 KGB 或打开 `.mgb` 文件启动。窗口保留原版两组分数、差值百分比和注释，T、C、O、S、M 分别启动测试、编辑注释、打开、保存和把左列复制到右列。旧的自定义 Docky 配置按保存内容恢复。

测试窗口由单独的原生进程绘制。每项持续 100 个系统计时单位，约一秒。完成全部 15 项后，主窗口校验返回消息的进程号和长度再更新左列。取消测试保留已有结果。原版 GS 直接读屏改用去除指针的桌面读回，图元在用户态光栅化后提交给窗口。分数反映当前图形路径的开销，不能等同于 32 位显存访问性能。

结果文件保持原版 104 字节布局。打开时将 15 个小端无符号整数和 44 字节注释载入右列。保存按照原版 `locSaveFile` 写出左列分数和右列注释。要把本次注释和分数一起保存，先按 M 再按 S。修改 C 源码后运行 `python3 tools/gen-mgb.py`，再用 fasm2 构建。

## 558. APM 硬盘电源管理

[原生 APM](../user/apm/apm.asm) 接入系统面板的 Configuration 页面，另有 `/SYS/APM` 和 `/PROGRAMS/APM.BIN`。按 0 到 5 选择实际磁盘编号，F2 待机，F3 返回空闲，Enter 确认，Esc 取消，F5 重新扫描。界面单独显示命令完成情况和硬盘报告的当前状态。原版通过 BIOS APM 查询电池和请求整机待机，电池读取见第 560 节，整机待机尚未接入。

[ATA 电源驱动](../kernel/drivers/block/ata-power.inc) 对 PCI IDE 和 SATA AHCI 实现 CHECK POWER MODE、STANDBY IMMEDIATE 和 IDLE IMMEDIATE。通过 [SYSTEM_ATA_DIAG](../user/common/disk.inc) 暴露固定操作，控制请求携带卷快照的介质代号。ATA 设备启用写缓存但无法刷新时拒绝待机。确认待机或查询到已待机时，为下一次数据传输预留最长 30 秒启动时间。AHCI 设备拒绝电源命令时走已有的命令引擎恢复流程。

[专项测试](TESTING.md#qemu-apm) 跟踪独立虚拟盘收到的命令。QEMU 8.2 的 [IDE 设备模型](https://github.com/qemu/qemu/blob/v8.2.0/hw/ide/core.c#L1538-L1542) 查询结果固定为活动或空闲，实体硬盘的停转、唤醒及耗时仍需验证。

## 559. Kolibri Bus Disconnect 1.1 与系统面板

[原生 KBD](../user/kbd/kbd.asm) 保留原版 `programs/testing/kbd` 的 24 个北桥 PCI ID、开关与 `BOOT` 启用参数。没有匹配的控制器时，按原版方式发出 KBD 通知。i440 只有识别条目，没有开关掩码。AMD K7 的时钟分频寄存器不适用于本项目的长模式目标，程序不访问该 MSR。

[北桥驱动](../kernel/drivers/platform/bus-disconnect.inc) 只在允许 PCI 访问时使用。配置操作要求重新匹配主桥类别、PCI ID 与总线位置。驱动读取并修改原版指定的字段，保留 nForce2 的两步切换。读取时区分关闭、开启和部分开启。

[系统面板测试](TESTING.md#qemu-系统面板) 已核对原版配置的 29 个入口、程序路径及 FAT32 中的原生头。QEMU 默认主桥检验未匹配提示，VIA KT266 寄存器夹具检验 3 个字段的写入、读回和保留位。其余型号和实体北桥没有逐一实测。

## 560. ACPI 电池与 BI 电量显示

[平台驱动](../kernel/drivers/platform/acpi-battery.c) 在启动时读取 DSDT 和最多 32 张 SSDT，识别 PNP0C0A 和 ACPI0003。支持常量、简单名称引用、单条 Return 和经检查的 ACPI NVS 内存字段。系统调用 `SYSTEM_BATTERY` 按槽位返回 56 字节的[只读记录](../user/common/battery.inc)，最多 8 个电池槽。没有电池时仍可查询外接电源。

[BI](../user/bi/bi.asm) 和 APM 共用状态显示。F6 切换电池，BI 用空格或点击图标切换百分比和剩余分钟。仅在放电且速率已知时估算时间。无法解析的状态显示未知。依赖嵌入式控制器或复杂 AML 方法的机型仍需适配。

[专项测试](TESTING.md#qemu-acpi-电池) 覆盖两张 SSDT、两种电池信息包、无电池及动态字段。桌面清单现有 245 个 `/PROGRAMS/*.BIN` 路径。

## 561. ACPI 电池包更新与驱动清单

固件可以先用 `Store(value, Index(package, slot, NullName))` 更新命名包，再返回同一个包。驱动在启动时记录各字段的数据来源，采样时重读对应的 NVS 值。每个方法最多处理 32 次更新，重复赋值取最后一次。遇到跨包写入、下标越界或无法识别的操作时放弃该包。解析过程不写入固件内存。

`lsmod` 和 Services 按本次启动识别到的设备分别显示 ACPI 电池槽和交流适配器数量。空槽仍计入槽位数。声卡首次由混音器或播放器启用后，清单按实际 PCM 后端显示一项。记录格式和 32 项上限不变。

## 562. Kobra 进程群组消息服务

[原生 Kobra](../user/kobra/broker.c) 移植自 Vasiliy Kosenko 的 `programs/system/kobra`。在 Run 输入 `kobra` 启动后台服务。入口为 `/PROGRAMS/KOBRA.BIN` 和 `/KOBRA/KOBRA.KEX`，两者均为 K64APP01。修改 C 源码后运行 `python3 tools/gen-kobra.py`，再用 fasm2 构建。

[协议](../user/common/kobra.inc) 保留 R 注册、J 入组、U 离组、S 群发、G 查询目录名。按进程邮箱投递，使用内核提供的 64 位 PID 标识发送者。使用进程邮箱的线程共用一个身份。独立线程邮箱见第 563 节。注册后自动加入 main，退出 main 会取消全部成员关系。服务最多维护 30 个群组，成员受系统进程数上限约束。每个接收者有 8 条待投递消息，邮箱忙时按序重试，队列满时丢弃新消息。

只读目录通过 `PROCESS_REGION_OPEN` 打开，键为 `KOBRA_KEY`。复制目录前后检查序号相同且为偶数，再读取 PID 表和群组成员掩码。用完应关闭映射，最后一个映射释放后同名区域才能重新创建。

## 563. 线程邮箱和 Kobra 线程群发

[进程系统调用](../user/common/process.inc) 增加 33 至 37 号操作。每次创建线程都分配新的 64 位 TID。可以从 PID 和线程槽位查 TID，或反查所属进程与槽位。线程退出后旧 TID 失效。每个线程有一个独立的 128 字节邮箱，满时返回 `-12`，接收缓冲区过小时返回 `-10` 并保留消息。等待 `EVENT_THREAD_MESSAGE` 只检查当前线程。原进程邮箱仍使用操作 6、7 和 `EVENT_MESSAGE`。

[Kobra](../user/common/kobra.inc) 每轮分别读取两个邮箱。线程客户端以 `KOBRA_THREAD_KEY` 打开 8192 字节只读目录，向 `KOBRA_BROKER_TID` 字段里的服务线程发送请求。目录有 11 个进程槽和 44 个线程槽，每组使用 64 位成员掩码。进程和线程可以加入同一群组。原 4096 字节目录继续提供进程视图。

`SYSTEM_THREAD_INFO` 保留 120 字节记录和原有线程索引，成功时在 RDX 返回 TID。Run 输入 `tinfo` 可看到 Thread ID，也可输入 `tinfo <TID>` 精确跟踪某个线程。线程退出后不会切换到同一槽位的新线程。

## 564. Launch、程序启动通知与进程槽分配

[Launch](../user/launch/launch.c) 移植自 Vasiliy Kosenko 的 `programs/system/launch`。在 Run 输入 `launch calendar`，或使用 `/sys/launch`。程序先读 [系统配置](../user/launch/launch.cfg)，然后读可执行文件同目录的 `LAUNCH.CFG`。两个 `[main]` 的 `path` 按顺序拼接，目录之间用分号分隔。无扩展名时先尝试原名，再尝试 `.BIN`。用双引号包住带空格的程序名，其余参数原样转交。每份配置最多 16 KiB。修改 C 源码后运行 `python3 tools/gen-launch.py` 重新生成汇编。

`[debug]` 中的 `debug=console` 使用已连接的终端，`level=1` 输出每个失败的候选路径。`[kobra]` 中的 `use=yes` 启用启动通知。Kobra 已运行且加载成功时向 `launch_reactive` 组发送小端 32 位状态 1 和 64 位主线程 TID。缺少服务不影响启动。系统调用 10 的操作 38 在加载验证成功时返回 PID 和启动时的 TID，支持已快速退出的子程序。

原先 7 个固定菜单槽会让终端、调用方、Kobra、Launch 同时运行时无槽可用。所有启动方式现在共享 11 个进程槽，菜单重复打开时仍按目录项标题指针查找已有窗口。没有增加内核静态进程内存占用。

## 565. CubeText 和原版屏保启动入口

[CubeText](../user/cubetext/cubetext.c) 由 iadn 的 `programs/demos/cubetext` 移植，运行时通过 `/LIB/TINYGL.K64` 绘制六个面。程序内嵌原版 Lrz 的 `logio.bmp`，解码 256×256 的 RLE8 纹理。保留 400×400 窗口、三轴旋转、FPS 和 F 切换全屏，Esc 退出。重新生成汇编用 `python3 tools/gen-tinygl.py --cubetext`。

在 Run 输入 `cubetext @ss` 可预览屏保。屏保直接按当前逻辑分辨率创建渲染缓冲区，隐藏标题和鼠标指针。若系统堆不足以支持全屏，普通窗口模式保留，屏保模式退出。外观设置的可选列表加入 CubeText 和 Newton 分形，默认仍为 Spiral。

[SCRSAVER](../user/scrsaver/scrsaver.asm) 提供原版 `/SYS/@SS` 和 `/SYS/SCRSAVER` 入口。运行时重新读取 `/SETTINGS/SYSTEM.INI` 并重置桌面已有的空闲计时器，随后退出。空闲检查、唤醒和退出后重新计时仍由桌面负责。

## 566. 双 xHCI 输入与 HID 报告表按需分配

[USB 主控制器入口](../kernel/drivers/usb/hosts.inc) 按 PCI 枚举顺序接管前两块 xHCI。每块独立维护 MMIO、DMA 环、设备槽、根端口和 Hub 状态，第一块初始化失败时仍可在第二块使用键鼠。两边共享按键计数，合并修饰键、重复键、多媒体键和指针按钮。驱动清单统计在线控制器及两边的 Hub。串口为每块输出独立的 BDF 与阶段。后续的存储、串口、网络和诊断扩展见 §568–571。

每个 HID 端点可容纳 256 个报告 ID。完整报告表按端点首次使用分配，重新连接时覆盖复用。内核和视频画布共用[分页映射函数](../kernel/mm/resize.inc)，避免把两套完整报告表放进 UEFI 需要连续分配的内核镜像。报告表分配失败时，Boot 接口可退回固定协议，跳过依赖报告表的接口。

[双控制器测试](TESTING.md#xhci-枚举与-usb-键鼠) 在 128 MiB QEMU 中覆盖跨控制器输入、热插拔和首块命令失败。真机鼠标在固件交接时熄灯的原因仍待确认。

## 567. 周期定时器自检的中断窗口

并行启动回归时遇到 IRQ 自检位 3 失败。周期计数达到目标后，等待循环执行 CLI 前仍可能接收下一次中断。运行版在两个精确计数阶段设置目标，处理器保存中断入口证据后，在最后一次时钟中断的返回帧清除 IF。保留原来的 20 次、10 次严格计数和超时检查。桌面运行期间不设置该目标。

## 568. 跨 xHCI 的 USB 存储

[BOT 驱动](../kernel/drivers/usb/mass-storage-bot.inc) 每块主控独立维护四个接口、传输环和待回收的设备槽。两边共用 `/usbhdN` 编号。读写、缓存同步、换卡轮询和错误恢复按逻辑单元记录的主控路由。设备号不会因为第一块主控没有接盘而跳号。

[专项用例](../tests/stage2-desktop/check-usb-storage.py) 把两块盘接在两块主控的同号端口。两盘分别写入后拔掉首盘，检查失效的旧句柄和仍可读的另一盘，再把替换盘接到第二块控制器并复用 `/usbhd0`。宿主侧回读三份 FAT32 镜像。

## 569. 第二组 USB 串口和终端

[SYSTEM_SERIAL](../user/common/serial.inc) 保留 COM5、COM6，第二块主控的 FTDI 使用 COM7，CDC-ACM 使用 COM8。每个设备有独立的队列和控制传输状态。进程退出时按端口释放所有权。[Terminal](../user/terminal/serial-mode.inc) 支持选择到 COM8。FT232 Control Center 在 COM5 缺席时尝试 COM7，COM5 占用时仍提示忙。

QEMU 已验证 COM5 拔插、两块 FTDI 并存时 COM7 的终端收发、流控与重开，以及 FT232 Control Center 从 COM7 的 GPIO 请求失败恢复。CDC-ACM 的控制、通知和传输通过驱动夹具验证，COM8 尚未接入实体设备测试。

## 570. USB 网卡跨控制器切换

两块主控均可绑定 CDC-ECM、CDC-NCM 或 RNDIS。网络栈同一时刻启用一个接口。热插入的第二个 USB 网卡可以待用，当前网卡断开时清理旧连接并重新加载网络配置。同型号网卡使用各自的操作表识别归属，备用设备的链路变化和移除不会清除活动接口。

[网络用例](../tests/stage2-desktop/check-network.py) 在 QEMU 验证 RNDIS 和 CDC-ECM 的持续收发、Ping 和跨控制器换卡。两个 RNDIS 接口还验证了拔掉备用设备后继续通信、拔掉活动设备后使用备用设备的 MAC 回应 ARP。CDC-NCM 使用 UEFI 夹具检查 NTB16 与通知恢复。

## 571. 两块控制器的桌面诊断

`K64_USB_DIAG=1` 下按 PCI 地址分别显示两组端口电源、连接、HID 与唤醒数据。单控制器保留原来的三行。在没有串口输出的真机上，拍下冷启动和重新插入鼠标后的两张完整状态图，即可对照各组变化。字段说明与启动命令见[测试文档](TESTING.md#xhci-枚举与-usb-键鼠)。

## 572. Socket debugger 与套接字快照

[Socket debugger](../user/socketdbg/socketdbg.asm) 对照[原版](../../kolibrios/programs/network/socketdbg/socketdbg.asm)移植。在 Run 输入 `socketdbg`，或执行 `/SYS/NETWORK/SOCKETDBG`。每 50 个时钟节拍刷新一次，显示原来的 Socket、PID、state 三个数值，并补充协议和本地端口。按 PgUp、PgDn、Home 或 End 翻页，按 Esc 或点关闭退出。

[只读系统调用 129](../user/common/network.inc) 将当前 UDP 和 TCP 表导出成 16 字节记录。编号仅用于观察，关闭后可能复用。状态使用原生 UDP 发送状态与 TCP 连接状态。已脱离进程的连接显示 PID 0。列表不含独立的 TIME_WAIT 缓存、内核指针、数据包或可操作的连接句柄。缓冲区不足时返回 -10，不能写入时返回地址错误，均不做部分复制。

## 573. Backy 时间戳备份

[Backy](../user/backy/backy.asm) 沿用[原版工具](../../kolibrios/programs/develop/backy/Backy.c)的命名规则。运行 `backy /docs/demo.txt` 在源目录创建 `demo.txt_YYYY.MM.DD_HH.MM.SS.bak`。也可用 `backy "/docs/long note.txt" -o "/my copies/"` 选择已存在的目标目录。原版路径为 `/SYS/DEVELOP/BACKY`。

裸文件名从启动卷根目录解析。复制使用系统的文件复制操作，同一秒同名备份已存在时保留旧文件并报告失败。成功返回 0，参数错误返回 1，时钟或文件操作失败返回 13。[联合测试](TESTING.md#qemu-backy-和-socket-debugger) 覆盖备份内容、套接字列表与进程退出清理。

## 574. Obj2Def 与原生库导出表

[Obj2Def](../user/obj2def/obj2def.c) 沿用[原版](../../kolibrios/programs/develop/obj2def/main.c)的命令行和 DEF 文本格式。运行 `obj2def -v /lib/unicode.k64 /demo.obj`，在输入文件所在目录生成同名的 `.def`。支持引号路径、多文件、帮助和详细日志。原生库由内核打开并按序号枚举已命名的导出。AMD64 COFF 通过 `EXPORTS` 或 `_EXPORTS` 定位表，每项为名称指针和值两个 64 位字段，末尾为一对零。名称通过 ADDR64 重定位解析，允许零加数。

COFF 输入上限 1 MiB，最多 4096 项，DEF 最多 256 KiB。解析完成后才写出文件。拒绝 i386 对象、越界的节和符号引用以及无终止项的导出表。

## 575. Clink 合并 AMD64 COFF 对象

[Clink](../user/clink/clink.c) 对照[原版](../../kolibrios/programs/develop/clink/main.c)实现。运行 `clink -o /combined.obj /first.obj /second.obj`，省略 `-o` 时输出 `a.out.obj`。合并同名节时保留对齐，调整符号值和重定位，按名称解析跨文件外部符号，保留未解析引用，拒绝重复外部定义。输出仍是可重定位对象。含导出表的结果可以交给 Obj2Def。

当前最多合并 256 个输入文件，总计 768 KiB，输出缓冲区 768 KiB，最多 1024 个输入节、256 个输出节、16384 条输入符号记录。弱外部符号、COMDAT 和扩展重定位的处理见 §576。

两项工具安装于 `/PROGRAMS` 和 `/SYS/DEVELOP`。修改 C 源码或[共享头文件](../user/common/coff-tools.h)后运行 `python3 tools/gen-coff-tools.py` 更新两个 core.inc。常规构建由 fasm2 汇编，使用[共享终端入口](../user/common/coff-entry.inc)。

## 576. Clink 弱符号、COMDAT 和大重定位表

[Clink](../user/clink/clink.c) 先分配强定义，再分配弱外部符号和未定义引用。弱符号保留 COFF 搜索策略，按合并后的符号表重写回退索引。重复声明需指向同一回退符号，拒绝循环和指向辅助记录的索引。

合并前按外部符号名选择 COMDAT，支持 NODUPLICATES、ANY、SAME_SIZE、EXACT_MATCH、ASSOCIATIVE、LARGEST 和 NEWEST。关联节跟随主节，保留的 COMDAT 仍有独立节头。其他节对被丢弃的同名外部定义的引用改指保留项。EXACT_MATCH 要求内容、重定位位置和类型一致，且目标可映射到同一输出符号。引用不同对象私有局部符号的等价代码可能被拒绝。NEWEST 再链接时使用输出文件统一的时间戳。

[共享 COFF 读取代码](../user/common/coff-tools.h) 区分普通 65535 条记录与带溢出标志的扩展表，检查计数记录和文件边界。合并后超过 65535 条时由 Clink 重新生成扩展表头。专项用例在 QEMU 内合并两份各 32768 条记录的对象，并把结果再次链接后逐字节比较。

## 577. USB 2.0 Hub 下游端口供电恢复与诊断

[Hub 初始化](../kernel/drivers/usb/xhci-hub.inc) 读取端口供电方式和稳定时间。[运行时轮询](../kernel/drivers/usb/xhci-hub-runtime.inc) 只对声明独立开关的 Hub 启用掉电恢复。连续两次完整采样都没有 PORT_POWER 时，驱动先撤销已登记的下游设备，再次确认掉电后发送一次 SET_FEATURE(PORT_POWER)。未绑定的端口在第二次采样时即可申请恢复。收到成功完成事件后等待 Hub 指定的稳定时间和 100 ms 去抖，再根据连接状态重新枚举。每次 Hub 接入，每个端口最多额外请求一次。观察到过流或过流变化的端口禁止自动补电。整组开关的 Hub 保持原有策略。

USB-only 诊断桌面新增每块主控的 Hub 下游供电、连接、过流和恢复尝试掩码。[专项测试](TESTING.md#usb-20-hub) 通过 QEMU 模拟状态采样，实际执行 Hub 控制传输、设备槽回收、鼠标重连和键盘输入。另用 USB-only 镜像验证第二块主控上热插拔的诊断显示。尚未在 NEC i3-9100T 真机确认熄灯原因。直连根端口的鼠标不经过此恢复流程。

## 578. 根端口接管时的快速重连与 HID 诊断

[事件分派](../kernel/drivers/usb/xhci-hid.inc) 对已扫描的根端口保留启动期间收到的连接或过流变化。同步枚举中收到的变化也延后处理，等当前请求结束再回收设备。[桌面轮询](../kernel/drivers/usb/xhci-root-runtime.inc) 同时核对端口电平和 PORTSC 变化位。快速拔插时，即使连接位始终为 1，也可以撤销旧设备，等待 Disable Slot 完成和至少 100 ms 去抖后重新枚举。空端口遗留的启动变化位只做确认。

[根端口供电](../kernel/drivers/usb/xhci-enumeration.inc) 在固件交接前、主控复位前后保留采样到的过流和过流变化记录，禁止驱动自动给这些端口补电。复位及确认变化时保留唤醒设置。

USB-only 版增加 [HID 端口掩码](TESTING.md#xhci-枚举与-usb-键鼠)。通过同一根端口的连接、启用、指针接口及输入报告状态，可以区分设备在哪一步失去响应。QEMU 夹具覆盖启动重连、变化事件丢失和复位前过流。NEC 真机的鼠标熄灯仍需实测。

## 579. Calendar 日期、时间与语言

[Calendar](../user/calendar/calendar.asm) 支持 Tab 切换焦点、月份下拉框、Ctrl+F1 至 F12 选择月份和年份输入。切换年月时，超出当月的日期自动回退到月末。启动时按系统配置选择英语、芬兰语、德语、俄语、法语、爱沙尼亚语、西班牙语或意大利语，调整月份、星期、控件文字和每周起始日。窗口仍沿用 64 位版布局。

浏览范围为 1 至 9999 年，写入 RTC 限制为 1900 至 2199 年。日期和时间均需确认后写入。系统调用 `SYSTEM_RTC_SET` 新增 `RTC_KEEP_TIME`（R10=2，RSI 为日期，RDX=0），仅更新日期字段，避免用界面显示的旧时间覆盖当前时分秒。

[QEMU 专项用例](TESTING.md#qemu-calendar-和-processes) 已覆盖英语和俄语、日期与时间独立写入、取消与范围检查。其他六种语言仅核对了字符串数量。

## 580. Marble Match 3 和 C 代码对齐

原版游戏中心的 MarbleMatch 入口现在启动 [Marble Match 3](../user/marble/marble.asm)。从 Roman Shuvalov 的 `programs/games/marblematch3` 提取棋盘、计时、消除、连锁、程序化纹理、字体及音效代码。用 `python3 tools/gen-marble.py` 从相邻的 32 位源码树重新生成 x86-64 汇编。普通构建直接用 fasm2 汇编已生成的代码。

[平台接口](../user/marble/platform.c) 使用原生 512×512 窗口和进程私有堆，在 25 Hz 逻辑循环中混合原版 16 kHz 单声道音效并送到 48 kHz PCM 接口。最高分按原版四字节小端整数格式保存至 FAT32 根目录的 `/MARBLE.DAT`。当前使用英文素材，标题栏未显示原版动态帧率。菜单点击开始，依次点击相邻两颗球交换。Esc 返回菜单，再按一次退出。

[转换器](../tools/native_fasm.py) 现在为可执行节的 `.p2align` 保留填充值，缺省用 x86 NOP。此前顺序执行到优化循环前的零填充会触发缺页异常。修复后检查了原故障地址的机器码，并在 QEMU 验证优化版本的交互、AC97 音频输出、整局计时和 FAT32 最高分存档。详见[专项测试](TESTING.md#marble-match-3)。

## 581. USB 鼠标按键数组及多键无冲键盘

[HID 报告解析器](../kernel/drivers/usb/hid-pointer.c) 按描述符顺序保留交错的单个 Usage 和多段 Usage Minimum/Maximum，连续用法合并，每组最多保存 32 段。指针按键支持位图和数组选择值，含非零起点、带符号选择值及跨字节字段。同一鼠标的不同报告 ID 分别保留按键，只有最后一个来源释放时才向桌面报告松键。笔和触摸继续在同一集合内合并坐标和开关。

[xHCI 协议选择](../kernel/drivers/usb/xhci-hid.inc) 对独立 Boot 键盘检查报告布局。覆盖八个修饰键、回车和空格，并能用位图或超过六槽的数组表示 A 至 Z 时，优先请求 Report 模式。普通六键键盘继续走 Boot，组合键鼠保留报告模式。请求被拒后沿用原有的端点恢复和协议回退流程。

[测试](TESTING.md#xhci-枚举与-usb-键鼠) 包含多报告按键交叠、八键同时输入、热拔插和 STALL 回退。模拟报告不能确认 NEC 实机进入桌面后鼠标熄灯的原因。

## 582. 串口 BREAK 与 FTDI 控制

[串口接口](../user/common/serial.inc) 增加 BREAK 控制。16550 使用线路控制寄存器，FTDI 保留当前数据位、校验和停止位，CDC-ACM 使用 SEND_BREAK。USB 设备拒绝可选请求时向应用返回错误。关闭端口时驱动释放已启用的 BREAK。

[FTDI 驱动](../kernel/drivers/usb/ftdi-serial.inc) 增加 1–255 毫秒延迟读写、事件字符、错误字符替换和分方向清空收发队列。每次清理只撤销指定方向的在途传输，停止端点并重新设置出队指针后再复用缓冲区。关闭端口时撤销当前应用启用的字符设置。FT232AM 不支持延迟调节。

[FT232 Control Center](../user/ft232cc/ft232cc.asm) 可在 COM5 和 COM7 之间切换并读回设备延迟。[Terminal](../user/terminal/serial-mode.inc) 分端口记住本次会话的延迟选择，默认 Keep 保留设备值。连接后 F5 清接收队列，F6 清发送队列，F7 切换 BREAK。发送受阻时仍可操作，按 Esc 等待发送完成，FTDI 可用 F6 丢弃未发送的数据。

已补充[串口用例](TESTING.md#原生串口)。本批新增的队列清理、字符设置、BREAK 和 Terminal 交互待集中回归，真机线路行为待验证。

## 583. FindNumbers 和 FoxHunt

参照原版 `programs/games/FindNumbers/FindNumbers.c--` 与 `programs/games/foxhunt/foxhunt.c` 用 fasm2 编写原生 64 位程序。两款游戏沿用原版 6×9 字库，通过 Win+R 输入程序名启动，保留默认游戏中心的条目和顺序。自定义 `games.ini` 可使用 `games/numbers` 和 `games/foxhunt`。

- [numbers](../user/numbers/numbers.asm) 保留原安装路径 `/SYS/GAMES/NUMBERS`，按系统语言选择原版俄语或英语界面。按顺序点击 10 到 90，每次只清除选中的数字并更新计数，F2 或 Anew 重新洗牌。
- [foxhunt](../user/foxhunt/foxhunt.asm) 在 8×8 棋盘上放置四只狐狸。左键切换视线提示，右键标记或取消。行、列和两条对角线共用的中心只计一次。第四个标记落下后结算，猜错时显示真实位置。除原有 New 按钮外也支持 F2。

两款程序已列入构建和桌面文件清单。[桌面交互用例](TESTING.md#一次构建批量验证桌面应用) 待集中回归。

## 584. 同一 HID 报告中的多组指针输入

[HID 解析器](../kernel/drivers/usb/hid-pointer.c) 为同一报告中的各指针应用集合分别记录字段、按键和触点状态。保留 256 个报告索引，每个端点另有 32 个共享报告的布局槽。键盘、多媒体键和指针共用报告的位偏移，收到完整包后才更新各组状态。端点恢复时一起清除所有按下状态。

相对位移和滚轮先合并再交给桌面。绝对指针按下时优先，多个触屏集合同时按下时按描述符顺序选取主触点。桌面仍只接收一个指针，未实现多点手势。

宿主侧 HID 用例已通过 AddressSanitizer 和 UndefinedBehaviorSanitizer 检查，生成的汇编已随内核在临时目录编译通过。[组合键鼠用例](TESTING.md#xhci-枚举与-usb-键鼠) 待集中回归。此次修改处理报告解析，不涉及端口供电，NEC 真机鼠标熄灯仍需复测。

## 585. USB 挂起唤醒超时与按键释放

[xHCI 根端口](../kernel/drivers/usb/xhci-root-resume.inc) 对已经发布的设备检查挂起状态，覆盖空集线器和仅提供批量传输的设备。USB 2.0 保持 Resume 至少 20 毫秒，随后请求 U0。请求后至少 500 毫秒仍报告 U3 或 Resume 时，释放对应分支的按键、重复输入、鼠标按钮和触点。诊断桌面 `HID1` 和 `HID2` 行的 `T` 掩码保留前 32 个根端口的唤醒超时记录。

[集线器下游](../kernel/drivers/usb/xhci-hub-runtime.inc) 从 CLEAR_FEATURE(PORT_SUSPEND) 成功完成开始计时，只使用完整的端口状态回复确认超时。根端口和下游端口都按设备路径匹配，只有故障端口直接连接 USB 2.0 HID 设备时才安排重新枚举。该重试与端口禁用恢复共用每次连接一次的额度，等旧设备槽释放后再绑定。不会为唤醒超时切断端口供电或重置上游集线器。

已补充[根端口和集线器用例](TESTING.md#xhci-枚举与-usb-键鼠)，运行验证留至集中回归。此次修改针对仍报告供电、连接且启用的挂起端口，NEC 实机鼠标熄灯原因仍待确认。

## 586. 多页剪贴板、历史变更事件与编辑器联动

[剪贴板](../kernel/app/clipboard.inc) 的文本和原始字节沿用图像的分页存储，单项上限统一为 8 MiB，历史最多 1024 项，实际容量受空闲物理页限制。旧的进程消息接口和命令行粘贴仍保留各自的长度限制。

新增 `SYSTEM_CLIP_SNAPSHOT`（130）。RSI 指定索引，RDX 和 R10 指定缓冲区和容量，R8 指定历史版本，R9 为 -1 时整项读取，否则按字节偏移分段读取。版本失效返回 -12，保持目标缓冲区原样。`EVENT_CLIPBOARD`（16384）按线程合并历史变化，只有返回该事件时才确认版本。[查看器](../user/clipview/clipview.asm) 改为等待通知，取消每秒四次的定时轮询。

Tinypad 每个标签页可编辑 64 KiB 文本。查看器的 F4 将超过 64 KiB、至多 320 KiB 的文本传给 CEdit，按未保存的新文档打开。更大的文本可分页预览。CEdit 改用约 4.1 MiB 私有堆空间，四个标签页均可撤销一次完整文档替换。HEED 复用候选缓冲区粘贴，最多 512 KiB。

已用本地 fasm2 临时汇编内核、原生探针和六个应用，相关 QEMU 用例留待集中回归，未刷新启动镜像。

## 587. 剪贴板文本编码与跨编辑器转换

原版 Tinypad 在剪贴板文本头里写入 CP866 标识。64 位系统沿用同一组编码编号，UTF-8 为 0，CP866 为 1，Windows-1251 为 2。[内核](../kernel/app/clipboard.inc) 在原有历史槽中保存标识，`SYSTEM_CLIP_PUSH_TEXT`（131）通过 R10 指定编码，`SYSTEM_CLIP_SNAPSHOT` 成功后通过 R9 返回标识。原有普通文本写入默认 UTF-8，整项和分段读取仍返回原始字节。

[共享转换代码](../user/common/clipboard-text.inc) 按目标应用转换文本。Tinypad 使用 CP866，CEdit 按活动文档选择 CP866 或 UTF-8，Run 和 Terminal 使用 UTF-8。转换超出容量或字符无法表示时拒绝粘贴，保留原选区。查看器显示编码，文本预览使用 Unicode 字库，十六进制视图保留原字节。F4 按大小选择编辑器，F5 可直接交给 CEdit。

本地 fasm2 临时汇编通过，宿主机的 1037 组转换用例通过。原生系统调用和跨进程编辑器用例尚待集中回归，启动镜像未刷新。

## 588. Tinypad 编辑选项和原生 FASM 编译运行

[Tinypad](../user/tinypad/tinypad.asm) 的 Tab 补空格到下一个 8 列制表位，打开文件和粘贴时按当前列展开制表符。展开后超过 64 KiB 会拒绝操作并保留原文。Enter 默认沿用缩进，Ctrl+Page Up 和 Ctrl+Page Down 跳到文档首尾，配合 Shift 可扩展选区。

F6 或点击右下角 Options 打开[编辑选项](../user/tinypad/options.inc)。按 1 至 4 或点击对应选项切换自动缩进、自动补齐括号、行号、保存时压缩空格。设置按原版键名写入 `/SETTINGS/TINYPAD.INI` 的 `[options]` 节，写入失败时保留本窗口的选择并提示。行号与光标、鼠标选区和缩放共享正文位置。开启[保存优化](../user/tinypad/indent.inc)后，在引号及分号注释之外，将到达制表位的连续空格压缩为制表符。

[Ctrl+F9 和 F9](../user/tinypad/build-source.inc) 调用 [FASM](../user/fasm/frontend.c) 编译当前文件。未命名时先另存，已修改时先保存。Ctrl+F9 停在编译结果，F9 只在本次编译成功且输出具有 K64APP01 头时启动。编译器接受 `--build 路径` 和 `--run 路径`，路径中可有空格。保留普通路径参数的编译行为。再次编译前需关闭上次从该窗口启动的 FASM。原版 F10 调试运行尚未移植。

已重新生成 FASM 的原生界面汇编，两个应用均通过本地 fasm2 临时汇编。已补充 QEMU 操作用例，留至集中回归，未刷新启动镜像。

## 589. Tinypad 编码菜单和 KOI8-R 剪贴板

[Tinypad 编码菜单](../user/tinypad/recode.inc) 按原版 Encoding 菜单的顺序提供 CP866、Windows-1251 和 KOI8-R 之间的六种转换。按 F7 或点击 Encoding 后，通过数字 1 至 6 或鼠标指定源编码和目标编码。转换前检查整篇文本，无法表示任一字符时保留文档和选区。打开文件时也能用 F7 选择读取编码，默认 CP866，不猜测文件编码。

各标签独立保存编码，打字、查找替换、复制粘贴和另存沿用当前标签的设置。正文优先使用 CP866 字库，缺失字符在普通和放大显示时都尝试 Unicode 字库，两套字库都未覆盖的字符显示问号但保留文件字节。

剪贴板增加 KOI8-R 标识 3。查看器可预览并传给编辑器，Run、Terminal 和 CEdit 共用[编码转换](../user/common/clipboard-text.inc)。本地 fasm2 已临时汇编内核、原生探针和六个应用，宿主机 4618 组转换检查通过。QEMU 操作用例留待集中回归，未更新启动镜像。

## 590. Files 与 Classic KFM 跨窗口复制和移动

两个文件管理器使用同一份[文件列表](../user/common/file-transfer.h)。Ctrl+C 复制，Ctrl+X 剪切，Ctrl+V 在当前目录预览并确认，Esc 取消。支持当前项和多选项，包含长文件名和目录。列表由系统剪贴板持有，关闭源窗口后仍可使用。剪贴板查看器显示操作、数量和源目录摘要。

文件列表单独使用剪贴板类型 3，保存介质代次、目录、名称、大小、属性和修改时间，每份列表最多 1 MiB。文件内容在确认时读取。粘贴前整批检查源信息和目标重名，确认时再检查剪贴板版本和介质代次。写入过程中若遇到错误，报告已完成数量，不回滚已经完成的项目。成功移动后用 `SYSTEM_CLIP_POP_AT`（132）按版本移除本次记录，期间剪贴板有变化则保留新内容。

内核、原生探针和相关应用已临时汇编，宿主机文件列表用例通过地址和未定义行为检查。跨窗口 QEMU 操作待集中回归，启动镜像未更新。

## 591. fNav 共享文件剪贴板和长路径

fNav 的 Ctrl+C、Ctrl+X、Ctrl+V 与 Files、Classic KFM 共用系统文件列表。粘贴前显示操作、项目数、源目录和首项，Enter 或鼠标确认，Esc 取消。介质变化时关闭确认框。

fNav 和 KFM 改用 1024 字节目录记录，文件路径缓冲区扩大到 4096 字节（含结尾零）。KFM 的双栏数据移到私有堆，递归统计按深度复用路径缓冲区。Open 和公共文件关联按完整文档路径查找后缀。Tinypad 可接收并保存长路径，其他编辑器和查看器仍各有参数限制。

相关应用已在临时目录汇编。新增的跨进程粘贴、长文件名编辑和落盘检查待集中跑 QEMU，未重新生成启动镜像。

## 592. 图片、文档和 ZIP 应用接收长路径

KIV、zSea、ANIMAGE、CEdit、FB2Read 和 RtfRead 支持一页启动参数。KIV 和 zSea 浏览相邻图片时读取完整 UTF-8 目录记录。ANIMAGE、CEdit、FB2Read 和 RtfRead 使用 Files 的管道选择器，返回路径上限为 4095 字节。CEdit 分开限制搜索词和文件路径长度。KIV、CEdit、RtfRead 和 Unz 的长路径显示保留末尾的完整字符。

Unz 按中央目录实际条目数分配私有堆，保留 2048 项上限。原始名称、解码名称及目标路径各允许 4095 字节。若默认目标目录超长则停止提取。Unz 已接入桌面批量测试，沿用同一构建的文件快照。

七个应用均已临时汇编。新增用例尚未在 QEMU 执行，启动镜像保持不变。此处的长路径支持仅覆盖上述入口，壁纸 INI 参数等仍有独立长度限制。

## 593. WebView 本地地址、历史记录和剪贴板

WebView 的地址栏、Files 打开对话框、标签页历史和本地路径可容纳 4095 字节。历史记录移入私有堆，内部历史页面为 HTML 转义单独预留空间。外部 HTML 和 DOCX 正文上限仍为 256 KiB。传给 Unz 的命令行还需要容纳选项、输出目录和引号，超过一页时取消并清理临时目录。DL 的地址上限仍为 2047 字节。

本地网页和图片共用路径解析，支持相对目录、百分号转义、查询串及片段。按原名查得到的含百分号或井号的文件优先。地址栏按 UTF-8 字符移动光标、删除和滚动。Ctrl+L 或 F6 聚焦并全选，Ctrl+A 重新全选，Ctrl+C 和 Ctrl+X 操作所选地址，Ctrl+V 在光标位置插入或替换全选内容。WebView 与 Run、RunOD 共用剪贴板快照和文本转码逻辑，拒绝超长地址时保留原输入。

相关应用已临时汇编。新增的文件选择、跨目录图片、长地址剪贴板和 DOCX 组合操作待集中跑 QEMU，未更新启动镜像。

## 594. DL 和 HTTPGet 的长地址与下载文件名

WebView 交给 DL 的链接、DL 和 HTTPGet 的地址栏均可容纳 4095 字节。通过命令行启动时，选项、分隔符、URL 和显式保存路径合计最多 4095 字节。两个下载器通过文件对话框选择长目录，输入框按 UTF-8 字符移动、滚动和定位，支持 Ctrl+A 全选高亮、Ctrl+C 复制、Ctrl+X 剪切和 Ctrl+V 粘贴。

DL 优先使用显式路径。自动命名依次尝试响应头中的 UTF-8 `filename*`、ASCII `filename`、URL 末段和 `index.html`。百分号解码后检查 UTF-8、路径分隔符、FAT32 非法字符及 255 个 UTF-16 码元的上限。重名时依次加 `1_` 到 `9_`，必要时从原名开头按完整字符让出编号空间。HTTPGet 保留用户确认的保存路径。

WebView、DL、HTTPGet 已临时汇编，宿主直接执行文件名解析和重名处理代码的 106 组用例通过。长链接、剪贴板操作及 FAT32 保存用例待集中跑 QEMU，未更新启动镜像。

## 595. WebView 和下载器的可选 HTTP 代理

按原版 CMM 浏览器和下载器的 `proxy_address` 约定，WebView、DL 和 HTTPGet 在启动时读取 `/SETTINGS/APP.INI`。默认不启用，也没有预置第三方服务。如需使用，请把示例中的地址换成自己信任且支持 `site` 参数的服务，然后重启应用。

```ini
[WebView]
proxy_address=http://relay.example/get?site=
```

**这条链路没有端到端 TLS。** 系统到代理使用明文 HTTP，代理能读取和修改请求与响应。请勿用它传输账号、令牌或其他敏感内容。原生 TLS 和证书校验仍待实现。

普通 HTTP 直接访问。启用代理后 HTTPS 页面、图片和下载共用请求构造逻辑，界面显示 `HTTP proxy`。代理参数中的百分号、与号和加号转义一次，井号片段保留在客户端。地址栏、历史、相对链接、跳转和默认文件名使用目标网址。未配置代理时拒绝 HTTPS 请求。

三个应用临时汇编通过，宿主对原生请求构造和链接解析的检查已通过。DL 的模拟代理下载用例已编写，待集中跑 QEMU。未更新镜像。

## 596. WebView 地址栏搜索、应用设置与加载进度

主菜单的 Settings 和 Ctrl+E 通过 CEdit 打开可写的 `/SETTINGS/APP.INI`。重启应用后读取 `[WebView]` 下的 `search_engine`、`show_images`、`show_css` 和 `proxy_address`。F11 仍可在本次会话切换图片显示。关闭 CSS 后保留 HTML 自身的排版属性。

地址栏输入关键词回车即可搜索。Ctrl+Enter 强制搜索输入内容，普通回车保留显式协议、本地路径、域名和带端口的主机地址。空格变为加号，其他保留符号和 UTF-8 字节按百分号编码。超长时保留输入并显示提示。引擎留空时禁用搜索。默认采用原版源码的 DuckDuckGo Lite HTTPS 前缀，未配置代理时会提示 HTTPS 不可用。加载进度条在地址栏底部，页面占前 30%，图片队列占后 70%。

## 597. WebView 图片来源与显示尺寸

图片读取增加 `data-lazy-src`、`data-original`、`srcset` 和 `data-srcset`，优先使用懒加载地址和普通来源，再取候选列表第一项，最后回退到内嵌数据。对于 `photo.jpg.webp` 等双后缀，尝试对应的 JPEG、PNG 或 GIF，保留查询参数。不包含独立 WebP 或 SVG 解码器。

HTML 宽度支持像素和相对于内容区的百分比，高度支持像素。内联 CSS 的 `width`、`height` 和 `max-width` 可调整实际显示区域。只给一边时保持宽高比，超出列宽时一起缩小。链接命中区域与图片共用显示尺寸。

以上改动已临时汇编。宿主原生请求、设置和搜索用例通过。设置编辑、页面加载进度、图片显示及镜像内配置文件可写性待集中回归，未更新镜像。

## 598. WebView 正文选取、复制和页内查找

按原版浏览器 `engine/hit.h` 的文本范围和查找行为，64 位版使用排版记录定位字符边界。正文可向两个方向拖选，越过正文上下边缘时在窗口内滚动。链接在同一目标上松开鼠标时打开，拖出文本选区后取消跳转。Ctrl+A 全选，Ctrl+C 或右键 Copy 复制，Esc 清除选区。按显示行插入换行、把不可断空格转为普通空格，忽略分隔线和内部图标。复制时按选区临时扩展进程堆，发布 UTF-8 剪贴板项后释放。

Ctrl+F 打开查找栏，支持单行输入、光标移动、全选和剪贴板操作。实时高亮当前与其他匹配项，显示序号和总数，Enter 或 F3 前进，配合 Shift 反向循环。查找栏也可点击 Prev、Next 和 X。英文和俄文字母忽略大小写，查找词最多 63 字节，最多记录 500 个匹配项，不跨显示行。切换页面清除旧选区和查找结果。拖选时延迟图片重排，重排后重新计算查找位置。

WebView 临时汇编通过。宿主直接执行文本定位、UTF-8 输出与查找代码，覆盖 5 万条排版记录和匹配项上限。鼠标、链接与剪贴板的桌面联动用例待集中跑 QEMU，未更新启动镜像。

## 599. WebView 表单控件和 HTTP 提交

WebView 按原版 CMM 浏览器的表单行为实现文本、密码、复选、单选、隐藏字段、提交和重置按钮。单选列表点击后循环到下一个可用选项。文本框支持光标定位、UTF-8 剪贴板、Tab 与 Shift+Tab 切换、Esc 移出焦点和 Enter 提交。图片到达造成页面重排时，按标签位置保留编辑值。密码框显示掩码并关闭复制和剪切。只读字段保留提交值。Tab 和 Shift+Tab 可在可用控件间移动，空格或 Enter 操作按钮和选项，上下键循环切换列表，Ctrl+Tab 切换浏览器标签页。

提交时只收集当前表单的具名有效字段，忽略禁用项、未选中项及其他提交按钮。支持 `formaction` 和 `formmethod`。GET 替换目标原有查询，直接 HTTP POST 保留查询，将字段按 UTF-8 编成 `application/x-www-form-urlencoded` 请求体。301、302、303 转 GET，307、308 仅向同协议、同主机、同端口重发 POST。历史不保存请求体。只支持 GET 的代理和本地页面使用查询参数回退，含具名密码字段时拒绝该回退和 GET。

直接 HTTP POST 仍为明文，不能安全传输真实密码。每页最多 32 个控件，字段名和值各最多 255 字节，编码后的请求体最多 4095 字节。超限时取消提交。`textarea` 当前仅支持单行编辑，多选列表、文件上传和脚本表单尚未实现。

宿主用实际汇编代码检查表单解析、字段过滤、请求字节和重定向。桌面鼠标、键盘和回环服务用例已补，待集中跑 QEMU。未更新镜像。

## 600. WebView 会话 Cookie

参照 32 位 CMM 浏览器的 `cookies.h`，同一 WebView 进程内的标签页共用 16 KiB 存储区，关闭进程即丢弃。直连 HTTP 页面、图片和表单按小写主机名和实际端口匹配 Cookie，名称区分大小写。同名覆盖、空值删除，重定向时针对新地址重新生成请求头。单次 Cookie 请求头最多 4096 字节，只写完整键值对。存储空间不足时保留旧值。

当前不按 Domain 扩大范围，也不处理 Path、Expires 或 Max-Age。忽略 Secure 和临时 1xx 响应的 Cookie。HTTPS 代理既不读取也不写入会话，HTTPGet 和 DL 不启用此功能。直接 HTTP 请求仍为明文。

宿主用真实 HTTP 解析器逐字节接收响应并检查下一次请求，覆盖同名更新、删除、端口隔离、代理隔离和容量边界。桌面回环服务已增加两次 POST 和最终 GET 的会话检查，待集中回归。

## 601. WebView 可选 SVG、SVGZ 和 WebP 图片转换

移植 32 位 WebView 的 `image_converter` 请求逻辑。可在 `/SETTINGS/APP.INI` 的 `[WebView]` 中指定兼容 wsrv 参数的 HTTP 服务前缀，例如 `image_converter=http://images.example/get?url=`。重启 WebView 后生效。转换服务会收到图片地址和查询参数，因此 64 位版默认留空，不预设第三方服务。请求不携带会话 Cookie，也不接收转换服务的 Cookie。图片地址的片段不会外发。

远程图片先按文档编码处理字符引用，解析绝对地址，再识别扩展名。`photo.jpg.webp` 等仍优先尝试原图。SVG 和 SVGZ 请求 PNG，两边尺寸明确时加 `fit=inside`，布局保留返回图的比例。WebP 请求 JPEG。宽度受当前内容区和 CSS 最大宽度限制。转换后的 URL 超过 4095 字节时跳过。文件系统路径和内嵌图片不会交给转换服务。尚无原生 SVG 和 WebP 解码。

宿主检查覆盖请求字节、HTML 实体、尺寸参数、混合大小写后缀和长度边界。桌面测试新增本地转换服务，实际绘制和 Cookie 隔离待 QEMU 集中回归。

## 602. WebView 的 HTML 基础地址与自动跳转

按 32 位 WebView 的 `page_base()` 和 `EventMetaRefresh()` 实现。文档选定编码后先识别第一条 `<base>`，解析相对地址时使用重定向后的文档地址。链接、框架入口、图片和显式表单动作共用基础地址，即使标签出现在基础地址之前也生效。地址栏、历史记录、查看源码和空表单动作保留实际文档地址。链接和图片属性按文档编码解码字符引用。HTTP 主机和端口校验与下载器共用。

`<meta http-equiv="refresh">` 指定的跳转按原版规则处理，0 至 10 秒直接跳转，更长的延时留在当前页。相同目标不刷新，每次导航最多跟随五次，跳转替换当前历史项。查看源码、纯文本、DOCX 和内部历史页不执行跳转。手动切换编码或图片到达触发的重新排版也不会再次跳转。当前不执行脚本导航。

宿主测试使用真实的 HTML 解析和地址解析代码，检查本地与网络路径、首个基础地址、注释和脚本中的伪标签、表单动作、跳转条件和限制。桌面用例已增加图片加载、地址栏、链接点击和跳转后回退，待集中运行。

## 603. WebView 页内样式表与选择器

参考 32 位 WebView 的 `engine/style.h`，文档预扫描时收集 `<style>`，后置的规则也能影响前面的内容。支持无 media 属性、空值、screen 和 all。排版时匹配标签、通配符、类、ID、复合选择器、逗号分组、后代和直接子元素。相同优先级按书写顺序生效，行内样式覆盖普通样式表声明，`!important` 声明单独按优先级处理。重复查询同一标签会复用匹配结果，类和 ID 也按属性位置缓存。

文字样式包括前景色、背景色、粗体、斜体、对齐、空白和文字装饰。图片沿用同一套规则计算宽高与最大宽度，后续声明可放宽限制或用 `none` 取消最大宽度。`display:none` 和 HTML 的 `hidden` 隐藏受支持的元素，隐藏区域的具名表单字段仍可提交。`show_css=0` 关闭样式表和行内 CSS。

每页最多收集 32 KiB 去除注释后的样式文本和 256 个选择器，单个选择器最多 255 字节。祖先关系来自排版栈，未建立完整 DOM。复杂伪类、属性选择器、外部样式表和媒体查询尚未移植。宿主检查覆盖优先级、隐藏区域、表单提交、图片尺寸和容量边界。桌面像素用例已补，待集中回归。

## 604. WebView 外部样式表和媒体查询

参考 32 位 WebView 的 `style_link_sheet`、`style_load_sheet` 和 `css_media_applies`。文档预扫描收集 `<link rel="stylesheet">`，确定基础地址后再解析路径。首次排版前读取本地文件。远程样式表复用浏览器的 HTTP 连接和接收缓冲区，排在远程图片之前。收到新规则后重新排版，更新图片请求队列，清除被隐藏控件的焦点。单个样式表失败时继续处理后续资源，重定向不改动文档地址和历史记录。

每页最多接收 16 个样式表链接。相同的 href 文本共用一次读取，在各自的文档位置参与层叠。按选择器优先级和原始标签位置排序，避免异步到达的样式表覆盖同级的后置规则。单个外部文件最多 1 MiB，页内与外部规则共用 32 KiB 样式文本和 256 个选择器的限制。禁用 CSS 时不加载外部样式表。

`<link>`、`<style>` 的 media 属性和最多八层 `@media` 规则使用浏览器内容区的宽高。支持 screen、all、only、not、and、逗号分组、宽高上下限和范围比较、浅色偏好。按原版取数值的整数部分，em 与 rem 按 16 像素计算。暂不支持 `@import`、跨页面样式表缓存和完整的媒体查询语法。

宿主已核对链接筛选、基础地址、重复引用、外部与页内规则顺序、嵌套媒体查询和尺寸边界，WebView、HTTPGet、DL 临时编译通过。文件系统实读、网络跳转及桌面绘制用例已加入集中回归，尚未运行 QEMU。

## 605. WebView 嵌套 CSS 导入

按 32 位 `engine/style.h` 的 `css_import` 补充样式表开头的 `@import`。支持引号和 `url(...)` 写法、注释、前置 `@charset` 声明以及导入后的媒体条件。页内导入以网页基础地址为准，外部导入使用父样式表的实际地址，包含 HTTP 重定向后的主机和目录。网络样式表不能导入本地文件。

每条规则保存原始 HTML 位置和各层导入顺序。同等优先级下，父样式表的后续规则覆盖子表，后导入的同级文件覆盖前一个文件，即使前一个文件的子表最后才下载完成。待下载的相同地址共享请求，检查祖先地址时忽略片段。导入最多六层，与 `<link>` 共用每页 16 个引用位置。尚未实现 CSS 转义地址、字符集转码、层叠层和跨页面缓存。

宿主已用独立的多份响应内容检查父子和同级覆盖、跨主机跳转后的相对路径、循环引用、媒体条件以及深度限制。集中回归新增本地两级导入和回环服务重定向后的子文件，待 QEMU 验证。未更新镜像。

## 606. WebView 跨页面复用图片和样式表

参照 32 位 WebView 的资源复用逻辑，64 位版在标签页存储区后保留 12 个先进先出的缓存槽，每槽最多 128 KiB。按完整 URL 和资源种类查找，命中时把原始响应体复制到下载缓冲区，沿用当前页面的图片解码、CSS 导入和布局流程。主文档仍重新请求，缓存随进程退出释放，尚未移植磁盘缓存。

仅收录无 Cookie、未重定向的直连 HTTP 200 资源。支持正数 `max-age` 和可选的 `public`，从请求开始按单调时钟计时，上限 300 秒。遇到其他指令、重复有效期、`Age`、`Vary`、`Pragma` 或 `Set-Cookie` 时跳过。手动刷新、提交 POST 和收到直连会话 Cookie 字段时清空整个缓存。

宿主分片响应测试和三个 HTTP 应用的临时汇编已通过。跨页面显示及 F5 后的请求序列已加入桌面用例，留待集中回归。

## 607. WebView 主文档复用与清除缓存

按 32 位 `WebView.c` 的页面缓存路径补充主文档复用。历史导航、切换标签和查看源码共用 4 个独立的 256 KiB 页面槽。响应完整提交后才保存原始字节、纯文本标志及 HTTP 字符集。命中后重新执行编码选择、基址解析、样式和布局，保留当前历史项的编码覆盖、滚动位置及锚点。URL 的片段不参与缓存键，查询页和 POST 不入库。仍要求直连 GET 满足上一节的响应策略，磁盘缓存未实现。

本节调整了上一节的刷新范围。F5 和 Ctrl+R 在空闲时只淘汰当前页面和随后请求的资源，加载中仍可取消。Ctrl+F5 和主菜单 Clear cache 清空所有标签页共享的两组缓存并发送通知，空闲时重载页面。切换图片显示、POST 和直连会话 Cookie 更新也清空缓存。主菜单新增 Downloads，和 Ctrl+J 共用下载管理器入口。

宿主用例覆盖响应体提交、纯文本和字符集字段恢复、切换锚点、排除查询与 POST、强制刷新后旧副本失效。WebView、HTTPGet、DL 通过临时汇编。桌面交互和请求次数留待集中回归。

## 608. WebView 正文字号和 CSS 字体尺寸

对照 32 位 `EventSetSmallFont` 和 `engine/style.h` 增加 Ctrl+减号、Ctrl+加号、数字键盘加减及主菜单 Smaller font / Larger font。正文在 8×16 和 6×9 两套系统字形间切换，行距分别为 19 和 14 像素。中号和大号标题的字宽从 12、16 降到 8、12。小号文字直接使用经典 CP866 字形，超出字符集的字形由 Unicode 位图压缩。排版、点击、选择和绘制共用字号计算。

切换时在内存中重新排版，按首个可见文字记录恢复位置，无需重新请求页面。读取最新的 `/SETTINGS/APP.INI` 后只修改 `[WebView]` 下的 `small_font`，保存失败在状态栏提示。增加 `small`、`font size`、H5/H6，调整 H2/H3。CSS `font-size` 支持常用关键字、px、pt、em、rem 和百分比，按原版 14 像素基准选用离散字号。未实现原版根据全文小字比例自动调整字号的逻辑。

宿主选择、HTTP 配置和 CSS 用例通过，三个 HTTP 应用临时汇编通过。混合字号、点击、配置写回和快捷键的桌面用例待集中回归。

## 609. WebView 行内基线、上下标和换行

参照 32 位 `engine/layout.h` 的 `line_close`、`line_sup_room` 和 `text_vshift`，在确定换行位置后计算当前行的文字基线。混合字号沿底部对齐，上标上移字高的一半，下标下移三分之一，必要时为超出行距的像素增加空间。移到下一行的单词不再撑高上一行。修复了 `small` 被元数据标签范围过滤的问题。

HTML `sup`、`sub` 和 DOCX `w:vertAlign` 将字号降低一档。CSS `vertical-align: super` 和 `sub` 只移动文字，`baseline` 可取消偏移。保留原有 20 字节排版记录和逻辑行坐标，绘制、链接和选区使用像素偏移。搜索高亮与偏移共用一字节，复制同一行的上下标不会插入换行。下标点击区限制在字形高度内，避免遮挡下一行。

宿主检查覆盖 HTML、CSS 和 DOCX 属性解析、基线、换行、搜索和选区，临时汇编通过。桌面混排、链接点击和 DOCX 像素用例留待集中回归。本轮只处理文字，尚未移植原版全部行内盒和图片垂直对齐规则。

## 610. WebView 图片与文字同行排版

对照 32 位 `engine/layout.h` 的图片放置和行结束处理，图片按元素顺序与文字共享一行，宽度不足时换行。图片后面的单词能放进新行时整体移过去。图片和文字一起居中或靠右，点击使用最终坐标。每行最多保存 32 个解码图片指针，重新排版时清空队列。超高图片旁的文字共用下移后的逻辑行原点，避免字符的垂直偏移溢出。

支持图片的 HTML `align` 和 CSS `vertical-align` 的 top、middle、bottom、baseline，默认按原版基线规则上移最多 3 像素。支持 `display:block` 单独占行和 `inline`、`inline-block` 同行。缺少 alt 时尝试 title，空 alt 且指定了宽高的图片在加载中、失败或隐藏时保留位置。尚未实现图片浮动和按目标框裁剪。

宿主检查覆盖超高图片、整词移行、图片组对齐、链接边界、CSS 优先级及块级图片。WebView、HTTPGet、DL 临时汇编通过。已更新桌面测试的图文位置和链接点击用例，待集中回归。

## 611. WebView 图片裁剪、等比缩放和定位

参照 32 位 `engine/layout.h` 的 `img_cover` 和 `engine/style.h` 的 `css_objpos`，把图片布局框和绘制区域分开。图片支持 `object-fit` 的 fill、contain、cover、none 和 scale-down。按原图宽高比计算缩放，再从实际解码位图取样，裁剪与滚动共用同一个坐标转换，无需为放大后的图片分配临时位图。文字换行和链接点击继续使用完整布局框。

`object-position` 接受一到两个方向关键字、百分比和零值，默认居中。百分比截取整数部分并限制在 0 至 100，支持垂直方向在前的关键字组合。暂不支持非零长度偏移、三到四个分量的边缘偏移语法、按父容器百分比高度自动裁剪和浮动环绕。

宿主用例已逐像素比对真实汇编绘制结果，覆盖预采样图片、五种缩放模式、百分比、样式优先级、滚动和视口边界。三个 HTTP 应用临时汇编通过。桌面场景已添加双色图片和留白区域链接，待集中回归。

## 612. WebView 浮动图片与文字环绕

参照 32 位浏览器 `engine/layout.h` 的 `inline_float_image`，支持图片的 HTML `align=left/right`、CSS `float`、四边外边距和 `clear`。左右图片各自占用行宽，剩余空间不足时排版推进到最近的图片底边。左浮动图片出现在行中时，前面的文字和行内图片一起右移，链接仍按图片实际边界命中。表单控件已经定位后，新浮动图片另起一行。

表格从浮动图片下方开始，单元格内的浮动只影响当前格的内容和行高。外边距支持非负整数、px 和百分比，水平间距按容器剩余宽度截断。当前仅图片和有尺寸的装饰图片占位框支持浮动，最多同时跟踪 32 个，超过时先清除已有浮动。

宿主端文字排版、CSS 解析和链接边界用例通过，WebView、HTTPGet 和 DL 临时汇编通过。新增的 `FLOAT.HTM` 桌面场景待集中回归，未更新启动镜像。

## 613. WebView 列表缩进、编号与样式继承

对照 32 位浏览器 `engine/style.h` 和 `engine/layout.h` 的 `list_marker`，每层列表缩进 40 像素，外层列表上下各留 19 像素。标记右边缘与正文相隔 4 像素，换行后的文字和首行正文对齐。窄单元格、标记过宽或浮动图片占位时使用行内前缀。

`ol`、`ul`、`menu`、`dir` 和 `li` 共享文本样式栈。新列表项在选择器匹配前结束同层未闭合的列表项，子列表保留父项的编号和样式。支持 `list-style` 和 `list-style-type` 的 none、decimal、disc、circle、square，后三种沿用原版的统一圆点。隐藏标记仍计入序号，标记不继承正文下划线。列表深度上限为 16，暂未支持自定义标记图片和 CSS 计数器。

宿主测试已核对实际汇编输出的字符、坐标、颜色和样式，覆盖长行、空项、嵌套和隐式闭合。三个 HTTP 应用临时汇编通过。`STYLES.HTM` 桌面检查已调整，留待集中回归。

## 614. WebView 空白、长词和禁止换行

参照 32 位浏览器 `engine/style.h`、`engine/layout.h` 的文本处理，支持 `white-space` 的 pre、pre-wrap、pre-line、nowrap、normal 和 initial。三个 pre 模式沿用原版保留空格、允许长行折行的行为。CRLF 和单独的 CR、LF 都能换行，制表符按四个字符的列宽展开。浮图旁的剩余空间容不下整个单词时，优先将这个词移到能放下它的位置。

使用 `nowrap` 时，超出右边界的字符保留在搜索和复制记录中，绘制及指针定位跳过它们。HTML 单元格的同名属性可以被 CSS 覆盖。由于页面尚无横向滚动，指定 `overflow-x:auto` 或 `scroll` 的文字仍允许折行。裁剪以完整字符为单位，暂不处理横向溢出的行内图片和控件。

## 615. WebView 表格跨列

HTML 的 `td` 和 `th` 支持 `colspan`，跨度限制在 1 到 64。布局保留显式像素或百分比宽度，自动宽度按跨越的逻辑列数分配，除不尽的像素优先给靠前的列。空间不足时按实际单元格预留最小宽度。DOCX 继续使用独立的网格分配逻辑。HTML 表格仍逐行测量，暂未实现跨行合并或整张表共享列宽约束。

宿主测试已覆盖空白、折行、浮图旁长词、跨列、异常跨度和单元格裁剪。WebView、HTTPGet、DL 临时汇编通过。新增桌面场景 `SPACE.HTM` 待集中回归，未更新启动镜像。

## 616. WebView 整表列宽和跨行单元格

参照原版 `engine/layout.h` 的表格网格定位，外层 HTML 表格在排版前扫描全部行。各行共享列边界，后续行指定的像素或百分比宽度也会作用于前面的行。跨列单元格指定的宽度按覆盖列数分摊。隐藏行、隐藏单元格、脚本内的标记和嵌套表格的列不参与外层列宽计算。

每列保存占用截止行和延后结算的内容底边，额外存储与列数成正比。`rowspan` 支持 1 到 256 行，和 `colspan` 混用时会查找连续空列。高单元格旁的短行可以依次排列，超出的高度计入所跨的最后一行。表格提前结束时收回剩余高度，避免下一张表覆盖内容。DOCX 保留独立的网格和纵向合并逻辑。

当前还没有按各单元格文本最小和理想宽度分配空间。嵌套表格仍在父单元格内顺序排版。超过 64 列或当前宽度无法为每列保留 18 像素时，沿用第 615 节的逐行分配方式，此时不跨行。

宿主测试已验证整表列宽、跨行与跨列混排、交错占位、高度结算、连续表格、隐藏内容和嵌套隔离。WebView、HTTPGet、DL 临时汇编通过。桌面用例已补充，待集中回归。

## 617. WebView 嵌套表格与单元格间距

对照 32 位浏览器 `engine/layout.h` 中保存外层列数组的做法，HTML 和 DOCX 共用分层表格状态。进入子表时在 WebView 的堆中保存父表的列边界、当前单元格、合并状态和待结算高度，子表按父单元格内容区重新测量。退出时恢复父表布局和文字样式。HTML 表格及单元格参与 CSS 祖先匹配，DOCX 子表使用自己的 `tblGrid`，纵向合并的延续格仍跳过重复内容。

包括最外层在内最多同时排版 16 层。更深层级保留分行和文字，直到退回可独立排版的层级。文档截断时逐层结算未闭合表格，保留父表较高的相邻单元格和跨行内容。

按照原版 `engine/style.h`，HTML 表格默认 `cellspacing=2`、`cellpadding=1`，显式值接受 0 到 50 像素。跨列单元格可用内部间隔，窄表会压缩横向间距和内边距。DOCX 不套用 HTML 的默认留白。尚未按文本固有宽度自动选列宽，也未实现表格边框绘制和单元格垂直居中。

宿主端 HTML 与 DOCX 原生排版测试通过，WebView、HTTPGet 和 DL 临时汇编通过。桌面场景已补充，未更新启动镜像，待集中回归。

## 618. WebView 表格边框、底色与垂直对齐

参照 32 位浏览器的表格绘制顺序，先画表格与单元格，再画图片、表单和文字。HTML `border` 最大为 8 像素，启用时单元格带 1 像素内框。支持表格、行和单元格上的 `bgcolor`、CSS 纯色背景、`valign` 和 `vertical-align`。行底色作为单元格的默认底色，行间空隙露出表格背景。

单元格默认垂直居中，也可指定顶部或底部对齐。等最后一个覆盖行的高度确定后，一起调整文字、锚点、图片、表单和嵌套表格的位置。超过表尾的 rowspan 按实际行数截断。每页最多保存 8192 个表格和单元格绘制记录，达到上限后其余内容仍排版，省略额外底色、边框和垂直对齐。

WebView 临时汇编与宿主端排版、像素测试通过。桌面场景待集中回归。尚未支持 CSS 边框样式、合并边框和基于内容的自动列宽。

## 619. WebView 表格和单元格的 CSS 边框

对照原版 `engine/style.h` 的 `css_border_width` 和 `css_border_side`，支持表格及单元格的 `border`、宽度、颜色、样式和四边独立声明。宽度和颜色接受一至四个分量。HTML 边框属性提供初始值，样式表和行内声明按优先级覆盖。零宽、none 和 hidden 可移除边框。原版识别的可见样式均绘制为实线。

每边上限 8 像素，支持整数和 px 宽度、名称和十六进制颜色。左右边框分别扣除可用宽度，窄单元格优先留出一个宽字符的位置。上下边框计入单元格行高与跨行布局。滚动时按原始边界裁剪。尚未实现合并边框及按内容自动选取列宽。

WebView 临时汇编和宿主排版、像素测试通过。桌面场景新增右边和底边采样，待集中回归。

## 620. WebView 按内容计算 HTML 表格宽度

对照原版浏览器 `engine/layout.h` 的 `measure_cell`，在表格预扫描中记录每列最长不可断片段与整行宽度。无指定宽度的表格按内容收缩并保留对齐。显式列宽优先，自动列根据剩余空间在最小宽度和理想宽度之间分配，过窄时保留单元格下限。`table-layout:fixed` 沿用原有固定分配。

跨列约束按跨度从小到大处理，扣除已有列宽和内部间距后只补差额。各层共用 16 KiB 暂存区。测量覆盖单元格字体、nowrap、显式换行、实体、隐藏内容和带宽度的图片。尚未递归测量嵌套表格的自然宽度，也未逐段跟踪单元格内的字号变化。

WebView 临时汇编和宿主排版用例通过。桌面新增按内容分配列宽的坐标检查，待集中回归。

## 621. WebView 嵌套表格、混合字号与 CSS 宽度

单元格预扫描复用文字样式栈，计入行内字号、小字、上下标、块级换行和预格式化制表位。单元格结束时恢复父级样式。CSS `width` 和 `max-width` 支持整数像素及百分比，按现有样式优先级覆盖 HTML 宽度。单元格的最大宽度限制理想宽度，仍为不可拆分的内容保留空间。

嵌套表格沿用 16 层布局限制。预扫描逐层保存网格和样式，子表关闭时将最小和理想宽度传回父单元格，页面截断时依次恢复。子表的百分比在父列宽度确定后解析。每层仅保存有效的跨列组合，64 列时每层占 8064 字节，16 层共预留 126 KiB。超出层数的内容仍沿用简化布局。

宿主用例覆盖混合字号、隐藏子表、跨列、嵌套百分比及样式覆盖。桌面新增混合字号子表及相邻文字坐标检查，待集中回归。

## 622. WebView 表格行组、单元格内边距和高度

对照原版浏览器的 `style.h`、`layout_block` 和表格排版逻辑，增加 `thead`、`tbody`、`tfoot` 和 `tr` 样式作用域。预扫描和正文排版均在新行、新单元格开始前处理省略的结束标签，使直接子选择器、隐藏规则、文字颜色和字号继承使用相同的父节点。行背景覆盖列间距和短行的空余区域。

单元格 CSS 内边距覆盖表格的 `cellpadding`。支持一至四个值的简写、独立四边、整数百分比和从左到右的逻辑方向属性。百分比在实际列宽确定后解析。空间不足时按比例压缩左右内边距，给文字保留空间。浮动图片的外边距复用相同的逻辑方向解析。

HTML 高度和 CSS `height`、`min-height`、`max-height` 共同决定表格、行、单元格预留的高度。上限仅约束预留空间，内容仍可撑开行。单元格保留内容原始底边用于计算垂直对齐，跨行约束在最后覆盖的行结算。未处理百分比高度及纵向书写方向。

WebView 临时汇编和宿主排版、像素测试通过。桌面新增行组场景，待集中回归。

## 623. WebView 行高和块级文字布局

对照原版 `css_line_height`、`lh_lead` 和 `line_close`，支持 normal、无单位倍数、em、百分比、px 和 pt。绝对行高上限 200 像素，倍数上限 5，压缩量最多 3 像素。相对值在选定实际字体后计算。每行取各段附加行距的最大值，扣除行内图片和控件已占用的空间，再在文字上下分摊。自动换行只结算留在本行的字形，空行按当前样式换行。折叠空格沿用原文的字号、颜色、链接和行高。

保留 20 字节字形记录，排版期间借用前景色的高字节保存行高，行结束时清除。图片和表单控件随附加行距调整位置。文字选择、查找和复制使用排版后的坐标。

区分引用块、定义列表、术语与说明项。引用块默认缩进 48 像素，说明项 40 像素。相邻术语和说明项可省略结束标签。段落、标题、预格式化文本、引用块、普通内容块及列表共用四边间距处理，支持非负整数、px、百分比和从左到右的逻辑方向声明。段落、标题和预格式化文本默认上下各留 19 像素。退出嵌套块时恢复父级左右边界。尚未实现相邻块外边距折叠、负边距和通用块级宽度计算。

WebView 临时汇编、宿主排版与文字交互测试通过。桌面引用块、行距及定义列表场景待集中回归。

## 624. WebView 普通块宽度、绘制和相邻外边距

参照原版浏览器 `layout_block`、`box_extra` 和 `collapse_margin`，普通块支持 HTML 宽度、CSS 的 width、min-width、max-width、box-sizing，以及左右自动外边距。百分比以父级内容区宽度为基准，默认宽度之外另加内边距和边框。border-box 将两者算在指定宽度内。最小宽度优先于上限，并受可用空间约束。

普通块和表格共用按文档顺序排列的绘制记录。块在开始时登记背景与四边，结束时根据实际内容和预留高度结算底边。单元格内的块与文字共同参与垂直对齐。隐式闭合、截断页面和未闭合单元格也会结算尚未绘完的块。绘制记录仍以每页 8192 个为限。

相邻垂直外边距同号取绝对值较大者，异号相加。父块上下无边框和内边距时，首尾子块可与父级外边距合并。支持最大 2000 像素的负垂直外边距，页面顶部限制为零。暂未支持负水平外边距、负百分比、浮动普通块和完整的空块外边距折叠。

WebView 临时汇编、宿主排版、像素和文字交互测试通过。桌面新增居中块场景，留待集中回归。

## 625. WebView 浮动块与浮动表格

对照原版浏览器 `float_width`、`flt_place` 和 `flow_children`，普通内容块支持左右浮动。没有显式宽度时，预扫描统计最长未换行文本，计入字号、空白、换行、指定宽度的图片，跳过脚本与隐藏内容。文字、图片和块共享左右占用范围。宽度不足时移到最近一个浮动结束的位置重新计算。嵌套浮动使用独立的占用记录，内部清除浮动不影响父级，外框高度包含内部浮动。

表格支持 HTML 的 `align=left/right` 和 CSS 的 `float`，样式可以取消 HTML 的浮动提示。列宽确定后整体移动表格边框、背景与各列坐标。表格结束后，后续内容可在表格旁继续排版。浮动状态按样式层级保存，每层最多同时容纳 32 个浮动项，满载时先清除本层再继续。布局堆为 64 层预留 25 KiB。

临时汇编和宿主排版、绘制、文字交互测试通过。桌面场景待集中回归。未指定宽度的复杂块仍按行内内容预估，尚未完整计入内部嵌套块的独立宽度和多栏排版。

## 626. USB 2.0 集线器首次上电与重连

xHCI 枚举独立供电的 USB 2.0 集线器时，先读取每个可寻址端口的状态。已经供电的端口跳过上电请求。当前过流或过流变化会锁定该端口，直到集线器重新接入，避免后续轮询再次上电。共享开关的初始化流程保持原样。

下游端口断开或报告当前过流时取消该端口排队中的重连。集线器移除或探测超时后，释放对应的重连请求，防止新集线器复用旧索引。其他集线器的排队请求保留。

扩展了 `--hub-power-only` 故障注入。QEMU 运行和 NEC8 实机验证待完成。此改动仅涉及下游集线器，根端口直连鼠标走另一条路径。

## 627. xHCI 根端口等待已有复位完成

固件交接、热插拔或第一次复位超时后，端口的 PR 或 WPR 可能仍然有效。原先两次读到忙状态就会耗尽枚举机会，而连接位一直为 1 时桌面不会再发现这台设备。

现在把仍有电、已连接且没有过流标记的忙端口重新排到桌面枚举队列，至少 100 ms 后再次查看。等待期间不写新的复位命令，也不占用其他端口的枚举机会。每个控制器用 256 位记录哪些端口已进入最后一次尝试，避免等待刷新重试次数。断开或换设备时清理旧状态。

`--root-busy-only` 夹具已在临时目录汇编通过。QEMU 输入验证和 NEC8 实机复测待集中执行。复位一直不结束的设备仍无法使用。

## 628. USB 鼠标独立侧键和滚轮报告

对照 32 位 `drivers/usb/usbhid/mouse.inc`，支持没有 X/Y 坐标的独立 Mouse 应用集合。接收器能将侧键或滚轮放在另一个报告 ID 或单独的 Report 接口。多个来源同时按住同一侧键时，最后一个来源松开才发布释放。若 Boot 鼠标只有辅助字段能通过报告解析，则保留 Boot 坐标输入。

Consumer Control 集合中的相对 AC Pan 也能驱动横向滚轮，允许和音量键、鼠标共享同一份报告。绝对 AC Pan 不产生滚动。已重新生成内核使用的 `hid-pointer-core.inc`。

宿主 HID 解码用例通过，`--pointer-receiver-only` 测试内核在临时目录汇编通过，待集中进行 QEMU 输入回归和真机验证。

## 629. 鼠标混合坐标与大位移加速计算

原版 USBHID 的 X、Y 轴独立判断相对或绝对模式。64 位版现在也能接收绝对 X 配相对 Y，以及相反的组合。支持同一报告和不同报告 ID。绝对轴按当前显示区域映射，相对轴使用现有速度、灵敏度和边缘环绕设置。同包更新只提交一次按键变化。

非默认速度下，较大的相对值曾使加速公式中的平方和移位溢出。现在使用 128 位乘积，先做除法再右移，超过所有配置的限幅阈值时直接按原符号返回 1023 像素。

宿主 HID 解码测试通过。临时 x86-64 程序将汇编加速函数与 128 位整数参考计算逐项比较，覆盖速度和灵敏度各 0 到 64、正负方向和 15 个位移边界，共 126750 项通过。编号平板夹具新增混合轴和环绕检查，桌面回归待执行。

## 630. 窗口扩展鼠标按键与 WebView 历史导航

原版 `kernel/trunk/hid/mousedrv.inc` 在 `BTN_DOWN` 中保留扩展按键。64 位版此前只在全局快照里提供完整按键掩码，应用可能漏掉两次轮询之间的点击。现在从 USB HID 或 PS/2 Explorer 收到第 4 至 32 键的变化后，窗口管理器按采样位置投递到指针下的客户区，不改变前台焦点。同一包的左、中、右键仍走原有 `SYS_POLL` 路径。

- `SYS_WAIT_EVENT` 的 `EVENT_EXT_BUTTONS`（0x8000）表示队列非空。等待不会消费事件。
- `SYS_SYSTEM` 的 `SYSTEM_POINTER_EXT`（133）每次取出一条。RAX 为发生变化的扩展键掩码，零表示空队列。RDX 为当时完整的 32 位按键状态。R8 低 32 位是客户区坐标 `x | y << 16`，高 32 位是采样时 100 Hz 计时器的低 32 位。用 `EAX & EDX` 取新按下的扩展键。
- 每窗口保留最近 16 条。失焦、隐藏、折叠或重新定位时清空。按下后移到客户区外松开，释放事件按松开位置路由。需要跨窗口跟踪按住状态的应用仍可读 `SYSTEM_SCREEN_POINTER`。

WebView 用第 4、5 键分别后退、前进，松开和同时按下两键时不导航。临时汇编和宿主按键打包检查通过，QEMU 窗口投递与历史导航待集中回归。

## 631. Classic KFM 文件图标、面板滚动与 fNav 目录历史

Classic KFM 采用原版 `programs/fs/kfm/images/icons.raw` 的 18 个 10×9 BGR 图标。启动时读取 `/KOLIBRIOS/UTILS/KFM/KFM.INI` 的 `<>icons_associations` 区段。目录和上级目录分别使用 0、1 号图标，缺少配置、未知扩展名和越界索引回退到普通文件图标。保留 `/PROGRAMS/KFM.BIN` 入口，新增原版目录的 KFM 入口。

对照 `scroll.inc` 和 `docs/english/kfm_keys.txt`，KFM 两栏可分别拖动滚动条、点击轨道翻页。两轴滚轮滚动指针所在栏，保留原来的活动栏。数字键盘支持列表移动与 Enter，选盘菜单的 Home、PageUp 跳到首项，End、PageDown 跳到末项。F4 在目录行不再进入目录。

fNav 在刷新和历史导航时优先按文件名恢复光标，原条目已消失时退回原行号。支持鼠标侧键和键盘的浏览器前进、后退键。列表滚动条与 KFM 共用滑块位置计算，保留原有鼠标中键手势。

两个应用已重新生成原生汇编并在临时目录用 fasm2 汇编通过。图标配置与滚动边界的宿主用例通过，桌面截图和交互待集中回归。KFM 仍使用 64 位版现有窗口布局。

## 632. Classic KFM 双栏布局、工具栏和重命名

沿用原版 KFM 的 `images/buttons.raw`、6×9 字体和 10 像素列表行。两栏分别显示路径、卷、名称、类型、大小和日期。点击表头只改变对应栏的排序。工具栏支持上级目录、刷新、新建目录、复制、移动、剪切、粘贴和删除。底部 12 个功能键随 Shift、Ctrl、Alt 切换提示。

客户区默认 800×440，最小 704×320。拖动窗口边缘或最大化会重排列表、滚动条和功能键，弹窗与选卷点击区域随窗口移动。保留 64 位版的 8×16 对话框和状态文字。紧凑列表支持 ASCII 和俄文字母，其他字符暂用问号占位。

原版 Shift+F6 有重命名标签，64 位版实现了当前项重命名。输入首字符替换原名，长名称显示末尾。提交前复查源项大小、属性、修改时间和目标路径，只有目标明确不存在才发起带介质代次的移动。成功后刷新同目录面板并选中新名称。

临时目录内完成 KFM 单应用汇编。宿主检查覆盖六种客户区尺寸、四组功能键提示、非法路径、源项变化、重名、查询失败和成功重命名。桌面交互和 FAT32 落盘检查留到集中回归，未更新系统镜像。

## 633. Classic KFM 批量操作进度与中止

对照原版 `programs/fs/kfm/progrbar.inc`，F5、F6、F8 确认后显示操作、当前名称和进度。先检查全部选中项的路径、源元数据、只读属性和目标重名，再分项执行。执行前复查当前项，写入携带开始操作时的介质代次。预检失败保留选择，已部分完成时刷新两栏并报告完成数。

事件循环每次处理一个顶层条目，期间可以调整窗口大小或按 Esc 中止剩余工作。已完成项不会回滚。当前进度按条目计数，单个大文件和目录树仍由内核同步处理，暂时没有原版的块级进度。跨窗口剪贴板粘贴继续使用共享文件传输接口。

## 634. Classic KFM 大文件分块复制与 FAT32 暂存提交

F5 复制超过 16 KiB 的普通文件时，每次事件循环读取至多 16 KiB，复用目录缓冲区。进度框分别显示整批进度和当前文件已暂存的字节数。短读会继续读取，提前到达文件尾或读取预期长度后仍有数据会停止。按 Esc、介质变化或复制失败时关闭源文件并撤销当前暂存链，保留之前已完成的条目。

`SYS_MUTATE` 新增 `MUTATE_COMMIT_COPY`（24）。调用方通过 6 开始只新建的 FAT32 暂存写入，用 7 追加数据，再用 24 提交。RSI 指向源路径，RDX 低 8 位为源属性，其上 32 位为 FAT 格式的修改时间。内核重新检查源文件大小、属性和修改时间，拒绝目录和同名目标。FAT32 源文件沿用原有复制逻辑保留时间和属性。暂存写入开始时就拒绝不支持该簇链格式的目标卷。

此次分块处理适用于双栏间的普通文件复制。目录树、跨卷移动和剪贴板粘贴仍走原接口。内核、KFM 和原生探针均在临时目录汇编通过，宿主模拟文件服务的检查通过。实际挂载卷上的行为待集中回归。

## 635. Classic KFM 跨 FAT32 卷分块移动

F6 在两个 FAT32 卷之间移动超过 16 KiB 的普通文件时，按块更新字节进度。发布前按 Esc 会撤销目标暂存链并关闭源文件，已完成的其他项目保留。同卷移动仍由文件系统重命名。目录树和剪贴板粘贴尚未接入分块循环。

`SYS_MUTATE` 新增 `MUTATE_COMMIT_MOVE`（25），沿用子操作 24 的源路径、大小和时间属性检查。R10 传入已读至文件尾的源描述符。内核核对卷号、目录项位置、起始簇和簇链长度。占用检查仅排除本次提交的源描述符，其他打开的描述符和已挂载映像仍会阻止移动。

目标发布后，支持刷盘的设备先执行刷盘，再移除源目录项、释放源簇链。返回 0 表示完成，返回 1 表示目标已发布但刷盘或源清理失败，两种情况都消耗暂存流和源描述符。遇到 1 时 KFM 停止剩余操作，刷新两栏并提示检查源文件。负值表示未完成发布，调用方负责关闭源描述符并尝试撤销暂存流。

内核、KFM 和 Ring 3 探针已在临时目录汇编通过。宿主模拟检查通过，双卷 QEMU 测试待集中回归。

## 636. Classic KFM 跨窗口粘贴进度与卷查询

KFM 的 Ctrl+V 和工具栏粘贴改用分项处理。先读取剪贴板快照，逐条校验名称、路径、源属性和目标冲突，全部通过后再显示确认框。确认后再检查整批，执行时复核当前项。剪贴板记录按原始长度遍历，不受面板 1024 行上限限制。Files、fNav 和 KFM 共用单条记录的检查逻辑。

复制和跨 FAT32 卷移动超过 16 KiB 的普通文件时，粘贴与 F5、F6 共用暂存和进度显示。Esc、剪贴板版本变化或介质变化会停止剩余操作并撤销当前暂存链，已经发布的目标保留。只有剪切列表全部移动成功才按原版本号移除剪贴板记录。目录树仍由内核一次处理，Files 和 fNav 作为接收端时仍同步粘贴。

`SYS_VOLUMES` 新增 `VOLUMES_PATH` 查询。RSI 指向路径，返回值为文件系统卷号或负错误码。使用与打开文件相同的卷前缀解析，目标文件可以尚未创建。KFM 据此决定大文件移动是否跨卷，避免盘符和设备别名指向同一卷时走复制路径。

内核、原生探针及三个文件管理器均在临时目录汇编通过。宿主剪贴板和 KFM 批处理用例通过，QEMU 交互和落盘检查留到集中回归。

## 637. FAT32 目录树分步复制

KFM 的 F5 和剪贴板复制目录时，内核保留遍历栈、当前文件簇、目录输出缓冲和目标簇链分配记录。每次调用按目录项和扇区消耗预算，文件数据在簇边界暂停。KFM 显示已暂存的文件字节数，按 Esc 可取消当前目录。只有整棵树复制完成后才发布目标目录项。检查大文件簇链、分配单个簇和取消时释放簇链仍是同步操作。

`SYS_MUTATE` 子操作 26 开始复制，27 继续，28 中止。开始与继续返回正数表示未完成，减一即累计文件字节数，返回零表示已发布，负值表示错误。当前全系统允许一个未完成的分步目录复制，仅发起任务可以继续或取消。普通文件和原有同步目录接口仍可使用。

若两次调用之间源盘或目标盘发生写入，或介质代次变化，继续操作时放弃暂存结果。同一磁盘其他分区的写入也会触发保护。退出任务时自动清理。目标介质已拔出时仅释放内存，避免把旧簇号写到替换盘。目录复制期间拒绝卸载涉及的临时盘和映像盘，并阻止关机。非 FAT32 源目录继续使用原有读取路径，目录树移动和删除仍为同步操作。

内核、KFM 和 Ring 3 探针已在临时目录汇编通过。宿主模拟检查通过，实际 FAT32 目录发布、取消和簇回收待集中回归。

## 638. FAT32 目录树分步移动与删除

KFM 的 F6 和剪贴板剪切在跨 FAT32 卷移动目录时分步暂存，F8 分步检查待删除的目录树。按 Esc 可在提交前取消，当前源目录保留，移动时撤销尚未发布的目标。之前已经完成的其他项目保留。同卷移动继续直接重命名。

`SYS_MUTATE` 子操作 29 开始跨卷移动，30 开始删除，沿用 27 继续和 28 取消。暂停时保存源目录的短名及长名位置、遍历栈、分配记录和源簇位图。提交前再次核对各任务的文件描述符，检查起始簇以及目录项所在的簇，覆盖遍历暂停后才打开的文件和空文件。

跨卷移动先发布目标，在支持刷盘的设备上执行刷盘，再移除源目录并释放原簇链。返回 −14 表示目标已发布但刷盘或源清理失败，−15 表示删除时目录已移除但空间回收失败。KFM 停止后续操作并刷新两栏。提交及最终回收仍同步执行。分步复制、移动和删除共用一个任务槽。

内核、KFM 及双卷探针已在临时目录汇编通过，宿主模拟检查通过。实际卷上的中止、占用保护和空间回收尚待集中回归。

## 639. 每个进程独立保存目录任务

分步复制、跨卷移动和删除现在每个进程可以挂起一个任务。同一进程内的线程共用这个任务。内核在两次系统调用之间保存目标路径、遍历栈、分配记录和进度，进程退出时撤销未发布的目标。临时盘卸载、SD 卡移除和关机检查也会遍历各进程的任务。

两个进程可以从同一源盘向不同目标盘交替复制。内核按底层介质检查读写冲突，镜像卷也计入镜像文件所在的盘。存在写冲突时，开始操作返回 `TREE_WAIT`（−16），KFM 显示等待提示，每 5 个时钟节拍重试，按 Esc 可取消等待。各次文件系统调用仍串行执行。普通写入或介质变化仍可能使挂起的遍历失效。

内核、KFM 和原生探针已单独汇编通过，宿主模拟用例通过。父子进程交替复制和退出回收待 QEMU 集中回归。

## 640. Classic KFM 大目录浏览与分批统计

每栏最多列出 32,768 项，包含返回上级的条目。每条目录记录占 24 字节，名称按实际 UTF-8 长度存放在按需申请的 64 KiB 内存块里。两栏各自持有名称，重载时复用空闲块并归还堆末端的空闲空间。内存不足时保留已读部分并显示提示。点击列标题或按 Ctrl+F3 至 Ctrl+F6 更换排序时光标跟随选中项，Ctrl+R 按原名重新定位，返回上级目录时选中刚离开的文件夹。

Alt+Enter 对光标项或标记项分批统计文件数、文件夹数和字节数。每轮最多执行 16 步，期间可按 Esc 取消。最多保留 8 个目录句柄，进入更深的目录时释放较早的句柄，返回时重新打开并跳过已处理的条目。路径过长或读取失败时提示结果不完整。统计期间若其他进程改变目录顺序，结果可能有偏差。

KFM 已单独汇编通过。宿主检查覆盖两栏各 12,000 项、空间不足、光标定位和 24 层目录统计。实际桌面上的响应及显示效果待集中回归。

## 641. Classic KFM 单项复制和移动的目标名称

对照原版 `programs/fs/kfm/copy.inc`，未标记时 F5 和 F6 预填光标项的名称，目标目录仍取另一栏。直接按 Enter 保留原名，输入新名称可在复制或移动时改名。已有标记时沿用批量确认，即使只标记了一项也保留原名。提交前独立保存目标名称，普通文件、大文件分块传输和目录遍历都使用同一目标路径，遇到重名仍拒绝覆盖。

新建、重命名和单项目标名称共用编辑框。支持鼠标定位、方向键、Home、End、Ctrl+A、退格、Delete 和确认或取消按钮。移动和删除按 UTF-8 字符边界处理，键盘新输入仍限可打印 ASCII。文件打开沿用系统关联，原版 `tran_ini.inc` 已停用旧的 KFM.INI 程序关联解析。

KFM 单独汇编与宿主检查通过。已扩展 QEMU 用例，实际点击和 FAT32 落盘待集中回归。

## 642. 带布局信息的 Unicode 读键和文件名输入

`SYS_SYSTEM` 子操作 134（`SYSTEM_READ_KEY_TEXT`）与 `SYS_READ_KEY` 消费同一队列，RAX 返回 Unicode 码点，RDX 保留 Set 1 扫描码。两者均为零表示队列空。原接口继续返回单字节值。物理键盘和屏幕键盘在入队时记录布局，切换布局后仍按入队时的布局解释字符。西欧特殊槽位映射尚待逐键确认。

Classic KFM 将输入编码为 UTF-8。名称编辑框内 Ctrl+C、Ctrl+X 复制或剪切整个名称，Ctrl+V 从剪贴板快照读取文本后替换选中的名称或插入光标位置。支持 UTF-8、CP866、CP1251 和 KOI8-R。读取失败、非法 UTF-8、含路径分隔符或超长时保留原内容。浏览时这些快捷键仍用于文件操作。列表保留原版小字形，缺少的拉丁和西里尔字母尝试从原版 Unicode 字库缩小显示。该字库不含汉字，中文名称可粘贴和编辑，缺字显示问号。

内核、KFM、TinyPad 和键盘探针已分别汇编通过。KFM 宿主检查通过。物理输入队列、剪贴板编码转换和桌面显示待集中回归。

## 643. Files 与 Classic KFM 的中日韩双列字形

原版 `charUni.mt` 没有汉字。保留现有拉丁和西里尔字形，另从 [GNU Unifont 16.0.04](https://unifoundry.com/pub/unifont/unifont-16.0.04/font-builds/) 提取 U+3000 至 U+9FFF 共 28,672 个码位。桌面清单包含 896 KiB 的 `/FONTS/CJK16.RAW` 和 [版权及 SIL OFL 1.1 授权](../user/charsets/fonts/CJK16.TXT)。常规构建使用仓库内的数据，无需联网。

两个程序各自保留进程内缓存，首次绘制范围内的字符时读取字库。标准文本使用 16×16 点阵，Classic KFM 紧凑列表缩为 12×9。名称编辑、鼠标定位和裁剪都按双列宽度处理。字库缺失或尺寸不符时用问号占位。覆盖基本汉字、扩展 A 和假名，未覆盖扩展 B 等补充平面，也未新增中文输入法。

两个应用已单独汇编，宿主编辑用例与字库转换核对通过。QEMU 双字形像素和中文长文件名改名用例待集中回归。

## 644. Files 与 Classic KFM 共用 UTF-8 单行编辑器

Files 的新建、复制、移动、另存为、程序参数和打开方式路径输入接入 Unicode 读键。F2 和 F5 对单个项目预填并选中原名，标记多项时仍输入目标目录。文件操作接受完整路径，另存为沿用当前目录下单个文件名的校验。键入的分隔符保留到提交时校验，避免遗漏斜杠后保存到错误名称。确认覆盖和确认删除时不允许编辑。

两套文件管理器共用 [edit-line.h](../user/common/edit-line.h)。Shift 配合左右方向键、Home 或 End 选择部分文字，Ctrl+A 全选，Ctrl+C 和 Ctrl+X 操作选区，无选区时操作整行。Ctrl+V 使用文本快照替换选区或在光标处插入，拒绝超长、多行或无效文本。鼠标定位、裁剪和选区背景按显示列计算，文件长度和光标偏移按 UTF-8 字节计算。浏览状态下的文件剪贴板操作保持不变。

Files 和 KFM 已分别汇编通过，两个宿主模型通过地址与未定义行为检查。已补充原生桌面用例，等集中回归验证另存为、跨对话框粘贴和实际磁盘结果。

## 645. fNav 大目录浏览与 Unicode 文件名编辑

fNav 按每批 16 项读取 UTF-8 目录，单目录上限从 2,048 提高到 32,768。与 Classic KFM 共用 [文件名存储](../user/common/dir-names.h)，按需分配 64 KiB 块。成功切换后将新列表的文件名移到堆前部，释放尾部空块。读取失败或连首项都无法存放时保留原列表和历史位置。已读取部分项目后达到容量或内存限制时，状态栏提示列表不完整。

地址栏、新建和改名框使用共用的 UTF-8 编辑器，支持选区、剪贴板和鼠标定位。列表与输入框按双列显示中文字形。浏览时按首字符循环跳转，Shift 反向查找，支持部分拉丁和西里尔字母大小写折叠。

fNav 与 KFM 已单独汇编。两套宿主模型通过地址和未定义行为检查。已添加中文改名和粘贴原名新建文件的桌面用例，待统一更新镜像后验证。

## 646. fNav 与 Classic KFM 共用分步文件任务

将 KFM 的剪贴板预检、文件分块写入、目录树操作和取消清理提取到 [file-batch.h](../user/common/file-batch.h)。两套界面分别提供当前目录、源项检查与列表刷新。fNav 在粘贴和删除时显示进度，允许按 Esc 或点击 Cancel。正常复制按 16 KiB 分块处理大文件，目录树按内核支持的步骤推进。等待磁盘时降低轮询频率。介质变化和退出时释放当前任务占用的临时写入与描述符。取消保留已完成的项目，不回滚整个批次。不支持分步遍历的文件系统仍调用原有同步操作。

fNav 删除前检查全部选中项，执行时再检查当前项的大小、属性和修改时间。宿主模型验证后续项目失效时零写入、目录等待与取消、分块复制取消和重试。fNav 和 KFM 已单独汇编，两套宿主模型通过地址与未定义行为检查。桌面用例已修正大文件测试数据与排序预期，并增加嵌套目录复制和删除，待集中回归。

## 647. Files 的单项、多选和剪贴板文件任务

Files 接入与 Classic KFM、fNav 相同的 [分步文件任务](../user/common/file-batch.h)。F2 移动或改名、F5 复制、Delete 删除以及 Ctrl+V 粘贴均经事件循环推进。单项操作保留指定目标名称的能力，同卷改名由文件系统处理大小写。多选操作复用目录归并排序结束后空出的索引数组，保留原始目录快照，直至取出失败项名称并刷新页面。

进度页显示正在处理的文件、完成项数和已处理的数据量。Esc 或点击 Cancel 会取消当前任务，保留已经提交的项目。切换介质时先释放流和目录任务，再释放已标记的目录快照。粘贴确认前后均检查剪贴板版本和源文件元数据。小文件、同卷改名及不支持分步遍历的文件系统仍可能在单次系统调用内完成，取消在步骤之间生效。

三个文件管理器已单独汇编通过。Files 批处理、Files 编辑、KFM 批处理和 fNav 宿主用例通过地址及未定义行为检查。已补充单项跨块复制、目标冲突与删除非空目录的桌面用例，未更新镜像，待集中回归。

## 648. WebView 正文的双列中文字形

WebView 在进程堆尾部为各标签页共用的 16×16 字形预留 896 KiB，首次绘制 U+3000 至 U+9FFF 时才读取 `/FONTS/CJK16.RAW`。普通字号使用 16×16 位图，紧凑字号合并相邻行列为 12×9，较大字号再按页面倍数放大。缺少字库时显示双列方框。正文记录仍按单个 Unicode 码位保存，搜索和复制直接使用原文。

排版和 HTML 表格的宽度计算按双列推进。在允许换行的位置，汉字前后均可断行。链接点击范围和半格选择边界跟随实际宽度。此改动针对 HTML、纯文本及 DOCX 的页面正文，浏览器地址栏和表单输入框仍使用原有字宽规则。未实现完整的中文标点避头尾规则。

WebView、Files、Classic KFM 和 fNav 均已单独汇编通过。WebView 两套宿主检查通过，覆盖字形方向、混合字号、换行、选择和表格测量。已添加正文逐像素检查与链接右半侧点击的桌面用例，待集中回归。

## 649. WebView 地址栏、查找和表单的 Unicode 编辑

WebView 通过 `SYSTEM_READ_KEY_TEXT` 读取当前键盘布局的字符。地址栏、页内查找和表单使用 [field-text.inc](../user/webview/field-text.inc) 处理多字节输入。键入和粘贴共用 [line-insert.inc](../user/common/line-insert.inc) 的容量检查与插入逻辑。空间不足时保留原文、光标和全选状态。

标签标题和输入框使用正文相同的中文字库。显示时按列裁剪，保留完整的 UTF-8 字符。地址栏首次点击全选，再次点击可定位到字符边界。查找和表单的点击、光标及选区也按显示列定位。密码字段只绘制每个字符对应的一个星号。支持从剪贴板粘贴中文，键盘直接输入范围仍取决于系统布局，本次未增加中文输入法。

WebView、Run、DL 和 HTTPGet 已单独汇编。宿主测试验证多字节插入、容量不足、裁剪、点击边界和密码掩码。页面复制到地址栏、查找和表单的桌面用例已补充，待集中回归。

## 650. WebView 五个标签页与已加载文档恢复

参照 [32 位标签管理](https://git.kolibrios.org/KolibriOS/cmm_apps/src/commit/d8a5b5d16d0b94a5c8103af1b562bc676172b529/browser/tabs.h)，[tabs.inc](../user/webview/tabs.inc) 支持五个标签，按数量调整宽度，满额隐藏新增按钮。新标签自动选中地址，关闭最后一个标签时保留该页。主文档传输期间暂不切换到其他已有标签。

每个标签独立保存正文。除原有缓冲区外，进程启动时另分配四块各 352 KiB 加 8 字节的空间。关闭标签时只移动元数据，回收对应正文缓冲区。切回已完成页面时恢复路径、编码和滚动位置，按当前字体重新排版。Ctrl+U 复制当前正文和手动编码设置，F5 仍可重新请求。

历史列表切回时重新生成。表单编辑、查找和选区不保留，外部样式与图片可能重新请求。WebView 单独汇编及宿主标签测试通过。禁止缓存的网页切换、查看源码与刷新请求次数已加入桌面脚本，待集中回归。

## 651. WebView 图片菜单与下载管理器联动

对照原版 WebView 的 EventShowImageMenu，右键单独显示的外部图片可打开或复制地址，网络图片还可保存。使用实际选中的 srcset 或延迟加载地址。选中文字和带链接图片沿用各自的菜单，内嵌 data 图片没有独立地址，暂不提供该菜单。

本地图片与排版共用路径解析，交给 KIV 打开。远程图片由 DL 重新下载，`-es` 仅保存，`-ei` 保存后调用 KIV。两种模式都跳过自动解压和按扩展名启动应用。HTTPS 仍依赖代理。

宿主测试覆盖普通图片和链接图片的点击边界。桌面脚本增加 srcset 地址复制、菜单键盘导航和图片下载时跳过 ZIP 解压的检查，待集中回归。

## 652. WebView 表单标签与外部控件

参照原版 `engine/form.h` 的 `form_label_target` 和 `form_owner`，[form-associations.inc](../user/webview/form-associations.inc) 在页面解析后绑定表单及控件。支持 `label for`、包裹控件的标签和表单外的 `form="id"` 引用。先解码 HTML 实体再逐字节比较 ID，区分大小写。外部控件按文档顺序参与提交和重置。

标签记录文字范围，点击时按最终排版的字形坐标判定。标签里的链接保留导航行为。每页最多记录 64 个标签、32 个表单节点和 32 个控件，关联键最多 255 字节。尚未补齐原版对表格内非规范表单嵌套的推断。

宿主 `check-http-proxy.py` 验证前向和后向引用、同名不同大小写、实体、隐藏字段、无效目标、跨表单隔离及提交顺序。桌面 `FIELDS.HTM` 增加两种标签的复选框点击场景，待集中回归。

## 653. WebView 表格内的表单归属

对照 32 位 `engine/form.h` 的 `form_owner`，补充表格内不规范标记的处理。表单直接位于表格结构下、结束标签提前出现时，后续同表控件仍可关联到该表单。外层表单和显式指定的有效归属优先。单元格内的表单到该格结束时失效，表格外的控件不会沿用表内归属。宿主用例核对提前关闭、缺失结束标签以及外层表单跨表格提交的 GET 参数。

## 654. WebView 折叠内容

[disclosure.inc](../user/webview/disclosure.inc) 参照原版 `details_is_open` 和 `details_toggle` 支持 details、summary 和 open。点击摘要文字可展开或收起内容，内部链接保留导航行为。折叠区域的表单控件保留值和提交顺序。重新排版和切回标签时按源文档位置恢复展开状态，刷新后恢复页面默认值。切换标签仍会重置表单编辑值。

最多处理 16 层嵌套，每个标签页保存 64 个偏离默认值的状态。可点击的摘要与表单标签共用 64 条文字范围记录。尚未验证复杂表格的预排版宽度和非规范嵌套与原版完全一致。

WebView 单独汇编、HTTP 与排版宿主测试通过。桌面脚本新增 `FOLD.HTM`，覆盖展开、输入、再次折叠、切换标签与刷新，待集中回归。

## 655. ACPI 电池与交流适配器的只读方法

[平台电池驱动](../kernel/drivers/platform/acpi-battery.c) 在启动时把受支持的 AML 表达式转换为有序的整数运算。采样时读取已验证的 ACPI NVS 字段，支持位掩码、移位、加减乘除、取余、比较、逻辑运算、Local0 到 Local7、条件返回和方法内的临时状态包。BI 和 APM 继续使用原有的 56 字节记录。

驱动在原有 48 KiB 注册区内最多保存 192 个运算节点。解析失败时回收该方法的节点，表达式嵌套和语句数有上限。运行时每次查询使用独立的临时区，只计算所需的适配器与当前电池，不在位时跳过电池参数。除零或不支持的求值返回未知值。未接入 EC 端口、任意固件写操作或通用 AML 解释器。

宿主测试已验证动态电源切换、在位变化、数值换算、错误隔离及跨 SSDT 采样。使用工作区 fasm2 汇编并运行生成的 [x86-64 代码](../kernel/drivers/platform/acpi-battery-core.inc)，校验全部 14 个返回字段。CI 增加 battery-native，QEMU 的第二个电池夹具改用临时变量换算容量，待集中回归。

## 656. ACPI 私有嵌入式控制器电池字段

[ACPI 电池解析器](../kernel/drivers/platform/acpi-battery.c) 识别 PNP0C09 设备及 EmbeddedControl 地址空间。仅绑定单个已启用、无需全局锁、静态资源明确声明数据端口 0x62 和控制端口 0x66 的控制器。支持嵌套电池直接引用、已解析控制器的完整路径和父级路径引用。可跨后续 SSDT 使用已保存的字段，无需保留原始固件指针。lsmod 显示 ACPI EC 代表已匹配资源，不能据此判断硬件读数是否正常。

[端口驱动](../kernel/drivers/platform/acpi-ec.inc) 与 [读事务](../kernel/drivers/platform/acpi-ec-read.inc) 分开实现。读事务按 [ACPI 的 RD_EC 定义](https://uefi.org/sites/default/files/resources/ACPI_1.pdf#page=201) 发送 0x80 和字节地址，等输出就绪后读取数据。驱动串行化端口访问，使用 TSC 和轮询次数限制等待时间。事务发出后遇到超时，当前启动周期内停止发送后续命令，避免把迟到的数据当成下一次回复。每次系统调用最多读取 32 个不同的 EC 地址，重复引用使用同一次采样的值。

宿主 C 和原生 x86-64 模拟端口检查通过，完整内核单独汇编通过。驱动清单的 QEMU 用例已增加 EC 资源声明，待集中回归。共享接口、动态资源、主动查询事件、控制器写入以及先于控制器定义的跨设备引用尚未支持。实体 EC 未验证。

## 657. ACPI 电池跨表前向引用

[启动表收集代码](../kernel/drivers/platform/acpi-battery-tables.inc) 将已校验的 DSDT 和最多 32 张 SSDT 的 AML 起止地址暂存在启动栈。驱动先定位私有 EC，再解析对应作用域内的地址区域和字段，最后按原始表顺序注册电池和适配器。没有可用 EC 时跳过中间两步。启动后采样只使用已保存的字段与运算。

电池、控制器设备、OperationRegion 和 Field 可以分散在不同的表中，支持重新打开控制器作用域。控制器资源方法可以返回设备内的命名缓冲区。区域偏移和长度可引用已声明的整数常量及短别名链，物理地址仍须通过 NVS 范围检查。重复的控制器、重名 EC 区域或字段，以及重新声明控制器锁和端口归属的作用域都会使 EC 绑定失效。最多记录 8 个 EC 区域和 64 个字段。

宿主检查覆盖四张表的全部 24 种排列。原生 x86-64 夹具使用内核表收集和解析代码，覆盖控制器晚于电池、缺少 DSDT、超出 SSDT 上限。表查找与端口均由夹具模拟，未覆盖完整固件启动。仍未支持依赖运行期硬件状态选择端口的资源方法。

## 658. ACPI 表与中断控制器查看器 ACPINFO

对照 32 位 `drivers/devman/acpinfo` 的 `print_rsdt` 和 `print_madt`，新增原生 [ACPINFO](../user/acpinfo/acpinfo.asm)。在“运行”中输入 `acpinfo`，方向键、Page Up、Page Down、Home 和 End 浏览记录。F5 重新读取启动快照，F2 保存到 `/ACPI.LOG`。原版由驱动写入 `/sys/drivers/acpi.log`，当前使用应用手动导出，便于直接从 FAT32 根目录取回。查看器和 PCIDEV 共享窗口、翻页及分批写文件逻辑。

[平台驱动](../kernel/drivers/platform/acpi-info.inc) 在启动时收集 RSDP、校验通过的 XSDT 或 RSDT 及其直接引用的表头。第一张有效 MADT 另解析本地 APIC、I/O APIC、IRQ 覆盖、NMI、SAPIC、平台中断和 x2APIC。保留固件表物理地址，跳过未知中断子类型，遇到长度错误时停止解析该表并显示提示。仍受当前 ACPI 低 4 GiB 映射限制。

只读系统调用 [SYSTEM_ACPI_SNAPSHOT](../user/common/acpi-info.inc) 使用操作号 135。RSI 传目标缓冲区，RDX 传字节容量，两者为零时查询记录数量。每条 48 字节，最多 2048 条，超过上限时最后一条显示截断提示。应用不能通过此接口读取任意物理内存。

完整内核、ACPINFO、PCIDEV 单独汇编通过。宿主测试执行原生采集与报告格式化代码，验证合成表、损坏记录、容量和地址覆盖。QEMU 中的窗口操作与 FAT32 导出待集中回归。

## 659. PCI 设备资源和桥接窗口

对照原版 `drivers/devman/pci/probe.c`，新增[只读资源解析](../kernel/drivers/bus/pci-resources.inc)。[SYSTEM_PCI_RESOURCES](../user/common/pci.inc) 使用操作号 136，沿用 PCI 枚举的游标和访问开关。每个功能返回最多 8 条 24 字节记录，首条包含数量、设备 ID、命令字、IRQ 线和引脚。普通设备和 PCI 桥另列已分配的 BAR、扩展 ROM，桥还列出总线编号、I/O、内存和可预取窗口的首尾地址。不会向已运行的设备写入探测值，因而不提供 BAR 容量。IRQ 字段来自配置空间，未解析 ACPI 路由。

PCIDEV 用 F3 切换视图，F5 重扫，F2 分别保存到 `/PCI.TXT` 和 `/PCIRES.TXT`。两种视图复用同一块内存，资源列表空间不足时按完整设备截断并提示。内核、PCIDEV、ACPINFO 临时汇编及宿主资源解析用例通过，QEMU 窗口和导出检查已补，待集中回归。

## 660. PCI 能力链与中断模式

对照原版 `drivers/devman/pci/pci.c` 的 `pci_find_capability`，将[标准能力链遍历](../kernel/drivers/bus/pci-capabilities.inc)提取到总线层，供网卡 D0 唤醒、VirtIO 传输层和设备查看器共用。支持普通设备、PCI 桥及 CardBus 的表头位置，用位图拦截循环指针。保留相同能力 ID 的不同条目，便于按类型查找 VirtIO 通知区。

新增 `SYSTEM_PCI_DETAILS` 操作号 137，在设备资源后追加最多 48 条能力记录。操作号 136 保留原缓冲区大小。[PCIDEV](../user/pcidev/capabilities.inc) 的 F3 视图及 `/PCIRES.TXT` 现在列出电源状态、子系统 ID、MSI 配置向量数与上限、MSI-X 表和挂起位图所在 BAR 及偏移、PCIe 当前与最大链路速率和宽度。仅查看配置，未启用消息中断或分配向量，未遍历 PCIe 扩展能力链。

内核和查看器临时汇编通过。宿主测试覆盖完整 56 行批次、循环链、配置空间末端、网卡唤醒以及 VirtIO 多条厂商能力、64 位 BAR 和通知区校验。QEMU 检查已扩展，待集中回归。

## 661. PCIe 扩展能力与 ECAM 资源报告

对照 32 位 `drivers/devman/pci/pci.c` 的 `pci_find_ext_capability`，新增[扩展能力遍历和按 ID 查找](../kernel/drivers/bus/pci-extended.inc)。通过 ACPI MCFG 声明的段 0 映射访问单个设备的 4 KiB 配置页。遍历从 `0x100` 开始，用位图检测循环，保留未知 ID 和版本。操作号 138 的 `SYSTEM_PCI_EXT_CAPS` 沿用 PCI 访问开关，RDX 提供 BDF，RSI 指向最多 960 条 24 字节记录的缓冲区，返回实际条数或错误码。

PCIDEV 对声明支持 PCIe 的设备追加扩展记录。F3 视图及 `/PCIRES.TXT` 展示 AER 错误状态、设备序列号、ACS、ATS、ARI 下一功能号、SR-IOV 虚拟功能配置和首个可调 BAR 的当前容量。固件未提供 ECAM 时保留原有列表。报告可能包含硬件序列号，公开分享前请检查。当前只读取配置，不改动错误状态、不启用虚拟功能、不调整 BAR。

内核、PCIDEV、ACPINFO 和 Setup 探针独立汇编通过。宿主测试使用合成 MCFG 和模拟映射执行实际查找、配置读写、系统调用处理与文本格式化，覆盖映射复用和切换、循环链、末端截断及容量上限。QEMU 双根端口和权限检查已扩展，待集中回归。

## 662. PCI 总线拓扑与稀疏 ARI 功能枚举

对照 32 位 `drivers/devman/pci/probe.c` 的 `pci_scan_slot` 和 `next_ari_fn`，新增[总线拓扑扫描](../kernel/drivers/bus/pci-topology.inc)。运行内核在核心自检后、设备驱动初始化前建立段 0 的 BDF 位图和直接上级桥索引。公共枚举器按位图查找候选项，返回前复读设备 ID，已移除的功能会跳过。用户态从 BDF 0 发起枚举时重建索引，PCIDEV 按 F5 即可重新扫描。

对固件已开启 ARI 转发的 PCIe 根端口和下行端口，沿扩展能力中的下一功能号查找 0 到 255 之间的稀疏功能。缺少 ECAM、链条倒退或目标不存在时，仅对相应总线补查其余编号。普通总线仍遵守传统多功能位。用桥的次级总线号确认直接上级，多个桥声明同一总线时不猜测归属。PCIDEV 的资源视图和 `/PCIRES.TXT` 通过 `via` 显示上级桥，`ARI fn` 显示完整功能号。当前不主动修改端口转发设置，新增设备仍需重扫，未实现热插拔后的自动驱动绑定。

内核、PCIDEV 和 ACPINFO 临时汇编通过。宿主定向测试验证跨编号空洞、功能 255、末尾 BDF、多级桥、重复总线声明、拔除和回退路径。合成场景复用索引遍历九个功能只读取九次设备 ID，未测量真机启动耗时。QEMU 的桥接存储和上级桥报告检查待集中回归。

## 663. ACPI PCI INTx 中断路由

对照原版 `drivers/devman/pci_irq.c` 的 `acpi_pci_irq_lookup` 和 `pci/pci.c` 的引脚换算，新增[静态路由解析](../kernel/drivers/platform/acpi-pci-routing.h)和[平台查询接口](../kernel/drivers/platform/acpi-pci-routing.inc)。核心自检后收集 MADT、DSDT 和 SSDT，与电池、EC 共用一次 AML 名字空间扫描。按段 0 的根桥、起始总线号和下级设备 `_ADR` 找到最近的 `_PRT`。没有匹配项时逐级换算 INT 引脚，ARI 总线按槽号 0 计算。

支持直接 GSI、零参数方法直接返回的静态包、命名包和 PNP0C0F 链接设备。链接仅接受索引 0、单个已分配 IRQ 或 Extended IRQ 的静态 `_CRS`。传统 IRQ 会核对 MADT 覆盖。无法求值的下级表、冲突项或不明桥归属不推断路由。名字空间深度上限 12，最多保留 256 个相关节点和 1024 条路由。未实现动态 AML 方法、链接重分配、CardBus 特例及 I/O APIC 编程。

资源接口 136、137 在功能记录的保留字段返回有效标记和 16 位 GSI。PCIDEV 的 F3 视图及 `/PCIRES.TXT` 显示解析出的 INT 引脚和 GSI，未解析时保留原有 IRQ 线和引脚。该记录描述 INTx 布线，不代表设备当前使用 INTx。MSI/MSI-X 状态见独立能力行。

完整内核、PCIDEV 和 ACPINFO 临时汇编通过。宿主执行实际生成的 x86-64 代码，验证跨表链接、两级桥、ARI、下级表优先、IRQ 覆盖、冲突和无效表，原电池、EC 和 PCI 资源定向测试通过。镜像、QEMU 与真机验证待集中进行。

## 664. Realtek 网卡 PCI INTx 唤醒

参考原版 `drivers/ethernet/RTL8139.asm`、`RTL8169.asm` 和 `drivers/devman/pci_irq.c`，新增[平台 INTx 路由](../kernel/drivers/platform/pci-intx.inc)及[Realtek 中断收发](../kernel/drivers/net/pci-irq.inc)。RTL8139、RTL8139C+、RTL8169、RTL8168 和 RTL810x 绑定成功后尝试开启收发完成与错误中断。使用 BSP 向量 `0x2d`，中断入口屏蔽对应线路再由公共分发器发送 EOI。桌面循环确认中断来源、清除已观察到的状态、处理 DMA 队列，最后重新开启线路。保留定时轮询以检查载波和处理剩余数据包。

首版只服务一块网卡，要求直接 ACPI 路由、低电平触发、GSI 至少为 16、MADT 中基址为 0 的已映射 I/O APIC 覆盖该引脚、目标重定向项已屏蔽且无待处理请求。MSI 或 MSI-X 已启用、链接设备间接路由、无法核实控制器或寄存器回读失败时保留轮询。中断来源不符时恢复原有屏蔽项并退回轮询，未实现多个设备共享线路的处理器链。

PCIDEV 的 F3 视图和资源报告中，`armed` 表示网卡已绑定该路由，`seen` 表示已发生中断。内核、PCIDEV、ACPINFO 独立汇编通过。模拟寄存器测试覆盖路由准备、屏蔽与重新开启、处理期间新事件、未认领中断和失败回退。宿主 ACPI、PCI 报告用例通过。未启动 QEMU 或真机验证实际中断交付和收发。

## 665. Intel 和 Realtek 网卡单向量 MSI

对照原版 `drivers/ethernet/i8254x.asm` 的 ICR、IMS、IMC 操作和 `drivers/include/uapi/linux/pci_regs.h` 的消息布局，实现[单向量 MSI](../kernel/drivers/platform/pci-msi.inc)。网卡事件保持屏蔽时保存旧配置，将消息投递到 BSP 的 `0x2e` 向量。支持 32 位和 64 位消息地址及按向量屏蔽，逐项读回后才启用。已由固件启用的 MSI 或 MSI-X 不接管。配置失败时先关闭消息，再恢复地址、数据和原屏蔽位。

[网卡中断入口](../kernel/drivers/net/pci-irq.inc)由 Intel 82542、8254x 铜缆和光纤、82574L、当前已匹配的 I218 以及上一节的 Realtek 驱动共用。MSI 不可用时尝试 INTx，配置条件不满足时继续轮询。中断只记录待处理状态并由公共分发器发送 EOI。桌面循环读取 Intel 的 ICR 或写回 Realtek 的 ISR 后处理队列。82576 的扩展中断路径仍待实现，继续使用原有轮询。没有新增主机网卡 PCI ID，也没有启用 MSI-X。

PCIDEV 在 MSI 能力行标记 `armed` 或 `seen`。内核、PCIDEV 和 ACPINFO 临时汇编通过。模拟寄存器用例覆盖消息地址宽度、屏蔽位、读回失败回滚、Intel 收发与链路事件、Realtek 回退和报告状态。已扩展 QEMU 82574L 场景，在双向流量后核对同一 BDF 的 MSI 交付标记，尚未启动镜像验证。

## 666. Intel 82576 的 MSI-X

[平台驱动](../kernel/drivers/platform/pci-msix.inc)保存并配置三个消息表项。[82576 驱动](../kernel/drivers/net/i82576-irq.inc)对照 QEMU 的 [BAR3 布局](https://raw.githubusercontent.com/qemu/qemu/master/hw/net/igb.c)和[中断映射](https://raw.githubusercontent.com/qemu/qemu/master/hw/net/igb_core.c)，分别将队列 0 的接收、发送和链路事件送到 BSP 的 0x30–0x32。中断入口记录事件，网络循环确认 EICR。要求表位于 BAR3 起点、PBA 偏移 0x2000。配置失败时恢复后尝试 MSI、INTx 或轮询。暂未分配多队列或跨核分发。

PCIDEV 的 F3 页面和导出报告显示向量状态。宿主机模拟寄存器与报告检查通过。CI 已加入 igb 双向流量后的向量交付检查，尚待 QEMU 和实机验证。

## 667. MOS3DE 贴图演示

[原生应用](../user/mos3de)从原版提取 24 个顶点、3600 项正弦表和 64×64 贴图，保留定点旋转和投影，扫描线按客户区裁剪。通过 `/KOLIBRIOS/3D/MOS3DE` 启动，窗口内上下移动指针改变缩放，Esc 退出。宿主机执行 `python3 -B user/mos3de/check.py` 对比资源并以 ASan 和 UBSan 检查 360 个角度和 7 档缩放，需相邻的原版源码目录。应用已单独汇编，桌面交互待验证。

## 668. futex 等待队列

对照原版 `posix/futex.inc`，将[等待和唤醒](../kernel/app/futex.inc)改为队尾入队、从队头查找同一地址。私有等待按进程隔离，共享等待按映射地址跨进程匹配。超时、退出、解除映射时清理等待节点，系统调用 ABI 保持不变。新增 Ring 3 用例让线程以槽号逆序入队，检查唤醒顺序。内核及探针已单独汇编，等待整机回归。

## 669. UnRTF 正文 Unicode 转换

沿用 [GNU UnRTF 的解析树和输出模块](../user/unrtf/PORTING.md)，处理组内的 `\ucN`、带符号的 `\uN` 和 UTF-16 代理对。文本及 VT 输出 UTF-8，HTML、WPML 使用数字字符引用。PostScript 支持 ISO Latin-1，LaTeX 支持常用重音与标点，无法表示时保留回退文本。宿主检查包含 7 项原版输出哈希和 6 项 Unicode 用例。尚未用外部 WPML 阅读器验证。

## 670. 3DTCUB10 原版汇编移植

[3DTCUB10](../user/3dtcub10)保留原版 x87 旋转、面朝向判定和定点三角形扫描，复用 128×128 贴图与 6×9 字体。窗口为 800×600，按键退出。宿主机执行 512 帧原生代码，检查范围和贴图明暗变化。两个演示共用一次桌面回归会话，尚未在 QEMU 运行。

## 671. 线程优先级与 TINFO

原版 51.3、51.4 对应原生系统调用 10 的子号 39、40。RSI 传入存活线程的 TID，-1 指当前线程。设置时 RDX 传 0–255，返回旧值。BSP 和 AP 在选择就绪线程时使用倒计数，0 和 1 每轮均可运行，N 大于 1 时每 N 次候选机会选中一次。此值不代表固定 CPU 百分比。

线程快照沿用 120 字节布局，在偏移 116 返回优先级。TINFO 在右上角显示该值。探针覆盖范围校验、PID 与 TID 区分、阻塞线程和恢复后的读回，实际多核调度效果待 QEMU 验证。

## 672. 命名共享内存

[原生进程接口](../user/common/shared-memory.inc)新增 41、42，对应原版 68.22、68.23。名称区分大小写，长 1–31 字节。打开时可选独占创建、缺失时创建及写权限。创建者可写，其他进程仅在创建者授权后才能申请写映射。重复打开沿用当前进程映射。关闭按名称操作，最后一个映射关闭后释放页面。保留整数键接口及 1 MiB 限制。解除映射时一并取消对应的私有 futex 等待。双进程探针已编译，运行结果待集中回归。

## 673. 原版菜单文件和 TFTPC 文本传输

[MENU](../user/menu) 支持 `/SYS/@MENU` 与 `menu`，默认加载 `/SETTINGS/MENU.DAT`，也能指定菜单文件。复用原版英文菜单、图标、CP866 字体和按钮尺寸。宿主检查覆盖 15 页、115 项菜单定义及异常输入。当前子菜单在同一窗口的第二栏显示，尚缺原版浮动子窗口和失焦关闭。条目数量不代表相应应用均已移植。

[TFTPC](../user/tftpc) 通过 F6 或按钮在 Octet 和 NetASCII 之间切换。保持 Octet 为默认值，文本模式跨包保留 CR 状态和待发送字节。宿主机执行 374 组往返和两个非法 CR 用例，网络交互待集中回归。

## 674. EHCI 高速存储

参照原版 `drivers/usb/ehci.asm` 移植 [EHCI 主机驱动](../kernel/drivers/usb/ehci.inc)，接入固件交接、控制器复位、根端口枚举和异步 QH/qTD。控制与批量传输共用独立 DMA 页，停止调度后才复用描述符。与 xHCI 共享配置描述符校验、接口查找和 SCSI BOT 命令处理。现阶段支持一个启动时直连的高速存储设备及其多个 LUN。尚缺多设备并行、周期调度、集线器分离事务及 OHCI、UHCI 配套驱动。

QEMU 首次验证发现读取端口使能状态时使用了字节访问。改用 32 位 PORTSC 访问后，已从 `/usbhd0/1/usbtest.txt` 读到指定内容。定向用例还验证了只读盘拒绝写入、同端口换盘、读取新盘独有内容和写文件。关机后用独立 FAT32 模型核对持久化数据。参见 [QEMU EHCI 端口实现](https://raw.githubusercontent.com/qemu/qemu/master/hw/usb/hcd-ehci.c)和[定向检查](TESTING.md#ehci-高速存储)。实体控制器尚待验证。

## 675. EHCI 多端口和热插拔

[EHCI 主机驱动](../kernel/drivers/usb/ehci.inc)按 HCSPARAMS 报告的端口数扫描，使用一基端口号分配 USB 地址。每个端口独立维护 BOT 状态、端点切换位和复位期限。端口同时接入时可分别消抖，复位和分配地址依次完成。单个连接变化只撤销本端口的逻辑单元。EHCI 与 xHCI 共用的磁盘表按两类控制器容量计算。

在 QEMU 的 1、4 号端口分别验证开机双盘和空控制器启动后同时插入双盘。两种场景均通过读写隔离、只读保护、换盘和 FAT32 落盘核对。仍只启用一个 EHCI 主机，异步队列串行传输，尚不支持经外部集线器枚举。

## 676. 原版 60 号线程 IPC

[原生接口](../user/common/process.inc)在系统调用 10 中增加接收区注册 43 和发送 44。每线程可注册一块私有堆页中的 25–4096 字节，记录包括 64 位发送方 TID、长度和负载。队列锁保护追加和消费，释放内存或线程退出时清除注册。同一页不能同时由两个线程认领。事件掩码扩为 32 位以容纳 `EVENT_IPC`，保留原有进程和线程邮箱。

双核 QEMU 通过 [TINFO 线程探针](../tests/stage2-desktop/thread-info-probe.asm)，覆盖线程优先级、队列等待、新旧消息共存、线程退出和槽位复用。独立双进程探针待集中回归。

## 677. MENU 级联与 KFar 双栏文件管理器

[MENU](../user/menu)通过单个异形窗口展示最多四栏级联，菜单外的透明区域允许点击穿透。支持失焦关闭、外部点击和 Esc 逐层返回。由于窗口按进程分配，各栏共享一个窗口和焦点。

[KFar](../user/kfar)复用现有 KFM 文件操作，移植双栏、批量选择掩码、排序、复制移动、目录操作和 F3 文本及十六进制查看。F4 暂用 TinyPad，仍缺原内置编辑器、归档插件、F12 多屏以及创建和访问时间排序。桌面目录生成器、菜单和 MyKey 快捷键导入已改指 KFAR。QEMU 使用临时桌面盘验证桌面图标、MENU 逐层启动和 F10 退出。宿主用例覆盖菜单命中区域、键盘事件及文件管理器控件。

## 678. UHCI 直连全速 USB 存储

[UHCI](../kernel/drivers/usb/uhci.inc) 参照原版 `drivers/usb/uhci.asm` 接入 PCI I/O、固件接管、复位、帧列表和根端口轮询。[传输代码](../kernel/drivers/usb/uhci-transfer.inc)构造深度优先 TD 链，按端点包长拆分请求，处理短包、STALL 和数据切换位。[直连设备枚举](../kernel/drivers/usb/usb12-bot.inc)由 UHCI 与 EHCI 共用，通过已有 BOT 和 SCSI 代码发布磁盘。

QEMU 的 PIIX3 UHCI 与 EHCI 各通过开机双盘和同时热插拔两个场景，检查写保护、换盘、另一块盘持续可用和持久化。本阶段先接入单主机直连全速存储，后续多控制器和集线器支持见第 685、689 节。

## 679. 长目录记录与 KFar 内置编辑器

[长目录记录](../user/common/dirent.inc)保持 1024 字节。在 1016、1020、1022 处分别返回创建日期时间、访问日期和创建时间百分秒字段。FAT32、EXT、exFAT、NTFS 和 XFS 在目录批读时填充可用数据，不可用时返回零。32 字节和 256 字节记录维持原布局。FAT32、ext4 和 exFAT 探针已补断言并汇编，等待集中回归。

[KFar](../user/kfar/PORTING.md) 增加 Ctrl+F8、Ctrl+F9 排序，F4 打开内置 UTF-8 编辑器，F2 保存，Shift+F2 另存，F7 搜索。编辑限制为 512 KiB。保存前比较原始数据并检查介质代次，外部修改检测与写入仍有时间差。QEMU 编辑带中文及 CRLF 的文件后，通过宿主 FAT32 解析器确认保存内容。归档插件、F12 多屏和高级搜索设置仍待移植。

## 680. MTDBG 离线映像查看

[原生 MTDBG](../user/mtdbg) 移植原版表达式解析、GNU map 符号和命令历史，支持装载、重读、十六进制查看、常用 x86-64 指令显示和进程列表。无法识别的指令显示为 db 字节。桌面开发菜单和 MENU.DAT 均接入该程序。QEMU 已打开 KFar 原生文件并核对基址。当前内核缺少完整的跨进程调试接口，实时断点和单步尚未实现。

## 681. OHCI 和跨控制器混挂

[OHCI 驱动](../kernel/drivers/usb/ohci.inc)沿用原版 `drivers/usb/ohci.asm` 的寄存器定义，接入固件交接、根端口供电和复位、HCCA 完成队列及控制和批量传输。设备枚举复用 UHCI 与 EHCI 的直连端口逻辑。QEMU 已验证开机双盘和同时热插拔，集线器和多控制器支持见第 689、691 节。周期调度和 Boot 键盘见第 695 节。

四类主机混挂发现启动盘占用一个卷位后，第四块 USB 盘无法挂载。物理卷槽现与块层对齐为六个，临时卷索引改为 6–15，镜像卷从 16 起。Files、KFM 系列和系统监视器同步更新。磁盘信息调用保持 144 字节，单个回复最多描述四个分区。[混挂用例](../tests/stage2-desktop/check-usb-hosts.py)和系统监视器的 FAT32、EXT、exFAT 容量用例已通过。

## 682. 按路径读取和按索引列目录

原版 70.0、70.1 对应原生 SYS_MUTATE 的 31 和 32。RSI 为路径，RDX 为目的缓冲区，R9 为 64 位字节偏移或首条可见记录索引，R10 为请求字节数或记录数。RAX 返回 0 表示完整，1 表示短读，负数表示错误。RDX 返回实收数量。目录接口另用 R9 返回总条数，请求零条可仅查总数。每条记录沿用 1024 字节长目录格式。

临时描述符随调用释放，不占公开文件槽。四核 QEMU 原生探针已通过。目录时间探针改用独立缓冲区，避免覆盖后续大文件持久化测试的输入。

## 683. KFM2、KFar ZIP 与 STR_DOUBLE

[KFM2](../user/kfm2) 复用原版 Eolite 设备图与图标映射，使用原生 KFM 的卷选择和文件操作。左上角图标、桌面文件管理器菜单、MENU.DAT 和 MyKey 导入均指向独立入口。Eolite 仍打开单栏 Files。QEMU 已验证桌面启动和 Tab 切换双栏。

[KFar](../user/kfar) 用 Enter 浏览 ZIP，Insert 多选，F5 向另一栏提取。复用 Unz 的 DEFLATE、CRC 和路径校验。已在 QEMU 提取后从 FAT32 读回核对。当前最多 2048 项，文件大小和偏移限 32 位，尚不支持加密、修改压缩包或 7z。

[STR_DOUBLE](../user/str_double) 通过 `/SYS/DEVELOP/STR_DOUBLE` 启动。复用原版 x87 压缩 BCD 转换，支持十进制转单精度、双精度以及单精度位模式反向转换。宿主检查已覆盖负零、无穷、NaN 和越界输入。

## 684. 原版 68.29 环形内存

[双映射实现](../kernel/app/ring-memory.inc)通过原生进程调用 10 的 45、46 子号分配和释放。RSI 给出页对齐容量 N 或原始基址，分配返回的连续 2N 字节由同一组 N 字节物理页映射两次。每进程当前可同时保留七个环，每环最多 64 MiB，读写且不可执行。内存统计仅计一次，分配失败、主动释放和进程退出都回收页。四核 QEMU 验证跨边界读写、内核拷贝、旧映射失效和同址重建。

## 685. UHCI 多控制器

[UHCI](../kernel/drivers/usb/uhci.inc) 按 PCI 顺序枚举，跳过重复的 I/O BAR。每个控制器维护自己的帧表、QH、TD、数据缓冲和端口复位状态。上限为八个主机共享十六个直连端口，文件系统仍有六个物理卷槽。QEMU 两个 PIIX3 控制器分别接 1 号端口，在地址相同的情况下通过了开机、同时热插拔、换盘和写入隔离检查。集线器支持见第 689 节。Boot 键盘见第 695 节。

## 686. SynergyC 与输入会话

[SynergyC](../user/synergyc) 通过 Network → Synergy 启动。按原版协议处理握手、屏幕几何、进入和离开、指针、滚轮和键盘。使用 16 KiB 双映射接收环，处理 TCP 分片和跨末尾报文，无需搬移未消费的数据。默认服务器地址为空，需本机点击启用。仅支持明文 Synergy 1.x，限可信网络，不同步剪贴板。

[系统调用 13.139](../user/common/input-session.inc) 由前台任务取得独占会话。远端键盘、按钮与物理设备分别记账。用户按本机 Esc 或所有者退出时，内核撤销会话并释放远端持有的键和按钮。QEMU 本地模拟服务器验证了主动连接、跨环消息头、远端点击、按键和物理 Esc 中断。

## 687. Eolite 单栏文件管理器

[Eolite 5.34](../user/eolite) 复用原版工具栏、侧栏背景、动作资源、调色板及 KFM2 的图标和文件操作。支持路径输入、文件预选、历史导航、设备列表、右键菜单和批量打开。桌面图标、MENU.DAT 和 MyKey 导入均已接入。原有 Files 保留在 System → File Managers → Files。QEMU 已检查单栏选择、KFM2 双栏切换、KFar 启动以及新版 Files 入口。后台操作见第 694 节。

## 688. 进程私有内存块

原版 68.11、12、13、20 对应的功能接入原生 SYS_PROCESS 的 47～50 子功能。每个进程可用 34 MiB 独立空间，按页分配。调整大小时优先原地扩展，空间不足则搬移，失败保留原块。释放时清理关联的 IPC 与 futex，进程退出时回收。原有连续堆接口仍可使用。

## 689. UHCI 和 OHCI 下游集线器

[USB 1.1 集线器](../kernel/drivers/usb/usb1-hub.inc) 参照原版 hub.inc 处理端口供电、消抖、复位和断开。每个控制器独占自己的地址零枚举流程。两种控制器共享 16 个下游端口记录，最多串联五层集线器。下游支持全速 BOT 存储和 Boot 键盘。QEMU 已验证两级集线器开机双盘、只读保护、换盘与持久化。热拔内层集线器时，OHCI 可能先对消失的设备发起传输。超时后暂停控制和批量调度，确认帧号前进且完成队列安全后再回收描述符。两种控制器都已通过分支移除、相邻盘读取和新盘重接测试。

## 690. Eolite 设置和字体

Eolite 读取 APP.INI 中的窗口位置、大小和默认目录，按 SYSTEM.INI 和系统配色绘制 Tahoma 字体。按 F10 打开设置，空格切换大图标、隔行底色、粗体或设备名称，左右键调整字号和行高。Enter 保存，Esc 取消。保存前重新读取共享配置，保留其他应用的段落。QEMU 已验证默认浅色主题下保存和重新启动，深色配色仅通过宿主测试。

## 691. 多块 EHCI 和 OHCI 控制器

[PCI 扫描](../kernel/drivers/usb/usb12-pci.inc) 按功能号检查 BAR，跳过重复映射。空控制器保留热插拔能力。EHCI 和 OHCI 各允许八个控制器、各共享 32 个根端口记录。每个控制器有自己的寄存器映射、DMA 页、队列、地址零复位锁和故障状态。块层仍有六个物理介质槽。

QEMU 分别用两块 EHCI、两块 OHCI 检查开机和运行时接入，两块盘都使用各自总线的地址 1。换掉第一块盘后，第二块盘的数据仍能读取。Shell 的 `lsmod` 统计工作中的 EHCI、OHCI、UHCI，存储按设备计数，集线器单列。尚未做实体板卡验证。

## 692. 整文件加载与 KPCK

`SYS_PROCESS` 子功能 51 对应原版 68.27、68.28 的整文件加载。RSI 指向 UTF-8 路径，RAX 返回私有块基址，RDX 返回有效字节数，调用者用 `PROCESS_BLOCK_FREE` 释放。空文件也返回可释放的块。失败时 RAX 为负，RDX 为零。

[内核解包](../kernel/app/kpck.inc) 复用 KPack 的 LZMA 解码代码，支持方法 1、65、129 及相对跳转还原。压缩源和解压结果在处理过程中必须同时放入 34 MiB 私有块区。

## 693. Personal 配色表

在运行框输入 `personal`。原生 [Color Table](../user/personal) 从原版汇编提取名称和 DTP 字段顺序，按四页显示 48 个颜色值。左右键或箭头按钮翻页，点击一行复制十六进制颜色值。QEMU 已核对页序、默认皮肤颜色和剪贴板读回。

## 694. Eolite 后台文件操作

[后台进程](../user/eolite/worker.h) 用 `-v0` 复制、`-v1` 移动，`-d` 仅处理已确认的删除列表。执行前检查剪贴板代次及源文件状态，支持分块传输、取消和父窗口刷新。文件同名时可替换、跳过或取消，并可在本次操作中记住选择。按 R 替换、S 跳过、Esc 取消、空格记住选择。同名目录可合并，保留跳过的文件和只读目标。移动完成后只删除已经移空的源目录。同卷操作会检查 FAT 长短名，防止将目录复制到自身。

## 695. UHCI 和 OHCI 键盘

[USB 1.x 键盘](../kernel/drivers/usb/usb1-keyboard.inc) 匹配 HID Boot Keyboard 接口，使用 1、2、4、8、16、32 毫秒六级周期调度。UHCI 在控制和批量队列之前挂接中断队列。OHCI 从 HCCA 的 DoneHead 同时回收键盘与存储传输，校验描述符地址和链长。锁定键灯通过 SET_REPORT 更新。

键盘与 xHCI 共享按键、修饰键和重复状态。拔出设备时释放其持有的键。QEMU 关闭 i8042 后验证直连、经集线器热插拔、同总线磁盘读写与多键盘事件。低速传输标志已接入，实体低速键盘尚待验证。后续的键盘报告描述符解析见第 698 节。

## 696. 按线程 ID 终止与进程热键

原版 18.18 对应原生 `PROCESS_THREAD_TERMINATE`。按线程生命周期内的 TID 终止工作线程，清理 futex 与 IPC，旧 TID 不影响复用的槽位。目标为其他进程的主线程时请求进程关闭，本进程主线程不能通过此接口终止。

原版 66.4 和 66.5 对应 `PROCESS_HOTKEY_REGISTER` 和 `PROCESS_HOTKEY_UNREGISTER`。按 Set 1 扫描码和左右 Alt、Ctrl、Shift 匹配按下与释放事件，失去焦点后仍可用 EVENT_KEY 等待。系统最多注册 256 项，每个进程保留最近 120 条事件。参数和返回值见 [process.inc](../user/common/process.inc)。

## 697. NumCalc、Copy2 和 KFar

- 运行 `numcalc` 后，每次单独按下 NumLock 都会打开计算器。常驻进程通过命名共享区避免重复启动。
- 运行 `copy2` 打开原版双路径复制窗口，支持粘贴路径、同名覆盖确认和取消。
- KFar 在普通目录或 ZIP 面板中按 Alt 加字母或数字开始快速定位，继续输入可匹配最长 64 个字符。Ctrl+Enter 查找下一项，Ctrl+Shift+Enter 查找上一项，Esc 退出。Ctrl+Shift 同时会触发系统键盘布局切换。

## 698. USB 1.x 键盘和媒体键报告

[UHCI 和 OHCI](../kernel/drivers/usb/usb1-hid.inc) 复用 xHCI 的 HID 报告描述符解析、按键状态和媒体键映射。每个键盘接口独立保存布局、数据切换位和重复状态，支持带报告 ID 的输入、键盘灯输出和多键无冲。全速端点可接收 1 到 64 字节，低速上限为 8 字节。普通键盘保留 Boot 协议，拒绝 Boot 的设备可使用已经验证的默认报告布局。传输出错时只清理本接口持有的键。

QEMU 验证普通键盘和同总线存储。扩展用例在测试内核中模拟报告描述符和按键数据，验证短包、八键同时按下、媒体键及丢失释放事件后的恢复。尚未用实体键盘或多接口接收器验证。

## 699. 自定义线程栈和窗口控制

原版 51.1 的自定义线程栈接入 [PROCESS_THREAD_CREATE_IDENTIFIED](../user/common/process.inc)。原生 10.55 返回生命周期 TID 和线程槽号。调用者可用私有内存块指定栈和初始 RSP，线程存活时不能释放、调整或复用该块，也不能将其注册为 IPC 接收区。退出后由调用者负责释放。原有 10.2 仍可创建使用内置栈的线程。

[窗口控制](../user/common/screen.inc) 接受 PID 或存活的 TID，同进程的所有线程共用一个窗口。新增取消激活、查询焦点 PID 和主 TID、最小化当前或全部窗口。批量最小化返回实际变更数量，保留面板及以 @ 开头的驻留程序。

## 700. SkinSel 和 TinyPad

- 在运行框输入 `skinsel` 随机切换当前会话皮肤。优先读取 `/SETTINGS/SKINSEL.DAT`，也可以传入列表路径。默认附带 Default、Grey、Opus Blue、Opus D，原版列表另五项未找到对应资源。切换不改启动配置。
- TinyPad 按原版编辑器规则为 ASM、INC、MAC 文档着色，支持横向滚动、缩放和选区。默认色适配深色背景，可在 `TINYPAD.INI` 的 `[colors]` 中用十进制 R,G,B 覆盖。

## 701. 多页 IPC 接收队列

原版 60 对应的 [原生 IPC](../user/common/process.inc) 延用 10.43 注册和 10.44 发送接口。接收区从单页扩展到 25 至 65536 字节，起点须按 8 字节对齐，可位于私有数据段、堆或私有内存块。消息头和内容均可跨页。注册时检查活跃栈和其他队列的重叠，失败保留原队列。移除或搬移其中任一页会注销队列。

## 702. UHCI 和 OHCI 指针输入

两种控制器通过周期队列读取相对指针和绝对定位板。沿用原版 USBHID 按设备保存输入状态的做法，复用 64 位 HID 报告解析器、坐标换算和滚轮处理。Boot 鼠标的报告缺少完整 X/Y 时回退到三字节协议。断开设备或恢复传输时清理该端点的状态，保留其他设备仍按住的按钮。lsmod 按指针接口计数。

## 703. EXIF 查看器

运行 `exif` 选择 JPEG，或运行 `exif /a.jpg` 直接打开。Files 可按 F8 选择 EXIF，Eolite 和 KFM2 可按 Alt+I。普通回车仍由 KIV 打开图片。修复 Eolite 右键菜单无响应和两款文件管理器 Ctrl+Enter 跳过打开方式的问题。数字键 1 至 4 切页。复用原版 viev_exif 的工具栏和八组共 775 个标签，支持 GPS、厂商备注、内嵌缩略图和原文件另存。厂商私有格式已用 Nikon 样例验证，其他机型的目录布局仍需实测。

## 704. KFar 查看器查找

选中文件按 F3 打开，F7 查找文本，Shift+F7 继续查找。查找框内 F2 切换大小写匹配，F3 切换整词。忽略大小写覆盖 ASCII 和俄文字母。查看器沿用原版前缀匹配算法，分批处理，每次最多 32 KiB，允许取消。文本和十六进制视图都能高亮命中位置。

## 705. 线程信号

原版 68.14 的等待信号接入 [线程信号队列](../kernel/app/signals.inc)。10.56 按 TID 发送，10.57 支持轮询、限时和永久等待。每线程按发送顺序暂存 16 条 24 字节记录。保留原版清零优先级字节的行为，在 RDX 单独返回发送者生命周期 TID，0 表示内核。只要队列尚有记录，`SYS_WAIT_EVENT` 就能观察到 `EVENT_SIGNAL`。复制失败时保留队首。

## 706. 串口枚举与 Terminal

`SYSTEM_SERIAL` 的新操作 `SERIAL_ENUMERATE` 沿用原版 sp_enum 的 88 字节记录，包含 COM 编号、占用标志、驱动名和描述。RSI 指向输出，RDX 设置字节容量，为零时仅查询数量。RAX 返回在线总数，RDX 返回完整写入的条数。枚举涵盖诊断口、板载串口和两台 xHCI 上的 FTDI 与 CDC-ACM。Terminal 按 F2 打开串口设置，F5 刷新设备列表。打开时再次检查设备状态。

## 707. 原版 IPC 示例与 C 接口

运行 `ipc` 和 `ipc right` 并排打开两个实例。按 `0004:HELLO` 的格式输入对方窗口显示的 PID 和消息，再按 Enter 发送。每条最多 20 字节，目前限可打印 ASCII，POP 移除最早一条。窗口使用主线程 TID 调用原生 IPC，保留原示例面向进程的操作方式。

[原生 C 头文件](../user/common/ipc.h) 复用 framework/libIPC 的主要调用名。应用提供 `native_call`，用 `IPCInit` 初始化，`IPCSend` 发送，`IPCWaitMessage` 或 `IPCGetNextMessage` 取消息。消息副本用 `IPCFreeMessage` 释放，结束时调用 `IPCShutdown`。多接收线程需要为各自的 `IPCReceiver` 定义 `IPC_CONTEXT`。消息头含 64 位 TID 和长度。

## 708. 线程异常和页故障恢复

原版 68.24 和 68.25 对应 [10.58 和 10.59](../user/common/process.inc)。每个线程可指定用户态处理入口、异常向量掩码和备用栈顶。发生异常时先清除对应的启用位，再提交 40 字节的异常帧，包含原 RIP、向量、错误码、页故障地址和原 RSP。继续捕获同类异常时需要重新启用。未处理异常沿用进程退出路径。

原版 `EXPT` 约定也适用于原生 64 位程序。受控访问前将标记放入 EDI、恢复地址放入 RSI，访问完成后清空 RDI。只处理用户态页故障，要求目标位于可执行的只读用户映射且不同于故障指令。有效时只改 RIP，保留普通异常掩码。无效目标交给普通处理器。

## 709. HID over I²C

[独立驱动](../kernel/drivers/i2chid/i2chid.inc) 对照原版 i2chid.asm 和 dwi2c.inc 实现 PCI 可见的 Intel LPSS 与 AMD FCH 固定地址探测。核对 DesignWare 签名后，按原版两轮扫描 18 个从地址和三个描述符寄存器。覆盖设备供电命令、复位、报告读取、重复帧过滤和卡住后的释放及复位。传输在桌面循环中分段执行，保存 FIFO 进度。lsmod 单列 I2C HID pointer。

目前只绑定一个能给出完整 X/Y 报告的指针设备，要求固件已开启控制器。尚未实现隐藏在 ACPI 中的控制器发现、控制器休眠唤醒。多指手势见 §713。验证采用寄存器模型，尚无真机结果。

## 710. KFar 编辑器和查看器

编辑器与查看器共用 F7 查找词、大小写选项和整词设置，Shift+F7 续查。编辑器可查找未保存的内容。查看器按 F8 切换 CP866 和 CP1251，Shift+F8 打开编码菜单，另有 KOI8-R、UTF-8 与 UTF-16。带 BOM 的 UTF-16 自动识别字节序，其余默认按 UTF-8 打开。

## 711. MeView

`mv /a.bmp` 打开图片，数字键 1 至 4 分别用于编辑路径、载入、查看文件信息、设置背景。`mv \t /a.bmp` 平铺，`mv \s /a.bmp` 拉伸。支持 1、4、8、24 位 BMP 与 RLE8。最初用主窗内的三个面板，§712 改为独立窗口。`mv boot` 读取原版路径 `/SYS/BGR.BMP`，默认镜像未附带该文件。

## 712. 同进程多窗口

工作线程默认共享主窗口。通过 [窗口控制接口](../user/common/screen.inc) 的 `WINDOW_ATTACH` 可独占一个桌面窗口槽，分别收取键盘、指针和关闭事件。`WINDOW_DETACH` 返回共享模式，线程退出也会释放窗口。此阶段的四线程限制和共用窗口池已在第 719 节调整。

`WINDOW_CHANGE` 可保留指定位置或尺寸，`WINDOW_ACTIVATE` 可按线程 ID 恢复辅助窗，`WINDOW_REQUEST_REDRAW` 可通知同进程指定窗口重绘并保持当前焦点。任务栏按窗口显示标题，点击前台窗口按钮将其最小化，再点恢复。双核测试覆盖任务栏、Alt+Tab、输入分发、窗口槽复用及工作线程异常时的进程清理。任务栏右键菜单见 §715。

[MeView](../user/mv/mv.asm) 的文件、信息和壁纸窗各用一个工作线程，共享解码结果和受锁保护的画布。文件窗确认后按 2 载入。读取失败时保留上一张图片，信息窗显示上次成功解码的文件名和尺寸。

## 713. 精密触摸板和 tpreload

[触摸板解码器](../kernel/drivers/i2chid/touchpad.h) 从 HID 描述符定位触点报告和输入模式，按 ID 跟踪最多五个触点，处理一帧多触点及跨包的混合报告。支持单指移动、双指滚动、一至三指轻触、轻触拖动和底部按键区。手指先后抬起仍按本次手势的峰值计数。

`/SETTINGS/SYSTEM.INI` 中的 `[touchpad]` 段沿用原版选项。执行 `tpreload` 重新读取该段，可在 dbgboard 查看结果。验证用宿主模型和 QEMU 模拟的 DesignWare 寄存器，尚待真机验证。

## 714. 文件管理器、Slovarik 和 Planet viewer

- Eolite 和 KFM2 增加 Ctrl、Shift 多选和按范围选择。KFM2 的 F5、F6、F8 和 Ctrl+V 复用 Eolite 后台任务，可选择覆盖或跳过冲突、合并目录。单项复制或移动支持指定新名称，目标目录取另一栏。
- `slovarik` 复用原版英俄词典、音标和俄文样例，共 1665 个英语词条。默认词典来自 `/SYS/SLOVARIK.INI`，个人选择保存在 `/SETTINGS/SLOVARIK.INI`。
- `planet_v` 沿用原版 SAS.Planet 离线缓存路径算法和 23 个书签。按 F3 选择已有缓存目录，地图数据由用户提供。初始窗口 485×325，视区随窗口调整大小。可平移、缩放、从最多五层上级瓦片补图和保存书签。

## 715. 任务栏、Services 和电池仪表

对照 `programs/system/taskbar/ctx_menu.asm`，右键任务按钮可以关闭、最小化和恢复对应窗口。菜单用线程 ID 校验目标，恢复后台窗口时保留原焦点。支持 Esc 和点外部取消。TASKBAR.INI 新增 `Attachment`、`RunApplButtons` 和 `ButtonBottOffset`，分别指定上下停靠、是否画出任务按钮和底部边距。面板宽度、清空桌面按钮、左右翻页按钮和九项配色也可配置。

`[ApplicationsPaths]` 支持 Clock、CpuUsage、Run、End、Menu、PrnScr 和 MouseEmul。自定义菜单会收到任务栏位置和尺寸参数，直接截图快捷键会传入 `DIRECT`。

`services` 恢复原版表格、主题色和行距，可用 F2 导出、F5 刷新。原生接口沿用 lsmod 的驱动名、类别和实例数，未公开原版两列内核地址。`bi` 在工作区右下角显示电池仪表，支持 Ctrl+Alt+B 隐藏和恢复，保留多电池切换和剩余时间。

## 716. 处理器温度与 RAM 盘信息

`cpuid` 按 4 进入 Sensors，PgUp 和 PgDn 翻页。`SYSTEM_CPU_DTS_INDEX` 按启动枚举序号请求本地 DTS，返回 APIC ID、采样状态和毫摄氏度。应用处理器通过核间中断读取自己的传感器，主处理器不阻塞等待。超线程同胞可能共用物理传感器。

K10Temp 对照 `drivers/sensors/amd_nb.c` 匹配 AMD 和海光根桥，按总线枚举顺序将等价根桥分配给各节点，同一节点的 Tctl 和 CCD 使用同一组的首个根桥。分组不完整时不写 SMN 选择寄存器。温度补偿仅对 Family 17h 生效，在完整的 48 字节品牌串内查找型号，允许有厂商前缀。温度测试使用模拟读数。

`rdinfo` 默认查询 `/rd/1`，也接受其他挂载路径。`SYSTEM_VOLUME_SPACE` 在 R8 增加分配单元大小，保留原有总量和空闲字节返回值。

## 717. CMD 和控制台示例

`cmd` 使用独立命令解析器和 Terminal，复用 Shell 的行编辑、文件操作和脚本读取代码。从 `/AUTOEXEC.CMD` 启动，输入 `/example` 执行示例。支持 `cp a+b`、`rn a+b`、`param&hello world`、`.hello` 和 `ends`。命令脚本不能嵌套。示例文本转成 UTF-8，复制源改为镜像自带的 EXAMPLE.CMD。遇到同名目标会中止脚本并保留原文件。

原版 CMD 使用进程表序号和自定义 IPC 消息。原生版用 PID 操作进程，HELLO 和 PARAM 通过前台控制台通道接收输入、输出文本，在标准程序头后放置 `CMDIPC64` 标识。Terminal 的 `--exec+` 模式将 Esc 交给前台程序，用于取消 PAUSE，普通终端快捷键维持原行为。

## 718. Weather

Weather 复用原版 C 代码中的 JSON 解析器，随应用保存源码和许可。运行时依次查找 /SETTINGS、/KOLIBRIOS/SETTINGS、/SYS/SETTINGS 下的 WEATHER.JSON。修改设置时可以将系统配置复制到 /SETTINGS 下，已有文件解析失败时会提示错误。

默认通过 Open-Meteo 查询莫斯科天气，无需令牌。使用 OpenWeather 时需显式选择 UseProxy 或 AllowInsecureHTTP，后一项会明文发送令牌。QEMU 测试使用本地模拟服务，覆盖查询、图标和手动刷新。

## 719. 多线程窗口与 THREAD 示例

每进程支持 16 个线程。前四个线程沿用原栈布局，额外线程按需分配 16 KiB 可写、不可执行的用户栈，并留出保护页。进程的参数区与静态数据地址保持不变。

桌面在进程主窗之外另设 15 个全系统共享的辅助窗口槽。每个辅助窗保留独立输入队列、标题和光标，像素缓冲区按需分配。窗口释放后，任务栏重新排列按钮，菜单操作前校验线程 ID。

在运行框输入 `thread` 启动原版 `programs/develop/examples/thread` 的原生移植。点击 CREATE NEW THREAD 会在右下方偏移 16 像素打开下一个窗口。每次启动累计最多创建 15 个子线程。先关闭主窗后仍可从工作窗继续创建，关闭最后一个窗口后进程退出。

## 720. 剪贴板示例

`clip_put` 写入原版 CP866 示例文本，也可删除最新一项。`clip_get` 按剪贴板快照分页显示历史记录和限长预览。两个程序保留原版的英文提示，为适应 8×16 字体略微加宽操作按钮。

## 721. 私有内存块按页释放

对照原版 `core/heap.inc` 的 `user_unmap`，新增 [PROCESS_BLOCK_DECOMMIT](../user/common/process.inc)，即原生系统调用 10.60。RSI 必须是私有块首地址，RDX 是字节偏移，R10 是正的字节数。沿用原版的独立舍入规则，偏移向下、长度向上取整到 4 KiB。越界和零长度请求会失败，正在充当线程栈的块返回忙。

内核保留虚拟地址，归还物理页，并撤销关联的 IPC 接收区和 futex 等待。用户态再次读写或系统调用首次访问缓冲区时分配清零页。扩容搬迁仅复制已映射的页，保留中间的空洞。私有内存统计只计实际占用的页。

## 722. 虚拟磁盘和 HDD Info

RAW 镜像按宿主 FAT32 的物理连续区间合并读写，在碎片处拆分，保留起止簇内偏移。模拟后端记录到连续 512 簇只提交一次请求，这一计数位于镜像驱动与宿主块驱动之间。

HDD Info 的 Details 页展示 40 个字段，Commands 页列出 52 组 ATA/SATA 标志，SMART 页复用原版的 46 个属性名。Control 页支持用鼠标切换硬盘、读写 IDENTIFY 和 SMART 文件，并分别记忆两类路径。实际硬盘型号对应的属性语义仍需真机验证。

## 723. 窄任务栏切换窗口

对照原版 TASKBAR.ASM，Alt+Tab 和 Alt+Shift+Tab 根据候选窗口的线程 ID 翻到对应页。仅在按钮超出当前页容量时显示翻页控件。最后一页清空后退到仍有窗口的页。

## 724. RAM 信息和任务切换次数

原版 18.20 对应 `SYSTEM_RAM_INFO`。调用者提供 72 字节缓冲区，取得九个 64 位值，包括物理总页数、空闲页数、用户态缺页次数和内核堆统计。返回值采用原版接口文档所写的总页数，原版 `sysfn_meminfo` 实际会左移 12 位返回字节数。原生系统需要字节数时可继续使用 `SYSTEM_MEMORY`。当前内核堆按地址递增分配，空闲块只有已映射区间末尾的连续空间。

`SYSTEM_TASK_SWITCHES` 对应 68.0，累计主处理器与各应用处理器实际调度线程的次数。Shell 的 `free -v` 展示这些统计，`free` 沿用原有的三行摘要。

## 725. 可加载驱动服务与 LoadDrv

原版 68.16、17、21、30、31 的服务操作接入 [64 位服务接口](../drivers/README.md)。内核用进程生命周期内唯一的句柄标识服务，用独立请求号匹配回复。首次加载可传命令行，重复加载不重启服务。控制请求在内核中转，返回前再次验证调用者的输出缓冲区。服务退出后旧句柄失效。

`loaddrv`、`drv_test` 以及原版汇编、C 和 Oberon 加法示例已移植。Oberon 示例采用汇编重写，保留原服务名 test_drv。Services 和 Shell 的 `lsmod` 同时列出已绑定硬件和已注册服务。服务运行在独立的原生进程中，不能直接操作硬件。最初只开放 /SYS/DRIVERS 下的原生服务，硬件驱动仍随内核构建。

## 726. 路径编码、Notify3 和 AC’97

文件接口接受原版 70/80 的路径编码标记。1 表示 CP866，2 表示 UTF-16LE，3 表示 UTF-8。标记可位于开头或首个斜杠之后，双路径操作允许混用编码。无标记时继续使用原生 UTF-8。内核将路径转为 UTF-8 后沿用 4096 字节含终止符的路径上限。

`@notify -ctrl` 复用原版 `<PID>-NOTIFY` 命名共享内存与 NTCTRL 字段。`test_ctrl` 演示滚动文本、图标、标题、进度条和倒计时关闭。常规通知仍然立即返回句柄。

ICH 和 nForce 的 AC’97 初始化补充链路暖复位、冷复位回退、编解码器电源就绪和信号量超时检查。SiS 7012 使用同一初始化流程，并保留专用模拟输出开关。验证范围为寄存器夹具和 QEMU 音频播放。

## 727. 目录记录、串口与 MiniUnz

原版 70.1 的目录读取接口对应原生 MUTATE 33。32 字节目录头后跟 304 或 560 字节 BDFE 记录，支持 CP866、UTF-16LE 和 UTF-8。原生索引跳过点目录。UTF-8 名称超过 519 字节时返回 -10，可改用现有的 1024 字节记录接口。

16550 支持 scratch 寄存器探测失败后的环回检查。UART 和 FTDI 均可用 SERIAL_PURGE 只清除指定方向的队列。

MiniUnz 复用 Unz 的解压和暂存写入代码，支持列出成员、指定成员、恢复目录或扁平解压、覆盖询问、传统 ZipCrypto 以及恢复修改时间。当前支持单卷、最多 2048 个成员、归档小于 4 GiB，不支持 AES。

## 728. AMD Temperature 与可加载传感器服务

LoadDrv 和系统操作 145 支持 /SYS/DRIVERS/ 与 /kolibrios/drivers/ 下的多级目录，拒绝空路径段及目录回退。AMD Temperature 的窗口和日志都通过原版路径 /kolibrios/drivers/sensors/k10temp.sys 调用操作 0。驱动在独立进程中把内核操作 89 的快照转换成原版 52 字节记录。节点 0 沿用空输入，其他节点使用 4 字节节点号。

双核 QEMU 服务测试覆盖名称与路径加载、错误路径和卸载。温度测试通过模拟 PCI 寄存器检查了两个节点、缺失读数、临界温度、手动与自动保存及 Graph 绘图。实体传感器仍待验证。

## 729. 元数据查询、Terminal 串口库和音频输出

原版 70.5 对应 MUTATE 34，文件和目录返回 BDFE 前 40 字节，设备根和分区根分别报告整盘和卷的字节数，可选返回卷标。

Terminal 使用 [串口公共库](../user/common/serial-port.inc) 枚举、打开、配置、读写和关闭端口。配置沿用原版 12 字节 SP_CONF，指针和调用约定改为原生 x86-64。内核操作 71 的子操作 19 返回版本 0x00010001。进程直接持有 COM 端口，退出时由内核释放。FTDI 流控仍通过专用扩展设置。

HDA 优先使用线路输出，再尝试内置扬声器和其他连接 DAC 的模拟输出，耳机拔出后恢复主输出。ICH、nForce 和 SiS AC’97 按编解码器能力配置 48 kHz 前置 DAC 和耳机。当前验证覆盖 QEMU 模拟引脚、寄存器和播放采样。

## 730. Files、SOUND 和两款网卡

Files 的 F10 面板改用 MUTATE 34 和 35，后者对应原版 70.6。属性窗口显示字节数和创建时间。单独修改属性时保留创建时间的百分秒。双核测试覆盖保存、取消、文件占用、非法日期、跨页缓冲区及目录类型保护。

[SOUND.SYS](../drivers/audio/sound.asm) 实现原版版本查询和主音量操作 6、7。按原版 Volume 的 4.79 dB 步长取最近一档，与桌面共享音量和静音状态。驱动服务测试检查了越界值、读回、错误输入及 FAT32 上的 VOLUME.DAT。播放和回调接口仍待移植到这个服务。

Intel PRO/100 增加 MDI 链路检测，读取超时保留上次状态。RTL8029 增加板载内存探测、8 位 PIO 回退、PROM 解析和接收 DMA 超时。QEMU 验证了收发和桌面 Ping。断线恢复与 8 位总线使用模拟寄存器。

## 731. Pasta 和 EditBox

`pasta [-u http://host/path] [文件]` 预览文件或剪贴板中的文本，点击 Publish 才发送。上限为 32 KiB。沿用原版明文 HTTP 地址，测试只访问本地服务器。公用解析器在收到 1xx 临时响应后清除临时 Location，Pasta 遇到 307 不重发正文。

EditBox 示例保留原版的四个输入框、标题、6×9 字体和焦点配色。支持鼠标拖选、Shift 选择、选区替换、Insert 覆写、横向滚动和数字输入限制。

## 732. 串口接收事件和 RTDATA

`SYS_WAIT_EVENT` 的 EVENT_SERIAL_RX 检查当前进程持有的 UART 和 USB 串口。只要接收队列仍有数据，重复等待就立即返回，等待本身不取走数据。Terminal 空闲时等待接收、键鼠输入或下一次调制解调器状态采样。仍有待发数据或正在关闭时每个时钟节拍检查一次。

RTDATA 示例沿用原版 9600 8N1 和 32 字符循环显示。COM1 用于内核诊断，示例使用 COM2。应用通过原生事件接收数据，UART 端口和中断由内核管理。双核 QEMU 通过 COM2 和 FTDI COM5 测试，另有 RTDATA 键盘发送、接收回绕和零字节显示测试。

## 733. 开发示例与窗口标题

Example2 的 ALERT 和 Yes/No 使用附窗线程。Example3 保留 13 个菜单项的原始动作码。原版 96 像素菜单小于原生独立窗口最小宽度，两个示例都在主窗口客户区绘制下拉菜单。

Template 的英语、法语和俄语版本沿用原版标题。窗口标题接口接收 UTF-8，绘制时按字符截断并复用 CP866 字库，不在字库内的字符显示问号。LogGroups 沿用原版分组与调用，原生 [DEBUGF 和 DEBUGFG](../user/common/debug-fdo.inc) 支持分组阈值、字符串和 64 位数值，单条消息上限 1024 字节，尚未支持原版所有宽度修饰。

IRMan 示例 `ir` 使用 COM2 发送 I 和 R 初始化握手，按 20 行、每行 10 组显示三位十进制输入。接收到 80 时尝试启动 /SYS/CDP。测试通过 QEMU 串口对端核对握手、零字节、255 和滚屏。

## 734. 原生库导出转发

`forward` 对应原版 pe_forwarded_export。K64LIB03 和 K64APP01 的导入符号字段最高位表示按零起始序号导入。K64LIB03 导出入口最高位表示转发到指定导入项。加载器检查表边界，要求转发槽位于只读区，复用依赖图管理生命周期。示例在控制台或调试板输出原版两行问候。没有引入 32 位 PE 执行路径。

## 735. 受控子进程和互斥锁

原版 70.7 的调试启动选项对应原生进程操作 61。父进程用操作 62 暂停、恢复、分离或终止受控子进程。受控期间只在主核执行，分离后恢复多核调度。TInfo 显示挂起和卷起状态。寄存器修改和执行断点见 §919、§942。

原版 77.0–3 的 futex 对象对应进程操作 63–66，提供[汇编接口](../user/common/futex.inc)和 [C 互斥锁](../user/common/mutex.h)。进程最多持有 1,024 个对象，同一地址上的不同句柄分别排队。单核和四核测试检查了隔离、超时、撤映射和五线程竞争。

## 736. 网卡队列与 MHC

RTL8139 使用四个独立发送缓冲区。PCnet 恢复收发各 32 项，Intel 8254x 恢复各 64 项，发送环保留一个空槽区分空和满。驱动按需分配 DMA 内存，QEMU 已验证持续收发和队列回绕，未做实体网卡测试。

MHC 0.09 直接转换原版压缩和解压主循环，保留原版 LZP 格式、根目录下 12 字符文件名和单文件 100 万字节上限。原格式不包含 CRC。独立编码器与 QEMU 输出已逐字节比对。

## 737. CD 播放器和光驱控制

`cdp` 和 `/SYS/CDP` 对应原版 CD player。IRMan 收到 80 后可启动播放器。`P` 播放或暂停，`S` 停止，`L` 重读，`N/B` 切换曲目，`F/R` 前后定位，`M` 切换模式，`H` 显示帮助。PgUp 和 PgDn 在曲目超过 40 条时翻页。

系统操作 75 增加音轨表、按轨播放、停止、暂停和恢复。内核验证轨道号、数据标志、起始帧和引出轨，在 [ATAPI 驱动](../kernel/drivers/block/atapi-audio.inc) 内构造 MMC 命令。播放器依赖光驱支持直接播放 CD-DA，未做数字抓轨或转送到 PCM 混音器。QEMU 已验证 IDE、SATA 数据盘和模拟音轨命令，未验证实体光驱出声。

## 738. 线程共享区与全局线程槽

在原生系统调用 10 下增加 67、68，按调用线程记录具名共享区的打开次数。同一进程重复打开复用映射，线程退出时释放自己的引用。C 应用可使用 `user/common/shared-memory.h`。

69、70 支持按 TID 或 PID 找全局应用线程槽及按槽查询，保留原有进程内索引。槽号从 1 开始，空槽状态为 9，重新分配会获得新的 TID。`tinfo s 1` 可查看第一槽。当前范围为应用线程，内核和空闲线程不参与枚举。

## 739. 桌面图标管理器

右键单击桌面图标并选择 Icon manager。默认 36 个快捷方式从原版英文 `icon.ini` 生成，保留以右边缘和下边缘为基准的负坐标。生成器按原生应用目录解析程序路径。Eolite、KFM2 和 KFar 各自启动对应的文件管理器。DEBUG 通过原版绝对路径启动 MTDBG，NETSURF 仍缺对应的原生浏览器。

`/SYS/ICON` 支持新增、移除、移动、修改标题、程序路径、参数和图像。最多保存 64 项。按 F2 或 APPLY CHANGES 写入 `/SETTINGS/ICONS64.CFG`。系统接口 152 先验证再发布，配置损坏时回退默认布局。原版布局继续使用预合成资源，自定义布局复用原版图标和字体。

## 740. 图像查看器与网卡型号覆盖

GIFVIEW 支持交错、透明、多帧播放、平移和文件选择。上游树缺少其默认的 `/SYS/MEOS.GIF`，可用 F3 选文件或按回车输入路径。

JPEGVIEW 复用 KIV 的原生 JPEG 解码，支持目录幻灯片、背景拉伸和平铺。独立进程可以请求解码，IPC 单条消息上限为 64 KiB。

对照原版 NetConfig，14 个网卡家族中启用的 173 条 PCI 记录均有原生匹配。FORCEDETH 补齐 40 个 ID、两种 MAC 地址布局及掉线后的半双工回退。VIA Rhine 补 VT3043 的 MII 初始化和 Rhine II/III 的 EEPROM 重载等待。四款 NVIDIA 和五款 VIA 通过 QEMU 寄存器模型测试，实体网卡仍待验证。

## 741. 文件改写与 HDA 初始化

按原版 70.2 增加原生 `MUTATE_REWRITE_FILE`，调用方可读取实际写入量。GenFiles 使用该接口创建或截断空文件。FAT32 改写优先复用旧簇，满盘允许短写，原有原子写入接口保持不变。

原版 HDA 驱动中的 94 个 PCI ID 进入初始化判断。按设备处理 TCSEL 和 DMA 一致性位，探测失败仅恢复本次修改的位。宿主寄存器测试和 QEMU ICH6、ICH9 播放验证通过，实际主板仍需验证。

## 742. KolDbg 与受控子进程

原版开发菜单增加 KolDbg，复用 MTDBG 的表达式、符号和指令显示逻辑。桌面生成器现在将 `/SYS/DEVELOP/MTDBG` 和 `develop/mtdbg` 解析到同一应用，36 个默认图标中 35 个已有原生程序。

系统调用 10 的子功能 71 和 72 允许启动方读取自己挂起的子进程。71 返回 18 个 64 位寄存器字段，首次执行前构造与用户入口一致的值，等待期间读取保存的用户帧。72 用目标页表检查用户访问权限，每次最多读 128 字节，遇到未映射页时返回已读长度。运行中、脱离后或非父进程均不能读取。

KolDbg 支持加载、暂停、继续、重新加载、脱离和终止。用 `r rip` 查看指令地址，`d rdi` 和 `u rip` 分别查看暂停进程数据和指令。单步见 §916，寄存器修改及运行到指定地址见 §919，执行断点见 §942。

## 743. 分区内改名、路径编码与音频回退

Shell 的 `ren` 使用原生 37 号文件操作。同分区移动可使用相对于源父目录的目标路径或从源分区根起算的绝对路径。保留旧的全局路径接口。文件修改调用支持显式 CP866、UTF-16LE 和 UTF-8 编码，目录返回名称编码可单独选择。Files 创建、改名和属性操作已接入 UTF-8，独立的打开文件调用仍使用原有编码标签。

HDA 命令环不可用时支持单条命令模式。只重试只读的根节点查询，遇到命令环停不下来或旧响应无法清除时报告失败。固定连线不写选择器。异常路径由寄存器模型验证。

## 744. 原生路径编码与 AHCI 接管

对应原版 80 号调用，`SYS_OPEN` 在 ESI 位 16..17 接受 CP866、UTF-16LE 和 UTF-8。零值保留原标签解析。`MUTATE_STAT_PATH=38` 按显式编码查询与 `SYS_STAT` 相同的 64 字节记录。Files 的目录读取、预览和属性查询已接入。

AHCI 按 10 毫秒节拍等待 BIOS 交还所有权，另留 30 毫秒以及最长 2 秒的 BIOS Busy 清理时间。超时放弃接管。QEMU 专项覆盖交接和热插拔，实体主板仍待验证。

## 745. Zeroconf 链路监控

运行 `zeroconf` 启动单实例，`zeroconf reload` 重读 `/SETTINGS/NETWORK.INI`，`zeroconf stop` 停止。默认不随桌面启动。服务采用已有租约，接入网络、断线和发现 IPv4 地址冲突时显示通知。当前只监控系统选中的网卡。

系统调用 13 的 153 号操作复用启动时的网络配置策略，支持静态、DHCP、Auto、禁用和固定 DNS。网络接口忙时返回 -12，服务稍后重试。网络信息记录偏移 14 保存 16 位冲突计数，不改变原 40 字节布局。

## 746. NetSurf 安装启动器

原版 `programs/network/netsurf/netsurf.asm` 负责启动和安装。上游分发的浏览器是 KPCK 封装的 32 位程序，当前没有移植浏览器引擎，也不会自动下载运行该程序。

桌面图标和网络菜单均接入原生启动器。它依次查找 `/NETSURF/NETSURF`、`/KOLIBRIOS/NETSURF/NETSURF`、`/DOWNLOADS/NETSURF/NETSURF` 和 `/TMP0/1/DOWNLOADS/NETSURF/NETSURF`。若存在本地原生包 `/NETSURF.ZIP`，归档根目录需含原生程序 `NETSURF` 和所需资源。启动器调用 Unz 解压到新目录，使用挂起启动校验后再发布。镜像不附带该包。36 个桌面入口均已接线，NetSurf 浏览器功能仍待完成。

## 747. 内核位图绘制与动画应用

原版 65/7 的图像绘制能力接入原生 `SYS_SYSTEM` 子功能 `SYSTEM_PUT_IMAGE=154`。支持 1、2、4、8 位调色板、灰度、RGB555、RGB565、24 位和 32 位图像。Plasma、UnvWater、MoveBack、Tube 和 Firework 直接提交索引图与调色板，省去用户态整帧 BGRX 展开。

## 748. ATAPI 介质就绪

AHCI 和 IDE 共用介质探测逻辑。新探测最多尝试五次。设备报告介质变化时立即重试，光盘尚未就绪时等 200 ms，首次收到无盘状态时立即复查一次，以处理 QEMU 插盘时延迟送达的介质变化通知。解析固定格式和描述符格式的 sense 数据，避免把换盘后的普通读请求重试到新介质上。

## 749. TinyTextEditor

`user/tte/generate.py` 从原版 `programs/other/tte/tte.c` 提取编辑、搜索和语法高亮代码。Clang 编译为 x86-64 后用 fasm2 链接原生窗口、键盘与文件接口。运行 `tte /main.c` 打开文件，当前上限为 256 KiB 和 8192 行。

## 750. WebView 样式表达式和外部浏览器

在属性分派之前展开 `:root`、当前元素匹配规则及行内样式中的自定义属性及 `var()` 回退值，再计算 `calc()` 的四则运算。沿用原版测试页的 14 px 字号基准，支持 px、em、rem、括号和多值简写。缺少百分比基准、溢出或除零时保留先前声明。暂未实现任意元素作用域的变量继承。修改 `user/webview/css-values.cmm` 后运行 `python3 user/webview/generate-css.py` 重新生成汇编。

WebView 菜单增加 Open in NetSurf，将已加载页面地址交给第 746 节的启动器。

## 751. 位图局部复制

原版 73 号调用对应 `SYS_SYSTEM` 的 `SYSTEM_BLIT_BITMAP=155`。沿用 `kernel/trunk/video/blitter.inc` 的裁剪规则，联动裁剪源和目标矩形，支持负行距和客户区相对坐标，窗口标题栏始终受保护。当前支持原内核的复制操作，透明和背景标志返回 `-6`。

Clicks、Sudoku 直接从原画布提交局部更新，分别移除 498624 和 373760 字节的打包缓冲区。MGB 可分别使用图像绘制和位图复制接口。

## 752. 光盘块缓存与批量读取

参考 `cd_drv.inc` 的 ReadCDWRetr 和 AHCI ATAPI 读取路径。IDE、SATA 按光驱逻辑块大小缓存数据，连续整块读取合并为单次最多 4096 字节的 READ(10)。介质变化或读错误时清除缓存。QEMU 计数验证同一块内四次 512 字节读取仅发送一条命令，连续三个整块发送两条。

## 753. WebView 选择器

对照原版浏览器的 `engine/style.h`、`tests/iswhere.htm` 和 `tests/six.htm`，新增属性选择器、`:link`、`:is()`、`:where()`、`:not()` 和子元素顺序选择器。按祖先路径匹配选择器前缀，`:where()` 的优先级为零。元数据扫描时在堆上为前 8192 个元素记录兄弟顺序和同类型分组，支持正向、反向及 An+B 位置查询。选择器最长 255 字节，函数嵌套最多六层。

运行 `python3 user/webview/generate-css.py` 从 C 源码生成两个原生汇编文件。双核 QEMU 打开原版 `iswhere.htm`，页首和页尾合计 16 行均呈绿色。

## 754. Tiny BASIC 1.0.4

`user/tinybas/generate.py` 复用原版 `programs/develop/tinybasic-1.0.4` 的 12 个 C 源文件。运行 `tinybas /a.bas` 解释执行，`tinybas -Olst /a.bas` 生成格式化清单，`tinybas -Oc /a.bas` 输出 C 源文件。原版 `-Oexe` 依赖 32 位 KTCC，暂未接入。交互式 IL 解释器仍用 `tinybasic` 启动。

## 755. 客户区画点、矩形和线段

原版 1、13、38 号绘图分别接入 `SYS_SYSTEM` 的 156、157、158。沿用原版打包坐标与 16.16 线段步进，绘制终点并按窗口客户区裁剪。画点、线段支持反色，矩形支持按行渐变。MGB 的五项基准已接入内核接口，详见 `user/common/screen.inc`。

## 756. AHCI 控制器复位

若固件已分配 BAR5 但关闭内存解码，驱动先恢复寄存器访问。在 BIOS 交接成功后发出 GHC.HR，最多等待一秒，重置后恢复 AHCI 模式，复核已映射的端口范围，再启用总线主控。失败时恢复 PCI 配置并跳过该控制器。已做 QEMU 故障注入，尚待真机验证。

## 757. 英俄词典 Dictionary

从 `programs/other/outdated/dictionary` 复用原版 `dictionary.wrd` 全部 1359 条词条和精确匹配优先、前缀匹配在后的查询顺序。输入 `dictionary` 可实时检索，支持翻页、鼠标选词和长释义换行。可执行文件为 `/PROGRAMS/DICTIONARY.BIN`，另有 `/SYS/DICTIONARY` 入口。

## 758. WebView 背景图片

页面、块元素、表格、行及单元格可使用单层 CSS 背景图。支持本地路径、HTTP、内嵌数据、横纵平铺、指定尺寸、百分比、contain、cover、关键字定位和精灵图负偏移。外部样式表内的相对路径以重定向后的样式表地址为基准。

图片沿用现有解码器和下载队列。每个背景保存独立的布局信息，同一解析地址共享缓存。绘制时先填色，再按边框内侧裁剪图片，最后绘制子元素。背景 URL 上限为 4095 字节，每页最多记录 32 个不同的背景地址，与普通图片共用 32 个解码槽。多层背景仍未实现。渐变的原版处理方式见第 762 节。

## 759. 客户区文字与数字

原版 4、47 号调用对应 `SYSTEM_DRAW_TEXT=159` 和 `SYSTEM_DRAW_NUMBER=160`。支持 CP866 的 6×9 和 8×16 字形、UTF-8 与 UTF-16 输入、1 至 8 倍缩放、背景填充、客户区裁剪和用户位图输出。数字可按十进制、十六进制或二进制绘制，支持直接传值和从用户地址取数。显式计长的可见前缀最多 2048 个字符，零结尾模式最多 256 个字符。已移植原版斜角平滑、子像素平滑及 2 至 8 倍放大时的三角形填充。384×384 测试图与原版 drawChar 的 BGRX 输出逐字节一致。MGB 的四项文字测试和一项数字测试已使用新接口。寄存器与格式位见 `user/common/screen.inc`。

## 760. ATAPI 读错误恢复

IDE 和 SATA 共用原版 `cd_drv.inc` 的读错误重试逻辑。每次失败先检查 REQUEST SENSE，只对可恢复的介质错误、硬件错误及命令中止重试，最多尝试十次。换盘或离线立即停止。若设备明确拒绝批量 READ(10) 的参数，后续读取改用单块，重新探测时复位该状态。

## 761. ImageView 0.08

移植原版 `programs/other/outdated/imgview`，复用工具栏与滚动条资源。运行 `imgview /photo.pcx` 或使用文件选择器打开 BMP、PCX、未压缩 TGA，可在同目录前后翻图、等比适配窗口和滚动。入口为 `/PROGRAMS/IMGVIEW.BIN` 和 `/SYS/IMGVIEW`。

## 762. WebView 颜色与图片替代文字

沿用原版 `engine/colors.h` 的 34 个颜色名和 `engine/style.h` 的整数混色算法。支持 RGB、RGBA、空格分隔通道、斜杠透明度、百分比以及四位和八位十六进制颜色。半透明颜色与祖先底色混合。原版用单色表示渐变，通常选第一个色标，第二个色标位于起始 0 至 2 像素时采用第二个颜色，存在全透明色标时露出底色。

网页用超过 999 像素的正负 `text-indent` 隐藏标志图片上的文字。文字保留排版宽度、检索和复制记录，子元素可重置该样式。普通段落缩进沿用原版现状。

## 763. 工作区与菜单定位

原版 48.4 和 48.5 的查询通过 `SYSTEM_SCREEN_WORKAREA=161` 提供。RAX 的高低 16 位分别是左右边界，RDX 的高低 16 位分别是上下边界，坐标包含端点，R8 返回标题高度。Menu 按任务栏位置展开，短菜单按实际高度绘制并判断点击位置。

## 764. AudioPCI 播放启停

ES1371、ES1373、CT5880 和 EV1938 在启动新流时冻结 DAC2 的采样率转换器，握手读取并保留整数步长低字节，再设为 48 kHz。配置超时会解除读锁并阻止 DMA 启动。停止时清理播放状态并保留芯片需要的复位信号。寄存器模型覆盖重复播放与超时。QEMU 播放使用 ES1370，其他型号仍需真机验证。

## 765. PrMK 可编程计算器

从 `programs/emulator/PrMK` 复用键盘位图、x87 运算逻辑和原版 MKP 示例。运行 `prmk /programs/area.mkp` 后按 Enter 可计算半径为 2 的圆面积。支持逆波兰运算、十六进制程序编辑、跳转、循环和子程序。Ctrl+S 保存，Ctrl+L 重载。测试覆盖示例和常用指令，尚未逐条核对全部操作码。

## 766. WebView 横向弹性布局

沿用原版浏览器 `tests/flex.htm` 的七组示例。复用浮动元素的内容宽度测量和表格的整体位移逻辑。按行计算伸缩、自动外边距、间距和换行，再对齐文字、控件、锚点和背景。支持反向横排、整数百分比基准宽度和嵌套行。修改 `user/webview/css-flex.cmm` 后运行 `python3 user/webview/generate-css.py` 生成汇编。

每个容器最多规划 96 个直接子项。纵向容器、超限或含有暂不支持的直接子节点时沿用普通排版。行内弹性容器按块处理。若不可拆分的内容已经超过可用宽度，即使未指定换行也会分行，避免子项重叠。

## 767. 从路径加载主题

原版 48.8 和 48.13 对应 `SYSTEM_SET_SKIN_PATH=162`，RSI 指向以零结尾的路径，RDX 选择路径编码。内核与程序加载器共用 KPCK 解码器，支持直接用压缩主题冷启动。读取、解压或校验失败时保留当前主题。Skin 工具改用这个接口。原版 48.7 对应 `SYSTEM_SKIN_MARGINS=163`，RAX 的高低 16 位返回左右边距，RDX 返回上下边距，单位为原始主题像素。

## 768. VIA AC’97 编解码器

对照原版 `vt823x.asm` 修正冷复位时序，SYNC 和 RESET 各保持 100 毫秒。补入编解码器软复位、延迟读回、VRA 采样率配置与 PCM 增益。VT82C686、VT8233A、VT8251 已通过 QEMU 模型检查，实体声卡仍待验证。

## 769. T2FASM 源码转换器

`user/t2fasm/generate.py` 从原版 `programs/bcc32/t2fasm/t2fasm.cpp` 生成原生汇编，保留段、过程、操作数、字符串和未初始化数据的转换规则。命令 `t2fasm input.asm output.asm` 转换文件，输入或输出用 `-` 表示控制台流。生成的源码仍依赖相应的 FASM 宏。转换工具本身运行于 x86-64，输出指令的位宽取决于输入源码。

## 770. WebView 网格布局

参照原版 `engine/layout.h` 的 `grid_children`、`grid_fit_cols` 和 `grid_item_own_w`。同列跨行共用测量结果，支持固定列、百分比、自动列、分数列、单轨重复、自动填充与最小宽度。沿单子元素链查找卡片宽度，列数过多时按可用宽度减少列数。保留命名区域中的引号，先确定列，再根据实际内容高度定位所有行，源文件顺序可与视觉顺序不同。

支持 `display:contents` 包装、嵌套列表、横跨多列及多行的命名矩形。每个容器最多 16 列、96 个直接子项。复杂多轨重复、任意行线定位和完整 CSS 单位换算仍未覆盖。修改 `css-grid.cmm` 后使用 `python3 user/webview/generate-css.py` 重新生成 `css-flex.inc`。

QEMU 中检查了原版 `grid.htm`、`gridareas.htm` 和 `gridfit.htm`。最后一个页面用仓库中的 `signs.png` 作为示例图片。WebView 对本地地址优先查找完整路径，缺少 `/hd0/1/…` 文件时再从启动卷根目录查找对应资源。此映射限于浏览器，未改变系统挂载关系。导航栏图片按容器高度和视口单位缩放，六张卡片在测试窗口中排为两列三行。

## 771. 启动时间与 BirdBench

原版 26.9、26.10 的计时功能通过 `SYSTEM_UPTIME=164` 提供。RAX 返回自内核启动以来的纳秒数，RDX 返回 64 位的 100 Hz 事件计数。使用启动处理器上校准的 TSC 和 128 位中间乘积，避免短样本被截断到整厘秒。无有效校准、计数回退或换算溢出时，沿用最后一次读数，从该点开始以 10 毫秒为步长继续计时。BirdBench 已使用新接口。

## 772. FM801 编解码器

FM801 和 VIA 通过各自的端口读写函数共用 `kernel/drivers/audio/ac97-codec.inc`。新增编解码器厂商识别、AD1819A 专用寄存器、可变采样率配置和固定 48 kHz 路径。寄存器超时向调用方返回失败。两种驱动的 QEMU 寄存器模型检查已通过，仍需真机验证。

## 773. ICONV 编码转换

`/LIB/ICONV.K64` 复用原版 `programs/develop/libraries/iconv` 的编码表和转换逻辑。导出 `iconv_open`、`iconv` 与 `iconv_strict`。支持 UTF-8、UTF-16LE、CP866、CP1251、CP1252、KOI8-RU、KOI8-R、ISO-8859-5 和 ISO-8859-1。

原生命令 `iconv -f cp866 -t utf8 /input.txt /output.txt` 按块读取，保留跨缓冲区的多字节字符。默认遇到无法表示的字符会报错，使用 `-c` 可丢弃这类字符。转换中断时保留已有的目标文件。

## 774. WebView 定位与图片尺寸

参照原版 `engine/layout.h` 的定位容器、延迟放置和滚动范围规则。相对定位保留原文档空间，绝对定位跳过弹性和网格分配。父容器自动增高时，待正文排版结束后再校正底部偏移，连同字形、表单、图片及子框一起移动。固定元素随滚动调整文档坐标，命中检测与绘制读取同一组记录。

支持四边偏移、`inset`、二维平移、百分比居中和图片最大高度。宽度计算中的百分比按当前内容区换算，例如 `calc(100% - 64px)`。已用 QEMU 对照 `abspos.htm` 和 `pctheight.htm`，后者缺少原图，测试盘将系统自带的 KolibriOS Tan 壁纸放在 `tire.jpg`。复杂变换、完整层叠顺序和黏性定位仍待补齐。修改 `css-position.cmm` 或 `css-values.cmm` 后运行 `python3 user/webview/generate-css.py`。

## 775. 前台指针归中与 Free3D

原版 18.15 的归中操作对应 64 位的 `SYSTEM_CENTER_POINTER`（165）。RAX 返回状态，RDX 返回原位置，R8 返回逻辑屏幕中心。仅允许前台窗口调用，菜单开启、拖动或按住按钮时拒绝操作。归中不会伪造按键事件或刷新用户活动时间。

Free3D 按指针相对中心的位移转向，在 16、32、48 像素处切换步长。捕获期间隐藏指针，空格释放或重新捕获。双核 QEMU 已检查切换前台、碰撞和释放后的静止状态。

## 776. Intel PRO/100 发送队列

`i8255x.asm` 在已有 DMA 工作区内管理 16 个发送槽。发送期间可继续排队，队列满时保留尚未完成的描述符，控制器暂忙时重试命令。QEMU 的 i82559c 和 i82557a 均已逐帧核对连续 18 个包的内容和顺序。真机仍待验证。

## 777. Base64 库和命令行工具

`/LIB/BASE64.K64` 导出 `base64_encode` 和 `base64_decode`。处理末尾不足三个字节的输入时只读取有效数据，解码时校验填充。命令 `base64 [-d] [-w WIDTH] INPUT [OUTPUT]` 支持分块读写、省略输出路径时写控制台。程序路径为 `/PROGRAMS/BASE64.BIN`，另有 `/SYS/BASE64` 入口。

## 778. WebView 的 CSS 表格与高度裁剪

对照原版浏览器的 `disptable.htm` 和 `minheight.htm`。样式匹配使用原始标签，布局阶段根据级联结果复用表格算法，支持直接子单元格、显式行、行组和嵌套表格。没有单元格时保留普通块内容。HTML 表格沿用原有默认间距。

块设置 `overflow:hidden` 并指定高度或最大高度后，按可见高度排列后续内容。文字按字形中点判断可见性，隐藏链接取消命中，图片保留原缩放比例并裁掉底部。已在双核 QEMU 查看两个原版页面，并用像素断言检查图片边界。本次覆盖纵向裁剪，尚未实现通用二维滚动容器。

## 779. 屏幕坐标归属与单像素读取

原版 34 号调用对应 `SYSTEM_SCREEN_OWNER`（166）。RSI 和 RDX 指定逻辑屏幕坐标，RAX、RDX、R8、R9 分别返回窗口所属线程槽、PID、帧内坐标和 TID。原版 35 号调用对应 `SYSTEM_SCREEN_PIXEL`（167）。RSI 传入 `y * 逻辑宽度 + x`，成功时 RAX 返回不含光标的 `0x00RRGGBB`。

Mousepos 新增线程槽、颜色样本和十六进制色值。方向键逐像素移动采样点，空格恢复跟随光标。在 QEMU 中验证了跨窗口边界的采样、置顶窗口和最小化后的归属变化。

## 780. RDC R6040 发送环

对照原版恢复 16 项链式发送队列，每个描述符有独立的 DMA 缓冲区。驱动按序回收已完成的项，队列满时保留未完成的数据，发送超时后重建队列。QEMU 寄存器模型已检查部分回收、跨环尾重用、帧内容和链路恢复。尚待实体网卡验证。

## 781. QS 排序库和示例

`/LIB/QS.K64` 沿用原版 QS 的分区算法和八个接口。调用方传元素个数，最右下标取元素个数减一。只递归处理较短分区，以限制栈深度。浮点排序将 NaN 放在末尾。

`/PROGRAMS/QS.BIN` 同时提供 `/SYS/QS` 入口。无参数运行原版两万个整数的排序示例。`qs TYPE INPUT OUTPUT` 排序小端数值文件，`i/s/c` 和 `ui/us/uc` 分别代表有符号和无符号的 32、16、8 位整数，`f/d` 对应单精度和双精度。修改 C 源码后运行 `python3 user/qs/generate.py`。

## 782. WebView 表单状态与兄弟选择器

对照原版浏览器的 `checkbox.htm` 和 `engine/style.h`。元数据保留同一父节点下的前一个元素，支持相邻兄弟 `+`、后续兄弟 `~` 和 `:empty`。匹配时限制嵌套深度和兄弟查找次数。复选框及单选组切换后，`:checked` 读取实时状态，属性选择器 `[checked]` 仍读取源码。

可通过标签切换隐藏的复选框和单选框。支持原版用单个零高度网格轨道折叠面板的写法。设置 `appearance:none` 时，控件可按 CSS 宽高、外边距、背景和圆角绘制。双核 QEMU 已核对原版测试页的圆点外观，用本地测试页检查标签、展开收起、幻灯片切换和圆角像素。控件参与弹性布局的后续修正见第 786 节。

## 783. 桌面背景原图读取

原版 39.2 对应 `SYSTEM_BACKGROUND_PIXEL`（168）。RSI 是紧凑 BGR 数据中的字节偏移，成功时 RAX 返回 `0x00RRGGBB`。原版 39.3 对应 `SYSTEM_BACKGROUND_RECT`（169）。RSI 指向输出缓冲区，RDX 传入 `x<<16 | y`，R10 传入 `宽<<16 | 高`，按行输出每像素四字节的 RGB 数据。PIC4 现在一次读取整幅原图，桌面平铺和拉伸不改变源数据。QEMU 已覆盖跨行、跨页、4096 像素宽图和非法输出范围。

## 784. Myson 与 SiS 链式发送队列

对照原版给 Myson MTD800、MTD803、MTD891 恢复 6 个发送槽，给 SiS 900 和 7016 恢复 4 个发送槽。各槽独占 DMA 缓冲，共用的 `kernel/drivers/net/tx-linked.inc` 按实际槽数回卷，按序回收并维护发送超时。队列满时保留所有尚未发送的帧。

MTD800 在发送超时复位后偶发误报断线。原先把 PHY 状态读取推迟到下一次轮询，协议计时器先看到了复位时的临时状态。现在复位成功后立即读取链路状态。QEMU 的 PCI 寄存器与 DMA 模型覆盖 Myson 三型号、SiS7016 修订 03 和 SiS900 修订 84、91。六组均通过，MTD800 修复后连续通过三次。实体网卡待验证。

## 785. SORT 目录排序库

从 `programs/develop/libraries/sorter/sort.asm` 移植 `/LIB/SORT.K64`，保留 `START`、`version`、`SortDir`、`strcmpi`。使用 70.1 返回的 304 字节目录记录，按 CP866 忽略大小写比较文件名，保留目录优先的规则。大小比较使用完整 64 位文件长度。

`/PROGRAMS/SORTDIR.BIN` 也可通过 `/SYS/SORTDIR` 启动。`sortdir [-r] [-n|-e|-m|-s|-c|-a] DIRECTORY [LIST.TXT]` 依次支持按名称、扩展名、修改时间、大小、创建时间、访问时间排序。`-r` 反向排列，省略输出路径则写控制台。

## 786. WebView 的控件排列与 CSS order

参考原版 `engine/layout.h` 的 `flex_sort_order`。布局时按有符号的 `order` 稳定排序，算出每项的位置后恢复源码顺序。换行时等所有项测量完再分配行高，避免后出现的元素移到首行后遮挡下一行。网格也按相同顺序分配单元格。支持 `flex-flow` 中的行方向和换行组合，增长超过 `max-width` 的剩余空间用于自动边距和对齐。

直接子元素 `input` 复用表单的宽度测量，不在预扫描时创建控件。最终排版时一起移动控件和点击区域。双核 QEMU 打开原版 `checkbox.htm`，已验证标题居中、圆点在下一行、点击文字切到第二张和点击圆点切到第三张。列方向仍沿用原版普通流回退，未实现反向堆叠多行。

## 787. 切换当前桌面背景模式

原版 15.4 对应 `SYSTEM_BACKGROUND_MODE`（170）。RSI 传入 `BACKGROUND_TILE` 或 `BACKGROUND_STRETCH`，RAX 返回状态。PIC4 切换模式时复用内核中的背景原图，省去应用读回和重新上传。默认壁纸和渐变先按逻辑桌面尺寸生成像素。调用只改变当前会话，保存开机设置仍由应用负责。

## 788. Atheros AR81xx 发送队列

按原版 `drivers/ethernet/ar81xx.asm` 使用 128 个发送描述符，保留一个空槽区分满队列和空队列。初始化网卡时分配 64 页 DMA 缓冲区，每页存放两个独立的帧。驱动按设备消费索引回收，并检查索引范围和发送超时。QEMU 寄存器模型覆盖 1091 与 2062 两种设备，实体网卡待验证。

## 789. UTILS 数值库

原版 `programs/develop/libraries/utils` 的 `ftoa`、`atof` 和 `random` 已移植到 `/LIB/UTILS.K64`。转换接口保留 x87 的 10 字节扩展精度实数，随机数接口返回 0 到 99999 的整数。`/PROGRAMS/UTILS.BIN` 和 `/SYS/UTILS` 运行同一个程序。无参数时运行原版示例，也可在终端输入 `utils -12.345 7e15 3.2e-2` 观察转换结果。

## 790. Files、KIV 和 zSea 的目录排序

原版 OpenDialog、KIV 和 zSea 使用 SORT。64 位版保留 `SortDir` 的 CP866 目录记录接口，增加 `CompareUTF8` 供这三个调用方直接比较完整的 UTF-8 文件名。参数依次为两个文件名指针、两个 64 位排序键和原版模式编号。库缺失或版本较旧时使用同一份比较代码。俄文字母和 ASCII 忽略大小写，其他文字保留原始 UTF-8，避免转换成 CP866 后丢失信息。

Files 和选取对话框默认仍按盘上顺序流式翻页。按 Alt+F2 可选择排序方式，反序后目录仍优先。zSea 按 S 打开排序选项。日期和大小改为原版的最新、最大优先，同值按名称排列。KIV 逐条读取目录，按名称找相邻图片，无需保存整个目录。修改 `user/sortdir/utf8.h` 后分别执行 `python3 user/sortdir/generate.py` 和 `python3 tools/gen-fs-utils.py`。

## 791. 桌面背景的 BGR 字节操作

对应原版 15.2 和 15.5。给 `SYSTEM_BACKGROUND` 加 `BACKGROUND_BGR24` 标志可一次替换整幅紧凑 BGR 图，PIC4 从原图偏移 0、1、2 直接上传。对平铺和拉伸的背景，`SYSTEM_BACKGROUND_WRITE`（171）按原图字节偏移写入一段数据，`SYSTEM_BACKGROUND_SET_PIXEL`（172）写入颜色低 24 位。允许非对齐、跨行写入，越界会拒绝整次修改。局部修改只影响当前桌面。

## 792. nForce 与 VIA Rhine 发送队列

NVIDIA forcedeth 支持四项独立排队，按顺序回收。早期 `10de:01c3` 使用独立的末帧标志组合。VIA Rhine I、II、III 恢复原版各 32 项的收发环。两种驱动复用发送队列的提交和回收逻辑。寄存器模型用于核对描述符、满队列和超时恢复，实体网卡仍待验证。

## 793. WWORD 和 DOC2TXT

移植 `develop/libraries/wword` 为原生 `/LIB/WWORD.K64`。原版固定偏移 0x600 在 zSea 的两份手册中指向分配表，默认改为读取 Word 97/2000 复合文档中的 WordDocument 流和正文片段表。`doc2txt INPUT.DOC OUTPUT.TXT` 保留 CP866 和原版段落缩进，`-u` 输出 UTF-8，`-r` 显式使用旧式固定偏移。仅提取正文，不支持加密文档及 DOCX。修改 C 源码后运行 `python3 user/wword/generate.py`。

## 794. 音频应用的长路径

Pixie、AC97snd、ListPlay、MidAMP 和 MP3 Info 改用原生长参数及 Files 管道，按各自格式过滤文件。Pixie 与文件管理器共用 1024 字节目录记录定义，优先使用完整 UTF-8 名称，只有短名时还原 8.3 别名。曲目表从 32 项按需增长，保留 2000 首上限。AC97snd 和 ListPlay 的播放列表每条路径最多 4095 字节。Pixie 隐藏播放需在同一参数中传递 `-h `，可用路径为 4092 字节，超限时提示错误。MidAMP 将 40 条曲目路径与序列化缓冲区移到进程堆，分块写入并提交 MIDAMP.LST，写入失败时撤销。

## 795. 原版 18.13 内核版本查询

`SYSTEM_KERNEL_VERSION`（173）接受 RSI 指向的可写记录和 RDX 指定的容量，成功时返回 16 字节版本记录并在 RDX 中给出可执行文件 ABI 签名。Shell 的 `ver kernel` 和 `kfetch` 读取实际记录，显示 `K64APP01 v1.0`。发行号、标记、提交和偏移可由构建传入，未指定的字段为零。

## 796. Realtek 描述符队列

RTL8169、RTL8168、RTL810x 和 RTL8139C+ 使用各 32 项的收发环。每个发送槽有独立 DMA 缓冲区，按位图记录在途描述符，允许乱序回收。QEMU 通过 C+ 网卡执行实际 DMA，PHY 反馈由测试夹具提供。板级初始化和物理链路仍需要实机核实。

## 797. 原生 LibINI 和 INI 命令

从 `develop/libraries/libs-dev/libini` 移植 12 个导出到 `/LIB/LIBINI.K64`，调用约定见 `user/libini/libini.h`。支持枚举节与键、读写字符串、整数和 RGB、解析快捷键及删除节。单行上限为 4095 字节，遇到超长行会拒绝写入。命令行入口为 `/PROGRAMS/INI.BIN` 和 `/SYS/INI`，例如 `ini list /SETTINGS/SYSTEM.INI style`。修改 C 源码后执行 `python3 user/libini/generate.py`。

## 798. 文件选择器统一传递长路径

原生公共对话框改为通过专用管道返回以零结尾的路径，容量为 4096 字节。新调用方可在私有可写区域包含 `user/common/dialog-storage.inc`。FASM、KPack、TinyHashView、Image Filtering、e80、Uxn、Appearance、Panels 和 Hot Angles Config 已切换。FASM 同步扩展输入、输出、工作目录和引擎打开 include 文件时的路径缓冲区。

本阶段 Panels 和热角设置仍使用 128 字节路径字段，后续扩展见 §802。Appearance 向 KIV 传递平铺或拉伸参数时为模式前缀留出 3 字节。

## 799. 空闲周期与系统负载

原版 18.4 对应 `SYSTEM_IDLE_CYCLES`（174）。内核每 100 个时钟节拍采样一次，与任务栏显示状态无关。RAX 为 BSP 的空闲周期，RDX 为单核经过的周期，R8 和 R9 为所有逻辑处理器的估计空闲周期和总周期。稳定采样前返回零。系统监视器现在把主核上的内核工作计入负载。其他核心按完成的调度时间片估算，主核休眠区间内的短中断仍计入空闲。

## 800. 3Com EtherLink XL 收发环

根据原版 `3c59x.asm`，EtherLink XL 改用 16 项发送环和 32 项接收环。向正在运行的 DMA 链追加描述符时先暂停下载引擎，接好链后恢复。驱动按序回收发送缓冲，并在超时后复位。Vortex 继续使用 FIFO 路径。此次核对了 9000、9055、5257 CardBus、5900 PCI 和 5970 EISA 五种模拟配置，未实机验证。

## 801. InputBox 动态库

移植原版 `develop/libraries/InputBox` 和 BCC 示例，入口为 `/LIB/INPUTBOX.K64`、`/PROGRAMS/INPUTBOX.BIN` 和 `/SYS/INPUTBOX`。模态输入框有自己的线程和窗口，支持数字或 UTF-8 字符串，以及相对父窗口、屏幕或鼠标定位。取消后返回默认值。原生线程入口必须位于主程序镜像，调用端包含 `user/inputbox/thread-entry.inc`，通过第八个参数传入入口。在对话框返回之前必须保持库已加载。

## 802. Docky 快捷方式与热角的长路径

`SYSTEM_DOCK` 的子操作 6、7 和 `SYSTEM_HOT_ANGLES` 的子操作 2、3 分别读取和保存新记录。16 字节头部和项目顺序不变，每条路径和参数各有 4096 字节，含结尾零。Panels、DeskCfg 和热角配置都已使用新接口。桌面启动程序时仍遵守被启动程序自身的参数长度声明。

`/SETTINGS/DOCKY64.CFG` 和 `/SETTINGS/HA64.CFG` 在所有活动字段均能放入 128 字节时仍写 KDK1 和 KHA1。任一字段超长时分别写 KDK2 和 KHA2。内核读取两版记录，校验后再发布。旧的子操作 0、1 仍处理旧布局，读到无法表示的字段会返回 `-10`，调用方缓冲区保持原样。短记录缺少终止符时拒绝导入。恢复为短内容后，下次保存自动写回第一版。

## 803. 桌面和物理输出参数

`SYSTEM_GRAPHICS_INFO`（175）一次返回原版 61.1、61.2、61.3 的数据。RSI 选逻辑桌面或当前 GOP／virtio 输出，RAX 为宽度左移 16 位再加高度，RDX 为每像素位数，R8 为包括行尾填充在内的每行字节数，R9 为颜色通道顺序。Shell 的 `kfetch` 同时显示分辨率和色深。

## 804. Atheros AR81xx 接收环

按原版 `ar81xx.asm` 将接收环由 16 项扩为 128 项，重新划分接收缓冲描述符与返回描述符的区域，支持批量回收。收发共用 128 个 DMA 页。QEMU 寄存器模型覆盖 1091 和 2062，实体网卡仍待验证。

## 805. MsgBox 与 USE_MB

原生 `/LIB/MSGBOX.K64` 提供 `mb_create`、`mb_reinit` 和 `mb_setfunctions`。消息保留原版记录格式，标题使用 UTF-8，正文和按钮使用 CP866，最多 8 个按钮。原生调用显式传入记录长度及回调数量，线程入口沿用 InputBox 的主程序跳板。运行 `/SYS/USE_MB` 可查看从原版示例提取的五组英文消息和字符画。

## 806. Unz 选择器和加密归档

原版 Unz 的两个浏览按钮分别打开 ZIP 文件和目标目录选择器。F3、F4 保留手动输入。当前路径缓冲区均为 4096 字节，包含末尾零。F2 提取单项，F5 提取全部或命令行筛选项。对传统 ZipCrypto 归档，Unz 和 MiniUnz 共用已有解码实现，支持存储和 DEFLATE。暂不支持 AES。

交互模式每次提取单独询问密码，输入仅显示星号。取消或提取结束后清空输入及密钥状态。批量提取先检查所选加密成员的头部，后台模式遇到需要密码的成员直接报错。头部校验只有一个字节，每项仍须核对数据范围、解压长度和 CRC 后才提交。提交后尝试恢复 ZIP 修改时间。批量操作逐文件提交，后续文件失败时已提交的文件会保留。

## 807. 消息板字节接口

原版 63.1 和 63.2 映射到原生 SYSTEM_DEBUG_BYTE（176）。写入保留来源标记，读取使用共享消费游标，空队列可与字节零区分。FIFO 保留最近 65536 字节，慢读者从最早尚存的数据继续。消费字节不影响 BOARD 读取最近 8192 条记录的快照。

## 808. nForce 收发中断

forcedeth 沿用 PCI 网卡的 MSI 和 INTx 路由，只打开收发事件，链路状态继续轮询。发送超时重建 DMA 队列后清除旧事件并恢复中断。无法绑定时使用轮询。五种 PCI 型号通过 QEMU 寄存器模型检查，仍需实机验证。

## 809. Graphics Board Library

从原版 develop/libraries/gblib 复用 C 绘图算法和示例，改用原生 64 位指针及 SysV 调用约定。/LIB/GBLIB.K64 提供读写像素、线、矩形、填充、圆、普通和透明复制共 8 个接口。补上矩形裁剪和同缓冲区重叠复制。/SYS/GBLIB 启动示例，300 × 200 像素与原版逐点一致。

## 810. KFar 加密 ZIP

双栏归档面板的 F5 复用 Unz 和 MiniUnz 的成员布局及传统 ZipCrypto 解码。选择目录时检查其下的加密成员。密码框按字符显示星号，允许退格和取消。开始写文件前每次事件循环检查一个加密头，失败时清空密码并允许重试。每个文件仍独立校验长度和 CRC 后提交，再尝试恢复 DOS 修改时间。后续失败会保留已经提交的文件。暂不支持 AES 和归档内编辑。

## 811. 进程光标句柄

原版 37.4 至 37.6 的间接加载、选择和删除分别映射到 SYSTEM_CURSOR_LOAD、SYSTEM_CURSOR_SELECT、SYSTEM_CURSOR_DELETE（177 至 179）。输入为 32 × 32 BGRA 数据和热点坐标，每进程有 8 个槽位。各窗口独立选择，删除后恢复默认光标。Voxel 和 LogEl 已接入。原版从路径或 CUR 文件载入的方式仍未实现。

## 812. AR81xx 收发与链路事件

Atheros L1C 和 ALX 驱动启用收发队列及 PHY 链路变化中断，沿用原版中断合并参数。保留轮询回退及复位恢复。QEMU 寄存器模型覆盖 1969:2062 和 1969:1091，尚未验证实体网卡。

## 813. 向量绘图库

从 develop/libraries/vector 移植 VECTORS.K64 的 14 个导出和 example_logo 示例。复用原版五组控制点、CP866 提示和 x87 极坐标计算，修正贝塞尔步长漏掉首段的问题。原生轮廓和字体接口增加长度参数。运行 /SYS/VECTORS 可移动、旋转和缩放图形。

## 814. KFar 递归搜索

按原版 filetool.inc 的查询和结果对话框实现 Alt+F7。按掩码遍历当前面板目录树，可用内容、大小写和整词条件筛选。F8 选择自动识别、CP866、CP1251 或 KOI8-R。结果列表支持中止、新搜索、F3 预览和 Enter 跳转定位。

目录队列和结果索引复用 1 MiB 传输区。每次只保持一个目录和一个内容文件打开。文本搜索沿用查看器的分页读取，跨 32 KiB 调度边界保留匹配状态。工作区不足、路径过长或读取失败时标为部分结果，介质变化时关闭搜索。

## 815. CUR 光标文件

在 811 节间接加载的基础上，SYSTEM_CURSOR_LOAD 现可按路径或从内存读取 CUR。RDX 为 0 时 RSI 指向路径，R10 指定路径编码。RDX 为 1 时 RSI 指向文件数据，R10 给出字节数。支持 32 × 32 的 1、4、8、24 和 32 位未压缩 DIB。文件上限为 16383 字节。32 位图像中非零 alpha 均按不透明显示。

## 816. R6040 链路初始化

从原版 RDC R6040 驱动移植直连 PHY 自动协商配置和 IC Plus 交换芯片扩展寄存器初始化。确认芯片身份后才访问扩展寄存器。MDIO 写入超时会结束当前初始化。寄存器模型已验证，实体设备待测。

## 817. Libs-Dev 文件接口

LIBIO.K64 提供原版 15 个导出。原生接口用 64 位位置和计数，文件掩码按 CP866 区分大小写，SEEK_END 正偏移从末尾向前计算。O_SHARE 和 O_TEXT 保留。动态链接示例 FILEIO 支持 list、size、read、tail、put、append 和 cut。

## 818. KFar 屏幕列表

F12 打开原版风格的编号列表。0 为面板，其他条目为编辑器、查看器和已停止的搜索。可用数字、字母、方向键或鼠标选择，Ctrl+Tab 和 Ctrl+Shift+Tab 循环切换。挂起屏幕按需占用目录名堆的连续块。编辑器保存当前字节和原始快照，查看器保留文件描述符和页缓存，搜索保留结果路径及索引。

面板 F10 和窗口关闭请求会逐个询问未保存的编辑，Esc 取消。换盘后保留编辑内容，原文件写入仍检查介质代次。ZIP 浏览器、活动搜索和模态对话框需先退出或停止才能切换。

## 819. 窗口外坐标和最大化

原版 37.1 映射到 SYSTEM_POINTER_CLIENT（180）。同一次查询返回客户区相对位置、按钮、客户区宽高及屏幕坐标。相对位置的两轴均按有符号 16 位解析，窗口外的 (-1, -1) 对应零扩展的 0xffffffff。Eyes 和 MOS3DE 已接入。

SYSTEM_WINDOW_CONTROL 新增 WINDOW_TOGGLE_MAXIMIZE（17）。调用窗口用零目标和零附加参数切换最大化和还原，复用标题栏按钮的实现。KFar 的 Alt+F9 通过窗口尺寸事件重新排版。

## 820. R6040 中断

收发完成和链路变化接入 PCI 中断路由。异步复位开始时先屏蔽设备中断，恢复后重新启用。绑定失败仍可轮询。当前验证使用寄存器模型及模拟中断，尚需实体设备复核。

## 821. Libs v2 和 UNIQ

从 programs/develop/libraries/libs_v2 移植 ARRAY.K64 和 LIBRARY.K64。支持按整数、字符串及带长度的二进制键存取指针，库加载器按名称解析导出符号。键和值由调用者持有，扩容可能改变表地址。

新增命令 `uniq [-c] [-d|-u] [-i] INPUT [OUTPUT]` 通过动态加载调用数组库。按整份文件去重，保留首次出现的顺序。-c 输出次数，-d 只显示重复行，-u 只显示出现一次的行，-i 忽略 ASCII 大小写。

## 822. KFar 面板、同目录复制和编辑器剪贴板

Ctrl+1 和 Ctrl+2 分别显示三列、两列名称，按列从上到下排列。Ctrl+3 显示名称、大小、日期和时间，Ctrl+4 显示名称和大小。左右面板独立切换，翻页、滚动、前缀搜索和点击定位使用当前面板的可见容量。初始布局保持原有设置，尚未从原版 INI 恢复两侧模式。

KFar 和 KFM 的 Shift+F5 将光标项复制到当前目录，忽略其他标记，禁止覆盖。编辑器可用 Shift 配合方向键或单击扩展选区，Ctrl+方向键按词移动，Ctrl+A/C/X/V 选择、复制、剪切和粘贴。粘贴先转换编码和换行，再检查容量。转换或写入剪贴板失败时保留原文和选区。

## 823. 输入状态与左右修饰键

原版 37.3 映射到 SYSTEM_POINTER_BUTTONS（181）。返回最近一次报告的按住、按下、释放、左键双击和双轴滚轮标志，查询不会取走排队的输入事件。MouseState 已接入。SYSTEM_INPUT_ACTIVITY 在 R8 补充左右 Shift、Ctrl、Alt 各自的状态，原有 RAX 活动序号和 RDX 汇总状态保持不变。

## 824. PCnet 收发中断

PCnet 通过 PCI 中断路由接收收发通知。主动发送时保留 CSR0 的 IENA 位，轮询路径避免提前确认等待处理的中断。QEMU 的 FAST III 和 Home 用例覆盖端口访问、32 项收发环、近 MTU 双向传输与链路恢复。PCI 路由由宿主模型验证，实体板卡待测。

## 825. Libs v2 文件库和 DU

移植 libs_v2/fs.c，FS.K64 提供 UTF-8 路径、目录记录、文件读写、递归统计和目录树操作。DU 通过 LIBRARY.K64 解析库符号。`du PATH` 汇总子树文件字节数以及文件和目录数量，`du -a PATH` 逐项输出。统计的是文件长度，未计入簇对齐产生的额外空间。目录树回调的路径语义见第 829 节。

## 826. KFar 持久化配置与文件关联

参照原版 kfar.asm，在 /SETTINGS/KFAR.INI 保留 Panels、Editor、FolderShortcuts、Associations 和 Menu 段。动态加载 LIBINI.K64。两侧初始采用原版双列名称模式。退出时仅写回本次变动的布局和排序键，逐项保存，介质代次变化时停止。只读介质上的改动只在当前会话有效。

左 Ctrl+1 至 4 切换布局，右 Ctrl+0 至 9 打开配置的常用目录。识别 /rd/1 启动卷前缀。EOLStyle 可选 DOS、Unix、Mac，随镜像提供的配置采用原版 Unix。Enter 优先按扩展名启动配置的应用，找不到时回退到系统关联。Menu 或 Shift+F10 打开文件操作菜单，支持方向键、快捷字母和鼠标。内置 ZIP 面板保留优先级。

## 827. 前台窗口滚轮累计值

对齐原版 37.7。前台窗口通过 SYSTEM_POINTER_WHEEL（182）一次读取并清空两轴累计值。切换焦点时清零，按命中窗口分发的滚轮事件仍可用。MouseState 显示最近读取的数值。

## 828. Tulip 发送环

参考 dec21x4x.asm 恢复四项 DMA 发送环。四槽均由网卡持有时拒绝第五次提交，完成后按序回收并回绕。专项在 QEMU 使用 Tulip DMA，寄存器夹具覆盖 DEC 21040、21041、21140、ASIX AX88140 和 ADMtek AN985，尚待实体板卡验证。

## 829. Libs v2 目录回调

FS.K64 为复制、移动和删除分别传递子项路径，先通知目录再进入其子项。目标路径保留相对层级和长文件名，删除时目标为空。单文件成功后通知一次。

注册回调的目录操作会额外遍历一次源树。回调表示计划处理的项目，整树提交结果以函数返回值为准。枚举失败时中止已挂起的内核任务。同卷移动保留直接重命名路径。

## 830. BGITest 与 LIBGFX

从原版 BGITest 复用 CHR 字体数据，移植矢量字形解析和交互，使用 LIBGFX.K64 绘图上下文。通过 /SYS/BGITEST 或 /PROGRAMS/BGITEST.BIN 启动，字体位于 /SYS/FONTS。

## 831. 设置桌面工作区

对齐 48.6。SYSTEM_SET_WORKAREA（183）接收带符号闭区间，RSI 高低各 16 位为左右边界，RDX 为上下边界。相等或逆序保留该轴，双 0x7fff 恢复默认。工作区保留任务栏占位，最小 128×25。分辨率或任务栏重排后恢复默认。双核 QEMU 已验证最大化、异形窗口遮罩和命中区域。

## 832. AD1819A 编解码器

参考 a5536/geode.c，在 ICH、nForce 和 SiS 路径复用 FM801、VIA 的槽请求和专用采样率设置。保留标准 VRA 与固定 48 kHz 路径。寄存器模型与音频采集已验证，尚待真机测试。

## 833. Fast Call Test

对照 develop/fast_call_test/test.ASM，保留 CPUID、RDTSC 与原版空循环基线。FASTCALL.BIN 实测原生 SYSCALL，默认执行 1,048,576 次，-q 执行 4096 次。结果发往终端和调试输出。未启用 32 位调用路径。

## 834. System X-Tree 文件浏览器

参照 [原版说明](../../kolibrios/programs/other/outdated/sysxtree/xtreeinf.txt) 移植。Run 输入 sysxtree 或 sysxtree /PROGRAMS。使用 FS.K64 获取目录项数及打开文件，长文件名按 UTF-8 分批读取。F2 按名称、扩展名、大小和日期切换排序，F3 用 TinyPad 查看，F5 复制，F6 粘贴，F12 刷新，Tab 编辑路径。方向键、翻页键、Enter 和 Backspace 用于导航。

与 Files 和 KFM 共用 KLF1 剪贴板格式，粘贴前检查介质代次、源元数据和目标冲突。F6 只接受复制列表。磁盘按钮和图标见第 838 节。打开、保存和目录选择对话框见第 839 节。

## 835. 桌面背景更新事件

对齐 15.8、15.9 和背景事件 5。SYSTEM_BACKGROUND_REDRAW（185）请求局部更新，每个线程独立合并未读矩形。等待 EVENT_BACKGROUND 只清通知，SYSTEM_BACKGROUND_DAMAGE（184）读取并清空闭区间，R8 区分空范围和原点单像素。背景源或逻辑尺寸变化会通知整个桌面。合成器目前仍重绘整帧。

## 836. EMU10K1X 编解码器初始化

CT0200 前置模拟输出接入 AC’97 厂商识别和采样率配置，覆盖标准 VRA、固定 48 kHz、AD1819A 专用寄存器和耳机输出。无效芯片 ID 会阻止播放启动。QEMU 使用寄存器模型，实体声卡待测。

## 837. Charset 字符集转换

CHARSET.K64 复用原版 develop/libraries/charset 的三张单字节映射表和 translate8，导出 version、dos2win、win2dos 和 koi2dos。终端执行 `charset dos2win INPUT OUTPUT` 可将 CP866 转为 CP1251。反向转换用 win2dos，KOI8-R 转 CP866 用 koi2dos。保留原版有损映射，分块处理嵌入的 NUL，不覆盖现有文件。

## 838. System X-Tree 卷选择和原版图标

工具栏提供刷新、查看、排序、上级、上下选择、复制、粘贴和帮助。F1 打开帮助，F7 轮换已挂载卷，也可点击按钮切换物理卷、临时盘和虚拟磁盘分区。显示当前卷标。原版 systr12.GIF 的图标坐标取自 getimgproc，生成器用 Pillow 提取 BGR 像素，常规汇编直接使用 xtree.bgr。

FS.K64 识别数字卷前缀，保留 1:/ 等根路径末尾的斜杠。DU 遇到 BDFE_VOLUME 时累加目录树中的文件长度，避免将卷容量计为单个文件。QEMU 双盘用例覆盖物理卷切换、跨卷复制和卷根递归统计，临时盘和虚拟盘按钮尚待单独验证。

## 839. System X-Tree 原生路径选择器

在包含 user/common/open-dialog.inc 前设置 `FILE_DIALOG_XTREE = 1`，即可在当前客户端使用 X-Tree，默认客户端继续使用 Files。沿用 64 位私有管道传递以 NUL 结尾的 UTF-8 路径。打开模式支持逗号分隔的扩展名过滤，保存模式按 F4 输入新文件名，目录模式按 F4 选择当前目录。已有可写目标需要确认，只读目标和文件夹不能作为替换目标。对话框本身不写文件。

## 840. 显式文件名编码

对齐原版 68.28。SYS_PROCESS 的 PROCESS_LOAD_FILE_ENCODED（73）使用 RDX 指定 CP866、UTF-16LE 或 UTF-8。路径首字节按实际内容读取，沿用 51 的 KPCK 解压、空文件和内存释放约定。原有 51 保留自动识别。Slovarik 优先读取有效 UTF-8 文件名，也接受原版 CP866 俄文词典配置。

## 841. Tulip 收发中断

参照原版 DEC 的 0x1ebef 掩码设置 CSR7，按 CSR5 状态处理收发完成及异常。PNIC 保留链路事件供自动协商轮询。PCI 路由由宿主模型验证，QEMU 覆盖 21040、21041 和 LC82C168 的外置 MII、内置 NWay 路径。实体网卡待测。

## 842. RasterWorks 文字绘制

RASTERWORKS.K64 提供 drawText、cntUTF-8、countUTF8Z、charsFit 和 strWidth。支持 CP866、UTF-16LE、UTF-8、24 位及 32 位画布和组合样式。通过 Run 启动 rasterworks 可查看 ktcc 示例。已检查六种样式与俄文字符，尚未和 32 位输出逐像素对照。

## 843. 拖动桌面快捷方式

参照 icon_new/Moving.inc，左键按住快捷方式并移出 4 像素范围时预览网格位置。靠右、靠下的图标分别采用负列号和负行号。窗口、任务栏、Dock 和已有图标所在位置拒绝放置。松手后校验并写入 /SETTINGS/ICONS64.CFG，写入失败保留原位。焦点切换、布局重排或鼠标事件队列溢出会取消拖动。

桌面用背景更新事件通知旧位置和新位置覆盖的区域。图标管理器自动刷新未修改的布局，保留待保存编辑。发生冲突时 F2 拒绝覆盖，F5 放弃本地修改并重新读取。SYSTEM_DESKTOP_ICONS 的子操作 4 读取布局和版本，5 和 6 分别按 R10 指定的版本保存和重置。成功时 R8 返回当前版本，版本过期返回 -12。旧子操作 0–2 不变，3 仍为无效请求。

## 844. 线程工作目录

按原版 30.1、30.2、30.4、30.5 的语义实现 PROCESS_SET_CWD（74）和 PROCESS_GET_CWD（75）。新线程和子进程继承创建时的目录，之后各自切换。根目录共用只读字符串，首次切换到非根目录时按线程槽分配 4096 字节。支持 CP866、UTF-16LE 和 UTF-8。读取返回含终止符的字节数，缓冲区过短返回 -10，保留缓冲区原值。

## 845. Intel PRO/100 中断

i8255x 接入收发、接收资源耗尽和命令完成中断。每批发送请求一次完成通知，后续命令保留中断使能。QEMU i82557a 和 i82559c 验证了发送环回绕、命令重试、近 MTU 收发和链路恢复。PCI 中断路由另用宿主模型检查，真机待测。

## 846. 文件和颜色对话框

原生 PROC_LIB.K64 提供原版的 10 个导出。移植 ktcc 示例 DIALOG.BIN，通过 Files 选择文件、另存为或选择目录，通过 COLRDIAL 选择颜色。Files 支持指定起始目录和默认保存文件名。窗口布局沿用 64 位应用，尚有视觉差异。

## 847. 快捷方式右键菜单

参照 icon_new/RButton.inc 区分桌面空白处和图标。空白处可添加快捷方式，图标菜单可打开程序、查看属性、打开管理器或移除快捷方式。移除需要再次确认，只修改布局文件。锁定状态写入 /SETTINGS/ICONLOCK.CFG，重启后保留，锁定期间仍可打开程序。

## 848. 经典桌面内核资源

1024×768 默认布局复用 wallpaper.bgrx，classic-stock.runs 保存相对壁纸发生变化的图标和文字像素。任务栏单独取 classic-base.bgrx 底部 28 行。保留完整参考帧供测试逐字节比对。此项减少 2,869,384 字节内嵌数据。配合工作目录按需分配，合并后的内核为 43,429,888 字节，128 MiB 双核 QEMU 已恢复启动。

## 849. 原版桌面菜单配置

从英文发行版提取 /SETTINGS/ICON.INI 的 [rbmenu] 段。每次右键单击桌面空白处时按文件顺序读取，默认显示 Processes、Theme settings、Background 和 System panel。可加入 Calculator=calcplus 或 Editor=/PROGRAMS/TINYPAD.BIN 形式的启动项。菜单宽度随标题变化，最多读取 30 项。文件超过容量限制、有内嵌零字节或没有可用行时回退到内置菜单。右键单击图标仍可打开 Icon manager。快捷方式布局继续使用 ICONS64.CFG。

## 850. 命名目录别名

原版 30.3 对应 SYSTEM_BIND_DIRECTORY（186）。RSI 指向 1 至 63 字节的 UTF-8 名称，RDX 指向已存在的物理目录。执行 `searchap -a KTools /My Tools/` 后可通过 /KTools 访问该目录。除 /k 和 /kolibrios 外可绑定一个额外名称，保留名和已有根目录返回 -4，槽位占用返回 -12。移除介质后可重新绑定。

## 851. SiS 900 和 7016 中断

驱动处理读取后清除的中断状态，覆盖收发、接收停滞和 DMA 故障。复位后恢复中断，无法使用中断时保留轮询。宿主寄存器模型和 QEMU 夹具覆盖 0x03、0x84 和 0x91 三种修订，实体板卡待测。

## 852. 运行时动态绑定

将原版 DLL.OBJ 的 dll_load、dll_link、dll_sym、dll_loadlib 移植到 DLL.K64，增加 dll_close 和 dll_unload。只加载原生 K64 模块。导出表首项名为 lib_init 时调用初始化函数，加载失败时回滚本批绑定。DLLINFO.BIN 可列出模块导出并查询符号。

## 853. 从 ICON.INI 导入原版桌面

发行镜像带完整的英文版 /SETTINGS/ICON.INI。启动时优先使用有效的 ICONS64.CFG，没有有效快照时读取 INI。按文件顺序解析两字符节中的 name、path、param、ico、x、y。生成器从英文原版生成程序路径映射，改名后的 SHELL 仍能启动 TERM.BIN。自定义程序可填写绝对路径或 /PROGRAMS 下的短文件名。导入和右键菜单共用 24 KiB 文件上限。布局最多 64 项，标题仍限 11 个可打印 ASCII 字符，路径与参数各限 127 字节。布局无效时整批回退到内置桌面。

位置按最接近的 68 像素网格及有符号偏移保存，负坐标从右边或底边起算。KIC1 每条记录的第 12、13 字节存放偏移，14、15 为 PX 标记，纯网格记录的这四字节仍为零。拖动单个图标时清除该项偏移，右键 Snap to grid 一次对齐全部图标。修改写入 ICONS64.CFG，保留 INI 原文。测试覆盖修改后重启和两种坐标锚点。

## 854. 虚拟根设备枚举

原版 70.1 和 80.1 的设备根目录通过 SYS_MUTATE 的 MUTATE_READ_DEVICE_ROOT（39）读取，RSI 指向 /。普通目录调用的 / 仍指向启动卷。复用 BDFE 编码、分页、计数和介质代际检查。设备按物理设备键去重，并列出已装载的临时盘、镜像与光驱。新增 /vblkN/1、/mmcN/1 分区入口。双核 QEMU 已测 VirtIO 与 USB 的枚举、打开及热拔出。

## 855. Myson MTD80x 中断

MTD800、MTD803 和 MTD891 接入收发及异常中断，处理发送下溢、接收缓冲耗尽及复位恢复。六类端口网卡共用 PCI 中断分发代码。宿主寄存器模型与 QEMU 模拟中断通过，尚未实测物理网卡。

## 856. NETWORK.K64 与 LOOKUP

从原版 NETWORK.OBJ 移植 IPv4 字符串转换、getaddrinfo、异步 start/process/abort 和 freeaddrinfo。异步调用期间须保持请求结构地址稳定，返回 -1 表示仍在等待。并行解析使用独立 UDP 句柄，详见第 857 节。LOOKUP.BIN 使用原生库解析主机名和服务，示例入口为 /KOLIBRIOS/DEVELOP/EXAMPLES/NSLOOKUP。

## 857. UDP 句柄与并行 DNS

保留 SYS_SYSTEM 21–24 的进程默认端点。新增 187–190，分别为 SYSTEM_NET_DGRAM_OPEN、SEND、RECV、CLOSE。OPEN 的 RSI 指定本地端口，0 表示自动分配。成功时 RAX 返回非零句柄，RDX 返回实际端口。收发沿用默认端点的参数，额外通过 R9 指定句柄。关闭时 RSI 指定句柄。内核按进程和句柄匹配，重新绑定同一端口会得到新句柄，进程退出回收全部端点。

参照原版 network/socket.inc，每个端点按到达顺序缓存 10 个数据报及其来源，队满时忽略新报文。短缓冲区返回 -10，数据留在队首。NETWORK.K64 的异步查询各自持有句柄，取消其中一个不影响其他查询。可执行 `lookup -p host1 host2` 并行查询并按输入顺序输出。UDP 端点现按需分配，见第 861 节。

## 858. 压缩程序启动

按原版 70.7 启动流程识别 KPCK，复用 68.27 解码器处理方法 1、65 和 129。临时页可写且不可执行。解包后按实际大小调整页面，重新校验 K64APP01 头和入口，再应用原生映射权限。压缩文件和解压后的代码镜像各限 2 MiB。损坏镜像和 32 位程序均拒绝执行。

## 859. VIA Rhine 中断

接入接收、发送和链路变化中断，补充发送下溢、接收停滞及 Rhine II 描述符写回异常恢复。宿主 PCI 模型和 QEMU 夹具覆盖 VT3043、VT6100、VT3065、VT3106、VT3053，实体板卡待测。

## 860. zSea PNG 转换插件

CNV_PNG.K64 复用 KIV 的 PNG 与 DEFLATE 解码器。PNG2RAW.BIN 按原版 zSea 的 44 字节 RAW 文件头写出图像，支持 Adam7、调色板、灰度透明通道和 16 位采样。保留 zSea 现有查看流程，独立转换入口可用 PNG2RAW 调用。

## 861. UDP 端点按需分配

移除固定 8 项的 UDP 表。绑定端口时分配一个物理页，包含套接字状态、发送缓冲和首个接收数据报。队列增长时每页再容纳两个数据报，最多缓存 10 个。关闭、进程退出、DHCP 租约失效或 USB 网卡重置时释放相应页面。自动端口分配在 49152–65535 中最多查找一圈，耗尽返回 -12。显式端口和自动端口共用占用位图。

系统调用 129 先校验完整输出范围，再按批复制记录。TCP 诊断编号从 65552 起分配，UDP 为本地端口加 16。Socket debugger 每页显示 23 行。LOOKUP 的并行模式按参数数量分配请求数组。实际并发量受可用内存、端口和命令行容量限制。测试同时打开 258 个 UDP 端点和一个 TCP 监听套接字，并让 9 个 DNS 查询按相反顺序收到响应。

## 862. 动态库路径与 KPCK

原版 68.18 和 68.19 对应的原生模块加载器支持 KPCK 压缩库和压缩依赖。PROCESS_LIBRARY_OPEN_ENCODED（SYS_PROCESS 76）使用 RSI 传路径、RDX 指定 CP866、UTF-16LE 或 UTF-8。原有子操作 23 保留路径标签语义。解包后校验 K64LIB 布局，依赖失败时回滚本次加载。

## 863. EMU10K1X 通道状态

按原版初始化三路 IEC-958 通道状态。前置模拟播放启停时保留其他播放通道和录音触发位。QEMU 寄存器模型已验证，尚未实现独立数字音频输出接口或实测实体声卡。

## 864. zSea BMP 转换插件

新增 CNV_BMP.K64 和 BMP2RAW.BIN，复用 PNG2RAW 的命令行处理和 RAW 输出流程。支持未压缩 BMP、RLE4、RLE8、位域以及自顶向下和自底向上的扫描行。保留现有 zSea 查看流程。

## 865. 带路径编码的程序启动

对照原版 80.7，新增 SYS_PROCESS 子功能 77（PROCESS_SPAWN_ENCODED）。RSI 指向路径，RDX 指向参数，R10 取 0 自动识别或 1、2、3 指定 CP866、UTF-16LE、UTF-8。R8 可设为 SPAWN_DEBUG 挂起启动。成功时返回 PID 和初始 TID。旧入口继续忽略 R10 和 R8。同步修正原版 68.18 和 68.28 对应接口的编码 0 处理。

## 866. TCP 动态连接和套接字快照

移除 16 个活动套接字的固定限制。每条连接用一页保存状态和发送数据，接收环按需分配。监听积压上限按原版设为 20。关闭监听器会释放未接受的子连接，已接受的连接可继续传输。TIME_WAIT 仍保留 256 项。

系统调用 129 每批复制 100 项。Socket debugger 先查询条数，再按需扩展进程内存。QEMU 验证 258 个 UDP 端点和 121 个 TCP 监听器共存、退出回收和跨接收环边界的数据完整性。

## 867. AHCI 非排队命令错误恢复

非排队 DMA 出错后恢复端口，原请求返回错误。残留错误状态通过下一笔普通 DMA 成功完成后清除，再启用 NCQ。QEMU 两块 SATA 盘均可在越界读取失败后继续读取文件。

## 868. zSea GIF 转换插件

CNV_GIF.K64 和 GIF2RAW.BIN 复用 KIV 的 LZW 解码器，支持 GIF87a、GIF89a、交错扫描和多帧动画。RAW1 帧表使用相对偏移，可直接写入文件。QEMU 逐字节比对四组输出并验证损坏输入。

## 869. 读取当前目录的短缓冲区行为

对照原版 30.2 和 30.5，新增 PROCESS_GET_CWD_BOUNDED（78）。RSI 指向缓冲区，RDX 指定字节容量，R10 选编码，0 默认为 CP866。返回值为实际写入字节数，包含终止符。空间不足时仅写入完整字符，连终止符都放不下时返回 0。原有子功能 75 保留严格查询和短缓冲区不写入行为。

## 870. AHCI 等待时间

AHCI 复用 ATA 校准时钟，端口空闲等待 1 秒，普通命令等待 5 秒，长命令保留 30 秒预算。时钟校准失败时回退到有界轮询。QEMU 冷启动用例覆盖端口忙状态。

## 871. zSea JPEG 转换插件

CNV_JPEG.K64 和 JPEG2RAW.BIN 复用原版源码中的 IJG 解码器，与 KIV 共用解码代码。支持基线、渐进、CMYK 和灰度输入，输出真彩或灰度 RAW。插件独立分配解码内存，RAW 输出限制为 64 MiB。

## 872. TCP 最大报文段协商

IPv4 主动和被动握手均通告 MSS 1460。对端未声明时发送上限保持 536 字节，声明时取对端值与本地上限的较小值。完整校验选项后才保存协商结果，避免错误 SYN 影响下一次握手。

## 873. TCP 窗口缩放

对照原版 tcp_input.inc 和 tcp_output.inc，主动握手提供窗口缩放选项，被动握手仅在对端提出时响应。SYN 包的窗口值保持原值。协商成功后，本地移位值为 2，对端移位值上限为 14。接收环由 8 KiB 增至 128 KiB，按需分配物理页。QEMU 对端填满整个接收窗口并跨越尾部，验证窗口重新开放及 144,000 字节完整性。

## 874. 读取符号链接

对照原版 70.12 和 80.12，SYS_MUTATE 子功能 40 接收 RSI 路径、RDX 输出地址和 R10 容量。RAX 返回状态，RDX 返回含终止符的写入字节数，失败时计数为零。Shell 的 readlink 已接入，旧接口 19 仍可用。

## 875. ATAPI 逻辑块大小

IDE 和 SATA 光驱按容量响应处理 512、1024、2048 和 4096 字节逻辑块，统一换算容量、缓存、跨块读取和多会话起始位置。其他块大小会被拒绝。四种尺寸用模拟响应验证，标准光盘另在 QEMU 中验证换盘与文件读取。

## 876. zSea 旋转和翻转插件

ROTATE.K64 和 RAWROT.BIN 复用原版 ROTATE.OBJ 的汇编循环，支持左右旋转和水平、垂直翻转。可处理静态 RAW 以及 GIF2RAW 生成的多帧 RAW1，旋转时同步转换帧位置。1、2、4 位图像以行对齐方式重新打包，保留调色板和位深。

## 877. 套接字可读长度

对照原版 socket.inc 的 MSG_PEEK，增加两个 SYS_SYSTEM 子功能。191 用 R9 指定 UDP 句柄，返回队首数据报长度或空队列的零。192 用 R10 指定 TCP 句柄，返回全部未读字节数，暂时无数据返回 NET_TCP_AGAIN，读到流末尾返回零。句柄零选择当前进程默认端点。两个调用均不复制或消费数据。

## 878. TCP 时间戳与旧报文

对照原版 TCP 输入、输出路径协商时间戳，记录最近时间戳和上次确认序号。双方启用后，数据、确认和关闭报文携带 12 字节选项。按 32 位回绕顺序识别过期报文，24 天空闲后解除旧值约束。重发已完整接收的数据时再次确认，避免上一次确认丢失导致停顿。未实现基于时间戳的动态重传超时估算。

## 879. 设备、分区和文件夹统一枚举

SYS_MUTATE 子功能 41 对应原版 70.1 和 80.1。可从根目录列出设备，再进入分区和卷内目录。子目录开头的 `.`、`..` 计入分页条数，设备和卷根目录省略这两项。保留旧接口的索引规则。

## 880. IDE 多扇区 PIO 传输

参考 hd_drv.inc 实现连续 PIO 读写。LBA28 每次最多 256 个扇区，计数 0 表示 256。LBA48 每条命令最多传输 32768 个扇区。QEMU 已验证 DMA 故障后切换到 PIO，跨越 256 扇区边界读写时内容和命令数符合预期。

## 881. zSea 直接打开压缩和位域 BMP

浏览时使用 CNV_BMP.K64 读取 RLE4、RLE8、RGB555、RGB565 和 32 位位域图。普通 BMP 沿用流式读取。损坏图片不会替换当前画面。QEMU 验证浏览、旋转与 PNG 导出。

## 882. IPv4 本机单播分片重组

对照 `network/IPv4.inc`，按源地址、目的地址、协议和标识同时跟踪 64 组分片。首片可以最后到达。记录每个 8 字节块的覆盖情况，丢弃重叠或尾部冲突的整组数据。每组从首次收到分片起保留 15 秒，每秒回收过期槽位，收到新片时也可复用过期槽位，切换本机地址时清空。完成后重建 IP 头并交回原有协议处理程序。

首版以 1500 字节为上限，§885 已扩展为完整的 IPv4 长度范围。带选项的 IPv4 接收见 §922，UDP 广播的接收见 §888。

## 883. ATAPI 短响应

AHCI 根据 IDENTIFY PACKET 选择 12 或 16 字节命令。AHCI 和 IDE 分别按 PRDBC 与 PIO 实际计数解析 REQUEST SENSE，支持 8 字节描述符格式和含 ASC、ASCQ 的短固定格式。拒绝截断响应和不完整扇区，避免因有效短响应停用整个端口。

## 884. zSea 全屏浏览快捷键

对照 `key.inc` 和 `full_win.inc` 补齐全屏 Home、End、PgUp 和 PgDn，按当前排序浏览。小键盘 Enter 切换全屏，窗口模式支持小键盘加减、乘除和 Ctrl+O。全屏适配屏幕，返回窗口时恢复原缩放。

## 885. IPv4 大报文与发送端分片

对照 network/IPv4.inc 的 ipv4_fragment，在网卡之上拆分 UDP 和 ICMP 回显应答。每片最多 1480 字节数据，独立重算 IP 校验和。驱动发完一片再提交下一片。当前一次只发送一组大报文，其他 UDP 端点可以等待，普通短包可以穿插发送。

接收端按需分配 4 KiB 页，按偏移记录分片。重组后最多 65535 字节，交给 ICMP、UDP 或 TCP。UDP 小包仍内联，NET_UDP_PAYLOAD 保持 1472，新增 NET_UDP_MAX 为 65507。用户缓冲区不足时保留队首，读取成功、关闭端点或清理网络状态时释放大包页面。UDPServ 按原版 BUFFERSIZE 预留 64 KiB。QEMU 已验证最大 UDP 报文往返、分片回显、携带 FIN 的 TCP 分片重组和 UDPServ 接收跨帧报文。

## 886. 光驱退盘事件

参考 blkdev/cd_drv.inc 的 check_ATAPI_device_event，在空闲轮询中通过 MMC GET EVENT STATUS NOTIFICATION 查询介质事件。收到物理退盘请求后执行解锁和退盘，再恢复当前卷。对不支持事件查询的设备停用该查询，保留既有介质检查。对完整的 8 字节回复，兼容标准长度字段 6 以及 QEMU IDE 和 AHCI 返回的 4。

## 887. zSea 壁纸模式

参考 win_bcgr.inc 和 backgrnd.inc，增加平铺、拉伸、按比例裁剪和等比居中。裁剪可选择九个锚点，居中可选择留白颜色。合成结果写入桌面壁纸缓存。最初的窗口内设置面板已在 §890 改为独立窗口。

## 888. IPv4 本机路由与 UDP 广播

对照 `network/loopback.inc` 和 `network/IPv4.inc`，将 127/8 及已启用网卡的本机 IPv4 地址送入本地协议栈。127/8 使用 127.0.0.1 作为主动连接的源地址。UDP 复用接收队列和校验逻辑，TCP 走握手、窗口、确认、关闭及 TIME_WAIT 流程。TCP 匹配同时检查两端地址和端口。回环通信不占用网卡发送缓冲区。§891 已将本机 Ping 接入 ICMP 收发路径。物理接口拒收来自 127/8 和冒用本机源地址的 IPv4 包。

UDP 支持 255.255.255.255 和本网段定向广播，直接使用全广播 MAC，跳过地址解析。/31 与 /32 没有定向广播。普通 TCP 和 ICMP 仍仅接收单播。回环接口枚举和统计见 §891。物理接口切换时仍使用全局网络状态清理。

## 889. 光驱读取期间的介质保护

参考 `fs/iso9660.inc` 的 prevent_medium_removal。光驱首次成功读取数据并确认支持介质事件后，发送 PREVENT MEDIUM REMOVAL。采用易失锁，避免重启后持续锁盘。退盘请求触发解锁和开仓，换盘读取后重新锁定。QEMU 验证 IDE 和 AHCI 锁盘、AHCI 非强制退盘以及换盘后再次锁定。

## 890. zSea 独立壁纸设置窗口

按原版 `win_bcgr.inc` 的交互，W 键和 Wall 按钮启动一个工作线程，通过 WINDOW_ATTACH 创建独立窗口。再次打开时激活已有窗口，保留位置和设置。主窗口继续负责图片解码和浏览。确认时主线程使用当前图片生成壁纸，避免引用切图前的缓存。取消或关闭标题栏不修改桌面。

## 891. 回环接口与 Netstat

参照原版 74 号系统调用和 Netstat 的接口选择逻辑，新增 SYS_SYSTEM 操作 `SYSTEM_NET_INTERFACES`（193）。RSI 指向输出区，RDX 为记录容量。容量 0 查询数量，空间不足返回 FS_EOVERFLOW，成功返回记录数。每项 152 字节，前 40 字节沿用 NET_INFO，随后是收发字节数、掩码、网关、DNS、MTU 和五组协议计数。旧的 SYSTEM_NET_INFO 继续返回物理接口信息。

第 0 项为 Loopback，第 1 项为当前启用的网卡。Netstat 可点击列表或用 PgUp、PgDn 切换，Tab 依次切换六个页面，也可直接点击页面按钮。回环统计按完整 IP 包计算，本机 Ping 经过实际请求和回复校验。物理接口按交给协议栈和提交给驱动的以太网帧长度计数。外部 IPv4 被禁用或 DHCP 等待应答时仍可使用 127/8。

## 892. Intel HDA 硬件静音

参考 intel_hda 的 put_volume_mute，向支持静音的输出放大器发送双声道命令，覆盖已送入 DMA 的音频。共享节点只写一次，解除静音时恢复增益。命令超时后间隔 100 ms 重试，最多两次。软件混音器继续处理新样本。已用 QEMU 编解码器模型验证，尚未真机试听。

## 893. Screenshooter 自动保存和连拍

F3 打开拍摄设置，F4 切换自动保存，F5 开始或停止连拍。BMP 文件名中的星号按起始编号和 1 至 9 位宽度展开，延迟单位是百分之一秒。遇到已有文件跳过，编号用尽停止。路径可输入或粘贴 UTF-8 文本，支持 Ctrl+A/C/V 和中文双宽字符。EasyShot 继续使用原有 PNG 功能。

## 894. Netstat 协议统计

对照原版 Netstat 的 Physical、IPv4、ARP、ICMP、UDP、TCP 六页，为每个接口分别记录五组 64 位收发包数。物理接口按通过 IP 头校验的分片计入接收量，协议分派只计重组后的报文。发送按交给驱动的分片计数，传输层仅计首片。回环接口不经过 ARP。原版 TCP 页其余三项是接收队列统计，见第 896 节。

## 895. FTDI 双向传输

参照原版 usbftdi 的 FTDI_SET_BITMODE，新增 SYSTEM_SERIAL 子操作 SERIAL_FTDI_BITMODE（20）。持有端口的程序可按芯片能力选择异步位操作、同步 GPIO 或 MPSSE，复用 SERIAL_WRITE 和 SERIAL_READ。写入排空后才能切换模式，切换会丢弃旧输入。已通过设备模型测试，实际采样时序仍需真机核对。

## 896. ARP 邻居表与 TCP 输入队列

参照原版 ARP.inc、tcp_input.inc 和 Netstat。Ping、UDP 和 TCP 建连共用 20 项 ARP 表，按下一跳查找。待解析项保留 20 秒，有效映射保留 600 秒。只学习与待解析地址匹配的应答。满表时替换最早到期项，地址更换或网卡恢复时清空。

网卡接收的 TCP 段先进入 50 项队列，复制以太网和 IP 头，按需分配数据页。每轮桌面循环最多处理 16 段，回环仍同步投递。Netstat 通过 SYSTEM_NET_DIAGNOSTICS（194）读取当前接口的队列深度、队列满或分配失败次数、TCP 头或校验和错误次数，以及 ARP 表。上下键滚动查看地址、MAC、状态和剩余秒数。SYSTEM_NET_ARP（195）支持写入、按地址删除和发送本机 ARP 通告。R10 取 4、5、6，RSI 指定下一跳，写入时 RDX 低 48 位为 MAC、R8 为生存秒数。零秒表示静态映射，诊断记录中 TTL 为 0xffffffff。静态项不会被动态查询替换。

## 897. AC’97 耳机输出

将 EMU10K1X 的独立耳机放大器初始化移至共享编解码器路径。FM801 和 VIA 也根据能力标志开启耳机输出，浮空读取和无耳机能力的设备保留原设置。尚未真机试听。

## 898. ANIMAGE 索引色 BMP

按原版 palette.inc 和 bmplib.inc 的处理顺序建立调色板。最多 2、16、256 色分别写入 1、4、8 位索引，超出时使用 24 位。工作区保存像素索引，导出不覆盖原图或撤销缓冲。

## 899. Ping 命令行和可配置 ICMP 回显

从菜单启动 Ping 仍打开单次探测窗口。在 Run 输入 `ping example.com -n 4 -i 128 -l 32 -w 300`，或在 Shell 输入 `run -c /programs/ping.bin example.com`。Shell 中省略参数进入交互输入。默认发送 4 次，每次 32 字节，TTL 为 128，超时 300 个百分之一秒。使用 `-t` 持续发送，Ctrl+C 停止并打印统计。

Ping 与 Tracert 共用 DNS 解析和终端接口。SYSTEM_NET_ECHO（196）接受 1 至 65500 字节数据，按原版 32 字节序列填充，超过 MTU 自动分片。收包核对来源、标识、序号、完整数据和 ICMP 错误引用。SYSTEM_NET_RESULT 返回耗时、响应地址及回复 TTL 或错误码。计时精度为 10 毫秒，每个任务可独立发起一次在途探测。修复命中 ARP 缓存时使用下一次重试时间计算往返耗时的问题。

## 900. AC’97 硬件音量

ICH、nForce、SiS 的 AC’97 混音器按原版 set_master_vol 调节主输出和独立耳机放大器，保留静音位。桌面总音量继续单独生效。QEMU ICH 的线性音量模型通过 PCI 设备和子系统标识识别，用软件补偿硬件档位余量。寄存器模型和 QEMU 录音已验证，实体声卡待测。

## 901. ANIMAGE 工具光标

复用原版七个 CUR 文件和工具映射。光标只在画布范围内切换，移出后恢复系统箭头。状态栏坐标根据滚动偏移和缩放倍数换算。

## 902. 多进程 ICMP 探测

Ping 和 Tracert 的目标、超时和结果随任务保存。同一任务须取走结果才能再次发起探测。内核轮转发送队列，分配序号时跳过仍在使用的值，按序号和报文内容匹配回复。一次 ARP 应答可唤醒同一下一跳的所有等待者。进程退出释放探测，设备移除或地址失效时保留已完成但尚未读取的结果。

## 903. Netstat 实时速率与网络配置

按接口分别记录收发字节数和采样时间，每半秒更新一次十进制 kB/s。切换页面保留采样，接口变更后重建基线。物理接口的 IPv4 页可点击 Configure 打开 NETCFG。

## 904. 更多 AC’97 混音器

FM801、EMU10K1X 和 VIA 复用 AC’97 主音量及耳机寄存器处理。前两者保留左右声道独立调节，VIA 联动调节。硬件已应用的衰减不再重复施加。已覆盖寄存器模型，实体声卡待测。

## 905. ANIMAGE 导入格式

复用 KIV 解码器导入 GIF 首帧、TIFF、XBM 和 XCF。按 F2 时建议使用同名 PNG，保留源文件。GIF 暂不导入后续帧。

## 906. TCP 自适应重传和快速重传

移植 tcp_subr.inc 的往返时间估算和 tcp_input.inc 的重复 ACK 判断。每条连接分别维护平滑往返时间和偏差，初次等待 3 秒，重传间隔限制在 1.28 至 64 秒，零窗口探测使用 5.12 至 60.16 秒。重发后不采用有歧义的样本。连续三个不携带数据且窗口不变的重复 ACK 触发快速重传。ARP 保留单独的重试策略。

多段发送和拥塞窗口见 §909。

## 907. ANIMAGE 选区和硬轮廓

已有选区可在画布内拖移，右键取消。粘贴内容按选区边界裁剪。硬轮廓工具在拖动时实时替换预览，下一段从前一段终点继续绘制。撤销和重做以完成的编辑为单位。

## 908. AC’97 PCM 输入

原版 ac97.asm 与 sis.asm 定义了 PCM_IN 寄存器。64 位驱动复用播放端的描述符布局，增加独立输入 DMA 环。应用通过 SYSTEM_PCM_CAPTURE（197）主动选择麦克风或线路输入，以 48 kHz、双声道、16 位有符号小端格式读取。一次读取 4096 字节，无完整缓冲时返回零。采集归发起进程独占，停止或退出时复位输入、恢复编解码器选择和增益，并清除样本。

ICH 兼容 AC’97 后端已通过寄存器模型和 QEMU 静音输入验证，真机输入质量待测。

## 909. TCP 分页发送环与拥塞控制

按原版 network/stack.inc 的 SOCKET_BUFFER_SIZE，每条连接可排队 128 KiB，按需分配 32 个页面。应用写入返回实际排队长度，队满时返回 NET_TCP_AGAIN。已发送和待发送字节共用环形缓冲区，累计确认移动读指针，关闭后先排空数据再发送 FIN。

发送量同时受对端接收窗口、拥塞窗口和 MSS 限制。重传只重发最早未确认的数据，保留已发送的最高序号。超时后拥塞窗口降至一个 MSS。快速恢复期间按重复 ACK 扩大窗口，新的累计确认结束快速恢复。窗口增长按 tcp_input.inc 的慢启动和拥塞避免公式计算。

## 910. HDA 模拟录音

SYSTEM_PCM_CAPTURE 复用 HDA 播放后端的编解码器命令通道，单独分配输入流和 DMA 缓冲。支持直连模拟 ADC 的麦克风和线路输入，指定输入不可用时返回错误。慢读者落后整环时跳过已被覆盖的数据。QEMU 已覆盖双工、麦克风和纯输出设备。一级选择器和混音器路径见 §913，真机采集待验证。

## 911. ANIMAGE 圆和椭圆

移植 graphlib.inc 的 calculate_circle 和 calculate_ellips，使用原版中点判定和分段误差递推，以 64 位整数保存误差，绘制时沿用画笔宽度。专项逐像素核对曲线、镜像和撤销重做。

## 912. TCP 乱序重组和接收窗口

原版 tcp_subr.inc 的 tcp_reassemble 留空。64 位接收环将乱序字节存入最终位置，按需分配位图，每页位图覆盖 32 KiB 数据。相同位置保留先到的字节。只向应用提交连续前缀，填平缺口后再确认后续数据和 FIN，避免提前报告 EOF。正常顺序收包无需分配位图。

移植 tcp_input.inc 的 SND.WL1 和 SND.WL2 检查，防止旧报文覆盖较新的窗口。序号比较使用 32 位差值的符号，覆盖跨越符号位和回绕两种情况。

## 913. HDA 模拟输入路由

在直连 ADC 之外，支持经过一级选择器或可逐输入静音的混音器采集。拒绝修改播放路径正在使用的节点。设置后回读核对来源，退出和失败时恢复原有选择、增益与静音。一级路由通过 EFI 拓扑模型验证，多级路由和实体设备仍待验证。

## 914. TinyPad 输入框

对照 tp-tbox.asm 和 tp-key.asm，打开、另存、查找和替换输入框支持左右移动、Home、End、Shift 扩选、删除、从中间插入和横向滚动。Ctrl+F 和 Ctrl+H 预选当前标签上次确认的搜索词，保留原始大小写。

## 915. TCP 关闭端口响应

按原版 tcp_input.inc 的无套接字处理，关闭端口收到 SYN 时回复 RST+ACK，收到 ACK 时以其确认号作为 RST 序号。忽略 RST、校验失败及广播报文。待发复位报文放入有界队列，由网络循环与活动连接轮流发送。访问本机空闲端口的应用可通过 TCP_STATUS 得到连接失败。

## 916. KolDbg 主线程单步

在暂停状态按 F7 或输入 `s` 执行一条指令，`s 10` 按调试器的十六进制规则执行 16 条。进程服务 79 由父进程指定受控子进程、线程槽和步数，服务 80 查询状态。单步期间同一进程的其他线程保持暂停。选中线程如果阻塞在系统调用，会等待原有唤醒条件，调试器可以用 `stop` 取消。

内核在用户态返回帧设置 TF，通过 #DB 计步。SYSCALL 入口清除内核的 TF，返回用户态时计一步，时钟抢占不计步。最后一步保存寄存器并暂停。当前界面选择主线程，尚无断点编辑。

## 917. AHCI 睡眠链路唤醒

启动和热插拔探测遇到 Partial 或 Slumber 时，在命令引擎停止且没有未完成请求的端口请求 ICC Active。已有电源切换时保持原请求，等待唤醒最多 20 毫秒，超时仍可走 COMRESET。EFI 寄存器模型覆盖电源状态，实际控制器的时序还需要真机验证。

## 918. Eolite 文件属性

F1 打开属性窗口，支持只读、隐藏和系统属性。多选时用 `[-]` 表示值不一致，未改动的混合属性保留各自原值。选中目录时默认只改目录本身，勾选 Include contents 后递归处理。Esc 中断后保留已完成的改动。

## 919. KolDbg 寄存器修改与步过

原版 `OnReg` 对应的两种写法都已移植。例如，`r rbx=123456789` 后执行 `r bh 42`，RBX 变为 `0000000123454289`。写 32 位别名会清除高 32 位。进程操作 81 只允许启动者修改暂停子进程的用户寄存器。内核按目标进程页表检查 RIP 的执行权限和 RSP 下方的写权限，限制 RFLAGS 的可写位。等待系统调用返回的线程只能读取寄存器。

F8 或 `p [次数]` 对应原版 `OnProceed`，步过直接及间接 CALL、字符串指令和 LOOP。`g 地址` 在执行目标指令之前暂停，`j 地址` 只移动当前数据或反汇编视图。进程操作 82 以 TF 逐条跟踪主线程到目标位置，其他线程保持暂停，长距离跟踪较慢，依赖同进程其他线程的等待可用 `stop` 取消。仍缺常驻断点及硬件数据断点。

## 920. AHCI 跨页传输

参考原版 `blkdev/ahci.inc` 的 PRDT，每条磁盘命令最多使用 16 个 DMA 页，连续物理页合并为一段，支持一次传输 128 个 512 字节扇区。按端口按需分配，内存不足时缩小批次，保留首个静态页。释放额外页前先停 DMA 引擎。

## 921. Eolite 手势与目录刷新

按住中键向左、向右拖动超过 150 像素可后退、前进，向上拖动超过 100 像素进入父目录。空闲 150 个时钟节拍后检查目录项数量，发生增删时刷新并尝试保留当前项。多选和后台文件操作期间跳过自动刷新。条目总数不变的替换或改名仍需手动刷新。

## 922. IPv4 可变首部与 UDP 组播

原版 `network/IPv4.inc` 使用 IHL 定位传输层数据。64 位接收路径按 20 到 60 字节的实际首部长度计算校验和，在内核接收缓冲区移除选项，再交给分片、ICMP、UDP 和 TCP。分片重组按首片的实际首部长度核对 65535 字节上限，尾片先到也会复查。拒绝源路由、越界选项和非首片中不应复制的选项。尚不执行记录路由或时间戳选项。

UDP 向 224.0.0.0/4 发送时，将地址低 23 位映射到以 `01:00:5e` 开头的目的 MAC，TTL 为 1，跳过 ARP。接收时检查目的 MAC 与组地址匹配，按本地端口分发。尚未实现 IGMP 入组和离组，启用组播侦听的交换机可能不转发这些报文。

DEC Tulip 在连续收包测试中曾丢失第二个套接字的通知。将原有 24 KiB 接收区按 1536 字节分成 16 个槽，保留帧尾校验字段所需空间，并在重新协商后保留组播过滤设置。

## 923. HDA 主动插孔检测

移植 `intel_hda/CODEC.INC` 的插孔测量顺序。耳机插孔声明 TRIG_REQ 时先执行 SET_PIN_SENSE，再读取状态。命令超时保留当前输出，下一轮重新测量。普通插孔仍直接读取，固件禁用检测时不切换输出。

## 924. TinyPad 默认编译标签

用 Shift+F9 指定或取消默认编译标签，勾选标记指示当前目标。编辑其他标签时，Ctrl+F9 编译目标，F9 编译并运行。未命名目标先提示另存，取消后返回原编辑标签。关闭目标前面的标签时更新索引，关闭目标后恢复编译当前标签。

## 925. 本地双向通信和 Info3DS 坐标编辑

对照原版 `network/socket.inc` 的 75.10，原生系统调用 10 的子功能 83 创建一对本地流端点，RAX 和 RDX 分别返回一个句柄。每个方向有独立的 128 KiB 缓冲区，按需分配物理页。子功能 84 查询可读字节数，空流返回 -12，读完已关闭对端的数据后返回 0。读写、关闭、转交给直接子进程和可读事件复用管道接口。流写入允许部分完成。

Info3DS 将其中一个端点交给坐标窗口。父进程发送网格并接收坐标修改，子进程通过 EOF 感知主窗口退出。修改 C 源码后可运行 `python3 tools/gen-tinygl.py --info3ds` 单独生成汇编。

## 926. SATA 光驱多页读取

AHCI 的 SATAPI READ(10) 可通过物理区域描述表一次读取最多 60 KiB。内存不足时回退到单页传输。IDE 光驱继续使用原有路径。QEMU 验证了批量读取、回退和换盘，尚未验证实体光驱。

## 927. WebView 滚动条

按住滑块拖动时保留鼠标抓取位置，横向移出滚动条仍可拖动。点击轨道可将滑块中心移到点击处。松开后滚轮继续从当前位置滚动。

## 928. UDP 对端关联与网络事件

原版 `udp_connect` 对应原生系统调用 13 的子功能 198。R9 传 UDP 句柄，0 表示默认端点。R10 和 R8 分别传单播 IPv4 和端口，同时为零可解除关联。关联后，发送时可省略目标（两个寄存器清零），接收时在入队前核对来源地址和端口。发送未完成或接收队列非空时，变更关联返回 -12。

等待事件接口可同时关注 R8 指定的 UDP 端点和 R9 指定的 TCP 端点。可读事件包含已完成握手的待接入连接、数据、流结束或错误。可写事件要求流已连接且发送缓冲有空位，失败也会唤醒等待者。调度器每次按句柄和进程重新核对归属。TCPServ、UDPServ 用事件替代定时轮询。SNTP 对 DNS 和校时服务器分别建立关联，等待回复时保留本次请求的截止时间。NSLookup 同时等待键盘、鼠标和 DNS 回复。两个客户端都预留完整 UDP 数据报的接收空间，避免分片重组后的大包一直停在队首。

## 929. PCI IDE 总线主控 DMA

对照原版 `hd_drv.inc` 扩展了 DMA 分批传输。常用的 64 扇区固定窗口继续保留，大请求按需借用 4 GiB 以下的物理页。LBA28 单条命令最多 256 扇区，LBA48 最多 512 扇区。控制器报告成功并停机后才向调用者复制读回的数据。

## 930. WebView 地址栏局部编辑

参照原版 Box_lib 的 EditBox，在地址栏保留选区锚点和光标。按住 Shift 配合左右方向键、Home 或 End 扩展选区，也可直接拖选。复制、剪切、粘贴、输入、Backspace 和 Delete 均按选区处理。索引按 UTF-8 字节保存，点击和高亮按字符占用的显示列计算。粘贴失败时保留原文和选区。

## 931. PPPoE 示例与会话控制

从运行窗口输入 `pppoe`。程序复用 TCPServ 和 UDPServ 的 80×25 控制台，显示发现、会话确认、协议类型和远端断开。Esc 或关闭窗口会终止会话。原版 [PPPoE 示例](../../kolibrios/programs/network/pppoe/pppoe.asm) 依赖的内核入口在 [stack.inc](../../kolibrios/kernel/trunk/network/stack.inc) 中已注释。64 位版在当前以太网设备上为一个进程提供控制接口，系统调用 13 的 199、200、201 分别启动发现、读通知和关闭，`EVENT_PPPOE` 可等待通知。

内核匹配每次发现的 Host-Uniq、接入端 MAC 与会话号，回送 AC-Cookie 和中继标识，处理 LCP 回显。示例只报告 PAP、CHAP、IPCP 等控制协议的类型。尚未实现认证、IP 地址协商和 IP 数据转发，不能用于实际宽带联网。

## 932. HDA 耳机插拔通知

对照原版 `snd_hda_enable_pin_sense` 和 `azx_update_rirb`，驱动设置并读回耳机插孔事件标签。处理响应环时区分命令回复与插孔通知，按编解码器地址和标签筛选事件，合并重复通知。响应环溢出后重新采样。不支持通知时继续轮询。

## 933. TCP、UDP 的 IP_TTL

原版 `socket.inc` 的 IP_TTL 对应系统调用 13 的子功能 202（UDP，R9 句柄）和 203（TCP，R10 句柄）。句柄 0 表示默认端点。RSI 为 0 时查询，1 至 255 时设置并返回生效值。新建端点默认值为原版的 128，接入的 TCP 连接继承监听器设置。已排队的 UDP 发送完成前不能修改 TTL。组播固定使用 1，普通 UDP 分片沿用首部的 TTL。

## 934. WebView 查找栏

页内查找栏与地址栏共用 UTF-8 选区处理。鼠标可双向拖选，Shift 配合方向键、Home 或 End 可扩展选区。剪切、粘贴和替换查询后重新匹配正文，中文宽字符按完整字符编辑。

顺序运行完整浏览器用例时发现，图片转换服务写入的 Cookie 会使其他端口的请求也跳过缓存。现在根据当前请求是否携带 Cookie 决定是否查找缓存。带 Cookie 的页面、样式表和图片均重新请求。

## 935. HDA 上电时序

音频功能组和支持电源管理的播放、录音节点收到 D0 请求后，驱动轮询实际电源状态，遇到错误或超时就停止配置。保留原版 Conexant 的上电延迟。已测 QEMU 三种 HDA 模型，真机仍待验证。

## 936. TinyPad 与 FASM 调试入口

TinyPad 按 F10 编译默认标签页并启动 KolDbg。FASM 的 DEBUG 按钮和 F7 可调试原生输出，支持带空格的路径。编译失败时保留旧文件并停止启动。尚未支持生成调试符号。

## 937. 进程 futex 对象表

每进程用位图和 8 个页指针管理最多 1,024 个对象，每页容纳 128 个对象。首次使用分配物理页，页内最后一个对象销毁时归还。复用槽位会更换句柄，撤映射时只清理相关地址的对象。

## 938. 管道与本地套接字的生命周期

取消全系统 8 条管道的限制。创建管道时分配一页元数据和一页环形缓冲，第二页申请失败时回收第一页。管道与双向套接字按句柄分桶查找，共用所有者校验和退出清理。关闭写端后仍可读完已有数据，两端都关闭才释放内存。

## 939. 管道等待与本地套接字事件

移植原版 `posix/pipe.inc` 的读写等待队列。每个数据方向分别排队，优先唤醒最早且能完成操作的线程。普通管道剩余空间不足以容纳队首的原子写入时，后面较小的写入仍能进行。线程终止会让出位置，端点关闭、转交和进程退出会解除关联，恢复执行时再检查所有权。

`SYS_WAIT_EVENT` 的 `EVENT_PIPE_WRITE` 在至少能写一个字节或对端已关闭时返回。调用方需检查实际写入结果。双向套接字可同时监听读写，普通管道仅可监听本端方向。

## 940. HDA 模拟输入与外置功放

根据引脚能力保留或选择麦克风偏置，线路输入不加偏置。录音时分别设置 ADC 和引脚输入放大器，停止或配置失败时恢复。打开外置功放保留原有平衡输出和左右声道交换设置。寄存器模型和 QEMU 已验证，真机录音质量仍待检查。

## 941. TinyPad 双输入框替换

Ctrl+H 同时显示查找与替换文本，Tab 或 Shift+Tab 切换输入框，各自保留选择和光标。按 Enter 可预览匹配，再按 Enter 逐个替换，替换为空即删除。连续替换到文末停止，避免再次命中新插入的文字。每个标签分别保存上次的查找与替换内容。

沿用原版 F3 继续查找和 Alt+X 关闭所有标签。没有查询时 F3 仍打开文件，Ctrl+O 始终打开文件，F5 也可继续查找。

## 942. KolDbg 执行断点

沿用[原版命令表](../../kolibrios/programs/develop/koldbg/cmdhist.inc)和 256 个断点槽。暂停时用 `bp <表达式>` 设置执行断点，地址可以来自寄存器或符号。反汇编区用星号标记启用的断点。`bl` 列出断点，`bl 0` 查看单项。`bd 0 1` 禁用两项，`be 1` 启用第二项，`bc 0 1` 清除两项。编号从 0 开始，按十六进制输入。空行回车会重复上一条命令。

`g` 继续到启用的断点或程序退出。`g <地址>` 会加一个临时目标。`s` 和 `p` 也会在命中时提前停止。从断点继续时至少执行一条指令，因此循环再次回到同一地址仍可停下。重新加载会清空断点。

[进程操作 85、86](../user/common/process.inc)分别用于按多地址条件跟踪、验证单个候选地址。内核检查父进程权限及子进程可执行映射，复制目标地址后才放行所选线程。KolDbg 当前跟踪主线程，使用处理器单步陷阱，长距离运行会较慢。内存读写观察点尚未移植。

## 943. KolDbg 命令帮助和日志翻页

运行 `help` 或 `h` 查看分组，`h control`、`h data`、`h breakpoints` 分别列出调试控制、数据查看和执行断点命令。`h g` 等单项帮助给出说明和用法。[生成器](../user/koldbg/generate.py)从原版 `cmdhist.inc` 提取命令表和帮助行，略去尚未支持的命令，并补上 64 位版的 `u` 和 `ps`。

Shift+PgUp 和 Shift+PgDn 翻看最近 320 行日志，可回看完整的 256 项断点列表。单独按 PgUp 或 PgDn 仍然翻看内存或反汇编。输入新命令或收到停止事件时恢复显示最新输出。

## 944. 调试器命令历史

KolDbg 和 MTDBG 复用原版 `cmdhist.inc` 与 `cmd_hist.inc` 的双向链表和临时输入行设计。首次提交命令时分配一页私有内存，页满后按需增加 4 KiB，取消原先的 16 条限制。分配失败时当前命令仍执行，历史记录保持不变。进程退出时由内核回收私有页。

按 ↑ 查看上一条命令，按 ↓ 回到最新位置时恢复未提交的文字和光标。编辑调出的命令不会修改原记录。

## 945. 原版程序入口对照与网络程序安装路径

按 32 位版 `data/Tupfile.lua` 补齐 17 个网络程序安装路径，包括 `/SYS/NETWORK/@ZEROCONF` 和原版 C-- 编写的 DL、WebView。保留 `/PROGRAMS/*.BIN` 入口。19 个网络工具各自的两个入口均来自同一份原生 64 位构建产物。临时 FAT32 卷核对了全部 38 份文件的内容和原生头。

运行 `python3 tools/compare-program-paths.py --unmatched` 可重算下表。脚本从原版打包脚本静态提取显式的 VAR_PROGS 无扩展名目标，未展开条件、通配符和其他来源。按目标路径去重后，先核对同路径，再尝试用文件名去掉开头的 @ 匹配原生程序。不能由此推算整体移植百分比。

| 对照范围 | 数量 |
| --- | ---: |
| 64 位清单中 /PROGRAMS 下不同的程序产物 | 339 |
| 经典桌面快捷方式在清单中有目标 | 36 / 36 |
| 原版抽样目标在 64 位清单有同路径程序 | 72 / 243 |
| 仅有同名候选程序 | 124 / 243 |
| 未自动匹配 | 47 / 243 |

未匹配项含改名、内核集成和功能合并，例如 HDD_INFO 对应 HDDINFO，任务栏已集成到桌面，OpenDialog 由 Files 提供。反过来，即使路径一致也可能只移植了启动器，例如 NetSurf 仍需要原生浏览器包。游戏源码组有 24 个目标未自动匹配，需逐项核对。

---

## 946. 文件管理器组合键与键盘事件

Classic KFM 的中文重命名测试在 CI 中偶发打开移动窗口。原先程序从队列取出 F6 后查询当前的 Shift 状态。如果 Shift 已松开，程序就会执行移动。

新增 `SYS_SYSTEM` 子操作 204（`SYSTEM_READ_KEY_EVENT`），与 134 共用队列。RAX 返回 Unicode 码点，RDX 返回 Set 1 扫描码，R9 低字节保存入队时的修饰键和锁定键，高字节保存物理键盘左右侧状态。屏幕键盘只给本次合成序列叠加修饰键。旧接口和每个 16 字节的队列项保持原样，快照另存。

KFM、KFM2、KFar、Eolite 和 fNav 的主键盘循环改用事件快照。KFar 仍可区分右 Ctrl 的目录快捷键。鼠标点击和功能键栏显示继续使用实时状态。键盘探针在 PS/2 和 USB 下分别检查 Shift+F6、右 Ctrl+F6、单独 F6，KFM 用例另外验证短按 Shift+F6 后的中文文件名编辑和落盘。

---

## 947. 下载地址和文件名的 Unicode 输入

DL、HTTPGet、GIFVIEW、JPEGVIEW 与 WebView 使用子操作 204 读取按键及其修饰键。四个输入框复用 WebView 的 UTF-8 编码逻辑，键入多字节字符时沿用粘贴操作的容量检查。WebView 同时按下左右 Ctrl 或 Alt 再松开一侧时，另一侧仍然生效。

共享 HTTP 客户端在生成请求时对路径和查询里的空格及非 ASCII 字节做百分号编码。原有的转义保持不变，片段留在客户端。配置代理时另外转义内层网址，供代理解码一次。历史记录保留输入的地址，默认文件名从编码后的路径还原。域名部分仍要求 ASCII，HTTPS 沿用显式配置的代理。

DL 自动保存遇到重名时继续尝试 `10_` 及以上编号。按实际前缀长度同时检查路径字节数和 FAT32 长文件名的 255 个 UTF-16 码元上限。并发提交继续使用只创建模式。QEMU 用例验证已有十个同名候选时的落盘结果，以及 HTTPGet 切换键盘布局输入 `я file.txt` 后的请求路径和文件内容。

---

## 948. 原版控制台示例、彩色回滚和串口入口

按原版 `programs/develop/libraries/console_coff/examples` 中的 `test_gets.asm` 和 `testcon2_eng.asm`、`testcon2_rus.asm` 移植两个原生应用。可在“运行”中输入 `conget` 或 `testcon2`，也保留了 `/KOLIBRIOS/DEVELOP/EXAMPLES/` 下的原版路径。程序使用原生控制台通道，独立启动时打开 Terminal。

- CONGET 以 256 字节缓冲区接收 UTF-8 行，支持左右移动、Home、End、插入、Delete 和退格。Esc 清空当前行，空行回车退出。独立启动的 Terminal 通过 `--exec=` 向子进程传递行编辑键。其他启动模式的快捷键保持原样。
- TESTCON2 依系统语言显示英文或俄文，按原版色表输出 256 种前景与背景组合及转义序列示例。Terminal 的本地控制台回滚从 128 行增至 512 行，逐字符记录 RGB 值，支持 ANSI SGR 基本色、256 色和真彩色。串口数据仍使用独立的串口收发逻辑。
- `/SYS/TERMINAL` 直接进入串口设置，桌面的 Shell 快捷方式继续启动命令行。补齐 `/SYS/HDD_INFO` 和 `/SYS/APP_PLUS` 两个已有应用的安装路径。

双核 QEMU 用例 `tests/stage2-desktop/check-console-examples.py` 检查行编辑、跨页回滚的全部 256 种颜色、串口和 Shell 两个入口、索引色与非法颜色参数。另跑了前台控制台嵌套与退出清理。俄文版 TESTCON2 的文案已移植，当前颜色测试覆盖英文版。

按 §945 的脚本复算，清单有 341 份不同程序产物。原版 243 个抽样入口中 77 个同路径、124 个只有同名候选、42 个未匹配。本轮的五个新增同路径项中两个是新移植的应用。

---

## 949. OpenDialog 独立入口与保存框焦点

原版安装路径 `/SYS/File Managers/OPENDIAL` 与 Files 共用一个 64 位程序。可在“运行”中输入 `"/sys/file managers/opendial"`（包含引号）。独立启动时打开 `/sys`，没有调用方接收文件路径，回车在窗口内预览文件。界面沿用 Files，未逐像素复刻原版。

`PROC_LIB.K64` 优先从原版路径启动选择器，找不到时回退到 `/PROGRAMS/FILES.BIN`。继续通过原生管道返回路径。保存时默认选中建议文件名，直接输入可替换，Tab 切到目录列表，再按 Tab 或 F4 可继续编辑。未带扩展选项的旧调用保留先浏览、F4 命名的行为。Files 和选择器使用系统操作 204 读取按键及同一事件的修饰键状态，支持小键盘回车。

QEMU 用例 `check-dialog.py` 覆盖独立入口、筛选、保存草稿跨目录、目录选择及颜色对话框。另用只提供 Files 入口的临时卷验证库回退。`check-files-navigation.py` 覆盖翻页、刷新、跨页标记、排序及菜单快捷键。

按 §945 的方法复算，341 份程序产物中新增了一个安装入口。原版 243 个抽样入口中 78 个同路径、124 个仅同名、41 个未匹配。该统计不衡量功能完整度。

---

## 950. Hot Angles 原版启动入口和配置导入

`/SYS/@HA` 读取原版 `programs/other/ha` 使用的 `/SYS/SETTINGS/HA.CFG`。默认启动项传入 `boot`，只在缺少 `/SETTINGS/HA64.CFG` 时导入。没有源文件时保留桌面默认值。手动在“运行”输入 `ha` 可用文本配置覆盖现有设置。原生配置窗口也可从 `/SYS/HACONFIG` 启动。桌面继续负责监听输入，导入程序完成后退出。

例如，以下内容将左上角设为打开设置窗口，右上角设为用 TinyPad 打开文档。四行依次对应左上、左下、右上、右下，只有第一个竖线分隔路径和参数。

```text
1
/sys/HACONFIG
-
/sys/TINYPAD|/notes.txt
-
Space
57
10
s
```

首行 0 或 n 关闭，1 或 y 启用经典模式，2 为按键模式，3 为手势模式。激活键取第七行十进制扫描码，半径取第八行的 1 至 255。第六行键名和可选第九行字号不改变原生界面。路径须指向已安装的原生程序。导入器不转换旧代码页，也不回写原版文本。

修改 C 源码后运行 `python3 -B tools/gen-haconfig.py`。宿主机使用 ASan 和 UBSan 检查格式和长度边界。QEMU 用例验证首次导入、三种激活模式，以及重启后以原生长路径配置为准。按 §945 统计有 342 份原生程序产物，243 个抽样入口中 80 个同路径、123 个仅同名、40 个未匹配。

---

## 951. Docky 原版配置、快捷方式与分隔线

原版 `data/common/settings/docky.ini` 随系统安装至 `/SYS/SETTINGS/DOCKY.INI`。启动项 `/SYS/@DOCKY "boot" 0` 仅在缺少 `/SETTINGS/DOCKY64.CFG` 时导入。设置面板继续保存原生记录。要用 INI 文件替换已保存的配置，在“运行”输入 `docky`。两种导入方式都不会回写 INI。渲染和输入继续由桌面处理。

- 读取 `[@]` 下的 `location`、`fsize` 和 `ashow`，按其余节的顺序导入名称、路径、参数、图标和分隔线。相对路径从 `/SYS/` 起算。原版默认关闭停靠条，保留九个快捷方式。补齐了 Unz、Pixie、MidAmp、CPUid、Volume 和 SysPanel 的安装路径。
- `$=1` 在对应快捷方式后绘制两像素分隔线。Panels 中选中快捷方式后按 F4 或点击 Separator after 切换，F2 应用。在 KDK1 和 KDK2 的每条记录中用偏移 4 的保留字段存储标记。
- 文本文件上限 64 KiB，最多 16 个快捷方式。名称最多 31 字节，路径和参数各最多 4095 字节。超限或缺失路径时放弃整个导入。修改 C 代码后运行 `python3 -B tools/gen-barscfg.py`。

宿主机以 ASan 和 UBSan 检查解析器。QEMU 检查首次启动导入、四边定位、横竖分隔线、自动隐藏、长路径保存、重启后打开 MGB 和文档。与热角共用 `user/common/import-settings.inc`，已一并检查热角的导入与重启。按 §945 复算有 343 份程序产物，原版 243 个抽样入口中 87 个同路径、117 个仅同名、39 个未匹配。

---

## 952. 任务栏重载与长程序路径

从“运行”输入 `taskbar`，或在 Panels 的 Taskbar 页按 F5，可从 INI 重新加载当前任务栏。原版入口 `/SYS/@TASKBAR` 调用系统操作 96 的子操作 2。任务栏绘制、窗口切换和托盘仍由桌面管理。重载会替换面板中未保存的任务栏选项，并重新计算窗口工作区与停靠条布局。键盘布局保持不变。

优先读取 `/SYS/SETTINGS/TASKBAR.INI`，读取失败时使用系统随附的 `/SETTINGS/TASKBAR.INI`。文件上限 64 KiB，七个应用的绝对路径分别可用 4095 字节。空文件、文件过大或两处均读取失败时保留当前设置。成功读取后从默认值解析，删除的覆盖项不再沿用旧值。

启动时仍在 INI 之后恢复 `/SETTINGS/TASKBAR64.CFG`。手动重载只改变当前会话，按 F2 才写回面板管理的字段。颜色、程序路径等仍来自 INI。补齐 `/SYS/RUN`（RunOD）、`/SYS/END`、`/SYS/EASYSHOT` 和 `/SYS/SCRSHOOT` 的安装路径。

按 §945 统计有 344 份程序产物。原版 243 个抽样入口中 92 个同路径、113 个仅同名、38 个未匹配。系统类 35 项中 17 项同路径、18 项仅同名，仍需核对具体功能。

---

## 953. Launcher 启动列表与共享资源

桌面启动时优先检查原版 `/SYS/SETTINGS/AUTORUN.DAT`。仅文件不存在时回退到 `/SETTINGS/AUTORUN.DAT`，空文件可停用自动启动。优先启动 `/SYS/LAUNCHER`，仍能从旧卷的 `/PROGRAMS/LAUNCHER.BIN` 启动。系统面板的 Autorun 编辑入口和 WebView 本地指南的启动配置链接也遵循相同的文件查找顺序。

Launcher 用进程操作 51 按文件大小读取配置，处理完毕释放内存。程序路径和参数各可用 4095 字节，长参数仍要求目标应用声明支持。BOARD 接收启动结果、路径和列表处理状态。为避免在共享日志中暴露参数，未照搬原版的参数输出。单次诊断最多写 1024 字节，不影响实际启动路径。

`/SYS/@RESHARE` 首次启动时在后台发布共享图标和复选框，再次启动时显示查看器。原有菜单入口保持按需启动服务并打开查看器。默认启动列表未增加常驻进程。另补齐 SETUP、SEARCHAP、DEVELOP/BOARD、DEVELOP/DBGBOARD 的原版路径。

QEMU 分别从两种目录布局启动，检查超过 64 KiB 的列表、UTF-8 长路径、4095 字节参数、等待退出、延时、读取 BOARD 记录、共享图标像素以及 CEdit 的文件标签。WebView 本地指南链接仅验证汇编。按 §945 统计有 344 份程序产物，原版 243 个抽样入口中 98 个同路径、107 个仅同名、38 个未匹配。

---

## 954. @ICON 与桌面快捷方式长路径

桌面和右键菜单优先从原版 `/SYS/SETTINGS/ICON.INI` 读取配置，找不到时使用 `/SETTINGS/ICON.INI`。文本配置上限 640 KiB。启动时保留已保存的原生布局。原版入口 `/SYS/@ICON` 由桌面负责常驻的绘制和事件处理，启动程序只在没有保存文件时请求导入。要从 INI 临时重载，在“运行”中输入 `/sys/@icon ini`。重载成功后通知已打开的图标管理器，不自动写回磁盘。`/SYS/ICON` 仍打开图标编辑器。

快捷方式的路径和参数各最多 4095 字节。UTF-8 路径按组件校验 FAT32 的长度限制。图标管理器与内核使用 KIC2 布局，保留 8 字节头，每项 8224 字节。若所有活动项都能用短字段表示，仍将 `/SETTINGS/ICONS64.CFG` 保存为 KIC1。当前保留 64 个图标和 11 字节可打印 ASCII 标签的限制。

系统操作 152 的子操作 8、9、10 分别为宽记录快照、带版本校验的保存和重置，11 从 INI 重新导入。原有子操作不变。短记录读者遇到长字段时收到 `-10`，目标缓冲区保持不变。旧版本号保存或重置返回 `-12`。

QEMU 用例已覆盖短布局的编辑、移除和重启，长路径拖动、重新启动后双击传递 4095 字节参数、手动重载、读写兼容与冲突处理。共享转换逻辑的 Docky 和热角测试也已通过。按 §945 统计有 345 份程序产物，原版 243 个抽样入口中 99 个同路径、106 个仅同名、38 个未匹配。

---

## 955. @OPEN、目录关联和选择程序

增加原版入口 `/SYS/@OPEN`，与 `/PROGRAMS/OPEN.BIN` 共用原生程序。目录使用 `[Assoc]` 中的 `/` 键，支持绝对路径及 `$section` 引用。发行配置与原版一样使用 Eolite。未配置或启动失败时回退到 Files。

优先读取 `/SYS/SETTINGS/ASSOC.INI`，仅在文件不存在时使用 `/SETTINGS/ASSOC.INI`。默认镜像只安装后一份，避免两份配置相互遮蔽。Files 保存默认程序时重新读取并修改当前配置，Eolite 的设置页也遵循相同路径顺序。

在 Files 中按 F8，或用 `open ~文件路径` 打开程序选择界面。F3 和 Browse 调用 OPENDIAL，选中程序后直接打开文档。F4 仍可输入绝对路径。空格切换是否记住选择。程序路径最多 4095 字节，INI 文件上限仍为 8192 字节，候选列表最多 12 项，关联链最多解析 8 层。原版按配置段枚举程序和显示图标的界面仍待补齐。

QEMU 定向测试覆盖配置优先级、别名、失效程序回退、循环引用、强制选择、取消后重新浏览、UTF-8 长路径保存和再次打开、目录处理程序与原生程序启动。按 §945 统计有 345 份程序产物，原版 243 个抽样入口中 100 个同路径、105 个仅同名、38 个未匹配。该统计只核对安装路径。

---

## 956. “打开方式”中的程序列表与原版图标

Files 保留 §955 中最多 12 项的快捷候选，其后按名称列出 `ASSOC.INI` 中最多 256 个程序配置段。列表跳过 `[Assoc]`、没有有效 `exec` 的段、缺失的文件及目录。段名最多 126 字节，排序和去重忽略 ASCII 大小写。选择配置段并勾选记住时，写回 `$段名`，后续仍可通过该段调整启动路径和 `next` 回退链。

列表每屏 12 行，支持方向键、Home、End、PgUp、PgDn、滚轮和点击滚动条。编译时从桌面使用的原版 32×32 图标条采样出 16×16 图标。配置缺少 `icon` 或编号超出 0 至 130 时使用第 0 项。

原版发行配置有 18 个程序段，当前镜像已为其中 17 个配置原生入口并核对图标编号，尚缺 DosBox。该数字只覆盖文件关联配置，不能用于衡量应用功能完成度。

QEMU 定向测试覆盖无效程序与重复段过滤、排序、图标逐像素对照、翻页、点击滚动条及滚动后选取、保存并重读 `$Tool11`。同时复验了 @OPEN 的目录关联、强制选择、直接执行与 Beep 音频。滚轮尚未单独注入验证。

---

## 957. 从文件管理器打开 CHIP-8、MIDI 和 BASIC 文件

桌面镜像的 `/PROGRAMS/CHIP8.BIN` 和 `/KOLIBRIOS/EMUL/CHIP8/CHIP8` 共用带 `K64APP01` 头的原生版本。内核在历史路径识别原生头后执行标准头校验，保留 APP-v1 测试盘的无头入口。两个构建共用解释器和键盘映射。无参数时保持 IBM 画面和 Enter 进入第二个 ROM 的操作。带参数时将 2 至 3584 字节的 ROM 直接装入 0x200，过长文件拒绝加载。声音计时器仍未输出音频。

新增 `.ch8`、`.bas`、`.mid`、`.midi`、`.kar` 的配置及内置回退。MidAmp 文件选择和目录扫描也接受 `.midi`。TinyBasic 在收到完整文件路径时保留空格，仍支持命令行选项。原版安装路径下的 TinyBasic 使用 §293 的交互式 IL 解释器。32 位发行版另带的 tinybasic-1.0.4 是不同实现，其非交互编译功能和随附示例还没有移植。

QEMU 定向验证了长 UTF-8 路径的 3584 字节 ROM、两个启动入口的 IBM 画面与参考模型的 2048 个显示单元、Esc 返回、带空格路径的 BASIC 运算和 MIDI 文件解析及播放控制。§956 的滚轮上下选择也已验证。单独重新汇编的 APP-v1 诊断程序与本次修改前逐字节一致。按 §945 统计，243 个抽样入口中 102 个同路径、103 个仅同名、38 个未匹配。

---

## 958. CHIP-8 的 60 Hz 计时器与 PC 扬声器

桌面版根据系统操作 164 返回的 100 Hz 时钟推进延时和声音计时器，保留不足一个 60 Hz 周期的余数。调度暂停后按实际经过的时钟数补扣，最低为零。每轮仍执行原有的指令预算。APP-v1 诊断版本保留按轮计时的方式，重新汇编后与本次修改前逐字节一致。

原版 32 位模拟器在声音计时器到期时输出调试消息。64 位桌面版增加了可听提示音，FX18 写入非零值时按剩余时长请求 440 Hz 方波，写零时停止。最长 4.25 秒，拆成最多两条 PIT 记录。系统操作 60 的可选参数 `R10 = SPEAKER_SEQUENCE_BOUND`（0x53455132）禁止抢占其他进程的声音，并在所属进程退出时终止播放。普通音符和其他序列仍沿用原有生命周期。

QEMU 的 `check-open-beep.py` 使用测试 ROM 覆盖自然到期、写零、长音期间点击关闭，再启动 Beep。测试检查画面标记、WAV 内的提示音频率、累计播放长度范围和随后 Beep 的音高。QEMU 录音会省略静音段，未单独测量每个间隔。`check-cobj-startmus.py` 也验证了原有 Startmus 旋律。真机出声取决于是否有可用的 PC 扬声器。

---

## 959. Tiny BASIC 1.0.4 原生可执行文件

更正 §957 的判断。仓库中已有两个独立的 BASIC 方言。§293 的交互式 IL 解释器通过 `tinybasic` 启动，仍接受 `-i`、`-o`、`-b`。原版发行路径 `/KOLIBRIOS/DEVELOP/TinyBasic/TinyBasic` 和 `.bas` 文件关联现已改用 `tinybas`，对应 §754 记录的 1.0.4 批处理实现。它使用原版 12 个 C 源文件，支持带空格的文件路径。原版目录含六个随附示例与适配 64 位命令的手册。

在“运行”中输入 `tinybas /demo.bas` 解释执行。使用 `tinybas -Oexe /demo.bas` 生成 `/demo`，随后可直接运行 `/demo`。无扩展名时追加 `.out`。自动推导的目标已存在时拒绝覆盖。源文件上限 64 KiB，生成的映像上限 1 MiB。保留 `-Olst` 和 `-Oc`。与原版调用 KTCC 的流程有一处区别，若需要 C 源文件，须另用 `-Oc`。

`user/tinybas/native.h` 把原版解析树翻译为 x86-64 指令。输出采用 `K64APP01` 头和 `executable.inc` 中的独立运行时，按行号表处理计算得到的跳转目标，维护单独的 GOSUB 栈。程序从桌面启动时通过 Terminal 连接控制台。修改 C 后用 `python3 -B user/tinybas/generate.py` 从并列的 32 位源码目录再生 `core.inc`，常规构建直接使用已提交的汇编文件。

QEMU 在第一张 FAT32 盘上编译，再将四个产物复制到只配有 Run 和 Terminal 的新盘启动。验证输入、表达式、嵌套条件、计算跳转、子程序返回、除零报错及 `lander.bas` 的第一轮输入和状态更新。其余五个示例仅核对了源码。另测了交互式 IL、文件关联、清单和 C 翻译。

---

## 960. Tiny BASIC 独立程序的输入和报错

原版解释器在同一条 `INPUT X,Y` 内保留前一个数之后的分隔符。因此 `1-2` 读作 1 和 -2。独立运行时现在保留这个字符，进入下一条 INPUT 时清除它。编译器在每行入口把行标签写入 R15D，计算跳转和子程序返回也经过该入口。错误消息带上非零行标签，按原版 `inc/errors.h` 返回无效行号（1）、无对应 GOSUB 的 RETURN（13）、除零（14）、溢出（15）和调用层数超限（17）。退出码与 64 位解释器一致。原版解释器打印运行时错误后仍以 0 退出。

短选项支持 `-g 2 -n m -o e -O exe`，保留连写语法。单独使用 `--output` 与 `-O` 时默认输出格式化清单。测试核对生成物中调用深度和行号模式字段。

QEMU 用例在独立盘上运行全部六个原版示例。检查 Lander 推力更新、Hammurabi 买地后的粮食余额、Hurkle 方位、Mugwump 距离、Tic Tac Toe 电脑落子和 Wumpus 射箭提示。覆盖每个示例的首轮交互，后续分支和结局尚未逐一核对。

---

## 961. 用户态保护测试 TEST

按 `programs/testing/protection/test.asm` 移植原版七项测试，安装到 `/SYS/TEST` 和 `/PROGRAMS/TEST.BIN`。先打开 BOARD，再运行 `test` 并单击蓝色方块。每次选择后进程退出，BOARD 按操作名显示 CPU 实际递送的异常向量。窗口保留原版英文布局，首行说明改为 64 位用户态，栈测试改用 RSP 和 RAX。

64 位版通过线程异常处理接口记录结果。进程没有 I/O 授权。CLI、STI 和两项端口操作预期触发一般保护异常（13）。写入或跳转到 0x10000 以及把 RSP 清零后压栈预期触发缺页异常（14）。最后一种情况依靠单独的 4 KiB 备用栈接收异常帧。该用例覆盖用户态异常递送和应用退出，未覆盖未注册异常回调时内核强制回收进程的路径。

按 §945 统计，346 份应用产物，原版抽样 243 个入口中 103 个路径一致、103 个仅同名、37 个未匹配。

---

## 962. TextEdit 与原版 SYN 语法表

`t_edit /a.asm` 使用原版 `/KOLIBRIOS/UTILS/TEDIT` 下的七套语法文件和 T_EDIT.INI 的 Options 扩展名映射。与 CEdit 共用文档、标签页、剪贴板、撤销和存盘逻辑。工具栏图标来自原版 te_icon.png。按 F1 输入 ASCII 关键字前缀，用上下键选词并回车插入。末尾两个按钮用于轮换语法和切换纯文本。当前保留共用的窗口尺寸、菜单和标签页，尚缺原版侧栏、关键字说明显示、部分编码工具和 Window 配置。

`python3 -B user/t_edit/generate.py` 用并列的原版源码、Pillow、Clang 和 fasm2 重建数据与高亮代码。常规构建直接使用生成文件。语法表按首字节索引，每条记录 48 字节，载入上限 64 KiB。QEMU 已验证关键字、原版配色、扩展名重映射和编辑保存。原版抽样 243 项中 104 项路径一致、103 项仅同名、36 项未匹配。

---

## 963. C-- 源码复用与 WebView 配色

新增[宿主机 C-- 子集工具](CMM64.md)。通过 Clang、native_fasm 和项目 fasm2 输出原生 K64APP01，显式区分 32 位数据和 64 位地址。原版定时器、模板、Base64 库已在 QEMU 中验证。原版 WebView 的 colors.h 进入 64 位浏览器构建，替换手工维护的命名色表和三位、六位十六进制解析。新旧实现对 20,080 个输入的结果一致，QEMU 背景渲染检查通过。尚未支持整套 C-- 应用和原版内联汇编。

---

## 964. C-- 对象、容器和窗口回调

`tools/cmm64.py` 对含对象方法的程序使用无标准库的 C++17 中间代码，支持简单方法声明补全、窗口回调、函数体前局部声明和部分 EAX 隐式返回。原版 `examples/array.c` 和 `examples/collections.c` 已加入常规构建。容器改用原生进程堆。两个示例以及 RGB、history 两份头文件都已对照原版输入，清理行尾空白后内容一致。

QEMU 的六程序用例通过，覆盖万项数组和字典、集合操作日志、RGB 方法及后退后新增分支等。三个发行示例的直接编译结果与系统构建入口组装的文件逐字节一致。历史模块已能单独编译，WebView 和 Eolite 主程序仍使用原有历史实现。容器内部布局和旧版偏移不同，尚不能整包编译这两个应用。详见 [CMM64.md](CMM64.md)。

---

## 965. C-- 目录、窗口绘图和复选框

原版 `examples/window.c` 和 `lib/gui/checkbox.h` 清理行尾空白后与参考源码一致。窗口示例加入常规构建，可在“运行”输入 `window`。转换器在加载复选框头文件时适配指针、共享图像和主题色，保留原有点击和重绘逻辑。

`io.dir` 读取内核返回的 304 字节 CP866 记录，提供目录过滤、计数和按序取名。绘图支持 6×9、8×16 字形及整数缩放。按钮按客户区坐标处理点击，同一编号可对应方框和标签两个区域。复选框通过 `@RESHARE` 使用的 64 位整数键读取 13×13 BGR 图像，资源缺失时使用原版纯色填充。

专项测试使用临时 FAT32 镜像和八个 C-- 程序，检查目录长文件名、不同字号、按钮状态及共享图像。四个示例的独立编译结果与常规汇编入口一致。完整 C-- 应用仍受库装载、复杂结构体及文件和网络接口限制。详见 [CMM64.md](CMM64.md)。

---

## 966. C-- 文件操作与 WebView 缓存索引

按原版 `lib/fs.h` 接入文件属性、创建和截断、偏移读写、删除、目录查询和整文件读取。转换器保留同一声明内地址与长度各自的位宽。整文件读取分配失败时返回空结果，调用方用 `free` 回收缓冲区。

原版 `browser/cache.h` 的索引片段已能独立编译。九程序 QEMU 专项通过，覆盖文件覆盖写、短读、重复 URL、空文件清理和超过 256 KiB 的图片淘汰。宿主从 FAT32 读回剩余文件，四个常规示例两种构建结果逐字节一致。尚未把该索引接入浏览器主程序，也未实现 KPACK 自动解压。见 [CMM64.md](CMM64.md)。

---

## 967. C-- 动态装载 LibINI 和原版应用配置

转换器识别原版 LibINI 的 `load_dll` 调用，使用内核原生库装载器按名称绑定函数。C-- 的键枚举回调需要按值、键、节名、文件名接收字符串，由模板适配 64 位库的参数顺序。

十一程序 QEMU 专项通过。两份原版配置代码分别编入测试程序，WebView 写入的代理地址由 DL 读回。宿主读盘确认其他配置节和 CRLF 保留。原版缓存索引的两个加载回调也通过测试，URL 中的等号保留。桌面主程序尚未切换，其他动态库仍需分别适配。详见 [CMM64.md](CMM64.md)。

---

## 968. 原生 HTTP 动态库和 C-- 下载接口

新增 `/LIB/HTTP.K64`，复用 HTTPGet 的 DNS、TCP 和增量响应解析。C-- 的 `_http` 支持 GET、表单 POST、按名称取响应头、取消及释放。动态库将重定向和错误响应交还调用者。HTTPGet、DL、WebView 的独立汇编入口与修改前三份二进制逐字节一致。

专项测试在 QEMU 中通过虚拟网卡请求本机服务，核对二进制分块下载、短读、重定向、404、异常头和取消后再发 POST。桌面主程序尚未切换，当前每进程只支持一个传输，未实现原生 TLS。见 [CMM64.md](CMM64.md)。

---

## 969. BoxLib 编辑框、进度条和 DL 按键处理

新增 `/LIB/BOXLIB.K64`。原版 DL 控件声明保留初始化顺序，文本和鼠标状态指针扩至 64 位。键盘读取保留事件入队时的修饰键状态。指针按下后等待循环按时钟节拍检查拖动和松开，平时仍阻塞等待。

十三程序 QEMU 专项通过。原版 `ProcessKeyPress` 与控件声明在测试入口运行，验证按键选区替换、鼠标拖选、覆盖模式、进度条、禁用输入及回车和 Esc 分派。四个常规 C-- 示例从源码直接编译与常规汇编入口结果一致。BoxLib 尚缺其他控件、剪贴板及多字节编辑，完整 DL 和 WebView 尚未切换。详见 [CMM64.md](CMM64.md)。

---

## 970. C-- 剪贴板、BoxLib 选区和 WebView 表单粘贴

实现原版剪贴板槽位读写、复制和删除。读取元数据和内容使用同一版本，剪切仅在写入成功后删除选区。BoxLib 在修改文本前检查容量与字符限制。键盘输入和粘贴都转换为 CP866。

原版 `browser/engine/form.h` 的字段查找与插入函数和 `browser/WebView.c` 的 `EventFormPaste` 在独立测试应用中运行。QEMU 从 DL 控件复制和剪切后，另一个进程读取两条历史记录，验证非文本过滤、空白处理和 UTF-8 转码。宿主读取编辑结果，确认粘贴及俄文键盘输入的 `я` 都写成 0xEF。完整 WebView 主程序尚未切换，输入框仍限单字节字符。见 [CMM64.md](CMM64.md)。

---

## 971. C-- 版下载管理器 DLCMM

转换器支持同目录的 C-- 源文件包含和命令行入口。新增 `dlcmm` 复用上游 DL 的控件声明、按键处理和配置模块，主循环接入原生 BoxLib、LibINI 和 HTTP。HTTP.K64 导出 `response_target`，与已有程序共用重定向解析和文件名检查。下载按块暂存，完整接收后提交。

QEMU 专项覆盖命令行与界面下载、重定向、服务器指定文件名、重名保存、取消、短读及 HTTP 错误。现有 `dl` 仍为默认入口。原版 DL 和 WebView 仍需适配才能整包构建。用法与限制见 [CMM64.md](CMM64.md)。

---

## 972. WebView 使用 C-- 解码 HTML 实体

正文、标题、表格测宽和属性共用由 `special.cmm` 生成的实体解析器。原版命名实体已从之前支持的 9 个扩展到 38 个。解析范围由调用方指定，截断输入保留原文。页面字体补齐箭头、减号、星号和空格。不同宽度的 Unicode 空格目前都占一个固定宽度的字符格。

宿主专项分别编译测试 C-- 源文件和实际汇编，核对输入边界、全部名称、十六进制与十进制数值、非法输入、表格宽度及表单 UTF-8 编码。WebView 使用项目 fasm2 组装通过。

---

## 973. WebView 表单属性和 C-- 关键词查找

将原版 `engine/style.h` 的两个关键词函数接入 CSS 颜色和表单解析。控件类型、提交方法与按钮覆盖的提交方法均在解码字符引用后识别。此前 `type="pass&#119;ord"` 会成为普通文本框，现在按密码框处理，GET 与代理回退均拒绝提交具名密码。直接 HTTP POST 仍为明文。按钮保留重置功能，未知的非空按钮类型按原版作为普通按钮处理。

宿主编译原版关键词函数及适配层，检查各类控件、大小写和完整匹配。原生汇编专项覆盖编码后的密码、复选框、单选按钮、文件字段、提交按钮及方法覆盖。WebView 已使用项目 fasm2 组装通过。

---

## 974. Quark 文本查看器、C-- 字符集转换和滚轮

原版 Quark 的编辑入口在发布源码中已注释。64 位移植沿用只读查看器行为、原版配色和设置函数，在运行框中输入 `quark` 启动。支持折行、选区复制、查找、缩放、编码切换、滚动和转交其他程序。保留 `/KOLIBRIOS/UTILS/QUARK` 路径。详细用法与限制见 [CMM64.md](CMM64.md)。

C-- 增加 `mouse.vert` 和 `ChangeCharset` 的 CP866 输出实现。原始文件与显示副本分开管理，重复切换编码不会累积转换损失。清单已有 353 个独立应用载荷，C-- 组 26 个安装目标中 13 个路径匹配、10 个同名候选、3 个未匹配。此统计只反映打包情况。

---

## 975. C-- 文件选择器与 Quark 打开文件

原版 `simple_open_dialog.h` 的初始化代码现可直接调用原生 PROC_LIB。C-- 绑定负责转换过滤器长度、处理重绘、校验调用方缓冲区，并将文件、目录和文件名一起返回。Quark 的 Open 按钮和 Ctrl+O 使用系统文件选择器，Ctrl+L 保留手工路径输入。

C-- 专项在 QEMU 中验证选择文件、取消后保留搜索结果、扩展名筛选、带空格的长文件名、另存为和选择目录。旧版 IPC 与窗口坐标控制仍由原生实现替代。见 [CMM64.md](CMM64.md)。

---

## 976. DocPack 向 CEdit 和 Quark 传递文档

对照原版 `programs/system/docpack/docpack.asm`，本地文档改为由 DocPack 读取后通过 IPC 传递，默认交给 CEdit。`docpack -q` 使用 Quark，`docpack -q s` 直接打开系统调用手册。网络链接仍交给 WebView。

原生队列上限 65536 字节，扣除队列头和消息头后每块最多 65512 字节。启动参数携带总字节数、发送线程的生命周期标识和显示名称。接收端检查发送者、长度与剩余容量，每块最多等待两秒。启动参数仅为 `*容量` 时按原版单条消息读取。未完整接收的文档不会交给排版或编辑器。CEdit 的显示名称与保存路径分离，按 Ctrl+S 需要另存为。

QEMU 的 `cedit` 专项验证完整手册在两个程序中打开、返回菜单后再次打开 INI 文档、跨标签编辑、剪贴板及 FAT32 文件内容。复测修复了发送方在接收队列建立前提前耗尽重试的问题。

---

## 977. C-- 消息队列与进程号

原版 C-- 应用从队列偏移 12 读取第一条消息的长度，从偏移 16 读取正文。新增系统调用 10/87，允许接收线程选择两个 32 位字段保存发送进程号和长度。10/43 仍登记使用 64 位线程号和长度的队列。两种格式共用 10/44 发送路径，指针均为 64 位。注册失败保留原队列与格式。

`tools/cmm64.py` 识别 `../lib/ipc.h`，运行库提供 `IpcSetArea`、`SendIpcMessage` 和 IPC 事件，发送时按进程号定位主线程。C-- 堆回收包含接收区的块前先注销队列。

QEMU 通过 `check-cmm64.py` 和 `check-ipc.py`。新增用例覆盖两进程顺序投递、跨页字段、65520 字节载荷、错误返回、事件持续有效、注销与格式切换。未运行全量回归。

---

## 978. DL 和 WebView 共用 C-- 字符串函数

`tools/cmm64/cmm_strings.h` 提供九个字符串函数，按原版约定区分字节地址和从 1 开始的位置。DL 用 `strncmp` 和 `strchr` 解析参数与保存路径。WebView 生成 CSS 代码时复用同一份大小写转换和比较函数。转换器支持在条件中对简单变量赋值后取反。

宿主测试复用原版 WebView 的 `HandleUrlFiles`，用测试函数记录目标地址。浏览器实际打开快捷方式时继续使用带长度检查和跳转次数限制的 INI 解析路径。QEMU 通过 `check-cmm64.py` 和 `check-webview-background.py`，覆盖原版 `IsAddress`、DL 命令行和下载、背景绘制及滚动。最后补充条件赋值转换和字符替换后，复编的 19 个程序与受测程序逐字节一致。

---

## 979. C-- 数组写入、DL 进度与 Quark 文件属性

转换器保留 `#数组` 和 `#数组+偏移` 的目标容量，支持 `strcpy`、`strcat`、`chrcat`、`strncpy`、`strncat`。复制和追加前检查可用空间，允许源与目标重叠。目标须为已知容量的数组。

`dlcmm` 用这些函数拼接下载路径，复用原版状态文字和 MB 显示规则。下载速度根据至少两秒内接收的字节差计算，重定向后重新采样。默认 `dl` 入口仍使用汇编版本。Quark 的 Info 按钮和 Ctrl+I 通过 `-p 路径` 调起 Eolite 属性窗口，查看无路径文档时保留行号和字节数切换。

QEMU 通过 `check-cmm64.py`，包括属性页文件名、关闭返回、下载中的屏幕文字、取消、速度采样和数组边界。DL 和 Quark 常规汇编入口生成的程序与本轮受测程序逐字节相同。宿主用 AddressSanitizer 和 UndefinedBehaviorSanitizer 另测复制偏移和追加长度组合。未运行全量回归。

---

## 980. C-- 弹出菜单和 Quark 右键操作

转换器接受原版多行字符串及 `../lib/gui/menu.h`。运行库提供 `open_lmenu` 和 `get_menu_click`，支持四角定位、预选、分隔线、快捷键提示、键盘和滚轮导航。菜单使用客户区内的覆盖绘制，未移植独立的菜单进程或失焦关闭逻辑。

Quark 复用原版右键菜单和主题文字，Ctrl+Tab 选择编码，Ctrl+E 的 Other 通过 `/SYS/@OPEN` 选择应用。重新打开菜单保留现有 T_Edit 入口，并恢复 Tinypad。正文右键可以复制、定位文件和复制路径。

QEMU 通过 `check-cmm64.py`，其中验证编码与主题保存、取消选择、系统打开方式、右键复制后粘贴查找。宿主菜单测试还通过 AddressSanitizer 和 UndefinedBehaviorSanitizer 检查。重新汇编的 Quark 与受测程序逐字节一致。未更新发布镜像或运行全量回归。

---

## 981. 窗口失焦、指针移动和 C-- 鼠标事件

`SYS_WAIT_EVENT` 新增可选的 `EVENT_FOCUS_LOST` 和 `EVENT_POINTER_MOVE`。窗口丢失键盘焦点或系统菜单接管输入时记录失焦，快速切回仍能收到。前台窗口可以等待指针位置变化。事件按窗口合并，只在等待返回对应位时确认，保留点击和键盘释放队列。

C-- 的 `mouse.get()` 提供按下、松开、拖动、单击、双击和横向滚轮状态。Quark 沿用原版右键松开判断。弹出菜单支持悬停高亮和失焦取消。独立 MENU 启动器也改为等待失焦事件，仍定时检查透明区域外的点击。

QEMU 通过 `check-cmm64.py` 和 `check-menu-launch.py`。测试检查悬停、系统开始菜单抢占、恢复焦点后重新选择，以及重新启动 MENU 后逐级启动 KFAR。宿主鼠标和菜单测试通过 AddressSanitizer 和 UndefinedBehaviorSanitizer 检查。未运行全量回归或重建发布镜像。

---

## 982. C-- 独立弹出菜单进程

保留原版 `open_lmenu` 和 `get_menu_click` 调用方式。运行库按窗口显示尺寸换算坐标，启动 `/SYS/DEVELOP/MENU`。子进程用窗口形状遮去标题栏和多余边距。父进程按 PID 等待菜单退出并读取选项编号。缺少菜单程序或文本超过启动参数容量时，仍可在客户区内显示菜单。

`check-cmm64.py` 宿主和 QEMU 测试通过。在 Quark 右边缘打开菜单，检查跨出窗口的文字，再选择复制并粘贴搜索。常规 fasm2 入口生成的 Quark 和菜单程序与测试二进制逐字节一致。未运行全量回归或重建发布镜像。

---

## 983. C-- 交换语句、随机位置和 WebView 属性解析

C-- 前端支持 `><`、嵌套 DS/ES 访问和按方法名标注地址返回值。Quark 用交换语句整理选区。DLCMM 使用 `random.h` 的 `random` 错开下载窗口，重绘时保留位置。补充空白查找、裁剪和计数函数，普通程序也能使用堆分配和释放。

从原版 `browser/engine/tag.h` 复用属性解析方法，用 64 位地址改写外层标签扫描。独立测试覆盖含多个等号的链接、布尔属性、引号中的大于号、自闭合和未闭合输入。浏览器主流程尚未切换到该模块。

`check-cmm64.py` 的宿主和 QEMU 专项回归通过。测试根据地址栏定位 DLCMM，核对下载、取消和文件内容。Quark 和 DLCMM 的常规构建产物与测试程序逐字节一致。未跑全系统回归或重建发布镜像。

---

## 984. 桌面 WebView 接入 C-- 标签扫描

桌面 WebView 和 C-- 的 `_tag::parse` 共用 `tag-scan.cmm` 解析标签名称、注释和标签边界。布局与 CSS 通过 `wv_attr_span` 读取原文中的属性区间，保留大小写、引号内空白和未加引号的链接参数。属性名按 ASCII 忽略大小写，重复时取第一项。原版 `get_next_param` 仍供需要复制属性集合的程序使用。

`check-http-proxy.py` 和 `check-cmm64.py` 的宿主转换检查通过。QEMU 运行独立 TAG 用例，并用新汇编的桌面 WebView 打开 FIT.HTM，核对图片裁剪、链接跳转和目标页列表样式。此次只运行相关场景，未跑全系统回归或重建发布镜像。

---

## 985. C-- 控制台、列表控件和三个原版示例

常规构建增加 `console`、`math` 和 `menutest`。控制台示例沿用原版代码。菜单示例沿用原版按钮、两种弹出方向和状态保存，将字符串末尾的空格写成转义。数学解释器保留右结合的整数求值方式，使用 64 位输入地址，增加除零和递归深度保护。示例和源码放在 `/KOLIBRIOS/DEVELOP/C--/EXAMPLES`。

`lib/obj/console.h` 在桌面提供独立文本窗口，在已有终端内复用系统控制台通道。原版 `lib/list_box.h` 移植了键盘、鼠标、滚轮和列表复制，修正 C-- 与 C++ 的运算顺序差异。转换器支持方法声明中省略重复类型和无参数入口中的全局命令行。详细限制见 [CMM64.md](CMM64.md)。

宿主和 QEMU 的 `check-cmm64.py` 专项回归通过，共构建 25 个程序。覆盖父子进程之间的 UTF-8 输入和跨队列写入、独立控制台颜色、行编辑、除零、两个菜单的定位和选项记忆。三个新应用的常规构建产物与测试程序逐字节一致。未跑全系统回归或重建发布镜像。

---

## 986. C-- 图像、壁纸和系统信息示例

- 将原版 RGB 和 INFO 加入常规构建及 C-- 示例目录。RGB 保留 256×256 的三字节像素数组和两个渐变算法，原版四个内联汇编入口改用原生壁纸调用。INFO 按当前工作区定位，从内核读取应用签名和版本，去掉原例写死的构建日期。
- C-- 运行库支持调色板图像、灰度、RGB555/565、BGR、BGRX、共享图标和窗口形状遮罩。新生成的窗口代码按静态数据后的可用空间限制画布，避免大数组侵入参数页。壁纸改动仅在当前会话生效。
- 本批通过宿主检查和 28 个程序编译。QEMU 分组覆盖窗口模板、字体、控件、共享图标、图像裁剪、壁纸和信息窗口。常规汇编与直接编译生成的 RGB、INFO、DLCMM 三个二进制逐字节一致。未跑全系统回归。

---

## 987. C-- libimg 与原版 WebView 缩放函数

- 新增静态图像绑定，支持非交错 PNG 解码、BGR/BGRA 转换、替色、裁剪、透明混合、平铺和拉伸。PNG 与 KIV 复用 DEFLATE 实现，输入位置保存在进程工作区，避免与 Huffman 解码寄存器冲突。原版两套 PNG 图标加入 /SYS。
- 保留 browser/engine/paint.h 中的 img_scaled。前端把图像调用后紧跟的 EAX 赋值合并为一次原生返回值赋值，配合 --address 保留完整地址。该函数目前接入了 C-- 测试程序，桌面 WebView 仍使用现有绘制路径。JPEG、GIF、交错 PNG 和编码尚未接入此绑定。
- 宿主检查和 29 个程序编译通过。QEMU 专项核对 ICONS18、ICONS32 全图校验和，SIGNS 索引色裁剪，跨 IDAT 解码、损坏校验和与短流拒绝、透明混合和缩放结果。未执行全系统回归。

---

## 988. C-- 图像保存、旋转和屏幕复制

- 对应 ImageEdit 的三个导出选项，加入 PNG、24 位 BMP、二进制 P6 编码和 BMP、P5/P6 解码。前端将 img_encode 后的 EAX 和 ECX 赋值合并成带长度输出的原生调用。旋转和翻转保留图像句柄及像素地址。
- 补齐 EasyShot 和 IconEdit 使用的 CopyScreen、save_image。前者分批读取同一份逻辑桌面快照，后者按 BGR 编码 PNG，写盘后释放输出。PNG 使用未压缩的 DEFLATE 块，输出会比压缩 PNG 大。此批调整 C-- 绑定，桌面应用入口保持原样。
- 宿主检查和 29 个 C-- 程序编译通过。QEMU 图像专项运行后，从 FAT32 读回 6 份文件，用 Pillow 校验截图、RGB、RGBA、跨块 PNG、旋转 BMP 和 P6。尚未执行全系统回归。

---

## 989. EasyShot 切换到原版 C-- 界面

- 根据 misc/easyshot.c 移植 Screenshot、Record、Stop recording、延时和目录设置，直接替换 /PROGRAMS/EASYSHOT.BIN 和 /SYS/EASYSHOT 共用的入口。保留 F2 切换录制、上下键调节延时和 Ctrl+Print Screen 传 DIRECT 静默截图。连续截图按 100 Hz 时钟计算到期时间，鼠标活动不会重置倒计时。
- 根目录沿用 K64 的 EASY0001.PNG 命名，其他目录用原版 scr_1.png 命名。单次截图隐藏本窗口，定时录制保持可见。目录编辑使用 BoxLib，目录选择使用 Proc_lib。原先共用的预览面板保留在 Screenshooter。
- 两个程序共用 screenshot-buffer.inc 和 screenshot-stream.inc。C-- 通过 cmm_screen_png 调用现有 PNG 分批写入和只创建新文件的提交逻辑，避免全屏位图与编码副本同时占用堆。
- QEMU 截图专项通过。使用临时 FAT32 盘验证手动与定时截图、目录选择器、缺失目录、连续编号、快捷键及 FAT 镜像一致性。核对 1024×768 的截图取样点，并比较 801×601 和 1367×793 的 PNG、BMP 解码像素。未跑全系统回归。

---

## 990. C-- ImageEditor Pro

- 依据 imgedit/imgedit.c 和 data.h 移植工具栏、深色面板、画布滚动、颜色转换、翻转旋转、等比缩放与三种导出格式。注册 IMGEDIT.BIN、/SYS/MEDIA/IMGEDIT、/KOLIBRIOS/MEDIA/IMGEDIT 和 APP+ 的 ImgEdit。窗口按钮由 64 位窗口管理器提供，保持现有默认图像查看器。
- libimg 增加 8 位灰度和单色转换，按原版 convert.asm 的平均值和 127 阈值进行量化。单色按行高位优先打包，分配时预留转置后的行尾填充，旋转后保持像素地址稳定。
- 宿主检查和 30 个程序编译通过。QEMU 分组验证 libimg、ImageEditor 的打开和取消、变换、等比缩放及 FAT32 保存，常规汇编与直接编译的编辑器二进制一致。未验证 APP+ 新入口或全系统回归。当前编辑器支持的输入限于 C-- 绑定已有的 PNG、BMP 和 P5/P6。

---

## 991. C-- 与 ImageEditor 接入 JPEG、GIF

- 复用 zSea 的 CNV_JPEG 和 CNV_GIF 原生库，在 zsea-raw.h 共用帧表布局。C-- 绑定将插件私有块转换为应用拥有的图像后释放块并卸载插件。GIF 按局部矩形、透明键和处置方式合成全尺寸帧，保留百分之一秒单位的延时。
- ImageEditor 新增 GIF 前后帧和播放控制。缩放、颜色转换、翻转和旋转作用于整组帧，选中帧保持不变。当前导出仍是单帧 PNG、BMP 或 PNM。播放持续循环，尚未按 GIF 文件指定的循环次数停止。整组帧放入进程堆，超出容量时加载失败并保留原图。
- 宿主 GIF 解析器检查及 31 个 C-- 程序编译通过。QEMU 图像分组验证 JPEG 像素、截断输入、GIF 合成与播放，以及上一批图像编辑和保存流程。两种构建方式生成的 IMGEDIT 一致。未执行全系统回归。

---

## 992. ImageEditor 扩展图像读取格式

- C-- 图像库支持 Adam7 交错 PNG 和每通道 16 位的 PNG。每个扫描遍次独立还原行过滤，先比较透明色的全部位，再保留通道高字节。
- BMP 和 ICO、CUR 共用 BI_RGB 解码，支持索引色、图标掩码和内嵌 PNG。编辑器新增 ICO、CUR、TGA 和 WBMP 打开项。图标只选择一个尺寸，光标热点不参与编辑。TGA 支持真彩色及灰度，暂不支持调色板。导出格式不变。
- 31 个 C-- 程序编译通过。QEMU 图像专项通过，覆盖交错像素、透明色、掩码、压缩包、损坏输入保留原图、编辑和导出、JPEG 与 GIF。由源码直接构建和由生成汇编构建的 IMGEDIT 逐字节一致。未执行全系统回归。

---

## 993. C-- 与 KIV 共用 TIFF、XCF、XBM 和 ZX Spectrum 解码

- 将 KIV 的文件读取和像素解码分开。C-- 编译器在独立命名空间内引入相同的 C 解码代码，使用应用自己的图像对象及临时缓冲。KIV 文件入口保留原有白底合成行为，ImageEditor 对 TIFF 和经典 XCF 保留透明度。XCF 合成为单张图像，TIFF 只读取首个图像。
- Z80 屏幕转储共用汇编扫描行解码。带 FLASH 属性时生成两个间隔 0.32 秒的帧，沿用 GIF 的切帧、播放和变换操作。打开对话框加入 TIF、TIFF、XBM、XCF 和 Z80，覆盖原版过滤器列出的各类输入。格式变体仍有限制，导出仍为 PNG、BMP、PNM。
- KIV 与 31 个 C-- 程序编译成功。QEMU 图像专项通过，覆盖 LZW TIFF 方向及透明通道、XCF 图层蒙版、XBM 填充、Z80 交错行与闪烁、损坏输入回退及既有编辑流程。两种构建路径生成的 IMGEDIT 一致。本轮未运行独立 KIV 界面和全系统回归。

---

## 994. IconEdit 切换到 C-- 原生版本

- Graphics → IconEdit 使用 C-- 源码和生成的 x86-64 汇编，沿用原版工具图标、117 色调色板和七份 CUR。编译器支持 FROM 内嵌二进制资源，CustomCursor 通过原生句柄选择、恢复和释放光标。
- 新增画笔、吸管、填充、直线、空心和实心矩形、选区和屏幕取图，提供 24 步历史、剪贴板、裁剪、平移、旋转、替色、颜色统计及预览。画布最大 256×256。Ctrl+S 自动编号导出 PNG，保留 F2 至 F4 指定路径操作和桌面平铺。
- 仍有差异。当前窗口客户区固定为 700×516，调整画布和预览在主窗口内完成。读取多帧图像只取第一帧，编辑和导出使用 RGB。屏幕取图限于客户区点击或按 Enter 确认。
- 宿主 C-- 转换检查和 IconEdit 专项 QEMU 回归通过。测试从 Graphics 菜单启动，核对原版七种工具光标、选区粘贴、整笔撤销、旋转和尺寸变化，独立解码三份保存文件。直接编译与生成汇编构建的程序逐字节一致。未执行全系统回归。

---

## 995. C-- 应用接入原生客户区缩放

- `EnableWindowResize` 让应用使用单独的可调整进程内存块保存画布。运行时查询内核目标尺寸，扩容后再提交，缩小时先提交再释放内存。分配失败或目标过期时保留旧布局和输入区域，延时重试。未启用的应用仍沿用原有画布。
- IconEdit 按客户区重排侧栏、预览和画布，收窄后保留首选缩放比例，放大后自动恢复。ImageEditor 按当前宽高计算滚动区域。Quark 记录首个可见字节并按新宽度重新换行，退出时保存当前位置和大小，启动时按桌面范围约束位置和尺寸。
- 修正 C-- 测试盘的 FAT 目录顺序。原先文件选择器按 End 会选中最后加入的 ICONS32.PNG，现将文本样本放在图标之后。
- 宿主扩容失败、旧目标回退和内存搬迁检查通过。QEMU 专项验证 IconEdit 缩放后落笔与撤销、ImageEditor 最大化和还原、Quark 换行及 820×603 的窗口重启恢复。31 个 C-- 测试程序编译通过。未执行全系统回归，未在真机验证。

---

## 996. C-- 下载器的保存通知、ZIP 和测速

- C-- 文件接口增加原版 `notify` 入口和结构化的 `cmm_notice`。DLCMM 将目标路径转为 CP866 后直接交给桌面，静默模式不弹出通知。重名编号扩展至 65535，长文件名按 FAT 的 UTF-16 单元限制裁剪。
- 文件提交成功后才分派后续操作。ZIP 交给 Unz 异步解压，WebView 的 `-es` 仅保存，`-ei` 启动 KIV。测速模式显示接收字节数和平均速度，支持回车重试。默认的 `dl` 入口保持不变，C-- 版使用 `dlcmm`。
- QEMU 下载用例使用本地 HTTP 服务，检查重名到 `10_` 后旧文件仍在、含空格的 ZIP 解压内容、图片仅保存、通知路径、取消与测速重试不落盘。完整 C-- 测试组通过，生成汇编经 fasm2 构建后与测试二进制逐字节一致。未单独验证 KIV 联动，未接入 7z 自动解压。

---

## 997. WebView 链接悬停和原版手形光标

- 将原版 `engine/hit.h` 的文字命中逻辑适配到 C-- 模块 `hit.cmm`，由 fasm2 汇编进桌面 WebView。文字、图片均从最后绘制的记录开始查找。无链接的上层内容阻挡下层链接，图片右键菜单沿用同一次命中结果。
- 使用原版 `engine/pointer.cur`，首次悬停加载，同一进程复用句柄。悬停颜色默认红色，可由页面 `body alink` 指定。底栏显示原始目标地址，查找栏开启时优先显示查找内容。键盘焦点与悬停分别保存。
- 宿主测试通过文字重叠、宽字符、下标、图片叠放和裁剪边界检查。QEMU 专项通过文字和图片悬停、手形像素、移开恢复、iframe 点击、后退和中键打开锚点。未运行全系统回归。

---

## 998. WebView 表单命中与单选框交互

- 新增 C-- 模块 `form-hit.cmm`，按绘制顺序从上到下查找文字、表单控件和图片。悬停、点击与右键菜单共用命中结果。图片排版时保存所属标签，点击图片可激活对应控件。折叠标题和可操作控件复用原版手形光标。
- 同一表单内名称相同且非空的单选框互斥。获得焦点后，左、上选择前一项，右、下选择后一项，跳过禁用或隐藏项并在首尾循环。无名单选框独立保存选择。
- 宿主验证命中边界、不同表单归属地址、同名前缀及禁用和隐藏项。QEMU 专项通过单选框、图片和文字标签、折叠内容编辑、悬停、iframe 点击和图片中键开标签。未跑全系统回归，未生成发布镜像。

---

## 999. WebView 页内查找与原版查找栏

- 将 `engine/hit.h` 的查找逻辑适配到 `find-run.cmm`。按同一排版行匹配，支持重叠命中、跳过行内图标、俄文大小写和不可断空格。每次保留至多 500 个匹配区间。标记高亮时保留上下标偏移。
- 按原版布局绘制 27 像素高的查找栏，输入框宽 240 像素，接受最多 126 字节 UTF-8 查询。Ctrl+F 聚焦，Enter 或 F3 前进，配合 Shift 后退。切换结果保留查询文字，点击页面或表单不隐藏查找栏。滚动范围、鼠标命中和表单裁剪随可用高度变化。
- 宿主排版测试和 QEMU 专项通过。覆盖长查询、中文选区剪贴板、俄文粘贴、鼠标切换、焦点切换和退出清除高亮。未跑全系统回归，未更新发布镜像。

---

## 1000. WebView 复用原版 C-- 历史记录

- 接入原版 `patterns/history.h` 的 `_history`。每个标签页独立扩容，取消 8 条限制，容量受进程可用内存约束。扩容失败保留旧记录，关闭标签页时释放内存。
- 连续访问同一地址只保留一条。后退后访问新地址会替换前进分支。历史页每页最多 7 条，翻页不新增访问记录，从链接后退时恢复原页。
- 宿主测试和 QEMU 历史导航专项通过。未跑全系统回归，未更新发布镜像。

---

## 1001. WebView 页面右键菜单

- 对照原版 `browser/const.h` 的 `rmb_menu` 和 `WebView.c` 的命中顺序，在普通文字和空白处提供后退、前进、查看源码和编辑源码。链接优先于选区，选区优先于独立图片。
- 页面、图片和链接菜单共用鼠标悬停、点击和方向键选择。窗口失焦或滚动页面时关闭菜单。打开链接失败时，保留标签页分配返回的内存不足提示。
- QEMU 页面菜单专项通过，覆盖历史导航、源码标签、CEdit 联动、边缘定位和键盘操作。未跑全系统回归。

---

## 1002. WebView 资源缓存按需扩容

- 依据原版 `browser/cache.h` 的 `cache2_trim`，用 C-- 实现过期回收和按写入顺序淘汰。优先淘汰图片，再淘汰样式表。图片不能挤掉仍有效的样式表。
- 去除 12 个固定资源槽。各标签页共享进程私有内存块，首次写入按需分配，包含地址和记录头在内最多 8 MiB。超过 256 KiB 的图片仍可解码显示，跳过缓存。主文档继续使用独立的 4 个槽。沿用 HTTP 缓存期限、来源和 Cookie 限制。尚未接入跨窗口 RAM 盘索引。
- WebView 汇编和宿主 `check-http-proxy.py` 通过。补齐图片裁剪测试中缺少的动态页面底边。新增两个页面共享 14 张图片和一份 CSS 的 QEMU 用例，留待集中回归。

---

## 1003. WebView 跨窗口 RAM 盘资源缓存

- 已挂载 tmp0 时，WebView 在 `/tmp0/1/Cache/_list_db.ini` 的 `[css]` 和 `[img]` 节保存 `路径=地址`。只共享明确声明 `public` 且具有有效 `max-age` 的直接请求资源。主文档保持进程私有。未挂载、写入失败或锁被占用时，浏览器仍可使用内存缓存。
- 使用命名共享区互斥更新索引。先创建资源，再原子替换索引，最后删除被淘汰的文件。文件名包含到期时钟、长度和重名序号，启动时清理符合本版命名规则的孤立文件。F5 使当前资源失效，Ctrl+F5 同时清理共享缓存。共享资源总量最多 8 MiB，索引最多 128 KiB、256 项。
- 主程序通过 fasm2 编译。已补充宿主和 QEMU 用例，尚未运行本批回归，未更新发布镜像。

---

## 1004. 同一程序的 IPC 接收端发现与 WebView 启动参数

- 系统调用 10 的操作 88 为 `PROCESS_IPC_JOIN`。主线程传入原有 IPC 队列地址和容量。内核在一次调用内查找已注册的同映像主线程，找不到时注册当前队列。按解包后的实际长度比较只读程序页，允许不同安装路径，返回匹配进程中 PID 最小者的主线程 TID。普通 IPC 队列不参与发现。
- R10 为 1 时强制独立注册，为 2 时同映像接收端启动的子进程独立注册。配合 `PROCESS_IPC_SEND` 和 `EVENT_IPC` 使用，沿用原先的队列释放、线程退出和内存解除映射逻辑。
- 对照原版 `HandleParam`，普通地址交给已有 WebView 在新标签页打开并激活窗口。无参数、`-new 地址`、`-source 地址` 启动独立窗口。窗口间使用 32 KiB 队列，完整传递最多 4095 字节的地址。发送失败时当前进程自行打开。主文档加载、拖动或文件对话框期间延后接收。标签页已满时沿用原版提示。
- 内核、WebView 和原生 IPC 探针已用 fasm2 编译。QEMU 联动和全量回归尚未执行。

---

## 1005. WebView 向 DL 传递当前 HTTP 响应

- 对照原版 C-- WebView 的 `CheckContentType`，顶层 HTTP 200 响应遇到附件、图片、音视频和一般 application 类型时启动默认的 `DL.BIN`。附件优先保存，独立图片保存后交给 KIV。内嵌资源、源码模式和 XHTML 继续由浏览器处理。
- WebView 通过私有管道传送最终 URL、可选文件名、长度和已去除 HTTP 分块封装的正文。DL 不重新访问服务器，复用已有的重名处理和暂存提交。收到结束标记并通过长度检查后才发布文件。提前关闭管道会中止暂存。自动接收的附件不自动解压或执行。
- 浏览器显示交接提示，最终保存结果由 DL 显示。传输期间需保持原页面打开。已补充大附件、重名、POST 分块响应和截断用例，QEMU 联动和全量回归待执行。

---

## 1006. WebView 移交 TCP 连接，DL 独立下载

- 系统调用 13 的操作 205 为 `SYSTEM_NET_TCP_TRANSFER`。RSI 指定仍存活的直接子进程 PID。只允许移动调用者已连接的默认 TCP 套接字。目标已有默认连接时返回 -12，非直接子进程返回 -5。失败不改变所有权，成功后父进程可立即发起新连接，原连接的收发队列、FIN 和计时器由子进程接管。
- 取代 §1005 的逐段管道转发。浏览器在最终响应头结束时移交连接，管道只传 URL、文件名、HTTP 分帧信息和当前读取中尚未处理的字节。DL 复用 HTTP 正文解析和暂存写入，支持定长、分块和读到 FIN 的响应。交接完成后切换页面、关闭 WebView 均不再需要中止下载。
- DL 在数据、FIN 或错误到达时唤醒，每轮最多读取 32 次，再处理窗口输入。已增加延迟响应场景，QEMU 和全量回归待执行。

---

## 1007. C-- 下载器接收 WebView 的现有响应

- 将连接接收和正文解析入口提取到 `user/common/http-handoff.inc`，汇编版 DL 和 HTTP.K64 共用。HTTP.K64 新增 `adopt` 导出，保留原有传输结构布局。接手以前会重置上次响应的文件名、长度和分块解析状态。
- C-- 的 `http.adopt(reader, info)` 接收十进制管道读端，后续沿用流式或缓冲接收接口。DLCMM 支持 `-wv`，显示最长 4095 字节的地址，保存浏览器附件时跳过自动解压，独立图片成功落盘后交给 KIV。
- C-- 测试盘用 DLCMM 接替 DL 验证浏览器交接。常规镜像仍使用汇编版 DL。HTTP.K64、DL、DLCMM、WebView 和 C-- HTTP 探针编译通过。QEMU 与全量回归待执行。

---

## 1008. DLCMM 目录选择、另存为和失败重试

- C-- 下载器在空闲时通过 PROC_LIB 打开目录和另存为对话框。F3 或点击路径行选择目录，F2 指定文件名。确认后才更新保存设置。路径行用 CP866 显示长路径末尾，实际文件操作保留完整 UTF-8 路径。
- 下载时 Esc 取消并撤销暂存，空闲时 Esc 退出。成功后回车打开文件，N 保留目录并恢复自动命名。失败后可编辑地址再按回车重试。每次处理窗口事件后最多连续读取 32 次，有数据时减少等待。
- DLCMM 和 BoxLib 控件示例已编译。补充了选择根目录、带空格的另存为路径、取消对话框、截断后重试和保留原文件的用例。尚未运行 QEMU 或全量回归，桌面默认 DL 入口未变。

---

## 1009. IconEdit 原版调色板、渐变和系统取色器

- 对照原版 `DrawColorPallets`，117 个默认色按倒序排列，18 像素的色块连续填满九行。渐变复用原版 RGB 模块的 `MixColors`，用主色平均亮度确定白色至黑色之间的分界，端点限制在 234 像素内。直接取样只移动标记并更新用色，保留当前渐变。
- C-- 的 PROC_LIB 绑定增加 `ColorDialog_init` 和 `ColorDialog_start`，支持等待重绘和最近用色。IconEdit 点击十六进制值编辑对应颜色，两色共用取色历史，点击色块仍然交换颜色。
- Ctrl+Shift+S 调用另存为对话框，只在成功写入 BMP 或 PNG 后修改当前路径。Ctrl+S 的自动编号导出增加仅创建约束，避免同名文件在检查后被覆盖。
- IconEdit、C-- 对话框示例已编译。已补充调色板、渐变、取色器确认与取消、另存为用例，QEMU 与全量回归待执行。

---

## 1010. IconEdit 浮动选区与局部变换

- 对照原版 `tools/selection.h`，支持正反向框选、Ctrl+A 全选、普通拖动保留源图和 Shift 拖动清空原位置。C-- 的 `GetKeyModifier()` 通过系统输入状态读取左右修饰键和锁定键。
- 独立保存选区下方的背景，从拖动开始时的历史图像读取源像素。单次拖动只占一步撤销，粘贴后可以继续移动。选区着色仅显示在编辑网格，预览和保存使用合成后的原色。
- 循环平移、翻转、旋转和 Delete 支持局部操作。矩形旋转后交换宽高，放不下时提示并保留画布。已补充预览逐像素比对用例，QEMU 和全量回归待执行。

---

## 1011. C-- 键盘事件与编辑框共用输入

- 转换器接受原版 `../lib/keyboard.h`。一次读取同时更新 CP866 字符、扫描码、修饰键和编辑框打包值，保留入队时的左右键和锁定状态。只有键盘输入的程序仅链接 CP866 映射表。
- `GetKeys()` 按原版 RGB 示例返回字符，判断扫描码使用 `GetKeyScancode()`。Quark、IconEdit 和 ImageEditor 改用共享字段。Quark 通过 `edit_box_key_c` 转交按键，过滤可能被误插为 CP866 文本的导航键值。
- 13 个应用和示例、文件对话框用例及宿主键盘用例编译通过。宿主用例、QEMU 和全量回归尚未运行。尚未提供原版 `SetKeyboardMode` 和左右 Win 键状态。

---

## 1012. C-- 扫描码模式和左右 Win 键

- 内核在输入状态查询的 R8 第 6、7 位返回左右 Win 键，键盘事件入队时在 R9 第 14、15 位保存同一状态。沿用原有队列和系统调用，桌面继续处理保留的快捷键。
- C-- 新增 `SetKeyboardMode` 和 `GetKeyboardMode`。运行库按程序切换模式，将内核合并的 Set 1 扩展事件还原为 E0 和键码，两次读取共享修饰键快照。字符模式补齐小键盘回车和除号。
- 新增宿主队列、窗口模板和 PS/2、USB 键盘探针用例。原生内核、13 个应用与示例、宿主程序和两个客体测试程序编译通过。未重建镜像，运行验证留待集中回归。

---

## 1013. BoxLib 滚动条与 C-- 应用接入

- 参考原版 `box_lib/scrollbar.asm` 和 C-- 的 `lib/obj/box_lib.h`，在原生 BoxLib 末尾追加横纵滚动条的绘制和鼠标接口，保留原七个导出序号和 88 字节的 `scroll_bar` 布局。使用 64 位乘法计算滑块比例，支持箭头步进、轨道定位和保留抓取偏移的拖动。
- Quark 使用当前主题的无箭头滚动条。ImageEditor 改用原版带箭头的两个控件，保留滚轮和键盘操作。应用使用滚动条时才解析新增的四个导出。
- BoxLib、Quark、ImageEditor、DL、EasyShot、IconEdit 和宿主控件用例已编译。新增拖出边界、范围变化、滑块着色和大图双轴滚动用例，运行验证留待集中回归。

---

## 1014. BoxLib PathShow 与文件路径显示

- 对照原版 `box_lib/pathshow.asm`，新增 `PathShow_prepare` 和 `PathShow_draw`，保留现有导出顺序。原版 C-- 初始化器使用具名工作数组时，转换器自动附加容量。两个指针扩展到 64 位。
- Eolite 地址栏按 UTF-8 字符计宽，中文双格字符不会被切开。DL、ImageEditor、IconEdit 和 EasyShot 使用 BoxLib 缩写显示副本，保留打开和保存所需的原路径。C-- 控件仍使用 CP866 字体，字库之外的字符无法完整显示。
- BoxLib、五个接入应用和 Quark、客体控件示例及两个宿主用例均已编译。已补充中英文路径、恰好填满、短工作区、原地缩写和背景色用例，未运行回归或重建镜像。

---

## 1015. C-- UTF-8 路径和双格字形

- 新增 `WriteTextUTF8`，使用系统 Unicode 单格字库，按需从 FAT32 加载 CJK16 双格字库。小字号将 16×16 字形缩至 12×9，缺少字库时保留双格间距。
- BoxLib PathShow 增加 UTF-8 模式，按显示格数缩写，工作区不足时保留能放下的完整尾部字符。DL、EasyShot、ImageEditor 和 IconEdit 的路径显示使用原始 UTF-8，传统编辑框维持 CP866。
- 已补充宿主解码、工作区边界和客体字形比对用例。仅检查编译，未启动 QEMU 或重建镜像。

---

## 1016. BoxLib UTF-8 路径编辑

- C-- 键盘事件同时保留原始 Unicode 码点和 CP866 字节。BoxLib 新增 `ed_utf8`，保留原有字节偏移接口，按码点移动和删除，按显示宽度拖选和滚动。
- Quark 路径框和路径复制、EasyShot 保存路径、IconEdit 的 F4 路径框使用 UTF-8。F4 默认选中当前路径，Esc 取消，Enter 确认。Quark 正文搜索继续使用 CP866。
- 已补充宿主和客体用例，批量编译了 BoxLib、五个应用和编辑框用例。运行回归留到本轮功能完成后。

---

## 1017. C-- io.h 文件操作与 KPCK 整文件读取

- 对照原版 `lib/io.h` 拆出 `tools/cmm64/io.hpp`。补充路径解析、目录计数、UTF-8 目录记录、偏移读写、文件及 FAT32 目录树复制、移动和删除。默认目录记录仍为 CP866。
- Quark 和数学解释器通过原生进程接口 51 读取普通或 KPCK 文件。返回数据复制到 C-- 分配器后释放内核块，应用沿用 `free`。Quark 同时限制输入和解压后正文大小。
- 已批量编译五个应用和控件用例，保留原版窗口示例的 `io.dir.load(0,DIR_ONLYREAL)` 写法。已补充客体用例，尚未运行回归。

---

## 1018. 原版 C-- 应用批量回迁

参考本地 `cmm_apps` 的 45 个 Tup 构建入口，已有 35 个对应的 C-- 构建目标。本批新增或迁回 20 个。该数字只衡量源码入口覆盖，不代表功能复刻比例。

- 汇编主逻辑迁回 C-- 的有 APP+、Pipet、MouseCfg、TmpDisk、Diff、ClipView、Search 和 ReShare。
- 独立 C 主逻辑迁回 C-- 的有 Notes、BarsCfg、SysMon、Appearance、BirdBench、DrvInst、Dicty、Pixie 和 UnImg。共享语音、文件系统、绘图和设备服务仍按原生 x86-64 接口调用。
- 新接入 C-- 原版模板、Notify 0.8 和 PIGEX 启动器。PIGEX 需要另行提供原生游戏包。DLCMM 仍是独立入口，默认 DL 尚未切换。
- 公共接口增加窗口层级、取色快照、图像暗化、子进程等待、递归容量统计和属性修改。Search 使用后台线程和长文件名，TmpDisk 增加命令行模式，Diff 恢复原版 100 行查找范围。
- 还缺完整 C-- 入口的十项为 WebView、Eolite、KFM2、TaskBar2、Software Widget、MBlocks、The Bus、ACPI Install、Install 和 OSUpdate。前几项已有其他实现或部分 C-- 模块。安装和更新工具还要适配 64 位发行内容，不能沿用原来的 32 位系统包。

`tools/gen-cmm-apps.py` 提供分组编译和上游清单对照。35 项通过宿主编译和项目 fasm2 组装。已补充回归用例，尚未运行客体测试或重建镜像。

---

## 1019. 补齐 C-- 构建入口并接入原版安装路径

本次从 `cmm_apps` 扩展到 `programs/games` 的独立 C-- 构建规则。两个来源共 49 个上游入口，现均有原生 x86-64 C-- 构建目标。另保留 DLCMM。入口覆盖不代表操作、界面、驱动或系统功能已经全部一致。

- WebView 和默认 DL 的控制逻辑迁回 C--，保留底层网络、文件、排版和图像代码。Eolite 和 KFM2 共用 C-- 事件循环，双栏入口不再依赖临时改名。
- Software Widget 处理系统面板、游戏中心及 APP+。TaskBar2 适配桌面常驻任务栏，支持重读配置和查看窗口。Memory Blocks、The Bus、Clicks、FindNumbers、Flood-it 和 Mine 均接入 C-- 生成器。
- ACPI Install 使用内核提供的 PCI 资源和 GSI 生成原格式记录。KolibriNext 安装器使用本机应用路径。OSUpdate 下载和校验 64 位 UEFI 镜像，保留当前 RAM 盘。没有加入 32 位执行环境。
- 对照原版 `data/Tupfile.lua` 补齐发行路径。桌面测试盘默认使用 36 MiB，最小 FAT32 盘仍为 34 MiB。主题所需三份 INI 可写。批量编译和清点命令见 [CMM64.md](CMM64.md)。
- 本批 50 个本地目标通过编译和 fasm2 组装。The Bus 已补充游戏中心入口和键盘用例。未重建镜像，QEMU、真机和 CI 回归尚未执行。

## 1020. C-- 文件管理器、网络响应和安装工具回归

- Eolite 的路径导航、前进后退、菜单和鼠标处理移到 `navigation.cmm`。Eolite 和 KFM2 共用 `commands.cmm`，通过编译选项区分单栏与双栏的功能键。Ctrl+F 将所在目录传给 Search，允许卷号和空格。文件枚举、绘制和后台操作仍复用原生后端。
- WebView 地址栏处理拆到 `omnibox.cmm`，宿主回归直接编译这段源代码。共享 HTTP 解析器在临时响应结束时清空附件标记，最终响应先收到 Content-Disposition 再收到 Content-Type 时仍保留附件语义。
- APP+ 和 OSUPDATE 直接检查目录能否打开，修复选择卷根目录后报未挂载的问题。新增 ACPI 路由导出和更新校验的宿主用例。QEMU 覆盖任务栏状态、主题配置落盘、真实 EFI 镜像的离线校验以及选定目录搜索。
- 统一桌面 FAT32 盘的默认容量为 40 MiB，给截图和设置预留空间。最小盘保持 34 MiB。使用临时目录生成 88 MiB Ventoy 镜像，通过分区、引导文件、RAM 盘内容、剩余容量及可写配置检查。未替换本地发布镜像。
- 原生构建、C-- 主回归、WebView、DL、Eolite、KFM2、Search、APP+、系统面板、任务栏、安装工具和本批游戏的相关用例通过。FindNumbers 验证了英文和俄文两套资源。
- 49 个上游入口的统计范围见 [CMM64.md](CMM64.md)。部分程序仍有原生 C 或汇编模块，例如 WebView 排版、DL 存储和内核任务栏。实验目录未纳入入口计数。本轮只回归涉及的模块，未覆盖真机或在线升级。

## 1021. WebView、DL、TaskBar2 与独立 C-- 实验程序

- WebView 会话 Cookie 和标签页管理移入 C--。主机、端口和请求头长度沿用原生 HTTP 约束。收到合法的非正 Max-Age 时删除对应 Cookie。关闭标签后只移动元数据，回收被关闭标签的响应缓冲区。
- 默认 DL 用 `storage.cmm` 实现写入事务、重名选择、提交重试及测速。保留原生 HTTP 数据流、系统调用和 UTF-8 文件名处理。TaskBar2 状态窗口使用原版 APPICONS.INI，支持固定项翻页、启动及重载，未替换桌面常驻栏。
- 新增 `brainfuck`、`lisp`、`armdemo`、`allocdemo`。四个程序都由本机 C-- 工具链和 fasm2 构建。原版实验脚本中 Liza 和 KERNEL 尚未移植。Lisp 未提供调用旧 int 0x40 的 STDCALL 接口。ARM 示例只演示部分指令。
- 常规入口 49/49，独立实验入口 4/6，另有 DLCMM。54 个本地目标统一生成并组装通过。WebView、DL、TaskBar2 状态窗口及四个实验程序的相关 QEMU 用例通过。详细命令和边界见 [CMM64.md](CMM64.md) 和 [TESTING.md](TESTING.md)。未执行全系统回归和真机测试。

## 1022. Liza、资源数组和 KERNEL 实验入口

- 用 C-- 移植 Liza 登录、网络设置、非阻塞 POP3 收信、MIME 纯文本预览和 EML 保存。桌面菜单和 OPEN 文件关联已接入。仅支持明文 POP3，使用测试账号，不持久化密码。原版信封图标通过 `sizeof(file ...)` 和 `FROM` 直接编入程序。
- 对照原版 `core/syscall.inc`，81 号调用落在未定义区间。KERNEL 对应的 kernprobe 只检查未注册调用的错误码，未引入动态内核代码注册。
- 原版常规入口 49/49，实验入口 6/6，外加独立 DLCMM，共 56 个本地构建目标。入口覆盖不代表功能全部等价。操作和限制见 [CMM64.md](CMM64.md)，测试方法见 [TESTING.md](TESTING.md)。

## 1023. WebView、DL 和 Eolite 的 C-- 逻辑

- WebView 用 C-- 管理每个标签页的访问记录，复用原版 history.h。历史页 HTML 生成移入 `history.cmm`，输出容量由原生层传入。原始链接和显示文本分开处理，翻页不改变浏览位置。
- 默认 DL 的状态显示、进度条、测速摘要和按钮选择移入 `view.cmm`。保留原生 HTTP 流、绘图与 128 位乘积除法。
- Eolite 的 F10 设置页用 `options.cmm` 处理编辑、取消、保存及文件关联入口，保留已有绘图和 INI 存储实现。

## 1024. WebView 缓存、DL 重名处理和文件管理器

- WebView 将页面的 FIFO 写入、查询和刷新失效从汇编移到 C--。内存资源与共享 RAM 盘索引共用大小、有效期和淘汰策略。保留原生 HTTP 缓存许可判断、进程间互斥和文件系统调用。
- 缓存文件名包含过期时间、长度和编号。旧文件丢失后，新写入仍须避开索引内所有路径，防止不同网址共用文件。读取索引时拒绝重复的文件路径。
- DL 的重名编号直接从 C-- 编译，按 UTF-8 字符边界保留文件名尾部。Eolite 的设置读取、验证、持久化及默认路径写入转到 `settings.cmm`，沿用系统 INI 接口。
- Eolite 和 KFM2 统一从 C-- 编译 Ctrl/Shift 选择、上级目录导航、后台操作启动与完成检查。KFM2 继续独立保存双栏配置。回迁这部分共享代码前后，两个应用各自的二进制内容一致。

## 1025. Eolite 和 KFM2 窗口绘制与文件属性

- 单栏及双栏窗口、文件图标、菜单、设置页、属性页、打开方式、中键手势和空闲刷新改用 C--。移除生成脚本中按函数位置剪接双栏界面的逻辑。保留原生字体、画布、文件系统和传输后端。
- 对照原版 Eolite.c 和 include/gui.h 的 DrawFuncButtonsInKfm 与 DrawFuncButton，恢复 KFM2 浅色主题的蓝绿功能键，深色主题使用系统配色。双栏路径与上级目录菜单使用 PathShow 的 UTF-8 缩写规则。
- Eolite 的 F1 属性页增加复制路径按钮和 C 快捷键。未标记时复制当前项完整路径，有标记项时复制所在目录。失败提示保留在属性窗口中。

## 1026. Eolite 后台文件操作回迁 C--

- Eolite 和 KFM2 共用的后台任务入口、同名处理和目录合并改用 C--。对照原版 `include/progress_dialog.h`，复制和移动使用绿色进度条，删除使用红色。目录合并时单独显示已传输条目数和当前大文件的字节进度。
- 文件列表校验期间仅显示检查状态和条目进度，避免提前读取尚未校验的文件名。冲突和合并窗口按字符宽度缩写长路径，保留文件名末尾。
- 选中项及递归子项的属性设置迁入 `properties.cmm`。目录记录或重新查询的属性带符号链接标记时跳过写入，保留属性页的部分失败提示。

## 1027. WebView 样式计算回迁 C--

- 数值与变量展开、选择器、背景、Flex、Grid 和定位从 C 源文件迁入六个 C-- 模块，使用相同的 64 位结构布局和汇编调用接口。页面绘制、网络及事件处理仍有原生汇编实现。
- 对照原版 `style.h` 的 `css_grid_list` 和 `layout.h` 的 `grid_children`，忽略不占列的网格线名称，支持固定次数的多列重复。空间不足时，具有长度上限的 `minmax` 列可缩至最小宽度。保留 16 列上限，未实现按网格线名称定位。
- 增加小数 rem 和 px 长度转换。非法双值或多余的 gap 参数不会覆盖已有间距。宿主转换测试、HTTP 与 WebView 汇编测试和 QEMU 背景布局用例均通过。

## 1028. 原版安装路径、秒表与运行时间

- 对照 `programs/other/Timer/Timer.asm` 恢复居中的三按钮秒表。开始与续计共用按钮，暂停保存未满一秒的时间，复位清零并停止。原来的运行时间窗口可通过 `uptime` 打开。
- 新增 84 条原版安装路径，并在 `/SYS/MEDIA` 安装 PIANO.MAP。统计脚本识别只安装在原路径的独立 C-- 菜单助手，避免误配桌面启动菜单。用 `python3 tools/compare-program-paths.py --candidates --unmatched` 对照第 945 节的 243 个目标，本次同路径 205 个，同名候选 6 个，另有 32 个未匹配。
- 保留待核实的 Gears、FreeCell、Graph 三个不同实现分支。FASM 的汇编语法、Pipet 的 FASM 与 C-- 分支、TInfo 的线程槽号与 PID 参数也需要单独对照。
- Ventoy 打包检查从桌面盘读回 698 个程序文件，核对 374 份不同的原生产物。QEMU 验证秒表、运行时间、进制转换器、桌面启动、窗口切换和动态分辨率。未据此推定真机通过。

## 1029. TInfo 槽号查询与汇编版 Pipet

- `/SYS/TINFO [slot]` 对照原版 `programs/system/tinfo/tinfo.asm` 的 18 行三列表格，按全局槽号或当前线程查询，每 28 个时钟节拍刷新。区分空槽与错误参数。显示 64 位 TID、累计 TSC 计数、私有内存字节数和原生事件掩码，键盘一栏说明系统同时提供扫描码与文本。扩展命令 `tinfo` 保留 PID、TID 及线程索引查询。
- `/SYS/DEVELOP/PIPET` 对照 Burer 的 2.0 汇编版独立移植。图形菜单打开该入口，直接运行 `pipet` 仍使用 C-- 版本。支持置顶取色、点击冻结、7×7 网格选格、P 重新采样、R 复制 RGB、C 复制 HEX。
- QEMU 验证线程信息、指示点与计数变化、采样点阵、RGB 分色、剪贴板内容和边缘坐标。镜像检查读回 700 条程序路径和 376 份原生产物。第 945 节的 243 个目标中有 207 个同路径，另有 4 个仅同名和 32 个未匹配。

## 1030. GCC Gears 与 TinyGL Gears

- 对照 `programs/demos/gears/main.c`，新增 `/KOLIBRIOS/3D/GEARS` 原生汇编入口。在 (100,100) 打开 400×400 客户区，使用点光源、45 度透视和独立的齿轮中心坐标。F 切换全屏，Esc 退出。全屏按逻辑宽度分批绘制整行，共用窗口的颜色和深度缓冲区。
- `/SYS/3D/GEARS` 和 `gears` 仍运行 TinyGL 汇编分支。抽出共用渲染代码后，TinyGL Gears 和 View3DS 的编译结果均与改动前逐字节一致。QEMU 验证了两个分支的窗口动画和按键操作，全屏测试使用 1024×768 逻辑画面。
- 镜像读回 701 条程序路径、377 份原生产物。第 945 节的 243 个目标中有 208 个同路径、3 个仅同名、32 个未匹配。路径统计无法衡量功能或视觉一致性。

## 1031. Graph 多曲线分支

- 对照 `programs/other/graph/branches/tcc_current` 新增 `/KOLIBRIOS/UTILS/GRAPH`，使用原生 64 位汇编，与 `/SYS/GRAPH` 共用表达式求值、坐标轴和绘制代码。旧版编译产物保持逐字节一致。新版通过 Edit 打开 CEdit，支持 `-h` 和 `--help`。
- 四个边界值后可以用分号分隔公式与点列。例如 `-2 2 -4 4  =x; 1 1.5 -1 2.5 0 2; =-x*x/2-1`。点列按横坐标排序，只在两端之间插值。逐条采样并缓存每列的纵坐标，同一文件最多 128 条曲线、128 KiB，每条最多 16384 个点或 2048 条表达式指令。
- 保留上游解析器的 25 个函数名及特殊语义。负号先于乘方，`sgn(0)` 为 1，`sec` 和 `cosec` 分别取正弦和余弦的倒数。帮助信息在应用窗口显示，标题受原生窗口的 63 字节限制。
- 镜像包含 702 条程序路径、378 份原生产物。第 945 节的 243 个目标中 209 个同路径、2 个仅同名、32 个未匹配。仅同名项为 FreeCell 和 FASM。

## 1032. Alexandr Gorbovets 的 Freecell

- `/KOLIBRIOS/GAMES/FREECELL` 对照 `programs/games/freecell/freecell.asm`，使用独立的 64 位 C 实现和 fasm2 入口。空桌启动，New game 发牌，点击选中后反色，再点击目的地移动单张牌。任一空归位槽可从任一花色的 A 开始。游戏中心的 `/SYS/GAMES/FREECELL` 继续运行 Max 版。
- 复用上游 12 张 BMP 的像素和原有发牌流程。逆向搜索遇到下溢且前 48 张都已用完时改为正向搜索，避免无限循环。长列在窗口底部空间不足时缩小行距，保证最后一张牌可操作。
- 修改 C 或头文件后用 `python3 tools/gen-board-game.py classic` 生成 `classic-core.inc`。QEMU 验证两版发牌及操作，镜像读回 703 条程序路径和 379 份原生产物。第 945 节的 243 个目标中有 210 个同路径，FASM 仅同名，另有 32 个未匹配。

## 1033. FASM 原版参数和调试符号

- `/SYS/DEVELOP/FASM` 和 `/PROGRAMS/FASM.BIN` 共用用户 fork 的原生 fasm2 引擎。支持原版 `[-d ]输入文件,输出文件,目录[,run|dbg]`，保留单路径和 TinyPad 的 `--build`、`--run`、`--debug`。例如在运行框输入 `/sys/develop/fasm -d example.asm,demo.bin,/,dbg`，编译成功后 KolDbg 自动加载 `/demo.dbg`。运行和调试只接受 K64APP01 程序。
- 勾选 Generate debug information 或使用 `-d`，每轮汇编从标签定义处读取实际地址，成功后将最后一轮的具名标签写成 `0x地址 名称` 和 CRLF。保留局部标签前缀和虚拟数据地址，排除赋值常量。输出程序和调试文件分别提交，后者失败时显示独立提示。符号缓冲区为 512 KiB，当前 KolDbg 读取限制为 128 KiB、2044 个文件符号。
- 该入口保留原生图形诊断窗口。FASM 1.73 的预处理器和 fasm2 仍有语法差异，特别是花括号宏。镜像中有 704 条路径、379 份原生产物。第 945 节统计为 211 个同路径、0 个仅同名、32 个未匹配，无法据此推断语言或应用功能的完整度。

## 1034. Life 18.11.20

- `/KOLIBRIOS/DEMOS/LIFE3` 和 `life3` 启动独立的原生 64 位程序。对照 `programs/games/life3/life3.asm`，沿用原版十个工具栏图标、64 级年龄配色、十个时钟节拍一代、四向平移及 1 到 16 倍缩放。最大化和恢复时按客户区尺寸重绘并保留观察中心。
- 运行 `life3 /kolibrios/demos/rpento.lif` 可直接打开已有图样。支持 Life 1.05 多个带符号坐标块、1.06 坐标列表和 Conway B3/S23 的 RLE。按标准将第一行放在 #P 指定的纵坐标，支持 LF、CRLF 和 CR。原版的 CR 会使首行向下偏移一格。调色递归保留两端颜色，避免原版寄存器覆盖影响高龄色值。
- 采用双缓冲稀疏哈希表，活细胞、相邻位置和暂存的死细胞合计最多 89999 个。图样文件上限 16 MiB。导入或演化超限时保留上一次有效状态。运行 `python3 tools/gen-life3.py` 从 C 源码和原版 PNG 再生成汇编及工具栏。
- 镜像读回 706 条路径、380 份原生程序。第 945 节的 243 个原版目标中有 212 个同路径，31 个未匹配。

## 1035. Sokoban

- `soko` 和 `/KOLIBRIOS/GAMES/SOKO/SOKO` 启动原生 64 位移植版。对照 `programs/games/soko/SOKO.ASM` 实现 Sokoban、Sokolor、Sokonex 三种规则，保留原版皮肤、说明和 66 个 LEV 文件。3809 条记录中 3807 条有棋盘，另外两条仅含标题。
- 默认合并六组标准关卡。PgUp、PgDn 翻页，数字 0 到 9 选关，方向键移动，Esc 重开，Home 返回选关，菜单中 Esc 退出。按空格输入相对或绝对路径后回车，也可直接运行 `soko lev/microban.lev`。单文件上限 128 KiB。用 `python3 tools/gen-board-game.py soko` 再生成汇编。
- FAT32 桌面盘扩大到 42 MiB，保留至少 3 MiB 写入空间。Ventoy 镜像读回 708 条路径、381 份程序。243 个原版安装目标中 213 个同路径，30 个未匹配。

## 1036. Solitare V1.6

- `solitare` 和 `/KOLIBRIOS/GAMES/SOLITARE` 运行 Max 的七列纸牌。移植原版发牌、循环翻牌、整列拖放、自动揭牌、归位计分和胜利飞牌。沿用原版字形、花色位置和 12 张人像牌，图案由 [rawpixel.com / Freepik](https://www.freepik.com/) 设计，授权说明见 `user/solitare/License free.txt`。
- 胜利后第 120 帧在客户区绘制重玩与退出对话框，原版另开线程显示对话框。飞牌速度沿用原版取值范围，使用洗牌随机序列。Esc 可直接退出。用 `python3 tools/gen-board-game.py solitare` 再生成汇编。
- Ventoy 镜像读回 710 条路径、382 份程序。243 个原版安装目标中 214 个同路径，29 个未匹配。该统计只衡量打包路径覆盖。

## 1037. CodeMaster 三个应用

三个原版安装路径均在 `/KOLIBRIOS/GAMES/CODEMASTER/`。运行框可使用以下命令，Esc 退出。

- `binary_master` 按键开始，点击二进制位，松开时按红框目标消行计分。每四秒增加一行，P 暂停或恢复，R 重置。消行后同步移动两列，只补一个新目标，避免原版重复刷新末行。
- `hang_programmer` 点击或按键开始，鼠标和键盘都能猜字母。沿用原版 114 个词条、六次错误限制、胜负画面和字母图。用 26 位集合记录已猜字母，洗牌后按顺序循环。
- `kolibri_puzzle` 点击开始，逐格顺时针旋转 8×8 拼图，全部归正后显示通关横幅。通关后点击返回标题。
- `python3 tools/gen-codemaster.py` 从相邻的 32 位源码树读取 BMP 并重新生成三组资源和原生汇编。日常构建只需 fasm2 和已入库的生成文件。应用按固定尺寸解压 zlib 数据，共用原版调色板、遮罩混色和按键处理代码。桌面盘仍为 42 MiB。
- Ventoy 镜像读回 716 条路径、385 份原生程序。243 个原版安装目标中 217 个同路径，26 个未匹配。

## 1038. 21 days

- `21days` 和 `/KOLIBRIOS/GAMES/21DAYS` 启动 Maxim Grishin 的原版俄文游戏。复用原版 C++ 剧情、事件队列、课程、成就、时间回溯和界面排版。100×30 字符控制台按 CP866 绘制，使用原生 64 位窗口、键盘和时钟。
- 主菜单按 1 开始、2 退出。回车翻页，按提示完成教程。M 处理消息，A 查看成就，S 调整速度，U 回到十天前，Esc 打开退出确认。
- `python3 tools/gen-21days.py` 从相邻的 `kolibrios/programs/games/21days` 生成 `core.inc`。构建镜像只需已入库的汇编。转换器补齐 Clang x87 栈寄存器和比较指令写法，保留原版 long double。游戏沿用已有堆分配器，另实现字节字符串及占位符替换。
- 修正空历史排序时的无符号下溢，以及移动开发课程判断后多余分号造成的重复入队。调速改用循环和整数刻度，避免长按时递归耗尽栈，速度范围为每秒 0.1 到 10 个游戏日。
- 镜像读回 718 条路径、386 份原生程序。243 个原版安装目标中 218 个同路径，25 个未匹配。尚未逐条验证五个结局。

## 1039. Checkers

- `checkers` 和 `/KOLIBRIOS/GAMES/CHECKERS` 启动 Andrey Rumyantsev 的俄式跳棋。沿用原版 KolibriOS 默认英文及 `NO_FILES` 配置，保留局内棋谱和分支，不读写外部棋谱。原版控制台参数 `checkers -ssf` 可打开 550×528 的曲面棋盘。
- 默认红方由玩家操作，蓝方由电脑操作。鼠标依次点击起点、落点，或用方向键与回车选格。R、B 分别切换两方控制方式，逗号和句号翻看棋谱，T 旋转，N 新局，Esc 退出。
- 复用原版 C++ 规则、六层搜索、棋盘投影和按钮布局。为连吃搜索留出 128 KiB 栈。修复走法验证的空引用、棋谱复制时的引用计数、电脑在边缘行评估时的数组越界。用 `python3 tools/gen-checkers.py` 从相邻原版源码树及本地头文件重新生成汇编。
- Ventoy 镜像读回 720 条路径、387 份原生程序。243 个原版安装目标中 219 个同路径，24 个未匹配。

## 1040. Klavisha 0.95 和 Fridge

- Klavisha 使用原版字形、标志和演示课。可运行 `klavisha basekurs.kla` 打开俄语基础课程，按 Alt+2 切换俄语，Alt+1 切回英语。支持绝对路径、课程目录内的相对路径、换课、重试、错误和速度统计。文件管理器和 KFAR 都配置了 `.kla` 关联。
- `user/common/packed-file.inc` 抽取自皮肤加载器。Klavisha 可读取普通课件和 KPCK 压缩课件，输入和解压结果各限 512 KiB。镜像保留原版 BASEKURS.KLA 和 SAMPLE.KLA。
- Fridge 使用原版横竖把手 PNG。点击 4×4 棋盘中的把手翻转所在行和列，交点只翻转一次。通关后可重新开始，Esc 退出。
- 游戏中心接入 Klavisha、PigEx 和 Checkers。自定义菜单也能使用原版配置中注释掉的 21 days 路径。Marble Match 3 增加原安装路径。原版清单中 243 个可静态识别的安装目标有 222 个同路径匹配，余下 21 个。此统计只衡量路径覆盖，功能仍需逐项核对。

## 1041. Heliothryx

- 使用 `python3 tools/gen-heliothryx.py` 从原版 C 源码生成 x86-64 游戏逻辑、菜单、纹理和音效，再由 fasm2 汇编。与 Marble Match 3 共用生成器、堆分配、纹理距离计算、输入和数学函数。两处缩放缓冲区按本机 BGRX 每像素 4 字节分配。
- 在游戏中心选择 Heliothryx，或运行 `heliothryx`。默认客户区 640×360。方向键移动，A 射击，Esc 打开暂停菜单。设置中的左右键调整画面倍数，上限由桌面尺寸和原版一位数菜单决定。原版没有外部存档。
- 以每秒 25 帧为目标，将原版 16 kHz 合成音效与循环音乐混合后输出到 48 kHz PCM。当前打包英文版。静态安装目标匹配 223/243，尚余 20 个。

## 1042. Arkanoid Infinite、Invaders 和桌面盘容量

- `tools/gen-arkanoid.py` 将原版汇编的关卡生成、球碰撞、计分、排名和绘图例程转为 use64，像素改用 BGRX。运行 `arkanoid` 后移动鼠标控制挡板，左键发球。四次机会用完后可输入最多八个字符的名字，回车保存，Y 重开，N 或 Esc 退出。五条成绩按原版 60 字节布局保存在 `/SYS/GAMES/ARKANOID.HS`。
- `tools/gen-invaders.py` 从原版提取八组阵型、文字、GIF 和初始榜单。图像用游程编码内嵌，启动时还原。游戏中心或 `invaders` 可启动。左右移动，向上发射，P 暂停和继续，Esc 返回菜单或退出。补齐原版空缺的排名读写，沿用 140 字节格式保存到 `/INVADERS.DAT`。修正原版跳过第二关和飞碟出现条件超出随机数范围的问题。
- 桌面盘按 FAT32 簇数计算文件、长文件名和目录开销，容量从 42 MiB 逐 MiB 增长，至少留出 3 MiB，超过引导器 64 MiB 限制时报错。显式大小和基础盘几何保持不变。本批桌面盘 43 MiB，Ventoy 镜像 91 MiB。原版静态安装路径匹配 225/243，余 18 个。

## 1043. Laser Tank 和 Bomber

- Laser Tank 复用原版 C++ 关卡、碰撞、镜面反射、图像和渲染代码。原版 DATA.LVL 有 48 张 16×16 地图，DATA01.PAK 和 DATA02.PAK 随应用安装。支持鼠标选关、方向键或 WASD 移动、空格发射、Esc 暂停和 R 重试。保留动画延时，输入排队处理。
- Bomber 使用原版英文 Soft landing 汇编、五关地图、位图和五段立体声采样。左右调整音量，上下选关，空格起飞或翻滚，Ctrl 投弹。将原版 32 个声道混合到 48 kHz 双声道 PCM。
- 桌面盘容量随应用和资源增加。媒体、链接器、磁盘性能和虚拟磁盘测试按各自的真实负载计算可写空间。独立数据盘可大于 64 MiB，EFI 引导的 RAM 盘继续执行 64 MiB 限制。

## 1044. Fara、Tanks、Rocket Forces 和 Arcanii

四个原生应用接入游戏中心和原版安装路径。Fara 复用了原图和玩法，排行榜写到同目录的 `FARA.T10`。Tanks 有 16 个关卡入口，第 15 关沿用第 7 关地图。Rocket Forces 支持鼠标瞄准、射击和 F2 重开。Arcanii 带五关资源，支持鼠标和 F2/F3 调速。

四个应用的 QEMU 用例都已通过，包括排行榜重新加载、炮弹碰墙、连续命中和调速。加上 Laser Tank 和 Bomber，原版程序清单中已有 231/243 个路径对应原生程序。此处只统计路径，玩法、硬件及系统调用的完整性需另行验证。

## 1045. 低内存启动和桌面盘扩容

桌面盘预留两份 1024×768 壁纸和额外的 64 KiB，允许先写新文件再替换旧壁纸。数据盘测试按资源和写入量计算容量。KIV、zSea 已在 QEMU 中验证连续替换和恢复。截图和全屏像素缓冲区改用按需映射，任务内嵌画布与默认窗口尺寸一致，内核镜像减少 8,544,256 字节。

UEFI 优先连续分配 RAM 盘。连续空间不足时保留 36 MiB 首段，剩余部分按最多七个 4 MiB 块分配，末块按实际页数分配。BootInfo 仍为 208 字节，标志 0x40 启用保留槽中的物理地址表。内核逐段检查内存类型、边界和重叠并固定页面，块驱动和 RDSAVE 依据逻辑偏移逐段复制。49 MiB 桌面盘已在 128 MiB QEMU 下启动至 K64-FOUNDATION-OK。

## 1046. Almaz、MegaMaze、Phoenix 和进程窗口内存

增加 `/KOLIBRIOS/GAMES/` 下的 ALMAZ、MEGAMAZE 和 PHENIX。Almaz 保留十张地图，末关按实际的十颗宝石解锁，通关后返回第一关。MegaMaze 有 13 种玩法、266 个固定关卡和 BlackBox 随机局，帮助在窗口内显示，大地图会缩小格子。Phoenix 复用原版三关和精灵图，测试用原版 W 快捷键进入胜利界面。

应用路径清单已匹配 234/243，其中游戏 51/52。剩余九条为 Dungeons、C--、TCC、OBJCONV、DGEN、DGEN_OPEN、KTERM、MTLDR 和 MTLD_F32。路径匹配只说明存在对应程序文件。

主窗口像素改为启动进程时按需映射，关闭时释放。启动分配失败则回收已分配的页表。内核镜像降至 28,495,872 字节。128 MiB QEMU 下 RDsave 已逐字节导出 50 MiB 桌面盘。启动测试预置 Docky 配置，以免首次写入改变待比较的盘。打包镜像通过多窗口独立操作、后台运行和分辨率切换测试，最高覆盖 4096×3072。

## 1047. Dungeons、KTerm、OBJCONV 和 TinyCC

Dungeons 安装原地图和纹理，游戏中心接入原图标。AKODE 的射线投影改写为 64 位 C，尚未逐像素比对原版 x87。宿主探针覆盖 80 个观察方向、碰撞、机关、道具、死亡及通关，QEMU 验证初始画面、前进、交互和旋转。游戏目录的 52 个原版安装路径均有原生程序。

KTerm 按原仓库的 [kterm 子模块](https://git.kolibrios.org/b00bl1k/kterm/commit/3490117a33fe7950090ca4efe070bf3e6d2e1333) 0.3.0 移植，使用 ICONS18 图标和原生 COM 编号。COM1 留给诊断，默认 COM2、9600、8n1，设置面板在主窗口内打开。收发记录带时间戳并保留最近 1024 行。QEMU 已验证 16550 和 FTDI 两条路径的收发、换行和重连。

OBJCONV 从原版 27 个 C++ 文件生成，修正 COFF 转 ELF64 时遗漏 RELA 加数的问题。QEMU 覆盖 COFF64 和 ELF64 往返、Mach-O、NASM、静态库、符号和失败保护。TinyCC 0.9.26 复用原 C 前端和 x86-64 后端，新增 K64APP01 链接及启动代码。系统内可编译多个 C 源文件，支持部分标准库和系统调用。外部库链接、完整 libc 及所有原命令行选项还未覆盖。

## 1048. 系统内 C-- 编译和 DGen

`CMM` 与 `TCC` 共享 x86-64 代码生成、链接和启动代码。新前端转换 C-- 的类型、调用约定标记、取址、内存访问、循环和部分对象方法，内嵌窗口、事件、控制台和定时器绑定。支持 `-o` 和 `/OPATH=`。QEMU 已在客体内编译并运行未经修改的 console.c、模板 t.c 和 timers.c。前端目前接受单个源文件，尚不能编译全部 SPHINX C-- 方言及类库。宿主机的 `tools/cmm64.py` 仍用于原有 C-- 应用构建。

DGen 1.33 接入原版 Musashi、CZ80、VDP、YM2612 和 SN76496 组件，支持最大 8 MiB 的未压缩 BIN、GEN、SMD 卡带、单人按键、GST 存档和 SRAM。原版 DGEN_OPEN 使用 wrap_open，64 位同样通过该程序给带空格的参数加引号。QEMU 使用自编测试卡带验证两颗模拟 CPU、图形、手柄、复位和存取档。第二手柄、压缩包和 SDL 设置界面尚未覆盖。组件授权说明见 `user/dgen/COPYING.txt`。

`tools/compare-program-paths.py --unmatched` 统计 241/243 个原路径。余下两项 MTLDR、MTLD_F32 是面向 BIOS 和 32 位内核的引导文件，保留为未匹配项。该清单不涵盖通配安装项、库、驱动或全部带后缀程序，也不评估每个程序的功能完整度。

## 1049. 独立 UEFI 安装

从单一 Ventoy 镜像提取校验过的引导文件，支持 U 盘默认路径和硬盘独立目录。用 [EDK II 的 LoadedImage.h](https://github.com/tianocore/edk2/blob/master/MdePkg/Include/Protocol/LoadedImage.h) 核对后补齐 LoadOptions 字段，汇编时检查 FilePath、LoadOptions、ImageBase 和 ImageSize 偏移。硬盘入口按加载路径选择同卷私有目录，缺少桌面盘时中止，防止与其他安装混用。

QEMU 验证 xHCI U 盘直接启动、硬盘链载、两种模式启动 CHIP-8 及私有目录缺盘拒绝启动。工具不改固件启动项，未在真机验证。操作见 [UEFI 安装](UEFI-INSTALL.md)。

## 1050. 系统内 C-- 数学解释器、数组和集合

在系统内用 CMM 编译运行的原版示例从 3 个扩展到 6 个。新增 math.c、array.c 和 collections.c。前端可识别函数体前的局部声明、前向回调、连写条件和对象方法，缓冲区取址保留 64 位地址。绑定层新增控制台输入、窗口回调、整数和字符串集合、数组及字典。完整 SPHINX 语法和类库仍有缺口。

QEMU 中检查了表达式编辑、除零、退出、BOARDLOG.TXT 的集合输出，以及各写入一万个键后显示的三组查找结果。宿主与系统内编译用例共用 6×9 字体的双倍字号检查，包含原版斜线补点。

## 1051. DGen 双人控制和 IT87 风扇

DGen 支持两套键盘映射，区分扩展键与数字键盘。F4 打开设置，方向键选择，Enter 改键，加减键调音量，F4 保存到 `/SETTINGS/DGENRC`，Esc 取消。QEMU 使用测试卡带验证双人独立输入、按键保存及重新加载。

IT8712F 修订版 8 起和 IT8716F 可读取第 4、5 路风扇计数。保留系统调用已有的分级复制规则，Gmon 检查扩展字段偏移。寄存器模拟和显示探针已通过，仍需对应主板实测。

## 1052. Notes、Appearance 和 DL

- Notes 通过 BoxLib 编辑当前行，支持鼠标拖选、Shift 选择、剪切复制粘贴和 Insert 覆盖。拖选时监听指针移动并检查松键，避免松开后的移动改变选区。QEMU 从镜像的 APP+ 菜单定位 Notes，操作后回读 FAT32 检查文本和窗口位置。
- Appearance 恢复数值调节、两个独立输入框和按钮预览。皮肤与壁纸目录按文件名排序，支持首字母定位和翻页。QEMU 验证控件交互、列表导航和设置保存。
- DL 的 `-i` 后台下载增加 25 秒总时限，避免连续小包反复刷新空闲超时。实时速度按两秒区间计算，`-test` 最后显示全程平均值。宿主模拟时钟验证超时清理和提交保护，QEMU 验证重定向、重名下载、失败回滚和 ZIP 解压。

## 1053. ClipView、Dicty 和 Diff

- ClipView 每行可以用 TEXT 打开 CEdit，用 HEX 把完整记录写到临时盘并打开 HEED。按需建立 `/tmp0/1`，用独占创建避免覆盖前一次导出。超出编辑器容量时回到分页预览。原版手工重置剪贴板锁的功能缺少对应系统接口。
- Dicty 支持拖选、按住边缘滚动、Shift 选择和 Insert 覆写。修饰键与布局取自同一次按键事件。QEMU 验证了英俄查词、窗口缩放、拖选、覆写和 AC97 录音。
- Diff 用 F5 切换上下或左右分屏，F6 显隐行号。两边可以同步横向滚动，修改行内单独标出变化的字符。QEMU 验证了两种布局、末页定位和相同文件提示。

## 1054. 系统内编译桌面示例

系统内 CMM 已覆盖镜像 `/KOLIBRIOS/DEVELOP/C--/EXAMPLES` 中的十个示例，另有模板 t.c。新增 window、rgb、info、menu 和 pigex。窗口示例读取程序目录，RGB 调用 BGR 图像和背景接口，Info 展示当前 ABI 和版本。Menu 与宿主编译器共用菜单定位和参数编码，按子进程编号回收选择结果。PigEx 测试用自制的原生标记程序验证解压和启动链路。测试镜像不含原版 i386 游戏。

TinyCC 的 64 位整数转有符号短整数和字节时，移位距离现在按源寄存器宽度计算，修复了鼠标横坐标混入纵坐标的问题。短系统调用入口会清空 R8、R9，扩展入口 `k64_call6` 传递完整参数。宿主 C-- 画布补上整数倍字体的斜线填充，使用与系统内编译相同的像素检查。

这些示例中包含适配过本机 ABI 的源码。CMM 仍未覆盖完整 SPHINX 方言、类库和所有大型应用，默认构建继续使用宿主工具链。

## 1055. SysMon、BarsCfg 和 TmpDisk

- SysMon 展开时可拖动边框缩放，图表宽度和磁盘行数随窗口调整。切换到紧凑模式保留展开尺寸。窗口位置、尺寸和面板状态写入 `/SETTINGS/APP.INI` 的 `[Sysmon]`，仍可读取旧的 `SYSMON.DAT`。
- BarsCfg 使用原版六张方位图。点击预览立即应用，重新启用 Docky 时恢复之前的停靠边。快捷方式编辑仍用 F2 保存。
- TmpDisk 按 Insert 自动选择首个空闲盘号，Tab 设置 33 至 1024 MiB 的容量，F2 可指定盘号。再次点击选中行打开文件管理器。图形界面卸载 `/tmp0/` 需要 Shift+Delete 后确认。

## 1056. TinyCC 文件流

系统内编译的原生程序可通过 `<stdio.h>` 打开、截断、追加、定位、重命名和删除文件。运行库分块读写，记录文件偏移和卷代次。文件流不做缓冲，按保存的路径访问，外部改名后不能跟随原文件。格式化支持整数和字符串等，尚无浮点格式化。

`ktcc-streams` 在虚拟机内编译并执行 C 程序，检查独占创建、文件末尾定位、追加、错误与 EOF 状态、跨 64 KiB 边界读写。宿主直接核对 FAT32 中的结果和临时文件清理情况。

## 1057. Eolite、Search 与 IconEdit

- Eolite 的 F1 属性框显示单项创建、访问和修改时间。FAT 的访问时间只精确到日期。按 N 复制名称，C 复制完整路径，Ctrl+Enter 在新窗口中打开目录。
- Search 按 F3 选择搜索目录，Tab 切换到结果，Enter 调用 `/SYS/@OPEN` 按关联打开，右键或 F9 在 Files 查看。扫描期间锁定目录选择，当前最多记录 512 条结果和 4096 个目录。
- IconEdit 按 Q 从屏幕实时取样，Esc 取消，Enter 或单击确认。Ctrl+T 用黑、白、桌面左上角和工作区背景预览第二色透明效果。预览不改写导出图像的透明通道。

## 1058. TinyCC 的字符处理和整数转换

生成器直接编入原版 `ktcc/libc.obj` 的字符表、大小写转换、绝对值和随机数代码。字符串查找、分割和内存比较使用 64 位地址，`calloc` 检查乘法溢出。`strtol` 和 `strtoul` 按 64 位 long 处理，支持进制推断、结束指针和溢出检查。新增 `ctype.h` 和 `errno.h`。目前只有整数转换设置 errno。

## 1059. 修复组合键误切换布局

IconEdit 另存为时按 Ctrl+Shift+S 曾让后续文件名变成俄文字母。桌面现在在松开修饰键时才执行 Ctrl+Shift 或双 Shift 的布局切换。期间按下其他键会取消本次切换，应用仍收到快捷键。任务栏测试检查三布局轮换，IconEdit 测试从系统盘读取另存的 `COPY.BMP` 并核对像素。

## 1060. KFM2、Pixie 与 System Panel

- KFM2 右键菜单操作指针所在栏，也可用 Shift+F10 或菜单键打开。支持对已标记项操作和在空白区粘贴。空闲时按目录条目数变化刷新，跳过光盘、截断列表和保留多选的目录。同数量的替换或改名仍需手动刷新。
- Pixie 恢复迷你模式握柄拖动、播放列表滚动条拖动和 PgUp/PgDn。F1 或右键启动独立帮助窗口。拖动范围取自当前桌面工作区。
- System Panel 恢复 KF 字体预览。按原版 `ASSOC.INI` 将 `.kf` 关联到 `/SYS/SYSPANEL`。支持 10 至 21 号英俄样句、16 号字符表、粗体、平滑和彩色显示。目前读取不超过 536576 字节的未压缩 KF。

## 1061. 系统内编译 C-- Notify

在终端运行 `cmm -o /note.bin /kolibrios/develop/c--/misc/notify.c`，然后运行 `/note.bin Hello`。编译器补齐置顶窗口、隐藏按钮、屏幕取样和调色板绘图接口。宿主与系统内编译器共用 `tools/cmm64/screen.h` 的截图和阴影算法。Notify 忽略启动时传来的回车松键事件，点击或按下新按键可提前关闭。

## 1062. 文件管理器空闲刷新与 DL 保存操作

Eolite、KFM2 共用分批目录扫描。每栏每轮最多检查 128 条，比较名称、大小、修改时间和属性。条目总数不变也能发现改名和替换。成功重读后按名称恢复焦点和多选，失败时保留旧列表。跳过光盘及已截断的列表，内容改变但元数据完全相同的文件无法通过目录记录区分。

DL 支持 F2 另存为、F3 选择文件夹和传输中切换自动关闭。完成后显示最终文件名，包括重名时自动添加的编号。可让 Eolite 选中该文件，或由 `/SYS/@OPEN` 按关联打开。

## 1063. KF 字体加载与 FB2 阅读器配置

系统面板和 FB2 Reader 使用 `PROCESS_LOAD_FILE`，由内核解压 KPCK 并返回独立映射，取消固定的图标缓冲区和 256 KiB 字体限制。系统面板可接收长路径。FB2 Reader 从 `/SYS/SETTINGS/FB2READ.INI` 读取 `[Paths]` 的 font 和 `[Colors]` 的 back、text、italic、link、visited。颜色按十进制 RGB 解析，错误项保留默认值。指定字体不可用时回退到 Tahoma。缩放跳过缺失的偶数字号，范围仍为 10 至 20 号。其他 INI 选项尚未接入。

## 1064. WebView 链接操作

中键、Ctrl+单击或 Ctrl+Enter 在新标签中打开链接。Shift+中键、Shift+单击或 Shift+Enter 在新窗口中打开。纯图片链接可通过 Tab 聚焦并自动滚动到可见位置。新窗口和标签复用链接菜单的相对路径及片段解析，拖选文字时不会打开链接。地址栏中的 Ctrl+Enter 仍用于搜索。每个窗口最多五个标签。

## 1065. FB2 Reader 阅读历史

切换书籍、按 Esc 退出或单击窗口关闭按钮时，阅读器把进度写入 `FB2READ.INI` 的 `[Paths] history`，默认路径为 `/SYS/SETTINGS/FB2_HIST.DAT`。空路径禁用持久化。沿用原版文件大小及字节和，并核对解析后的正文长度。再次打开可恢复字号、夜间模式、首行位置、前进后退栈和访问过的链接。

原版用 Oberon 的 XML 节点号和排版坐标。64 位阅读器用正文偏移和链接位图，采用独立的 `FBH1` 记录，每条 608 字节，保留最近 96 本。格式不明、被截断或超容量的文件不覆盖。不同文件的大小、字节和及正文长度都相同时，可能共用一条记录。

## 1066. Notes、ClipView 和 MouseCfg

- Notes 恢复橙色标题栏、关闭按钮、纸叠边框及阴影。普通窗口可从内部标题栏拖动，松开后保存位置，外层系统标题栏仍可用。
- ClipView 根据窗口尺寸调整列表、文本、十六进制及图片预览。最小客户区为 570×200，缩放时保留当前条目，滚轮可翻页。文本预览每行上限为 512 字节。
- 查询 `SYSTEM_POINTER_CONFIG` 的 `POINTER_NUMPAD` 和 `POINTER_WRAP` 时，RAX 返回持久设置，RDX 返回临时服务所属的进程号，无持有者时为零。MouseCfg 定期同步两种状态。关闭驻留助手前复核所属进程和隐藏等待状态。只停止临时助手时保留 INI 配置。

## 1067. Diff 和 Dicty

- Diff 按原版算法向前查找最多 100 行，按连续匹配的行数给候选位置评分，最多计 10 行。支持从两侧插入多行，首处差异在首屏外时自动定位。Insert 或路径旁的按钮打开 Files，Tab 切换输入框。每个文件仍限 128 KiB 和 4096 行，按字节比较，预览限 ASCII。
- Dicty 启动时跟随系统语言，F6 切换英俄界面。粘贴前校验剪贴板类型和修订号，支持 CP866、CP1251、KOI8-R 和 UTF-8 输入。查询限 248 个可表示为 CP866 的单行字符。剪切仅在复制成功后删除选区。

## 1068. 系统内编译 Pipet

- 预装版和系统内 C-- 共用 `user/pipet/pipet.c`，从 `/SYSTEM/ICONS18.RAW` 读取原版吸管图标。系统内运行 `cmm -o /pick.bin /kolibrios/develop/c--/misc/pipet.c` 后执行 `/pick.bin`。
- C-- 增加屏幕采样、单像素绘制、RGB 对象和剪贴板槽接口。剪贴板查询和复制使用同一修订号，避免读取期间槽内容被换掉。编译器区分 RGB 对象和数组，以完整地址传递图像缓冲区。
- QEMU 用 KRuler 的黄黑边界校验 7×7 采样、冻结和选格。再编译第二个程序读取 RGB 和十六进制两条记录，检查长度、类型、编码、拒绝错误长度以及追加和删除。

## 1069. Appearance 文件删除与屏保延时

皮肤和壁纸列表支持 Delete。确认后先切换到默认项，再删除列表中选中的可写文件。若删除失败，默认项保持生效。默认项、只读文件和屏保程序受保护。刷新壁纸列表时保留用户选择的图像模式，避免默认壁纸的平铺方式覆盖自动模式。屏保等待时间可拖动滑块调整，范围为 1 到 90 分钟。

## 1070. Search、BarsCfg、Weather 和 EasyShot

- Search 恢复 BoxLib 滚动条，支持箭头、轨道和滑块拖动。缩放窗口时保留选中项，按列表实际可见行数翻页。结果仍限 512 条，目录仍限 4096 个。
- BarsCfg 按 F6 进入 Panels，可同屏调整任务栏和 Docky 的启停、方位、全宽和常显。切页保留快捷方式草稿，修改面板设置不会提交草稿。64 位版仍以快捷方式编辑器为首页。
- Weather 按城市、UTC 时差和描述调整窗口宽度，范围为 304 到 920 像素。刷新按钮及点击范围一起居中。
- EasyShot 启动时跟随系统语言，F6 切换英俄界面。按钮使用字符显示宽度居中。切换语言不清空保存路径，也不中断定时截图。

## 1071. 系统内 C-- 编译实验程序

- `/KOLIBRIOS/DEVELOP/C--/EXPERIMENTAL` 中的 ARM 指令演示、分配器演示、BrainF*ck、Lisp 和 KernProbe 可用系统内 CMM 直接编译。Lisp 源码为结构体字面量补全类型，宿主构建生成的机器码保持不变。
- 编译器识别 `void main(char *args)` 并传递命令行尾部，自动生成的函数声明保留 static。文件接口支持读取属性、长度和整份文件。控制台增加非阻塞按键查询，保留已读按键和终端分批送入的 UTF-8 字节。
- QEMU 对预装程序和来宾编译产物运行相同用例，覆盖带路径启动、交互输入、循环中止、分配器复用及退出状态。CMM 仍只支持部分 SPHINX 语法和库。

## 1072. SysMon、TmpDisk 和 BirdBench

- SysMon 支持单击列标题或按 F1、F2、F3 按进程名、内存、CPU 排序，F4 恢复槽位顺序。刷新时按 PID 保留选中项，底部显示 PID 和线程数。内核当前最多 11 个进程，最小窗口能显示全部记录，PgUp 和 PgDn 跳到首末行。
- TmpDisk 默认按原版网格列出已挂载卷，使用原版第 51 号图标。上下键移动一格，左右键跨三格，再次单击选中卷会打开 Files。F2 为首个空槽设置容量，F6 切换十槽列表。删除和打开操作都使用实际卷号。
- BirdBench 可按 C 或勾选 Calibration，在 HTML 报告中输出各项实测参考值。仅完整测完 CPU 项目时才输出 CPU 数据库条目。保留原版示例 CPU 分数，未经真机重新校准。

## 1073. 剪贴板块文本和 C-- 接口

- 系统调用 13 增加 `SYSTEM_CLIP_PUSH_BLOCK`（206）。RSI 指向源数据，RDX 为字节数，R10 指定编码。内核保存的块文本类型为 4，在原版 C-- 槽头中对应类型 1，头部与普通文本同为 12 字节。
- `SYSTEM_CLIP_TYPED_SNAPSHOT`（207）沿用 130 的修订号和切片参数，RDX 区分块文本，R9 返回编码。旧的 READ、SLICE 和 SNAPSHOT 会把块文本作为普通文本返回，已有粘贴操作仍可读取相同字节。
- ClipView 将块文本列为 Block，支持文本预览、打开编辑器和导出完整槽头。宿主和系统内 C-- 生成的程序均保留块文本类型。四核原生探针验证过期修订号不改写缓冲区、分段读取及普通读取。

## 1074. Liza、UnImg 和 ImgEdit

- Liza 支持拖动分隔条调整收件箱行数。收件箱和正文分别处理滚动条和滚轮，浏览列表不触发额外的 POP3 下载。
- UnImg 处理 DOS 工具改名后失配的长文件名，回退到 8.3 短名。支持以 0xFFFF 填充的长名，并显示 OEM 字段、每簇字节数和输出目录。该功能只解包镜像内的文件，不改变系统盘 FAT32 格式。
- ImgEdit 启用原版预留的 Crop 工具。选区存储源图坐标，滚动或缩放窗口后仍对应相同像素。裁剪保留透明度，作用于全部帧。导出只保存当前帧，应用后没有撤销操作。

## 1075. TextEdit 和 TE_Syntax

- `t_edit` 补入原版 WIN_CONST 和 VOC_ENG_RUS，共九套 SYN。按需加载不超过 410000 字节的语法表，支持 KPCK。F1 搜索关键字并显示 CP866 释义，可翻页、单击选择并再次单击插入。F5 重读所有标签页的扩展名关联，保留编辑内容和撤销历史。
- `/KOLIBRIOS/UTILS/TEDIT/T_EDIT.INI` 可写。`[Options]` 下的 `syntax_0` 至 `syntax_9` 可指定自定义 SYN 文件名，配对的 `ext_N` 填不带点的扩展名。先检查 `/SETTINGS/TEDIT/`，再查安装目录的 `INFO/`。
- `te_syntax` 从 `INFO/` 选择语法表并还原汇编源文件。F2 保存，F9 调用系统内 FASM 生成 SYN。默认输出 `CUSTOM.ASM` 和 `CUSTOM.SYN`，文件列表上限 128 项。F5 刷新后选中目标表，按 F6 输入扩展名，回车预览，再次回车保存。写入前复查配置文件，保留原换行与无关字段。

## 1076. Kol F Edit 和 meForth

- `kol_f_edit` 复用原版图标、214 字节 CED 记录及三个示例项目。支持窗口、按钮、编辑框、复选框、单选框、文本和矩形，单个项目最多 256 条记录。F5 预览、F6 导出 C--、F7 编辑。原版生成器依赖 32 位指令，64 位版生成可由系统内 CMM 编译的界面和按钮回调框架。旧项目的汇编逻辑需手工移植。系统文件关联可直接打开 CED 和 SYN。
- `meforth` 提供 64 位整数单元、交互解释器、冒号定义、递归和文件嵌套。镜像保留原版 `/SYS/AUTOLOAD.F` 和 `/SYS/LOCALS.F`，启动后修正相对路径重复拼接。从桌面运行，输入 `INCLUDE /SYS/EXAMPLE.F` 和 `new_me` 可体验图形、键盘事件与扬声器。附加到 TERM 时仅支持文本。暂未支持浮点和内嵌汇编词。示例与容量限制见 `user/meforth/README.md`。

## 1077. TinyPy 与 Small C

- `tinypy /kolibrios/develop/tinypy/hello.py` 使用原版 VM 和四个编译器字节码模块。可导入本地源码，支持 sys、math、bitwise、file、random、re、ksys、pygame 和 socket。图形示例、TCP、UDP 与窗口事件使用 K64 原生服务。IPv6 和网络实机回归仍待完成。重建方法见 `user/tinypy/README.md`。
- `scc` 无参数时启动图形工作区，F5 编译，F6 运行。也可以在终端执行 `scc -o /demo.bin /kolibrios/develop/scc/example/example.c`。支持 K&R 函数定义及原示例的启动、结束标记。前端适配后交给系统内的 TinyCC 生成 K64APP01，其他内嵌汇编会报错。

## 1078. FAT32 格式化和 NetSurf 安装

- 原版 `programs/system/format/format.asm` 的 `butFormat` 直接返回。64 位 `format` 可创建新的临时卷，或指定新文件名，例如 `format /disk.img`。镜像可选卷标、簇大小、MBR 分区表。MBR 分区按 1 MiB 对齐，不含引导程序。容量不足以容纳 65525 个数据簇时拒绝创建。写入经过两次确认，Esc 取消时丢弃暂存数据。只支持 FAT32，不改写已有文件或物理磁盘。
- `nsinstall /custom package.zip` 安装本地原生包。无参数时按顺序检查根目录、`/DOWNLOADS` 和 `/TMP0/1/DOWNLOADS` 中的 NETSURF.ZIP。先解包到临时目录，校验可执行文件后再重命名发布，已有目录保持不变。安装完成后手工运行 `netsurf`。镜像不附带 NetSurf 浏览器引擎，未采用原版 32 位下载包。

## 1079. 三维演示和 ZX 键盘

- `3detx60b` 加载原版地图、纹理和八类模型，方向键移动，W/R 改变高度，A 自动旋转，空格暂停。地图边缘循环，树木分布使用固定种子。
- `free3d` 对应原版 0.6，支持 WASD、方向键、鼠标转向和加速，空格释放指针。保留 `free3d04`，两个版本共享投影代码。0.6 最后一张纹理的边界采样改为环绕。
- `keyzxtst` 和 `e80` 共用原版 PC 到 ZX 的按键表。小键盘在首次按下时记录 Num Lock，释放某个组合键时保留其他按键仍占用的触点。
- `python3 -B tools/compare-program-paths.py --fasm-targets` 另查源码目录的简单单行 FASM 规则，发现发行清单未列的程序。名称匹配仍需核对源文件和功能。补充 BUDDHABROT、ENTROPYVIEW、DRV_VIEW 和 COLOR_DIALOG 四个原版命令名。

## 1080. RB 和桌面图标属性

原版右键菜单用 C-- 移植到 `/SYS/RB`。可用 `rb @400,280` 单独打开，或在 `/SETTINGS/ICON.INI` 的 `[desktop]` 下设置 `right_click=rb`，让桌面空白处右键启动 RB。默认保留原有菜单，RB 启动失败时也会回退。图标本身的菜单不受影响。

修复 ICON 读取 KIC2 宽记录时覆盖启动参数页的问题。快照和画布分时使用同一块内存。应用汇编时检查静态虚拟区末端，防止侵入从 `0x1007ef000` 开始的参数页和线程栈。TinyGL 的动态缓冲区也遵守这个上限。

## 1081. SB 播放器和经典 MIXER

`/SYS/MEDIA/SB` 播放 8–96 kHz、8/16 位单声道和立体声 PCM WAV。F3 选择文件，空格控制播放，R 循环，PgUp 和 PgDn 切换最近文件。支持波形、定位和 COM2 红外遥控输入。

`/SYS/MEDIA/MIXER` 提供五组预设。MAIN 控制主音量，WAVE 联动左右声道，CD 通过系统调用 80 的子功能 9 和 10 读写 0–31 级模拟输入。SB16 和可写的 AC97 编解码器支持 CD。[QEMU AC97 模型](https://github.com/qemu/qemu/blob/master/hw/audio/ac97.c#L580-L595) 把该寄存器设为只读，因此该设备和 HDA 上的 CD 控件禁用。MPU4、AUX1、AUX2 沿用原版未实现状态。可写 AC97 路径已用寄存器模型验证，尚待真机验证。

## 1082. TinyPy 随机数和正则表达式

加入 `random` 和 `re`，支持保存和恢复 MT19937 状态、分组捕获和保留匹配结果。正则模式上限为 4096 字节，单次匹配或列表搜索最多执行一千万条解释指令。QEMU 测试覆盖上游数学、随机数和正则用例，以及内嵌零字节和空匹配。ksys、pygame 和 socket 仍待移植。

## 1083. MFAR 双栏文件管理器

`/SYS/MFAR` 采用原版每栏 3 列、每列 18 行的布局，左栏打开 `/SYS`，右栏打开卷根目录 `/`。Tab 切换面板，Ctrl+F3 和 Ctrl+F4 按文件名或扩展名排序。F5 复制、F6 移动或改名、F7 建目录、F8 确认删除。保留 MFAR.DAT 配色。当前为英文界面，每栏最多 8192 条，不覆盖同名目标，仅删除文件和空目录。

## 1084. @CLIP 服务、CLIPTEST 和 TEST2

`/SYS/@CLIP` 在后台保存最多 16 种格式，每种最多 16 MiB，受实际可用内存限制。原版 8 字节消息头和 12 字节客户端缓冲头保持不变。超过单条 IPC 容量时，客户端和服务端用保留字段传递分片偏移，收齐才替换旧数据。`/SYS/CLIPTEST` 在调试板输出结果，`/SYS/TEST2` 可以打开多个实例交换不同格式的数据。

Ctrl+Alt+V 读取格式 1 的 CP866 文本。系统服务 208 仅允许快捷键订阅者向触发时的前台窗口粘贴一次，切换焦点取消投递。文本走普通按键读取接口，控制字符转为空格，系统剪贴板历史仍可用 Ctrl+V 读取。此路径受系统单条剪贴板 8 MiB 上限约束。

## 1085. @RCHER 解包和 PNG 查看

`/SYS/@RCHER` 可从文件选择器打开压缩包，也可在运行窗口输入 `archer N000001/demo.zip` 取第二个成员。支持普通 ZIP、SFX ZIP、TAR、GZIP、TGZ 和裸 DEFLATE。`R` 选择裸流，`Q000006` 跳过前 6 字节，`s` 在解包后保留窗口。原版小写 n、q 后的二进制参数受启动字符串不能包含零字节的限制。

输入和解压数据分别限制为 16 MiB。成功后替换 `/OUT.TXT` 并调用 TinyPad，ZIP 和 GZIP 在写入前核对长度及 CRC。PNG 在内置窗口显示，按 2 的幂采样到 768×576 以内。归档和 PNG 解码分时复用可写内存。加密 ZIP、ZIP64 和拼接 GZIP 尚未支持。

## 1086. BCC32 示例的原生 C++ 回调

`user/bcc_examples` 保留原版 `KolibriOnStart`、`KolibriOnPaint` 和输入回调。Clang 以 freestanding C++17 和 SysV AMD64 调用约定生成汇编，`tools/native_fasm.py` 转成 fasm2 源码。入口复制可写初值，执行构造函数，再进入事件循环。窗口、模板和字体示例在 Run 使用独立命令，保留系统现有的同名程序。

| Run 命令 | 原版示例和依赖 |
| --- | --- |
| `bcc_win`、`bcc_tpl` | 四色按钮改变标题，空白窗口模板 |
| `boxlib_1` | BoxLib 三个编辑框和两个复选框。补齐 init_checkbox2、check_box_draw2、check_box_mouse2 |
| `file_open`、`libimg_1` | 原始 CRLF 文本图、通过 CNV_PNG 解码原版 24 位 RGB 图片 |
| `open_dlg`、`color_dlg` | 通过 PROC_LIB 打开文件、获取保存路径、选择目录或颜色 |
| `bcc_font`、`tinygl_1` | RasterWorks 俄文字体样式、TinyGL 左右键旋转 |

重新生成时执行 `python3 -B user/bcc_examples/generate.py`。初始绘制和事件分发共用 runtime.h 和 dispatch.h，控件通过原生库导入表绑定。这里覆盖上述示例需要的接口。

## 1087. C 示例和二进制时钟

`kolibrios_lib` 按当前桌面尺寸居中显示窗口，Enter 退出。`bcc_hello` 通过 TERM 输出 hello。`binclock` 与 `menuet_clock` 分别移植自 newlib 和 MenuetLibC 示例，共用 BCD 时钟绘制，保留各自的等待方式和标题。原版窗口宽 116 像素，当前窗口管理器最小宽度为 128 像素，系统标题会截短。生成命令为 `python3 -B user/bcc_lib/generate.py`。两套完整 C 运行库仍有差距。

## 1088. SDL 1.2 视频和输入

`user/lib/sdl` 提供 8 位调色板和 32 位软件表面、键盘、鼠标、计时和全屏显示。Run 运行 `sdltest` 打开原版 320×200 黑色窗口，按键退出。`sdltest old` 显示原版全屏 RGB 动画。`sdltest palette` 可用空格轮换调色板，鼠标修改单个色块。生成命令为 `python3 -B user/sdltest/generate.py`。局部更新目前提交整帧，硬件表面使用软件绘制，后续音频支持见第 1090 节。

## 1089. SDL 软件表面和 SDK 位图示例

Run 输入 `testbitmap` 可打开原版 SDK 的 XBM 位图示例。两份 SDK 示例共用位图和绘制逻辑。软件表面增加 1、8、15、16、24、32 位像素读写、调色板、矩形裁剪、颜色键、透明度混合和重叠区域复制。窗口更新按脏矩形修改缓存后提交，全屏仍刷新整帧。生成命令为 `python3 -B user/testbitmap/generate.py`。

## 1090. SDL 回调音频

在包含 SDL.c 时定义 `K64_SDL_AUDIO`，汇编入口包含 `user/lib/sdl/k64.inc` 和 `audio-entry.inc`。SDL_OpenAudio 创建带独立栈的工作线程，默认暂停。SDL_PauseAudio 恢复后通过回调填充数据，按 48 kHz 输出。SDL_LockAudio 和 SDL_UnlockAudio 保护回调共享状态，SDL_CloseAudio 等待线程退出后释放内存。支持 8–48 kHz、单声道或双声道、有符号和无符号 8 位、大小端 16 位采样。

Run 输入 `sdltest audio` 可查看左右声道波形，`sdltest wav /music/test.wav` 循环播放未压缩 PCM WAV。空格暂停或继续，上下键调节应用音量，Esc 退出。SDL_LoadWAV 读取整段 PCM 数据，支持 8 位无符号和 16 位有符号 PCM。未实现完整 SDL_mixer。

## 1091. FLAC 播放器及文件关联

复用原版 dr_flac 0.12.13 头文件，生成原生 `/LIB/DR_FLAC.K64`。打开 .flac 文件或在 Run 执行 `flac /music/song.flac`，可流式播放普通 FLAC 和 Ogg FLAC。F3 选文件，空格暂停或继续，左右键跳转 5 秒，R 循环。仅把 .flac 后缀关联到该播放器，避免把其他 Ogg 编码都交给 FLAC 解码器。[库接口和构建说明](../user/dr_flac/README.md)

## 1092. SDK 控制台示例

`sdkhello` 与 `cpphello` 分别移植自 contrib/sdk/samples 的 C 和 C++ 示例。桌面使用独立控制台，C++ 示例等待按键并切换标题。TERM 中用 `run -c /programs/cpphello.bin` 连接现有控制台，保留终端标题。示例私有头只提供所用的字符串输出和控制台接口。执行 `python3 -B user/sdkhello/generate.py` 更新生成代码。

## 1093. Ogg 音频和 Vorbis 解码库

移植原版 contrib/media/stb_vorbis，新增 `/LIB/STB_VORBIS.K64` 和 `/SYS/MEDIA/VORBIS`。Open 和文件管理器识别 .ogg 与 .oga。播放器按 Ogg 首包识别 Vorbis 或 FLAC，后者复用 DR_FLAC.K64。两种格式共用进度条、跳转、音量和循环控制。当前支持单逻辑流、已知时长且小于 2 GiB 的可定位文件。Opus 暂未支持。

## 1094. UDCLI 和字体转换器

- 原版 libudis86 1.7 的译码表、Intel 和 AT&T 格式化器生成原生 64 位代码。运行 `udcli -64 -s 24 -c 16 /programs/udcli.bin`，结果写入当前目录的 disasm.out。支持 16、32 和 64 位指令数据，输入文件须小于 768 KiB，输出缓冲区为 1 MiB。暂未接入标准输入。
- FONTCONV 保留无参数时在程序目录批量转换两份字形表的行为，补上 contrib/other/font_conv/convert.c 的单文件模式。使用 `fontconv INPUT OUTPUT -0` 转换 5×9 字形，`-1` 转换变宽字形。参数错误、文件读写错误和格式错误分别返回 1、2、3。写入前检查全部 256 个字形。

## 1095. Lua 5.2.0 和 Luac

从原版 contrib/other/lua-5.2.0 生成解释器和字节码编译器，复用 TinyPy 堆和 KTCC 文件流。运行 `lua /kolibrios/develop/lua/calc.lua` 或 `lua /kolibrios/develop/lua/console.lua` 打开随盘示例。可用 `luac -o /out.luac /demo.lua` 编译脚本，再用 `lua /out.luac` 运行。字节码使用当前 64 位解释器的布局，跨架构迁移请带上 Lua 源码。保留 .lua 默认用编辑器打开的原版设置。

## 1096. KPM 本地软件包清单

构建时从 desktop-manifest.json 提取原生 BIN，按宿主文件路径去重。优先使用 /PROGRAMS 命令路径，只有原版安装路径的程序也会收录。索引写入 `/KOLIBRIOS/KPM/PACKAGES.XML`。在 TERM 里运行 `run -c /programs/kpm.bin --list-packages --filter lua` 可查询 Lua 相关条目。支持 `--list-installed` 和 `--verify`，可读取自定义 XML 里的长度与 CRC32 字段。默认索引在所有应用完成汇编后生成，校验程序原生格式、长度和 CRC32，未提供下载、解压和安装功能。

## 1097. EXIF 和 minimp3 动态库

- EXIF 查看器改用 `/LIB/EXIF.K64`。保留原版五个函数名，增加缩略图接口。原生 exif_get_app1 额外接收 JPEG 长度，目录和缩略图引用调用方的原始字节。接口见 user/exif/exif.h。
- 运行 `minimp3 /music/song.mp3` 或按 F3 选文件。播放器与 FLAC、Vorbis 共用窗口、音量和跳转控制，MP3 默认关联保持不变。解码库保留五个原版导出，播放时每 32 帧记录一次文件偏移。当前支持小于 2 GiB、最多 1,048,576 帧且采样率和声道数稳定的 Layer III 文件。

## 1098. FontsLib 和原版字体示例

`font_ex` 同时导入 BoxLib 和 FontsLib。编辑原版俄文样例可实时预览，F2 切换显示 256 个字形。字体库扫描 /SYS/FONTS 下的 KSF 文件，按文件头偏移读满 4096 字节，当前仅支持 8×16 字形。修复 BoxLib 在松开鼠标后移出编辑框时误选文字的问题。多库静态导入表由 tools/native_fasm.py 生成。

## 1099. NNP 分类示例

运行 `nnp_points` 使用原版 2→3→3→2 网络。空格或回车训练 50,000 次，N 重置参数，R 生成新样本，O 打开，S 保存。读取原版模型片段，新文件使用标准 JSON。模型文件保存网络参数，样本和训练计数只在当前会话有效。

## 1100. Buf2D 绘图与体素

`/LIB/BUF2D.K64` 按原版顺序提供 41 个导出。运行 `buf2d` 后用 0 到 8 切换九个示例。第 6、7 页使用原版 vaz2106.vox 和四种朝向。模型描述符包含数据指针与文件长度，绘制前检查节点数量、深度和方向表。原生缓冲区及体素 API 见 user/buf2d/buf2d.h 与 voxel.h。

## 1101. PixLib 和三个 SDK 示例

`/LIB/PIXLIB.K64` 保留 17 个原版导出。支持 ARGB32 缓冲区、六种阴影线、单色画刷、裁剪、重叠复制、透明色和 Alpha 混合。绘制目标为当前窗口客户区，显存请求使用系统内存，尚未接入硬件加速。

运行 `pxdemo1`、`pxdemo2`、`pxdemo3` 查看矩形、画刷和透明贴图。原版第三个示例引用的 donut.dds 未随源码提供。可传入 640×384 的未压缩 ARGB32 DDS，缺少有效文件时现场渲染三维圆环。第三个示例的窗口加宽 16 像素以显示完整标题。

## 1102. TrueType 查看器

原版 stb_truetype 1.02 生成 `/LIB/TRUETYPE.K64`，提供原有九个导出及 free_picture，init_font 增加输入长度参数。运行 `ttfview` 或打开 .ttf 文件。F1、F2 切换 Istok Web 与 Droid Sans Mono，F3 选择文件，方向键上下调整字号，回车重置预览文字。支持 glyf 轮廓和 TTC 中的首个字体，尚无 CFF、复杂文字整形和微调。旧光栅化器仅建议用于可信字体。

## 1103. uFMOD 示例和原生 XM 接口

运行 `ufmini` 播放原版 mini.xm，`ufmod` 播放 BLITZXMK.XM，也可以指定本地 XM 路径。数字 1、2、3 跳至原版预设位置，空格暂停或继续，Tab 展开信息。默认 .xm 关联仍为 Pixie。

`/LIB/UFMOD.K64` 暴露 NORMAL 模式的 11 个函数及下划线别名。使用现有 libxm 处理 XM 1.04 与 XMStrip。插值、混音和效果处理与原 32 位引擎可能有差异。

## 1104. libcrash 原生摘要库

新增 `/LIB/LIBCRASH.K64`，使用 K64LIB02 导出 CRC32、MD5、SHA-224 和 SHA-256 的流式及一次性接口。宿主向量测试覆盖 `123456789`、`abc` 以及分块更新。原版 SHA-1、SHA-2 其他变体、SHA-3、MAC、Poly1305 和 AES 等接口尚未纳入，调用方应检查导出是否存在。

## 1105. KPM 默认清单校验

构建末尾读取已汇编的程序，按文件生成长度和 CRC32。即使文件头及长度正确，KPM 也能报告内容损坏。CRC32 不能验证发布者身份。

## 1106. libGUI 窗口和控件

运行 `libgui_demo`，点击 Start 触发进度条回调。原生库导出 42 个符号，支持控件树、文本、按钮、进度条、滚动条和定时器。QEMU 已验证点击和进度变化，完整滚动容器及所有原版交互尚未核对。

## 1107. libmpg123 音频库

- **32 位做法**：`programs/develop/libraries/libmpg123` 通过 newlib DLL ABI
  链接完整 mpg123 1.15 解码器，并包含 32 位 MMX、3DNow 和 SSE 汇编路径。
- **64 位做法**：`user/libmpg123` 生成 K64LIB03 原生模块，复用已有
  `/LIB/MINIMP3.K64` 的 x86-64 Layer III 解码核心，保留 mpg123 的 feed、
  decode、read、getformat、句柄和错误查询入口。模块使用两个有界句柄及
  16 位有符号 PCM 输出，并在 `desktop-manifest.json` 发布为
  `/LIB/LIBMPG123.K64`。
- **变更理由**：32 位源码依赖 32 位 newlib 的线程局部状态和 DLL 导入约定，
  原有优化汇编不能直接用于 SysV x86-64。复用已验证的 K64 MP3 核心可以
  提供相同的流式解码调用路径，同时保持原生模块的地址空间和依赖契约。
  ID3、equalizer 和 decoder-selection 接口暂未移植。
- **证据文件**：`user/libmpg123/library.c`、`library.asm`、`generate.py`、
  `check.c`、`README.md`；宿主验证使用 `user/minimp3/mono.mp3` 和
  `stereo.mp3`，两组 PCM 均与独立参考解码逐字节匹配。

文件模式增加 mpg123_open、tell、seek 和 length。位置按每声道采样数计算，首次测长和向后跳转需要顺序解码。计数包含编码延迟和尾部填充。

## 1108. ELIZA 对话程序

- **32 位做法**：`programs/games/eliza/eliza.asm` 使用 32 位控制台库、颜色和
  光标例程，按关键词表选择 29 组回复，并通过十页回复轮换避免重复。
- **64 位做法**：`user/eliza` 的生成脚本从原始源自动提取关键词、回复文本和
  轮换表。`eliza.c` 通过 K64 控制台 ABI 实现首匹配、代词反射、退格编辑、
  多轮输入和 `bye` 退出，`eliza.asm` 提供 K64APP01 入口。
- **证据文件**：`user/eliza/generate.py`、`eliza.c`、`eliza.asm`、`check.py`、
  `README.md`。宿主测试覆盖问候、关键词回复、代词替换、分页轮换、输入编辑
  和退出，fasm2 汇编产物为 10.8 KiB。

## 1109. ATTACK 启动路径

原版源码目录名 attack 与标题 ATAKA 对应同一款游戏，详见第 115 节。`/PROGRAMS/ATTACK.BIN` 和 `/SYS/ATTACK` 复用已有图形版 ATAKA，KPM 按构建文件去重。

## 1110. Unicode 控制台示例

新增 `/PROGRAMS/UNICODE.BIN` 和 `/SYS/UNICODE`，原生示例动态打开 `/LIB/UNICODE.K64`，对三组 UTF-8 文本调用 code-point 和 grapheme 计数接口。它保留原版示例的控制台输出和错误关闭路径，使用 K64APP01 与动态库名称解析。

## 1111. PITON 图形版

`piton` 使用原版 C 逻辑与 AZ3/AZ4 字模。空格开始、暂停或继续，方向键转向，Esc 返回标题。修正增长时的尾部保留和生成食物时的占用检查，空位很少时遍历棋盘，满盘结束。

## 1112. HTTP POST 示例

`httppost` 复用原版 HTTP 库示例的会话流程，先 GET 获取 cookie，再发送固定的 form-urlencoded POST，并通过系统通知显示 302 的目标地址。通知不可用或网址超过 120 字节时，结果窗口支持空格翻页和 Esc 退出。原生程序依赖 `/LIB/HTTP.K64`，QEMU 用本地 HTTP peer 验证 cookie、请求头、正文和重定向。

## 1113. Almaz、Blocks 与 Arcanii 应用补全

Almaz 使用原版地图、精灵和关卡逻辑，修正末关完成后回到第一关时地图、敌人和随机种子没有完整复位的问题。Blocks 继续使用 TinyGL 原生实现，窗口拖动后按新尺寸重建颜色、深度缓冲和显示列表，并在内存不足时回退。Arcanii 保持原版五关、鼠标和快捷键流程，安装路径与 K64 产物已接入清单。

## 1114. HTTP POST 与应用回归

HTTP POST 示例在 QEMU 中使用 user-mode virtio 网卡连接本地 HTTP peer，验证 GET cookie、固定 form-urlencoded 正文、302 通知、403 拒绝后不发送 POST 以及长网址分页。ELIZA、PITON、LIBMPG123 和 HTTPPOST 的 QEMU 检查已加入 `tools/check-ci.sh`，测试均以原生 K64 产物为输入。

## 1115. FB2 Reader 与 CNC Editor

FB2 Reader 支持通过配置的浏览器打开 HTTP 和 HTTPS 链接，解码 XML 查询参数，拒绝本地文件和含控制字符的网址。同一目标的链接共享访问状态。QEMU 通过测试浏览器检查收到的参数，覆盖滚轮、缩放定位和重开后的历史记录。浏览器联网能力另行验证。

CNC Editor 的鼠标操作见第 532 节。粘贴将坐标追加到当前段末尾，每段至少保留一个点。新建、打开或关闭前可保存、放弃或取消。定向测试覆盖剪贴板、鼠标定位、取消关闭、PNG 导出与 NC 文件保存后重读。

## 1116. HTTP 库下载示例与 PlasmaEffect

原版 HTTP 库的 GET 和 DEFLATE 示例共享下载界面，分别用 `httpdl` 和 `httpdeflate` 启动。后者发送 `Accept-Encoding: deflate`。两者都可用 URL 和保存路径静默下载。QEMU 验证普通请求不发送压缩协商头、分段解压、无压缩响应及校验失败时保留旧文件。原有网络菜单的 `httpget` 命令保持不变。

`plasmaeffect` 复用原版 JWasm 全屏演示的正弦表，根据逻辑分辨率分块绘制，按键退出。窗口版 `plasma` 保留。QEMU 对照调色板和坐标公式检查两帧及屏幕边缘，并验证退出后恢复桌面。

## 1117. Console15

Console15 复用原版 15-puzzle 的可解布局和移动逻辑，原生版本通过终端输入队列绘制棋盘，方向键、Esc 和部分写入均保留。宿主检查覆盖 10,000 个随机局面、边界移动、胜利输出和退出。

## 1118. MCITIES 与 CNC Control

MCITIES 使用原版 10,716 条城市记录，从 CP866 导入为以 NUL 分隔的 UTF-8 词表。宿主测试覆盖大小写、Ё/ё、接龙、重复城市、玩家轮换、列表、重开及短写。QEMU 通过 TERM 切换俄语键盘，退格修正 Москва 后输入 Абакан，验证两次玩家切换及空行退出。

CNC Control 独立于 CNC Editor，沿用原版轨迹预览和 NC 文件显示。原版尚未实现机床通信。随程序安装 KOLIBRI.NC，支持打开、平移、缩放、适配视口、端口选择及文本剪贴板。QEMU 验证了样例加载、无效路径保留原图和交互操作。

## 1119. Hunter

从原版 inc 表导入 38 张 BGR 位图，以原版 320×200 画布绘制后放大到 640×400。鼠标左键射击，空格暂停，每五次脱靶扣一条命。宿主验证前后景命中、重复目标、换波、加速和结束流程，QEMU 按原始位图检查菜单、暂停、射击计数和生命值。随机序列及结束动画时序与原版有差异。

## 1120. Super Star Trek

引入原版英文版九个 C 模块与 sst.doc，使用 K64 控制台、文件及数学函数。输入 `regular short novice abc` 快速开局。宿主测试覆盖扫描、战斗、帮助、计分、存读档及损坏存档，QEMU 验证开局、命令列表和退出。存档使用带校验的原生结构，仅供此版本使用。

本批在内存中生成 FAT32 并校验通过，共 471 个独立程序、897 个原生程序路径、49 个库路径和 835 个静态导入。路径数包含别名，不能直接用于计算移植完成度。

## 1121. KOX、SQ_GAME、BNC 和静态 Python 示例

KOX 复用原版坐标、八条胜线和 24 条落子规则。SQ_GAME 按原版发行清单安装到 /SYS/GAMES/LIGHTS，4×4 棋盘每次翻转一行和一列，交点只翻一次。现有的 5×5 版本保留在 /PROGRAMS/LIGHTS.BIN。QEMU 验证 KOX 抢中心、拦截、获胜和重开，SQ_GAME 验证整行整列翻转、步数和重开。BNC 的 QEMU 测试根据每轮屏幕上的 B/C 计分推算随机答案，并验证胜利、重开和退出。

PYEXAMPLE 将原版 experimental/python 的两个脚本在构建时转换为 C--，通过原生运行时执行字符串拼接和十六进制转换。宿主检查覆盖无符号整数边界和非法输入。暂不支持动态装载 Python 文件。本批 FAT32 清单校验通过，共 475 个独立程序、904 个程序路径。

## 1122. MIN 和 KFar 压缩包面板

Hot Angles 附带的 MIN 可通过 `min` 或 /SYS/MIN 启动。QEMU 使用两个计算器验证一键最小化、逐个恢复和输入值保留。KFar ZIP 面板支持小键盘 + 和 - 按掩码选择、取消选择，复用普通面板的 UTF-8 编辑、通配符与排除规则。退格返回上级时光标保留在刚离开的目录上。KFar 宿主测试已覆盖隐式子目录、掩码取消和返回定位。

## 1123. Go 窗口示例与分组验证

GOEXAMPLE 保留原版 Go 按钮与绘制逻辑。生成器从 Go 编译器的 AMD64 输出提取无栈分裂函数，fasm2 处理调用、只读字符串重定位和六个 K64 接口。宿主检查覆盖按钮边界和画布裁切，QEMU 验证红条在左右边缘的移动、裁切和退出。此示例不包含通用 Go 运行时。

本批应用的交互检查归入 qemu-desktop，宿主逻辑检查归入 host。内存 FAT32 校验通过，共 477 个独立程序、908 个程序路径、49 个库路径和 835 个静态导入。

## 1124. SYSXTREE、BGITest 与游戏中心

SYSXTREE 支持比例滚动条、滚轮、单击扩展名排序和 F11 路径中间编辑。QEMU 用 38 项长目录检查拖动、轨道和箭头定位。BGITest 修正 CHR 字体编号、字形推进、斜体缩放及旋转取整。宿主检查覆盖 11 个字库和损坏数据，QEMU 验证带字体和缺字体时的帮助页。

Millioneer 用原版 CP866 俄文题库和原生 x86-64 C++ 实现 15 题、三种求助、提款和保底。宿主验证 512 局及异常题库。QEMU 从游戏中心启动 4×4 SQ_GAME、Millioneer 和 StarTrek71，按屏幕题目和打乱的答案选择正确项，验证第二题提款 100。独立 5×5 Lights 仍可从 Run 启动，完整求解通过。

游戏中心 56 项中有 45 项绑定了原生启动路径，尚未逐项验证功能对等。内存 FAT32 校验通过，共 478 个独立程序、910 个程序路径、49 个库路径和 835 个静态导入。本批未运行全量回归。

## 1125. WebView 状态选择器与 Notes 关闭持久化

WebView 选择器新增 lang() 语言继承匹配，以及 disabled、enabled 对 fieldset、legend、optgroup 和 option 的继承判断。表单布局和提交路径共用禁用状态。HTTP 宿主检查覆盖语言回退、嵌套 fieldset、legend 豁免及禁用 option，WebView 组装通过。

Notes 现在为系统关闭、窗口按钮、Esc 和未修改的新笔记本统一执行落盘，窗口位置保存也覆盖拖动结束。已有测试扩展了关闭路径和新文件保存场景。本批使用定向宿主与 QEMU 检查，未运行全量回归。

## 1126. DL 构建边界

DL 的状态机仍保持现有静默模式和自动退出行为。通知接口尚未接入 DL 的最终汇编构建，因此本批保留原有行为，避免源码和生成汇编不一致。

## 1127. Notes 新文件写入修复

Notes 新笔记本改用内核的原子路径写入调用，避免旧的分阶段文件流在 FAT32 上无法创建新目录项。缺失文件会立即初始化为完整的 13 行笔记本，关闭时仍会再次保存。C-- 源码和生成的 core.inc 已同步，定向生成检查通过。完整 QEMU 新文件场景仍待下一次桌面测试确认。

## 1128. 菜单宿主模拟边界

原生菜单在应用启动和透明点击路径会调用进程创建与指针轮询系统调用。宿主 check-events 模拟器已补齐这两个系统调用，进程创建返回失败以继续测试菜单回退，轮询返回释放状态。该修复对应 CI 中 menu-native 的 SIGILL，需在宿主 fasm2 进程清理后重新验证。

## 1129. Mario2 原生移植

Mario2 已加入原生 x86-64 构建、桌面清单和游戏中心。端口保留原版 481x360 客户区、12x9 平台场景、左右移动、上下跳跃、重力碰撞、Esc 和窗口关闭。原版 MARIOALL.BMP 的 150x35 资源与 build_3 的越界偏移不一致，当前使用同色板安全矩形精灵，避免复制原版越界读。宿主检查覆盖场景尺寸、底板、跳跃和重力不变量。fasm2 组装仍待挂起进程清理后执行。

## 1020. Ataka 原生核心

新增 `user/attack`，移植原版 Ataka 的核心玩法到 x86-64 C--。四个角的飞弹按原版位置推进，护盾可在四角切换，命中护盾时恢复生命，未挡住时扣除生命。达到升级阈值后恢复生命并缩短下一轮的间隔。保留 `N` 开始、数字键和方向键切换护盾、Esc 及窗口关闭退出。

原版图像和声音依赖 32 位外部库，当前用安全的矩形与文字绘制替代，避免引入 32 位 ABI。`attack.cmm` 是源文件，`core.inc` 是生成结果。宿主不变量检查位于 `user/attack/check.py`。由于本机 fasm2 进程处于不可中断状态，本节暂未把未组装的 `attack.bin` 接入镜像清单，待组装器恢复后再接入构建和游戏中心入口。

## 1021. Arcanoid 原生核心

新增 `user/arcanoid`，移植原版 Arkanoid 的自包含游戏循环到 x86-64 C--。端口保留挡板、球、砖块、分数、生命和关卡重置规则，使用矩形绘制替代原版 32 位图像库。方向键移动挡板，空格开始，Esc 或关闭按钮退出。`user/arcanoid/check.py` 提供宿主不变量检查。

该端口当前保留为源代码，尚未接入桌面清单。原因与 Ataka 相同，本机 fasm2 进程仍然无法完成组装，不能把未验证的程序路径写入镜像。

## 1022. Nu Pogodi 原生核心

新增 `user/nupogodi`，移植 Nu Pogodi 的核心玩法到 x86-64 C--。狼篮可左右移动，鸡蛋按轨道落下，接住得分，漏接扣除生命。保留 Space 开始、持续动画、Esc 和窗口关闭退出。旧版精灵库暂由矩形绘制替代，宿主检查位于 `user/nupogodi/check.py`。

该应用暂未接入镜像清单，等待 fasm2 恢复后再组装并进行 QEMU 验证。

## 1023. Marble Match 3 原生核心

新增 `user/marblematch3`，移植 8×8 彩色宝石棋盘、方向键交换、横竖三连消除、补充、计分和 `R` 重开到 x86-64 C--。矩形绘制暂代旧版图像库，Esc 和窗口关闭退出。宿主不变量检查位于 `user/marblematch3/check.py`，程序暂未写入镜像清单。

## 1024. Pig Runner 原生核心

新增 `user/pig`，移植平台奔跑、跳跃、障碍碰撞、生命和计分到 x86-64 C--。Space 开始或跳跃，`R` 重开，Esc 和关闭按钮退出。该端口使用矩形绘制，源码和宿主检查已完成，等待组装器恢复后再接入镜像。

## 1025. FindNumbers 原生核心

新增 `user/findnumbers`，移植 9×9 数字棋盘、从 10 到 90 的顺序查找、鼠标按钮命中、重开和完成提示到 x86-64 C--。宿主检查覆盖 81 个格子的按钮编号和查找进度，程序暂未接入镜像清单。

## 1026. Knight's Tour 原生核心

新增 `user/knight`，移植 8×8 棋盘上的标准马步合法性检查、访问标记、重开和完成提示到 x86-64 C--。程序使用鼠标点击棋盘格，宿主检查覆盖马步规则和访问状态，暂未接入镜像清单。

## 1027. Chess 原生棋盘核心

新增 `user/chess`，移植双方棋子初始化、8×8 棋盘、方向键选格、Space 拾取和放置、`R` 重开以及退出处理到 x86-64 C--。当前已加入双方轮流走子、兵、马、象、车、后和王的基本移动规则，以及路径阻挡和同色吃子检查。将军、王车易位、吃过路兵、升变和 AI 仍需继续补齐，程序暂未接入镜像清单。

## 1028. JumpBump 原生核心

新增 `user/jumpbump`，移植平台跳跃、移动障碍、碰撞、得分、Space 开始或跳跃、`R` 重开和退出处理到 x86-64 C--。矩形绘制替代旧版资源，宿主检查已通过，程序暂未接入镜像清单。

## 1029. Solitaire 原生棋盘核心

新增 `user/solitaire`，移植七列牌堆、方向键选列、Space 移牌、`R` 重开和退出处理到 x86-64 C--。当前完成牌堆和交互骨架，完整 Klondike 规则仍需补齐，程序暂未接入镜像清单。

## 1030. LRL 原生关卡核心

新增 `user/lrl`，移植角色移动、跳跃、目标到达、关卡推进、计分、`R` 重开和退出处理到 x86-64 C--。使用自包含矩形关卡绘制，宿主检查覆盖移动和关卡推进，暂未接入镜像清单。

## 1031. use_mb 原生消息框示例

新增 `user/use_mb`，移植原版 `use_mb` 示例的三个按钮和消息显示到 x86-64 C--，去除旧动态库依赖。Esc 和窗口关闭退出，宿主检查覆盖三个按钮入口，程序暂未接入镜像清单。

## 1130. Mario2 CI 接入

Mario2 的场景和运动不变量检查已加入 host CI，验证 12×9 行长度、完整底板、初始位置及跳跃计时器回落。镜像构建入口和游戏中心入口已保持同步。

## 1131. Mario2 组装边界

Mario2 源码和宿主运动检查已保留，但因本机 fasm2 进程处于不可中断状态，暂不把缺少的 mario2.bin 放进桌面清单。这样内存 FAT32 仍可独立构建，待组装器恢复后再接回构建脚本和游戏中心。

---

## 附：待核实事项

1. **32 位引导扇区源文件位置**：`kolibrios/kernel/trunk/build.sh` 引用
   `bootbios.asm`，但该文件不在 trunk 下（仅存在于
   `kernel/branches/*/bootbios.asm`）。trunk 实际引导扇区的构建入口待核实；
   本文 §1.1 关于 16 位入口的表述以 `trunk/bootbios.inc` 为据，不受影响。
2. **32 位自定义 fastcall 的寄存器顺序**：trunk 本地 `proc32.inc` 未定义
   fastcall 宏（内核源码可见 stdcall 用法），其定义应来自 FASM1 工具链
   宏库；确切传参寄存器顺序待核实，本文不作断言。
3. **Rosetta 弃用决策的量化细节**（宿主崩溃次数、执行检查删减计数）：
   来自项目决策记录（任务历史），仓库内仅有定性注释
   （`tests/stage2-mm/check.py` section 7），量化数字以决策记录口径标注。
4. **32 位 runtests.py 在当前宿主的可运行性**：项目环境记录称其依赖
   （pexpect/qemu/PIL/fuse 及旧 Python API）在本机 Python 3.15 下不可用，
   故不作硬门禁；该结论属环境事实，未在本次撰写中重新实测，待核实。

---

*首版撰写于里程碑 553a031（CPU+MM 集成）收口之后；IRQ-v1 章节补录于
其收口审查通过之后（已随提交 983111c 入库）；GUI-G1 章节补录于其收口
审查通过之后（已随提交 7b2c4b7 入库）；IRQ-v2 章节补录于其独立验证与
收口审查通过之后（已随提交 ddad22d 入库）；桌面壳章节补录于其独立
验证与收口审查通过之后（已随提交 2bd897b 入库）；FONT-FIX 字体位序
修复补录于其独立验证（7/7）与收口审查（无阻断、无必改）通过之后
（§7.5 勘误 + §7.10，已随提交 7080025 入库）；FS-v1 章节补录于其
独立验证（6/6）与审查修复复验（8/8，含 214 项交叉复核）通过之后
（§10，已随提交 424fed2 入库）；APP-v1 章节补录于其独立验证
（10/10）与审查修复复验（6/6 大项，任务 142）通过之后（§11，
已随提交 31d342c 入库）。后续
每个里程碑收口时，由变更史官增补对应小节并更新提交锚点表。*

## 1132. Chess 特殊规则继续补齐

Chess 原生核心继续补充了移动状态、兵升变、基础王车易位和吃过路兵。王车易位现在要求王和车都未移动、王位于初始横排、车的类型正确且中间路径为空，并同步移动车。兵的双步移动只在下一回合保留吃过路兵目标，吃子时验证相邻位置确实存在对方兵。到达底线的兵自动升变为后。C-- 源码和 `core.inc` 已重新生成，宿主检查已覆盖这些源码和生成入口不变量。最终 fasm2 组装和 QEMU 验证仍待挂起进程恢复后进行。

## 1133. FindNumbers 宿主检查

为现有原生 FindNumbers 应用补充了独立宿主检查。检查确认 9×9、81 个按钮、501 起始按钮编号、10 到 90 的顺序进度、F2 新局和完成状态都保留，并确认生成核心含有 C-- 入口。该检查不启动 fasm2，也不改变镜像内容。

## 1134. Mine 原生核心宿主检查

为 Minesweeper 原生移植补充宿主检查，覆盖三种难度参数、带边界填充的 8 邻域、首次点击后布雷、旗帜循环、递归展开、失败和胜利状态，以及生成核心入口。检查只读取源码和生成汇编，不触发 fasm2 或镜像重建。

## 1135. Appearance 宿主检查

为 Appearance 设置应用补充静态宿主检查，覆盖皮肤、壁纸和屏保三个页签、INI 设置读写、皮肤安装、目录选择、保存提示、键盘事件及列表容量约束，并确认生成核心包含原生入口。

## 1136. Allocation Demo 宿主检查

为原生分配器演示补充宿主检查，覆盖 23 个大小类、块分配系统调用、释放链、realloc 数据复制、重复回收轮次和 Esc/窗口关闭退出路径，并确认生成核心含有入口。

## 1137. Mousepos 原生诊断检查

Mousepos 已有独立的 x86-64 汇编实现，支持屏幕指针坐标、窗口所有者、局部坐标、像素颜色、方向键固定观察点、Space 恢复跟随以及 Esc 退出。本节补充宿主检查，确认这些系统服务调用和交互文案仍在源码中。没有重复登记未组装的 C-- 版本。

## 1138. 应用路径清单复核

运行 `tools/compare-program-paths.py --unmatched --candidates --fasm-targets` 复核当前桌面清单。结果为 478 个独立应用载荷和 36 个快捷方式目标，应用源路径没有未匹配项。剩余未匹配项只有引导工具 `MTLDR` 和 `MTLD_F32`，它们属于磁盘启动链，不是桌面应用。该结果只证明路径覆盖，不代表每个程序的功能已完成 1:1 复刻。

## 1139. Scientific Calculator 宿主检查

为原生科学计算器补充了源码检查，覆盖四则运算、三角函数、平方根、倒数、常量 π、输入长度限制、除零/定义域/范围错误，以及键盘和窗口轮询路径。检查确认计算器继续使用 64 位原生系统调用和 `math.inc`，没有重新引入 32 位 ABI。

## 1140. Checkers 原生核心检查

为原版 Checkers 的 x86-64 原生入口补充宿主检查。检查确认长参数进程入口、独立搜索栈、客户区指针轮询、退出系统调用、C++ 核心汇编接入和 CP866 字体资源都保留。它不替代棋局逐步对照，但能防止构建入口退回 32 位或丢失搜索核心。

## 1141. Solitaire 库存数组越界修复

Solitaire 原生核心的库存和废牌数组原先误设为 24 项，但完整牌局会写入最多 52 张牌。现已统一扩展为 52 项，覆盖初始化、库存取牌和废牌回收路径，并重新生成 `core.inc`。宿主检查同步确认数组容量，避免在 QEMU 中出现越界破坏桌面状态。

## 1142. Solitaire 暗牌状态

Solitaire 现在保留七列 Klondike 的暗牌状态。初始发牌只有每列顶牌正面可见，暗牌绘制为牌背且不能被选取。移动或收走顶牌后，下一张牌自动翻开。库存初始化也改为直接填充完整的 52 张牌数组，并同步重新生成核心汇编。

## 1143. FindNumbers 首格按钮修复

FindNumbers 的按钮编号从 500 开始，但点击判断原先使用严格大于 500，导致第一个数字永远无法点击。现已改为包含 500 的范围判断，重新生成核心并同步宿主检查。

## 1144. Knight's Tour 八方向马步

Knight's Tour 原生应用原先只把四个方向键映射到四种马步，另外四种方向无法操作。现在保留原有方向键，并用 Q、E、Z、C 补齐其余四种马步，重新生成核心和宿主检查。

## 1145. Chess 王安全检查

Chess 现在禁止直接吃掉对方王，并在每次走子后定位己方王，使用独立攻击检测检查兵、马、象、车、后和王的攻击范围。若走子会让己方王处于攻击中，走子被拒绝。吃过路兵的临时移除也会纳入安全检查。核心已重新生成，宿主检查通过。

## 1146. Chess 王车易位穿越攻击格

王车易位现在除了检查最终位置，还会检查王移动经过的中间格。王处于将军或穿过被攻击格时，王车易位会被拒绝。核心已重新生成，宿主检查通过。

## 1147. Solitaire 废牌移动一致性

修复 Solitaire 中将废牌顶牌移动到 tableau 或 foundation 后，`waste_count` 未同步减少的问题。该状态会导致废牌仍被回收逻辑重复看到，可能产生重复牌或错误的库存容量。现在只要来源是废牌且移动成功，就立即递减废牌计数，保持 `waste`、`waste_count` 和回收路径一致。核心已重新生成，宿主检查通过。

## 1148. Flood-it 宿主检查

为原生 Flood-it 应用补充独立宿主检查。检查覆盖 28×28 最大棋盘容量、大小切换后的棋盘和步数计算、六色随机填充、连通区域标记、胜负状态、F1/F2/Esc 键盘路径以及生成核心入口。该检查只读取源码和生成汇编，不启动 fasm2 或重建镜像。

## 1149. Memory Blocks 宿主检查

为 Memory Blocks 原生应用补充宿主检查。检查覆盖 6×10 牌面容量、成对发牌、随机空位分配、两张暂存牌状态、重复点击保护、F2/Esc 路径、鼠标区域边界和资源文件存在性，并确认 C-- 生成核心已接入现有 x86-64 入口。

## 1150. The Bus 宿主检查

为 The Bus 原生应用补充宿主检查。检查覆盖三张 PNG 资源、道路和精灵解码、障碍物类型范围、碰撞扣命、关卡升级、暂停、菜单导航、左右和空格控制、Esc 返回及窗口关闭路径，并确认生成核心已接入 x86-64 图片解码入口。

## 1151. The Bus 碰撞高度修复

The Bus 碰撞检测原先将公交车底部边界写成 `bus_y+don_h`，导致短障碍物只能检测到公交车上部，穿过下半部时可能漏判。现改为使用公交车精灵的固定高度 88 像素，并重新生成核心和宿主检查。

## 1152. Attack 生命条宽度修复

Attack 的生命值可在成功拦截时累积到升级阈值 297。原生命条直接使用 `health*W/24` 作为宽度，生命值超过 24 后会写出 300 像素窗口。现将生命条宽度限制在窗口宽度内，保留升级数值逻辑并重新生成核心，宿主检查同步增加该不变量。

## 1153. Nu Pogodi 分数显示

Nu Pogodi 核心已经维护分数，但画面原先只显示标题和生命图标，玩家无法看到得分。现增加 Score 文本和当前分数绘制，并重新生成核心和更新宿主检查。

## 1154. Pig Runner 碰撞和状态显示

Pig Runner 的敌人宽度为 20 像素，原碰撞条件使用 `enemy>25`，会漏掉敌人左边缘与角色重叠的情况。现改为矩形边界判断 `enemy+20>35`，并显示已有的分数和生命数，重新生成核心和更新宿主检查。

## 1155. JumpBump 分数显示

JumpBump 核心已有分数累加和重启逻辑，但界面没有显示分数。现增加 Score 文本和当前分数绘制，重新生成核心并同步宿主检查。

## 1156. Marble Match 3 分数显示

Marble Match 3 已维护消除分数，但原窗口没有显示当前得分。现增加 Score 文本和分数绘制，重新生成核心并更新宿主检查。

## 1157. Mario2 持续运动事件循环

Mario2 原先使用无限等待事件，只有键盘事件到达时才调用 `advance_mario`，导致松开按键后重力和自动移动停止。现改用 1 tick 超时事件循环，每轮都推进角色并重绘，同时保留窗口重绘、关闭和键盘处理。核心已重新生成，宿主检查通过。

## 1158. Marble Match 3 连线清除一致性

Marble Match 3 原先只在每条方向上直接清除三个格子，四连和横竖交叉时会重复计数，分数与棋盘状态不一致。现增加独立标记数组，先收集所有长度至少为三的横向和纵向连续组，再统一清除每个格子一次并按实际清除数量计分。核心和宿主检查已更新。

## 1159. Taskbar 图标配置边界

Taskbar 的 `ReadIcon` 回调原先没有限制配置文件中的图标数量，超过 256 项后会写出 `icon_names` 和 `icon_ids` 数组。现与快捷方式列表保持一致，在写入前拒绝超出容量的条目，并增加宿主检查和重新生成核心。

## 1160. JumpBump 障碍物重复计分

JumpBump 原先只要障碍物位于角色附近就会每帧重新触发跳跃和加分，单个障碍物可能产生多次得分。现改为检查角色下落或站立状态，以及角色脚底与障碍物顶部的实际重叠，只在有效落点触发一次。

## 1161. Driver Installer 配置边界

Driver Installer 的驱动目录回调原先先递增条目计数，再检查 128 项上限，第 129 个节会越界写入 `ini_sections`。现改为写入前检查容量。驱动包图标解析也增加 8 字节数字缓冲区的边界限制，避免异常配置读取越界。核心、宿主检查和文档已更新。

## 1162. unimg 参数缓冲区边界

unimg 的命令行解析原先没有限制写入 `args[4096]` 的累计长度，超长参数可能覆盖镜像解析状态。现对每个写入字符执行容量检查，保留原有引号和参数数量处理，并增加宿主检查和重新生成核心。

## 1163. Appearance 文件名扩展名截断

Appearance 列表使用 `strrchr` 返回的扩展名偏移量生成显示名称，原代码把 `extension-1` 位置置零，导致文件名主体最后一个字符被错误删除。现改为在扩展名点的偏移处截断，并增加宿主检查和重新生成核心。

## 1164. BrainFuck 宿主检查

为 BrainFuck 原生解释器补充宿主检查。检查覆盖 30000 字节磁带、括号跳转表、未匹配括号错误、磁带左右边界、键盘中止、窗口关闭和生成核心入口。该检查不启动 fasm2，只验证源码和已生成核心。

## 1165. System Panel 数值配置溢出

System Panel 的 `number()` 原先在比较上限前执行十进制乘法，超长数字可能先发生整数溢出，再绕过窗口尺寸或图标编号检查。现改为乘法前使用 `(high-digit)/10` 进行边界判断，并增加宿主检查和重新生成核心。

## 1166. Pixie 文件名槽位边界

Pixie 的音频目录列表使用固定的 `NAME_BYTES` 槽位保存文件名，原 `AddEntry` 没有在复制前检查名称长度。现统一拒绝长度达到槽位容量的名称，避免目录中的异常长文件名覆盖相邻条目，并增加宿主检查和重新生成核心。

## 1167. ACPI 安装器宿主检查

为 ACPI/APIC 路由导出器补充宿主检查。检查覆盖 PCI 资源系统调用、BDF 游标递进、资源记录布局、GSI 路由筛选、结束标记、设备文件写入和生成核心入口，确保真实硬件驱动适配入口保持 x86-64 约定。

## 1168. KolibriN10 主题安装器宿主检查

为主题安装器补充宿主检查。检查覆盖图标、Docky、壁纸和任务栏依赖预检，三个配置文件的原子写入，KTB1 顶部任务栏状态持久化，以及图标、Docky 和 KIV 的重启流程，确认生成核心仍使用原生入口。

## 1169. MFAR 文件管理器宿主检查

为 MFAR 原生文件管理器补充宿主检查。检查覆盖 8192 项列表上限、4096 字节路径边界、目录读取记录长度校验、非法文件名过滤、面板排序和路径拼接保护，并确认生成核心已接入 x86-64 入口。

## 1170. Kol F Edit 宿主检查

为 Kol F Edit 原生窗体设计器补充宿主检查。检查覆盖对象数量、按钮 ID 范围、生成源码容量、项目路径长度、编辑框裁剪和生成核心入口，避免设计器输出超出 64 位应用载荷约束。

## 1171. FAT32 格式化器块缓冲复用修复

FAT32 格式化器原先在写过根目录卷标的 chunk 后复用同一块缓冲区，导致卷标数据可能被重复写入后续数据区。现每次写入前都清零整个 chunk，再按位置生成引导扇区、FSInfo、FAT 和卷标元数据，避免新镜像被污染。核心、宿主检查和文档已更新。

## 1172. BarsCfg 宿主检查

为 BarsCfg 任务栏和 Docky 配置应用补充宿主检查。检查覆盖 16 个快捷方式上限、面板记录布局、选择索引边界、路径对话框复制长度、删除移动和生成核心入口，确保面板配置不会破坏 64 位桌面状态。

## 1173. Just Clicks 宿主检查

为 Just Clicks 原生游戏补充宿主检查。检查覆盖 9/12/16 级棋盘、16×16 最大矩阵、连通区域标记、单块点击保护、重力整理、无可消除状态、F2 新局和生成核心入口。

## 1174. Diff 宿主检查

为原生 Diff 文本比较器补充宿主检查。检查覆盖 128 KiB 文件限制、4096 字节路径、4096 行限制、差异数组容量、嵌入零字节比较和双文件参数解析，确认生成核心保持 x86-64 入口。

## 1175. Lisp 十六进制转义修复

Lisp 解释器的字符串转义解析原先将十进制数字字符转换为 `'9'-c`，导致 `\\x10` 等转义产生错误字节。现改为标准的 `c-'0'`，并增加宿主检查覆盖十六进制转义、会话内存上限、括号嵌套和输入长度限制。

## 1176. meForth 单词名边界

meForth 启动阶段通过 `named()` 查找预定义单词。原实现复制名称时没有限制长度，异常名称会写出 `token` 的 48 字节槽位并破坏解释器状态。现限制名称长度为 `MaxName`，遇到超长名称时设置错误并停止启动流程。

## 1177. Search 路径缓存边界

Search 的递归扫描器将结果路径保存在 64 KiB 的分块缓存中。现对单次保存长度增加显式上限检查，避免未来路径常量调整或异常目录项导致分块写越界，并补充宿主检查覆盖目录数量、结果数量、取消操作、窗口入口和生成核心入口。

## 1178. MouseCfg 宿主覆盖

为 Mouse Configuration 增加宿主检查。检查覆盖设置索引、SYSTEM.INI 缓冲区、配置保存、临时鼠标服务生命周期、点击区域保护和原生入口，确保 64 位鼠标配置工具与新的指针服务接口保持一致。

## 1179. ClipView 宿主覆盖

为 ClipView 增加宿主检查。检查覆盖剪贴板分页、16 KiB 分块读取、文本列宽、图像大小校验和原生入口，确保大窗口与异常剪贴板数据不会越过 64 位查看器缓冲区。

## 1180. 新增应用检查接入 CI

Search、MouseCfg 和 ClipView 的宿主检查已接入 `tools/check-ci.sh host`。CI 现在会在不启动 QEMU 的阶段验证这三个应用的容量限制、系统接口约定和原生入口，避免检查脚本存在却没有进入持续集成流程。

## 1181. WebView 历史记录容量保护

WebView 的历史记录集合在扩容时原先直接将容量翻倍，极端输入可能造成有符号整数溢出并传入错误的分配大小。现对请求数量、翻倍结果和单条记录总量增加上限检查，并重新生成核心。新增检查覆盖历史记录扩容、HTML 截断保护和原生入口，已接入宿主 CI。

## 1182. System Monitor 计数器回退保护

System Monitor 的 CPU 采样现在处理计数器回退和空闲计数超过预算的情况，避免无符号减法把短暂的计数器异常显示成满载。核心已重新生成，宿主检查覆盖 CPU 计数器、窗口画布扩容和原生入口，并接入宿主 CI。

## 1183. TmpDisk 命令尺寸溢出保护

TmpDisk 的控制台参数解析原先先执行整数乘法，再判断是否超过 1024 MiB。超长数字可能溢出后绕过限制。现改为乘法前检查 `(1024-digit)/10`，并重新生成核心。新增宿主检查覆盖槽位、尺寸限制和原生入口，已接入宿主 CI。

## 1184. meForth 原生核心重生成

meForth 的生成入口是 `meforth.cmm`，它负责提供控制台实现后再包含 `forth.cmm`。现使用正确入口重新生成 `core.inc`，并保留单词名边界、数据空间、调用栈和源码嵌套限制。新增宿主检查已接入 CI，避免以后误把内部实现文件直接作为应用入口生成。

## 1185. DL 下载器宿主检查

为原生下载器加入宿主检查。检查覆盖 URL 和目标路径参数边界、超时中止、文件名冲突重试、提交阶段竞争处理以及原生入口，确认下载器的 64 位路径和通知桥接没有被后续改动破坏。

## 1186. OSUpdate 校验文件长度

OSUpdate 在读取 `.sha256` 文件前现在先检查文件长度至少包含 64 位十六进制摘要和分隔字符，避免短文件让未初始化缓冲区参与校验。核心已重新生成，新增宿主检查覆盖校验文件、EFI/FAT32 镜像签名和原生入口，并接入宿主 CI。

## 1187. IconEdit 宿主检查

为 IconEdit 增加宿主检查。检查覆盖 256×256 图标限制、剪贴板图像尺寸和 BGR 数据长度、导出文件编号上限以及原生入口，确认选择、裁剪和导出路径符合 64 位图像对象布局。

## 1188. Liza 邮件解析宿主检查

为 Liza 增加宿主检查。检查覆盖 EML 文件大小、MIME 解码容量、multipart 嵌套深度、boundary 长度和原生入口，确保邮件查看器在 64 位地址空间下不会因恶意邮件结构越过固定记录缓冲区。

## 1189. Notes 文件错误保护

Notes 原先把所有非溢出负错误都当作新文件处理，权限或 I/O 失败可能覆盖已有笔记。现只对文件不存在和零字节文件执行创建流程，其余读取错误保持只读无效状态，避免破坏原文件。核心已重新生成，新增宿主检查已接入 CI。

## 1190. SCC 编译器宿主检查

为 Small-C 工作台加入宿主检查。检查覆盖源码、翻译缓冲区、声明区、临时源文件和命令行长度限制，确认 64 位编译器不会把旧式 `#asm` 内容或超长路径直接传给原生装载器。

## 1191. BirdBench 指标注册保护

BirdBench 的指标注册现在限制在固定的 17 个槽位内，并在参考值为零时避免除零。核心已重新生成，新增宿主检查验证 CPU、GPU、磁盘测试数量、零参考值处理和原生入口，并接入宿主 CI。

## 1192. Reshare 共享区域尺寸校验

Reshare 创建图标和复选框共享区域后现在验证内核返回的实际字节数，尺寸不符时立即关闭区域并终止发布，避免把固定资源写入较小映射。核心已重新生成，新增宿主检查覆盖资源数量、元数据就绪标记、区域关闭和原生入口，并接入宿主 CI。

## 1193. Dicty 原生边界保护

Dicty 的换行结果和语音缓冲区现在限制在固定数组范围内，避免异常长翻译覆盖行索引或语音文本。新增宿主检查覆盖行数组、语音文本、剪贴板转换和原生入口。

## 1194. ARM、Quark、RB、KernelProbe 和 SDK 示例检查

为 ARM 模拟器、Quark 文本查看器、RB 菜单、KernelProbe 以及 C/C++ SDK 示例补充宿主检查，并接入 `tools/check-ci.sh host`。检查覆盖指令和内存边界、文件与查询长度、菜单导航和窗口尺寸、系统调用回退，以及 C/C++ 生成入口和 ABI 桥接。

## 1195. 实验应用和格式化工具检查

为 BrainFuck、分配器示例和 FAT32 格式化工具补充宿主检查，并接入宿主 CI。检查覆盖 BrainFuck 跳转表与磁带边界、分配器的大小限制和重分配复制，以及格式化工具的 FAT32 几何参数、临时卷大小和原生入口。

## 1196. 菜单焦点丢失回放

原生 MENU.DAT 回放测试现在把 `0xff` 输入正确映射为 `EVENT_FOCUS_LOST`，与桌面事件 ABI 一致。测试重新覆盖菜单裁剪、透明区域点击、Escape 退出和焦点丢失路径。

## 1197. C-- 应用核心同步

重新运行无组装的 C-- 应用生成流程。除 KolibriN10 安装器核心因生成器输出变化而刷新外，其余已移植应用核心均保持不变。该流程没有启动 fasm2 组装、镜像构建或 QEMU。

## 1198. 全量 fasm2 组装和 Ventoy 镜像

全量运行 `./build_fasm2.sh --no-image` 成功完成所有应用、库、驱动、UEFI 启动器和内核的 fasm2 组装。随后使用 `tools/build-ventoy-image.py` 生成 `build/fasm2/KolibriOS64.img`，镜像大小约 91 MiB。

## 1199. QEMU UEFI 启动核验

使用生成的 Ventoy 镜像、EDK II x86-64 固件和 2 个虚拟 CPU 直接启动 QEMU。串口依次报告 `K64-BOOT-OK`、`K64-GUI-OK`、`K64-INPUT-OK`、`K64-DESKTOP-OK`、`K64-FS-OK`、`K64-APP-OK`、`K64-SMP-APP-OK` 以及 `K64-FOUNDATION-OK`。本轮确认了 UEFI 启动、桌面、输入、FAT32、应用装载和双核 SMP 路径。

## 1200. 回归夹具阶段和构建清理

宿主回归已通过应用宿主检查、菜单、GUI、CPU、USB、音频、网络库、块设备、输入、IRQ、MM、FS 和 FSYS 阶段。剩余应用生命周期突变夹具会为每个变体重新组装内核，本轮因构建时间过长主动停止，不能据此宣称完整宿主回归全部通过。已删除 `build/ci`、一次性 `build/user-*` 和其他可再生中间目录，仅保留 `build/fasm2` 和 `build/fs-v1` 的启动与 FAT32 镜像。

## 1201. 游戏中心入口和国际象棋规则

游戏中心 56 个条目中，49 个能解析到原生程序。新增 JumpBump、LRL、Knight 和 Chess 四个入口。JumpBump 和 LRL 仍是简化版本。MarbleMatch 保留复用上游源码的 MARBLE.BIN，另提供 MARBLEMATCH3.BIN。FindNumbers、Solitaire、Arcanoid Mini 和 NuPogodi 也可从 /PROGRAMS 启动。

Chess 修正初始摆位及长易位路径，支持鼠标选子、取消、将军、将死与逼和提示。兵自动升后。Knight 可点击蓝色格子走马。宿主机执行 Chess 规则，检查开局 20 种走法、两回合将死、吃过路兵、易位、逼和和升后。

本批同步修复 DL 通知缓冲区覆盖和保存路径显示、Sysmon 窄屏布局和计数回退、RB 菜单工作区采样。以现有桌面盘为底，在临时 FAT32 盘中逐字节读回 26 个路径，检查了游戏中心 49 个目标的 K64APP01 文件头。未更新发布镜像，未验证本批 QEMU 交互。

## 1202. TinyPy 的 ksys 图形接口

按原版 std_modules/ksys 注册 10 个函数，覆盖调试板、系统配色、窗口、按钮、文字和输入。桌面“运行”中输入 `/programs/tinypy.bin --gui /kolibrios/develop/tinypy/clicker.py` 可启动上游示例。图形脚本直接拥有窗口，普通脚本仍由 TERM 承载。窗口装饰由桌面决定，绘制直接更新客户区，未模拟原版全部样式和绘制批处理。

使用已有桌面盘快照和本批 TinyPy 生成临时 FAT32 测试盘。QEMU 的 check-tinypy.py 已验证示例计数 0、1、2 和窗口关闭，终端脚本的数学、随机数、正则、参数、异常和文件读写检查通过。按键字典与调试板输出尚未单独断言。未更新发布镜像。

## 1203. TinyPy pygame 与图形示例

TinyPy 现在提供原版 `pygame` 模块的 64 位原生子集。`pygame.init()`、`display.set_mode`、`display.flip`、`display.update`、`Surface.set_at`、`event.get`、`mouse.get_pos` 和 `time.get_ticks` 使用 K64 的窗口、BLIT、事件和单调时间服务。画布使用连续的 BGRX 缓冲，局部更新会裁剪到画布边界，像素坐标支持浮点输入并按整数截断。键盘事件映射为 SDL1 常量，鼠标按钮和窗口关闭事件也会转换为原版字典格式。

随盘安装原版 `julia.py`、`vines.py` 和 `asteroid.py` 示例。Julia 和 Vines 以 `--gui` 启动后分别验证了分形绘制、逐段刷新、鼠标事件、方向键事件和关闭窗口。TinyPy 分词器增加了科学计数法扫描，保留十六进制字面量行为，因此 Vines 的 `1e-4` 条件与上游源码一致。

专项命令如下：

```sh
python3 tests/stage2-desktop/check-tinypy.py --bin-dir build/fasm2
```

TinyPy 的 QEMU 专项通过，包括 Clicker、pygame、Julia、Vines、TCP 和 UDP 回环、脚本编译、导入、异常和文件操作。本次没有重建发布镜像，也没有运行全量内核回归。

## 1204. Sysmon 资源显示和配置兼容

对照原版 `programs/cmm/sysmon/sysmon.c` 和 `lib/gui/sensor.h`，恢复内存和磁盘已用比例的蓝色进度条、居中百分比和 CPU、内存、磁盘图标，修正可见磁盘数量。图标靠右放置以保留已有文字位置，资源不可用时显示纯文本。配置沿用原版 INI 写入，仅在缺少配置时读取旧的 `/SETTINGS/SYSMON.DAT`。单应用组装及 36 组比例检查通过。

## 1205. TinyPy socket 模块

TinyPy 已接入原版 `socket` 模块的 IPv4 TCP 子集。`socket.socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)` 返回带有 `connect`、`send`、`recv`、`status` 和 `close` 方法的对象，底层使用 K64 独立 TCP 流服务，避免复用下载器的进程默认连接。发送和接收保留短写入及二进制字符串语义，IPv4 文本地址在进入系统调用前校验四个十进制字节。IPv6 仍待继续补齐，当前没有在无网络设备的 QEMU 中宣称联网回归通过。

socket 现在还支持 `SOCK_DGRAM` 的独立 UDP 端点、`sendto`、`recv` 和 `close`，以及 TCP `bind`、`listen` 和非阻塞 `accept`。UDP 的句柄通过额外的 64 位系统调用网关传入 R9，避免截断 K64 的网络 ABI。

## 1206. TinyPy 专项夹具使用桌面镜像快照

独立运行时从 `build/fs-v1/disk-desktop.img` 提取 FAT32 快照，按桌面清单覆盖 TinyPy 程序和示例。指定 `K64_TEST_DESKTOP_MANIFEST` 时直接使用套件固定的快照。清理无关应用中间文件后可以单独运行此测试。

## 1207. TinyPy 导入和本机网络回环

上游编码器将属性节点的点号当成模块名，导致 `import pygame.locals` 试图读取 `..py`。启动脚本在编译时将该导入绑定到已注册的 pygame 父模块，为脚本和导入模块提供指向自身的 `__dict__`。专项同时验证了 `from pygame.locals import K_UP`。

修正 IPv4 解析重复消耗参数、TCP 状态和关闭时的 R10 传参，以及接收数据引用已释放内存的问题。使用内核事件等待 TCP 连接、监听和接收，UDP 支持连接指定对端及直接发送。QEMU 临时盘中已验证 127.0.0.1 上双端 TCP 和 UDP 传送带零字节的字符串。尚未验证外部联网或 IPv6。

## 1208. DL 重定向和失败重试

C-- 下载器在第 5 次重定向时报告 Too many redirects。失败后点击地址可继续编辑，重试清除旧错误，同一原因再次失败会重新通知。已通过单程序组装和宿主定向检查。

## 1209. KTCC 标准库排序和二分查找

原版 KTCC 的 qsort 使用全局比较器及 int 宽度。64 位运行库采用原地堆排序，比较器和 size_t 宽度保存在当前调用栈内，支持回调中嵌套排序。新增 bsearch，并在 stdlib.h 声明两项接口。

生成器检查通过。宿主额外检查了 0 至 257 个三字节记录的排序、嵌套回调、首尾保护和查找。QEMU 使用临时桌面盘，在系统内以新 TCC 编译 ktcc-streams.c 并执行，64 位整数、重复值、命中、未命中、空数组和原有文件流断言通过。未更新发布镜像。

## 1210. KTCC 运行库与原版 C 驱动示例

新增 SysV x86-64 可变参数头文件、printf 系列包装、sscanf/vsscanf、单字节 ungetc 和 fgetpos/fsetpos。扫描支持整数、指针、字符、字符串、扫描集、字段宽度和跳过赋值，尚未覆盖浮点和宽字符。sys/ksys.h 使用 48 字节 IOCTL 描述符对接系统服务 144 至 146。

DRV_TEST 恢复使用 drivers/examples/test/drv_test.c，除行尾空白外保留上游源码。tools/gen-ktcc.py 用宿主版 TinyCC 生成已重定位的 x86-64 代码和数据。fasm2 负责组装共用的 208 字节启动代码。预装 CMD 客户端在偏移 24 保留 CMDIPC64 标记并直接调用入口，普通 TCC 产物仍在此处存放入口地址。

生成器 --check 通过。QEMU 临时盘内用新版 TCC 编译运行 ktcc-streams.c 通过。check-drv-test.py 验证 CMD 下无效选择、按名称加载 asm_drv、按路径加载 c_drv.dll 和重复加载，两种驱动都返回 43 + 532 = 575。本轮仅做定向验证，未更新发布镜像。

## 1211. KTCC 时间接口与 Backy 的 C 移植

time.h 使用有符号 64 位 time_t。新增 time、mktime、difftime、gmtime、localtime 和后两者的可重入版本。系统时钟按 UTC 解释，暂不区分时区和夏令时。sys/ksys.h 另提供原版 _ksys_get_time 和 _ksys_get_date 的 BCD 字段布局。

Backy 从手写汇编迁回 C。保留原作者信息、英文帮助、-o 选项和时间戳文件名。参数处理改用受限长度的路径拼接，原 Backy_lib.h 的 int 0x40 整文件读取和保存改为 64 位 MUTATE_COPY_NEW，避免覆盖同名文件。源码随 TCC 安装到 /KOLIBRIOS/DEVELOP/TCC/BACKY.C。

生成器 --check 通过。宿主以模拟 RTC 检查 BCD 输出和 1900 至 2399 年逐日往返转换。QEMU 内新版 TCC 编译运行 ktcc-streams.c 通过，覆盖纪元前一秒、2000 年闰日、2100 年平年、跨月归一化和越界时间。check-socket-tools.py 读回 FAT32，检查两种路径的备份时间戳与实际内容，check-drv-test.py 的两种驱动调用也通过。未跑全量回归或刷新发布镜像。

## 1212. KTCC 日期格式化与 Tiny BASIC 联合验证

生成器复用原版 libc.obj/source/time/strftime.c 的 C 区域设置实现，修正转换结果与结尾零字节刚好占满缓冲区时的判断。链接器只在程序引用 strftime、asctime、ctime 或对应可重入接口时编译此单元。原版未启用的 %z、%Z、%s 保留字面文本。clock 使用开机后 100 Hz 计数，同时提供原版 32 位 tick 和 64 位纳秒查询。

Backy 使用 strftime 命名，QEMU 回读日期和备份内容通过。生成器检查验证了按需链接，系统内 KTCC 通过了跨年 ISO 周、闰日英文名称、时间戳字符串、缓冲区边界和计时测试。check-tinybas.py 新增系统内 Tiny BASIC 生成 C、KTCC 编译、终端运行和交互断言。测试输入 7 得到 100% RESULT 42，原有解释器与独立程序用例也通过。

## 1213. 在 64 位系统内编译未修改的原版 TinyBasic.c

KTCC 的 conio.h 已接入附属终端，支持初始化检查、标题、定长和零结尾文本输出、格式化输出、清屏、单键和带退格的行输入。终端识别 OSC 0 和 OSC 2 的标题指令，子进程结束后恢复 Terminal 标题。暂未覆盖 BIOS 扩展键、光标定位和全部 console.obj 功能。

QEMU 中 check-ktcc.py --streams 通过，验证标题变更和恢复、键盘输入、退格、时间接口及 FAT32 文件内容。新增独立测试 python3 -B tests/stage2-desktop/check-ktcc-basic.py，默认读取相邻 kolibrios 仓库的 programs/develop/tinybasic/TinyBasic.c，可通过 --original 指定原版源文件。临时盘仅安装编译器、头文件、运行器、终端和测试输入。系统内编译原始 C 后执行脚本，逗号按列对齐输出 42，随后交互输入 print 8*9 得到 72。此测试未替换发行版的 TinyBasic，后者仍保留文件关联、越界检查和记录功能。

## 1214. KTCC 按需链接图形接口，运行原版 C 时钟和窗口示例

`tools/gen-ktcc.py` 使用原版 TinyCC 编译 BinClock，`user/ktcc/startup.inc` 提供与系统内编译器一致的 208 字节启动代码。原版 newlib_example 中的 32 位时钟中断改为 `_ksys_get_time()`，保留 BCD 拆分和绘制逻辑。MenuetLibC 示例独立保留在 `user/bcc_lib/menuet_clock.c`，仍由 `user/bcc_lib/generate.py` 生成。

`<sys/ksys.h>` 通过 `<sys/gui.h>` 提供窗口、文字、数字、像素、矩形、线段、按钮、事件等待和鼠标接口。程序有未解析的图形函数时才链接 gui.c。线程信息取自 64 位系统的 PROCESS_SLOT_INFO，保留 64 位地址。cpu_usage 是累计周期数，和原版每秒周期数有差异。每个程序支持一个窗口、最多 256 个按钮，尚未覆盖所有窗口样式和事件过滤标志。

`user/ktcc/basic_gui.c` 来自原版 libc.obj 示例，使用客户区尺寸并限制文本截断下标，收到键盘事件后取走按键。系统内可执行 `tcc -o /gui.bin /kolibrios/develop/tcc/basic_gui.c`，从运行对话框启动 `/gui.bin`。

`python3 -B tools/gen-ktcc.py --check` 通过，空程序仅引入 ksys.h 时产物逐字节不变。QEMU 临时 FAT32 盘的 `check-bcc-lib.py` 验证了系统内编译、按键后两枚按钮响应、双击第二行的状态栏、关闭窗口和两个时钟的 BCD 图案与走时。系统内重编 BinClock 与预装版 38208 字节逐字节一致。TinyPy 专项复跑通过。未更新发布镜像，未跑全量回归。

## 1215. KTCC 原生线程、独立窗口和内联汇编寻址

移植原版 libc.obj 的 thread_work.c、futex.c 和 multithread_io.c。每进程最多 16 个线程，控制台示例使用 15 个工作线程。每个线程按需申请窗口，事件和按钮按线程槽及 TID 隔离。先关闭主窗口时，主线程等最后一个工作线程退出。

创建线程时可以传 NULL 选择内核栈管理，也可以只传私有分配块的栈顶。55 号操作在 R10 为 -1 时从 R8 指向的栈顶反查分配块，再检查边界和占用。33 号操作同时返回本地线程索引，37 号操作在 RDX 为 -1 时统计存活的工作线程。启动模板增至 224 字节，新增线程入口处理栈对齐和函数正常返回。

生成器修正 TinyCC 对 64 位常量地址的读写，以及内联汇编中全局和静态变量的 RIP 相对寻址。带立即数的指令按整条指令末尾计算位移。测试覆盖原版 lock incl、静态变量和尾随立即数。

生成器 --check、四核 QEMU 的 check-mutex.py 和 check-bcc-lib.py 通过。双核 check-ktcc-thread.py 在系统内编译并运行四个用例，覆盖 futex、多线程输出、栈边界与复用、嵌套窗口和主窗口提前关闭。未更新发布镜像，未在本地跑全量回归。

## 1216. KTCC 程序退出与断言

引入原版 libc.obj 的 atexit.c 注册逻辑、atexit_test.c 和 assert_test.c。正常返回及 exit 按逆序执行回调，调用前先将节点出栈，允许回调继续注册。_Exit、_exit 和 abort 跳过回调。assert 报告表达式、文件、行号和函数，支持重新包含头文件切换 NDEBUG。多线程并发注册尚未验证。

生成器自检和双核 QEMU 的 check-ktcc-thread.py 通过，系统内编译后分别确认三次回调、断言故意失败返回 1、嵌套注册及 exit(7) 保留状态码。原有线程与多窗口用例通过。

## 1217. 回归环境与桌面盘容量

CI 的 61 MiB 桌面盘在 128 MiB 虚拟机中出现 EFI_OUT_OF_RESOURCES。硬件测试默认给超过 50 MiB 的 RAM 盘配置 160 MiB，其余仍用 128 MiB，显式指定优先。该调整没有降低系统本身的内存需求。160 MiB 的低内存专项仍能验证 4K 申请失败后回退到 1920×1080。Video Mode 预览、取消、超时恢复和宿主调整通过。

RDInfo 和 RDsave 共用 Docky 配置预置，避免首次写入改变预期空闲簇。OSUPDATE 本地测试补校验文件的 stat 和失败分支。两项本地检查（RDInfo、OSUPDATE）通过。补充 C-- 编译器可能生成的内存操作、Linux 编译器兼容处理及 OEM 键盘入口检查。未跑本地全量回归。

## 1218. C-- 公共入口与 KTCC 目录快照

前一版的公共 memset 与 OSUPDATE 自带的同名实现冲突，导致 CI 在组装阶段退出。删除重复实现后，本地用 fasm2 完成全部 58 个引用 cmm64.inc 的入口组装。上一轮 C-- 系统内专项也已通过。

KTCC 新增 sys/dir.h、sys/dirent.h 和 stdbool.h。使用内核工作目录和文件描述符接口，按批读取 1024 字节 UTF-8 记录，兼容短文件名。保留原版 DIR 内存快照，生成器复用 libc.obj 的读取、定位、关闭和 strerror 源码，按需链接。目录项约 4 KiB，大目录仍受进程私有内存限制，errno 仍为进程共享。

移植 dir_example、string_test、strftime_test、abort_test。目录示例修正字符数组和资源释放，字符串示例纠正 memcpy 的源和目的并复制结尾零字节。时间用例汇总失败数并在失败时返回非零。生成器自检及双核 QEMU 的 check-ktcc-dir.py 通过，覆盖 32 次目录重开、50 条时间格式和截断、字符串复制及 abort 状态。未重打发布镜像，未跑本地全量回归。

## 1219. KTCC 的 LP64 格式化输出与原版 stdio 示例

沿用原版 libc.obj 的 format_print.c 解析器，按 x86-64 SysV 约定提取可变参数。新增 binary64 十进制转换，支持 f、e、g 及大写形式，恰好居中时向偶数舍入。宽度上限 4096，精度上限 1074。终端和文件分批输出，每批最多 512 字节，保留内嵌零。移入 limits.h 和 stdio_test.c。KTCC 与 C-- 编译器各 255032 字节，共用运行库使小程序约增加 11 KiB。

生成器自检、宿主 12000 组有限浮点对比及 QEMU 格式化、原版 stdio 交互、线程、目录和基础编译专项通过。文件流用例在复用基础测试的虚拟机时超时，按用例要求独立启动临时 FAT32 虚拟机后通过。未重打发布镜像，未运行本地全量回归。上一版 CI 51791206127 的 large-window、ufmod、exfat、cmm-tools、ebr 仍需排查。

## 1220. QEMU 失败截图与专项回归

按 51791206127 的截图和录音排查五项失败。大窗口探针第 7 阶段按页计算 1800×960 与 300×160 两块表面的差值，缩小后的 47 页仍在使用。exFAT 允许在两个已知位置识别运行窗口。EBR 在串口标记之后等待桌面绘制，避免过早双击。更新器按进度条分段等待，仍核对最终校验成功文字。

uFMOD 实测第二个测试音每 50 毫秒有 26 次正向过零，但峰峰值低于 500，旧计数可能来自之前的曲目。独立提高合成测试方波振幅，按切换前后的有效块增量判断，保留原 AC97 用例和阈值。本地 large-window、IDE EBR、exFAT、cmm-tools、uFMOD 五项均通过。未执行本地全量回归。

## 1221. 经典桌面与 ScrV 启动截图

针对 51804560824 的 classic 和 scrv 失败，将 14 个游戏图标 CRC 检查放进桌面就绪等待，要求同一帧全部匹配。ScrV 等壁纸和任务栏就绪后再保存恢复基准，避免使用启动黑屏。本地并行 classic、scrv 两项通过。

## 1222. EBR 逻辑分区回归

51819613316 仅剩 EBR 失败。桌面绘制完成后双击仍偶发未打开编辑器，改用 Win+R 启动 Tinypad，在两种窗口位置核对标题、保存状态、回读内容和无效卷错误。保留分区表与磁盘文件的离线检查。经典桌面专项继续覆盖双击。本地 IDE、AHCI 两种 EBR 启动均通过。

## 1223. KTCC 十进制输入与原版 libc_test

复用 libc.obj 的 strtof、strtod、strtold、atof、itoa 和整除接口。按字段宽度适配 strntold，支持带符号指数、无转换回退和指数截断，供编译器与应用共同使用。sscanf 和 vsscanf 支持 f、e、g 大小写及 l、L 修饰符。十进制解析保留 19 位有效数字，尚缺十六进制、特殊值输入、完整范围错误报告和正确舍入保证。

修复 Apple Silicon 宿主生成 x87 常量时读取超出宿主浮点值的字节。表达式和静态初始化都写入 10 字节有效值并清零填充。移入 libc_test.c，修正两处字符串终止符、原版 rand 的实际上限以及长双精度比较。生成器自检、五个 fasm2 入口组装、12000 组宿主输出对比和双核 QEMU 中四个 C 程序通过。两个编译器各 259272 字节。

## 1224. 按 CI 截图修正桌面和设备测试

取消下载后等待就绪并关闭旧窗口，避免把旧地址栏当成测速窗口。DeskCfg 识别两个运行窗口位置。RB 和 USB 串口探针等桌面绘制后再输入。双 USB 盘按首盘内容确定同时热插拔的枚举顺序，之后固定盘号核对拔插、隔离和落盘。用 CI 反序截图验证识别结果。C--、DeskCfg、RB、COM5 和 OHCI 双控制器热插拔专项通过。未重打发布镜像，未跑本地全量回归。

## 1225. KTCC 数学库、管道和终端示例

按需链接 math.h 的 31 个函数，复用原版 C 与 x87 代码，适配 x86-64 调用约定。极大角度下的三角函数仍有精度限制，errno 和浮点环境支持尚不完整。管道封装使用 SYS_PROCESS 18–21，保留 int 描述符，句柄超界时释放两端，仅接受零标志。移植 math_test.c、pipe.c 和 consoleio.c。

生成器自检、KTCC 和 C-- 组装、宿主 12000 组格式对比、双核 QEMU 格式与数学六项、线程与管道十项通过。Laser Tank 等桌面稳定后再采集退出对照图，专项通过。未重打发布镜像，未跑本地全量回归。

## 1226. KTCC 原生模块、终端和文件示例

从原版 libtcc1.c 按需链接六个无符号 64 位整数与浮点数互转函数。CONSOLE_INFO 对已连接的前台程序在 RDX 返回终端 PID，shell_api.h 复用原生通道，移入 shell_test.c。移植 file_io.c，默认以两个完整块和 513 字节尾块验证写入、定位和回读，只清理本次独占创建的文件。原版 5 GiB 模式需显式传入目录和 --5g，超过 FAT32 单文件上限，未执行。

移入 libgen.h 的路径函数和 defgen.c。_ksys_dlopen 通过原生模块接口枚举具名导出并解析地址，_ksys_dlsym 保持原版表查询方式，_ksys_dlclose 释放句柄和表。仅装载原生 K64LIB 模块。QEMU 中循环 32 次调用 Unicode 计数函数，验证导出文件、交互式行编辑、文件清理、2^63 和最大无符号整数转换。修复 Tanks 专项因漏采短暂闪光而超时的问题，保持原画面判据，专项通过。

## 1227. KTCC 编译原版 clayer 消息框和字体示例

移入 clayer/msgbox.c、rasterworks.c 和对应头文件。给 KTCC 的 x86-64 内联汇编指令表补上 SYSCALL。消息框沿用原版的文本和按钮布局，补齐原示例遗漏的 NULL 结尾，使用内核分配的线程栈。MSGBOX.K64 保留原有三个导出及顺序，追加创建时一并登记回调的接口，防止首个按键早于回调注册。主线程等待工作线程退出后再卸载模块和释放记录。

RasterWorks 通过原生库调用计数、测宽和绘制接口。补入原版 7 和 65 的 C 接口，支持紧密排列的 BGR 数据、调色板和有符号行偏移。生成器自检、KTCC 和 C-- 组装、原 USE_MB 专项通过。新增双核 QEMU 的 ktcc-clayer 专项，通过客机编译的三个程序验证回调、记录复用、非法输入和正负行偏移，并逐像素比对两个客户端的 768×256 画布。两个客户端共用同一字体库。未重打发布镜像，未跑本地全量回归。

## 1228. KTCC 分离编译与预处理

沿用原版 TinyCC 0.9.26 的 C 前端、预处理器、符号解析及重定位。新增 `user/ktcc/object.c`，用 ELF64 ET_REL 交换 x86-64 目标文件，按 RELA 约定归并指令中的加数。单独编译时只写目标文件。最终链接组合 C 源码和目标文件，补入启动代码及运行库并输出 K64APP01。支持 `-E`、`-P`、`-C`、`-c`、`-MD`、`-MF` 及 `-dumpversion`。输出前检查输入文件、已包含头文件和依赖文件路径。支持的节及重定位类型见 `user/ktcc/README.md`。

修正 LP64 静态初始化中指针转等宽整数的重定位。生成器将超长字节常量每 64 字节分行，在本机对同一版 KTCC 两次组装，分行前后产物逐字节相同。宿主生成器检查和双核 QEMU 的 ktcc-object 专项验证了依赖文件、预处理结果再次编译、fasm2 混合链接、错误输入保留旧输出。直接启动重新打包的镜像后，客机从 hello.c 生成 hello.o，再链接并运行，得到 sum = 55。

## 1229. 原版 clayer 其余三个 C 示例

移入 `libc.obj/samples/clayer` 的 boxlib、dialog、libimg 及原图。通过 BOXLIB.K64 操作控件。内核新增 SYSTEM_CONTROL_KEYS，按原版 66.3 的位序返回左右修饰键和锁定键状态。文件和颜色对话框使用 PROC_LIB.K64，窗口位置由原生对话框选择。图像适配层通过 CNV_PNG.K64 解码单层 8 位 RGB、RGBA PNG，支持 BGR、BGRA 转换、混合和双线性缩放。其他格式和多帧尚待移植。

在双核 QEMU 中用客机 KTCC 编译运行全部五个 clayer 示例。新增 ktcc-boxlib、ktcc-dialog、ktcc-libimg 专项检查键鼠交互、选择结果、取消与记录复用，并逐像素比对 384×256 画面。

## 1230. TmpDisk 可加载驱动和 C 接口

对照 `kolibrios/drivers/disk/tmpdisk.asm`，新增同路径的原生服务，复用内核 FAT32 临时盘。支持查询版本、创建和删除，保留五字节创建记录、扇区单位、原版状态返回和既有 MiB 接口。新增按 512 字节扇区创建及查询容量的内核操作。范围为 67584 至 2097152 个扇区。原版 tmpdisk_work.c 的 10 MiB 调整为符合本系统 FAT32 下限的 33 MiB。

双核 QEMU 的 ktcc-tmpdisk 专项验证两个客户端共用服务、非整 MiB 容量、边界、读写和忙碌盘保护。原有 TmpDisk 应用及 DRV_TEST 的汇编与 C 驱动调用回归通过。

## 1231. KTCC 静态库和原版 sprintf 汇编示例

移植 `ktcc/source/win32/tools/tiny_libmaker.c`，保留 C、原版命令行用法和 15 字节成员名上限。在客机内收集 ELF64 符号，写入 System V 归档及大端 32 位索引，验证全部输入后再提交。单个文件上限为 4 MiB 减 32 字节。KTCC 支持直接指定 .a 或用 `-L`、`-l` 搜索库。对照原版 tccelf.c 的按需链接逻辑，按参数顺序解析未定义符号，重复扫描同一库直到没有新增成员。无索引库载入全部成员。链接时拒绝无法表示的 32 位绝对地址。

将原版 `libc.obj/samples/fasm/sprintf_test.asm` 改为 fasm2 汇编的 ELF64 main，按 SysV AMD64 约定传递可变参数，缓冲区多分配一个终止字节。客机 KTCC 静态链接原生 C 运行库。此示例尚未覆盖原版 KX 动态装载行为。

生成器自检和双核 QEMU 验证 C 与 fasm2 目标文件归档、间接依赖、跳过无关成员、损坏输入保护和链接后运行。直接启动 92 MiB 镜像，客机编译 tiny_libmaker.c，链接并运行 sprintf_test.o，核对输出 `Test 463 -26.432100 0x9d81` 和成功结果。尚未跑全量回归或真机验证。

## 1232. KTCC 网络接口和内核端口绑定

对照原版 `libc.obj/include/sys/socket.h` 和 `clayer/network.h`，用 C 接入 IPv4 TCP、已连接 UDP、本地双向 socketpair、阻塞与非阻塞读写、TTL 和地址查询。保留 MSG_PEEK 返回可读字节数的语义。每进程使用 3 到 255 号描述符，内部保留完整的 64 位句柄。解析器经 NETWORK.K64 提供同步和异步接口，addrinfo 按 LP64 布局占 48 字节。尚缺原始套接字、IPv6 和 SO_BINDTODEVICE，errno 仍由线程共享。

新增 SYS_SYSTEM 210 至 214。TCP 支持先占用端口再监听或发起连接，查询本地和对端地址。保留端口期间不收发报文。UDP 可绑定指定本地地址。原有直接打开套接字的接口继续可用。修正 KTCC 内联汇编间接操作数错误地按目标整数宽度载入地址的问题。双核客机在 4 GiB 以上地址验证寄存器输出与原地修改，并检查相邻单元未变。

原版 http_tcp_demo.c 和 whois.c 保持 C 实现。隔离网络用例验证 DNS、HTTP 分段响应、WHOIS 两次转介和报告写入。查询失败保留旧文件。VirtIO 和 Tulip 驱动通过 65507 字节 UDP 往返、分片、短缓冲区、队列回绕和过滤检查。TCP 测试覆盖已绑定主动连接、非阻塞建立连接、双向传输、关闭、重传和拥塞控制。

## 1233. KTCC 示例目录和批量构建

以原版 `data/Tupfile.lua` 及 `programs/develop/ktcc/libc.obj/samples` 为准，保留原有根目录快捷路径，在 samples 及其 clayer 子目录放齐 27 个 C 示例。生成器逐项核对原版文件名和镜像清单，并用 -Werror 编译全部示例。原版 sdltest.c 复用原生 SDL 视频和输入代码，双核客机验证 640×480 动画、全屏退出、调色板、RGB565、裁剪和键鼠。KTCC 侧尚未接入音频回调。

客机 Shell 执行 `/kolibrios/develop/tcc/samples/build_all.sh`，将程序和 logo.png 写入可写桌面盘的 `/tcc_samples`，最后启动 Eolite。额外编译原脚本跳过的 assert_test.c。采用 .bin 后缀和原生 K64APP01 文件头。批量构建只验证产物及文件管理器启动，各程序的运行行为由对应专项检查。

## 1234. KTCC 的 clayer 接口和本机静态库

按原版目录补齐十个 clayer 头文件的安装路径。Buf2D 直接调用 BUF2D.K64 的 30 个二维接口。InputBox 保留七参数 C 入口，通过应用内的线程入口调用原生对话框。HTTP 支持 GET、HEAD、POST、分块响应、流式读取及缓冲区复用。HTTP.K64 每进程同时只处理一个默认连接，暂不支持保持连接。POST 的头和正文总长受请求缓冲区限制，重建响应头时只保留版本、状态码和字段。

移植原版 `lib/libgb/gb.c` 的八个 BGR 绘图接口，保留画线步进规则并裁剪越界写入。用 KTCC 的 x86-64 后端生成 ELF64，复用 tiny_libmaker 写入带索引的 System V 归档，日常构建用 fasm2 从生成文件组装。镜像提供 libgb、libnetwork、libSDL、libshell 和 libtcc1。libtcc1 目前提供六个无符号 64 位浮点转换函数。图形控件等仍采用 C 头文件封装及 K64 模块，原版 .def 导入库和 32 位 KX 装载流程尚未完整覆盖。

在宿主上把原版 gb.c 与移植版编入同一程序，对 11×11 位图遍历两端点各坐标从 -3 至 13 的 83521 组直线，逐字节比较像素，结果相同。双核 QEMU 另测颜色键复制、越界裁剪和图像前后的保护字节。

## 1235. KTCC 基础头文件和非局部跳转

以 `ktcc/libc.obj/include` 为准，补入 float.h、inttypes.h 和 setjmp.h。生成器核对顶层 19 个、sys 目录 4 个和 clayer 目录 10 个原版头文件的安装路径。这项检查不覆盖 SDL、cryptal 子目录，也不代表头文件声明的所有接口已逐项验证。

64 位整数、最大宽度整数及指针的格式宏按 LP64 使用 l 长度前缀。KTCC 解析带 L 后缀的十六进制浮点数时，直接用 64 位有效数与扩展精度计算指数，避免先经过 binary64 引起的上下溢。Apple Silicon 宿主机的 long double 精度与客机不同，x87 边界由客机检查。

对照 `libc.obj/source/setjmp/` 的两个汇编例程，以 fasm2 编写 SysV AMD64 版本。保存非易失寄存器、返回后的栈顶、指令地址、MXCSR 和 x87 控制字。只支持同一线程内仍有效的调用帧，不保存信号掩码。KTCC 自身的解析错误回收和客机程序共用同一段实现。客机链接时仅在引用未解析的 setjmp 或 longjmp 时载入 `lib/setjmp.o`，并将该文件加入 -MD 依赖。

双核 QEMU 的 `check-ktcc-object.py` 通过多层栈帧、同一上下文两次跳转、零值转 1、负值返回和外层恢复。另测 LP64 打印与扫描、x87 有限最大值、最小正规与次正规数、无穷、非数及语法错误后的原文件保护。KTCC、标准流及 C-- 编译器的三个应用回归通过。

本轮增量构建使用 fasm2。逐字节对照 FAT32 盘内的 103 个相关文件，核对五个静态库的符号索引。直接启动 93 MiB 的 KolibriOS64.img，在客机用 -Werror 和 -lnetwork 编译 HTTP、WHOIS，用 -Werror 和 -lSDL 编译并运行 SDL 动画。尚未跑完整回归或真机测试。

## 1236. KTCC 音频 SDK、INFINITY 混音与 SDL 回调

对照原版 `contrib/sdk/sources/sound` 和 `drivers/audio/infinity`，移植 sound.h 和 libsound.a。构建生成器读取原版 symbols，核对全部 24 个公开名称在 ELF64 归档索引中可用。保留原版声道音量、声像和时间基准接口。另加 DrainBuffer 等待流式队列排空。SDK 向驱动传递分包后的内容，原生系统调用使用 64 位句柄和指针。

内核在驱动接收时提供调用者的生命周期 TID，允许服务主线程非阻塞接收。新 INFINITY.SYS 按 PID 隔离缓冲区，通过创建线程接收环形补数信号。服务按采样率保留分数相位，线性插值至 48 kHz，以 32 位累加并饱和输出有符号 16 位双声道。各路播放时间按 DMA 完成的帧数累计，SOUND.SYS 操作 9 读取当前块内进度。HDA 建议提前排队四块，其他后端两块。SB16 目前只报告整块进度。服务最多维护 32 路，单个静态缓冲限制为 32 MiB，受可用内存影响。

KTCC 可按需编入 SDL 音频代码或链接 libSDL.a，C 代码与预编译 SDL 程序共用。使用原生工作线程执行回调，通过原子交换保护应用与音频线程的共享状态。SDL 仍直接使用原生 PCM 队列，和其他直连客户端互斥。INFINITY 的跨进程混音覆盖使用 libsound 的程序。原版 SOUND 的驱动内回调、旧版二进制 IOCTL 布局和所有实体声卡尚未验证兼容。

宿主通过地址及未定义行为检测器，逐帧检查全部 36 种格式、非对齐分包、队列满、回卷及退出回收。客机检查主音量读写与恢复、句柄隔离、环形信号交替、静态定位、流式排空和两进程混音。12 kHz 后台流与 48 kHz 前台流叠加 16384 帧，前台销毁后后台继续播放。SDL 分别按需链接和用 -lSDL -lsound 链接，验证大小端转换、回调锁、暂停恢复及 WAV 错误处理。

本批使用 fasm2 增量构建，核对 FAT32 中 108 个工具链和声音驱动文件。驱动服务、KTCC 客机批量构建 27 个原版 C 示例、SDL 图形输入和预编译 SDL 音频回归通过。完整 CI 和实体设备测试仍待执行。

以 QEMU 的 AC97 和 HDA 两个后端录制相同的非音乐测试脉冲，两者均通过非零 DMA 游标、排空归零、声道增益、脉冲顺序、宽度及末尾插值检查。HDA 在默认 WAV 定时和频繁截屏下曾出现 hda_audio_overrun。测试使用 1 毫秒的 WAV 定时器周期并延后截屏，录音判定标准保持一致。最终 93 MiB 镜像在双核 QEMU 启动，客机用 -Werror -lSDL -lsound 编译并运行原版 SDL 示例。

## 1237. KTCC 共享库生成、模块导入与内核装载

按原版 KTCC 中 .def 的用途实现原生链接。-l 在每个搜索目录依次查找 libNAME.a、NAME.def 和 libNAME.def，末尾搜索 /KOLIBRIOS/DEVELOP/TCC/LIB。也能直接传入 .def。支持 LIBRARY 的原版 .obj 简写、绝对路径、EXPORTS prefix、名称别名及从零开始的序号。包含点或连字符的导出另有 C 标识符形式。只在实际引用歧义符号时报告冲突。构建时从 43 个原生模块提取 522 个具名导出，另为 -ldialog 安装 PROC_LIB 的定义副本。

KTCC 在原版 C 前端和 ELF64 重定位的基础上支持 -shared。输出 K64LIB03 及同名 .def，按名称排序公开函数和数据。内部指针用基址重定位，外部调用使用保持参数寄存器的间接跳转。外部数据通过 GOT 读取，静态指针可指向导入变量的起始地址。使用导入表的应用采用扩展 K64APP01 头，普通程序保留原有的入口布局。链接失败会保留之前的输出。模块及其定义分两次写盘，第二次写入遇到磁盘错误时尚不能把两个文件一起回滚。

内核每进程的库槽位从四个扩到八个，计入间接依赖。装载时每层独立保存依赖地址。原生测试保留四库菱形依赖图，再填满剩余槽位并验证第九个库失败。四核 QEMU 下原生回归和共享映射检查通过，另测了 KPCK 压缩库及导入失败回收。模块的映射跨度含 BSS 最多 64 KiB，应用导入元数据最多占第一页。共享模块需要自行提供运行时依赖。当前为 x86-64 原生调用约定，尚未覆盖全部原版库的初始化流程。

## 1238. 原版 KTCC 示例链接参数及 C 归档

逐项对照原版 libc.obj/samples/build_all.sh，保留全部九条带库参数的命令所用的 -l 选项。客机 Shell 构建 27 个不同的原生程序并复制 logo.png。独立 C 客户端在省略库时应链接失败，再从 ELF64 归档中解析外部符号。-lbox_lib 目前覆盖 15 个原版入口和三个 C 别名，其余控件如树形列表和文本编辑器仍待移植。-limg 提供原版 img.def 的全部 18 个名称，支持 BGR、BGRA 两种像素布局，解码依赖现有 PNG、BMP、JPEG 转换器，编码支持 BMP、P6 PNM 和使用存储块的 PNG。入口名称齐全仍有格式和选项的差距。

-lconsole、-lm 和 -lc 分别安装终端、数学和核心 C 运行时归档。旧的按需编入路径继续可用。轮询读取的一个字节暂存在 stdin 的回推缓冲，con_getch2 只返回终端字符，未提供 BIOS 扫描码。defgen.c 对 /LIB 外的库写入绝对路径，保留系统库短名，支持引用有空格的路径。随盘 MODULE/COUNTER.C 和 MODULE/CLIENT.C 示例演示自建库、Unicode 间接依赖以及导入全局变量。

本批直接对照原版 bin/lib 下的导出清单，核对 console.def 中 20 个名称的 12 个、box_lib.def 中 95 个名称的 15 个和 img.def 的 18 个名称。生成器同时加载全部 43 份模块定义检查重复名称。客机用例通过两份独立的定义文件编译并运行两个共享库客户端。另测了两次键盘轮询后仍能读回按键、控制字符回调、跨 DEFLATE 存储块的 PNG 编解码往返、BMP 和 PNM 像素顺序。KTCC 分离编译、静态归档、格式化、线程和 C-- 编译器用例通过。

用 fasm2 增量构建，更新 KPM 软件目录后打包。镜像校验覆盖 927 条程序路径、487 份不同的程序文件、49 条库路径和 835 项静态导入。逐字节核对 163 个工具链、应用和音频驱动文件。上述路径计数只描述镜像校验规模。未执行完整 CI 或真机验证。

主要实现见 user/ktcc/{def,module,main,object,defgen}.c、user/ktcc/include/clayer/libimg.h、kernel/app/library-link.inc、kernel/mm/api.inc、tools/gen-ktcc.py 和 tools/gen-ktcc-defs.py。专项测试见 tests/stage2-desktop 下的 check-ktcc-import.py、check-ktcc-shared.py、check-ktcc-clayer-libs.py、check-ktcc-samples.py、check-packaged-desktop.py 和 check-ventoy-image.py。

最终 94 MiB KolibriOS64.img 的双核 QEMU 快照成功编译、链接并运行计数示例，返回 7 个 Unicode 码点。发布镜像桌面检查通过 140 次键盘事件、动态分辨率切换、窗口焦点及后台任务继续运行的验证。

## 1239. USB 输入、NEC 小主机启动与 KTCC 运行库

原版应用使用的按键扫描码、鼠标按键与滚轮事件继续有效。按目标硬件要求，64 位内核删除 i8042 初始化与运行时驱动、IRQ1 和 IRQ12 路由、应答重试和 PS/2 数据包解析。移除 K64_NO_PS2 构建开关、MouseCfg 对应选项及专用测试。上文带 PS/2 的章节仅记录历史版本。USB HID、I²C HID、串口鼠标和按键控制指针继续保留。QEMU 默认禁用 i8042 并接入 xHCI 键鼠。烟雾测试的内部事件与设备枚举、收发报告的测试分开运行。

NEC 系列按控制器能力适配。xHCI 交接前检查 PCI 电源状态，恢复到 D0 并保护固件分配的 BAR。SYS_SYSTEM 217 和 HWPROBE 可查询两台控制器的初始化阶段、供电、连接、过流与键鼠状态。引导器扩大 GOP 模式搜索范围，检查颜色掩码和 CTA 时序。K64_GOP_4K=1 允许在没有可用首选时序时先试 3840×2160。诊断镜像自动打开硬件报告。硬件依据、构建和真机验收步骤见 [NEC8.md](NEC8.md)。

对照原版 KTCC 的 bin/lib 定义与本次 ELF64 归档的已定义全局符号，console 覆盖 20/20，http 覆盖 10/10，box_lib 覆盖 20/95。名称覆盖率不能代替行为验证。终端保存字符对应的扫描码，con_getch2 返回高字节扫描码和低字节字符，con_gets2 支持编辑回调。增加 scanf、vscanf、fscanf、vfscanf 的流读取和回推，HTTP 支持头文件及 -lhttp 两种用法。相关 C 接口保留 C 实现。控件、终端尺寸管理及网络行为仍有差距。

fasm2 全量构建生成 94 MiB 标准镜像。核对 928 个程序路径、488 份程序文件、49 个库路径和 835 项静态导入。输入、IRQ、应用、桌面及图形检查分别通过 89、305、742、752 和 206 项。QEMU 验证无键鼠、单设备、拔插、双控制器、固件交接与模拟 D3hot 后 BAR 恢复。诊断镜像核对 1421 个普通文件，在四核 QEMU 显示 3840×2160、32 bpp BGRX、行跨度 15360 字节和 K+M+。客机 KTCC 的 27 个 C 示例、流扫描、HTTP、控件和控制台专项通过，打包镜像内共享库示例返回 7 个 Unicode 码点。尚未完成 NEC 实机和全量 CI 验证。

标准镜像在关闭 i8042 的 QEMU 中通过 140 个键盘事件、USB 鼠标拖动、文件浏览、五次动态分辨率切换、窗口焦点和后台任务回归。动态切换测试使用 VirtIO，未覆盖 Intel DP 的硬件模式切换。

## 1240. PCI NVMe、4 KiB 逻辑块与 HDD Info

NEC 小主机选件包含 PCIe SSD。为适配这类设备，64 位内核在 PCI 类别 01:08:02 上增加 NVM Express 驱动。现有 512 字节块接口继续用于文件系统访问。内核根据命名空间的 LBA 格式转换 GPT、MBR 和 EBR 所用的原生地址，非对齐写入先读回两端块。设备名 /nvme0/1/ 表示第一个 NVMe 命名空间的第一个已挂载分区。空光驱不会改变这个编号。系统盘筛选跳过没有支持的文件系统的命名空间。

各控制器独立保留管理队列、I/O 队列和一个 4 KiB 数据页，检查 PCI 电源状态、BAR 大小、门铃间距、完成项阶段和命令编号。超时后隔离该控制器的页。同步写入结束时刷新缓存。SYS_SYSTEM 29 在原有记录的空闲位置提供 NSID 及原生逻辑块大小。SYS_SYSTEM 218 只读控制器健康页。HDD Info 的 F6 可切换磁盘，按 3 查看命名空间、温度、备用空间、寿命用量、通电小时、异常关机及介质错误。寄存器和健康页字段参照 [NVMe 接口定义](https://github.com/torvalds/linux/blob/master/include/linux/nvme.h)。

首轮启动暴露出 NVMe 与 GOP 映射重叠。已分离地址，同时修正 SDHCI 和 VirtIO 网卡原有的地址冲突，用汇编断言检查各区域边界。[QEMU NVMe 测试](TESTING.md#pci-nvme)已覆盖 512 字节及 4 KiB 命名空间、超过 2 TiB 的 GPT 分区、双控制器三个命名空间、模拟 D3hot 后 BAR 丢失、读命令出错后的恢复和非对齐写入。另测了 ATA 诊断、AHCI 的 GPT 备份恢复和 SD 卡热换。尚未进行实体 NVMe 控制器、电源循环或断电可靠性验证。当前驱动依赖直接 DMA，单次传输上限 4 KiB，未支持元数据、保护信息、热拔插和多路径。4096 字节 LBA 的测试使用 512 字节 FAT32 卷扇区。

## 1241. KTCC 批量编译、部分链接、INI 和 BoxLib

对照原版 KTCC 的参数解析和库导出清单，继续使用 C 实现编译器及 C 客户端。-c 可以在一次调用中独立编译多个源文件，-r 将多个源文件、目标文件及静态库合并为 ELF64 可重定位文件。增加嵌套 @ 参数列表、-B、-isystem、-nostdinc、搜索路径显示和多文件依赖规则。客机测试覆盖每个源文件的宏隔离、未解析外部符号、重复定义、重定位、输出冲突和最终程序执行。当前一次最多 64 个输入，列表最多嵌套八层。

新增 clayer/ini.h 和原版 INI.DEF 路径，覆盖十个函数。LibINI 修正短缓冲返回值，快捷键解析采用 KEYMAP.KEY，检查了回调嵌套读取和长行更新。libbox_lib.a 的原版符号由 20 个增加到 67 个，包含控件版本值。新增树形列表、菜单栏、文件浏览器和悬停提示。原版文本编辑器的 27 个函数和版本号尚缺。FileBrowser 当前使用 CP866 的 304 字节目录记录，扩展图标需设置 icon_count。弹出菜单和提示框使用合成画面保存背景，局部被遮挡时仍有还原限制。

客机编译 27 个原版 C 示例，原生模块和静态库测试通过。TreeList 测试逐字节核对原版二进制格式，并通过 USB 键鼠执行折叠、编辑、翻页和回调。MenuBar 验证选择、取消和背景恢复。FileBrowser 测试目录、搜索、标记、滚轮和双击。悬停提示的双倍字号用例按原版字形斜线补点计算期望像素，覆盖多行文本、裁剪和释放。标准镜像及自动诊断镜像各 94 MiB，每个桌面卷核对 1428 个普通文件，其中 164 个属于 TCC 目录。

按 tools/compare-program-paths.py 对照原版 data/Tupfile.lua 的字面安装目标，243 条中有 241 条路径匹配，剩余 MTLDR 和 MTLD_F32 为旧式引导目标。此统计排除了通配符、库和部分动态构建目标，无法推导功能完成率。标准镜像中 488 个独立程序文件也包括原版以外的工具和辅助程序。

本轮阶段检查通过块设备 672 项、文件系统 547 项。应用检查首次发现清理旧键鼠说明时遗漏了 A1 标题。按 app_h_poll 的实现补回诊断和运行时唤醒行为说明后，711 项基础检查通过，另将 31 个故障用例分四路在独立源码副本中复测，全部检出预期错误。上述结果仅覆盖所列专项，尚未运行全量 CI 或 NEC 真机测试。

## 1242. KTCC BoxLib 6 文本编辑器

以原版 t_edit.asm、box_lib.mac 和 box_lib.def 为准，用 C 补齐 ted_ 的 27 个函数及 version_text_edit。静态库索引现覆盖 95 个原版导出名称。原版通过寄存器传入的参数改用明确的 C 参数，指针使用本机宽度，接口说明见 [KTCC README](../user/ktcc/README.md)。文本内部按 CP866 字节定位，CR 分行。编辑历史存储发生变更的字节，支持将多次替换合并为一次撤销。保存后回退再分叉会丢弃重做链并使原保存点失效。文件读取共用 KPack 的解码器与分支还原，保存输出未压缩的 CR 文本。系统剪贴板快照同时返回类型和编码，粘贴按历史逆序查找 CP866 文本。

[回归测试](TESTING.md#ktcc-分离编译静态库共享库和-c-接口)覆盖客机分离编译、共享模块、原版 27 个 C 示例、树形控件和编辑器三项专项。九份语法表共 8251 条记录与原版关键字及标志一致，另按像素核对 ASM 词法着色、F1 说明、动态编辑及清除。宿主独立核对 FAT32 上七个保存结果。导出名称覆盖不代表每个边界行为都与原版一致。控件尚未逐一验证所有语法表的显示及每个第三方客户端。

## 1243. Cannon Point I219 网卡及镜像集成

[NEC8 适配说明](NEC8.md#cannon-point-有线网卡)列出 4 个 PCI ID 和硬件依据。内核新增网络驱动编号 37，沿用 I218 的 MDIO 所有权和 Intel 的收发队列。I219 通过 BAR0 的集成闪存窗口执行 32 位只读事务，根据 STRAP 计算两个存储区的边界，验证标记与校验和后回读站点地址和板级初始化表。链路变化时更新发送间隔与 PHY 页 776 的指针间隔。两组 I219 夹具和三组 I218 回归通过。I219 用例注入 15bb 和 15be，覆盖两个设备系列，另外两个 ID 共用同一分支。测试使用模拟 PCH 寄存器及 QEMU e1000e 的实际收发队列。仍需验证物理链路、低功耗恢复及 ME 固件交接。

完整 fasm2 构建后，标准镜像和 NEC8 自动诊断镜像各 94 MiB。展开清单内三个目录后，两份镜像分别核对了 1612 个文件，其中 165 个是 KTCC 文件。打包工具同步写入 SHA-256 文件。标准镜像能在客机生成、加载共享模块。诊断镜像在四核 QEMU 的 3840×2160 GOP 下显示 USB 键鼠和硬件报告。尚未运行全量 CI，未完成 NEC8 实机、Intel DP 4K 刷新率、无线和音频的整机测试。

## 1244. KTCC 前台编译运行与 C 运行库

继续使用 C 实现编译器和运行库。新增 -run、-bench 和 -W[no-] 警告设置。前台子进程继承终端输入并返回完整的 32 位退出结果。临时映像在工作目录独占创建，常规退出和加载失败均会回收。断电或强制终止编译器仍可能留下临时文件。

补充标准流缓冲、重定向、临时文件、perror、字符串整理和路径函数。返回 main 及 exit 在退出回调之后关闭流。_Exit、_exit 和 abort 跳过这一步。客机测试将原版 libc.def 去重后的 175 个名字全部用作外部引用，链接 -lconsole -lm -lc 及自动运行库，逐一检查地址并抽查字符串、路径和 errno 别名。原版导出名已能解析，仍需逐函数对照边界行为。接口使用本机 64 位 ABI。

## 1245. Coffee Lake 外接 DisplayPort 与 NEC8 镜像

内核在确认固件的线性主平面与 GOP 对应后，读取单流 DP 管线、时钟及启动时 DPCD 状态。增加硬件帧号驱动的提前显示和定时回退，在 HWPROBE 和 C 版 VMODE 中显示诊断信息。详见 [NEC8 适配说明](NEC8.md#coffee-lake-显示链路)。

四核 QEMU 使用模拟寄存器验证 3840×2160、60 Hz、四通道 HBR2 的识别和故障回退，逐像素核对两个工具的诊断文字。标准和 NEC8 诊断镜像均为 94 MiB。每份镜像核对 1612 个文件，其中 165 个属于 KTCC。标准镜像完成客机共享模块生成和加载，诊断镜像在 4K GOP 下自动显示 USB 键鼠状态。尚未进行 NEC 真机验收、DP 自主训练、热插拔重设、主动切换刷新率或 DP 音频验证。

本轮并行回归通过 13 个客机专项，覆盖 KTCC 的 libc、run、stdio、stream-scan、cli、format、thread、object、shared、samples、ted 及 HWPROBE、VMODE。客机编译了 27 个原版 C 示例。另行通过 Coffee Lake 模拟寄存器专项、两种成品镜像启动测试和 SHA-256 校验。尚未运行全量 CI。原版 243 个字面安装目标中仍有 241 项路径匹配，缺少的两个旧引导目标见第 1241 节。

## 1246. KTCC 编译选项、C-- 方法与 FASM 界面

按原版 libtcc.c 实现八种 -f 开关、-x 源语言选择、C99 与 GNU99 扩展开关。ELF64 COMMON 合并取最大的尺寸和对齐，强定义优先。-nostdlib 允许提供 _start 或 __k64_start，不自动引入运行库。保留 K64APP01 启动和系统调用入口。语言和链接限制见 [KTCC 说明](../user/ktcc/README.md#language-and-linking-options)。

C-- 前端现可编译原版 RGB 类，支持简单命名结构体的方法、成员与参数遮蔽、calc、二进制后缀、直线 EAX 隐式返回、DS/ES 字节寻址和独立交换语句。FASM 的 C 前端复用 BoxLib 编辑框，支持鼠标拖选、插入和覆盖模式、剪贴板及长路径横向滚动。保留 UTF-8 路径，当前字体无法表示的字符显示为问号。工程汇编仍使用 fasm2。

## 1247. NEC8 板载模拟音频及诊断

[板载音频](NEC8-AUDIO.md)新增 Cannon Point 控制器的 D0 恢复、BAR 校验、时钟门控和失败回滚。依照固件插针和模拟转换器能力选择耳机、额外线路输出和固定扬声器。录音开始时跨 ADC 优先选择已接入的外置麦克风。SYSTEM_HDA_INFO 提供选定设备的编解码器和输出节点快照。诊断盘自动执行 HWPROBE --audio，普通 HWPROBE 保留只读行为。

PCI 和模拟拓扑测试覆盖电源、时钟门控、回滚、插孔优先级和双 ADC 选源。QEMU 三种音频设备完成录放测试，PlayNote 在 ICH6 和 ICH9 上核对了输出波形。尚无 NEC 实机听录验证，未完成 DSP 数字麦克风和厂商特定功放控制。当前机器没有无线网卡，验收使用有线以太网。

## 1248. Coffee Lake 外接 DP 重连

[显示驱动](NEC8.md#coffee-lake-显示链路)现在按 HPD 和 DPCD 状态复查已建立的链路，掉线后在原有固件时序、速率和通道数下分步执行时钟恢复及通道均衡。HWPROBE 和 VMODE 显示恢复状态。模拟测试包含拒绝写入、寄存器回滚、三次失败后停止重试、重新拔插、多通道电平请求和重训后恢复输出。尚未验证真实物理链路，不能从未启用的端口独立建立新模式。DP 音频尚缺。

本轮完成 fasm2 全构建。标准盘和 NEC8 自动诊断盘各 95 MiB，每盘核对 1612 个文件及 SHA-256。诊断盘在四核 QEMU 下自动显示 4K、USB 键鼠、HDA 编解码器和模拟输出节点，标准盘在客机生成并加载共享模块。另通过 KTCC 选项、175 个 libc 外部引用、27 个原版 C 示例、C-- 原版 RGB 类、FASM 图形操作和调试器联动、HWPROBE、VMODE、模拟 DP 重训以及两种 HDA 控制器的播放波形专项。

并行测试中曾出现纯输出 HDA 用例没有写回结果。独立重跑通过。把录音用例和 KTCC 的启动操作统一为等待“运行”输入框绘制完成后再键入命令，再次并行通过三种 HDA 设备、AC’97 和 KTCC libc 回归。尚未跑全量 CI，未在 NEC8 实机上验收。

## 1249. KTCC 与 KolDbg 源码行断点

原版 TinyCC 在函数和源码行变化处记录调试位置。64 位 KTCC 在可重定位对象中保留局部标签，经 `-r` 合并后按最终地址导出同名 `.dbg`，供已有的 KolDbg 直接加载。保留全局函数优先级，静态名用源文件限定，重名加序号后缀。符号数上限 2000，文件最多 128 KiB。该路径支持定位执行地址，不含 DWARF 类型和自动变量信息。

见 [KTCC 参数与用法](../user/ktcc/README.md#source-breakpoints-in-koldbg)及 [客机调试测试](../tests/stage2-desktop/check-ktcc-debug.py)。测试包括同名源文件和静态变量、已初始化数据、BSS、输出冲突和失败回滚，并在 KolDbg 中依次命中 main、helper 和 main.c:9。

## 1250. C-- 原版 Base64 及 HTTP 连接复用

客机 C-- 编译器可以直接包含原版 `cmm_apps/lib/base64.h`，处理相对路径嵌套引用、字符串表和常见地址计算。镜像携带 [ENCODE.C](../user/cmm_base64/encode.c) 和该头文件。在 FAT32 上分块编码并独占提交新文件，支持空输入。显式宽度要求和使用方式见 [C-- 说明](CMM64.md#客机-base64-示例)。

原版 HTTP 客户端可以复用消息对象。64 位 HTTP.K64 保留既有导出序号，KTCC 内联和 libhttp.a 两种调用均可请求同源 HTTP/1.1 持久连接，保留最后一个响应的状态行和重复字段。默认仍关闭连接。无法确定消息边界或对端请求关闭时不继续复用。见 [本地服务及离线测试](../tests/stage2-desktop/check-ktcc-http.py)。

## 1251. NEC8 多级模拟录音与 DP 音频

沿用 32 位 Intel HDA 对连接范围的展开方式，从 ADC 经多级选择器和混音器查找实际输入，避开播放节点。退出、停止和失败按相反顺序恢复。EFI 模型覆盖带出口的环、共享节点、增益、选源、静音和逐级回滚。QEMU 录音使用静音输入，实际电平和串音仍待实机测量。见[模拟声卡验证](NEC8-AUDIO.md)。

[DP 音频镜像](NEC8.md#dp-独立播放与镜像)作为外接 4K 屏幕的可选输出，不改变默认模拟播放。VMODE 仍使用 C。F7 通过系统服务 220 启停同一播放流的数字副本。仅支持已识别的 Coffee Lake 单流链路、Cannon Point HDA 与 Intel 8086:280b。模拟测试执行生产驱动的 EDID 校验、等待帧变化、引脚与转换器配置、断开和失败清理。另在没有对应声卡的客机上用 USB 键盘按 F7，核对不可用提示以及关闭后的界面。尚未在 NEC8 上确认真实出声。

本轮使用 fasm2 构建。标准盘和 NEC8 诊断盘各 95 MiB，逐盘核对 EFI、内核、RAM 盘、1614 个文件及镜像 SHA-256。标准盘中 928 个程序路径对应 488 个程序文件。12 组集中回归通过，覆盖诊断盘四核 4K 启动、标准盘 KTCC 共享模块、Ventoy 镜像结构、KTCC HTTP、表单、压缩下载、USB 多键盘、多指针、HDA 录音、FASM 和两种 PlayNote HDA 播放、C-- 源码及 KTCC 调试。另通过 DP 模拟测试和生成器检查。没有跑全量 CI。未装无线网卡的目标机暂不安排 Wi-Fi 适配或验收。

## 1252. 原生 binutils 命令与 KTCC 链接

32 位发行树的 `programs/develop/binutils/bin` 提供 ar、objcopy 和 strip。该目录的 README 说明发行二进制来自 binutils-kex 分支。64 位版参考这些命令的行为及仓库内 binutils 的 C 源码，用 C 实现客机操作，复用控制台入口，使用 fasm2 汇编。三个工具各有 `/PROGRAMS/名称.BIN` 和 `/SYS/DEVELOP/名称` 两个安装路径。

- [ar](../user/ar/README.md) 可创建、替换、追加、提取和删除成员，列目录和输出成员内容，重建 System V 符号索引，支持 GNU 长文件名。通过[客机归档测试](../tests/stage2-desktop/check-ar.py)核对成员对齐、符号偏移、同名成员和出错时原库内容，再由 KTCC 按需取出成员并链接运行。
- [objcopy 与 strip](../user/objcopy/README.md) 共享一套 C 实现。原版构建脚本用 `-O binary -j .all` 从链接结果提取数据，也用 `-X --strip-unneeded` 清理目标文件。新工具可提取节，嵌入二进制资源，调整 ELF64 与 AMD64 COFF 的节、符号和重定位表。链接仍需的符号被显式删除时，拒绝改写。见[客机目标文件测试](../tests/stage2-desktop/check-objcopy.py)。单文件上限 4 MiB，不包含完整 BFD 后端、通配符和归档内批量重写。
- [KTCC 链接选项](../user/ktcc/README.md#linker-options) 参考原版 libtcc.c 的 `-Wl,`、静态库查找、模块名、文本地址与节对齐。64 位版另提供显式入口、强制未定义符号、整数绝对符号及整库范围控制。地址和对齐受原生进程布局约束。见[链接器测试](../tests/stage2-desktop/check-ktcc-linker.py)。

## 1253. 多块 EDID 与 DP 音频重新探测

上一版只识别首个 CTA 扩展。部分显示器在块映射或其他扩展后才声明音频能力。现在按基础块计数逐块读取，第三块起写入 DDC 段指针，校验各块和完整 CTA 数据边界。每个节拍只处理一个块。单块读取和整条路由分别限制重试次数，端口、管线或链路改变后重新探测。见 [DP 音频说明](NEC8.md#dp-独立播放与镜像)及[模拟测试](../tests/stage2-desktop/check-intel-cfl.py)。

模拟覆盖 255 个扩展边界、损坏扩展后仍能识别后续音频、短读、NACK、超时和切换后的清理。保持 HPD、链路、端口和管线不变的外部切换器可能需手动关闭再开启 F7。尚未验证 NEC8 实际声卡和显示器，无线网卡仍不在当前验收范围内。

本轮通过 fasm2 构建标准盘和 NEC8 诊断盘，每盘 95 MiB，均核对 1620 个清单文件及 SHA-256。标准盘含 934 条原生程序路径和 491 个独立程序文件。两盘启动、Ventoy 镜像检查、objcopy 与 strip、KTCC 的链接器、编译选项、调试和混合目标文件专项通过。另通过 ar 四组客机检查，包括 SDK libc.a 两次重建和逐字节提取，以及 DP 音频模型回归。未跑全量 CI，未在 NEC8 真机验收。

## 1254. XD Pascal 原生编译与窗口程序

[XDPK](../user/xdpk/README.md) 参考原版 `programs/develop/XDPascal/xdpk`，提供可在客机中直接运行的编译器。Pascal 前端使用 C 实现，和 KTCC、C-- 共用 x86-64 代码生成器、链接器和 fasm2 构建流程。运行时无需安装 TCC 头文件。默认输出扩展名为 `.kex`，文件采用 K64APP01 格式。`-g` 生成 KolDbg 源行映射，`-nosmart` 保留未被调用的 Pascal 过程，`-o` 可指定输出路径。

镜像中 `/KOLIBRIOS/DEVELOP/XDPASCAL/PROJECTS2025` 的九个源文件与原版 projects2025 逐字节相同。可从 Run 执行以下命令。

```text
xdpk /kolibrios/develop/xdpascal/projects2025/hello.pas -o /hello.kex
term --exec /hello.kex
xdpk /kolibrios/develop/xdpascal/projects2025/mouse_test.pas -o /mouse.kex
/mouse.kex
```

| 客机检查 | 原版程序 | 核对内容 |
| --- | --- | --- |
| [控制台](../tests/stage2-desktop/check-xdpk.py) | hello、CmdLineArgs、EnterNumber | 参数引号、带退格的数字输入、调试映射、错误后保留旧文件 |
| [数组和子程序](../tests/stage2-desktop/check-xdpk-arrays.py) | Sierpinski、SpiralMat、sort、factor | 短字符串、记录常量、矩阵返回值、嵌套递归、回调、引用参数、开放数组跨过程传参和越界退出 |
| [窗口](../tests/stage2-desktop/check-xdpk-gui.py) | Just_Window、Mouse_Test | 标题、客户区、键盘、关闭事件、按钮命中、鼠标三键和坐标分支 |

这批程序覆盖 Pascal 语言和 KolibriOS 单元的一部分。尚不能从原版 Pascal 编译器源码自举。用户单元、指针、外层局部变量捕获、CRT、图像、INI、网络、对话框和 TinyGL 仍有缺口。窗口外框和标题拖动使用现有桌面行为。

## 1255. NEC8 独立 DP 音频

[HDA 驱动](../kernel/drivers/audio/hda.inc) 优先使用可用的模拟输出。只有 Intel 显示音频或模拟路由初始化失败时，受支持的 Cannon Point 控制器可在外接 DP 上独立播放 48 kHz、16 位双声道 PCM。探测期间调用者保留首段数据。拔线或手动关闭会停止 DMA，重新接入后探测链路。纯数字模式下禁用模拟插孔轮询和录音。硬件范围与返回码见 [NEC8 验证说明](NEC8.md)。

[4K 显示模型](../tests/stage2-desktop/check-intel-cfl.py) 已检查模拟优先、模拟初始化中途失败、纯数字播放、第一段样本、回读失败、有限重试和重连。另在 QEMU 检查 HDA PCI、插孔、三种 HDA 录放音和两种 PlayNote 播放配置。尚未在 NEC 实机听测，物理热插拔和电源时序待验，暂不支持 MST。当前机器未安装无线网卡，Wi-Fi 不列入验收。

本轮用 fasm2 构建标准盘和 NEC8 诊断盘，各 96 MiB。[镜像检查](../tests/stage2-desktop/check-ventoy-image.py) 对两盘分别复核 SHA-256、引导器、内核、RAM 盘及 1633 个清单文件。两盘各有 937 条原生程序路径，对应 492 个独立程序文件。该数量统计安装内容，不能用于推算与 32 位原版的功能一致率。

诊断盘在 QEMU 四核、4K GOP、USB 键鼠和 HDA 配置下启动并显示报告。三组 XDPK、KTCC 调试、C-- 源码、USB 指针报告、多键盘、多指针和 HID 出错恢复测试均通过。HID 恢复覆盖键盘指示灯控制端点、鼠标和键盘重新提交请求以及连续失败后的重试上限。

## 1256. XD Pascal 源码单元、CRT 与交叉编译

[原生 XDPK](../user/xdpk/README.md) 的 C 前端支持 Pascal 单元、接口和实现的可见范围、初始化、循环引用诊断、前向声明、默认参数、指针、集合、变体记录、文件读写及嵌套过程访问外层变量。字符串改为最多 255 字节加零结尾。嵌套过程可以使用外层开放数组及其长度，尚不支持在外层过程返回后继续调用依赖其局部变量的回调。

随盘的 13 个原版示例增加了 ClrEOL_CRT、ExpSinGraph_CRT、INI_file_Read 和 GetIPAddr。TERM 支持保留光标位置的三种行清除操作。INI 和网络单元复用现有 64 位模块。客机验证覆盖 15 色图形、键盘、INI 回调和写入、IPv4、隔离 DNS 的域名不存在响应、异步取消与重试。IPv6 和部分图形库仍有缺口。

随盘还安装原版 System 和 SysUtils 单元及六份编译器源码。Common 和 Parser 显式使用 i386 目标类型宽度，Parser 在最外层没有过程标识符时跳过对应的栈帧索引。其余四份编译器源码保持上游字节。客机可以用 XDPK 编译这些源码，运行得到的 64 位交叉编译器，输出 32 位 MENUET01 文件。测试核对 Hello 的程序头、段范围和字符串，尚未运行 32 位输出。生成原生 64 位程序的编译器仍使用 TinyCC 后端，自举尚未完成。

[KTCC 文件流](../user/ktcc/streams.c) 保留执行路径中的卷号，避免把当前目录重复加在 `0:/` 前。客机回归使用安装目录中的完整路径编译并运行交叉编译器，确认它能从相邻的 `units/` 目录读取 System.pas。C 文件流测试也用带卷号的路径重新打开文件并核对二进制内容。

## 1257. NEC8 模拟录音增益

[HDA 录音路径](../kernel/drivers/audio/hda-input-apply.inc) 修正了放大器增益回读命令。Realtek 和 Conexant CX5045 的 ADC 共享增益使用索引 0，信号源选择仍按连接表执行。设置后分别回读左右声道，失败时回滚。EFI 模型覆盖共享及独立增益、无效读数和单侧写入失败。QEMU 验证了 PCI 初始化、插孔切换、双工、麦克风和输出配置，以及 ICH6、ICH9 的 PlayNote 波形。尚未确认 NEC 实机的编解码器、实际录音电平与插孔切换，详见[板载音频说明](NEC8-AUDIO.md)。本轮未添加用户态录音增益控件。当前机器没有无线网卡，Wi-Fi 暂不在验收范围内。

## 1258. 桌面容量和分段加载

桌面 FAT32 盘现为 65 MiB，保留两次壁纸写入和设置的空间。引导器优先分配连续页。内存不连续时仍用 36 MiB 首段和 BootInfo 的七个地址槽。总容量不超过 64 MiB 时沿用 4 MiB 分段，超过后用 8 MiB 分段，上限 92 MiB。内核按同一规则检查重叠、固定物理页、读写扇区及导出完整镜像。末段只使用实际需要的长度。

在本次 OVMF 配置下，128 MiB 客机分配完整桌面盘失败，实验中缩小到 1 MiB 分段仍差 3 MiB。完整镜像启动和 RDsave 测试改用 160 MiB，保留小镜像的 128 MiB 用例。标准盘已通过 160 MiB 桌面交互测试，RDsave 拒绝写回源盘，并向第二块 FAT32 盘导出 68,157,440 字节，逐字节比对通过。另用临时引导器强制进入分段分支，在 256 MiB 客机加载 65 MiB 桌面盘和尾部补零到 92 MiB 的测试镜像，均到达 K64-FOUNDATION-OK。内存检查共通过 2,230 项，块设备测试覆盖两种段长的七个地址槽、跨段读写和导出。

标准盘与 NEC8 诊断盘均用 fasm2 汇编，打包后各为 97 MiB。两张盘分别检查 SHA-256、EFI、内核、内嵌 FAT32 盘、1,645 项清单文件、49 条动态库路径和 835 个静态导入项。937 条原生程序路径对应 492 个独立程序文件。该统计不代表原版功能覆盖率。

## 1259. XD Pascal 的 18 个原版示例

已对照相邻 32 位源码树，收齐 projects2025 下全部 18 个顶层 Pascal 程序和 background.png，保留原文件字节。生成器核对文件集合、内容和安装路径。[语言前端](../user/xdpk/frontend.c) 支持数组和记录方法、按接收类型查找同名方法、接口签名检查和实例分派。方法调用会保留接收对象，临时聚合值按调用帧分配，嵌套调用使用各自的临时变量。接口引用的源对象须在调用时仍然有效。随附的 raytracer 在客机进行完整的单次采样渲染，检查 P6 头、640×480 图像长度和材质颜色。

[图形接口](../user/xdpk/README.md) 使用现有 64 位模块。文件和颜色选择器通过 PROC_LIB 返回选中值，按键释放不再重复打开颜色对话框。KTCC 在打开文件时解析相对路径中的点和父目录，切换工作目录后已打开的文件仍保持原位置。原版 PNG 从 4 位索引图转换到 BGR，再双线性缩放至 200×150，逐像素比对通过。旋转金字塔验证了透视和插值，额外检查深度遮挡、奇数宽度和偏移。TinyGL 当前同时维护一个活动上下文，尚缺两个二次曲面调用。LibImg 的格式支持和原生编译器自举仍不完整。

## 1260. 实时录音增益与电平检查

[HDA 输入增益](../kernel/drivers/audio/hda-input-gain.inc) 新增录音期间的能力查询、左右声道回读和分开调节。控制权限限于当前录音所有者。写入后核验两个声道，失败时恢复刚才的状态，回滚也失败时关闭录音。停止或进程退出时恢复会话之前的增益。EFI 模型、PCI、插孔、HDA 三种编解码器配置、AC’97 和 ICH6、ICH9 播放回归通过。

[C 电平工具](../user/reclevel/reclevel.c) 随盘安装了源文件和可直接启动的 RECLEVEL.BIN。使用 KTCC 生成程序代码并由 fasm2 封装。通过[录音测试](../tests/stage2-desktop/check-reclevel.py) 验证启动终端、客机重新编译、增益回读、静音输入和纯输出设备的错误提示。QEMU 使用空音频后端，未验证 NEC 实机电平、物理插孔或实际听感。

本轮标准盘和 NEC8 诊断盘各为 97 MiB，内含 65 MiB 桌面盘。两张盘均通过 SHA-256 校验，并逐项核对了 1,653 个文件、49 条原生动态库路径和 835 个静态导入项。938 条原生程序路径对应 493 个独立程序文件。标准盘通过 160 MiB 客机的桌面交互测试，诊断盘通过四核、4K GOP、USB 键鼠和 HDA 枚举测试。

[路径对照工具](../tools/compare-program-paths.py) 在原版清单中提取出 243 条固定程序路径，匹配 241 条。剩余两条是 HD_LOAD 下的 MTLDR 和 MTLD_F32 引导程序。此项只检查路径，无法据此计算功能复刻进度。

## 1261. KTCC 在 64 位客机中自举

桌面盘的 `/KOLIBRIOS/DEVELOP/TCC/SOURCE` 包含 33 个文件，涵盖 TinyCC 0.9.26 的 x86-64 后端、预处理器、汇编器、原生链接器、C-- 和 XD Pascal 前端以及内嵌运行库。随盘的 [BOOT.TXT](../user/ktcc/bootstrap.txt) 选择 [C 入口](../user/ktcc/bootstrap.c)、fasm2 生成的 SETJMP.O 和 libtcc1.a。生成程序沿用引导编译器的启动代码。原版的另一套命令行解析器和宿主 ELF 文件装载、输出例程不参与客机编译。工具链使用本项目的原生程序写入和目标文件处理实现。

[自举测试](../tests/stage2-desktop/check-ktcc-bootstrap.py) 的测试盘只预装 TCC、Run 和 TERM 三个可执行程序。随盘 TCC 编译第一代程序，第一代用相同的 C 源码生成第二代。两个文件均为 784,608 字节，逐字节相同。第二代编译运行 C 示例，保留失败前的产物，报告预处理错误并传回子程序退出码 37。随后由第二代编译器分别从 C 构建两个前端，新生成的 XD Pascal 和 C-- 编译器成功编译并运行原版 Hello.pas 和 Base64 示例。操作说明见 [KTCC](../user/ktcc/README.md#rebuilding-the-compilers-inside-kolibrios64)。用 Pascal 编写的原版编译器仍生成 i386 目标，尚未实现 Pascal 源码直接自举到 x86-64。

## 1262. XD Pascal 文件接口与 TinyGL

[文件测试](../tests/stage2-desktop/check-xdpk-files.py) 在客机编译并运行三个 Pascal 程序。System 的四个文件调用支持读写偏移高低位和实际传输字节数。测试覆盖跨 64 KiB 读写、4 GiB 偏移处的文件尾、截断、只读错误和混合行结束符。KolibriOS 单元增加长文件名、目录枚举、工作目录、文件大小和属性操作。文件日期使用两个 Byte 和一个 Word，时间使用四个 Byte，文件信息结构共 40 字节。

[原生二次曲面](../user/tinygl/quadrics.c) 按对象保存方向和纹理开关，改变球、柱、盘的绕序、法线和纹理坐标。生成器核对原版 TinyGL.pas 的 112 个函数签名和 458 个常量。另提供 gluDisk 和五个 GLU 常量。[客机图形测试](../tests/stage2-desktop/check-xdpk-tinygl.py) 验证内外方向、背面剔除、光照和纹理，原有 GLU0、GLU1、GLU2 也经过回归。签名核对不覆盖每个函数的全部运行行为。当前只支持一个活动上下文。

## 1263. NEC8 模拟音频输出切换

[HDA 驱动](../kernel/drivers/audio/hda-codec.inc) 切换输出时先静音离开的插针，再关闭输出。重新启用时先核对输出控制位，再按总静音和当前路由恢复插针放大器。共享的 DAC 仍可服务其他输出。模型覆盖单声道和双声道、总静音切换、设备忽略写入、异常回读和超时重试。另验证 PCI 配置、HDA 与 AC’97 录音和 ICH6、ICH9 的播放波形。NEC8 物理插孔、扬声器是否漏音和 DP 显示器音频仍需实机确认，详见 [NEC8 音频](NEC8-AUDIO.md)。

两张 fasm2 成品镜像各为 99 MiB，内含 67 MiB 桌面盘。两张盘均通过 SHA-256 校验和 1,687 个清单文件的内容比对，覆盖 49 条动态库路径和 835 个静态导入项。标准盘在 160 MiB 客机内通过桌面交互测试，直接从镜像编译两代 TCC 后用第二代运行 Hello.c，求和结果为 55。RDsave 在单独测试中拒绝覆盖源盘，向第二块 FAT32 盘导出 70,254,592 字节，逐字节核对通过。NEC8 诊断镜像在 QEMU 下报告四核在线、4K GOP、USB 键鼠和 HDA 编解码器。

## 1264. XD Pascal 原生 x86-64 自编译

新增[原生 Pascal 编译器](../user/xdpk/native/XDPK.pas)。沿用原版扫描器和解析器，代码生成器按 64 位指针、8 字节栈槽和 32 位 Integer 生成机器码。链接器写入 K64APP01 头、fasm2 汇编的[启动模板](../user/xdpk/amd64/runtime.asm)、代码和初始数据。System 单元支持控制台行编辑、文件偏移读写和私有堆。启动模板清零控制台调用的模式参数，避免上次文件传输的长度干扰终端输出。

桌面盘目录为 `/KOLIBRIOS/DEVELOP/XDPASCAL/NATIVE/`。编译器 X64.KEX 需要旁边的 UNITS 目录。构建种子时，[生成脚本](../tools/xdpk_native.py)使用宿主 XDPK 前端和 Clang 执行 Pascal 编译器，再用 fasm2 重建其输出。普通构建直接汇编已生成的文件。修改后端请编辑 Pascal 源文件并运行 `python3 -B tools/gen-ktcc.py`。

[客机自编译测试](../tests/stage2-desktop/check-xdpk-native.py)只提供 Run、TERM、X64.KEX、单元、模板和源码。随盘编译器、第一代和第二代的 203,634 字节完全相同。最后一代通过递归、浮点、重叠复制、负下标、动态指针、原版命令行参数和退格编辑测试。编译错误保留原输出，目标为 Pascal 源码时拒绝覆盖。原生后端尚缺图形单元和原 i386 外部调用约定。原有 32 位交叉编译器单独保留。

## 1265. 原版 2026 示例与开发工具

[11 份 Pascal 示例](../user/xdpk/projects2026)逐字节保留原版源码。随盘 XDPK 的 C 前端检查两段内嵌 i386 指令的完整常量和过程签名，分别绑定键盘模式和扬声器接口。[客机测试](../tests/stage2-desktop/check-xdpk-2026.py)逐个编译并检查窗口、绘制和退出，另检查 XDRUSH 暂停、恢复、加速、松键和 80 Hz 提示音。

新增 [Pascal 版 SPEDump](../user/spedump/SPEDump.pas)，保留现有 C 程序。通过随盘 XDPK 编译，检查头、节表、导入导出、截断文件、非法偏移和缺少终止符。文件上限为 63 MiB，给运行库预留堆空间。路径上限为 255 字节。h2d2b 补齐拖选、越界选择、Shift 选区和 Insert 覆写，增加双击全选及小键盘回车。USB 键鼠专项和既有进制转换测试均通过。

## 1266. NEC8 外置功放控制

[HDA 模拟输出](../kernel/drivers/audio/hda-codec.inc)对声明 EAPD 能力的插针执行写后回读，保留平衡输出与左右互换位。遇到全 1 应答、控制位丢失和超时，逆序关闭输出，尝试恢复先前状态。插孔和外置功放模型、PCI、录放音、DP 回退及两种 PlayNote 配置通过。实机的板级供电、插孔布线和声音仍待确认。当前机器未装无线网卡，验收范围见 [NEC8](NEC8.md)。

本轮 fasm2 标准盘和 NEC8 诊断盘各 99 MiB，内含 67 MiB 桌面盘。两盘均通过 SHA-256、1,709 个清单文件、49 条库路径、835 个静态导入项及原生 Pascal 启动模板的校验。939 条原生路径对应 494 个程序文件，路径数不代表功能完成比例。标准盘在 160 MiB QEMU 中通过 USB 输入、文件浏览、多窗口和焦点切换。诊断盘在四核 QEMU 中通过 4K GOP、USB 键鼠和 HDA 插针报告检查。TinyCC 客机自编译连续两代结果相同，并能重建 XD Pascal 前端和 C-- 编译器。

## 1267. Pascal 编译器调用 x86-64 模块

[代码生成器](../user/xdpk/native/CodeGen.pas)将 stdcall 和 cdecl 声明映射到 SysV AMD64。标量参数按类型分配到通用寄存器、XMM 寄存器和调用栈。Pascal 过程入口将参数转换到本地栈帧。修复一字节和两字节记录的返回指针截断，以及 Double 返回值占用多余栈槽的问题。支持有符号步长的 Inc、Dec 和按元素大小调整的指针步长。扫描器新增圆括号星号注释，并拒绝未闭合注释、源码内的 NUL 和程序结束后的多余文本。

[ABI 客机测试](../tests/stage2-desktop/check-xdpk-native-abi.py)由 fasm2 构建独立模块。跨模块和本地 Pascal 测试都覆盖 9 个普通参数、10 个浮点参数、栈上的 5 个溢出参数、16 字节对齐、var 写回和浮点返回。另验证模块同步回调 Pascal。结构体按值传递及任意外部线程回调仍不支持。

## 1268. 原生 Pascal 的文件、控制台与窗口

[System](../user/xdpk/native/units/System.pas)通过 [fasm2 启动模板](../user/xdpk/amd64/runtime.asm)保留完整 64 位寄存器。文件读写按 64 KiB 分块，同次请求核对同一介质代数。文件测试包含大偏移、短读、错误状态、行尾、数值和布尔文本。原生 X64 和 XDPK 均能编译并执行同一份 [SPEDump](../user/spedump/SPEDump.pas)，检查正常与损坏的 SPE 输入。

[CRT](../user/xdpk/native/units/CRT.pas)与 System 共用缓冲输入。原版 ClrEOL 和 ExpSinGraph 检查清行、光标、15 色和绘点，另测扩展键与缓冲混读。[KolibriOS](../user/xdpk/native/units/KolibriOS.pas)接入窗口绘制、计时等待、键鼠事件、线程信息和模块符号查询。Just_Window 与 Mouse_Test 在只装原生编译器的客机中编译运行，检查窗口外观、键盘、客户区坐标和鼠标三键。

## 1269. 原生 Pascal 的 TinyGL 及 2026 示例

[TinyGL 单元](../user/xdpk/native/units/TinyGL.pas)沿用原版接口，通过原生模块和 Pascal 适配过程连接现有 C 渲染器。测试覆盖 Pyramid 旋转、奇数行距、切换缓冲区、深度、纹理和二次曲面。当前只有一个活动上下文，部分 Double 图元参数在模块边界转为 Single。

[2026 测试](../tests/stage2-desktop/check-xdpk-2026.py)增加 `--native`。11 个原版程序全部在 QEMU 内编译、绘制动画并关闭。XDRUSH 两个 i386 系统调用包装按完整字节和类型签名绑定，验证暂停、恢复、加速键的按下与松开和 80 Hz 提示音。宿主生成器另用原生后端编译 13 个 2025 示例、11 个 2026 示例和 SPEDump，检查 8 种错误输入不会破坏上次产物。原生编译器的 LibImg、INI、网络和对话框单元仍待移植。

## 1270. NEC8 外接 DisplayPort 数字声道

[数字输出驱动](../kernel/drivers/audio/hda-dp.inc)按插针和音频功能组的能力选择 0 dB 档。写入前保存原增益和静音状态，启用后逐声道核对。配置失败、拔线和关闭时分别恢复。镜像播放失败保留模拟输出，纯数字重试期间保留首批 PCM 样本。4K 显示与 DP 音频模型、PCI、模拟插孔、录放音和 ICH6、ICH9 播放用例通过。硬件范围与未验证事项见 [NEC8 音频](NEC8-AUDIO.md)。

本轮 X64.KEX 大小 213,481 字节。QEMU 中连续两代自编译产物与该种子逐字节一致。生成器核对 TinyGL 的 112 个绑定和初始化过程、458 个常量、84 个原生模块符号。两张 fasm2 镜像各 99 MiB，通过 SHA-256、1,712 个文件、49 条库路径、835 个静态导入项及启动模板校验。标准镜像通过 160 MiB 桌面交互和多窗口测试。诊断镜像在四核 QEMU 中通过 4K GOP、USB 键鼠、HDA 和模拟插针报告测试。此结果未覆盖 NEC 真机。

## 1271. 原生 Pascal 调用模块和嵌套回调

[启动模板](../user/xdpk/amd64/runtime.asm)将程序上下文写入进程私有区。[原生过程入口](../user/xdpk/native/CodeGen.pas)保存外部调用者的 R12 到 R15，加载 Pascal 上下文，返回时还原寄存器。[ABI 测试](../tests/stage2-desktop/check-xdpk-native-abi.py)用独立模块改写四个寄存器后回调 Pascal，核对全局计数及寄存器恢复。链接器拒绝缺少回调入口的旧模板，保留已有目标文件。仅支持全局过程的同步回调。

新增 [Libs](../user/xdpk/native/units/Libs.pas)、[LibINI](../user/xdpk/native/units/LibINI.pas) 和 [Network](../user/xdpk/native/units/Network.pas)。[客机测试](../tests/stage2-desktop/check-xdpk-units.py)验证堆分配、扩容、释放、按名字解析旧式导入表和缺失符号处理。原版 INI 示例在枚举节时逐节枚举键，保留调用者路径，并在文件缺失时从 /SYS/SETTINGS 回退到 /SETTINGS。有线网络测试覆盖 IPv4、DNS 正常与不存在的域名、异步查询、取消和重试。

## 1272. 图像库、系统对话框与原版示例

[图像模块](../user/xdpk/img/bridge.c)复用 KTCC 和 XD Pascal 的 C 实现。普通构建用 fasm2 汇编生成文件，输出 8 KiB 的 LIBIMG.K64。Pascal 侧绑定 12 个接口。[图像测试](../tests/stage2-desktop/check-xdpk-libimg.py)逐点对照原版索引 PNG 缩放后的 30,000 个像素，验证旋转、翻转、PNG 和 BMP 往返及 PNM 编码。支持 PNG、BMP、JPEG 读取和 PNG、BMP、PNM 编码，其他格式保留常量。[KTCC 测试](../tests/stage2-desktop/check-ktcc-libimg.py)在静态库同盘时用 `-llibimg` 链接 8 个命名导入并执行。完整 clayer API 仍用 `-limg`。

[对话框测试](../tests/stage2-desktop/check-xdpk-dialogs.py)验证 OpenDlg、ColorDlg 和 ProcLib 的文件过滤、打开、保存草稿、选目录、选色、取消和重绘。系统选择器自行决定窗口尺寸、位置和启动程序。兼容字段暂不控制这些参数。

原生 X64.KEX 为 213,766 字节。QEMU 中连续两代自编译产物均与种子逐字节一致。原版 2025 年 18 个、2026 年 11 个示例均由原生编译器在客机内编译运行。原版 raytracer 每像素一条光线，检验 640×480 PPM 和场景颜色。原生开放数组重映射下标并支持转发和原位写回，需显式传长度。动态长度和越界退出 201 由原有 C 前端测试覆盖。宿主检查另编译 SPEDump 并拒绝 8 个错误输入和旧版模板。

## 1273. NEC8 模拟录音启动检查

[录音驱动](NEC8-AUDIO.md)检查插针方向、偏压、ADC 格式、流标签和起始通道。旧版模型复现插针快照无效、线路输入偏压未撤、起始通道错误和格式错误。新版在回读不符时返回 EIO、回滚路由并阻止 DMA 启动。EFI 模型、三类 QEMU HDA 设备、PCI、插孔与功耗、4K DP 和两种 ICH 配置的 PlayNote 通过。I219 模型检查固件配置回退、SMBus 恢复、PHY 协商和双向收发。当前机器未装无线网卡，Wi-Fi 不在验收范围。实际板级接线、录音信号、DP 链路和物理 USB 端口仍需实机验收。

七个新增 Pascal 单元逐项对照原版 136 项公开声明和常量。KTCC 从 44 个库生成含 543 个命名导出的定义文件。两张 fasm2 镜像各 99 MiB，内含 67 MiB 桌面盘，均通过 SHA-256 和 1,721 个清单文件的内容校验。50 条动态库路径、835 项静态导入和 939 条原生程序路径对应的 494 个独立程序通过检查。程序数量用于核对打包范围，功能一致性按具体用例验收。

标准盘在 160 MiB QEMU 中通过桌面启动、USB 输入、窗口焦点、拖动、最小化和文件浏览。NEC8 诊断盘在四核 QEMU 中以 3840×2160 GOP 启动，自动显示 USB 键鼠、HDA 编解码器与模拟插针报告。独立 USB 用例覆盖键盘 LED 控制端点恢复、键鼠重新接收报告、拔插鼠标、热插拔集线器和跨 xHCI 控制器重新接入。注入首个控制器命令失败后，第二个控制器仍可处理键鼠输入和设备重接。

## 1274. 原生 Pascal 数组长度和下标检查

[参数布局](../user/xdpk/native/Common.pas)为每个 Pascal 开放数组传递地址和元素数。数组在接收方从 0 开始编号。[解析器](../user/xdpk/native/Parser.pas)支持通过嵌套过程、过程变量和多次转发查询 Low、High、Length 和 SizeOf。字符串按结束符计算长度，固定字符数组返回声明的元素数。var 参数写回原数组，值参数在被调用方复制并在正常返回或 Exit 时释放。cdecl 和 stdcall 的数组引用仍按原生指针传递，调用者显式传长度。

[下标计算](../user/xdpk/native/CodeGen.pas)先减去下界，再用无符号比较检查固定数组和开放数组。越界时以 201 退出。裸指针没有长度信息。[系统单元](../user/xdpk/native/units/System.pas)将 Move 和 FillChar 改为按字节访问，消除对 256 字节字符串的错误依赖。[客机测试](../tests/stage2-desktop/check-xdpk-arrays.py)覆盖不同长度的同组参数、负下界、嵌套访问、间接调用、值副本、原位写回、跨 256 字节的重叠移动、原生 C 调用和上下界错误。宿主生成器编译 30 个程序，拒绝 12 个错误输入和旧启动模板。

## 1275. GIF 多帧解码和 meForth 编译词

[图像实现](../user/xdpk/libimg.h)通过 CNV_GIF.K64 读取 GIF87a 和 GIF89a。按画布合并局部帧，处理交错扫描、透明、保留上一帧、恢复背景、恢复前一画面和零延时过渡。Delay 的单位为百分之一秒。合成图像超过 256 色时从索引转为 BGR24。原生 LIBIMG.K64 为 12 KiB。[测试](../tests/stage2-desktop/check-xdpk-libimg.py)核对逐帧像素、延时、前后指针、257 色回退、图层释放及原版 PNG 缩放结果。原版 libimg/gif/gif.asm 的编码入口直接返回失败，复刻范围内只需 GIF 解码。

[meForth](../user/meforth/README.md)用现有 C-- 实现加入 POSTPONE、[COMPILE]、COMPILE,、STATE、?COMP、FIND、SFIND、@EXECUTE 及双单元和字符串字面量。fasm2 汇编的程序为 30,045 字节。[客机用例](../tests/stage2-desktop/check-meforth.py)执行原版 MEFORTH.F 的计数字符串宏和 picture.f 的 ENDOF、ENDCASE，验证编译错误恢复和既有窗口、键盘与扬声器行为。完整 picture.f 仍依赖未移植的图形接口。

## 1276. NEC8 录音电源状态

[输入电源控制](../kernel/drivers/audio/hda-power.inc)在录音流和缓冲区准备完成后才唤醒独占部件。旧版在选路、停止、ADC 绑定回读超时三种情况下都可能留下四个 D0 请求。新版在停止、退出或启动失败后逆序恢复 ADC、选择器、混音器和输入插针的原电源请求，逐个回读并在个别部件出错时继续清理。EFI 模型验证 D3、D1、D2、D3 请求的恢复。PCI、插孔和功耗、4K DP 与两种 ICH 配置的音频回归通过。三种 QEMU HDA 录音测试首次并行运行等待桌面超时，隔离重跑全部通过。实机电源状态、实际功耗和信号质量尚未验证。

## 1277. 编译器交叉验证

新 X64.KEX 为 233,690 字节。在 QEMU 内连续两代自编译都与种子逐字节一致。13 组原生 Pascal 测试通过，覆盖全部 18 个 2025 示例、11 个 2026 示例，以及文件、控制台、窗口、库调用和回调。原版排序和矩阵程序未改源码。检查包含 640×480 光线追踪场景、30,000 个 PNG 缩放像素及 XDRUSH 的暂停、恢复、加速和扬声器输出。

[KTCC 自举测试](../tests/stage2-desktop/check-ktcc-bootstrap.py)从随盘 C 源码生成两代各 792,912 字节的编译器，两份程序逐字节一致。第二代编译运行 C 示例并验证错误保护，随后从源码构建 XD Pascal 和 C-- 前端。生成的两个前端分别编译运行原版 hello.pas 与 Base64 编码示例。

标准盘和 NEC8 诊断盘均由 fasm2 构建，各 99 MiB，内含 67 MiB 桌面盘。两盘通过 SHA-256、1,721 个文件、50 条库路径和 835 个静态导入项检查，939 条原生程序路径对应 494 个程序文件。标准盘通过桌面交互回归，并[直接使用成品盘](../tests/stage2-desktop/check-packaged-desktop.py)编译运行 INI_file_Read 和 SpiralMat，核对系统鼠标速度和矩阵输出。KTCC 在成品盘上生成共享库及调用程序，通过 Unicode 计数检查。诊断盘在四核 QEMU 中以 4K GOP 启动并显示 USB 键鼠、HDA 编解码器及模拟插针报告。

## 1278. Free Pascal 工具和示例

[EXE2KOS](../user/fp/exe2kos/EXE2KOS.pas)保留原版 i386 PE32 转 MENUET01 的布局。按映像基址和节 RVA 放置原始数据，按虚拟节末尾计算参数区、路径区和栈。可省略输出名，拒绝覆盖输入或内容完全相同的文件。扩展的 PE32+ 转换仅接受按 K64 ABI 静态链接的程序。[fasm2 启动代码](../user/fp/exe2kos/start64.asm)将可写节装入私有数据区并清零 BSS。没有 Windows 加载器。

[客机测试](../tests/stage2-desktop/check-exe2kos.py)用 X64 和 XDPK 分别从同一份 Pascal 源码编译。对乱序节和超过 64 KiB 的空洞逐字节核对 32 位输出。两个转换器产出的 64 位程序都在 QEMU 中运行，读取初始化数据、写入可写节并检查 BSS。八种错误样本均保留已有输出。输入和 32 位输出上限为 16 MiB，原生输出上限为 2 MiB。

[示例](../user/fp/examples/README.md)沿用 Pascal。EXAMPLE 的窗口增宽 16 像素以容纳完整俄文标题。RAY 保留 320×200 高度图和 128 色调色板，与另一份同名应用分开安装。[客机回归](../tests/stage2-desktop/check-fp-examples.py)核对俄文显示、两种按键音高、地形投影、旋转、移动和退出。EXE2KOS、EXAMPLE 和 RAY 分别为 40,732、44,204 和 51,994 字节。客机 X64 编译结果与 fasm2 预装版本逐字节一致。当前使用 XD Pascal，完整 Free Pascal 编译器及 RTL 尚未移植。

## 1279. LibImg 的 PBM、PGM 和 PPM

[C 图像实现](../user/xdpk/libimg.h)在 XD Pascal 两条路径中提供 P1 至 P6 读写。PBM 每行独立补位，灰度和 RGB 样本按最大值归一化。16 位输入按大端读取，内部保存为 8 位。默认编码为二进制，另支持原版预留的 ASCII 选项。[测试](../tests/stage2-desktop/xdpk-libimg-pnm.pas)覆盖注释、CRLF、二进制首字节为空格或井号、非整字节行宽、坏样本和往返。两套客机回归均通过，LIBIMG.K64 保持 12 KiB。

## 1280. NEC8 模拟播放的 DAC 回读

[播放模型](../tests/stage2-desktop/hda-output-model.inc)复现旧版 DAC 忽略格式写入时仍开启扬声器的问题。[驱动](../kernel/drivers/audio/hda-codec.inc)在开针前检查 DAC 格式、流标签、起始通道和多连接选源。回读不符或超时会尝试解绑本轮涉及的 DAC。共享和双 DAC 回滚、故障重试、4K DP 音频回退、三类 QEMU HDA 录放音和 ICH6、ICH9 WAV 播放通过。失联设备无法保证解绑成功，清理不恢复原有格式、选源、增益和电源。实机模拟输出、耳机插拔和显示器音频仍需[真机验收](NEC8-AUDIO.md)。未装无线网卡，Wi-Fi 暂不纳入。

## 1281. 成品盘与编译器回归

标准盘和 NEC8 诊断盘经 fasm2 重建，各 100 MiB，含 68 MiB 桌面盘。两盘通过 SHA-256 和 1,730 个清单文件内容检查。944 条原生程序路径对应 497 个程序文件，50 条动态库路径和 835 项静态导入检查通过。程序文件数包含工具和示例，不代表移植完成比例。

[标准盘](../tests/stage2-desktop/check-packaged-desktop.py)通过 USB 键鼠、文件浏览、焦点、拖放、最小化和多任务回归。盘内 KTCC 编译并运行共享模块和客户端，X64 编译运行 INI 和矩阵示例。[诊断盘](../tests/stage2-desktop/check-nec8-image.py)在四核 QEMU 以 3840×2160 启动，自动显示 USB 键鼠、HDA 编解码器和模拟插针信息。独立 KTCC 自举产生两代完全相同的 799,424 字节程序，继续从源码构建 XD Pascal 和 C-- 并运行示例。

## 1282. TinyCC 自带示例和 tcclib.h

[五个示例](../user/ktcc/examples)对应原版 `programs/develop/ktcc/source/examples`。EX1、EX3、EX5 与原文件逐字节一致。EX2 拒绝超出数组容量的输入。EX4 改用系统调用 175 读取桌面宽度、高度和色深。五个程序都用随盘 C 编译器的 `-run` 在客机执行通过。

[生成器](../tools/gen-ktcc.py)从原版 tcclib.h 提取 47 个函数，分别用隐式运行库和显式 libc.a 链接检查。新增分配式格式化、描述符输出和[动态加载接口](../user/ktcc/dlfcn.c)。K64LIB 查找使用精确的导出名。同一规范化路径复用模块并计数。全局作用域按加载顺序搜索通过此接口公开的模块。RTLD_LAZY 和 RTLD_NOW 都在打开时绑定依赖。错误信息按线程隔离。[客机专项](../tests/stage2-desktop/check-ktcc-tcclib.py)检查两种链接方式、参数跨寄存器与栈、嵌入零字节、引用计数、重复卸载、线程错误和失效句柄。原有 175 项 libc.def 链接、缓冲、定位、重定向、临时文件、scanf 与 vscanf 回归通过。

## 1283. 内核管道访问模式和 C 流

[SYS_PROCESS 89](../user/common/pipe.inc)查询当前进程拥有的端点，读端返回 1、写端返回 2、本地双向端点返回 3。未知、已关闭或已转给其他进程的端点返回 -3。管道句柄从 4 开始分配，避开标准流 0 至 2。四核 [Ring 3 测试](../tests/stage2-desktop/pipe-probe.inc)检查访问方向、所有权转移和双向端点，原有进程、文件系统及模块加载回归通过。

[fdopen](../user/ktcc/streams.c)检查模式并接管原生端点，拒绝对同一端点重复包装。关闭时刷新输出并释放端点。管道输入避免预读阻塞，支持 EOF、ungetc 和双向通信。网络库的 socket 索引属于独立表，磁盘文件仍用路径打开。

## 1284. ar 成员顺序与重复成员

[ar](../user/ar/README.md)保留 C 实现，按原版 binutils 逐个处理成员。增加 m 移动、a/b/i 相对定位、dN/xN 指定同名成员的序号。缺失定位成员时追加。删除或提取前验证所有指定序号。[客机回归](../tests/stage2-desktop/check-ar.py)覆盖长名、成员顺序、重复成员、索引重建及错误保护，移动后由 KTCC 链接并运行程序。

## 1285. NEC8 播放选源和 DAC 回滚

[模拟输出驱动](../kernel/drivers/audio/hda-output.inc)记录本次探测改写的选源、DAC 格式、流标签和起始通道。共享节点只配置一次。按原版写入格式前等待 1 ms。失败时按相反顺序恢复修改，回读确认不符时重试一次。旧版在选源设置生效但应答丢失时将格式、流和通道、选源由 4011/52/02 留在 0011/00/01。新驱动在相同模型下恢复原值。

[故障模型](../tests/stage2-desktop/hda-output-model.inc)共 27 例通过。另验证 PCI、4K DP 镜像与回退、三类 HDA 录放音和 ICH6、ICH9 播放。模型验证了延时请求和次序。真实时序和 NEC8 声音仍需实机确认。失联时无法保证恢复，模拟播放增益、电源及原插针控制值尚未纳入回滚。

## 1286. objcopy 节操作和 fasm2 对象

[原生 objcopy](../user/objcopy/README.md)用 C 增加 ELF64 的 --add-section、--update-section 和 --dump-section。支持 fasm2 将节名和符号名放在同一字符串表。导出读取原输入，拒绝更新后会截断重定位写入的节。[五组客机检查](../tests/stage2-desktop/check-objcopy.py)全部通过，包含新增 24 条命令。修改 .text 并添加 .rodata.objcopy 后由 KTCC 链接并运行。多输出逐文件提交，后续 I/O 错误不会撤销已完成的导出。路径冲突检查不能识别所有 FAT 长短文件名别名。

## 1287. 编译器自举和成品盘

KTCC 在客机中连续编译两代，均为 808,336 字节，逐字节一致。重建结果编译运行 C 示例、XD Pascal 和 C-- 前端，通过错误保护和子程序退出状态检查。标准盘直接编译 counter.k64 及两个 C 客户端。[运行时加载示例](../user/ktcc/module/dynamic.c)按名称查找函数和可写计数器，核对重复打开时共享状态、最后一次关闭后重新加载清零。另通过 Pascal INI、矩阵、USB 输入、文件浏览和多窗口回归。

标准盘和 NEC8 诊断盘均由 fasm2 构建，各 100 MiB，含 68 MiB 桌面盘。两盘通过 SHA-256 和 1,738 个文件内容校验，含 50 条库路径、835 个静态导入、944 条原生程序路径和 497 个程序文件。新增 TinyCC 示例以 C 源码随盘安装。标准内核、KTCC、libc.a、ar、objcopy、strip 与隔离测试产物逐字节一致。诊断盘在四核 QEMU 下以 3840×2160 GOP 启动，自动显示 USB 键鼠、HDA 编解码器和模拟插针报告。

## 1288. TinyCC 原版回归与 x87 精度

[客机批处理](../tests/stage2-desktop/check-ktcc-upstream.py)首轮 92 项有 6 项差异。修正 int main 自然结束时的退出状态，原有显式 return 仍直接跳至函数尾声。[数字格式化](../user/ktcc/format-number.c)按 SysV 从栈读取 long double，用 64 位尾数和扩展指数直接生成十进制，支持 %Lf、%Le、%Lg 和大写形式。其余差异来自源码换行、文件末尾换行和 UTF-8 示例的旧参考值，详见[测试说明](TESTING.md)。

补充测试发现长十六进制尾数会丢失高位。[常量解析](../user/ktcc/binary-float.c)保留最高 64 位、舍入位和后续非零标记，分别按 binary32、binary64、x87 精度处理半数取偶、进位和次正规数。原例 0x1.0000000000000002p63L 现输出 9223372036854775809。原版 tests2 和 pp、变长数组、显式和隐式退出共 95 项通过。另核对 12,000 组 binary64 与宿主 snprintf，原版 stdio、libc、文件和数学示例通过。

## 1289. 内存模块和嵌入式 KTCC

[SYS_PROCESS 90](../user/common/library.inc)接受 RSI 指向的未压缩 K64LIB 及 RDX 字节数。内核检查用户地址，复制到私有缓冲区，复用现有校验、递归依赖、回滚和 RX、RW/NX 分页。四核[原生探针](../tests/stage2-desktop/library-probe.inc)已覆盖错误恢复和源缓冲区独立性。

[libtcc.a](../user/ktcc/embed.c)复用原 C 前端、目标文件读写和模块链接器。库索引与原头文件 19 个接口一一对应。外部函数通过跳转桩调用。原版 libtcc_test.c 在运行时编译字符串、回调 add 并计算 fib(32)。另通过原版 ABI 测试启用的 19 项、连续创建和释放 12 个上下文、错误回调、ELF64 目标文件读写与 tcc_run。

同进程仅支持一个活跃上下文，调用方需串行使用。内存重定位由系统分配地址，单模块上限为 64 KiB。调用方指定可执行地址、全部命令行选项、预处理输出和直接生成可执行文件尚未接入库接口。生成代码可使用所在进程的权限。

## 1290. 归档与符号编辑

[C 版 ar](../user/ar/README.md) 支持 MRI 交互及脚本输入，涵盖建库、合并、替换、删除、目录、提取和保存。[专项测试](../tests/stage2-desktop/check-ar-mri.py)验证 SDK 归档成员、顺序、索引及失败保护，普通 ar 可重读和修改新库。

[objcopy](../user/objcopy/README.md) 补充 ELF64 局部化、全局化和弱绑定，支持 ELF64 与 AMD64 COFF 的单项改名、批量映射及前缀。objcopy 和 strip 均能保留文件记录。[35 条客机命令](../tests/stage2-desktop/check-objcopy-symbols.py)检查原始重定位、交换名称、冲突保护以及 KTCC 实际链接运行。规则总数限 128，映射文件合计限 64 KiB。保护检查仍无法识别所有 FAT 长短文件名别名。

## 1291. NEC8 模拟播放增益与静音恢复

[声卡驱动](../kernel/drivers/audio/hda-output.inc)逐声道保存原增益及静音位，核对写入，发生错误时逆序恢复。新增 [16 组故障模型](../tests/stage2-desktop/hda-gain-model.inc)和原有 27 组播放路由模型通过。旧版对照复现了 EAPD 读取失败后增益被改写的问题。录音、PCI、AC’97、4K DP 模型及回退回归通过。ICH9 首次 WAV 相似度 0.972，低于 0.98，按原门槛连续复测三次通过。首次偏差原因未确认。

通信失效或硬件持续忽略写入时，驱动无法保证还原。播放电源和原插针控制值尚未纳入回滚。NEC8 未安装无线网卡，当前验收跳过 Wi-Fi。模拟器结果不能确认实机声音、DP 刷新率或所有主板选件的兼容性。

## 1292. 编译器自举与两种成品盘

随盘源码在客机中自举两代 KTCC，各 810,080 字节且逐字节相同。第二代重建并运行 XD Pascal 与 C--。原版 libtcc_test.c 使用随盘静态库以及从 EMBED.C 重建的目标文件均得到 fib(32) = 2178309 和 add(32, 64) = 96。标准盘直接通过 -ltcc 链接并执行该示例。动态计数器、Pascal INI 和矩阵、文件浏览、USB 键鼠和多窗口回归通过。

标准盘与 NEC8 诊断盘使用 fasm2 构建，各 100 MiB。两份 SHA-256 均通过校验。1,543 项清单展开为 1,742 个文件，含 50 条原生动态库路径、835 个静态导入、944 条原生程序路径和 497 份程序文件。标准内核、KTCC、libc.a、libtcc.a、ar、objcopy 和 strip 与各自专项测试的产物逐字节相同。四核 QEMU 用诊断盘启动至 3840×2160 GOP，自动报告 USB 键鼠、HDA 编解码器和模拟插针。

后续需核对原版 tcctest.c 综合测试、库接口的其他输出模式、静态库选择和自定义外部数据引用。当前程序路径数包含别名，不能据此推算原版功能覆盖率。

## 1293. libtcc 输出模式与静态库选择

[嵌入式编译器](../user/ktcc/embed.c)现支持原头文件的五种输出类型。可执行文件复用[命令行链接器](../user/ktcc/main.c)的入口选择、导入表、分段与重定位，并嵌入由 fasm2 生成的 224 字节启动代码。预处理可接收字符串和文件，直接写标准输出。库调用返回链接错误后，已有输出文件仍可执行。静态库支持按未定义符号提取或整库加入。

[客机专项](../tests/stage2-desktop/check-ktcc-libtcc.py)调用了全部 19 个公开接口。普通程序经 CRT 输出 answer=42 并返回 37，无 CRT 的 _start 返回 91。另验证自定义外部变量的直接访问和静态指针、按名字加载新生成的 K64LIB03、头文件搜索路径、宏定义及取消、原版 ABI 测试、原版 libtcc_test.c 和从随盘源码重建。单活跃上下文、64 KiB 内存模块、有限选项和系统指定映射地址等约束仍在。

## 1294. TinyCC 综合测试与运行库

参照原版 lib/alloca86_64.S，用 [fasm2](../user/ktcc/fasm/alloca.asm) 实现 SysV 栈分配，按 16 字节对齐，放入 libtcc1.a。[C 格式化实现](../user/ktcc/format-print.c)补充 GNU 长整数格式、%C、%S、%lc 与 %ls。宽字符按 Unicode 标量编码为 UTF-8，针对字符串的精度不会切断一个字符。

[原版 tcctest.c](../tests/stage2-desktop/check-ktcc-tcctest.py)默认 622 行，GCC_MAJOR=4 启用额外 C99 用例后 644 行。直接执行、扩展配置、ELF64 中间文件、两代自举编译器和静态链接全部通过与 x86-64 Clang 的比较。宿主整数长度修饰符和指针表示处理见[测试说明](TESTING.md)。95 项 tests2、pp 与附加用例、12,000 组 binary64 格式化对照通过。两代自举编译器均为 812,224 字节，逐字节一致。第二代能重建和运行 XD Pascal 及 C--。

## 1295. 归档索引和整库编辑

[C 版 ar](../user/ar/README.md)能为普通 AMD64 COFF 与 ELF64 混合库生成 GNU 符号目录，验证辅助记录、长名、重定位溢出计数及弱外部回退链。[专项](../tests/stage2-desktop/check-ar-coff.py)覆盖 21 种损坏输入、Clink、MRI、KTCC 选择性提取以及宿主 Clang MSVC 对象和 lld-link 消费客机归档。暂不支持 BigObj、短导入对象及微软双索引库。

[C 版 objcopy 与 strip](../user/objcopy/README.md)支持逐成员编辑普通归档。改名或调整绑定后重建原有索引，保留长名、同名成员和普通数据。32 条归档命令与 35 条符号命令在客机通过。整库上限 4 MiB、4096 个成员。薄归档、BSD 扩展名、64 位目录和直接对整库执行 --dump-section 或 -O binary 仍未接入。

## 1296. 内核解压内存模块

[SYS_PROCESS 90](../kernel/app/library.inc)现接受原始和 KPCK 压缩的模块。用户缓冲区经过范围检查和私有复制后，复用按路径加载的解压、布局校验和依赖解析。压缩输入和解压后模块均限 64 KiB。双核 KPCK 探针验证损坏输入、连续失败回滚和嵌套压缩依赖。四核原生进程、文件系统与库回归通过。

## 1297. NEC8 模拟输出插针恢复

[声卡驱动](../kernel/drivers/audio/hda-codec.inc)在初始化和切换输出路径时先保存各插针完整控制值。原值读取失败时跳过写入。写入后失去应答也会尝试还原。某针恢复失败时继续处理其余插针，并尝试对失败节点局部静音。[15 组新增故障](../tests/stage2-desktop/hda-pin-rollback-model.inc)、既有 27 组路由和 16 组增益测试均通过。PCI、4K DP 回退、HDA 与 AC’97 录放音、ICH6 和 ICH9 WAV 验证通过。

未在 NEC8 实机听测。控制器失联、硬件拒绝写入或缺少独立静音能力时，驱动无法保证完全恢复。播放电源状态回滚及实机板级功放、插孔和 DP 音频仍需继续核对。

## 1298. 工具链更新后的成品盘回归

fasm2 构建的标准盘与 NEC8 诊断盘各 101 MiB，桌面内存盘为 69 MiB。两份镜像均通过 SHA-256 和分区内容校验。清单展开为 1,743 个文件，包含 50 条原生动态库路径、835 个静态导入、944 条原生程序路径和 497 份程序文件。路径包含别名。标准内核、KTCC、libc.a、libtcc.a、libtcc1.a、ar、objcopy 和 strip 的打包输入与专项验证产物逐字节相同。

| 本轮镜像 | SHA-256 |
| --- | --- |
| 标准盘 | `add3ccf16f16f75324ecb4890f4c67169af860726d191530bcc741a5d8033a48` |
| NEC8 诊断盘 | `263acdfe591ef46590b767950507f46b0447cb6a955ce946a3a3407bed47e9f5` |

[标准盘回归](../tests/stage2-desktop/check-packaged-desktop.py)在 QEMU 中验证文件浏览和翻页、多窗口焦点与最小化、后台任务推进、Pascal 读取 INI 和矩阵运算、动态计数器重载及原版 libtcc 示例。示例返回 add(32, 64) = 96。[诊断盘回归](../tests/stage2-desktop/check-nec8-image.py)在四核 QEMU 上验证 3840×2160 GOP、USB 键鼠、HDA 编解码器和模拟插针报告。NEC8 实机的 DP 输出与音频仍待验证。当前机器未安装无线网卡，Wi-Fi 暂不列入移植与验收范围。

## 1299. KTCC 外部目标文件和归档链接

[ELF64 读取器](../user/ktcc/object.c)保留 Clang 的 .eh_frame 和关联重定位，拼接可合并常量，将 GOTPCRELX 和 REX_GOTPCRELX 按无需指令优化的 GOTPCREL 处理。非装载的 .debug_*、.comment、非执行栈声明和 LLVM 地址标记不进入运行映像。指向已丢弃节的运行时引用会导致链接失败。仍不接收 ELF 动态库、TLS 和 COMDAT 组。

[客机测试](../tests/stage2-desktop/check-ktcc-archives.py)使用 Clang 的 x86-64 PIC 目标、llvm-ar 的 GNU、BSD 和 Darwin 库，另构造 GNU 64 位目录及有序 BSD 64 位目录。先定义被依赖成员，后定义调用方，验证二次扫描。检查整库与按需提取、部分链接后保留展开信息、客机回调与全局变量取址。8 个坏归档和 4 个不兼容目标文件均未替换已有程序，原程序仍返回 42。

## 1300. 归档工具与外部链接器互操作

[C 版 ar](../user/ar/README.md)新增 AMD64 BigObj 与短导入对象索引，并修复 MRI 读取长名库时误用已有成员数的问题。[专项](../tests/stage2-desktop/check-ar-coff.py)通过 65,536 个节、32 位 COMDAT 关联、五种导入名称模式和 47 个损坏样本。llvm-dlltool 导入库在客机重建后保持描述符、IAT 和跳板索引偏移。lld-link 成功解析 BigObj 入口以及具名、数据、序号导入。按原版 BFD 行为跳过未定义的弱别名。暂未实现微软双索引和匿名扩展元数据。

[C 版 objcopy 和 strip](../user/objcopy/README.md)能读写小端 BSD、Darwin 和 GNU 64 位目录。重建索引时保留长文件名、同名条目和数据。旧式 BSD 名称转为对齐扩展记录。[新专项](../tests/stage2-desktop/check-objcopy-bsd.py)通过 39 条命令，另验证原有归档命令。LLVM 18 复核名称和符号目录，KTCC 链接并执行四种容器中的目标。尚不支持 Mach-O 对象、薄归档和大端 BSD 目录。

## 1301. libtcc 选项与多文件输出

[命令行](../user/ktcc/main.c)与[嵌入接口](../user/ktcc/embed.c)共用编译选项、链接选项、调试符号及依赖清单生成逻辑。库接口支持带空格的双引号路径、分开的选项值、C 方言、字符符号性、警告开关、指定入口和段位置。-iwithprefix 以 -B 为基准。与原版相同，数字 -O 仅控制 __OPTIMIZE__ 宏。选项中的 -l 保留各自的整库标志，推迟到最终链接。显式 tcc_add_library 仍按调用时的未定义引用选择成员。

[对照测试](../tests/stage2-desktop/check-ktcc-liboptions.py)从同一 C 文件构建两次，程序文件和调试符号逐字节相同，依赖清单仅目标名不同，运行均返回 42。另检查按声明的模块名生成 DEF、14 种无效组合和目标被目录占用时旧文件的恢复。恢复依赖底层写入成功，不能保证掉电时跨文件原子性。原版 tcctest.c 六条路径与 x86-64 Clang 对照通过，两代自举产物各 816,912 字节且完全相同。第二代编译器成功重建并运行 XD Pascal 和 C--。

## 1302. 原版 KTCC 库入口核对

用[原版 DEF 探针](../tests/stage2-desktop/check-ktcc-sdk-exports.py)发现只指定 -lc 时仍缺少 20 个控制台符号。[SDK 生成器](../tools/gen-ktcc.py)现在把已有 C 版 console.o 作为 libc.a 的独立成员，需要时才提取。-lc 配合按需提供的运行库单元可解析原版 libc.def 的 175 个不同名称，原有 -lconsole -lm -lc 组合和 C 运行库行为测试也通过。

| 原版定义文件 | 客机解析的不同名称数 |
| --- | ---: |
| box_lib.def | 95 |
| console.def | 20 |
| dialog.def | 8 |
| http.def | 10 |
| img.def | 18 |
| ini.def | 10 |
| libc.def | 175 |
| msgbox.def | 3 |
| network.def | 4 |
| rasterworks.def | 4 |

10 个程序分别在 QEMU 里编译和启动，347 个按库统计的引用均取得非空地址。同一名称在不同库中分别计数。没有逐函数验证所有参数和返回语义。mbedtls.def 的 748 个名称尚未接入。路径清单另核对了 26 个 develop 类固定安装目标，全部有文件。原版两个 BIOS 引导文件 MTLDR 与 MTLD_F32 仍未匹配。

## 1303. NEC8 模拟与 DP 播放电源恢复

[HDA 电源处理](../kernel/drivers/audio/hda-power.inc)在写入前记录功能组和路径部件原有的 D1 至 D3 请求。已请求 D0 时等待实际到达 D0。模拟路径配置失败时，先还原插针、放大器、选源和 DAC，再逆序恢复电源。DP 有独立的记录，配置失败、换链路、拔线或关闭时在原编解码器上恢复。详见[电源恢复顺序与边界](NEC8-AUDIO.md#播放电源回滚)。

[17 个模拟电源用例](../tests/stage2-desktop/hda-power-model.inc)覆盖共享节点、应答丢失、忽略还原、跳过不可用功能组和插孔重试。Coffee Lake 4K 模型通过 DP 插拔、独立播放、镜像、回退、功放读回和恢复检查。PCI、ICH6 与 ICH9 播放、HDA 和 AC’97 录音回归通过。恢复操作核对的是电源请求值。实际降电完成时间、硬件持续拒绝写入时的最终状态以及 NEC8 实际板级音频仍需实机验证。

## 1304. 成品盘与 USB 回归

标准盘和 NEC8 诊断盘各 101 MiB，桌面内存盘 69 MiB。两份镜像的分区、引导文件、内核、文件清单及 SHA-256 校验均通过。清单展开为 1,743 个文件，含 50 个原生库路径、835 个静态导入、944 个原生程序路径和 497 份程序文件。标准内核与声卡专项内核相同。提取桌面内存盘中的 KTCC、ar、objcopy、strip、libc.a、libtcc.a、libtcc1.a 后，逐字节核对各专项产物。用提取的 SDK 重跑 347 项地址解析，全部通过。

| 本轮镜像 | SHA-256 |
| --- | --- |
| 标准盘 | `14758664f9b9dcccfa31dc342cd8088e36915b74249d8a727418cd68216634e1` |
| NEC8 诊断盘 | `1fc4de7047e73ae69fa477aa80bdd6ddb8b08541842b3c31fd310cd78428d17c` |

标准盘验证多窗口操作、文件浏览、Pascal 的 INI 和矩阵、动态计数器重载及 libtcc 示例。诊断盘在四核 QEMU 上启动 3840×2160 GOP，报告 USB 键鼠、HDA codec 和模拟插针。另用标准内核执行 [xHCI 测试](../tests/stage2-desktop/check-xhci.py)中的 USB 2/3 描述符和 exercise_hid 用例。关闭 i8042 后，鼠标能打开 Tinypad，键盘连续输入跨过事件环边界。拔出鼠标后键盘能操作指针。更换鼠标和热插入下挂鼠标的集线器后，设备重新绑定。这些结果未覆盖实机各个接口的接线和供电。

## 1305. 原版 KTCC 的最后一份库定义

[生成器](../tools/gen-ktcc-mbedtls.py)读取 32 位源码树中的 kos_mbedtls 2.16.6 和 Tupfile.lua，用 KTCC 编译 79 个 C 文件，使用 tiny_libmaker 生成 1,449,060 字节的静态库。fasm2 从生成文件组装归档和两个原生程序。安装内容包含对应 C 源码、配置头和 GPL 许可。库和客户端使用相同的 32 位 MPI 字长配置。VIA PadLock 查询报告无硬件支持，直接调用走原库的便携 AES 路径。

[导出检查](../tests/stage2-desktop/check-ktcc-sdk-exports.py)已覆盖原版 11 份定义，按库统计 1,095 个引用。其中 mbedtls.def 新增 748 个。每份定义在客机里单独编译、链接和启动，所有引用都解析到非空地址。这项检查只统计符号，可调用行为另有抽样测试。仍需逐个核对原版函数语义。旧版库用于移植兼容性测试，未评估生产网络安全性。

## 1306. 内核随机数接口及原版 C 程序

[进程服务 91](../kernel/app/random.inc)检查长度及目标区间，检查 CPUID 标志后按字读取 RDRAND。每次最多 256 字节，先在内核栈收齐样本，返回前清除暂存区。CPU 缺少该指令时返回 -6，重试耗尽时返回 -7。指令的成功标志和重试依据 [Intel DRNG 指南](https://cdrdv2-public.intel.com/864722/drng-software-implementation-guide.pdf#page=21)。[库绑定](../user/ktcc/mbedtls/library/kolibri.c)保留原版七个四字节观察接口，默认只登记硬件回调。

[原版 gen_entropy.c](../user/ktcc/mbedtls/gen_entropy.c)在客机写出 48 KiB 文件。[TLS 示例](../user/ktcc/mbedtls/tlsloop.c)使用每次运行新生成的共享密钥，完成内存中的 TLS 1.2 握手、双向消息和关闭通知。关闭 RDRAND 时两个程序均报错退出。独立测试通过原库 AES、SHA-256、Base64 自测和内置 PEM 证书链解析。隔离有线网卡验证了套接字的 DNS、收发、EOF 和清理，不需要无线网卡。

## 1307. C 版归档和调试工具

[ar](../user/ar/)支持 BSD 和 Darwin 归档读写、重建索引及 MRI 跨格式合并。保留 32 位和 64 位索引及排序标志。18 个损坏归档和 47 个异常 COFF 输入保持原文件不变。自然对齐的 BSD 成员有时无法与 Darwin 填充区分。大端 BSD 索引和 Mach-O 符号索引尚未支持。

[objcopy 和 strip](../user/objcopy/)处理 Clang x86-64 可重定位对象，保留 .eh_frame 和 GOTPCRELX 重定位，更新 .llvm_addrsig 索引。支持 --only-keep-debug 和 --add-gnu-debuglink。KTCC 忽略不装入内存的 .gnu_debuglink 元数据。四组 QEMU 用例通过 143 条命令，LLVM 18 交叉检查调试信息和归档。尚未支持 ELF 节组和已链接程序的调试信息拆分。

KTCC 客机连续自举两次，生成相同的编译器，随后重建 XD Pascal 和 C-- 并运行示例。tcctest.c 的普通配置 622 行和 GCC_MAJOR=4 配置 644 行输出均与 x86-64 Clang 对照一致。

## 1308. NEC8 的 DP 音频

[数字音频驱动](../kernel/drivers/audio/hda-dp-route.inc)在改动前记录转换器、插针、连接选源、流、格式、通道槽和信息帧。失败、拔线和 F7 关闭时尝试恢复。25 组故障注入及 HDA PCI、模拟插孔、录放音和 PlayNote 回归通过。[验证记录](NEC8-AUDIO.md)说明了测试时序限制。Coffee Lake 模型运行在桌面定时器启动前，只检查是否请求了 1 ms 延时。实际时序、显示器出声、不同主板接线和设备持续失联后的行为仍待真机验证。

## 1309. 成品盘、USB 与剩余范围

fasm2 标准盘和 NEC8 诊断盘各 107 MiB，桌面内存盘 75 MiB。两份成品盘均通过 SHA-256、分区、引导文件、内核和文件清单检查。展开后各有 1,906 个清单文件、50 个原生库路径、835 项静态导入、946 个程序路径和 499 份不同程序。36 个快捷方式均有安装目标。原版固定安装路径匹配 241/243，未匹配的两项是 MTLDR 和 MTLD_F32。路径统计不能衡量功能完成率。

| 镜像 | SHA-256 |
| --- | --- |
| 标准盘 | `92671dadf64b1fe1e0449f729683348be3e6ee28a1defd4e5a3ea11e3001673f` |
| NEC8 诊断盘 | `d0c2e3a59326b3be31f2e7b7f6783d1e1504a8332d9201b33b7656ea38d35036` |

标准盘通过 TLS 示例运行和重编译、动态模块、libtcc、Pascal、文件浏览与多窗口交互。修正桌面测试启动时机，等待 Docky 临时窗口及其任务按钮消失后才记录空闲画面，随后检查 140 次按键事件。诊断盘在四核 QEMU 上报告 3840×2160 GOP、USB 键鼠、HDA codec 和模拟插针。

两版内核均通过标准 VGA 下的 USB 2/3 枚举、键鼠输入、替换鼠标和热插集线器。标准内核另测双控制器及首个控制器命令失败后由第二个控制器提供输入。本轮在这几项之后停止扩展故障注入，未跑完整 xHCI 套件。NEC8 物理端口、DP 画面和声音仍需实机验证。当前机器没有无线网卡，Wi-Fi 暂不在验收范围。

## 1310. 归档、节组和 KTCC 链接

- [C 版 ar](../user/ar/)接入 GNU thin 归档的创建、更新、重建索引、全路径选择与 MRI 实体化。[KTCC 链接器](../user/ktcc/object.c)使用归档所在目录解析相对引用，按需加载外部对象和普通归档中的嵌套成员。已测试从 LLVM 18 到客机及反方向的互操作。格式依据 [GNU ar 说明](https://sourceware.org/binutils/docs/binutils/ar.html)。当前 ar 引用路径最多 255 字节，外部成员快照和名称共用略低于 4 MiB 的工作区。
- [objcopy 和 strip](../user/objcopy/)支持 ELF64 普通节组、COMDAT、分组重定位和初始化数组，更新成员索引、组签名和 SHF_GROUP。用两版 Clang 生成的输入分别通过 41 条客机命令，另通过 104 条既有回归。
- KTCC 按 [ELF 节组规则](https://gabi.xinuos.com/elf/03-sheader.html#section-groups)以签名选择首个 COMDAT，保留普通组和部分链接结果中的分组关系。删除重复函数时也移除 Clang 对应的帧描述项。客机验证了直接链接、交换输入顺序、归档选择、嵌套引用、丢弃组的独有依赖、损坏输入保护和再次链接。
- 追加 R_X86_64_PC64 及 Clang 覆盖率节支持。无需删掉分析数据即可链接测试对象。客机保留了三处 PC64 重定位并执行了带加数的地址核对。这里验证对象文件互操作，未移植 C++ 前端或运行库，也未提供覆盖率报告工具。帧信息清理限本轮已验证的 x86-64 常规 .eh_frame 记录。

## 1311. NEC8 录音通路恢复

[录音实现](NEC8-AUDIO.md)在测量休眠插孔之前临时唤醒，测量后恢复原电源请求。绑定前检查播放是否占用路径中的任何节点。[ADC 与 DAC 共用的转换器代码](../kernel/drivers/audio/hda-converter.inc)保存原流标签、起始通道和 16 位格式。录音停止、进程退出及连接失败时，先恢复模拟控制和转换器，再逆序恢复电源请求。

EFI 故障模型、QEMU 录放音与插孔切换、ICH6 和 ICH9 立体声播放、Coffee Lake DP 模型均通过。QEMU 录音输入为静音，实际麦克风电平、偏压、串音和物理电源状态仍需 NEC8 真机验证。

## 1312. 并行构建及镜像

独立应用的 fasm2 构建默认按四个一组并行，失败时等待同组进程退出并停止打包。可用 K64_APP_JOBS 设为 1 至 16。本轮整盘构建后又增量重建了共享 KTCC 核心的 TCC、C--、XD Pascal 和 libtcc.a，按最新程序重新生成 KPM 目录、75 MiB 桌面内存盘和两份 107 MiB 镜像。两盘均通过 1,906 个清单文件、引导分区、内核和 SHA-256 校验。诊断盘在四核 QEMU 下通过 4K GOP、USB 键鼠、HDA codec 和模拟插针报告检查。

| 镜像 | SHA-256 |
| --- | --- |
| 标准盘 | `a7455b63c5a4b481992085a8ba635419d3551d4ef4a6e7f1d67f0c19e5479239` |
| NEC8 诊断盘 | `442536c2b073919f52e31df1903406cdaaf9c50e393b1ef9193f413d20a78b47` |

最终版本的[联动测试](../tests/stage2-desktop/check-ktcc-groups.py)在一次 QEMU 启动中执行 47 条命令，全部通过。客机从安装的 C 源码生成 828,016 字节的 KTCC，再次自举得到逐字节相同的程序。重建的 XD Pascal 和 C-- 分别编译并运行原版 Hello 和 Base64 示例。tcctest.c 的 622 行和 644 行配置与 x86-64 Clang 输出一致。更新软件包目录后的标准成品盘通过动态计数器重载及 libtcc 示例。

## 1313. NEC8 的 DP 音频与插孔切换

[桌面循环](../kernel/desktop/desktop.inc)在外接 DP 链路锁定后启动[显示音频探测](../kernel/drivers/audio/hda-dp.inc)。支持 48 kHz、16 位立体声的显示器可与模拟 HDA 共用播放流。没有可用模拟路由时使用独立数字输出。手动关闭后重新插线仍保持关闭。诊断盘的 HWPROBE 显示启动时的路由状态。

在 [VMODE](../user/vmode/vmode.c) 中按 F7 开关数字输出。按 F8 或点试听按钮可依次检查左、右声道，播放期间再次操作可取消。程序等待输出就绪，保留系统音量和静音状态，避免抢占已有播放者。模拟插孔切换增加两次一致采样确认，测量忙时按 25 ms 间隔复读，丢失通知时每秒复查。

[Coffee Lake 模型](../tests/stage2-desktop/check-intel-cfl.py)通过自动镜像、双输出标签、纯数字首帧、EDID、断线与重训检查。界面测试使用模拟的就绪状态，通过 USB 键盘触发随盘 VMODE，QEMU HDA 录音测得 750 Hz，左声道先于右声道。另通过 17 个 C 事件循环用例、插孔故障模型、三种 HDA 录放配置和 ICH6、ICH9 播放检查。显示器实际发声、NEC8 插孔和不同机型接线仍待[实机听测](NEC8.md#dp-独立播放与镜像)。

## 1314. KTCC 启动对象和 C 库

- 通过 fasm2 生成 [CRT0.O 和 TINY.O](../user/ktcc/fasm/)，采用 64 位入口和可写的路径、参数缓冲区。将调用 main 的适配器拆到 libc.a 的独立成员 crtmain.o。自定义入口可按需使用 C 库。客机覆盖 30 项编译、链接和执行检查，另通过编译选项与错误诊断测试。
- [Cryptal](../user/ktcc/cryptal/)保留原版 10 个 C 编译单元，修正部分头文件声明。客机用 tiny_libmaker 重建 80,598 字节的静态库，逐字节比对并运行两次功能自检。另验证 Mbed TLS 在启用和禁用 RDRAND 时的行为。
- 客机从随盘源码编译 829,936 字节的 TinyCC，第二次自举结果逐字节一致。自举编译器成功生成 XD Pascal 和 C--，分别编译、运行原版 Hello 和 Base64 示例。

## 1315. 镜像验收

两份 107 MiB 镜像均通过校验，展开清单后各有 1,931 个文件，包含 499 个应用程序文件。此数目不代表原版功能覆盖率。标准盘另通过桌面交互、动态模块及 libtcc 检查，诊断盘在四核 QEMU 上通过 3840×2160 GOP、USB 键鼠及模拟音频引脚报告检查。

| 镜像 | SHA-256 |
| --- | --- |
| 标准盘 | `49642e7f61b67be23c328d96f0c556a2be466d0e9f2fb6bc2f7b9d4749356c62` |
| NEC8 诊断盘 | `2797fc617a49d6c9af1212921bd9b9da2856f93904ac7cd696fd346ea23d4578` |

## 1316. 原版功能与 64 位收益的验收标准

功能按原版操作、输入输出和错误行为验收。保留 C 应用的 C 实现，汇编部分使用 fasm2。容量和内部布局按 64 位系统需要调整。每次扩展都记录原有限制、实测范围、回退路径和仍然存在的限制。

- 内存以物理页读回、应用可用容量、释放后的计数和跨进程隔离为准。内核保留设备所需的低地址页，按控制器的 DMA 寻址能力选择缓冲区。
- 文件与块设备用跨 4 GiB 边界的定位、读写和截断验证 64 位偏移，保留磁盘格式原有字段宽度。
- 编译器优先验证在系统内编译、链接、执行和自举。多核、4K 合成及编译速度采用同机、同输入、同配置的前后对照，单独记录耗时、吞吐量和内存开销。容量增加不能直接推算加速比。

## 1317. 高地址物理页与 1 GiB 应用堆

原先物理分配器只管理低 4 GiB。新增[高地址页池](../kernel/mm/highmem.inc)，在创建任务前读取 UEFI 内存图，跳过保留区和 GOP 帧缓冲。每个有合格页的 64 MiB 区段使用一页位图。内核私有的可写、不可执行映射在对齐的完整区段使用 2 MiB 大页，边界使用 4 KiB 页。当前映射窗口的物理地址上界是 512 GiB，实测客机最大为 8193 MiB。

应用堆、工作区、私有分配块和线程栈优先使用高地址页，分配时清零，耗尽时回退到低地址池。启动、页表和现有设备缓冲仍使用低地址池。SYSTEM_MEMORY 和 SYSTEM_RAM_INFO 汇总两池，SYSTEM_HIGH_MEMORY（221）用 RAX、RDX 返回高地址池总字节数和空闲字节数。

SYSTEM_HEAP_RESIZE 保留堆起点，单进程连续虚拟堆上限由 64 MiB 增至 1 GiB，按需建立页表。各语言运行库的分配器仍有各自的限制。[实测](../tests/stage2-desktop/check-highmem.py)在 8193 MiB 客机上管理 8,556,724,224 字节，其中 6145 MiB 位于 4 GiB 及以上。完整堆测试期间高地址池空闲量由 6145 MiB 降至 5121 MiB，释放后恢复至 6145 MiB。另通过 192 MiB 低内存回退、四核原生程序、共享库隔离和大文件复制测试。

## 1318. Oberon-07 自举与 DP 音频

[Akron Oberon-07](../user/ob07/README.md)沿用原版指定的 07f0da0 源码，增加 kos64exe 输出。镜像包含编译器、源码、运行库和示例。客机用随盘源码连续生成两代编译器，两份 317,792 字节的程序均与种子逐字节一致。独立程序可在 TERM 中运行。原 i386 系统库仍需逐项移植。

Coffee Lake 单流 DP 输出在音频使能回读成功后采样显示帧号，避免读取 EDID 期间的跨帧被误计为音频同步完成。通过模型的帧号回绕和左右声道播放检查，仍需在 NEC 主机上确认显示器实际发声。

## 1319. 镜像验收

两份镜像各 109 MiB，展开后各有 2,060 个文件、500 个程序文件和 50 个原生库路径。标准盘通过 KTCC 动态模块编译、卸载与重载。四核 8192 MiB QEMU 的诊断盘画面显示 8082 MiB，另核对了 3840×2160 GOP、USB 键鼠和 HDA 引脚报告。

| 镜像 | SHA-256 |
| --- | --- |
| 标准盘 | `a016cfbcee6fe9e0aadc5cf217e967cd3ec93713c6db336f944712d185666176` |
| NEC8 诊断盘 | `cd7a6595f3cbb80125a5068d82675762ab661592094df519b77e27d22ced6919` |

## 1320. 原生 C 的大块分配

C 的 malloc、realloc 和 free 走独立的私有块分配器。原先每个进程有 34 MiB 虚拟区，块头用 16 位页数。现在保留原起点，扩至 8 GiB，块头记录 32 位页数，地址、字节数和偏移使用 64 位。每个任务按需分配[索引页](../kernel/app/block-index.inc)，一个索引页覆盖 2 MiB 虚拟空间，最后一个块头和保留页移除后回收索引页。线程栈检查、跨页文件读写、稀疏搬移和进程退出均使用这套索引。回收地址空间前检查所有私有 PDPT 表项。

- 普通 malloc 立即分配物理页。新接口 PROCESS_BLOCK_RESERVE（92）只为保留区建立索引，首次读写或作为系统调用缓冲区时按页分配并清零。若届时内存不足，访问仍可能触发异常。8 GiB 是每进程虚拟容量，物理可用量仍受设备、系统和其他进程占用影响。
- [客机 C 用例](../tests/stage2-desktop/ktcc-memory64.c)连续运行两次，覆盖 4 GiB 加 12 KiB 的稀疏区，在 4 GiB 以上偏移释放物理页、读回零值、跨边界读取文件、操作第二块分配和进程退出回收。另实际将 260 MiB 加 1 字节的普通分配扩大至 272 MiB。
- 全文件加载遇到 KPCK 时，压缩输入和解压输出分别限制在 256 MiB，避免根据文件头内的异常长度直接申请数 GiB 内存。四核原生回归包含声明解压长度为 0xffffffff 的损坏样本。

## 1321. KTCC、tiny_impdef 和二进制工具

KTCC 对大于 32 KiB 的含头分配改用独立页块，扩容使用内核 realloc。预处理输出按倍数扩容。可重定位目标文件上限从 4 MiB 减 32 字节提高至 64 MiB。客机实际生成并部分链接了含 9 MiB 数据的 ELF64 目标文件，宿主检查两份数据段的全部内容。最终 K64APP01 装载器的代码和可写区仍有独立限制。客机自举两次得到相同的 830,448 字节编译器。

[原版 tiny_impdef 的 C 移植](../user/ktcc/tiny_impdef.c)随盘提供源码和 IMPDEF.BIN。22 条客机命令覆盖 PE32、PE32+、K64LIB02/03、损坏输入与生成 .def 后重新链接。原版 libpng16.dll 提取 241 个命名导出。objcopy 和 strip 增加通配符和排除模式，objcopy 支持七类列表文件，31 条客机命令覆盖 ELF64、AMD64 COFF 与混合归档。

## 1322. 音频及发行盘

Intel 显示音频在功能组上电前设置厂商控制位，并在进入 D0 后复查。SST 在有多个设备条目的引脚上选择条目 0，结束后恢复原选择。模拟声卡解除静音后回读左右增益和静音状态。通过 Coffee Lake 寄存器模型、4K 界面、QEMU HDA 左右声道 750 Hz 播放及插孔模型。真实 NEC 主机和 DP 显示器仍待听测。

两份 109 MiB 发行盘通过布局与内容检查，各包含 2,063 个文件、501 个程序文件和 50 个原生库路径。程序文件数包含工具入口，不能据此计算原版覆盖率。

| 镜像 | SHA-256 |
| --- | --- |
| 标准盘 | `8b54c914f4a24cc0f7104d4308711d650f7059482ba835694022de18f8369e19` |
| NEC8 诊断盘 | `958a4f5aae6bbd6db84376a3c2c37ab34ced174405a36237b9190fa1e53ec06d` |

## 1323. KTCC 大程序与内核装载

KTCC 对超出旧格式容量的程序自动选择 48 字节的 K64APP01 头，保留原有小程序布局。扩展格式允许最大 64 MiB 的文件和 256 MiB 的可写全局区，后者包含 BSS。程序从虚拟地址 `0x400000000` 映射，初始化数据只读且不可执行。内核处理导入后，将初值复制到 `0x408000000` 起的可写、不可执行区域。固定 `-Ttext` 仍受旧布局限制。装载器按需增加页帧索引，异常退出只撤销实际建立的映射。

客机两次运行带 9 MiB 初始化数据和 12 MiB BSS 的 C 程序，核对高偏移量导入、线程和文件读写。5 MiB 代码段的普通文件和 KPCK 压缩文件都能从尾部入口返回 42。另测了纯 BSS 扩容、写代码页、在数据页执行和错误头回滚。容量上限来自格式检查，尚未在客机中装载达到两个上限的程序。

## 1324. FAT32 顺序读和 C 工具链

FAT32 的每个文件描述符记录上次成功读到的簇。定位成功时清除记录，读失败时保留旧位置和簇号。装载器合并连续的页，单次最多读取 1 MiB。同机串行启动 QEMU，分别在启用簇记录前后读取 4,194,427 字节，每次读取后逐字节检查。三次客机 TSC 计数的中位数从 2,479,603,000 降至 469,955,000，耗时指标降低约 81%。这组数据仅反映该模拟环境中的顺序读。

C 版 `ar`、`objcopy` 和 `strip` 支持最大 64 MiB 的输入归档。`ar` 支持嵌套参数文件，实测归档、重建索引、解包并链接 9,699,992 字节的 ELF64 目标文件。`objcopy` 和 `strip` 在 128 MiB 客机中处理超过 9 MiB 的文件和归档，分离的 DWARF 通过 LLVM 校验。客机从随盘 C 源码自举得到的两份 KTCC 均为 831,792 字节，逐字节相同。

## 1325. NEC8 显示音频与本轮镜像

Coffee Lake 的 DP 音频路径为 162、270 和 540 MHz 链路设置 48 kHz 时钟参数，并在写入后回读。寄存器模型和 QEMU HDA 声道测试通过。诊断盘在 8 GiB、四核 QEMU 中启动，检查 4K GOP、USB 键鼠、HDA 编解码器与模拟引脚报告。NEC8 真机 DP 出声、持续播放和热插拔恢复仍待验证，详见[音频记录](NEC8-AUDIO.md)。

| 镜像 | SHA-256 |
| --- | --- |
| 标准盘 | `83776e35ea9b8c44c79c8e7874934fc5b05439e32dc6976fe1240ebb4346b9f2` |
| NEC8 诊断盘 | `646e78cfc689c95b42e4e33fed6a0b6b3f701df49f3e4948cce00ebaa6c6311d` |

## 1326. 普通程序和进程间缓冲区使用高端物理内存

此前每个程序最前面的 1024 个页帧槽只从低端分配，包括普通程序的整个代码区和固定数据区。现在装载器、共享库缓存、共享页、共享区、双重映射的环形缓冲区优先使用 4 GiB 以上的物理页。剪贴板、管道、本地套接字和 futex 对象通过内核专用映射访问这些页。物理地址用于安装页表，内核指针用于读写，两者分别保存。页表和有低地址限制的设备仍能使用低端分配器。

权限检查按虚拟区域执行，两个物理内存池均检查页帧归属。四核客机中，宿主遍历两个进程的页表，确认普通代码、固定数据、用户栈、同步共享页、共享库只读代码、库私有数据与重定位代码使用了 4 GiB 以上的物理页。只读库页和同步页在两进程间共享，私有数据和内容不同的重定位页各自独立。

| QEMU 内存配置 | 实际检查 |
| --- | --- |
| 8193 MiB | 1 GiB 堆全部写入，释放后高端空闲字节数从 5,367,656,448 恢复至 6,441,398,272 |
| 5121 MiB | 96 MiB 堆、两个进程的页表和库卸载，另测跨 4 GiB 稀疏区及 272 MiB 实际分配 |
| 1088 MiB，其中 64 MiB 位于高端 | 96 MiB 堆用完高端空闲页后继续使用低端页，释放后恢复 65,007,616 字节高端空闲空间 |
| 192 MiB | 全部使用低端内存，通过相同缓冲区操作、堆测试和双进程库共享检查 |

以上用例覆盖了分配和回收路径。内存总量仍取决于固件可用内存图、CPU 物理地址位宽和内核 39 位高端物理窗口。连续堆、独立内存块、应用镜像和共享区另有各自的容量限制。

## 1327. C 版 Clink 与 Obj2Def

[Clink](../user/clink/README.md) 支持混合链接普通 AMD64 COFF 和 BigObj v2，保留本地符号的输入来源并重写节关联和辅助符号索引。为保留分步链接能力，默认允许未解析引用，使用 `--no-undefined` 可严格检查。客机验证超过 9 MiB 的输入、65,538 条符号记录和 65,537 个输出节，LLVM 可读取两种输出。

[Obj2Def](../user/obj2def/README.md) 从原版 `iconv`、`kmenu`、`pixlib`、`string` 压缩对象中读取 i386 导出表，也支持 x86-64 ELF 与 COFF。通过 `--library` 可将导出表对应到随盘原生库。KTCC 已用生成的定义链接并执行客户端。32 位库仅提取元数据，实际运行依赖兼容的原生库。两项工具均保留 C 源码，使用 fasm2 生成最终程序。64 MiB 容量上限尚未在客机中跑满。

## 1328. DisplayID 与发行镜像

Coffee Lake DP 新增识别 DisplayID 1.x 和 2.x 中的 CTA 音频块，按单条描述核对 48 kHz 双声道 16 位 LPCM。新增模拟用例覆盖跨段读取、内部校验失败、错误块长和拔插恢复。真实 NEC 主机、显示器和线缆仍需实测。当前显示音频路径面向 SST，详见[驱动记录](NEC8-AUDIO.md)。

| 镜像 | SHA-256 |
| --- | --- |
| 标准盘 | `24164d24bab7566603759a99ba840ceb4e143bf6b41f3ca7ad4443d9fb5e71ca` |
| NEC8 诊断盘 | `42537eecac385e7fa7d098ee188adc34d618df49fcc073cd4ede7478f0e6a7af` |

## 1329. 64 位共享帧、C 工具链和接口差距

共享对象的单个上限从 1 MiB 提高到 1 GiB。小对象保留原地址，大对象使用 20 GiB 起的独立虚拟地址区，每个视图后留出 1 GiB 未映射区间。按每 2 MiB 数据分配一页物理地址索引，索引保存完整的 64 位物理地址。创建时立即分配数据页，实际可用量取决于剩余物理内存及低端索引页。两个客机中的 KTCC 程序已验证跨进程读写完整 4K 帧、只读保护、线程退出回收和分配失败回滚，详见[测试说明](TESTING.md)。

KTCC 加入命名共享内存、私有内存块、按编码读入整个文件、内存统计和时钟查询。客机中的编译器自举逐字节一致，原版库定义中 1,095 个引用全部解析。FASM 保留 C 前端，支持终端调用 fasm2 和图形界面，调试符号表使用 KolDbg 文本格式。Objconv 保留 C++ 源码，支持 AMD64 COFF 扩展重定位表和 BigObj 输入，输出仍用普通 COFF。BigObj 输入目前最多 32,767 节，符号表须位于末尾且不能附带额外元数据。

可用下面两条命令重复检查应用路径和 C 接口。

```sh
python3 -B tools/compare-program-paths.py --unmatched --fasm-targets
python3 -B tools/compare-ktcc-api.py --unmatched
```

当前镜像有 501 个不同的应用程序文件。原版清单可直接解析的 243 条固定路径匹配 241 条，开发目录匹配 26/26。剩余两条是旧引导程序 MTLDR 和 MTLD_F32。另一组可静态解析的 FASM 目标按名称匹配 254/265，两组会重叠。

原版 KTCC 的 `sys/ksys.h` 有 130 个以 `_ksys_` 开头的函数和函数式宏，在随盘 SDK 的 56 个头文件中找到 66 个同名入口。其余 64 个包括文件读写、剪贴板和窗口控制等。统计不含普通别名，尚需逐项核对参数、语义和错误码。程序路径匹配、库符号解析和头文件同名检查均不能证明原版功能全部可用。

NEC8 诊断盘在 QEMU 完成四核、8 GiB、4K GOP、USB 键鼠和 HDA 枚举检查。Coffee Lake 显示音频每 250 ms 检查选源、转换器和流绑定。故障模型覆盖状态丢失和恢复，尚需在真机核对 DP 出声、热插拔、休眠唤醒、USB 2.0/3.0 端口、网卡及不同固件的表现。详见[音频记录](NEC8-AUDIO.md)。

| 镜像 | SHA-256 |
| --- | --- |
| 标准盘 | `8a53427c08ce5df343ff5617014cb1d817faae5c48ce758b62d671d27cf6f172` |
| NEC8 诊断盘 | `023824f2db088d05cf3ae63fea37c93e56b867bffae38ab900e12383d9f743e2` |

## 1330. 原版 KTCC 接口与 DP 声道恢复

本轮用相同脚本核对原版 130 个函数和函数式宏，同名入口从 66 个增至 94 个，尚有 36 个未匹配。脚本单独统计 `_ksys_` 前缀，原版通用入口 `_ksys70` 已实现，但其名称没有第二个下划线，不计在分母和分子内。

| 功能 | 客机验证 |
| --- | --- |
| 窗口控制 | 重叠窗口像素、焦点、层级、最小化、恢复和失效的线程标识 |
| 剪贴板 | 原版 PasswordGen 复制函数、跨进程读取、四种文本编码、图片、文件列表、8 MiB 和 1024 槽边界 |
| 工作目录和文件 | 原版 KTCC 的三个 C 源文件、混合编码重命名、目录分页、短读、超过 4 GiB 的偏移检查和带参数执行 |
| 系统诊断 | 64 位内存计数、保留大块内存后触发的缺页、16 字节版本结构与调试板零字节 |

K64 继续使用原生指针和 64 位计数。文件请求和内存统计结构在源码层适配，32 位结构不能直接传给 64 位应用。FAT32 的单文件上限仍由磁盘格式决定。符号链接的创建和读取已接入内核服务，本轮 FAT32 测试未验证支持符号链接的卷。剩余接口涉及桌面背景、光标、键鼠设置、语言与系统管理等，完整列表由 `tools/compare-ktcc-api.py --unmatched` 输出。

[Coffee Lake DP 声道](NEC8-AUDIO.md)建立路由时重新解除静音，运行时检查两侧增益和静音状态。新增故障用例在旧代码上复现失败，在本版通过。F8 在 QEMU HDA 中验证左右声道的输出顺序。NEC8 真机仍需核实显示器实际出声、拔插和唤醒恢复。

两个镜像的 2,066 个清单文件通过核对，包括 KTCC 的 61 条头文件安装路径及 15 个静态库。镜像校验值对应本次本地构建。

| 镜像 | SHA-256 |
| --- | --- |
| 标准盘 | `3413f8b31ff3c887158adcf11fae7a0290c7f5bba4ae8e0c5270e7f56b3410af` |
| NEC8 诊断盘 | `1be0da60c93743d295449fb822d0f10b6581384cdece8bf9fb56e576f835043e` |

## 1331. KTCC 桌面、输入和系统控制，Coffee Lake DP 编码

`tools/compare-ktcc-api.py --unmatched` 对照原版 `sys/ksys.h`，同名函数及函数式宏从 94 增至 121，共 130 个。余下 9 个涉及硬盘和 PCI 访问设置、RAM 盘保存、位图传送、绘图范围和内核目录表。名称匹配不能证明行为完全一致，也无法衡量 OS、驱动和全部应用的复刻进度。

| 提交 | 实现和验证 |
| --- | --- |
| `1cdaf54` | Coffee Lake DP 播放 PCM 前清除 DIG3 遗留编码，回读并在运行期间复查，结束后按掩码恢复。故障注入与左右声道回归通过 |
| `7dc6249` | 8 个背景接口支持平铺、拉伸、BGR24 快照、按区域重绘和所有者检查。默认链接及显式链接 `libc.a` 通过 |
| `b4c860e` | 通过 USB 测试三层键表、独立语言选择、ASCII、E0 扫描码和后台热键。显式 ASCII 模式过滤释放事件，默认模式保留现有客户端行为 |
| `555b8b4` | 内核检查无长度 CUR 缓冲区的目录、偏移及映射范围。客机逐像素比对三种光标来源，检查 USB 按键和模拟状态独立释放 |
| `86d6a3b` | RTC 更新保留另一半日期或时间。两位 BCD 年沿用当前世纪。客机覆盖 2000 和 2100 年的闰年差异 |
| `1070502` | 按 PID、64 位线程标识或槽位停止任务。槽位先解析为带生命周期的标识。外部进程异步关闭，保护调用者主线程 |
| `0d262fb` | KTCC 前台程序调用原生电源服务，客机重启和关机均通过 UEFI ResetSystem |

K64 背景映射每进程限一个，其他进程更改尺寸会使旧映射失效。键盘支持 9 种布局，系统支持 8 种语言。RTC 暂无独立的 CMOS 低电量状态。电源参数 4 要求从 RAM 盘重载 i386 的 `kernel.mnt`，K64 目前忽略该请求。NEC8 仍需在实机核实 DP 屏幕实际出声、左右声道、热插拔和唤醒。

客机中 KTCC 两次自举生成的编译器逐字节相同，随后构建的 XD Pascal 和 C-- 分别执行了原版 Hello 和 Base64 示例。两个 110 MiB 镜像均核对了 2,072 个文件，包含 KTCC 的 67 条头文件安装路径和 15 个静态库。

标准盘在 QEMU 中编译并重载动态模块，使用 libtcc 得到 `add(32, 64) = 96`。NEC8 诊断盘在 4 核、8 GiB 客机中显示了 3840×2160 GOP、USB 键鼠和模拟 HDA 编解码器。该项检查确认了内存读数的显示格式，未测量应用可用内存上限。

| 本地镜像 | SHA-256 |
| --- | --- |
| 标准盘 | `018354d8aedf0c559a9efdaea2a38dfdd363250e6a5110488634b6c880baa3d8` |
| NEC8 诊断盘 | `bc1917316c05231633860b073f31df5e170fcaadd9ac588208e5ff7ebaf9c6d8` |

## 1332. KTCC 位图、设备设置、系统目录和 RAM 盘导出

原版 `sys/ksys.h` 的 130 个命名入口已有 129 个同名入口。唯一未匹配的是 `_ksys_save_ramdisk_fd`。原版 `blkdev/fdc.inc` 的 `save_image` 只接受与软盘容量完全相同的 RAM 盘。K64 目前没有软驱写入驱动，现有 FAT32 启动盘容量也超过了原版软盘容量。该项仍未移植。

| 提交 | 客机验证及边界 |
| --- | --- |
| `72515f6` | 原版硬盘低位开关保留状态。PCI 开关控制枚举和配置空间读取，恢复时其他系统设置不变 |
| `37ce171` | 在一个内核调用中更新桌面和可见范围。物理模式不变，尺寸超界时两者都保持原值 |
| `02386f5` | 函数 73 保留原版 BGRX 复制行为，使用 64 位地址。标志位 29 选择客户区坐标，原版实现同样忽略其他位 |
| `7beaf81` | 支持原版 SearchAP 的 `kolibrios` 键和无前导斜杠的物理路径。保留原生 `/k`、`k:/` 和直接卷路径 |
| `7dec357` | 每次连接 DP 音频时重写并验证全部八个通道槽。旧驱动在新增故障用例失败，新驱动恢复映射后继续播放，详见[声卡记录](NEC8-AUDIO.md) |
| `b8f722f` | 修复先包含文件头时的声明顺序。22 个已安装的 sys 头均通过独立编译与重复包含测试 |
| `6df0321` | 函数 18.6 分块导出到独立 FAT32 卷，核对两类版本号后提交。客机和宿主机各自验证 35,651,584 字节，包括最后一个空闲扇区 |

两盘各核对 2,077 个文件，包括 72 个 KTCC 头文件和 15 个静态库。标准盘完成动态模块重载和 libtcc 调用。诊断盘在 4 核、8 GiB、3840×2160 的 QEMU 客机中启动并识别 USB 键鼠和模拟 HDA。NEC8 真机的拔插、唤醒及新增通道检查的延迟仍待验证。

`tools/compare-program-paths.py --unmatched --fasm-targets` 在原版发行脚本提取的 243 个路径中匹配 241 个。缺口为两种 BIOS 引导程序 MTLDR 和 MTLD_F32。该统计只检查路径，另一个按汇编构建规则匹配名字的检查还有 11 个未匹配项。两项均不能代替对程序语言、具体行为和硬件驱动的逐项核验。

## 1333. 恢复 Gears、SCC 和 Shell 的 C 源码，修复控制台输入

本轮参照原版的 `programs/demos/gears/main.c`、`programs/develop/scc` 和 `programs/system/shell` 核对应用实现。C 源文件由 Clang 编译为 x86-64，经 `tools/native_fasm.py` 转为项目使用的包含文件，最终由 fasm2 组装。重新生成和测试命令见 [TESTING.md](TESTING.md)。

| 提交 | 实现和验证 |
| --- | --- |
| `c6306e1` | GCC 版 Gears 用 C 管理场景、帧率、窗口和全屏。3840×2160 的颜色和深度缓冲合计 66,355,200 字节，使用 64 位地址。内存不足时逐步减少每次处理的行数。QEMU 验证旋转、全屏、窗口恢复和退出 |
| `f4448b2` | SCC 前端和工作台改回 C。用 KTCC 生成原生程序。验证 K&R、宏、参数、错误保护以及 F5 编译、F6 运行原版 EXAMPLE.C。源码上限为 256 KiB，仍拒绝内联 i386 汇编 |
| `57a947b` | 控制台前端写入字节流时恢复复制长度。每次按键读取后，将未读字节和对应扫描码一起前移。前台子进程验证方向键的三个字节均带零扫描码，随后能接收普通键并正常退出 |
| `f22dd5d` | Shell 的输入、历史、别名、命令分派和路径处理迁回 C。`/kolibrios` 与 `k:/` 可独立解析。路径函数返回完整的末尾地址，供复制和移动到已有目录时拼接文件名。宿主验证 UTF-8、设备名、父目录和 4095 字节上限 |
| `085a41c` | C 版 echo 按引号识别重定向运算符，保留原版写文件的 LF、CR 顺序。验证覆盖、跨扇区追加、只读文件和错误参数 |
| `e00a603` | C 脚本读取器为每层调用保留独立的 512 字节栈缓冲，支持六层嵌套。验证 BOM、混合换行、无末尾换行、无效控制字节、脚本递归上限和 CMD 停止命令 |

仍使用汇编的部分包括 Gears 的共享光栅化代码、Shell 的部分文件与进程命令、程序查找和系统调用桥。原版 CMD 的专用语法也保留汇编实现。后续仍需逐项核对原版 C 命令。

两份 110 MiB UEFI 镜像各通过 2,077 个文件的清单检查。标准盘完成 KTCC 模块重载和 libtcc 调用。NEC8 诊断盘在四核、8 GiB、4K GOP 的 QEMU 环境识别 USB 键鼠和模拟 HDA。NEC8 真机的 DP 出声、热插拔和唤醒仍待实测。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `9322136dca3fa02660e4ca57f14c7dbf26a884f1c3c8f924e87c85780651510c` |
| `build/nec8/KolibriOS64.img` | `54f325a34dd8abe9f494c6d365966786a9966f52f775759a215a0be843be2b52` |

## 1334. 扩大原生模块容量，恢复 Shell 的 C 命令并修复 DP 音频信息帧

| 提交 | 改动和验证 |
| --- | --- |
| `bd03c5d` | Coffee Lake DP 音频路由写入并回读完整的 14 字节信息帧。定期检查当前选择的包及发送模式，发送中断时重建路由。已用注入故障的模型检查，详见 [NEC8-AUDIO.md](NEC8-AUDIO.md) |
| `7b20cb6` | 内核将八个动态库槽移入独立的 64 位地址区。每槽间距 128 MiB，最大映射 64 MiB。文件与解压后数据分别限 8 MiB，较大的临时缓冲按页分配。前 16 页内符合条件的只读代码可跨进程共享，后续页为私有映射。验证了八层依赖、压缩包、内存不足回滚和卸载后重用 |
| `c0f3ae4`、`a095b0c` | KTCC、libtcc、tiny_impdef、SDK 和镜像检查统一了模块边界。验证了独立客户端、可写导入、模块重载、22 条导出工具命令、原版 19 项 ABI 用例及客机重建编译器 |
| `845f074` | 修复页表预算负向测试定位条件分支的问题。移除保护后必须触发指定的机器码检查 |
| `7fc39d7`、`62d804f` | Shell 进程命令、CPU 采样和目录列表回到 C。每批读取 16 个目录项，宿主测试覆盖 70,000 个名称和内存紧张时的回退 |
| `d0189a0` | Shell 以 C 处理命令查找、前台子程序和帮助。支持在工作目录及 `/sys` 下查找相对路径。绝对路径失败时不会转而执行其他程序 |
| `9f01e1a` | 文件命令回到 C，Shell 的 `cd` 同步更新内核工作目录。通过子 Shell 的相对写入验证目录继承。经典 CMD 仍保留复制时拒绝覆盖的行为 |
| `ddccc08` | 恢复九个系统命令的 C 实现。验证 RTC、运行时间、64 位内存统计、驱动清单、USB 热插拔、版本、kfetch、UEFI 关机和重启 |

C 源码使用 LLVM 18 生成包含文件，Shell 和 CMD 用 fasm2 组装。Shell 仍有汇编入口、命令表和系统调用适配，CMD 的专用语法沿用汇编。原版发行脚本 243 个路径中匹配 241 个，缺少 BIOS 引导程序 MTLDR 和 MTLD_F32。另按原版汇编规则扫描，254 个候选名称中 11 个未匹配。两个集合有重叠，包含宿主工具，均不能用于计算功能完成率。

两份 111 MiB 镜像各通过 2,077 个清单文件的校验。标准盘启动后完成动态模块重载、Unicode 计数和 libtcc 调用。诊断盘在 QEMU 的四核、8 GiB、4K GOP 配置下识别 USB 键鼠和模拟 HDA。实机仍需逐项验证 NEC8 各机型的 DP 播放、拔插、唤醒和模拟音频。运行期监测能发现发送模式丢失，尚未覆盖发送模式正常但信息帧内容被单独改写的情况。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `d1e4c842dd38d54dabf7c9fe69cb71bd30722de24ed4b4e7d9ab367814327db0` |
| `build/nec8/KolibriOS64.img` | `be6ba0af6683fe84184bfe640cc85bfa86a26c436c36d7afa5d4b3ebc19b7a1b` |

## 1335. 归档字节序、ELF64 大节表与 DP 信息帧运行期检查

### 编译器与工具链

| 提交 | 功能及验证 |
| --- | --- |
| `24a10f3`、`bc88950`、`e14295c` | KTCC 和 libtcc 读取两种字节序的 BSD 符号目录。objcopy、strip 和 ar 在改写时保留可辨别的端序、宽度和排序方式。大端样本分别检查 32 位、64 位、有序和无序索引，客机链接客户端并执行 |
| `5bc39e5` | 新增 x86-64 SIZE32 和 SIZE64 重定位。部分链接保留加数，最终链接使用实际符号大小。客机验证程序和模块、32 位越界保护和缺少大小的导入拒绝 |
| `5be2a29`、`ebb8fcf` | KTCC 和 libtcc 按输入节数分配组归属表，按名称查找普通节，按签名选择 COMDAT。客机读写 65,279 个节的 ELF64 对象，重复部分链接后内容一致。加入第一个超限节时拒绝替换可写目标文件，旧文件仍能链接运行 |
| `a718e74` | objcopy 和 strip 按目标文件的节数划分工作区。验证最大普通节数、分组重排、符号和重定位更新、混合大小的库成员和 KTCC 链接运行 |

BSD 目录没有端序标志。若两种解释都有效，包括没有符号的全零索引，工具优先小端。这里的大端支持限于归档索引，KTCC 仍以 x86-64 为目标。ELF64 节数包括空节和元数据，普通编号上限为 `0xfeff`，未实现 `SHN_XINDEX`。objcopy 的 COFF 和 PE 上限仍为 511 个节。复测命令见 [TESTING.md](TESTING.md)。

### 驱动和镜像

`f5d8dfe` 在开针后和定期复查时读取整个 DP 音频信息帧。14 个字节逐一注入失配，另测末字节读取超时、恢复索引应答丢失和非零偏移保持。故障模型与左右声道 PCM 检查均通过。NEC8 真机仍需确认 DP 实际播放、附加查询时延、热插拔和唤醒。

标准版和 NEC8 版分别使用 xHCI 检查 USB 2/3 枚举、键鼠输入、替换鼠标和热插集线器。并发首次启动都在等待桌面时超时，错开启动后两版均通过，未放宽超时条件。两份 111 MiB 镜像各核对 2,077 个文件。标准盘验证客机动态库重载和 libtcc 运行，诊断盘验证四核、8 GiB、4K、USB 键鼠及模拟 HDA 报告。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `bbb58add5dd2e470c02788c3e0adf1511efd9de5713179aef9b0ce0ec43e6cbd` |
| `build/nec8/KolibriOS64.img` | `a7b947ed020a709567870eadd3bc07726a49ef9b8e12b285dba304a043e6c6de` |

## 1336. KTCC 浮点和宽字符、归档路径、节名前缀与 DP 电源恢复

### C 运行库与工具链

对照原版 `programs/develop/ktcc/libc.obj/source`，保留 C 实现。64 位运行库按 SysV 调用约定读取参数。KTCC、libtcc、libc 和受影响的 C 应用已重新生成并用 fasm2 组装。[测试说明](TESTING.md)收录了复测命令。

| 提交 | 功能及验证 |
| --- | --- |
| `1cbe826` | `printf` 支持十六进制 binary64 与 x87 输出，含次正规数、带符号零和中点舍入。宿主对照 4,096 个十六进制和 12,000 个十进制格式样本，客机检查寄存器和栈传参、精度及文件输出 |
| `4ce5980` | `objcopy` 支持为全部节或分配节加前缀。20 条客机命令覆盖 ELF64、COFF、节组、重定位、归档索引和输出保护。LLVM 复核分配节前缀 |
| `1204386` | `strtof`、`strtod`、`strtold` 和格式化输入按目标精度直接舍入十六进制数，支持无穷和 NaN。宿主完成 36,000 次转换对照，客机用内置运行库和显式 `-lc` 分别验证 |
| `b290273` | `ar P` 保留和精确匹配 GNU、BSD 和薄归档成员路径，提取前检查越界和冲突。66 条客机命令、LLVM 互通、薄归档、BSD、大文件和 MRI 回归通过 |
| `da8d48a` | `scanf` 宽字段按 Unicode 码点计算宽度，`%n` 返回已消费字节数。文件和字符串测试覆盖跨缓冲区回读、四字节分隔符、范围、截断和非法序列。另测终端定宽输入、175 个 libc 符号及 19 个 libtcc 入口 |

十进制输入仍保留 19 位有效数字，NaN 不保留载荷。宽字段按 UTF-8 解码，空白分类使用 C 区域设置。归档成员路径上限为 255 字节，提取要求父目录已存在，每个输出文件独立写入。

### 驱动与镜像

`07aa014` 在 DP 音频开针后及定期复查时确认功能组和可控部件均处于 D0。旧驱动在新增模拟用例 `0x82` 失败，新驱动通过电源变化、纯 DP 写入保护和 DMA 重启检查。另测 QEMU HDA 左右声道、HDA PCI 和插孔。详见 [NEC8 音频](NEC8-AUDIO.md)。尚需实机验证 DP 输出、热插拔、显示器唤醒后的连续播放和电源查询时延。

两个 111 MiB 镜像分别核对 2,077 个清单文件和 SHA-256。两版内核在关闭 i8042 的 QEMU 中通过 xHCI USB 2/3 枚举、键鼠输入、替换鼠标和热插集线器检查。标准镜像通过 KTCC 动态库重载和 libtcc 执行检查。NEC8 诊断镜像通过四核、8 GiB、4K GOP、USB 键鼠和模拟 HDA 报告检查。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `9c74830d74266977faf08a2ccb8ed06e6163e9847f77c3ebbaca4e968755c11e` |
| `build/nec8/KolibriOS64.img` | `160104c0356bf83196f7503571951b99f161a62a4ba362fcbc2b5379927362cb` |

## 1337. ELF64 扩展节编号、COFF 大对象和 HDA 双插孔通知

### 编译器与归档工具

对照原版 `programs/develop/ktcc/source` 的符号和归档实现，在 C 层分开文件格式和链接器内部表示。沿用 fasm2 生成原生编译器、库及工具。[测试说明](TESTING.md)记录了复测命令。

| 提交 | 功能与证据 |
| --- | --- |
| `00bb1e3` | KTCC 和 libtcc 使用 32 位内部节号，磁盘符号仍为 24 字节。支持节零中的扩展计数、扩展名称表索引和 `SHT_SYMTAB_SHNDX`。Clang 输入经 KTCC 生成 65,541 节对象，libtcc 再次链接后逐字节相同。真实节号 `0xfff1`、`0xfff2` 与绝对符号、公共符号并存，程序执行返回 42 |
| `f6d5865` | C 版 tiny_libmaker 支持扩展编号，按成员流式写入，归档上限从 4 MiB 减 32 字节提高至 64 MiB。客机输出与宿主一致，六种损坏输入均保留原归档 |
| `d4e2203` | tiny_libmaker 用 GNU 名称表保存长文件名。客机测试验证前 15 字节相同的两个文件、15 字节短名、奇数字节填充和符号偏移 |
| `6a203fe` | objcopy 和 strip 按节数分配 COFF 工作区。128 MiB 客机执行 23 条命令，覆盖 65,279 节普通 COFF、104,865 节 BigObj v2 和 65,535 节 PE 数据提取，LLVM 复核重写结果 |
| `ff1aa33` | ar 为带扩展节号的 ELF64 成员生成索引，32 条客机命令含 24 种错误输入。LLVM 复核成员和索引，KTCC 链接执行返回 42 |

首次大节表联测用 34 MiB 测试盘存放多份对象时写入失败。临时盘扩大到 64 MiB 后，嵌入式编译器在同一用例触发固定的 2,048 项分配登记上限。改为动态登记并合并小分配后，256 MiB 客机通过同一组 21 条命令。KTCC 的单个目标文件上限仍为 64 MiB。objcopy 的 ELF64 改写仍限普通节编号，BigObj 暂不支持匿名元数据及短导入对象。

### 声卡和镜像

`5943723` 参照原版 `hda_generic.inc` 对每个输出插针启用检测。耳机和后置 Line Out 独立注册通知。订阅不完整时保留 100 ms 轮询，全部成功时每秒复查一次。HDA 插孔、PCI 和 Coffee Lake 客机测试覆盖 DP 命令期间的插拔、两路优先级、通知丢失恢复和左右声道播放。详见 [NEC8 音频](NEC8-AUDIO.md)。还需在 NEC8 实机核对插拔延迟、切换时扬声器静音以及 DP 真实出声。

标准版和 NEC8 版各为 111 MiB。每个镜像均核对 2,077 个清单文件和 SHA-256。标准镜像完整启动后在客机执行编译、动态库重载和 libtcc 运算。NEC8 诊断镜像通过四核、8 GiB、4K GOP、USB 键鼠及 HDA 报告检查。两版内核均通过关闭 i8042 的 xHCI USB 2/3 枚举、连续键鼠输入、替换鼠标和热插集线器测试。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `5e1829f4d1413f734067da11420eed6354a500021813e78851fbbb2641896e5a` |
| `build/nec8/KolibriOS64.img` | `db12d6735b5edc2a81fa5164c0159ee6a2b51ddb81846953097a19aad397ac1a` |

## 1338. 大型调试符号表、分段程序调试和 HDA 录音选源

### 编译器和调试器

- `ab32f33` 让客机 FASM 按需扩展调试文件缓冲区，多遍汇编可以复用内存。命令行回归逐项核对 18,002 个标签的名称和 64 位地址，并在重编失败后核对旧输出。
- `2dcd788` 让 MTDBG 和 KolDbg 动态读入符号表。寄存器槽独立保存，换表失败时保留原表。宿主机使用地址和未定义行为检测器验证 70,000 个符号与分配失败，QEMU 验证 20,001 个符号和寄存器查询。
- `ff2cfa4` 让 KTCC 和 libtcc 动态扩展调试索引并使用 32 位槽号。调试文件的生成与读取上限统一为 64 MiB。客机完整核对 65,540 个全局变量，还在 KolDbg 里按函数和源码行设置断点。命令行和嵌入式编译结果一致。KTCC 在客机中自举两代的产物逐字节一致，重建的 XD Pascal 和 C-- 分别编译运行原版 hello.pas 和 Base64 编码器。
- `177d8bd` 让两个调试器识别 K64APP01 分段映像的入口、初始化数据和 BSS。只为当前显示行还原零填充数据。宿主样本覆盖 9 MiB 文件和 256 MiB BSS 边界。客机在 `0x400000031` 停下，核对暂停时的变量和退出后文件中的初始值。

### 目标文件与驱动

- `8003699` 让 objcopy 和 strip 在改写 ELF64 时同步更新节号和符号的扩展索引，保留 ABS、COMMON 等特殊编号。压缩后没有高节号引用时移除扩展表。专项测试的 35 条命令通过，llvm-readelf 复核了ELF 文件头、符号和重定位。回归覆盖高编号 COMDAT、混合归档、损坏输入与 KTCC 链接执行。
- `363f83e` 让 HDA 麦克风和线路输入跨 ADC 优先选择已接线插孔。每次启动录音时只检测一次共享插针，测量忙时以 1 ms 间隔最多复读 10 次。AC97 和 HDA 录音、插孔、PCI 与 Coffee Lake DP 回归通过。录音中换插孔仍需重启录音。NEC8 实机的录音电平、偏压、插孔时序、4K 显示和 DP 出声仍待验证。

### 镜像验证

标准版和 NEC8 诊断版均用 fasm2 构建，镜像各 111 MiB。两版分别核对 2,077 个清单文件、EFI、内核、桌面盘和 SHA-256。标准镜像启动后编译并重载动态库，libtcc 测试算得 96。NEC8 诊断镜像在四核、8 GiB 内存、4K GOP 的 QEMU 环境检查 USB 键鼠和 HDA 报告。两版均在关闭 i8042 的环境通过 xHCI USB 2/3 枚举、键鼠环回绕、换鼠标和集线器热插拔测试。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `c99985fe30cf87f41b62409d5422f3fdb46bcb1414a2a0fc2e2aa5f1f414df11` |
| `build/nec8/KolibriOS64.img` | `e8c8fcfda65a546e631a029c4abeee4bc66b93be46d0ed8d30d6fdae260761dc` |

这两版包含 501 个不同的应用程序文件。再次对照原版，固定路径匹配 241/243，开发目录匹配 26/26。按名称匹配的 FASM 目标有 254/265，KTCC 头文件同名入口有 129/130。不同统计存在重叠，仍须分别验证功能和错误处理。

## 1339. 原生 KPACKL、经典内核打包、Obj2Def 大对象与录音热切换

### 打包工具

- `8070084` 增加 [KPACKL](../user/kpackl/README.md)。命令行和桌面共用 C 编码器、分支过滤与分阶段写入。输入使用原生私有内存块，工作区按需映射，文件上限与整文件加载器一致，均为 256 MiB。12 MiB 分段程序原地压缩后从尾部入口返回 42，宿主 LZMA 独立解码后逐字节一致。修复了 TE_Syntax 生成器对旧 KPack 源码布局的依赖，桌面与语法编辑器回归通过。
- `37f6576` 将编码器主动等待的间隔从约 4 KiB 调整到约 64 KiB。保留多任务调度机会，减小大文件每轮等待次数。
- `c6b3993` 为原版 `kernel.mnt` 生成 KERNPACK，保留初始化代码及分支恢复功能。原版 i386 解压器仅嵌入输出文件。修正 fasm2 缩短立即数造成的补丁偏移问题，另加零分支保护。两份样本通过独立 BIOS 启动和逐字节内存核对。原版 0.7.7.0 内核从 225,624 字节压缩为 109,049 字节，软盘副本启动到桌面并完成自动运行。此格式只用于原版 BIOS 内核，64 位系统仍通过 UEFI 加载。

### 开发工具与声卡

- `fc21022` 让 Obj2Def 解析 ELF64 扩展节数和符号索引。28 条客机命令验证高编号 EXPORTS、特殊符号区分及失败保护。Clang 和 KTCC 样本的两个客户端均返回 42。
- `5f6f8f6` 为 Obj2Def 增加 AMD64 BigObj v2 支持。48 条命令验证 32 位节号、20 字节符号、65,536 条重定位及 42 类坏输入。两个 Unicode 客户端返回 42。短导入对象和匿名元数据仍未支持。
- `fd1e514` 让 HDA 在持续录音时检查同一 ADC 末级的同类插针，切换时保留增益和静音，失败时恢复原路径。HDA 和 AC97 录音、插孔、PCI 与 Coffee Lake DP 回归通过。跨 ADC 需重启录音，切换会丢弃部分 DMA 数据。NEC8 实机的录音和 DP 输出仍待验证，详见[声卡记录](NEC8-AUDIO.md)。

### 镜像验证

两版镜像均为 111 MiB，已核对 2,079 个清单文件和 SHA-256。标准盘验证正常启动、动态库重载与 libtcc 执行。NEC8 诊断盘在四核、8 GiB、4K GOP 的 QEMU 配置中检查 USB 键鼠、HDA 和插针报告。两版均关闭 i8042 验证 USB 2/3 枚举、输入环回绕、换鼠标和集线器热插拔。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `a1fe40ac2bafb3f19c3d0d8174b88df0160af38827abd124602611c9fe75f099` |
| `build/nec8/KolibriOS64.img` | `cd8722b0e2cc0bea6a632cf5cb670ad766f1269a885ffc1edfbe922d3f9e617f` |

镜像含 502 个不同的应用程序文件。与原版固定路径匹配 241/243，开发目录匹配 26/26，FASM 构建目标按名称匹配 255/265。这些统计不能证明功能复刻比例。

## 1340. 控制台标准输入、直接运行 C 脚本、Objconv 高节号和跨 ADC 切换

### 内核与 C 工具链

- `a678536` 增加子进程控制台操作 `CONSOLE_READ_TEXT`。Ctrl+D 之前的文本读完后，下次读取取走分隔符并返回 0。后续字节和扫描码留给前台程序。原始字节读取仍可接收值为 4 的字节。双核测试验证 12,013 字节输入、非阻塞空读、无效缓冲区回滚和前台交接。
- `1bc5ad8` 按原版 TinyCC 的 `-` 约定从标准输入读取源码。15 条客机命令覆盖预处理、C 和汇编输入、默认文件名、依赖、直接执行、失败回滚以及 libtcc 的 `freopen`。KTCC 在客机连续自举两代，两个 859,880 字节的产物逐字节一致。重建的 XD Pascal 和 C-- 都能编译运行各自的样例。
- `8222d69` 让 TERM 把 Ctrl+D 转发给 Shell 的前台程序。通过键盘输入 `int main(){return 42;}` 后结束输入，检查返回值并继续执行 Shell 命令。编译器直接读取文本，未提供回显和行编辑。
- `06e6e5b` 让 C 实现的 Shell 识别原版 TinyCC 的脚本首行。直接执行 ex1.c 和 ex4.c，另验证嵌套脚本中的空格路径、空参数、字面量 `@name`、键盘和失败恢复。只允许指定 tcc 解释器及 `-run`，其他开关可通过显式的编译器命令传递。
- `eee195b` 增加 Objconv 从独立 AMD64 COFF 和 BigObj v2 转扩展 ELF64 的路径。使用连续缓冲区和 32 位索引。Clang 18 和 21 两组对象通过 23 条命令及 LLVM 复核。两个 KTCC 客户端返回 42，15 种错误输入保留旧输出。反向转换仍输出普通 COFF。该工具不改变原调用约定。

### 录音与镜像

`f0bdec8` 让 HDA 可在不同 ADC 间切换录音输入，保留录音进程、DMA 缓冲区、采样格式、增益和静音。新 ADC 占用或不能精确表示旧增益时继续走原路径，绑定失败时尝试回滚。双 ADC 模型检查了丢弃切换中的数据、后续录音、故障恢复与 DP 播放隔离。HDA、AC97、插孔、PCI 和 Coffee Lake DP 回归通过。切换可能短暂断音，同 ADC 改动上级路径仍需重开录音。NEC8 实机的偏压、延迟和 DP 出声仍待验证。

两版镜像均为 111 MiB，分别核对 2,079 个文件和 502 个应用程序文件。标准镜像验证动态库重载和 libtcc，诊断镜像在四核、8 GiB、4K GOP 的 QEMU 中验证 USB 键鼠与 HDA 插针报告。两版均在关闭 i8042 时检查 USB 2/3 枚举、键鼠输入、换鼠标及集线器热插拔。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `daad9a20ddbddc4fac5dc2aa2e6a03be51b29c99f3e7ce8a883a61501e2d5980` |
| `build/nec8/KolibriOS64.img` | `a8559da6bd07b496544af85d9120263325d8a706e819e45c826c12c94647e739` |

## 1341. KTCC 链接脚本和归档组、Objconv 反向转换、HDA 多级录音选源

### 编译器与工具链

- `c93b01e` 根据原版 `programs/develop/ktcc/source/tccelf.c` 恢复链接脚本。KTCC 和 libtcc 共用 C 实现。每个归档组保留已校验的成员表和文件快照，重复扫描索引直至没有新成员可用。已选成员只装入一次。支持嵌套相对路径、带空格文件名、部分链接和依赖文件保护。沿用原版对 `AS_NEEDED` 的处理，跳过其中的文件。只接受文本形式的 `.so` 脚本。
- `c7e7850` 支持命令行和 libtcc 批量选项中的 `--start-group` 和 `--end-group`。相邻组彼此独立，拒绝命令行嵌套。链接脚本及归档组共 47 条客机命令。另通过 53 条归档与目标文件用例、47 条 COMDAT 联动用例和 libtcc 接口测试。KTCC 连续自举两代的 866,264 字节产物一致。客机重编的 XD Pascal 和 C-- 分别编译运行原版 hello.pas 与 Base64 编码器。
- `1de3c81` 让 Objconv 从独立的高节号 ELF64 可重定位文件生成 AMD64 BigObj v2。验证扩展节索引、关联节的高位编号、重定位、COMDAT、旧输出保护及 KTCC 往返链接。38 条新命令中，三个客户端均返回 42，24 个错误输入保留原文件。LLVM 复核和原有三个 Objconv 专项均通过。单个输入、输出分别限 64 MiB。格式转换保留原机器码的调用约定。

### 音频和镜像

`ac982ff` 支持录音期间在同一 ADC 的不同分支间切换输入，保留分叉点之前的设置。检查播放占用、增益、静音、电源恢复、切换失败回滚和 DP 播放隔离。丢弃切换过渡页后，模型逐字节核对下一页的 4,096 字节。HDA 和 AC97 录音、插孔、PCI 和 Coffee Lake DP 回归通过。NEC8 实际主板的麦克风偏压、插拔噪声、录音缺口、DP 发声及显示器休眠恢复仍需真机验证。

标准版实测动态模块重载及 libtcc 客户端。诊断版在 QEMU 四核、8 GiB、4K GOP 下检查 USB 键鼠、HDA 编解码器与模拟插针报告。两版均通过 xHCI USB 2/3 枚举、键鼠输入、替换鼠标和集线器热插拔测试。

两版镜像各 111 MiB，均核对 2,079 个文件和 502 个应用程序文件。原版发行路径匹配 241/243，仍缺两个 BIOS 引导目标。开发目录匹配 26/26，FASM 构建目标按名称匹配 255/265。上述数量只描述文件覆盖。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `6853d6412a5985d66319b855d54c3ae6e1d625cdcceed9f405eed6066713ec30` |
| `build/nec8/KolibriOS64.img` | `9b21b0ee674487f76f53addf9ae0dab692457dff2f2bfad33a847957661246da` |

## 1342. 独立主栈、编译器栈、静态库转换与 DP 唤醒

### 内核和工具链

- `db6373c` 为紧凑、分段和 KPCK 可执行文件提供独立的主线程栈。K64APP01 标志位 3 表示偏移 36 的 32 位字为预留字节数。栈顶为 `0x430000000`，容量 4 KiB 至 128 MiB，按 4 KiB 页分配。首次读写得到清零的 RW/NX 页，位图用于统计驻留页并在退出时逐页释放。未设置该标志的程序保留原布局。
- `d8d0478` 在命令行、直接执行和 libtcc 恢复原版 KTCC 的 `-stack=字节数`，也接受 `-Wl,--stack,字节数`。内核及编译器各 20 条客机命令通过，另验证 5,121 MiB 客机的分段装载、超过 4 GiB 的稀疏分配和 272 MiB 实际分配。两代客机自举的 KTCC 均为 866,872 字节，逐字节一致。
- 随盘 KTCC、C-- 和 XD Pascal 各预留 16 MiB 独立栈。QEMU TCG 下发现 XD Pascal 编译时 80 位浮点临时值跨过不连续的页，写坏相邻物理页。原生生成器将两个相关的 C 浮点计算改用有地址的变量，并检查生成代码中相对帧指针的十字节访问。重新测试 2,048 层 C 表达式及出错恢复、原版 Hello 和 Base64、浮点转换及启动参数。此处修复了编译器的已知访问，未验证模拟器的所有跨页浮点操作。
- `7942a62` 让 Objconv 在静态库中逐成员转换高节号 ELF64 和 AMD64 BigObj，重建 GNU 及 Windows 目录。23 条客机命令覆盖符号改名、长名、两次跨成员链接和 13 个坏输入，另通过 LLVM 和 38 条高节号回归。尚未转换导入库、thin 归档或嵌套归档。

### 显示音频、构建及镜像

`aef3c2e` 处理 HPD 保持高电平的显示器长时间休眠。三次快速重试后，临时失联按 5、10、20、30 秒间隔重新探测。画面恢复可提前触发。链路速率变化后重算音频时钟。Coffee Lake、HDA PCI、插拔、采集与播放模型通过。纯 DP 断流时排队样本可能丢失，已退出的播放器需要重启。NEC8 实机的 DP 发声与休眠恢复仍需硬件验证。

`fce68e0` 修复 Linux CI 构建内核时 fasm2 低地址空间不足的问题。固定版本的宿主在临时目录自举，再次汇编自身并比对二进制。后续按每个推送的提交 SHA 跟踪工作流。两版镜像均为 111 MiB，核对 2,079 个文件及 502 个程序文件。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `5a7a5a7d5b17f1dcbb4c6be763796b868c7a6d716416ccf85eed834a4e099ecc` |
| `build/nec8/KolibriOS64.img` | `bff431661cfcfe2c7a0a6800523026d3187c7f587020268feb1878b2696e017c` |

## 1343. 工具链批处理、DP 播放恢复和 USB 应用回归

### 同一工作区的原版对照

执行 `python3 tools/compare-program-paths.py --unmatched --fasm-targets`，得到下表。脚本只统计符合筛选条件的安装路径和构建目标，未执行 Tup 条件判断。名称有差异的程序也会落在未匹配组，例如 ARCANOID_MINI 和 NUPOGODI。功能验收还需对照操作结果、文件兼容性、异常处理及硬件行为。

| 检查 | 匹配 | 剩余 |
| --- | --- | --- |
| 原版发行脚本中的程序路径 | 241/243 | BIOS 启动目标 MTLDR 和 MTLD_F32 |
| 其中 develop 目录 | 26/26 | 各工具的命令行、运行库及输出格式仍需逐项对照 |
| 原版简单 FASM 构建目标按名称匹配 | 255/265 | 10 个待按源码和用途核实 |
| 64 位桌面快捷方式目标 | 36/36 | 未据此判断应用内部功能 |

### 已验证的增量

- `823cd0c` 将 KTCC 批处理参数和待链接库的上限提高至 4,096。客机测试覆盖 98 个混合输入和 98 个库、超限拒绝及输出冲突保护。两代客机自举的 KTCC 均为 868,104 字节，逐字节相同。客机重建的 XD Pascal 和 C-- 能分别运行原版 Hello 和 Base64 示例。
- `67c3822` 让 Objconv 保留混合 BigObj 静态库内的短导入成员并重建 Windows 索引。导入成员仍未转换为 ELF。`31bd9e3` 让 C 版 Objcopy 为 ELF64 添加符号，覆盖高节号、无符号表输入和归档重建。5 次 KTCC 链接运行通过。新增符号暂不支持 COFF。
- `8ba38ae` 恢复 C 版 Shell 的 UTF-8 行内编辑和历史导航。`463fafe` 在 KTCC 客户端预读键盘后仍交付关闭事件，验证关闭后仍可读取缓存的按键。MsgBox 回调和 RasterWorks 客户端关闭通过。`917f342` 修复 XD Pascal LibImg 生成器版本差异。
- `cf71dc9` 修复大镜像下 SDSC 测试卡截断及多盘提示符检查。`fc9db86` 用 USB HID 报告验证 Tinypad 双轴滚动。应用多媒体键通过单独的 USB 端点传入，检查每次按键的按下和释放。
- `e1c330f` 检查播放中 HPD 在线但连续一秒帧号不变的情况。模拟镜像保持播放，纯 DP 暂停接收写入，重新读取 EDID 并等到新帧后恢复。QEMU 模型覆盖计数回绕、同链路重试和恢复后的写入。仍需在不同 NEC8 主板和显示器上核对 4K 画面、DP 实际声音、休眠唤醒和 USB 端口。

两个镜像各 111 MiB，均通过本地 SHA-256 和 Ventoy 内容检查。每份含 2,079 个清单文件和 502 个不同的程序载荷。上述记录来自本地专项验证，远端全量回归另见对应提交的 GitHub Actions。

## 1344. 私有地址预留的索引开销

原版 `core/heap.inc` 的 68.26 可释放内存块的部分物理页。64 位版还允许先预留整块地址，首次访问时再分配数据页。此前即使完全没有访问数据，每个 2 MiB 区间也要分配一个 4 KiB 索引页。现在[进程目录](../kernel/app/block-index.inc)直接记录区间开头连续预留的页数。遇到新块头、非连续空洞或首次触页才展开位图。缩小和回滚直接从末端扣减，搬迁时按源区间和目标区间各自的边界拆分。

在 192 MiB 的 QEMU 客机内用同一份 KTCC 程序预留 8 GiB，原内核和新内核的空闲页分别减少 4,096 页和 1 页，释放后均恢复初值。该值只计本次预留增加的物理页，不含任务的固定目录和后续实际访问的数据。另通过 5,121 MiB 客机的[稀疏搬迁与大对象测试](../tests/stage2-desktop/ktcc-memory64.c)、四核进程测试和高低地址页池混合测试。

## 1345. KTCC 文件流、Objconv 导入改名和显示器时序

- `6be0d22` 在 KTCC 内嵌运行库和 libc.a 中恢复原版 `fopen_r` 与 `fclose_r`。调用者可以提供 FILE 存储，失败后可重新使用。验证了目录拒绝、重开、缓冲写回、退出清理和原版三个文件示例。客机中连续两代 KTCC 均为 869,752 字节，内容一致。客机重建的 XD Pascal 和 C-- 分别编译运行原版 Hello 与 Base64。
- `f6f0cd9` 在头文件中公开原版字符表和掩码。两个链接方式均核对全部 257 个表项和 11 个分类掩码。另一个 SDK 专项成功解析 1,095 个库符号引用。该测试只检查解析结果。
- `1ebeb30` 在原版 Objconv C++ 适配层同步修改 COFF 导入记录、静态成员引用和两张 Windows 索引，保留 DLL 地址解析所需的入口名称或序号。LLVM 18 的实链检查覆盖 NOPREFIX、UNDECORATE 和序号。需要 EXPORTAS 的任意改名仍受链接器支持限制，详见 [Objconv 说明](../user/objconv/README.md)。
- [UEFI 引导器](../kernel/boot/bootx64.asm)在已有的基础 EDID 和 CTA 选择逻辑上支持 DisplayID Type I 和 Type VII。它从固件公布的模式中选取合适的分辨率。只要固件未公布目标模式，这一改动就不能单独使屏幕达到目标分辨率。各型号 NEC8 的 DP 直连和休眠恢复仍需真机验证。

标准版和 NEC8 版均通过启动契约及 Ventoy 内容检查。GOP 测试完成 20 组分辨率和边界检查，其中 6 组使用 DisplayID，另通过安全区的 USB 平板点击。NEC8 成品盘在 8 GiB 四核客机中显示 4K 桌面、USB 键鼠及 HDA 报告。以下校验值对应本地两份 111 MiB 镜像。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `dc1ecf621ba64a391cb12a7149e6944c9e84227448738b667826daa9132c42d2` |
| `build/nec8/KolibriOS64.img` | `049993355c0a473cc53c3640c488dc32efc8c1a08b2d9c87f9eb04f28730d550` |

## 1346. Windows 混合归档和成品镜像核对

- 针对包含 DLL 导入项的静态库，64 位版的 [Objcopy 与 Strip](../user/objcopy/README.md) 用 C 修改普通 AMD64 COFF 与 BigObj 成员，同时保留短导入记录，重建两张指向新成员位置的索引。直接修改导入名会被拒绝。用 [QEMU 和 LLVM](../tests/stage2-desktop/check-objcopy-imports.py) 验证修改后链接、30 个拒绝用例和输入保护，另通过 GNU 与 BSD 归档回归。
- `1d15685` 恢复 KTCC 的三个 MsgBox 接口。原版 C 示例在 main 返回后仍能响应选择。另验证跨源文件替换对话框、回调和 Esc。
- `0095e4f` 在 OHCI 等待集线器请求时继续处理已完成的键鼠报告。超时期间三个按键的六次报告和文本均通过检查，另通过嵌套集线器热拔插和磁盘写入隔离测试。
- `41afed9` 在 Coffee Lake DP 仍报告连接但持续失锁时延长重训间隔。模拟验证了自行恢复、重新训练及 HDA 左右声道。NEC8 各型号的实际显示、音频和休眠恢复仍待真机验证。

对照原版 `8d5545ae7`，运行 [程序路径检查](../tools/compare-program-paths.py) 匹配 241/243 条静态安装路径，剩余 MTLDR 和 MTLD_F32。该检查不展开通配符，也不求值构建条件。[KTCC 头文件检查](../tools/compare-ktcc-api.py) 匹配 129/130 个名称，尚缺 `_ksys_save_ramdisk_fd`。两项统计都不能衡量功能一致性。

两份 111 MiB 镜像各有 2,079 个清单文件、952 条原生程序路径和 502 份独立程序内容。标准盘验证了客机内编译、动态模块重载和 libtcc 客户端，NEC8 诊断盘在四核 8 GiB QEMU 中通过 4K、USB 键鼠及 HDA 引脚报告检查。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `fc6803f1bee6380b4152d14823e10a72bad222e83df256071bb4c4d798019626` |
| `build/nec8/KolibriOS64.img` | `10ee27a5c2db4f146ff2b12f0a5fa4355f7dd374ad9e073e8b503d52510ff013` |

## 1347. 原版 RAM 盘保存、工具链与 NEC8 显示和功放

- `67fe5c6` 恢复原版 16 号调用。使用 1,440 KiB 固件原始镜像时从外部 FAT32 盘启动。客机内编译的 KTCC 程序及 RDsave 分别向两台虚拟软驱写入整盘，核对全部 2,880 个扇区和相邻盘。原版 `sys/ksys.h` 的 130 个命名入口现已全部匹配。这一数字不证明所有参数和行为均与原版相同。文件导出另外核对了 35,651,584 字节和 81,788,928 字节两个镜像。
- `099c40c` 为 C 版 Objcopy 增加按组反转和按间隔提取字节。36 条客机命令覆盖原始数据、ELF64、COFF 和 PE 布局、KTCC 链接及错误保护。宿主 LLVM 另核对了输出对象。
- `1a539d7` 修正 KTCC 在匿名联合体中按字段初始化时误把其他分支当成后续字段的问题。内嵌运行库和 libc.a 两种链接方式均通过。客机连续两代编译器同为 869,880 字节且内容一致，另通过 95 个回归用例、19 个 libtcc ABI 用例和系统内重建的 XD Pascal、C-- 示例。
- `f34e251` 恢复原版 BoxLib C 示例的打包坐标、指针字段和首次使用自动装入。原始示例在客机通过输入、焦点、复选框和滚动条测试。安装盘保留为结束符多预留一字节的增强示例。
- `bdbf8e8` 在 HDA 模拟输出初始化失败后恢复外部功放并读回控制位。首次写入未生效时重试一次。模拟验证了写入被忽略、应答丢失以及后续插针和转换器清理。
- [引导器](../kernel/boot/bootx64.asm)识别 CTA 视频格式首选列表，支持屏幕在基础块列出兼容的 1080p 而在扩展块优先列出 4K。新增六组实际启动用例，覆盖直接模式编号、跨块时序引用和错误回退。该选择仍受固件提供的模式限制。实机刷新率、模拟功放、DP 扬声器和插拔行为仍需在各机型上核对。

两份 111 MiB 镜像通过引导契约、SHA-256 和 Ventoy 内容检查。标准盘在客机内完成模块编译、重载和 libtcc 客户端运行，NEC8 诊断盘在四核 8 GiB 客机内显示 4K、USB 键鼠和 HDA 报告。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `a693ebcbea8907e782c9e5948539e6ecc6a35ce785febe21293143cb3b64fee5` |
| `build/nec8/KolibriOS64.img` | `4265a6b5e8a89f62774a19ab66a4b1c4241a2a9318315811d7ad902a4ba13934` |

## 1348. 交还稀疏内存后的索引回收和工具链兼容性

- 在 8 GiB 私有地址区中保留一个已映射页，另在 64 个不同的 2 MiB 区间各写一页。交还后，旧内核比写入前少 64 个空闲物理页。新内核识别从区间起点连续的空洞，确认没有其他空洞或分配记录后，回收对应的索引页。相同用例下差值降到 0，节约 256 KiB。连续交还可直接扩展空洞，已经交还的前段按范围跳过。重复交还、再次读取零页、保留后段及相邻分配的测试通过。
- `6339c17` 让 KTCC 的标准流地址可用于静态初始化，保留旧对象引用的指针符号。在 4 GiB 以上验证了两种链接方式、跨对象引用和重定向。原版 WHOIS 直接通过编译和文件打开失败路径。隔离网络测试仅在临时副本中修正原版字符串终止字节的分配，核对三次查询、转介、FAT32 文件和终端输出。
- `4e768a3` 在标准流参数之外支持原版 `getc()` 和 `putc(ch)`，测试包括函数指针、只求值一次、原版目录示例和随盘版本。系统内连续两代 KTCC 同为 870,024 字节且逐字节一致。重建的 XD Pascal 和 C-- 分别编译运行了 Hello 和 Base64 示例。
- `36aec01` 为 C 版 Objcopy 增加 `--gap-fill` 和 `--pad-to`，覆盖高于 4 GiB 的 ELF64 装载地址、PE、COFF 和原始数据。填充专项 32 项与交织提取回归 36 条命令通过，另对照 LLVM 18 的二进制输出。

[原版安装路径对照](../tools/compare-program-paths.py)匹配 241/243 条固定路径，两个缺项为旧式引导工具 MTLDR 和 MTLD_F32。另按字面 FASM 规则核对，265 个候选名称中 10 个未匹配。两种统计有重叠，且都不能度量功能完成率。[系统调用对照](../tools/compare-ktcc-api.py)匹配全部 130 个命名入口，参数语义和实际行为需分别核验。

标准盘和 NEC8 诊断盘各 111 MiB，均通过 EFI、SHA-256 和内容检查。每份包含 2,079 个清单文件、50 个原生库路径、952 个程序路径和 502 份程序。诊断盘在四核 8 GiB QEMU 中通过 4K GOP、USB 键鼠和 HDA 引脚报告检查。[NEC8 实机验收](NEC8.md#真机验收)仍待完成。

标准盘启动后用 KTCC 编译模块和调用程序，运行后再动态装入，并编译运行 libtcc 客户端。另在 5,121、1,088 和 192 MiB 客机核对高低地址内存分配与回收，共享帧缓冲、线程栈和嵌套窗口回归均通过。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `9bc5a0a6a6d787b751a734882c248ae624b143cdcf5e100253aa12ed39096037` |
| `build/nec8/KolibriOS64.img` | `bbd97ae7406ce7ca9b376da9558961a2bd348b442c2c49b2e8a8a494bedcae37` |

## 1349. KTCC 宏报告、地址布局、DP 音频和高端内存大页

- `52b3c6c` 为 C 头文件恢复原版 106 个键盘扫描码常量，使用 USB HID 区分小键盘与扩展按键。原版枚举值、内嵌运行库和 libc.a 两种链接方式、左右 Ctrl、E0 按下及释放、后台热键均通过。
- `22d85c2` 在 KTCC 和 libtcc 中接入原版 `-dM`、`-dD`、`-P0` 和 `-P1`。初始环境只列当前有效的定义，后续按源码顺序报告定义和取消定义。13 条新增客机命令验证长宏、头文件、标准输入、输出保护和预处理结果再编译。另通过 95 个上游回归用例、19 个 ABI 用例和客机自举，两代 KTCC 均为 870,632 字节且内容相同。
- `6714635` 为 C 版 Objcopy 增加节地址设置和相对移动。37 条客机命令覆盖 ELF64、归档、PE、COFF 和 ROM 布局，含重复模式与通配符优先级。LLVM 另核对高于 4 GiB 的地址和保留的外部重定位。
- `a2beeba` 在 DP 音频工作时检查 Intel 节点 8。模拟健康通路、分别丢失两个使能位、两个使能位同时丢失和三种读写失败。验证按需恢复、保留其他位、错误回滚以及模拟输出继续播放。QEMU HDA 左右声道测试通过，实体 NEC8 的 DP 显示器出声仍待验证。

[高端内存映射](../kernel/mm/highmem.inc)检查 CPUID 的 PDPE1GB 位。物理地址对齐、同一可回收 UEFI 描述符内连续的完整 1 GiB 区间可以使用内核大页。先排除帧缓冲涉及的页并准备 16 份位图，再发布映射。其余区间沿用 2 MiB 和 4 KiB 映射。用户分配、清零和回收仍按 4 KiB 进行。

[高地址内存测试](../tests/stage2-desktop/check-highmem.py)从 QEMU 读取正在使用的 CR3，遍历高端物理内存的内核页表。开启和关闭大页时物理区间一致，均为内核可读写、不可执行。下表各行分别统计三种大小的末级映射。

| 客机内存 | CPU 和帧缓冲设置 | 1 GiB | 2 MiB | 4 KiB |
| --- | --- | ---: | ---: | ---: |
| 5,121 MiB | 关闭 PDPE1GB | 0 | 1,536 | 256 |
| 5,121 MiB | 开启 PDPE1GB | 3 | 0 | 256 |
| 8,193 MiB | 关闭 PDPE1GB | 0 | 3,072 | 256 |
| 8,193 MiB | 开启 PDPE1GB | 6 | 0 | 256 |
| 8,193 MiB | 开启 PDPE1GB，模拟跨页帧缓冲 | 5 | 510 | 1,278 |

8,193 MiB 客机分别实写 1 GiB 并回收，空闲页数均恢复到分配前。引入帧缓冲后恰好排除了相邻两个 4 KiB 页。另通过 1,088 MiB 混合分配和 192 MiB 纯低端内存测试。页表统计只反映映射层级和数量，尚未在 NEC8 测量实际性能。

两份 111 MiB 发行盘通过引导契约、SHA-256 和内容检查。标准盘通过客机模块编译、调用、重载和 libtcc 客户端测试。NEC8 盘在四核、8 GiB 客机内启动并报告 4K GOP、USB 键鼠和 HDA 引脚。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `bda8124d97808818822f15df2091c64e852bbf65edb4d36301ab87042f8768fb` |
| `build/nec8/KolibriOS64.img` | `8aa2e0ff8d1776274f3896e2438789d4f047aaddebc7edaafc09f8f3ff7d9ab8` |

## 1350. C 脚本、窗口标题、Intel HEX 和桌面回归

- `fd25e4f` 在 KTCC 的窗口创建与改标题接口识别原版 CP866、UTF-16LE 和 UTF-8 标记。内嵌运行库和 libc.a 分别通过 11 组字形对照。无标记时优先使用 UTF-8，歧义文本可显式指定编码。标题上限为 63 个 UTF-8 字节，截断时保留完整字符。
- `d640b1b` 在 C 版 Objcopy 中接入 Intel HEX。34 条命令覆盖稀疏地址、跨 64 KiB 边界、起始地址和无效记录。另通过 37 条节地址回归命令。双向对照使用 LLVM，部分非零 CS 的 03 记录按 GNU 的 CS:IP 格式核验，LLVM 18 无法读取其中一些值。
- `58c43d9` 支持原版 TinyCC 解释器传递的一组 `-run` 选项。脚本编译后再按需提取该组选项中的静态库成员。12 条客机命令核对头文件路径、宏、命令列表、标准输入、参数边界和失败清理。两代客机自举编译器均为 871,544 字节，逐字节相同。由第二代生成的 XD Pascal 和 C-- 分别编译运行原版示例。
- `b491620` 让 C 版 Shell 识别脚本解释器行内的编译选项。测试覆盖带空格的路径、静态库、程序参数中的字面 @、前台输入与退出状态，并拒绝额外输入、输出覆盖、响应文件和不完整的选项。

[ScrV 回归](../tests/stage2-desktop/check-scrv.py)在等待桌面就绪后直接对照壁纸资源。旧测试可能把临时窗口遮挡的画面当成壁纸，且四个采样点均在查看器外。现在三次 Escape 都要恢复原来的四点和窗口内两点。单独运行一次、并发运行两次均通过。远端旧任务没有留下失败截图，尚不能确认当时遮挡的来源。

两版 111 MiB 镜像通过 SHA-256、EFI 和 2,079 个清单文件检查。标准盘在客机中编译、调用和重载动态模块，并运行 libtcc 客户端。NEC8 诊断盘在四核 8 GiB QEMU 中核对 4K GOP、USB 键鼠和 HDA 模拟引脚报告。实体机 DP 音频和各 USB 端口仍待验证。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `1a37cfd5f9e400d190cdb8acf84e3aa9aa8f46f27a35567a98184db38f94151b` |
| `build/nec8/KolibriOS64.img` | `f6bc00affd0ad455594f692ec841e7abbc94255e44de572751a48030418761d9` |

## 1351. USB 键盘状态、编译器搜索诊断、固件转换和 LibImg 缩放

- `eb6713a` 将错误报告的处理从 USB 键盘数组扩展到多键无冲位图。ErrorRollOver、POSTFail 和 ErrorUndefined 对应的包不改变任何已按键。通过宿主分报告测试，以及 QEMU 中按住八键、注入三次错误并恢复、拔插后回退 Boot 的测试。
- `e8888e2` 对照原版 `drivers/usb/usbhid/keyboard.inc`，将共用扫描码 0x2B 的两个键位在报告合并后统一计数。四键盘用例检查交接、自动重复、按下和释放次数、指示灯和热插拔。标准内核和 NEC8 内核均通过 USB 2.0 / 3.0 枚举、越过环尾的键鼠输入和插入集线器后的鼠标重连。
- `d42a12f` 在 C 版 Objcopy 增加 Motorola S-record。与 Intel HEX 互转时保留稀疏地址和入口，入口过高时扩大记录地址宽度。44 条 S-record 命令与 34 条 Intel HEX 命令通过。S4 和私有符号扩展未支持。
- `e4e85d5` 对照原版 KTCC 的 libtcc.c 恢复 `-vvv`，把静态库、模块定义、目标文件和链接脚本的路径加入诊断。16 条命令验证 KTCC 和 libtcc 的嵌套头文件、搜索失败和输出保护。脚本参数、归档组、链接脚本及 libtcc 回归通过。两代客机自举编译器均为 874,120 字节且逐字节相同，均包含本节的图像运行库。客机从源码生成的 XD Pascal 和 C-- 编译并运行了原版示例。

[LibImg 的 C 实现](../user/ktcc/include/clayer/libimg.h)与 XD Pascal 复用灰度、BGR 和 BGRA 的裁剪与缩放。除拉伸外，支持整数倍、平铺、适应矩形、按宽、按高和覆盖矩形。原版 `scale.asm` 在尺寸计算中将几种等比模式引向同一分支。这里按模式名和裁剪区分别计算比例，保留两次定点双线性插值的截断行为。逐帧保留动画标记、顺序和延时，写入前先校验整条目标链。索引图需要先转换，未实现双三次和 Lanczos 插值。

[客机像素测试](../tests/stage2-desktop/check-ktcc-img-scale.py)分别运行头文件内联、libimg.a 和 LIBIMG.K64 三条路径。既有 384×256 的 C 示例和 200×150 的 Pascal 示例通过像素对照。另通过两种 Pascal 前端的 GIF、PNG、PNM 验证。旧提交 `8ba38ae` 的远端截图显示回调窗口停留在关闭按钮点击后。此提交早于 `463fafe`。当前镜像配套的 KTCC 通过回调窗口关闭、未读按键下关闭 BUF2D 和 USB 键盘扫描码验证。新提交的远端回归结果待确认。

两份 111 MiB 镜像均通过 SHA-256、EFI 和 2,079 个清单文件验证。标准盘通过动态模块编译、重载与 libtcc 客户端测试。NEC8 盘在四核 8 GiB QEMU 中报告 4K GOP、USB 键鼠和 HDA 模拟引脚。各型号主机的物理插口、DP 显示及实际音频仍需实测。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `5177983b2802feb25ccb2b741ec1d689ec4851d50673affcc121d7967432834e` |
| `build/nec8/KolibriOS64.img` | `35526f85211ef3a01d49391a1f0b967160de46d0b4a9e597820920232db6980c` |

## 1352. 高端内存用于图形缓冲区和临时盘，补齐 ar 时间操作和 KTCC 控制台回调

- `b5fe30d` 将桌面画布、GOP 影子缓冲区、截图、全屏上传、窗口和 USB HID 报告布局的动态映射接入高端内存。内核只接受已分配的高端物理页，映射为内核可读写且不可执行。页表和需要低地址的 DMA 缓冲区保留原分配方式。4K Gears 全屏时实查 24,457 个互不重复的物理页。5,121 MiB 客机全部位于 4 GiB 以上，1,088 MiB 客机有 16,258 页位于高端、8,199 页位于低端，512 MiB 客机全部位于低端。三个配置均核对了恢复窗口和退出后的页表。大窗口、KIV、zSea、Fplay 和 EasyShot 回归通过。
- `31b2f6b` 将 TmpDisk 的索引、FAT32 元数据和文件内容按需分配到高端内存。创建 1 GiB 稀疏盘、写入并读回 8 KiB、删除临时盘时，高端页占用依次从 270 变为 276、280 和 270。还通过了低端内存回退、桌面管理和 KTCC 控制接口测试。8,193 MiB 客机在启用和禁用 1 GiB 大页的情况下均实写并回收 1 GiB 堆，模拟 GOP 区域精确排除两页。
- `75494a3` 保留 ar 的 C 实现，增加保存归档时间、按修改时间更新和提取时恢复日期。35 条日期命令和 66 条路径命令通过客机与 LLVM 验证。FAT 时间分辨率为两秒，提取后设置时间若发生 I/O 错误，文件内容仍保留。

对照原版控制台的 `test_gets2.asm` 示例，[KTCC C 控制台](../user/ktcc/include/conio.h)将 Tab、功能键和方向键交给回调处理，允许替换输入缓冲区并重绘跨行文本。[客机测试](../tests/stage2-desktop/check-ktcc-con-gets2.py)通过内联和链接 libconsole 两种方式核对键值、文本、光标、长度边界与提前返回。另通过 clayer 库回归和生成文件一致性检查。

两份 111 MiB 成品盘均通过 SHA-256、EFI、内核与 2,079 个清单文件校验。标准盘通过动态模块编译、重载和 libtcc 客户端测试。NEC8 诊断盘在四核 8 GiB QEMU 中通过 4K GOP、USB 键鼠与 HDA 模拟引脚报告检查。各机型的实际 DP 显示、声音输出、重连及物理 USB 端口仍需真机验证。

本轮镜像含 952 个原生程序路径、502 份不同程序和 50 个原生库路径。原版固定安装路径匹配 241/243，缺少 MTLDR 与 MTLD_F32。开发类固定路径为 26/26，KTCC 系统接口名称为 130/130。该清单未逐个验证应用交互、系统调用参数和异常行为，不能据此计算整体功能完成率。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `7cb7e99575f3782dc85ef47f9f5642d8b865244fac5578ea2cf6bd573cbb7e7b` |
| `build/nec8/KolibriOS64.img` | `4b3497e5e978fddd29b9b0241e4814a079c032821ae8492e7715df3b52611df3` |

## 1353. DP 显示器分段读取、HDA 录音重插和高端内存模块装载

- `d145871` 为 C 版 Objcopy 和 Strip 补上 `-p` 和 `--preserve-dates`。输出保存访问日期和修改时间，文件属性保持独立。27 条时间命令和 20 条节名前缀命令通过客机及 LLVM 验证。FAT 访问日期精确到天，修改时间精确到两秒。设置日期失败会报告错误，已写出的内容保留。
- `ab9f720` 让 Coffee Lake 显示音频在 EDID 短回复后按实际收到的字节数续读。每个节拍最多发出八次数据读取，支持跨节拍重新选段和偏移。原生 DPCD 仍拒绝短回复。[寄存器测试](../tests/stage2-desktop/intel-dp-audio-fixture.inc)对 1 到 15 字节的限制逐个核对完整内容，覆盖段尾、错误长度和中途拔线。两次 4K GOP 会话核对 HWPROBE 和 VMODE，QEMU HDA 录得 F8 先左后右的 750 Hz 测试音。
- `8025326` 对照原版 console_coff 恢复应用光标模式，KTCC 的 C 客户端可通过分段输出切换方向键、Home 和 End 的编码。测试通过内联、静态库、控制台编辑、crt 和 clayer 路径。运行库只跟踪当前进程经它发往终端的字节。两代自举编译器均为 875,768 字节且逐字节相同。客机自举的 XD Pascal 和 C-- 分别编译并运行了原版示例。
- `acd9f73` 让动态模块装载器的文件、内存输入及 KPCK 解压缓冲区优先使用高端物理页。5,121 MiB 客机同时装载八份 64 MiB 模块，逐个核对末页并逆序释放。隔离内核核对解除映射时返回的每个暂存页物理地址。256 MiB 客机验证内存耗尽后的回收和重新装载。共享库、导入回滚及坏压缩流回归通过。

[HDA 录音](../kernel/drivers/audio/hda-input-hot.inc)等待备用路径唤醒时重新确认原插孔。外接麦克风已重新插入则取消切换。新增[跨 ADC 模型](../tests/stage2-desktop/hda-input-cross-model.inc)在旧驱动上复现错误，新驱动通过重插取消和持续断开后的切换测试。诊断内核另通过 QEMU hda-duplex、hda-micro 和 hda-output 回归。尚需在不同主板上实测麦克风、DP 显示与声音、睡眠唤醒和物理端口。

两份 111 MiB 镜像均通过 SHA-256、EFI 和 2,079 个清单文件验证。标准盘通过动态计数器构建、重载和 libtcc 客户端测试。诊断盘在四核 8 GiB QEMU 中报告 4K GOP、USB 键鼠及 HDA 模拟引脚。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `87b7a84c73044b1f6b19c8da5cb9113a35c43349a7eb59e2e2e3d35490be8bfa` |
| `build/nec8/KolibriOS64.img` | `176e29e3bd1800032ec53fe9c7aa9adfef32e4b4df2cd5397141918ac5de18ce` |

## 1354. NEC8 真机试测镜像、KTCC 文件信息与高端内存索引

- `c3ed7a4` 修正 LLVM 18 输出的 REP MOVSDI 到 fasm2 的转换，核对双字复制指令的编码 F3 A5。该兼容处理不要求固定使用 LLVM 18。
- `964e167` 在 xHCI、UHCI、OHCI 上对同一轮键盘指示灯报告使用相同锁定状态。xHCI 测试覆盖两个报告 ID、传输中切换状态和三轮完整报告。USB 键鼠热插拔和两种旧控制器的报告测试通过。
- `0d804da` 在 C 版 Objcopy 增加入口点和节地址调整。地址、填充、IHex、SREC 四组共 177 条命令通过。
- `6f43fda` 增加 KTCC 的 stat 和目录查询。内联和静态库链接测试覆盖原版 TinyCC 的三个文件辅助函数、长文件名和 2038 年后的日期。st_ino 源自规范路径，重命名或硬链接时不能保证标识稳定。FAT 访问日期精确到天，st_ctime 使用创建时间。系统内重建的两代 C 编译器均为 879,912 字节，逐字节一致。XD Pascal 和 C-- 自举后分别运行原版示例。
- `6463089` 为共享区索引使用高端页，固定记录仍为 2,112 字节。513 个数据页和两个索引页在关闭后全部回收。

稀疏内存块目录继续使用 1 到 512 表示预留前缀，其余有效索引保存物理页号加 512，解码后使用完整的 64 位内核地址。6 MiB 预留、缺页、撤销、重新访问和释放测试通过。内存探针覆盖 192、1,088 和 5,121 MiB，后者分别启用和禁用 1 GiB 页。256 和 5,121 MiB 的四核原生桌面回归均通过。

两份镜像均通过 EFI 和 2,080 个清单文件验证，包含 952 个原生程序路径、502 份不同程序和 50 个原生库路径。标准镜像验证动态计数器重载和 libtcc 客户端。NEC8 诊断镜像在四核 8 GiB QEMU 启动，报告 4K GOP、USB 键鼠和 HDA 模拟引脚。实机 Ventoy 引导、DP 显示与音频、USB 端口仍待按[真机指南](NEC8.md)验证。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `f56d67dd78cefd0085899ec1c0a47e1ccb74c03f73021ae2c2dab8f89dfb5a16` |
| `build/nec8/KolibriOS64.img` | `c3cb51c9e68c680404384c2014008a9e43bffeee16c736d2875ce810654edc72` |

## 1355. NEC8 实机首次启动、4K 原生桌面和窗口拖动

用户提供的上一版诊断照片显示 i3-9100T 四核在线，系统管理 15,567 MiB，核显 8086:3E91，DP-B 输出 3840×2160、60 Hz、540 MHz ×4，链路已锁定。USB 控制器 8086:A36D 已识别键鼠，HDA 8086:A348 报告 10EC:0235。桌面实际绘制尺寸为 1024×768，报告时 DP 音频为 OFF。照片仅证明该机在拍摄时的状态。

- `f8b3112` 将大程序的页目录和按需主栈位图分配到高端内存。在 5,121 MiB 客机中，对比 512 页与 1,025 页程序，并触及主栈两端。旧内核的高端页增量为 515，新内核为 518，再启动小程序时均回到基线。
- `731ca6e` 处理 DP 音频探测中的 HF-EEODB 扩展计数。`7e9ef58` 让 HWPROBE 在启动时有界重查音频状态，在未就绪时附上热插拔、链路参数和编解码器地址信息。
- `c53f745` 为 C 版 Objcopy 和 Strip 接入 ELF64 及 GNU 两种 zlib 调试节解压。28 条命令、LLVM 对照与旧 Clang 回归通过。尚未支持重新压缩和 zstd。
- `c25602a` 为 KTCC 接入文件描述符、文件流、管道和套接字互操作。原版 TinyCC 的打开、定位读取和关闭代码验证通过。系统内两代自举编译器均为 892,120 字节，逐字节一致。XD Pascal 和 C-- 均编译并运行原版示例。基于路径的描述符仍无法跟踪重命名，目录属性检查和删除之间不保证同卷原子性，DOS 文件属性不保存 POSIX 创建权限。
- `b5267bb` 在 EFI 支持 CTA 首选列表对 Type VII 和 Type X 记录的引用。GOP 回归覆盖跨块引用、编号边界和损坏时序。`9b5d970` 在已核验的 Coffee Lake DP 主平面上默认启用原生桌面。对齐且无缩放的 BGRX 输出按两个像素一组比较，仅写变化的部分。

普通前台窗口拖动时保存下方像素，随移动恢复旧区域并在新位置重新采样。遇到其他层遮挡、背景客户区更新、异形窗口或无法分配缓冲区时使用完整重绘。松开后释放缓存。四核 QEMU 的模拟 Coffee Lake 配置验证了原生 4K 显示、F6 往返、USB 拖动与背景恢复，并录得 F8 先左后右的测试音。实际拖动延迟和显示器出声仍需实测。

两份镜像均通过 SHA-256、EFI 和 2,082 个清单文件验证。标准盘通过动态模块重载和 libtcc 客户端测试。NEC8 盘在 8 GiB、四核、4K GOP 客机启动并显示 USB 和 HDA 报告。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `06f4b14c6076e60f6a4b89ce306d3c5e338e1c85aed50d1f267f989ec8ffa02a` |
| `build/nec8/KolibriOS64.img` | `b8cf336682f1f5e7bd5ca96917bad8c7c16202bf6e53daf2578a72663dc5850f` |

## 1356. NEC8 原生桌面、硬件指针与 DP 音频复测盘

- `ad7be0e`、`274d7f9` 和 `9d8defd` 将软件鼠标、普通窗口拖动和 CPU 占用图的更新限制在变化区域。原生 BGRX 在对齐条件满足时用 SSE2 每组比较四个像素。QEMU 中 4K 拖动样例每次比较约 79 万至 111 万字节，整屏为 33,177,600 字节。逐像素结果相同。这些数字表示比较范围，实际延迟待测。
- Coffee Lake 新增默认硬件指针，先检查固件保留的资源，再由硬件读回确认。模拟测试覆盖映射失败、掉电恢复和软件回退。VMODE 显示指针状态。尚未使用 GPU 进行窗口合成。
- `fee1f53` 和 `3d65b3c` 支持 F10 内移任务栏并保持壁纸满屏，F9 仍可切换带黑边的安全区域。`ff6fd05` 在 NEC8 诊断盘为终端等应用提供中英文灰度字形，保留使用私有位图字库的控件。
- `792c177` 允许已核验且锁定的固件链路独立探测 DP 音频。`b4c36eb` 重新采样耳机插孔。QEMU HDA 录得 F8 左右声道测试音，实际显示器出声待验证。`24022f3` 让诊断盘自动获取有线租约。8 GiB 四核 QEMU 直接启动镜像，e1000e 无人工操作完成 DHCP 和 ARP。
- `88ad3af` 在 C 版 Objcopy 和 Strip 支持 zlib 调试节压缩和格式转换。`f62b33f` 为 KTCC 增加共享文件位置的 dup 和忽略大小写的 DEF 关键字。客机内两代自举编译器均为 895,672 字节，逐字节相同。XD Pascal 和 C-- 编译并运行原版示例。

两份镜像均通过 EFI 和 2,083 个清单文件检查，含 952 个程序路径、502 份程序和 50 个原生库路径。标准盘通过模块重载和 libtcc 客户端验证。NEC8 复测盘见[真机指南](NEC8.md)。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `57d11caa607acf7c0239f8f1f45457462d9b2caae013f76860495fd7a281b4e6` |
| `build/nec8/KolibriOS64.img` | `d78741c9cab471ff8e6b4dc8205fd37df5a10d2bd70118a4ec801e62f80a37c8` |

## 1357. Coffee Lake 帧缓冲写合并、最大化窗口和工具链

- `7df232c` 参考 32 位内核的 `core/mtrr.inc`，为核验过的 Intel 可预取帧缓冲配置 PAT 写合并。保留固件 MTRR 与通用 MMIO 属性。在四核 QEMU 中核对 8,100 页及其低地址映射、失败回退和邻接页。VMODE 显示设置结果。写合并旨在减少 CPU 写入显存的开销，窗口合成和缩放仍由 CPU 处理，实际吞吐待测。
- `89915bb` 在显示音频连接重试中处理延迟上报的 CAD 2。模拟用例覆盖状态不可用、厂商不符和后续成功，保留原有模拟播放者。QEMU HDA 验证左右声道，尚未确认真机 DP 声音。
- `aaa36f4` 在 C 版 Objcopy 增加 `--extract-symbol`。27 条专项命令覆盖 ELF64、静态可执行文件、COFF、BigObj 和归档。动态镜像和短导入仍不支持。
- `3690f1b` 在 KTCC 支持节边界符号、链接时注册表和 ELF64 标准回调数组。25 条专项命令和 47 条 COMDAT 等组合命令通过。回调需要程序显式迭代，尚未实现优先级子节排序。系统内两代自举编译器均为 899,624 字节，逐字节一致。
- 最大化窗口匹配原始尺寸时直接复制客户区。放大时只对不同的源行做水平重采样，保持纵向最近邻映射。十组像素与重采样计数检查通过。另验证异形窗口、透明叠加和 1800×960 大客户区。

两份镜像通过 EFI、SHA-256 和 2,083 个清单文件检查，含 952 个程序路径、502 份程序和 50 个原生库路径。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `2f6f2dcf5e5b4818571ae7bb78526e5d61f8ad535a05baa97ea198bf33bdb400` |
| `build/nec8/KolibriOS64.img` | `ead862ced2b80347f886138987aa64127f7d8e6fbe54bc446491afb71e1e71af` |

## 1358. 后台窗口局部刷新、DP 音频唤醒与原生工具链

- `2b94a3b` 在窗口内累积像素、矩形和图像写入的范围。后台更新时，合成器按实际层次扣除前方不透明窗口的遮挡区域，只复制仍可见的部分。拖动快照、异形和透明叠加等复杂情况保留完整重绘。逐像素检查覆盖跨层遮挡、重叠、卷起和整窗更新优先级。打包桌面通过拖动、边缘限制、恢复和文件管理器遮挡俄罗斯方块的测试。合成仍由 CPU 完成，尚未测得实机帧率。
- `abdaefa` 对已确认 DP 链路的 Cannon Point 控制器，在首次复位期间尝试唤醒缺席的显示音频设备。保留固件设置和后续热插拔检查。[启动条件与限制](NEC8.md)列出了寄存器模拟覆盖范围。实机等待链路及无声问题仍需验证。
- `2a134d6` 从 C 版 AR 共用代码生成原生 `ranlib`，支持 GNU、thin 和 BSD/Darwin 索引、时间戳更新和多归档操作。20 条命令以及与 LLVM 和 KTCC 的互操作检查通过。
- `8a42771` 标准 KTCC 程序自动执行 ELF64 的预初始化、初始化和结束回调数组。显式遍历、独立入口和模块的限制见 [KTCC](../user/ktcc/README.md)。40 条专项命令通过。两代系统内自举编译器均为 902,552 字节，逐字节一致。自举后的 XD Pascal 与 C-- 前端分别编译并运行原版示例。

fasm2 构建的两份镜像均通过 EFI、SHA-256 和 2,085 个清单文件检查，含 954 个程序路径、503 份程序和 50 个原生库路径。QEMU 中验证了动态模块重载、4K 诊断启动、USB 键鼠、8 GiB 内存配置下的有线自动 DHCP 和 ARP。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `d6528a3761c33a915b164d2f942a9c33518b9c91ddfb7f10c0dbf6fb9a8dcf85` |
| `build/nec8/KolibriOS64.img` | `09d5fc6c6537c08000080aaebf80b696b518f7322a13a09a2f41e51cbda6aae9` |

## 1359. 屏幕键盘与编辑器混合输入

在 Tinypad 依次用屏幕键盘输入 `AbC`、用 USB 键盘输入 `d`，此前编辑器重绘会覆盖屏幕键盘上部。局部合成现在先处理悬浮输入面板，再遍历常规窗口层，与完整绘制的顺序一致。面板最小化后不再遮挡其他窗口。

打包桌面新增 `check-packaged-desktop.py --keypanel` 入口。QEMU 已验证焦点保留、Shift、Caps、扩展方向键、混合输入、最小化、恢复及关闭后继续打字。两份镜像重新通过文件和 EFI 检查。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `9c179e270f725f4cc9ec640b7deb2c24c3f17709a8d83daa8f8fba3b33449213` |
| `build/nec8/KolibriOS64.img` | `302d972c7e7c40d4312df1ef3522829d125f061d157c1fee7db92dd669018b9b` |

## 1360. 显示帧调度、时钟标定、DP 音频与工具链

- `b342a6b` 为 GOP 增加按帧合成、活动期短唤醒、双 xHCI 有界事件处理和应用时间片之间的显示检查。确定性测试中，1,000 次连续请求产生 60 次放行，100 个系统节拍和 900 次短唤醒。覆盖计数回绕、迟到、停摆和空闲退出。
- `dbb10f5` 为 VMODE 增加 F11 [帧耗时快照](DISPLAY-PERFORMANCE.md)。在四核 QEMU 的模拟 Coffee Lake 4K 桌面上，连续注入 48 次 USB 位移，本次合并为 32 次拖动更新。往返端点、整个影子缓冲和比较字节计数吻合。此次局部比较最大 1,106,688 字节，整幅 4K BGRX 为 33,177,600 字节。合并数量随调度变化。实际 NEC8 的帧率、撕裂和端到端延迟尚未验证，Intel 图形引擎和垂直消隐同步翻页尚未实现。
- `294ca13` 处理计时器结束信号读取延迟。在三次 PIT 标定中给前两次加入 9 ms 延迟，旧标定误差约 16.69%，新标定约 0.28%。保留基于 RTC 的 5% 误差检查。IRQ 305 项检查通过。
- `102c046` 通过 VMODE 与 HWPROBE 报告 DP 音频等待原因。检查了显示供电、接收端、通道锁定、编解码器和音频时钟等分支，VMODE 21 组宿主测试通过。QEMU 模拟播放左右声道检查通过。NEC8 实机是否出声仍待验证。
- `2f89c17` 为 KTCC 和 libtcc 增加 ELF64 回调数组优先级排序。通过 56 条边界命令、47 条节组命令及系统内自举。两代自举结果逐字节相同，大小为 905,256 字节。KTCC 源码可用 section 属性注册，GCC 风格的 constructor 前端属性尚待补齐。
- `4c93355` 在原生 C 版 objcopy 和 strip 中支持嵌套响应文件，33 条命令和 LLVM 互操作测试通过。
- `ba5261c` 统一打包桌面与屏幕键盘测试的启动就绪检查。并行构建期间出现过一次启动超时，同一镜像复测和采用公共启动检查后的混合输入、最小化与恢复测试均通过。

两份镜像通过 2,085 个清单文件、EFI 结构和 SHA-256 核验。诊断盘通过四核 4K 启动、USB 键鼠、HDA 报告及 8 GiB 配置下自动 DHCP 和 ARP 测试。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `82fb4ab6482069622280bde81b5e32ac8e34ff33120e74233c4e3604057c306c` |
| `build/nec8/KolibriOS64.img` | `aa50d79c0cea56e069086e6dde70bc938a14938e177200253ef3e561faacc50e` |

## 1361. 4K 多核提交、窗口拖动、DP 唤醒与工具链

- `b781b5d` 让普通不透明窗口拖动时复用交叠区域下方的背景。带坐标标记的画布覆盖水平、垂直、反向、跨界、完全错开、原地不动和尺寸变化。570×366 的窗口移动 4×2 像素时，背景恢复及保存合计 20,768 字节，先前为 1,668,960 字节。移动 96×64 时为 523,776 字节。详见[显示性能和验收指标](DISPLAY-PERFORMANCE.md)。
- `6744cad`、`be3b2e7` 和 `ab0e579` 把原生 WC 提交分给空闲应用处理器，限制行范围并在 VMODE 显示辅助核心数。四核模拟 Coffee Lake 的 4K 测试中，48 次 USB 连续位移产生 30 次拖动更新，两个端点吻合。检查区间内 57 次局部提交中 54 次有辅助核心完成工作，逐帧比较量为 2,880 至 1,106,688 字节，预估、实际处理和独立计数相符，全画布与影子缓冲一致。调度次数随运行变化。未认领任务撤销和四核用户应用调度通过。真机帧间隔、输入延迟和撕裂仍待验证，Intel 图形引擎及同步翻页仍待实现。
- `736872b` 在运行中发现 CAD 2 缺失或已确认的 Intel 显示编解码器睡眠后，通过 TSC 分阶段唤醒 iDisp。保留模拟播放及原重试期限。模拟显示掉电、F7 中断、粘滞状态、F8 左右声道 750 Hz PCM 测试通过，真机 DP 声音待确认。
- `ab34c6a` 补齐 KTCC 和 libtcc 的 C 构造及析构属性和优先级，36 条属性命令及 56 条边界命令通过。两轮客机自举产生逐字节相同的 907,912 字节编译器。自举产物还可编译运行 XD Pascal 和 C--。
- `6dab2b8` 在 C 版 objcopy 和 strip 中支持目标格式选择和 COFF 长节名控制。28 条新命令和 117 条现有命令通过，包括 LLVM 互操作、归档和重定位。

打包后的普通桌面与屏幕键盘通过 USB 输入、拖动、叠放、最小化和还原测试。两个镜像均通过 2,085 个清单文件、原生导入、EFI 结构和 SHA-256 校验。NEC8 诊断镜像通过四核 QEMU、4K GOP、USB 键鼠、HDA 报告和 8 GiB 内存下 e1000e 无输入自动 DHCP 及 ARP 测试。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `37673e3bc1e22e3a8f1ce411b90f199060e75fd4f1cb52ca47843f44e3bed401` |
| `build/nec8/KolibriOS64.img` | `56fa16f27e5bc4137b47d3f2a6cdfc49e3539b585e8173da6bf714942c3e7268` |

## 1362. 主平面翻页、存储写入与编译工具链

- `4ee2937` 与 `4cc1c0e` 增加 Coffee Lake 外置 DP 的实验性主平面翻页，在 VMODE 用 F12 开关。启动时仍用原有路径。F11 新增从 CPU 提交到读出目标扫描地址的耗时。启用条件、内存占用、超时恢复及测试方法见[显示性能](DISPLAY-PERFORMANCE.md)。目前仍由 CPU 合成，GT 命令提交和真机时序验证待完成。
- 四核 QEMU 中以实际 4K 桌面、内核页表和模拟的显示寄存器验证了 8,100 个后缓冲映射、表项冲突、中途失败回滚和保留页面再次校验。两块缓冲交替显示，13 次模拟切换确认，其中 11 次局部更新。强制停滞后桌面恢复。普通输出路径的 48 次 USB 位移合并成 36 次拖动更新，62 次局部提交均与整屏影子缓冲匹配。次数受调度影响。帧缓冲模块 512 项检查通过。
- `74536b1` 处理工作过的 DP 音频链路在显示器休眠后短暂只返回基础 EDID 的情况。保持只读限速重查，直到确认扩展中的音频能力才能恢复输出。仿真覆盖模拟镜像、DP 单独播放、主动关闭和完整无音频的显示器。实机失声原因仍需新版本诊断信息确认。
- `66f6595` 仅放宽 UHCI 写入及同步缓存后等待命令状态的时限。限速到 350 B/s 的测试盘在 4.37 秒后完成写入。超时测试观察到命令取消且没有重复写入。补齐每条写命令的独立结果核对。已在本地复现旧 CI 的失败现象，远端的具体延迟来源仍未确认。
- `5eb6a53` 修正 KTCC 编译 C 别名时误用 ELF32 符号表的问题。35 条别名、36 条回调属性和 11 条 tcctest 命令通过，包括弱定义覆盖、前向链、归档、模块和 libtcc。目标仍需在相同翻译单元内定义。
- `8140e3c` 补齐 objcopy 与 strip 的 COFF、BigObj 节标志操作。35 条目标格式、20 条前缀和 23 条 COFF 命令通过，覆盖 104,865 节 BigObj 和 LLVM 互操作。

两份 Ventoy 镜像均通过 EFI 布局、2,085 个清单文件、库依赖与 SHA-256 核验。标准版通过桌面、屏幕键盘、前后台切换、拖动、最大化、缩放与强制刷新回归。诊断版通过 4K GOP、四核、USB 键鼠、HDA 报告和 8 GiB 配置下 e1000e 自动 DHCP 及 ARP 测试。翻页需在 VMODE 中单独启用。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `89a634abee9f286a658a4d704f41048fae9280bbae8d1d4a74bdcfe733e8f429` |
| `build/nec8/KolibriOS64.img` | `d54cdd391684a1c6c4b11be03b7be51143c43dab631c3da15e88e68799098f3d` |

## 1363. 4K 窗口合成、缩放并行与编译工具链

本次把拖动、后台刷新、输出和音频唤醒放进同一套[显示性能验收场景](DISPLAY-PERFORMANCE.md)。60 Hz 持续拖动的阶段目标是帧间隔 P95 不超过 18.67 ms，从接受位移到完成提交的 P95 不超过 33.33 ms。QEMU 验证画面及工作量。实机时序、输入到显示的延迟、DP 音频和 Intel GT 加速仍需后续工作。

- `d0fa03d` 在每个逻辑行保留四个独立区间。第五段到来时只合并间隙最短的两段。4K 两端 16×600 的测试从同行包围范围的 9,216,000 字节下降到 76,800 字节。双缓冲验证上一帧的内容会补齐，前两帧的历史会被淘汰。
- `8b70dca` 让下层窗口刷新直接更新被遮住的拖动背景。三层窗口测试逐像素检查环形缓存跨界、露出背景和更高层插入时的回退。
- `d1754b0` 将按行并行提交扩展到缩放和颜色转换。对照整帧渲染验证 1024×768 放大至 1501×1003 BGRX 和缩小至 607×357 RGBX，检查局部和全量比较、影子缓冲及行填充。`5ec8c8b` 将超过 12,288 列的物理输出固定为 Fit，保持快捷键、能力位与系统调用一致。
- `6ee6687` 在 VMODE 的 F11 面板显示超过 1.5 个刷新周期的拖动间隔次数、最大间隔与处理量 P95。显示确认仍由实验性 F12 翻页提供。初次启动默认沿用 GOP。
- `4264631` 将 DP 音频组、引脚和转换器的 D0 等待拆到后续节拍。仿真覆盖延迟应答、超时、拔线、切换与回滚。格式设置仍保留短暂稳定等待。
- `6d3c5ad` 和 `80f8dc9` 为 KTCC 和 libtcc 补齐 18 个整数位操作内建函数。641 组输入各对照 Clang 的 24 个结果，覆盖常量折叠、自举、无标准库和部分链接。独立 EFI 探针验证关闭 POPCNT 时生成的代码，内核自身的 PMM 仍使用 POPCNT。
- `fd90292` 在原 C 版 objcopy 中补齐 PE32、PE32+ 的子系统、堆栈和校验和处理。56 条命令覆盖 LLVM 对照、已签名映像保护、错误路径及编辑后的 BOOTX64.EFI 再次引导。

四核 QEMU 上 48 次 USB 位移合并为 42 次拖动更新，两个终点正确。69 次局部提交逐帧核对整屏影子，66 次有辅助核心参与。模拟翻页确认 13 次，其中局部更新 11 次，另验证停滞恢复。次数随调度变化。帧缓冲模块 512 项检查通过。`4f3ded7` 将音频测试的启动判定从截屏改为直接等待串口标志，保留失败现场并处理退出超时。旧版远端 AC97 测试的具体超时原因仍待确认。

标准版和 NEC8 版 Ventoy 镜像通过 SHA-256、EFI 布局、2,085 个清单文件和库依赖检查。标准版验证窗口拖动、前后台切换、最小化、恢复和屏幕键盘。NEC8 版验证 4K GOP、USB 键鼠、HDA 报告和 8 GiB 下 e1000e 自动 DHCP 及 ARP。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `4e549e38942a8c22b11039a7856c5d72748a614c977adfec0e749bac8b636ce1` |
| `build/nec8/KolibriOS64.img` | `018fad7911931da1dabe8c0f2084febefe1781adc389757e5ea2509e066d71e6` |

## 1364. Gen9 复制引擎、DP 音频与工具链

- `500de07` 接入 Coffee Lake 的 Gen9 BCS 异步矩形复制。驱动只向自有后缓冲提交命令，确认完成后才请求翻页。提交中的画布暂缓合成，输入和客户端更新继续收集。复制超时隔离后缓冲，避免迟到的 DMA 与后续显示冲突。
- `cf95a11` 在 VMODE 中将同步翻页 F12 和 GPU 复制 B 分开控制，默认保留 GOP。F11 区分 CPU 复制、GPU 入队和显示确认。对照流程和验收指标见 [4K 桌面的响应时间与帧调度](DISPLAY-PERFORMANCE.md)。
- `d51a21c` 改用连续读写处理 DP 音频信息帧。14 字节快照、写入和回读校验合计由 126 条 HDA 命令减少到 48 条，同时处理声道数切换后映射复位和失败恢复。
- `ab49dfc` 为 KTCC 和 libtcc 实现 21 个整数溢出检查内建函数。132 种类型组合各用 729 组输入对照 Clang，覆盖指针别名、窄结果、自举、部分链接和错误调用。尚未支持后缀为 `_overflow_p` 的形式。
- `971f075` 为 C 版 ar 和 ranlib 增加 Windows COFF 双链接索引。64 条命令覆盖长名称、重复符号、MRI、日期和错误处理。LLVM 工具可读取结果，lld-link 能使用在客户机内重建索引的导入库。
- `043ecc3` 在 XDRUSH 暂停期间单独采集加速声，保留行驶和速度条检查，避免碰撞音覆盖 80 Hz 断言。常规与原生两条路径各 11 个 XD Pascal 示例通过。

四核 QEMU 在 4K 下逐项核对 8,100 个源页面、8,100 个目标页面和五个全局映射。软件模型解码驱动生成的命令，验证 2 次整帧与 5 次局部复制、表项冲突、提前到达的完成序号、单像素错误及超时隔离。本轮观察到 27 次翻页确认，其中 11 次局部更新。48 次 USB 位移的两个拖动终点正确，50 次局部提交通过整屏影子对照。计数会随调度变化。真实 GPU 的命令执行、4K 拖动延迟、功耗和 DP 出声仍待 NEC8 验证。

fasm2 编译的两版镜像均通过 EFI 布局、清单、库依赖与校验和检查。帧缓冲 512 项检查通过。标准版验证桌面窗口和屏幕键盘，NEC8 版验证四核、4K GOP、USB 键鼠、HDA 探测和 8 GiB 下 e1000e 无人操作自动 DHCP 与 ARP。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `d1d0b8fff5495e51c6d32cb69ccbba3529103f8e66f1a904fa5f76e1bd94a9d2` |
| `build/nec8/KolibriOS64.img` | `35d41cdcd45f27a1896fd00f82fdc16f8775d5f56c939afc3e91af07677ad481` |

## 1365. 4K 光标、拖动末帧与翻页延迟

- `6204052` 合并短唤醒期间的中间软件光标重绘，保留拖动坐标和按钮顺序。松开前尚未显示的最后一段位移可以复用背景缓存。确定性测试覆盖 64 次无提交机会的快速折返。4K 桌面测试让最后一次位移与松开合并到达，确认增量路径实际执行，并核对窗口终点及恢复的背景。
- `3531850` 让 Coffee Lake 硬件光标在 BCS 复制期间独立移动。F12 可在固件光标空间不足时另行绑定四个内存页。测试核对四页物理地址和精灵、表项占用与回滚、旧映射被替换、光标平面所有权、限制宽度、管线掉电和右下角热点。默认 GOP 仍不申请额外的图形页表项。
- `4747754` 为 C 版 VMODE 增加 F11 下的 Tab 翻页对照。使用同一帧的采样、提交和确认时间计算拖动延迟，区分 CPU 与 GPU，并记录连续拖动帧的实际确认间隔。两页共用一份快照，空格重新采样。详见 [显示性能与真机验证方法](DISPLAY-PERFORMANCE.md)。
- `0657337` 为 KTCC 和 libtcc 实现 GNU 加、减、乘的 `_overflow_p` 形式，覆盖静态初始化、位域精度和第三参数副作用。原生与自举编译器分别核对 161,472 组结果，继续通过原有溢出存储、位操作和 tcctest 回归。
- `3653c28` 为 C 版 ar 与 ranlib 增加小端 i386 ELF32 可重定位对象的索引支持，验证普通库、薄库、BSD64、扩展节号、LLVM 符号表对照和混合库中 ELF64 成员的选择性链接。运行 32 位应用及链接为 32 位程序仍不在该工具的能力范围内。
- `fa46b40` 修复旧版 CI 中 MeView 只识别一个运行窗口位置的问题。保留完整提示文字、前景色、背景色和 BMP 断言。

四核 QEMU 上本轮 48 次 USB 位移产生 29 次拖动背景更新。60 次局部提交通过整屏影子比对，其中 55 次有辅助核心参与。模型执行了 2 次整帧和 6 次局部 GPU 复制，模拟显示管线确认 29 次翻页。以上次数随调度变化。分组延迟由主机合成已知时序核对，客机验证页面切换和显示内容。模拟器无法验证 NEC8 上的硬件加速收益、实际拖动延迟或 DP 出声。

fasm2 编译的标准版及 NEC8 版均通过 Ventoy 布局、清单、库依赖与 SHA-256 校验。标准版验证多窗口、屏幕键盘和拖动，NEC8 版验证 4K GOP、四核、USB、HDA 探测及 8 GiB 下 e1000e 自动 DHCP 和 ARP。另通过帧缓冲 512 项检查、自定义光标和图标拖动回归。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `683638f2c5d2174938870ab5fee77bab303ea6ec25ea2c45ea658bc1b8404fc9` |
| `build/nec8/KolibriOS64.img` | `d08e96ae41ab4051dbeccf08a18c1e82169085aa221f27287b51692352c99736` |

## 1366. 两块私有显示缓冲与原生工具链

- `b0c58fa` 为 Coffee Lake 增加第二个私有扫描表面。以前每隔一帧需要 CPU 写回固件缓冲。现在两个方向都可提交给 BCS，按实际目标选择独立的 GPU 页表。仅将当前未扫描的私有表面映射为可写目标。每次启用分别验证两块缓冲的整帧内容。内存或空闲表项不足时保留单目标路径。默认仍由 GOP 输出，详见[启用方式、耗时指标与验收条件](DISPLAY-PERFORMANCE.md)。
- `06e1ebd` 使 C 版 objcopy 与 strip 支持小端 i386 ELF32 可重定位文件。覆盖 REL 和 RELA、压缩调试段、二进制封装、符号和节重排、混合静态库索引、拒绝越界与保护已有输出。对照 LLVM 工具并由 KTCC 链接混合库中的原生对象。尚不处理 ELF32 可执行文件或跨位宽转换。
- `0dd7d63` 在 KTCC、libtcc 和自举源码中加入 `_Generic`、`_Static_assert` 和 `_Alignof`。继续使用原 C99 模式和版本宏。专项检查含 14 种错误输入，原版 TinyCC 的 95 项命令和 tcctest 的 622 行输出对照通过。尚未实现完整 C11。

四核 QEMU 的 4K 测试对每个目标核对 8,100 个页面，检查另一目的地址未映射，并解码内核提交的矩形命令。本轮模型执行 7 次整帧复制、7 次 A 局部复制、6 次 B 局部复制，记录 34 次模拟翻页确认。复现了第二次试运行丢失一个像素、引擎超时及旧表面持续扫描，确认 CPU 可以修复仍在显示的内容，同时避开可能被迟到写入的目标。测试次数随调度而变。模拟执行只能验证程序逻辑，NEC8 的实际复制耗时、输入到显示延迟与 DP 声音仍待真机验证。

标准版及 NEC8 版通过 Ventoy 布局、2,085 个清单文件、库依赖及镜像校验。回归包括帧缓冲 512 项、64 次指针方向变化、最大化与遮挡、多窗口、软件键盘、光标加载、图标拖动、VMODE 切换、四核启动、USB 存储及 8 GiB 的 e1000e 自动 DHCP 与 ARP。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `61d9faf85c30b377b6e52b00d0ce290ec5eb0ceed9c3dbb900ea17cbf8ef365c` |
| `build/nec8/KolibriOS64.img` | `e3185cd4dc532911841b963b8b784b89567c6a756c97b5474b5c93e725f76e9d` |

## 1367. 窗口分块合成、多核缓存写回与 GNU 原子操作

- `c497804` 让不透明客户区按 16×8 像素进行内容比较。移动窗口只为露出边缘、新标题和实际变化块增加损伤，保留被遮挡应用写入环形背景的更新。测试验证不同源与目标行距、右侧裁剪、底部短行、保留字节变化、重复绘制和整片变化。详见[显示性能与复现条件](DISPLAY-PERFORMANCE.md)。
- `80cfc27` 将 GPU 读取源画布前的缓存写回分配给主核及至多三个空闲辅助核。辅助核先检查指令支持，完成各自行范围后执行屏障。主核核对总字节数，独自提交命令。模拟器从实际写回地址生成标记，再用解码后的复制矩形验证缓存行恰好覆盖一次。覆盖单核运行、四核分派、两块缓冲连续拖动、超时隔离和固件恢复。
- `4531736` 扩展 C 版 ar 和 ranlib 的 i386 COFF、BigObj 及短导入对象索引，支持 `--target=pe-i386`。原版 Clink 的 `a.obj`、`b.obj`、`rel.obj` 保持字节一致，LLVM 符号表和 lld-link 两个 32 位客户程序链接通过。另用 Clang 生成替代输入，覆盖 CI 缺少原版目录时的分支。这里验证的是建库和链接互操作。
- `15a3a6e` 为 KTCC、libtcc 和自举源码加入 37 个 GNU 标量原子内建函数。验证双线程各 10,000 次操作，含原版 menuetlibc、libdrm 和 FFmpeg 调用、13 项错误保护、Clang 对照和原版 TinyCC 的 95 项命令。支持自然对齐的 1、2、4、8 字节整数与指针，暂不支持聚合类型、16 字节原子对象或 `_Atomic` 限定符。

本轮四核 QEMU 中，VMODE 拖动 4×2 像素时，GOP 后续比较范围从每帧 847,872 至 859,520 字节降至 475,840 至 508,416 字节。57 次局部提交均与完整画布一致。BCS 模型执行 9 次整帧和两个目标各 5 次局部复制。重复测试时另启用 CLFLUSHOPT。计数随调度变化，比较范围未包含合成器本身的读取量。NEC8 真机的总内存流量、帧时间和输入延迟尚未测量。

标准版及 NEC8 版通过 Ventoy 镜像校验、2,085 个清单文件和库依赖检查。打包后验证多窗口焦点、最小化与恢复、屏幕键盘、4K GOP 和 USB 输入、HDA 探测以及 8 GiB 下的 e1000e 自动 DHCP 与 ARP。另通过帧缓冲 512 项、四核启动、USB 慢写、VMODE、光标与图标拖动回归。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `9a39731d5846b1372523a91a81643355c66444d460892af889b99bf3cadeedd6` |
| `build/nec8/KolibriOS64.img` | `a7e9211d519d34ed7a75bb8cd81993bf692b0980a63e28783df8638dda2e2154` |

## 1368. 多核窗口合成、动态栈分配和 i386 工具链

- `57f3ff3` 让大块不透明客户区在合成阶段也能分派给空闲核心。主核确定窗口顺序和可见区域，同一窗口的比较、像素复制和损伤插入按 16 行分工。主核会合后汇总新增覆盖量，保留先前的损伤，裁掉空行。即使 GOP 没有写合并也能并行。VMODE 的 F11 页面分别显示 Compose 和 Output 辅助核心峰值。接口的记录大小保持不变，旧内核没有提供的数值显示为双横线。详见[合成方式与测量口径](DISPLAY-PERFORMANCE.md)。
- `09d865b` 为 KTCC 和 libtcc 添加 GNU 动态栈分配内建函数，包括按位指定对齐和带最大值参数的形式。镜像安装 `alloca.h`，并提供 `strdupa` 及 `strndupa`。测试使用原版 boundtest 和 newlib 宏，核对嵌套 VLA、单次求值、无标准库链接、宿主与自举生成物、13 种无效输入。调用方仍须控制栈用量。最大值参数只做编译期检查，分配的空间保留到函数返回。
- `7dfbc34` 让 C 版 objcopy 和 strip 处理 i386 COFF 普通对象、BigObj 及库成员。使用 `pe-i386` 选择对象格式，重排符号时同步更新重定位和 `.llvm_addrsig`。原版 Clink 三个对象和 Clang 生成的替代对象分别跑通 44 条命令，包括去除调试段、符号重命名、库重建及 lld-link 验证。短导入记录原样保留，不提供跨架构转换。
- `6fff523` 让 CI 从固定版本原版目录获取 Clink 三个对象及 menuetlibc、newlib、FFmpeg 和 libdrm 的测试输入。用同一提交导出精简检出清单后，本地通过 30 条 ar/ranlib 和 30 条 KTCC 原子操作测试。

四核 QEMU 使用不同源和目标行距合成 1001×733 客户区，核对每个像素、边界填充、重复绘制、已有损伤、单行六个不连续区域和串并行损伤表。4K 桌面上，48 次连续 USB 位移产生 26 次拖动背景更新，同一时段有 25 次提交记录到辅助核心参与合成，57 次局部提交通过完整画布与影子缓冲对照。次数随调度变化。该结果验证了并行执行和画面一致性，NEC8 的帧时间、缓存带宽和实际跟手程度仍需真机测量。

两版 fasm2 镜像均通过 Ventoy 布局、2,086 个清单文件及库依赖校验。打包后验证窗口拖放、多窗口切换和后台动画、屏幕键盘、四核、4K GOP、USB 键鼠、HDA 探测及 8 GiB 下 e1000e 自动 DHCP 和 ARP。另通过 512 项帧缓冲检查、慢写期间的 USB 设备隔离和 VMODE 计时兼容测试。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `fb82bd40de35e5033638d2c2ba94666c0d1d0a7488fddf77b51471997d0b2b67` |
| `build/nec8/KolibriOS64.img` | `4639ca76167267198a14977ac9af340ec45bf96e8127c715c1fe8f2d9ca9f59a` |

## 1369. 窗口层局部重建、i386 局部链接与 C99 浮点运算

- `d617202` 在 GOP 上保留桌面底图和上一帧窗口矩形，分离背景失效与窗口层重建。普通窗口遮挡、最小化、恢复、卷起、移动及退场的七次重建与全量参考逐像素一致。4K 额外缓存约 31.6 MiB，保留 128 MiB 空闲页预算。复杂窗口等回退条件见 [显示性能说明](DISPLAY-PERFORMANCE.md)。
- `853a5ce` 保留 Clink 的 C 实现，支持 i386 COFF 和 BigObj 局部链接、重定位及合并后的地址签名索引。原版 `a.obj`、`b.obj`、`rel.obj` 的 33 条客机命令通过，LLVM 读取结果和 LLD 最终链接的 PE32 代码与直接链接对照通过。仍需同架构可重定位对象，Clink 本身不直接生成可执行文件。
- `0911cb6` 为 KTCC、libtcc 和自举源码补齐三种浮点精度的分类与比较，修复负零及混合 x87 表达式中间值保存。同步再生成 libc 与 libm。27 项测试覆盖原版 newlib 宏、Clang 18 参考对象、宿主与自举对象一致性以及 11 项错误输入。分类码须为整数常量，NaN 构造只支持空载荷，信号 NaN 异常和完整浮点环境接口尚未覆盖。

四核 QEMU 的模拟 Coffee Lake 场景中，570×366 的 VMODE 首次抓取在叠加指针前标记 1,273,344 字节，占 3840×2160 BGRX 画布的 3.84%。48 次 USB 位移触发 26 次滚动背景更新，24 次提交有辅助核心参与合成，62 次局部提交通过完整影子缓冲对照。调度次数随负载变化。此数据只验证路径和像素一致性，NEC8 的 DP 时序、真实帧时间、GPU 复制吞吐和声音输出仍需实机验证。

两版 fasm2 镜像通过 Ventoy 布局、2,086 个清单文件和库依赖检查。另通过 512 项帧缓冲检查、VMODE、图标拖动、MeView、多窗口焦点、后台动画、屏幕键盘、USB 键鼠及慢写隔离。打包的 NEC8 镜像在 QEMU 下验证四核、4K GOP、HDA 探测及 8 GiB 内存下 e1000e 自动 DHCP 和 ARP。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `d92eea09a5ff74aa182aaab2a2d9c89142b29ec8bbd06f8903132414373444d4` |
| `build/nec8/KolibriOS64.img` | `8cfee8990428a219a8f7890ef60e6f709a951d41c7488948982346a89338aa02` |

## 1370. 最大化窗口增量缩放和 32 位开发工具兼容性

- `a987f16` 将最大化客户区更新精确投影到桌面，按可见范围裁剪，再由主核和最多三个空闲核心采样、比较和写入。任务栏上方的黑边参与遮挡运算。抓取期间被挡住的后台更新进入环形缓存，移开前台窗口时立即可见。复用各核心已有行缓冲，另用 16 KiB 缓存水平索引。初次绘制、强制重绘、异形和复杂混合仍走常规路径。详见 [显示性能说明](DISPLAY-PERFORMANCE.md)。
- `64dccbb` 给 C 版 Obj2Def 加入 i386 BigObj、ELF32 REL 和 RELA，以及扩展节索引的导出表提取。39 条客机命令验证原版 Clink 的 `a.obj`、第 65,536 节中的导出表和 31 种无效转换保护。两个 KTCC 客户程序通过生成的定义调用现有原生模块。此功能只读取旧对象的导出信息，32 位机器码仍需移植。
- `e360a27` 给 KTCC 加入 GNU 整数和浮点标量 mode 属性及 LP64 字段布局处理，修复部分 packed 联合体的对齐。25 项测试覆盖 Clang 18 双向调用、原版 `time.h` 的 64 位时间类型、`unwind-pe.h` 的解码、libtcc、自举和 10 项错误输入。向量、TI、枚举模式及一般结构体定义尾部的 packed 布局仍有缺口。

九种源矩形用正向采样结果逐像素核对，包括放大、缩小、缩小后不可见的单像素和重复绘制。窗口层验证覆盖最大化与恢复、黑边、前后台切换及隐藏区域在拖动后的恢复。四核 QEMU 以原生 4K 画布把 257×153 图像放大到 3540×2108，多核比较结果与完整绘制一致。改变中间一个源像素得到 13×13 目标像素，行对齐后为 832 字节。该次测试还核对 63 次局部提交的完整影子缓冲。逻辑损伤字节数无法推算实际帧率或 NEC8 输入延迟。

标准版和 NEC8 版均用 fasm2 构建并验证 Ventoy 分区、校验和、2,086 份清单文件和 50 条原生库路径。打包测试覆盖多窗口、后台动画、键盘面板、USB 键鼠、4K GOP、HDA 探测和 8 GiB 下 e1000e 自动 DHCP、ARP。帧缓冲的 512 项检查通过。仍需在真实硬件上确认 DP 出声、GPU 复制、帧时分布和撕裂情况。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `48a3b6ca5b502d949aa4c15fee0bca6e82b97da4ba1b243b7f76d8445fb425b2` |
| `build/nec8/KolibriOS64.img` | `2cab9442045d1ff79f1366b6814c3b0da4a5a1736c35a07ccb32638e79b0ebeb` |

## 1371. 窗口可见区域复用、紧凑结构和链接镜像提取

- `734114a` 让普通点击保留前台窗口的层次，标题栏按下时独立建立拖动缓存。窗口层重建根据上一帧的线程号、模式、层级和边界复用可见像素，扣除新遮挡和本轮已处理的区域。应用局部写入、旧遮挡露出的区域和标题覆盖分别进入合成，缩放黑边也能单独修复。参见[显示性能说明](DISPLAY-PERFORMANCE.md)。
- `ca5b273` 给 KTCC 和 libtcc 加入结构定义末尾的 GNU packed 属性和 AMD64 非对齐成员传参处理。17 项验证覆盖原版 buf2d、scrollbar、option_box、pathview、msgbox 的布局、Clang 18 双向调用、变参和自举。位域仍沿用 TinyCC 的存储单元规则，尚未验证全部 GCC 位域布局。
- `91d4dc1` 让 C 版 objcopy 按 ELF32 的 PT_LOAD 映射提取已链接的 i386 镜像。40 条命令核对原版 Kobra 启动头和链接脚本、装载地址、调试信息、符号和失败保护。另用完整 Kobra 与五份框架 C 源文件验证，临时链接脚本为 LLD 分开只读段并绑定 end。提取的 4,416 字节 KEX 与 LLVM 输出相同。此处验证了构建链，尚未让 Kobra 本身在 64 位系统运行。
- `bd90526` 和 `47a1272` 修正旧版 CI 的两处测试。共享区域按每 512 个物理页地址占一个索引页核算，仍严格检查释放后的可用页。WebView 附件测试等待下载管理器获取焦点并结束下载，再用 Esc 关闭，核对浏览器重新激活、文件内容和请求次数。

四核 QEMU 在 3840×2160 画布上对同一缩放客户区运行局部重建和完整重建。局部检查 31,369 个像素，完整检查 8,081,520 个，结果一致。1024×768 逐像素检查覆盖连续移动、切换层级、同槽位换线程和拖动后方的应用更新。该样本衡量合成工作量，无法推导 NEC8 帧率。硬件翻页、BCS、DP 声音、撕裂和帧时分布仍需真机验证。

两种镜像均由 fasm2 构建。512 项帧缓冲检查、Ventoy 分区、2,086 份清单文件和 50 条原生库路径通过验证。打包测试覆盖 4K GOP、USB 键鼠、HDA 探测、窗口焦点、后台动画、屏幕键盘和 8 GiB 下的 e1000e 自动 DHCP 及 ARP。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `ce8cb8401cf2ebe9386d572667b770fafe1f18df029041bedea714a95bb30914` |
| `build/nec8/KolibriOS64.img` | `89a7be86a4984aa2ef3b26ae0ec1e74f20905489ad44b65c164058ce83f6b369` |

## 1372. 同一窗口内的稀疏绘制、EPEP 和 KTCC 内存函数

- `fb7fd8f` 给每个窗口保留最多八个更新矩形，文字和数字按裁剪范围提交，斜线连续步进并按段记录。超过容量时比较各对矩形合并的额外面积。缩放、换层和拖动共用遮挡表，交集只检查一次。拖动移开后核对两处后台更新及其间的未修改像素。见[显示性能说明](DISPLAY-PERFORMANCE.md)。
- `dbcad0a` 移植原版 Clink 附带的 C 版 EPEP 查看器，安装到 `/PROGRAMS/EPEP.BIN` 和 `/SYS/DEVELOP/EPEP`。按 CI 固定的原版输入运行 42 条命令，三份 Clink 对象的报告与原程序逐字节一致。另核对 i386、AMD64、BigObj、PE32 和 PE32+ 的头、符号、导入导出与重定位。每次读取一个文件，输入和报告各限 64 MiB，归档需先提取成员。
- `9a075d2` 让 KTCC 支持 GNU 内建的 memcpy、memmove、memset、memcmp、memchr、strlen、strcmp。24 项专项验证涵盖原版 FreeType 滚动、Mesa YYCOPY 和 Pixlib 清空操作，以及 Clang 18 对照、libtcc 和编译器自举。常量折叠限窄字符串字面量，动态调用及写操作仍依赖 C 库。
- `c31d376` 修正 Circle 在旧版 CI 偶尔取到固件画面的问题。启动前先比对桌面底图的 1,024 个采样点，保留原有轮廓哈希、透明区域、按键和关闭恢复检查。

四核 QEMU 的 4K 测试把 257×153 源图放大到 3540×2108。修改对角两个像素时，局部处理检查 365 个目标像素，完整对照检查 7,462,320 个。交叉线、部分重叠、区域表溢出、窗口层重建及全幅参考图核对通过。计数针对指定场景的合成工作量，NEC8 输入延迟、撕裂、GPU 复制和 DP 实际出声仍需真机验证。

两个 fasm2 镜像均通过 Ventoy 布局、2,088 份清单文件和 50 条原生库路径检查。打包测试验证了 EPEP 的两个启动入口、KTCC 动态模块编译、重新加载和 libtcc 嵌入调用。NEC8 镜像在四核、8 GiB 下验证 4K GOP 和 e1000e 自动 DHCP 及 ARP。桌面回归覆盖 USB 输入、文件浏览、窗口层次、后台动画和屏幕键盘。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `58392728a3e2d3d5efcb99ec5c01b628b4d63c8cd2e1446e12f8bee24c31463e` |
| `build/nec8/KolibriOS64.img` | `db840bf9e2e3cfc014fc47bd7137de43c685bb0a66df513fe473f32d15661762` |

## 1373. 4K 桌面浮层、AVRA 与编译器回归

- `80c040b` 和 `422f243` 将多级开始菜单、停靠栏、提示、通知、桌面和任务按钮弹窗接入同一套[局部合成流程](DISPLAY-PERFORMANCE.md#菜单通知与任务栏)。客户区变化与浮层分离时保留画布中的浮层。两者相交时先还原下方像素，再处理更新。缓存独立按页增长，最多 4 MiB。时钟、语言、Caps Lock 及按钮翻页仅更新任务栏。
- `33f38d1` 为 KTCC、libtcc 和系统内自举版本增加 GNU CPU 初始化、功能及厂商查询。通过 25 项客机验证，包括原版 FreeType 绘图分派、受限 CPUID 查询范围和同一程序在 AMD、Intel 两种虚拟 CPU 上执行。当前调度器只保存 x87、MMX 和 XMM 状态，编译器查询仍将 AVX 系列标为不可用。
- `853ca99` 修复只读系统单元和文本文件无法用 XD Pascal Reset 打开的问题。读写打开失败时尝试只读。两种编译路径都验证了只读文件上的 BlockWrite 和 Rewrite 返回错误，原文件保持不变。原版六个 Pascal 编译器模块构建后成功生成 32 位 MENUET01 示例。`cc6868c` 让编译器和音量回归在启动时等待串口标志，异常时保留串口与 QEMU 日志。
- `6f2679d` 和 `3c94bdc` 保留[原版 AVRA 1.3.0 的 C 实现](../user/avra/README.md)，安装到 `/PROGRAMS/AVRA.BIN` 和 `/SYS/DEVELOP/AVRA`。29 条客机命令覆盖宏、包含文件、指令、地址和错误保护。两个上游示例各生成程序与 EEPROM 的 Intel HEX、AVR 对象、符号表及列表文件。排除列表的时间戳后逐字节一致。主机参考程序修正了重叠复制和包含文件末行的生命周期。COFF/STABS 调试输出、地址回绕和其他输出格式尚未移植。

四核 QEMU 下模拟 Coffee Lake 寄存器，4K 菜单打开、悬停和关闭的候选范围分别为 348,096、346,944 和 346,944 字节。另在 1024×768 下改动菜单外单个像素，只登记 32 字节，菜单未重画。三层浮窗下的客户区变化、通知到期、缓存失效和强制整屏参考图对照通过。帧缓冲布局检查通过 512 项。NEC8 真机的帧间隔、输入延迟、GPU 执行和 DP 出声仍待验证。

两份 fasm2 构建的 Ventoy 镜像通过 2,090 份清单文件、50 条原生库路径和 835 项静态导入检查。成品盘验证了 AVRA 的两个入口、KTCC 动态模块与 libtcc、原生 Pascal 配置与矩阵示例、USB 操作、窗口拖动、后台动画、文件浏览和屏幕键盘。NEC8 镜像在四核、8 GiB、4K GOP 下启动，e1000e 无需手动操作即可完成 DHCP 和 ARP。

| 镜像 | SHA-256 |
| --- | --- |
| `build/fasm2/KolibriOS64.img` | `40be64054b38106eee5d13b0b716702ca918d04215b303238ecd394944a7448f` |
| `build/nec8/KolibriOS64.img` | `f55ef2d875e4df9b141f71afb0265edd056c659a57252a67cd086f84d085434f` |

## 1374. 拖动比较复用、编译器宏隔离与开发构建

- `0f12f49` 按位移复用不透明客户区中已经逐字节核实相等的块。按剩余工作量调度辅助核心，避开与新旧窗口位置均不相交的停靠栏。`de90b6c` 在 VMODE 的 F11 → Tab 加入整次拖动的复用次数和跳过字节比例，保留旧的 64 帧查询接口。详见[合成量和位移测试](DISPLAY-PERFORMANCE.md#同一位移下复用客户区比较结果)。
- `6d1035e` 为 KTCC、libtcc 和自举编译器补充 GNU 预取、分支和指针对齐提示。32 条客机命令通过，覆盖原版 newlib 链表、FFmpeg 预取及与 Clang 18 对照的指令编码。分支概率和对齐提示保留表达式语义，尚未用于优化布局。
- `e6ab3a4` 修复编译 LibImg 时 `-DSHARED` 改写运行库内部枚举名的问题。在编译运行库前恢复目标预定义宏。19 条宏测试及原有 LibImg 静态、内联和共享库调用通过。共享内存测试覆盖 192 MiB 和 5,121 MiB 客机。XD Pascal 六模块交叉编译、文件流、目录和只读保护测试通过。C-- 综合回归通过，包括 WebView 附件交接、下载取消、图形编辑与定时回调。
- `dfeda87` 在 [AVRA 的 C 实现](../user/avra/README.md)中补充固定宽度 COFF 记录和 STABS 调试信息。45 条客机命令通过。原版两个示例各生成六种输出，忽略列表和 COFF 时间戳后与校正了 LP64 字段宽度等问题的原版参考程序逐字节一致。结构体、联合体、枚举及拆分的 STABS 记录仍待支持。
- `1bdcef3` 将日常分支推送、PR 和默认的手动回归切换到[开发构建](TESTING.md#github-actions)。验证了 2,090 项清单文件、50 条原生库路径和 835 项静态导入。QEMU 通过动态缩放、屏幕键盘、两个 AVRA 入口、动态模块、libtcc、TLS 和 Pascal 示例，另验证两种临时 UEFI 安装布局与缺失 RAM 盘处理。`e594a5f` 让 NVMe 回归在“运行”窗口获得输入焦点后再发送命令。512 和 4096 字节逻辑块、双控制器和超过 2 TiB 的 GPT 分区测试通过。

四核 QEMU 采用 3840×2160 画布和模拟 Coffee Lake 寄存器。3817×997 的近纯色客户区重复向右下移动 4×2 像素时，进入比较的块数从 29,875 降至 364，反向重复时为 726。边缘、保留字节、后台写入、窗口自身更新、重叠浮层及位移表替换均通过检查。帧缓冲布局通过 512 项。此次只做开发回归，未生成新的真机镜像。NEC8 的合成耗时、输入到翻页延迟、显示帧间隔和 DP 出声仍需真机测量。

## 1375. 变速拖动、KTCC 编译期选择和 AVRA 复合类型

- `5435230` 在客户区首次比较中同时识别完整纯色块。以后即使改变速度和方向，也能依据旧位置覆盖的全部块确认目标像素。连续相同区间可一次跳过至多 32 块。`2be5a1e` 在拖动期间保留未受局部写入影响的比较结果。静止时写入一个像素后，200×108 客户区保留了原来 156 个有效块中的 154 个。再移动并修改两处像素，其中一处在不完整的边缘块中，仍保留 151 个。全窗变化和大范围更新会放弃缓存。
- `eb1cddd` 为 KTCC 和 libtcc 实现 GNU `__builtin_choose_expr`，保留所选分支的类型、左值、数组长度和函数指示符。丢弃分支中的赋值、返回、跳转和内联汇编不执行。扩展枚举类型比较并核对原版 newlib 的 `__generic` 和 `tgmath.h` 实数分派。六组回归共 189 条命令通过，含主机对照、客机自举、长表达式、编译错误和原版 TinyCC 用例。`_Complex` 仅限类型查询，尚无复数存储、运算和调用支持。
- `e2f8b9c` 扩展 [AVRA 的 C 版 COFF 后端](../user/avra/README.md)，支持结构体、联合体、枚举、位域、自引用指针及分段 STABS 记录。67 条客机命令通过，两套程序示例和两个上游类型示例各六类输出排除时间戳后与参考程序一致。另检查了成员位置、跨表引用、分段枚举及错误时保留原文件。当前支持紧凑 LCC 数字类型，枚举采用 1 字节，尚未在 AVR Studio 中验证。

在四核 QEMU 的 3840×2160 画布上，3817×997 近纯色客户区首次反向移动的比较量从 29,875 块降到 728 块。另一组分区画面的八次新位移跳过 52.2% 至 64.7% 的块。逐像素核对覆盖方向切换、保留字节、裁剪边缘和移动中的写入。详见[变速拖动测试](DISPLAY-PERFORMANCE.md#变速反向和局部内容更新)。这组数据无法推断 NEC8 真机帧率或延迟。帧缓冲布局 512 项、绘图、字体、图像剪裁、图标拖动、模拟 Coffee Lake 翻页与音频回归通过。使用 fasm2 开发构建和临时 QEMU 环境，未打包 Ventoy 镜像。

## 1376. 4K 窗口提交、KTCC 内建函数探测和 i386 ELF 剥离

- `0cde15e` 让 BLIT 和 BLITTER 共用页校验和差异提交。页对齐的 3840×2160 整窗提交从原路径推算的 17,820 次页解析降至实测 8,100 次。相同画面重复提交没有写入窗口缓冲区，两个相隔 3,806 像素的改动合计写入 128 字节。最后一页不可读时没有部分更新。另验证跨页像素、负奇数行距、缩放、遮挡、四核合成和 USB 拖动。详见[提交阶段的计数和适用范围](DISPLAY-PERFORMANCE.md#应用提交到窗口缓冲区)。整幅图仍需读取，密集更新的耗时和真机帧间隔待测。
- `5780c70` 为 KTCC 和 libtcc 增加 `__has_builtin`、`__builtin_assume`、`__builtin_trap` 和 `__builtin_unreachable`。七组客机回归共 234 条命令通过，覆盖 129 项内建函数探测、原版 newlib 与 Mesa 宏、主机对照和自举。`assume` 仅做语义检查，后两者执行时触发 UD2。
- `ad03e33` 扩展 objcopy 和 strip 的 C 实现。允许剥离独立 i386 ELF32 可执行文件和共享库，保留加载段、入口和动态重定位。三种 Kobra 输入与五组兼容性用例共 449 条客机命令通过，完整 Kobra 的 4,416 字节 MENUET01 输出与 LLVM 一致。未在 64 位系统执行 i386 代码。暂不支持重排映射或改写归档中的已链接映像。
- `bf3d769` 和 `58d4b5e` 补齐桌面源码清单中的 `frame.inc` 及应用运行时缓冲区清单中的 `app_old_owners`。桌面 757 项、帧缓冲区 512 项、应用 712 项常规检查及独立重跑的 31 项反例检查都通过。

本轮使用 fasm2 开发内核和临时 QEMU 运行环境。桌面 RAM 盘核对 2,090 个文件、50 条原生库路径及 835 项静态导入。动态模块、图标拖动、任务栏和 901×677 至 4096×3072 的桌面模式切换通过。未打包真机镜像。

旧提交在远端失败的 `ktcc-img-scale`、`ktcc-shm`、`xdpk-cross`、`xdpk-files` 已在本地用上述开发内核复测通过。共享内存测试覆盖 5,121 MiB 和 192 MiB 两档。

## 1377. 多核窗口提交、可变参数和原版 libsound 构建

- `ca0e39e` 将大窗口提交分配到主核和最多三个空闲核。所有用户页通过校验后，工作核按 16 行领取任务，主核在全部完成后按顺序合并变化区域。四核和强制单核的 4K 输出与重绘范围一致。用户态还验证了 711×297 位图、跨页像素和负 2,851 字节行距。模拟测试的启动自检给已获得任务的辅助核安排有限的领取时间，避免宿主调度延迟让主核提前取完全部工作。正常运行时不引入这段等待。
- `3bfe11f` 对密集变化的 1 KiB 区间批量复制并标记整个范围。4K 全变用例实际进入批量路径 32,400 次，按指令读取长度推算，比较旧窗口内容所需的读取量降低 89.1%。同一画面重复提交仍没有窗口写入。详见[比较工作量与代价](DISPLAY-PERFORMANCE.md#密集更新时减少读取)。尚无 NEC8 真机耗时、帧率和功耗数据。
- `b4f0669` 在 objcopy 的 C 实现中加入 i386 MS COFF 到 ELF32 的单文件及静态库转换。原版 SDK 的 18 个 libsound 成员经 fasm2 装配后，客机完成转换、改名和索引重建。核对 28 个导出符号以及 LLD 链接后的三处函数调用和两处绝对指针。当前覆盖 DIR32 和 REL32，尚不处理 COMDAT、TLS、弱符号及导入对象。本项验证的是工具链构建，没有在客机执行 i386 代码或验证物理声卡。
- `2459348` 为 KTCC 和 libtcc 实现 GNU 可变参数内建函数，修正 AMD64 的整数与 SSE 参数寄存器用量、栈参数位置及隐藏返回指针。10 组回归通过，包括原版 MenuetLibC、与 Clang 的双向调用、客机自举和静态 libc。混合整数与 SSE 分类的同一结构体仍受 TinyCC 限制。同步更新相关 C 程序的编译产物，12 件重新装配的文件与独立构建逐字节相同。
- `f47bf25` 补齐 KTCC 位图探针漏画的 33×3 区域，64,000 个像素均通过对照。`bab07ef` 让两种时钟和客机重编译版本逐位对照 QEMU 实时时钟，检查秒数推进。BinClock 重编译结果与预装程序的字节比对连续两轮通过。

使用 fasm2 开发内核、临时 RAM 盘和 QEMU 验证，未打包真机镜像。桌面 757 项、应用常规检查 712 项、帧缓冲区 512 项通过。模拟 Coffee Lake 显示回归、USB 拖动、动态缩放、窗口重叠、任务栏、FT232 拔插与重连、动态模块及新版客户端回归通过。5,121 MiB 和 192 MiB 两档共享内存测试通过。

## 1378. 4K 重绘登记、窗口提交耗时和 C 工具链

- `0fe35cd` 在所有工作核完成后合并相邻且列掩码完全一致的变化区间。3840×2160 整幅变化时，窗口重绘登记从 270 次减少到 1 次。重复画面没有像素写入，两个孤立变化写入 128 字节。包含空白行和不同列的用例仍分 5 次登记。单核和多核逐像素检查通过。这些数字衡量窗口缓冲区和重绘队列的工作量，无法据此推算真机帧率。
- `9acd06e` 在 VMODE 中按 F11，再按两次 Tab，查看最近 64 次窗口提交的页校验、比较与复制、重绘登记及总耗时。中位数和 P95 来自同一份快照。写入到下一次 GOP 提交的时间只统计仍能配对的样本。被遮挡窗口也可能计入，详见[指标定义](DISPLAY-PERFORMANCE.md#定位应用提交耗时)。
- `da76b48` 让 KTCC 和 libtcc 按 AMD64 调用约定传递、返回和读取混合整数与浮点字段的结构体。任一类参数寄存器不足时，整个结构体经栈传递，余下寄存器仍可用于后续参数。覆盖 Clang 双向调用、可变参数、嵌套结构体、联合体及客机自举。10 组 QEMU 回归通过，本次未覆盖向量、`__int128` 和含扩展精度浮点的结构体。
- `c4cc076` 为 Clink 的 C 实现加入 `-L`、`-l` 和有索引静态库的按需链接。用 fasm2 装配原版 SDK 的 18 个声音库成员，客机从库中选出 setbuf.o 和 init.o。LLD 最终生成的机器码与显式给出这两个文件时逐字节相同。此项验证覆盖链接结果，未执行 i386 程序。尚不支持无索引、thin 和 BSD 格式的库。

使用 fasm2 开发内核、临时桌面 RAM 盘和 QEMU 验证。桌面 757 项、应用常规检查 712 项、帧缓冲区 512 项全部通过。模拟 Coffee Lake 显示、USB 拖动、最大化窗口、任务栏、桌面图标拖放、重叠窗口和 KTCC 动态模块重载通过。五次动态调整分辨率后静态像素均匹配，最大测试尺寸为 4096×3072。未制作真机镜像，NEC8 上的实际显示延迟和 DP 音频仍待实测。

## 1379. 缩放输出、跨页位图和 C11 对齐

- `1813231` 在 GOP 输出缩放前分开相距较远的变化，缓存源边界到目标坐标的映射。两倍放大时，每行只改首尾两个像素对的测试从写入 12,582,912 字节缩减到 49,152 字节。完整重采样、RGBX 缩小、奇数宽度和行尾填充对照通过。该结果限定于[指定的稀疏图案](DISPLAY-PERFORMANCE.md#缩放输出中的分散变化)。
- `10bccc3` 在一次 BLIT 或 BLITTER 提交期间复用已校验的上级页表。按 2 MiB 对齐的 4K 用例完整遍历 16 次，另直接检查 8,084 个页表项。权限、缺页、大页和无效高物理页五类错误均在任何窗口写入之前返回。用户态从 4 GiB 以上的物理内存分配 3 MiB 堆并跨两个页表反向读取位图，释放后再次提交按预期失败。
- `4c01fc3` 在 Clink 的 C 实现中加入无索引 COFF 和 BigObj 库的内存索引，识别 BSD 和 Darwin 的长文件名及大小端 32 位和 64 位目录。原版 SDK 及替代样本各通过 87 条命令。另通过 33 条 i386 和 12 条 AMD64 回归。尚未支持 thin、带目录的成员名和短导入对象。
- `f2cd4cc` 为 KTCC、libtcc 和客机自举源码补齐 `_Alignas` 与 `<stdalign.h>`。支持零和不超过 4096 字节的二次幂对齐。11 组 333 条客机命令通过，包括自动和静态对象、变长数组、结构成员、冲突声明、Clang 双向调用及原版 TinyCC 测试。编译器仍声明原有的 C 标准版本，旧版 newlib 在 C99 模式下可能用自己的回退宏覆盖该关键字。

开发内核和应用由 fasm2 装配。桌面 757 项、应用常规检查 712 项、帧缓冲区 512 项通过。临时 RAM 盘包含 2,091 个清单文件，动态模块重载、XD Pascal 交叉编译、五次分辨率切换、重叠窗口、录音设备、驱动加载和网络工具回归均通过。测试方法见[开发测试](TESTING.md#clink-静态库选择)。未制作真机镜像。QEMU 的工作量计数无法证实 NEC8 的帧率、输入延迟和 DP 音频输出。

## 1380. 4K 拖动、原子操作和可复算的验收基线

- `cca8251` 为同方向同距离的移动记录可保留与需要复制的块。3840×2160 下，纹理窗口连续移动一像素，第二次只需重新比较 363 个块，另 29,512 个直接复制。局部写入使三个块重新校验，全图逐像素对照通过。比较工作量和帧率需要分别衡量。
- `c9841b7` 用皮肤缓冲区保存绘制完的标题。11 次连续移动复用成功，换色、恢复原色与松开均按预期失效。模拟 Coffee Lake 的 48 份 USB 位移报告、两端坐标、局部损伤、硬件光标和 DP 音频回归通过。仍缺 NEC8 真机帧间隔与实际出声记录。
- `621face` 为 C 版 Objcopy 加入 i386 和 AMD64 的 COFF、BigObj 符号插入和归档索引更新。五组共 171 条客机命令通过。LLD 链接原版 libsound 入口、静态库别名及弱定义，代码逐字节相同。暂未支持已链接的 PE 和短导入记录。
- `a28d162` 给 KTCC、libtcc 和自举编译器增加 C11 标量原子操作。32 项含原版 newlib 头文件、Clang、双线程和自举对象比对。原版 TinyCC 95 项和 tcctest 11 项通过。支持自然对齐的 1、2、4、8 字节整数、布尔、枚举和指针，其他限制见 [KTCC](../user/ktcc/README.md)。
- `0e39239` 让 NTFS 临时测试盘通过 AUTORUN 启动原 Shell 脚本，消除测试输入漏掉首字母的依赖。11 个改名场景、复制和写入错误重开通过。`1a63e1a` 隔离调用方的紧凑布局与 SysV 可变参数布局，保留原静态断言。libc 文件流两种链接模式及 31 项可变参数回归通过。两处修复仍待远端确认。

开发内核和应用用 fasm2 装配。桌面 757 项、应用常规检查 712 项、帧缓冲区 512 项均通过。临时桌面 RAM 盘校验了 2,092 个清单文件、958 条程序路径、505 个程序文件。另通过动态模块重载、五次分辨率切换、窗口重叠和 XD Pascal 交叉编译及文件读写。没有制作真机镜像。

[验收表 v1](PORTING-SCORE.md) 按同一实机反馈回算，`44374e7` 有 34/50 项通过，`6d17b75` 有 35/50 项通过。前者的 BCC 库和 KTCC 图形检查恢复，文件流检查新增失败。两轮分别为 786/788 和 789/790 条 CI 检查通过。未完成的远端运行不计入本次基线。

## 1381. 原生 GOP 行距、屏幕边缘和 C 应用工具链

- `c953c17` 在原生 BGRX 桌面区分画布行距与固件行距，对齐的带填充输出也能用多核 SSE2 路径。每 64 字节提取一次差异掩码，混合块仍只写变化的像素对。四核 QEMU 覆盖 65,536 种掩码和半块尾段，核对未变化区域、填充与影子缓冲。另通过 51 项 GOP 输出检查和模拟 Coffee Lake 拖动、翻页、音频回归。[成本与限制](DISPLAY-PERFORMANCE.md#原生-gop-的行距与写入)
- `aa468e3` 修正软件箭头与点击位置在右侧和底部最多相差 11 和 17 像素的问题。216 种裁剪全部核对热点、调色板、背景恢复及局部重绘范围。自定义 CUR、KTCC 鼠标和任务栏回归通过。
- `831b020` 在 C 版 Objcopy 和 Strip 接入已链接 PE32 和 PE32+ 的符号剥离。原版 kos32-tcc.exe 从 930,849 字节减至 280,078 字节，print_options.exe 从 225,284 字节减至 79,374 字节。两份样本的加载内容和导出不变。30 条专项和 56 条既有 PE 命令通过。签名输入、带调试目录或 COFF 链接修复的文件等仍拒绝剥离。
- `6c9b03f` 增加 LibImg 裁剪、预览尺寸计算及 C 接口的格式识别。动态库导出从 12 项增至 14 项。内联、静态库与动态库共 12 条命令覆盖原版 KTCC、Weather 和 QR Tool 的缩放调用。另通过 KTCC 文件描述符及原版导出读取、XD Pascal 原生与交叉编译图像回归。原版未实现的双三次及 Lanczos 选项仍不提供。

fasm2 开发内核、临时 RAM 盘与 QEMU 联合回归通过。桌面 757 项、应用常规检查 712 项、帧缓冲区 512 项均通过。清单 2,092 个文件，动态模块重载、五次动态分辨率切换和重叠窗口交互通过。没有打包真机镜像。NEC8 的物理显示时序、实际拖动延迟和 DP 出声仍待实测。

[验收工具](../tools/porting-score.py) 增加检出版本、分组统计、失败检查名和日志结尾核对。三轮已完成回归的得分为 68、70、68。最近完成的 `31af219` 比 `6d17b75` 多一次 NTFS 输入失败，后续修复等待远端结果。[证据与分母](PORTING-SCORE.md)

## 1382. DP 通道映射、KTCC 事件和 FASM 预定义

- `34e161e` 按 Intel OpRegion 的内置或外置 VBT 解析外接 DP 端口的 AUX 通道。两次 4K QEMU 启动均通过 `CFL-VBT-OK` 和 `CFL-REGISTERS-OK`，验证互换 B、C 之后的接收端探测、链路恢复及音频 EDID 请求。物理端口仍控制热插拔、链路电气设置和音频引脚。[硬件限制](NEC8.md)仍需真机数据核对。
- `c094816` 补齐 KTCC 背景与 IPC 事件 5、7，涉及事件掩码、等待、超时等待、轮询和线程信息。两种 libc 链接方式均通过背景区域、消息队列、短缓冲重试及线程间收发检查。网络、调试和 IRQ 事件尚未接入。
- `50772df` 支持 FASM 文本预定义和嵌套语言分支。21 条命令核对原版 FASM 1.73 翻译表、mousepos 的三种语言、诊断和标签。KTCC 链接新生成的 ELF64 对象后执行返回 42。原版宏方言仍有其他差异。

fasm2 重建开发内核、FASM、KTCC、XD Pascal、C-- 和 5 份 KTCC 归档。桌面、应用及帧缓冲区检查分别通过 757、712、512 项，临时 RAM 盘通过模块重载、分辨率切换和窗口交互。未生成真机镜像。[量化清单](PORTING-SCORE.md)单列自动和手工验收，补充桌面 C 测试的直接引用统计。

## 1383. 忙碌用户线程中的显示提交与 KTCC 图形行为

- `dba1732` 允许主核运行用户程序期间检查到期的 GOP 帧。在桌面上下文完成合成和提交后，原线程继续执行。单核持续计算时确认 8 次时间片内提交，逐次核对内核页表、任务切换次数、时钟和影子像素。四核原生任务、双 xHCI、刷新屏幕和模拟 Coffee Lake 4K 桌面通过。[调度与测量边界](DISPLAY-PERFORMANCE.md#用户线程持续计算时的显示时机)。
- `811fb15` 在 `/FASM/encoding.inc` 安装 fasm2 UTF-8 转换宏。18 条编码和 21 条语言预定义命令通过。客机直接读取原版内核语言表、Charsets、Piano、mousepos 文本，核对 CP866、CP850 和 Latin-1 共 768 个字节位置，以及无效输入后的输出保护。使用相对路径引用宏的工程仍需在对应位置安装文件。
- `a2948b5` 让 KTCC C 运行库按原版处理窗口重绘、标题高度、背景保留与渐变、同 ID 多按钮和按下后移出取消。在内置运行库和独立 libc.a 下分别核对 320×200 客户区的绘图结果，覆盖点线裁剪、反色、位图、文字、数字、标题清空恢复以及按键和点击。
- `7f0aac0` 增加文件夹迁移、失败后内容保留、服务路径查找、跨 1 KiB 调试输出、控制键左右侧、指针居中、滚轮正负计数及消费、音频信号阻塞等待。QEMU 用 HDA 和 AC97 分别核对循环播放和缓冲区交替通知。原版 130 个命名入口现在均有直接的 C 测试引用，分布在 34 份源码中。[入口、头文件与测试对照](KTCC-API-REFERENCES.csv)只统计静态引用，完整返回值和错误行为仍需逐项核对。

开发内核用 fasm2 重建，IRQ、输入、桌面、应用常规检查和帧缓冲区分别通过 305、89、757、712、512 项。临时 RAM 盘验证了 KTCC 模块重载、动态分辨率和多窗口交互。未打包真机镜像，NEC8 的 DP 音频和拖动延迟没有新增实机数据。

客机内用新 KTCC 连续自举两代，产物各 989,848 字节且逐字节一致。第二代编译器生成 XD Pascal 和 C--，再分别编译运行原版 Hello 和 Base64 示例。已完成的 [8cfa25e 回归](https://github.com/myzhan/kolibrios64/actions/runs/52766870615) 通过 792/793 项，按[固定清单](PORTING-SCORE.md)计 70 分。该轮只剩 KTCC 文件流的对齐问题，本次在两种链接方式下复测通过。

## 1384. DP 接收端采样、编译器路径和原版程序清单

- `ccdc29c` 在接收端能力采样前丢弃一次唤醒读数。每轮最多补一次硬件超时或接收错误，读不全锁定状态时禁止发起重新训练。VMODE 通过原有查询的扩展字段显示 AUX 通道、重试及故障。QEMU 核对了首字节失真、忙碌、超时、接收错误、拒绝、短读、恢复、DP-B 使用 AUX C 和左右声道播放。VMODE 的 21 个宿主用例通过。[NEC8 诊断说明](NEC8.md)保留了实机和模拟结果的区别。
- `392b3e5` 修正原生 FASM 的 include 和 file 路径优先级。绝对路径不再被源文件目录遮蔽。18 条客机命令核对原版 mousepos 的相对引用、同名文件优先级、指定区间读取和缺少输入时保留已有输出。
- `4d7d4f3` 在 C 运行库中先解码 CP866、UTF-16LE 和 UTF-8 文件名，再处理路径分隔符和点目录。用原版 libimg 的 load_img 和 logo.png 在内置运行库、独立 libc.a 下分别验证。含目录后缀的普通文件不会被误截断。原版 ksys 入口的 C 测试来源从 34 份增至 35 份。
- [程序路径表](PROGRAM-PATHS.csv)记录 243 个上游固定安装路径，其中 241 个在本地开发 RAM 盘中读回的字节与构建产物一致，程序头与入口范围有效，另外两个是 BIOS 工具。CI 增加 original-paths、fasm-paths 和 ktcc-filenames。逐项操作是否与原版相同仍需另行对照。

使用 fasm2 构建开发内核。桌面 757 项、应用常规检查 712 项和帧缓冲区 512 项全部通过。QEMU 从桌面启动编译器并完成动态计数模块重载。没有生成真机镜像，DP 出声、满屏任务栏和 4K60 输入延迟仍以[计分表](PORTING-SCORE.md)中的真机记录为准。

## 1385. 原版开发工具、描述符和多种显存布局

- `87b45f5` 在 C 运行库实现 `fstat`、`access` 和 `isatty`。QEMU 运行上游 SQLite 的 6 个 Kolibri VFS 回调，覆盖超过 8 KiB 的日志写入、短读补零、文件长度和权限。内置运行库与独立 libc.a 均通过，另验证标准流重定向、管道、套接字及失效描述符。完整 SQLite 引擎尚未运行。原版 130 个 ksys 命名入口的直接 C 测试引用分布在 36 份源码中。
- `b676ce6` 给原生 RGBX 增加多核 SSE2 输出，保留 BGRX 画布和影子缓冲。QEMU 分别对两种格式穷举 65,536 个像素变化掩码，核对 32 字节尾段、未改变的像素对、行尾填充和流式整帧写入。
- `b4de3be` 允许 Intel 主平面翻页沿用固件行距。GPU 复制分别设置画布和目标行距，源页表只映射画布。模拟器核对 3824 像素宽的画布和 3840 像素行距，验证不足一页的源末尾、额外目的页和命令范围。RGBX 保留 CPU 翻页，在 VMODE 显示 CPU copy only。实际帧率和 DP 输出仍待实机验证。
- `b5e6d35` 用原生 FASM 跨目录读取应用宏及系统调用常量，支持原版语言文件中的 FIX 定义。QEMU 对未修改的 Mousepos、Plasma 和窗口模板共生成 7 个语言版本，检查 MENUET01 头、寄存器、栈、文本和调试标签。这项测试验证交叉汇编，未运行这些 32 位产物。

本地用 fasm2 重建内核和应用。在客机内重建的两代 KTCC 均为 998,392 字节，逐字节一致。用它重建的 XD Pascal、C-- 分别编译并运行原版 Hello 和 Base64 编码器。宿主桌面、应用常规检查、帧缓冲区分别通过 757、712、512 项。开发 RAM 盘读回 241 个原版程序路径和两处共 6 个宏文件，均与构建输入或产物一致。QEMU 通过动态模块重载、5 次分辨率切换、拖动和多窗口焦点回归。未生成真机镜像。

## 1386. FASM 库导入导出、SQLite 客机自建和 DP 接收端延迟

- `cfef2c90` 在 Coffee Lake 的 I²C-over-AUX 通路中分开发送地址、数据与 STOP。显示器延迟写入时查询完成状态，避免重复写入段号和偏移。两组模拟面板均输出 `CFL-DDC-OK`，验证七次延迟、零字节写入、读延迟、重试耗尽、释放及完整数据恢复。VMODE 的 DP 测试覆盖 21 个宿主用例、两种触发方式、立体声和取消。真机 DP 声音、4K 画面边界和拖动延迟仍缺复验，详见 [NEC8](NEC8.md)。
- `5ce27adf` 用原生 FASM 编译原版 libunicode、console、testcon、eskin 和 sprintf_test 的未修改源码，检查 i386 COFF 重定位、导入导出表与调用清栈。六组客机测试共 99 条命令通过。这里只验证交叉汇编，32 位输出未在 64 位系统中执行。
- `eb1a17ff` 为 KTCC 数学库补齐 trunc。两代客机自举结果均为 998,504 字节且内容一致，重建的 XD Pascal、C-- 分别运行 Hello 和 Base64 样例。`bcc-lib` 本地通过。
- `97516675` 保留原版 SQLite 3.36.0 的 C 引擎和头文件，用 C 实现文件系统适配和命令行。客机 15 条命令通过，涵盖从 ZIP 解出并比对 5 个文件、KTCC 重建、两种链接、中文、64 位主键、回滚和跨进程重开。宿主从 FAT 盘读回数据库，完整性检查返回 `ok`。仅支持单线程和同一路径单连接，尚无 WAL 或断电持久性验证。详见 [SQLite 使用说明](../user/ktcc/sqlite/README.md)。
- `1bbfe6b8` 将大盘客机测试与固定内存压力测试分开。直接安装数据库源码时开发盘为 90 MiB，压缩源码后为 84 MiB。160 MiB 单盘启动和屏幕键盘通过，双盘启动在 OVMF 分配页面失败。改用 192 MiB 后，RDsave 导出 88,080,384 字节并逐字节匹配，VMODE 预览、取消、超时和缩放通过。另用固定 160 MiB 客机和 80 MiB 专用盘验证 4K 申请失败后可退回 1920×1080。

本地 fasm2 内核通过桌面 757 项、应用常规检查 712 项和帧缓冲区 512 项。开发盘读回 241 个原版路径和 12 个工具链文件，动态模块重载通过。未生成真机镜像。[验收表](PORTING-SCORE.md)以已结束且可核对全部 15 组日志的回归计分。

## 1387. 缩放采样、原版开发路径和 SQLite 多进程事务

- `be0796f7` 在 GOP 增量刷新中复用首帧的列映射，用 SSSE3 一次生成四个像素，同时完成 RGBX 换色。QEMU 核对向量及标量结果与整帧重绘，覆盖放大、缩小、奇数宽度、补齐行距、源边界与寄存器保存。两倍放大时三段竖条有 737,280 个输出像素经过向量采样。见[显示性能](DISPLAY-PERFORMANCE.md#四列并行采样)。NEC8 拖动帧间隔、真机 DP 声音和画面边缘仍待验证。
- `74b189b8` 为原版 SQLite C 引擎的 64 位 VFS 加入共享读、单事务写、锁冲突、只读打开和异常退出后的回滚日志恢复。客机 18 条命令通过，核对未提交页写入后进程退出，恢复后的库与原库逐字节一致。每库最多 128 个活跃锁，尚不支持 WAL，单线程限制与硬件掉电验证缺口见 [SQLite 说明](../user/ktcc/sqlite/README.md)。
- `622b9468` 从原版路径启动 FASM、Objconv、KTCC 和 C--。前一个工具的输出作为下一个的输入。10 条命令覆盖对象格式往返、64 位函数调用、Base64 编码和错误输入。另将 RDsave 的双盘和无固件盘场景接入 CI，实测完整导出 88,080,384 字节并逐字节一致。
- `7e0cc30e` 支持 FASM 的全局数据收集、标识符列表比较和条件结构字段。七组专项共 110 条命令通过，另有 5 条无上游源码的后备测试。完整交叉汇编原版 GIF Viewer 和 GIF Lite 的三种单图配置，核对 Unz 和 SysXTree 的数据块。未执行生成的 32 位程序。

本地 fasm2 构建后通过桌面 757、应用常规检查 712 和帧缓冲区 512 项。84 MiB 开发盘核对 241 个原版路径及 14 个工具链文件。最近完整远端回归的 `bcc-lib` 失败，本地按同一脚本复验通过。详见[验收表](PORTING-SCORE.md)。未生成真机镜像。

## 1388. 原版 COFF 导出、Tiny BASIC 生成 C 和 DP 周期复查

- `154c69b8` 补齐 cObj 对原版 COFF 导出名称的枚举。37 条客机命令覆盖原版未压缩、KPCK、客机现编三种来源，保留原生库接口。此项只读取对象元数据，不执行旧版机器码。
- `95df3c98` 在 Tiny BASIC 的 C 后端实现有界返回栈、行号跳转、输入及运算错误处理。客机 40 条命令通过，包含把 LANDER 翻译为 C，再由 KTCC 编译运行。另验六个独立样例。
- `f4665a72` 从原路径启动 CONGET 和 TESTCON2，核对行编辑和全部 256 种颜色属性。连同上面两个工具和此前五个路径，原版开发目录在 [计分表](PORTING-SCORE.md) 中的实测记录从 5/26 增至 9/26。可用 `python3 tools/porting-score.py --remaining` 查看未记录的 17 个路径。
- `e5612559` 为 Coffee Lake DP 的临时 AUX 故障增加一次延后复查。QEMU 模拟首次超时后于第 2 个节拍重新采样，首次完整读数之前不允许启用音频。播放中检查队列、所有者及 DMA，覆盖拔线、连续错误、显式拒绝、延迟到第 4 个节拍及恢复。NEC8 首次启动等待链路和真机声音输出仍待确认。

本地 fasm2 构建后，桌面、应用和帧缓冲区分别通过 757、712 和 512 项检查。另验 Coffee Lake 模拟场景及 VMODE DP。临时开发盘核对原版安装路径 241/243，桌面快捷方式目标 36/36。未生成真机镜像。

## 1389. 调试器符号、HEED 文件编辑和变速拖动

- `57467a18` 保留 MTDBG 与 KolDbg 的 C 实现。MTDBG 打开 K64 程序后自动尝试同名 .dbg 和 .map。两者能查看 KTCC 紧凑布局的初始全局变量和 BSS，支持带栈大小的 40 和 48 字节程序头。用客机 KTCC 生成带符号、1 MiB 栈的实际程序，核对符号、行号、全局数据、错误输入和回退。另用 7 万个符号检查地址索引。MTDBG 当前只查看离线数据。KolDbg 的实时断点、单步、进程控制与内存查看另有回归。
- `3380f431` 补齐 HEED 文本与十六进制搜索、F7 继续搜索、前后相对跳转和按首尾地址选区。移除测试盘中的短路径别名后，用原路径打开文件，保存并重开，两次核对 FAT32 内容。当前编辑上限 512 KiB，查询上限 64 字节。
- `324afbef` 修复 SMP 检查在运行框接管输入前键入 CPUID 的时序问题。保留启动、TLB、并行执行和屏幕核对。4 核通过一次，32 核连续通过三次。强制刷新检查也等待运行框，同时保留注入的单个物理坏点。
- `4a1b147b` 使用 64 位描述区分纯色和混色块，处理变速、反向移动和客户区改写后的重新学习。与 `8b194700` 回放同一组 4K VMODE 操作，首次移动 96×64 的合成预算均为 779,760 字节，反向从 718,320 降至 607,728 字节，随后两次 4×2 分别从 715,760 降至 523,760 字节。详见[显示性能](DISPLAY-PERFORMANCE.md#变速反向和局部内容更新)。未测量 NEC8 实机帧率。

本轮从原版路径启动并完成主要操作的开发工具记录增加 3 个，累计 12/26。临时开发盘核对 241/243 个固定路径和 36/36 个快捷方式。最近结束的远端回归通过 800/801 项，见[验收表](PORTING-SCORE.md)。未制作真机镜像。

## 1390. DP 链路复查和开发工具原路径验证

- `670e5bcc` 和 `6a47cf69` 处理 Coffee Lake 固件交接后显示管线尚未就绪，以及热插拔信号持续有效但链路速率改变的场景。最多延后重查 9 次。模拟 8086:3E91 验证 4K60 与 4K30 双向切换、时钟掉锁和恢复，检查训练写入和音频许可。另验 VMODE 的 DP 播放及取消，见 [NEC8](NEC8.md)。尚无实机复测，DP 声音与全屏任务栏两项仍记失败。
- `974b5bce` 和 `0f7e8a53` 验证 EntropyView 读取超过 127 字节的带引号路径、打开错误和重载失败。CHARSETS 支持鼠标翻页、缩放、读键和复制，ClipView 验证四种输出。
- `07f0b5d7` 为 TinyPad 新增单个 C 源文件的 KTCC 编译、运行和调试入口。Ctrl+F9 编译，F9 编译成功后运行，F10 生成符号并启动 KolDbg。验证跨标签保存、带空格的 .C 文件名、编译失败后保留旧文件和错误行定位。头文件错误显示诊断，不跳转。测试包括 120 条警告后的真实错误。

固定程序路径复验 241/243，桌面快捷方式目标 36/36。开发工具的原路径主操作记录从 12/26 增至 15/26，还缺 11 个。本地 fasm2 构建后，桌面、应用和帧缓冲区三组宿主检查分别通过 757、712 和 512 项。临时开发盘已清理，未制作真机镜像。

用于[验收表](PORTING-SCORE.md)的远端版本为 `82e9934`，15 组回归通过 804/804 项。BCC 库和示例恢复通过，固定验收由 35/50 升至 36/50。上述本地新增功能尚未计入这轮远端结果。

## 1391. 开发工具原路径、USB Pause 和大窗口区域更新

- `77636d0e` 以位图字为单位处理大窗口损伤，保留未受影响的位移记录。先前超过 1,024 块即丢弃整窗结果。新预算按窗口大小调整，切换方向时利用已经修复的颜色描述。在同一组四次 4K 合成中，像素比较从 90,349 块降至 20,920 块。逐行核对画布，见[测量表](DISPLAY-PERFORMANCE.md#大窗口局部更新期间的拖动)。这组数据不能预测 NEC8 的帧率。
- `5009de17`、`491e5429` 和 `aceb10b7` 处理 MouseState 居中、前台指针事件、键盘原始字节与组合历史。USB HID 的 Pause 按下、释放分别产生一个 `0x145`、`0x1C5` 事件。SCANCODE 显示为 `E1 1D 45` 和 `E1 9D C5`，不向其他进程发送模拟 Ctrl 或 NumLock 输入。验证 Boot 及强制 Report 两条路径、长按不重复、真实修饰键状态和五键鼠标组合。
- `3431859f` 补齐 CEDIT 的选择块移动、缩进与反缩进、成组撤销及书签跟随。保留 Oberon-07 源码，使用 Akron 1.69 生成独立的 64 位函数，fasm2 重组后核对全部 1,796 字节。正常构建直接使用已生成的可读汇编。UTF-8、CP866、混合空白、无末尾换行和容量不足测试通过。共享编辑器 T_EDIT 的程序文件保持一致。
- `ad490597` 从原版路径启动 Circle 与 Thread。核对 16,384 个像素、按钮边界及透明区域，检查线程窗口上限和主窗口关闭后工作线程的生命期。
- `f4d0c4e0` 修复 Info3DS 坐标编辑器依赖额外安装别名的问题。原路径用例移除六个 3D 工具的短路径后运行，新增两版 Info3DS、两版 GLU、Textures1 和 Gears 的主操作对照。另测原有桌面入口及 GCC Gears。两个 Info3DS 版本沿用 C 实现。
- `a758d692` 在 FASM 的 C 前端中使用实际程序路径构造终端命令。直接在终端编译和从 Run 输入 `/SYS/DEVELOP/FASM --cli` 得到逐字节相同的 ELF64 对象。另验命令行、嵌套包含目录、原图形界面及 TinyPad 联调。
- `33146451` 让 Tiny BASIC 翻译测试通过 `HOST_CC` 或系统 `cc` 编译并运行宿主对照。用于交叉编译的 Clang 在这台机器上无法直接找到宿主 stdio.h。修正后保留了生成 C 代码、比较运行输出和独立客机程序的全部检查。

新增 `tools/check-develop-workflows.py`。最终一轮在相同的内核及应用产物上通过 15/15 个专项，原版开发路径的指定操作从 15/26 增至 26/26。恢复短路径后，另外验证 5 组桌面入口。宿主检查本轮通过桌面 757、应用 743、帧缓冲区 512 项，其中应用组包含 31 个反例。FAT32 开发盘复验 241/243 个固定路径和 36/36 个快捷方式。未生成真机镜像。

开发工具路径验收只覆盖[表内的行为](PORTING-SCORE.md#从原版路径运行的开发工具抽验)。剩下 217 个非开发路径仍需按程序建立对照。远端最近完整的一轮为 `82e9934`，固定清单仍为 36/50。实机 DP 声音及全屏任务栏两项没有新的实测依据。

## 1392. 原路径操作验收扩展到文件工具和模拟器

- `6622fe65` 共享选择器优先启动原版 OPENDIAL。只有路径不存在时才回退至 FILES.BIN。返回上级目录时根据子目录名定位页码与行号。原始顺序只逐页扫描，排序视图使用现有目录索引。LOD 验证原路径，RunOD 和 Heed 验证只装旧路径时的打开、取消与另存为。
- `9e3ed8ae` 使用自编诊断程序验证 CHIP-8、DGen 和 E80。另查 DGEN_OPEN 的带空格参数和同目录启动。
- `30a2662b` KFM 与 KFar 可输入复制和移动的目标路径，KFar 支持成组指定已有目标目录。覆盖目标有重名文件时先停止整批操作。测试从 FAT32 读回文件并核对内容。
- `9d093f49` MiniZip 和 MiniUnz 从实际启动路径进入终端，按 Shell 当前目录解析相对路径。两者以 C 实现命令行处理，由 fasm2 汇编。另查 UNZ 原路径选择器、解压及重名保护。

本地 fasm2 开发构建使用同一版内核运行 19 个 QEMU 专项，19/19 通过。指定操作从 26/243 增至 37/243，新增文件工具 8 项和模拟器 3 项。固定安装路径仍为 241/243。另验 Files 宿主模型、分页、RunOD 和 X-Tree 三种对话模式。详见[固定路径操作验收](PORTING-SCORE.md#固定路径操作验收)。远端 `49a848e` 的 smp-scale 失败，随后 `2a17547` 通过 808/808。这两轮都早于本节改动。v1 验收仍为 36/50，NEC8 没有新的实机数据。

## 1393. 4K 拖动、延后探测显示音频和系统程序原路径

- `5b126653` 拖动中更新客户区时保留本帧重新建立的源颜色，只清理和旧目标重叠的位移记录。[4K 对照测试](DISPLAY-PERFORMANCE.md#大窗口局部更新期间的拖动)的四次比较合计由 20,920 块降至 14,551 块，逐行核对像素。另测单像素和整段更新的失效范围。单核忙循环下的 8 次时间片内提交通过。
- `3f3bf15a` 修复手动启用请求遇到显示掉电时取消自动探测的问题。Cannon Point 音频探测早于显示就绪且缓存了 I/O 错误时，允许[链路锁定后重试一次](NEC8-AUDIO.md#显示管线晚于声卡就绪)。模拟 CNP 探测、DP 独立播放与模拟输出镜像、QEMU 左右声道及 PCI 回滚测试通过。尚未验证 NEC8 物理链路和实际帧间隔。
- `ad895b8a` Board 和 DbgBoard 支持原版调试消息分流、单实例、长路径和 CEdit。原菜单 Board 入口仍使用 TinyPad。另测分段写入和折行颜色。临时盘默认日志选择分支尚无单独的实测记录。
- `a458ed98` Shell 和 Terminal 使用原路径互相启动。保留无参数串口设置，支持 Shell 脚本目录、配置文件优先级、TCC 编译和 C 解释执行。宿主测试涵盖 70,000 个目录项和 4,095 字节路径。另验原有 CMD、Shell 编辑、标准输入及 TinyCC 命令行。
- `628efeb8` RunOD 先查询 SYS 下的程序，仅在未找到时尝试旧短路径，支持引号后紧接参数。选取程序和旧版另存为回退均通过。

同一版内核的 QEMU 批量回归通过 22/22 个专项，覆盖选入本轮的 42/42 个路径。系统组新增 5/35 项，固定路径有主操作记录的目标从 37/243 增至 42/243。路径和分母见[验收表](PORTING-SCORE.md#固定路径操作验收)。原版安装检查仍为 241/243，桌面目标 36/36。固定验收表维持 36/50。

## 1394. 四核图形缓冲回收与原路径操作验收

- `6947d23a` 窗口、画布和全屏缓冲缩小时，每张页表至多发送一轮失效请求。四核回归覆盖 256 MiB 和 1,088 MiB 下的部分确认、恢复和重映射。4K 表面实测 48 次跨核中断。Gears 在 512、1,088、5,121 MiB 下进入 4K 全屏并返回窗口。高内存回归和四核启动通过。[测量范围](DISPLAY-PERFORMANCE.md#释放窗口和全屏缓冲区的跨核开销)。
- `7b550da4` 解决 C-- 下载器测试中鼠标遮住文件夹选择器标题的问题，原有识别条件不变。本地完成下载、取消与后续用例。远端 `42bd042` 记录为 810/811。
- `e76cd11d` SEARCHAP 可独立绑定 /kolibrios，@OPEN 按调用者工作目录解析路径。使用原版关联表启动 CEdit，回读 C 和汇编源码。强制选择程序仍使用 FILES.BIN。
- `10050dee` DocPack 支持九份内置英文文档、离线 FASM 手册与原路径编辑器，测试覆盖 CEdit 320 KiB、Quark 512 KiB 和超限拒绝。CropFlat 的原版路径同步调整桌面与输出区域，旧 .BIN 路径保留原行为。

安装产物核对为 241/243，快捷方式 36/36。同一版内核的批量复验覆盖 44 项，另一个专项覆盖 2 项，共 24 个专项通过。固定路径的指定操作记录由 42 项增加至 46 项，系统组由 5/35 增至 9/35。应用的全路径验收项仍待验证，固定抽样维持 36/50。[逐项验收及 CSV 导出](PORTING-SCORE.md#导出可核查的明细)可分别查询测试脚本和未通过的检查。

## 1395. YMM 上下文、AVX2 输出和六个原路径系统工具

- `6c96c5cf` 主核和辅助核心启用相同的 832 字节 XSAVE 布局。两核及四核下验证新线程初始状态、两组 512 字节寄存器数据、跨核切换和重映射。旧 CPU 继续使用 FXSAVE64。
- `6de4596c` KTCC、libtcc 及安装源码根据 CPUID 和 XCR0 查询 AVX 系列和 x86-64-v3。限制 CPUID 叶数、AVX2 和仅 AVX 三种配置通过。生成器检查、原版 FreeType 分派、客机连续自编译、C-- 与 Pascal 编译、31 个原子操作用例及 C 多线程回归通过。
- `17cce492` 和 `6af45e73` 新增 AVX2 原生输出及 VMODE 的 F11 帧计数。16 组逐字节比对、环形记录覆盖、旧版回退及四核 4K Gears 的三种内存配置通过。VMODE 实际窗口在缩放时计数为零，F6 切换为 1:1 后，支持 AVX2 的客机在本轮快照中有 1 帧执行过宽向量输出，关闭 AVX2 时为 0。模拟 3E91 的 4K 桌面、USB 拖动和 DP 左右声道回归通过。NEC8 真机待验项和两个失败项保持原状态。[计时及适用范围](DISPLAY-PERFORMANCE.md#原生分辨率下的-avx2-输出)。
- `dbb4775b` LAUNCHER 和 LOADDRV 使用原版路径读取自动启动列表并加载服务，核对返回 42、2,029 字节长参数、卸载与重载。驱动路径仍需符合内核服务目录和命名规则。
- `db5f2f7c` MAGNIFY 核对 1,200 个采样像素。MOUSEMUL 读取 NumLock 和实际步长，MouseCfg 能识别监听键盘锁事件的驻留实例并停止它。
- `c57489a3` CPU 和 TINFO 处理完整的进程、线程标识及周期。13 线程测试中周期数从 1,942,421,000 增至 4,605,406,000。槽位 29 被复用后仍识别旧线程退出。另测过滤、进程终止、启动程序、调用 END 取消与确认，确认后 QEMU 再次报告内核启动成功。终止操作面向整个进程。

本轮按分组复验。AVX2 版本的开发工具 26/26，文件及模拟器 11/11。添加 VMODE 统计后的版本复验本表已列入的系统工具 15/15。三个分组共 27 个专项通过，原路径指定操作记录从 46/243 增至 52/243。安装 241/243、快捷方式 36/36。KTCC 130 个入口清单逐字节复核一致，逐入口正常及错误返回仍未全部完成对照。固定验收表保持 36/50。

## 1396. Intel SNA 的 CPU 检测、4K 混色块合成和四个系统工具

- `30a4e8a8` 为 KTCC 和 libtcc 加入三字节固定指令编码和 SDK 的 `cpuid.h`。客机用 KTCC 编译原版 Intel-2D 的 `sna_cpu_detect`，同一份产物在三种 QEMU 配置下分别选择 SSE2、AVX 和 AVX2。检查基础和扩展叶、子叶、越界返回、宏参数只求值一次、指令字节及非法操作数。生成器复核和客机连续自举通过，两代客机编译器的 1,000,328 字节完全相同。该专项只使用原版 CPU 检测函数，不代表移植了完整 SNA 驱动。
- `01229523` 对稳定窗口的混色块先核对位移后的源像素。3817×997 纹理在首次右移 5、下移 3 时，读取旧画布的块数从 29,875 降到 364。反向左移 7、上移 5 时读取 724 块。每步核对全部客户区像素。参见[位移与失效范围](DISPLAY-PERFORMANCE.md#变速反向和局部内容更新)。
- `c83e2d64` 为客户区增加 AVX2 行比较和首轮颜色分类，保留 SSE2 与短行处理。核对 5 个冷启动描述、55 个完整块行、保留和复制位图、行尾填充与 5 个 YMM 寄存器。`f8c6bdaa` 修复隔离时钟测试未定义新计数标志的问题，检查连续 60 次放行的重置行为。
- `ee25c04f` 在四核 QEMU 的 Coffee Lake 面板测试中分别走 SSE2 和 AVX2。BGRX、RGBX 每种格式各验 65,536 种差异掩码，补计 AVX2 比较与翻页流式写入，核对 4K 拖动、松开恢复、35 次翻页确认及 12 次局部复制。音频证据限于模拟寄存器和 QEMU HDA 输出。
- `6c2bffe0` 与 `167b43dc` 补齐 CALENDAR 月份列表、快捷键和时钟局部刷新，COLRDIAL 的 C 实现兼容原版 68 字节命名共享区。用 64 位调用方验证选色和取消，覆盖标准命名的调色板模式。
- `02d4b275` 为 MYKEY 增加原路径配置、编辑、导出、重载和全局热键。导出会重写 INI，不能保留注释。无法用 CP866 或原版键码表示的配置可用原生格式保存。`cb001067` 和 `0528b872` 为 ZKEY 增加实时布局、指示灯和 SCAN 切换。ASCII 按钮恢复本地布局文字，保留 Unicode。独立进程接收德语和俄语按键，验证 SCAN 模式保留扩展码和修饰键且不送文字。

在同一版内核上集中通过 29 个专项，覆盖开发工具 26、文件工具 8、模拟器 3、系统工具 19 个原路径。增加 SCAN 切换后另行重跑四个新增程序及 Tinypad 的虚拟键盘与 USB 混合输入。最终开发 FAT32 盘核对 241/243 个原路径和 36/36 个快捷方式。KTCC 130 个命名接口清单无变化，行为仍需逐项验收。原路径操作覆盖从 52/243 升至 56/243。固定验收表按远端 `8b19470` 的完整日志复算为 36/50。NEC8 真机项目未新增通过记录。

## 1397. 五个系统工具的原路径验收和 DP 帧格式切换

- `4ad15b4e` 为 APM 补充逐盘待机、唤醒、序列号和容量。低于一分钟的电池剩余时间按秒显示。QEMU 分别记录 SATA 和 IDE 的缓存刷新、待机和恢复命令。
- `cb054ee8` 在 END 勾选自动保存后调用 RDSAVE 的隐藏模式。关机前写入配置指定的外部 FAT32 文件，测试逐字节核对 2880 个扇区。无 RAM 盘时保存失败会阻止重启。系统尚无整机待机和单独重载内核的接口。
- `8f7f4c25` 为 ESkin 和 SkinCfg 增加原路径 SYSTEM.INI 支持。SkinCfg 能单独加载、应用和导出 DTP。验证 KPCK 皮肤、KIV 壁纸、配置写回和冷启动，保留旧路径的配置兼容性。
- `686224dd` 在链路速率与通道数不变时复核实际 DDI 和接收端的增强帧格式。测试覆盖两种切换顺序、连续两轮单侧变化、播放中往返切换、模拟输出保留和训练写入计数。详见[数字音频](NEC8-AUDIO.md#同一速率下切换增强帧格式)。

本地以 fasm2 构建，QEMU 集中运行 31/31 个原路径专项，61/61 个选定路径通过。相对原版的操作覆盖从 56/243 增至 61/243，其中系统工具从 19/35 增至 24/35。另核对 241/243 个安装产物、36/36 个快捷方式和 130/130 个 KTCC 命名入口。最终驱动通过 Coffee Lake 专项、21 个 VMODE 宿主用例和两组 HDA 播放测试。没有新的真机结果。

[验收表](PORTING-SCORE.md)按远端 `2560e70` 完整日志复算为 36/50。该轮 814/814 项通过。按当前原路径与同名检查的对应关系，其中 15 个路径具备全部对应检查，46 个缺少至少一项检查，另 182 个尚无本表定义的专项。CSV 导出保留日志版本，方便复算较新的提交。

## 1398. KTCC 向量指令、缩放输出和八个原路径的操作验收

- `e9493264` 扩展 KTCC 内联汇编，支持 XMM0 至 XMM15 和更多打包整数指令。265 条指令共 1377 字节与 fasm2 逐字节一致，拒绝 10 个非法用例。原版 FFmpeg Snow 的 SSE2 水平变换在 12 种宽度下与 Clang 编译的同一函数结果和工作区一致。宽度 128 时标量版与 SSE2 版有两个样本舍入不同，宿主独立复现。尚未覆盖完整 AVX 指令集或自动向量化。
- `14ee5549` 在缩放输出中用 AVX2 一次比较四对像素，加速水平两倍放大。1024×768 静止画面的比较循环从 393216 次减至 98304 次，无写回。4K 测试在 BGRX 和 RGBX 下各核对 737280 个复制列，另测 VMODE 切换和禁用 AVX2 的回退。计数仅反映循环次数，真机帧时间仍待测。
- `87d8f24b` 恢复 GMON 连续负载、校验计数和 TSC 显示，验证单批 8192 次及停止操作。QEMU 缺少对应的主板温度传感器。`36c8d0b4` 为 HDD_INFO 的 IDENTIFY 和 SMART 报告分别保存路径，用 OPENDIAL 验证长 UTF-8 文件名、读写、取消和校验失败后的恢复。
- `b977ca73` 让桌面启动、SETUP 和 @SS 优先读取 /SYS/SETTINGS/SYSTEM.INI，仅文件不存在时回退到旧路径。验证 65536 字节配置保存和冷启动，65537 字节拒绝且两份文件不变。等待一分钟后由原版路径启动 SPIRAL，再用 USB 输入唤醒。
- `38f45fd8` 统一外观、鼠标、壁纸和 Eolite 的配置路径与大小限制。移除短路径别名后从原路径运行 EOLITE、APPEARANCE、MOUSECFG、KIV，核对双击延迟、屏保时间、壁纸平铺、图标和字体设置。冷启动后复核写入值，保留无关配置段和旧路径文件。

使用 fasm2 构建，本地两批 QEMU 分别通过 33 个专项的 65 个路径和 1 个专项的 4 个路径。逐行核对导出的 CSV，原路径指定操作覆盖从 61/243 增至 69/243，其中系统工具 28/35。开发用 FAT32 盘复验 241/243 个路径、506 份应用产物和 36/36 个快捷方式。最近完整的远端记录为 `36bcf63` 的 816/816 个检查，固定验收仍为 36/50。详见[验收计分表](PORTING-SCORE.md)。

## 1399. 原版系统目录 35 个路径都有实际操作记录

- `3786ad3d` 增加进程操作 93。创建者可为整数键共享区发布一个唯一名称，其他进程通过原版名称或整数键都只能读取。两种查询共用同一地址、页和进程引用，线程引用仍逐次释放。四核原生探针覆盖名称冲突、无效名、非创建者、线程持有期间关闭进程引用、只读写入故障及复用槽位后的名称清理。
- `2b420e6c` 为 KTCC 的 `kolibri.h` 增加创建、读取、命名与关闭共享区的 C 接口。两份独立编译的 C 程序在 192 MiB 和 5121 MiB 客机中使用 64 位高位键共享 3840×2160 缓冲区。核对精确大小、指针、页回收、低内存分配回滚和大内存客机两次 1 GiB 分配的最后一页。
- `26377bfd`、`af3ed001` 为 @RESHARE 发布原版 36 字节 RESHARE_META 和四个名称。两种接口共用 731483 字节图像。优先读取 /SYS/ICONS32.PNG 和 /SYS/ICONS18.PNG，保留直通 Alpha。支持原版 32×4192、18×1350 两种图集规格，其余尺寸、文件缺失或 CRC 错误回退到内置 PNG。系统配色更新后从 ICONS18 原图重新生成 ICONS18W。测试在同一映射上检查配色前后全部字节。
- `ef3bcfde`、`35663e5f` 恢复 Notify 3 的无参数帮助、图标、分散标记和多行文字。AMDtemp 可指定传感器服务、切换节点、通过 OPENDIAL 保存。模拟传感器下核对负温度、自动及手工 Graph 导出，不作为 NEC8 温度证据。
- `b41b24d3`、`bacb20b5` 为 @DOCKY 增加 16 个宽字段的导入和保留快捷方式的独立停用。@ICON 可常驻接收原版 IPCCreateIcon 格式。验证无效报文、重复实例、首次保存、重启和 4095 字节参数。默认启动列表未启用 @ICON 常驻服务。原版 AUTORUN.DAT 使用的常驻启动项为 `/SYS/@ICON "" 0`。传入 `ini` 仍执行一次重载并退出。
- `f779ee65` 修正任务栏启动程序时向新窗口发送失焦的问题。在启动或重载时检测到 /SYS/SETTINGS/MENU.DAT 与 /SYS/@MENU 就启用原版可配置菜单。显式自定义启动器优先。缺少这两项时保留内置菜单。@MENU 识别六个十六进制参数、从 /SYS 解析相对目标，启动失败的现有文件交给 @OPEN。核对顶部及底部停靠、键盘开关、点击、子菜单、缺失程序后重试、带空格的程序和非 ASCII 文档路径。

在同一版内核上集中通过 37/37 个专项，覆盖 76/243 个原路径，新增系统目录的最后 7 个。图集读取改动后另外重跑共享服务、损坏图集、主题刷新、查看器、KIV PNG 及 zSea，均通过。最近完整远端记录为 `8ee8cc5` 的 820/820 个检查，固定验收保持 36/50。各路径只覆盖[表中列出的操作](PORTING-SCORE.md)。

## 1400. 原路径操作记录增至 81 项，验证两种 4K 水平缩放

- `5d421bd7` 将 DIFF 的两侧文件和行表改成按需分配。每侧最多 64 MiB、1,048,576 行，受可用内存限制。重读失败保留之前的两侧内容。通过第 10001 行定位和滚动高亮测试。
- `f9dafc3c` 支持 CLIPVIEW 用 Ctrl+C 恢复历史条目的类型、编码和内容。验证原路径 HEED、TINYPAD、CEDIT 及原始数据查看。K64 没有原版剪贴板全局锁，未提供 Reset lock。
- `f15be177`、`f74a8e9e` 验证 APP_PLUS 等待 SEARCHAP 挂载、SYSPANEL 传递参数、BARSCFG 保存后重载。原版 /SYS/SETTINGS/TASKBAR.INI 可写时同步更新，只读时提示，同时保留 /SETTINGS/TASKBAR.INI 供恢复默认值。
- `b596e68e` 使用 AVX2 合并两组非整数放大采样。在四核 QEMU 中对比独立整帧渲染，3840 BGRX 和 2880 RGBX 的完整分组分别覆盖 1,382,400 和 1,032,192 个像素。修正测试计数器入口和测试图案残留后，intel-cfl 通过，gop-avx2 另行通过。[采样循环次数](DISPLAY-PERFORMANCE.md)只反映局部工作量，NEC8 的实际帧间隔和延迟仍缺测量。

新增 2 个专项在新版内核通过，与上轮 37 个专项按原路径去重得到 81/243。通过 QEMU 开发盘复核 241 个程序文件及 36 个快捷方式。用 `tools/porting-score.py --compare-paths` 分别对照 `17897664`、`228f696f` 的 CSV，新增 12 项和 5 项，均未移除记录。固定验收保持 36/50，实机两项失败和五项待验不变。对应的测试脚本、分组和统计见[验收计分表](PORTING-SCORE.md)。

## 1401. 4K 截图与剪贴板，六个原路径的操作复验

- `b6c1084a` 增加系统操作 223。快照所有者可以把指定矩形或整图以 28 字节头和 BGR24 像素直接写入剪贴板。内核复用单行缓冲，按需分配链页。失败时释放已分配的页，保留快照及历史版本。图像上限由 8 MiB 调至 64 MiB，其他类型仍为 8 MiB。
- `18b52981` 更新 C-- 和 KTCC 绑定。KTCC 通过 10 条客机命令，包括核对 8,294,400 个像素、跨页矩形、单像素、非所有者、内存不足回滚以及进程退出后整图读写。通过四核原生探针、KTCC 宿主生成器复核、27 个上游示例和 C-- 客机编译。详见[测试说明](TESTING.md)。
- `a0b5baa3` 提高 ANIMAGE 和 IconEdit 可读入的图像大小，按原图跨度裁取目标范围。ANIMAGE 的编辑画布大小限制仍保留。两款编辑器的既有回归均通过。完整 4K 逐像素对照使用 KTCC 客户端，尚未逐像素验证两个编辑器的 4K 粘贴结果。
- `8f57b4c5`、`97fe45cc` 恢复 SCRSHOOT 的 DIRECT。预览上点击两个角选取范围，Ctrl+C 复制，F2 保存 BMP，F6 取消选区。EASYSHOT 在设置关闭时用 Ctrl+C 复制，回车保存 PNG。交互启动时优先使用已挂载的 /tmp0/1。
- `4ff7320f`、`97187afb` 支持原版 LMENU 共享区和菜单选择回写，NOTES 保留 CRLF 和 CP866，支持整行移动及 F5 重载。写入前比对打开时的内容可以发现已经落盘的外部编辑，两个进程同时通过检查仍有覆盖风险。
- `2f224e17` 打通 KFM2 定位、SEARCH 递归搜索和结果返回。通过两次启动核对改名、保留其他目录同名文件及复制内容。`-d` 和 `-v1` 只核对宿主转发，客机删除和移动仍待复验。
- `04963516` 修复 Shell 切换到 /SYS/SHELL 后的进程名断言，按进程管理器当前列位置核对 Console 和退出后的清理。完整 check-console 本地通过。`7a9810e9` 让录音测试在原超时内重读写入中的 FAT 快照，保留对录音结果的严格判断。AC’97 和三种 HDA 设备模型均通过。`d6dd3d29` 将桌面分组的 CI 上限调至 105 分钟，之前两轮第 1 组在 75 分钟时被取消。

本轮同一版内核的 3 个新专项验证 6 个原路径。与前 39 个专项合计 87/243，新增 6 项，移除 0 项。固定验收 36/50。最近复算的完整远端记录为 `17897664` 的 845/846，本地修复仍需通过后续远端检查。未制作真机镜像，NEC8 实机证据不变。

## 1402. 直接编译原版 C 源码、4K 缩小输出和七个应用路径

> 下表记录第 1402 轮时的状态。第 1407 轮复查时，五例均已恢复原版 C，详见本节后的复查表。

原版以本地 KolibriOS 提交 `8d5545ae78b17a01ba5580f8ea35e7a8e899e357` 为准。移植 C 程序时优先保留原始文件和头文件，将 64 位接口差异放到独立适配层。检查构建入口及实际使用的实现，区分启动汇编、生成的汇编和用汇编重写的主逻辑。

| 原版 C 目标 | 当前状态 | 核对依据 |
| --- | --- | --- |
| programs/other/PasswordGen | 已恢复原 C | `3562cefc`，客机直接编译及分步链接结果逐字节一致，两个版本均实际生成指定字符集的文本 |
| programs/other/graph/branches/tcc_current | 已恢复原 C | `57e2f493`，三个 C 文件各自编译和一次链接均通过，两个客机产物与安装版各核对 54 个采样点 |
| programs/games/2048 | 尚为手写汇编 | 原版 Tupfile.lua 编译 main.c 和另外七个 C 单元，64 位逻辑在 user/2048 |
| programs/games/flpybird | 尚为手写汇编 | 原版 TCC 编译 flpybird.c，64 位逻辑在 user/flpybird |
| programs/games/foxhunt | 尚为手写汇编 | 原版 GCC 编译 foxhunt.c 并配有启动汇编，64 位逻辑在 user/foxhunt，属于 243 个固定路径之外的程序 |

本表只列已经确认的五个主逻辑重写案例。原版 `programs/other/graph/graph` 由 C++ 和汇编组成，另装到 `/SYS/GRAPH`，现有实现保持原状。上述两个已恢复程序的 6 个文件都有原版摘要校验。完整原版源码和带适配层的成品分别运行，见[编译与复验](TESTING.md#直接编译原版-passwordgen-和-graph)。

- `4d955d2c` 修正 KTCC 单体运行库与应用同时提供字符分类函数时的符号冲突，内部数值转换和扫描仍使用 C 区域设置。覆盖自定义分类函数、静态库、弱符号、175 个 libc 符号、标准流、选项错误和客机自举。两代自举编译器均为 1,005,496 字节，重建的 XD Pascal 和 C-- 分别编译运行原版 Hello 和 Base64 编码器。
- `4998f986` 在 4K Safe Area 的一次整帧更新中直接输出 6,718,464 个缩小后的像素。桌面原生分辨率下的 4K 拖动另测。GOP 的 51 条检查、模拟 Coffee Lake 的合成、输出和 DP 音频回归均通过。没有新增 NEC8 真机证据。
- `09fbeb74` 支持图像编辑器间的选区裁剪、剪贴板历史和跨程序粘贴。画布单边上限 4096，总计 2,097,152 像素，大尺寸图像仍可选择局部。四份 BMP 和 PNG 全像素一致。`51650d5d` 与 `f62e892b` 分别恢复取色及桌面背景设置、PIXIE 的 APP.INI 配置和原版 AC97snd 路径。
- 上轮 `25a8a9f6` 的远端检查通过 853/855。`0461c22e` 和 `4cb774ae` 修正 C-- 共享图标主题色以及 Blocks 在 Eolite 中选择模型的操作。本地两项通过，远端需按新提交核对。

新增四个专项，七个程序。在原路径完成指定操作的本地累计记录由 87/243 增至 94/243，移除 0 项。固定验收仍为 36/50。未制作真机镜像。

## 1407. 复查原版 C 程序和系统内编译

第 1402 轮确认的五例主逻辑汇编重写均已恢复为原版 C。以下五个程序都可以在开发盘内用 KTCC 重新编译。安装版仍保留汇编入口和编译生成的文件。复查范围限于此前确认的五例。

| 程序 | 恢复原版 C 的提交 | 开发盘参数文件 |
| --- | --- | --- |
| PasswordGen | `3562cefc` | `passwordgen.rsp` |
| Graph 的 tcc_current 分支 | `57e2f493` | `graph.rsp` |
| 2048 | `96766c51` | `2048.rsp` |
| Floppy Bird | `17337336` | `flpybird.rsp` |
| FoxHunt | `685bdb94` | `foxhunt.rsp` |

本轮 KTCC 和 libtcc 支持 `-include`。Backy 直接编译原版文件，独立适配头提供 64 位接口。TinyPy 和 Shell 通过各自的 C 入口包含原版源码。三者的预装版保留。两次客机自举生成的 KTCC 均为 1,009,416 字节，内容相同。由第二代 KTCC 构建的 XD Pascal 和 C-- 分别运行原版 Hello 和 Base64 编码器。

[编译与复验](TESTING.md#在系统内用一条命令编译原版-c-项目)列出 16 个可在系统内重建的项目。[计分表](PORTING-SCORE.md#原版-c-源码直接编译)单独跟踪原版文件数。原路径操作记录保持 100/243。

## 1408. 原版归档工具、压缩库和有线网络

KTCC 增加 64 位文件类型和 `utime`，测试覆盖 2040 年闰日及 2107 年时间戳。两次自举生成的 KTCC 均为 1,010,968 字节，内容一致。开发盘上的 [18 个原版 C 项目](TESTING.md#在系统内用一条命令编译原版-c-项目)能在客机生成 19 个程序。本轮新增 TinyCC 原版归档工具、MiniZip 和 MiniUnz。单独重建 zlib 的 15 个 C 文件，核对全部 65 个导出和静态库内容。

原生比例下的 AVX2 翻页循环每次传送 128 字节，以 16 字节写入处理非对齐边界。模拟测试按实际写入字节统计。通过 48 组向量写入测试，并复验 Coffee Lake 模拟翻页和 GOP 输出。尚无新增 NEC8 真机帧率、拖动延迟或 DP 音频结果。

NetStat 从原路径启动 NetCfg。QEMU 使用 NEC8 配置验证开机 DHCP、手动续租及网络通知。[固定路径操作记录](PORTING-SCORE.md#固定路径操作验收)增加到 103/243。

## 1409. 客机重建原版 Small-C、Tiny Impdef 和 UnImg

KTCC 修正旧式 C 前向调用被误判为函数重定义的问题，增加按需启用的 `-fimplicit-long`。两代客机编译器均为 1,011,096 字节，内容相同。原版 x86-64 的 79 个 C 测试和 13 个预处理测试通过。

[开发盘](TESTING.md#在系统内用一条命令编译原版-c-项目)可编译 21 个原版 C 项目，得到 22 个原生程序。Small-C 在 64 位客机中产生 i386 汇编，客机和宿主机 fasm2 对 5 个输入的输出逐字节一致。Tiny Impdef 从原版 libpng16.dll 提取 241 个名称。UnImg 解出的 C 源文件在客机中运行返回 42。三者的预装版本保留。

批量编译同时从项目清单和 FAT32 盘内快照复验。后者保留头文件名大小写，标准头目录只加载一次。固定路径操作记录仍为 103/243，综合验收仍为 36/50，本轮没有新增真机证据。

## 1410. 客机编译原版 AVRA、UnRTF 和 libpng

[开发盘](TESTING.md#在系统内用一条命令编译原版-c-项目)上的 KTCC 从 23 个项目编译 24 个程序。133 个 C 文件和 68 个头文件中，200 个与原版完全一致，Weather 只替换注释中的示例密钥。AVRA 和 UnRTF 的 64 位适配代码放在独立 C 文件和头文件中，保留增强版预装程序。AVRA 配套的 45 份原始芯片定义中，31 份能组装 RAMEND 示例，14 份仍缺原版设备表条目。

libpng 的 15 个原版 C 单元可在客机内重新归档，全部 453,692 字节与 SDK 一致。通过客机生成的 PNG 验证 IMG_TRANSFORM 的四点变换和 zSea 的原大显示。媒体组本轮复验 9/9 条路径，累计固定路径操作记录为 105/243。综合验收仍为 36/50，无新增 NEC8 真机测试。

## 1411. 原版 TinyCC 的 ELF64 自举和 i386 交叉编译

[开发盘](TESTING.md#在系统内用一条命令编译原版-c-项目)能从 26 个原版 C 项目编译 28 个程序。146 个 C 文件和 78 个头文件中，223 个逐字节相同，Weather 只替换示例密钥注释。原版 TinyCC 0.9.26 的 64 位适配层处理显式和隐式返回、RELA 加数和节表对齐。客机第三代编译器与第二代逐字节一致。原版和预装版各通过 79 项 C 测试和 13 项预处理测试。自编版生成 ELF，仍依赖 KTCC 完成原生链接。i386 ELF 未执行。

原版 TTE 的三份 C 文件和 Beat 的主程序、两个头文件均保留原始字节。实测编辑器保存的 CRLF 文件和节拍器重音交替。公共控制台入口从实际启动路径重新打开程序，兼容带空格的路径和缺少短名的安装。固定路径操作记录仍为 105/243，综合验收仍为 36/50。本轮没有新增 NEC8 真机证据。

## 1412. 用原版 C 编译 UnZip、QR Tool 和 IJG 工具

[开发盘](TESTING.md#在系统内用一条命令编译原版-c-项目)的 29 个项目在客机中编出 35 个独立程序。183 个 C 文件和 95 个头文件中，277 个与原版逐字节一致，Weather 保留注释脱敏。新增的七个程序都用原版 C，64 位适配层独立维护。UnZip 通过 23 条命令，QR Tool 验证双码识别、选择和剪贴板。独立的 libjpeg 6b 可在客机从 46 个 C 文件重新生成相同的静态库。五个命令行工具通过渐进编码、解码、旋转和注释测试。

UEFI、内存管理和块驱动对超过 92 MiB 的启动盘使用 36 MiB 首段加最多七个 16 MiB 尾段，沿用 BootInfo v1 的地址表。旧盘保持原分段方式。95 MiB 和 148 MiB 开发盘分别在 192 MiB 和 256 MiB 的 QEMU 客机上通过启动和桌面操作，RDsave 逐字节比对 99,614,720 字节。固定路径操作记录 105/243，综合验收 36/50。本轮未进行 NEC8 真机测试。

## 1413. 原版 TinyCC 直接链接和运行 K64 程序

原版 32 位应用依赖旧系统入口和库。x86-64 版沿用原版 C 前端、代码生成器、归档查找和重定位，在 [K64 适配层](../user/ktcc/tinycc/k64/link.h) 布局代码、数据和 BSS，接入 fasm2 启动段。第一代由预装 KTCC 生成，后续两代独立编译和链接。i386 交叉编译仍输出 ELF。[回归测试](../tests/stage2-desktop/check-ktcc-tinycc-suite.py) 对 79 个 C 用例分别验证原生运行和 ELF 链接，另有 13 个预处理用例。

开发盘加入 KPack 的原版 LZMA 编码器、Kobra 的消息分发逻辑、两个 SDL 示例和 Gears。KPack 验证三种压缩方法及桌面程序互读。Kobra 验证进程和线程组播、重试和退出清理。Gears 通过 TinyGL 软件渲染，未验证核显加速。复验命令见[客机源码编译](TESTING.md#在系统内用一条命令编译原版-c-项目)。

## 1414. 直接重编 EPEP、E80 和 SDK 参数文件

[EPEP](../tests/stage2-desktop/check-ktcc-epep.py) 保留原版报告程序和解析头文件。LP64 适配层补齐大于 4 GiB 的 PE32+ 字段。六份 COFF 报告及一份 fasm2 生成的 PE64 报告与预装版逐字节相同。[E80](../tests/stage2-desktop/check-ktcc-e80.py) 保留原版前端、按键表、ROM 和 Z80 核心，地址读取按 16 位回绕。两种编译器生成的 E80 均验证 48K 快照、6912 字节屏幕、按键和复位。预装版保留，重编版没有预装增强版的 F1 文件选择器。

自举版新增参数文件嵌套、按顺序强制包含头文件及 syscall 汇编支持。两个编译器的 IPC 队列头都占 8 字节并按 8 字节对齐。[原版输入校验](../tools/check-original-c.py) 覆盖 35 个项目，202 个 C 文件和 106 个头文件中 307 个与原版逐字节一致，Weather 仅脱敏一处注释。[批量编译](../tests/stage2-desktop/check-ktcc-recipes.py) 在预装 KTCC 下通过 42/42，在原版 TinyCC 自举版下通过 38/42。Clink、SCC、Kobra 和 Gears 仍需预装 KTCC。上述数字衡量编译覆盖，未新增 NEC8 实机验收项。

## 1415. 自举 TinyCC 编译全部 42 个 SDK 程序

[批量测试](../tests/stage2-desktop/check-ktcc-recipes.py) 取消四个例外，在预装 KTCC 和自举 TinyCC 下分别编译同一组 42 个程序。Clink 支持嵌套初始化中的同类型结构体变量。SCC 通过 `-fimplicit-long` 保留旧式调用返回的 64 位地址。编译器缺少 C11 原子操作时，Kobra 的传输层用带锁的 64 位递增指令发布消息。

Gears 复用 KTCC 的模块定义解析和绘图适配代码。在设置 ELF 符号可见性之前生成 K64 导入桩，避免首次调用 TinyGL 时跳入 ELF 过程链接表。测试从编译输出启动 Gears，验证旋转、帧率显示、全屏切换和退出。另测模块别名、序号、5 MiB BSS 和错误恢复。两代自举编译器产物逐字节相同，均为 406872 字节。原版 C 文件和头文件计数不变。

## 1416. 在客机编译 Lua 5.2、luac、FontConv 和 FunZip

[开发盘](TESTING.md#在系统内用一条命令编译原版-c-项目) 扩至 96 MiB。预装 KTCC 和自举 TinyCC 分别编译出 46 个独立程序，覆盖 37 个项目。238 个 C 文件和 130 个头文件中，367 个与原版逐字节一致，Weather 保留一处注释脱敏。

Lua 5.2.0 直接编译原版解释器、编译器和虚拟机源码。独立的 C 适配层把原先的 COFF 控制台和 32 位绘图接口接到 K64，使用 Lua 栈读取参数，避免原版回调越界。两个 luac 编出的 64 位字节码逐字节一致，分别交给另一套编译器生成的解释器执行。原版计算器在新生成的解释器中通过鼠标操作。预装桌面版继续保留独立控制台。

自举 TinyCC 通过原生浮点常量表示无穷大。十六进制浮点数按目标精度由 C 库解析，保留 x87 的完整指数范围和 64 位有效数。第二、三代编译器均为 407960 字节，逐字节一致。

C 运行库接受显式文本模式，保留文件内的 CRLF。FontConv 可以直接运行原版 C 文件，带缓冲的版本生成的两份字库也与预装版输出一致。FunZip 复用 UnZip 的三个原版 C 文件，支持普通 ZIP 首项与单段 gzip，增加标准输入和独占输出文件选项。固定路径验收仍为 105/243。本轮没有 NEC8 实机测试。

## 1417. 在客机编译原版 Expat、两个 XML 工具和 libogg

[Expat 2.1.0](../tests/stage2-desktop/check-ktcc-expat.py) 的解析器和示例保持原字节。外置 C 适配层将控制台的分段输入填满至一次读取请求的长度，遇到 Ctrl+D 才结束，文件输入保留二进制编码。两套编译器生成的 `elements` 和 `outline` 均通过 XML 层级、属性、多字节边界、UTF-16 和错误位置检查。

预装 KTCC 和自举 TinyCC 均编译出 48 个独立程序。38 个源码项目共含 245 个 C 文件和 143 个头文件，其中 387 个与原版逐字节一致，Weather 保留一处注释脱敏。固定路径验收仍为 105/243。本轮只用 QEMU 验证开发工具。

[libogg 1.3.5](../tests/stage2-desktop/check-ktcc-libogg.py) 采用原版构建脚本选用的定宽整数头。2 个 C 文件和 5 个头文件按库单独统计。原仓库未附 COPYING，开发盘补入同版 Homebrew 发行包的许可。预装静态库为 40410 字节，导出 71 个函数。两套编译器重建并交叉链接，验证合成数据包的分页、64 位位置和损坏恢复。加入以上项目后，私有 FAT32 开发测试盘为 97 MiB。

## 1418. 在客机重建 Vorbis 编解码库和五个示例

[库专项](../tests/stage2-desktop/check-ktcc-libvorbis.py) 用 KTCC 和自举 TinyCC 编译上游 libvorbis 1.3.7 的 22 个 C 单元，核对三个静态库的 78 个入口。宿主 Clang 与客机编译的原版库互读合成测试数据。源码比对另验 46 个头文件、构建文件及许可。常规构建仍用 fasm2 组装静态库。

[五个工具](../tests/stage2-desktop/check-ktcc-vorbis-tools.py) 保留上游 C 文件，通过外置入口接收输入和输出文件名。短首段的链式 Ogg 文件可使原版 libvorbisfile 在打开时跳过首段。适配层在这种情况下定位至第零帧，实测两个解码器都完整输出 22008 帧。两个编译器生成的定位测试各完成 5000 次检查。

私有 FAT32 开发盘为 104 MiB。两条编译路径均通过 53/53，覆盖 39 个源码项目的 250 个 C 文件和 143 个头文件。392 个与原版逐字节一致，Weather 保留一处注释脱敏。固定路径操作计数不变，本轮工具测试在 QEMU 中完成。

## 1419. KTCC 与 libtcc 支持 32 层头文件嵌套

原先编译器在处理嵌套头文件时会一直持有父文件的内核句柄。第九个文件即使存在也可能报找不到。`platform.c` 现在对前四个句柄使用流式读取，更深的输入读入编译器内存后即释放内核句柄。标准输入仍使用描述符零。

[头文件专项](../tests/stage2-desktop/check-ktcc-include.py) 在客机验证 32 层嵌套、超过两次词法缓冲区大小的末级文件、逐层返回、依赖清单和输入保护。Vorbis 核心库及编码器移除了对 `ogg/ogg.h` 的预加载。定位示例仍通过 `sys/types.h` 取得 `off_t`。安装版 KTCC 可再次自举，两次产物逐字节一致。

## 1420. 自举 TinyCC 生成原生 64 位共享模块

x86-64 TinyCC 的 `-shared` 复用安装版 KTCC 的 K64LIB03 写入器、重定位表、导出定义和多文件回滚逻辑。原版 TinyCC 的 C 文件和头文件保持不变。自编版可直接解析 `-L` 路径里的导入定义并链接只含数据的模块。`-nostdlib -shared` 保留 ELF64 ET_DYN 输出。

[共享库专项](../tests/stage2-desktop/check-ktcc-tinycc-shared.py) 在客机交叉运行两个编译器生成的客户端和模块，检查大于 32 位的初始值、静态指针、Unicode 依赖、子进程数据隔离、链接失败和输出重名。该功能面向原生 x86-64，i386 仍只生成交叉编译产物。

## 1421. 在客机重建 OpenJPEG 1.4.0

[OpenJPEG 专项](../tests/stage2-desktop/check-ktcc-openjpeg.py) 在 KTCC 和自举 TinyCC 中重建 JPEG 2000 库，核对 21 个入口。原版 46 份文件按字节保留。原 `j2k_lib.c` 中取得时间的调用已被注释，`lrintf.c` 中没有有效实现。客机静态库使用 17 个原版 C 单元、独立时钟适配及数学库舍入函数。四种客机链接组合与宿主参考编译互读 12 份 J2K 和 JP2 数据。

[OPJLUTS](../tests/stage2-desktop/check-ktcc-opjluts.py) 从原版 C 生成 7 张 Tier-1 表，共 2048 项。控制台与文件输出均和原版 9977 字节的头文件相同。两个编译器交换生成的头文件后重编 `t1.c`，所得 ELF64 对象与各自使用原版头文件的结果逐字节相同。

预装 KTCC 和自举 TinyCC 各编译 54 个程序。40 个源码项目共包含 251 个 C 文件和 143 个头文件，其中 393 个与原版一致，Weather 仍只处理一处注释。私有开发盘为 104 MiB。此轮工具验收使用 QEMU。

## 1422. 自编版 TinyCC 支持原生程序的节边界和回调数组

安装版和自编版共用 C 启动回调。自编版识别 ELF64 回调节和显式放入相应节的 C 函数指针，保留原版解析器。初始化按数字优先级执行，退出时先执行用户的 `atexit`，再逆序执行清理回调。`_Exit` 跳过清理。引用数组起始符号的程序可自行遍历该数组。

[客机回归](../tests/stage2-desktop/check-ktcc-tinycc-shared.py) 还检查自编版的 `__start_hooks` 与 `__stop_hooks`、递归 main、混合手工遍历、错误优先级保护和 3 MiB BSS 分段布局。45 条命令中包含上一轮的共享库用例。

## 1423. 原版 jbig2dec 0.11 图像解码器

[库专项](../tests/stage2-desktop/check-ktcc-libjbig2dec.py) 在 KTCC 和自举 TinyCC 中分别编译原版 16 个 C 单元并交叉链接，核对 24 个公开入口。40 份原始文件按字节保留，独立头文件选择适用于 64 位的类型。同版原发行包的 LICENSE 和 COPYING 随源码提供，见 [来源和校验值](../user/ktcc/README.md#build-and-test-jbig2dec-011)。测试使用合成的 MMR 数据，28 页全部与参考位图一致。

[命令行专项](../tests/stage2-desktop/check-ktcc-jbig2dec.py) 用两套编译器构建并执行原版 `jbig2dec.c` 和 `sha1.c`。独立 C 适配提供选项解析、PNG 黑白转换与文件写入检查。多页 PBM 按顺序写入同一个文件。多页 PNG 返回失败并删除本次新建的输出。原版 `--dump` 尚无实现。

预装 KTCC 和自举 TinyCC 各编译 55 个程序。41 个源码项目共包含 253 个 C 文件和 143 个头文件，其中 395 个与原版一致，Weather 仍只处理一处注释。验证在 QEMU 私有开发盘完成。

## 1424. 补齐原版 BIOS 引导文件的安装路径

原版发行脚本中 243 条固定安装路径全部映射，含 241 条原生应用路径和 2 条 BIOS 引导路径。[引导文件](../boot/legacy/README.md)以 fasm2 装配原版六个源文件，安装 MTLDR、MTLD_F32 和配套 BOOT_F32.BIN。原生应用头检查仍覆盖原有 241 条路径。

[引导专项](../tests/stage2-desktop/check-legacy-loaders.py)从开发盘原路径读取两个加载器。QEMU 分别从 MTLDR 的固定入口和 FAT32 扇区启动，核对跨非连续簇的 KERNEL.MNT 内容、KL 标识和加载参数。该专项使用小型测试内核，未验证 NTFS、原版完整系统或真机 BIOS。KolibriOS64 的启动仍使用 UEFI。

## 1425. 自举 TinyCC 的构造与析构函数

客机 64 位 TinyCC 复用 KTCC 的 [C 属性处理](../user/ktcc/callbacks.c)，保留上游源码文件。支持按优先级排序的构造、析构属性和双下划线拼写。[工具链专项](../tests/stage2-desktop/check-ktcc-tinycc-shared.py)覆盖声明继承、ELF64 节和重定位、两代编译器交叉链接及退出流程。

## 1426. 从原版 C++ 构建 PE2KOS

[PE2KOS](../user/pe2kos/README.md) 保留 `contrib/sdk/sources/pe2kos/pe2kos.cpp`，用 C++ 适配 64 位环境。原版双参数和路径预留格式支持零基址 PE32。新增的 PE32+ 模式处理使用 K64 ABI、固定基址 0x100400000 的静态输入。安装到 `/SYS/DEVELOP/PE2KOS` 和 `/PROGRAMS/PE2KOS.BIN`。[客机专项](../tests/stage2-desktop/check-pe2kos.py)通过 32 条命令，含两个转换产物的实际运行。

## 1427. 客机原生 AS 与 LD

在 [KTCC 的 C 驱动](../user/ktcc/main.c)中提供独立的 AS 和 LD 模式，安装到
`/SYS/DEVELOP/AS`、`/SYS/DEVELOP/LD` 和 `/SYS/DEVELOP/LD-NEW`。
复用 KTCC 的 x86-64 汇编器和链接器，兼容部分 GNU 参数，GNU binutils 本体仍未移植。
[客机专项](../tests/stage2-desktop/check-ktcc-binutils.py)覆盖 36 条命令，包括 ELF64
目标文件、归档与分组、链接脚本子集、K64 动态库、失败保护和从 C 重编两个工具后生成并执行程序。

## 1428. 按安装入口核对源语言

[语言核查](PORT-LANGUAGES.md)分别记录固定目标、额外安装项和 41 个原版 C 源码项目。FONTCONV 的参数转换恢复直接编译原版 C。MINIUNZ 的列表与提取调度从原 C 编译，保留共享 UNZ 归档引擎。CI 增加静态输入和入口检查。

## 1429. 恢复工具原语言并预装原版编译器

[T2FASM](../user/t2fasm/README.md) 直接编译 C++ 源码的临时修订版。
[SPEDUMP](../tools/gen-spedump.py) 以原版文件结构为基础用 XD Pascal 编译。
[SPEDUMP 客机专项](../tests/stage2-desktop/check-spedump-pascal.py)核对预装载荷和两种 Pascal 编译路径。
[KTCC 生成器](../tools/gen-ktcc.py) 的 `--tool-clients-only` 可单独更新 TinyCC、i386 交叉编译器、OPJLUTS、Tiny Libmaker 和 Tiny Impdef。

|新增路径|本轮检查|
|---|---|
|`/SYS/DEVELOP/TINYCC`、`/SYS/DEVELOP/TCC-I386`|82 条命令。预装和客机重编的编译器分别产生一致的 ELF64、ELF32 样本。第二、三代 x86-64 编译器逐字节一致|
|`/SYS/DEVELOP/TINY_LIBMAKER`|24 条命令。验证 GNU 长文件名、扩展节索引、链接、错误回滚及输入别名保护|
|`/SYS/DEVELOP/OPJLUTS`|26 条命令。生成 7 张表的 2,048 个值，用产物编译原版 OpenJPEG 消费代码|
|`/KOLIBRIOS/DEVELOP/UTILS/SPEDUMP`、`/KOLIBRIOS/DEVELOP/SQLITE3/SQLITE3`|原版发布脚本中两项显式路径已补齐，客机按原路径启动。SQLite 使用现有的精简 C 控制台|

[开发目录文件核对](../tools/compare-program-paths.py)包含原版 C-- 子模块 `4aeaee3386dac12fc4ef57ad531b632890df5425` 的 c--.ini 和 manual_c--.htm，以及 Oberon-07 子模块 `07f0da001b2c509928456de5dca4bfc601aa16d0` 的 CC.txt、KOSLib.txt、x86.txt 和 Oberon07.Report_2016_05_03.pdf。原样保留 32 位参考资料，K64 的目标参数见各自 SDK 说明。此处未给现有 C-- 编译器增加读取 INI 的功能。

[SDK 运行核对](../tests/stage2-desktop/ktcc-sdk-calls.c)按原版定义逐项记录 4 个库的 36 个导出调用。只有客户程序整体通过断言才计入调用记录。检查涉及解析本地地址、可写与只读配置、字形与像素缓冲、图片编解码和变换。drawText 检查缓冲内容和边界，img_draw 检查函数返回后源数据不变，未做屏幕截取对照。

## 1430. 在原版路径接入 SPHINX C++ 和自举版 XD Pascal

[SPHINX](../user/cmm_compiler/README.md) 从原版锁定子模块 `4aeaee3386dac12fc4ef57ad531b632890df5425` 引入 20 个 C++ 文件和 14 个头文件。39 个上游文件逐一与 Git 对象核对。LLVM 18 生成 ELF64，KTCC 链接 K64 运行库，fasm2 装配双后端入口。新构建的 KTCC 重生成两个 include 文件，逐字节一致。原版路径的 [13 条命令](../tests/stage2-desktop/check-sphinx.py)和[开发工具 10 条命令](../tests/stage2-desktop/check-develop-paths.py)通过。

* K64 默认输出仍用 C 前端和 KTCC。指定 B32、MEOS、COFF 后，x86-64 进程调用原版 C++ 编译器交叉编译。原版编译器尚无直接生成 x86-64 的后端。
* 编译器内部的延迟变量引用保留 64 位指针。COFF 符号固定为 18 字节，重定位项固定为 10 字节。长变量名及两处 .bss 重定位通过独立解析。测试还覆盖包含路径、源文件和头文件保护、语法错误与错误输出路径。

[XD Pascal](../user/xdpk/README.md) 两个原版入口均使用 Pascal 自举产物。安装路径匹配处理数字卷号，原生运行库与原版 i386 单元分开。额外的 `/PROGRAMS/XDPK.BIN` 保留 KTCC 兼容前端。[24 条命令](../tests/stage2-desktop/check-xdpk-native-link.py)覆盖三轮自举、正负指针偏移、递归、回调、别名入口及 KolDbg 源码行。样例启用智能链接后从 29,965 字节减至 7,045 字节。未改动的原版六份编译器源码在客机内构建了 i386 交叉编译器，再由它编译原版 hello.pas，核对 MENUET01 文件头和内容。该 32 位程序未在 K64 上运行。

[控制台库检查](../tests/stage2-desktop/check-ktcc-clayer-libs.py)经实际键盘事件、光标、属性和行输入检查后，对照 console.def 的全部 20 个导出。与[其他四库](../tests/stage2-desktop/check-ktcc-sdk-exports.py)合计 56 项有调用记录。11 库的 1,095 项地址均可解析，仍需逐项补充调用语义验证。

TABLE 用 C++17 恢复原版表达式解析器并经 fasm2 构建。仅做编译、原件与产物检查，未运行普通应用。开发 RAM 盘核对 3,074 个文件、243/243 条固定路径和 51/51 条显式开发文件路径。语言清单仍为 597 项产物、1,071 条路径。未制作真机镜像。

## 1431. 核对 KTCC 静态库和原版导出接口

[libc.a](../tests/stage2-desktop/check-ktcc-libc-exports.py) 原有 132 个原版名字可由归档直接提供。补入套接字、数学和上下文切换成员，令 `__errno` 与 `errno` 共用存储后，175 项全部可用。客机先以 `-Werror -c` 编译独立的 C 调用方，再用 `-nostdlib`、启动对象和 `-lc` 链接。核对归档索引、ELF 符号、153 个非控制台函数和 2 个数据项。另以真实终端测试 libc.def 的 20 个控制台函数。fasm2 为归档生成弱定义，显式链接的 SETJMP.O 仍可覆盖它们。生成器可选 `--sdk-library c` 单独更新该库。

* [BoxLib](../tests/stage2-desktop/check-ktcc-box-exports.py) 四份客机 C 客户程序经 `-lbox_lib` 调用 84 个函数并读取 11 个版本值。新增直接导入头文件选项，默认内联接口保留。专项在内存中提供部分绘图和输入服务。树列表另跑 USB 键鼠交互，修正扫描模式方向键。编辑器另跑文本、语法与界面专项，修正最后可见列提前滚动、Ctrl+End 和旧键码处理。
* [Dialog 与 MsgBox](../tests/stage2-desktop/check-ktcc-dialog-imports.py) 使用原版链接名，经窗口、回调、取消和错误路径核对 9 个函数和 2 个版本值。
* [HTTP](../tests/stage2-desktop/check-ktcc-http.py) 内联和静态库两种形式均覆盖 10 项。支持省略协议的主机路径，HTTP.K64 协商用堆存放大请求。本地服务器逐字节验证 196,619 字节 POST。请求头仍受初始缓冲区限制，发送前需缓存完整请求体。

[按库核对](PORTING-SCORE.md)从 56 项增至 347 项，11 份原版定义文件共 1,095 项可解析。mbedTLS 的 748 项仍待逐项核对。此前 740b115f 的 GitHub Actions 日志有 920/920 项通过，按固定 50 项计分表复算为 36 项通过。此次新增专项只计入本地记录，未据此增加工具链得分。

生成器全量检查通过，含原版 27 个 KTCC 样例。开发盘读回 243/243 条固定路径和 51/51 条显式开发路径。41 个 SDK 项目保留原样的文件有 395 个，另 1 个文件有脱敏处理。[语言核查](PORT-LANGUAGES.md)覆盖清单内 597 个产物和 1,071 条路径，本轮没有更换应用语言。未制作真机镜像。

## 1432. 原版 KTCC 的两个 C 示例和 Mbed TLS 头文件

在 `/KOLIBRIOS/DEVELOP/TCC/MBEDTLS/` 安装 GEN_RANDOM_CTR_DRBG 和 SSL_CLIENT1 的 C 源码及 x86-64 可执行文件。该目录沿用已有的两个 SDK 示例位置。原版发行脚本的固定路径数未变。

* [随机数据生成器](../tests/stage2-desktop/check-ktcc-mbedtls.py)直接编译上游 C 文件。预装和客机重编的文件逐字节相同，两次各写出 768 KiB，另核对缺参数、无法创建文件和缺 RDRAND 时的返回值。
* [SSL_CLIENT1](../user/ktcc/mbedtls/ssl_client1.c) 保留[原版 C 文件](../user/ktcc/mbedtls/upstream/ssl_client1.c)，以静态库替代 32 位加载器。保留主机、路径和端口输入，增加命令行参数。要求提供可信 PEM，强制验证服务器证书与主机名。两份可执行文件逐字节相同。[本地测试](../tests/stage2-desktop/check-ktcc-tls-client.py)核对 TLS 1.2、包含百分号转义的路径、带零字节的响应及不受信任证书的拒绝行为。仅限本地兼容性验证。
* [库生成器](../tools/gen-ktcc-mbedtls.py)补齐平台入口和旧 PadLock 调用声明。原版 ASN.1 整数写入会把 300 截断为 44。现用原语言 C 写入完整有符号 DER 整数，覆盖 11 个非负边界值和两个负数编码。原版读入函数只接受非负数。
* [导出核对](../tests/stage2-desktop/check-ktcc-mbedtls-exports.py)用安装头文件实际编译 748 个引用，核对 ELF 与归档索引。25 项现有库自检、27 项平台调用、52 项编码和名称接口、20 项证书接口、97 项 TLS 与 DTLS 接口均通过。Base64 自检重复一次，去重后共 218 个函数和 2 个数据对象。全部 SDK 库按库计共 567/1,095 项有运行记录。工具链验收仍为 9/10。

重生成 79 个 C 编译单元组成的库和 4 个示例，fasm2 构建输入与生成器复核一致。QEMU 开发盘从安装路径编译两个新示例和 TLSLOOP，预装与重建的 TLSLOOP 都交换了消息。开发盘 3,078 个文件，243/243 固定路径和 51/51 显式开发文件路径通过。语言清单覆盖 599 个产物及 1,073 条安装路径。未制作真机镜像。

## 1433. KTCC 目录遍历与 SDK 文件接口

[MenuetLibC 的 ftw.c](../user/ktcc/menuetlibc/ftw.c) 和 [ftw.h](../user/ktcc/include/ftw.h) 保留原版字节。构建时将 DOS 目录属性查询改为 K64 的 stat，使用 UTF-8 字节长度，按 4,096 字节缓冲区检查路径。新增顶层 dirent.h，保留 sys/dirent.h 的目录结构。原版遍历函数只接受目录作为根，第三个参数仍不限制深度，每层目录持有独立快照。

[客机专项](../tests/stage2-desktop/check-ktcc-ftw.py)用自动运行库和显式 CRT0.O、-lc 两种链接方式检查根目录、尾斜杠、中文长文件名、回调提前退出及异常路径。客机从安装源码自举两轮，编译器字节相同。第二轮编译器再次生成遍历客户程序，ELF64 对象和可执行程序分别与预装版本完全相同。另通过 libtcc 嵌入、AS/LD 36 条命令、CRT、libc 175 项以及 XD Pascal、C-- 客机编译回归。

kos_mbedtls 的 79 个 C 单元启用上游文件接口。SSL_CLIENT1 支持以普通文件或目录加载 CA，保留证书和主机名校验。[本地 TLS 连接](../tests/stage2-desktop/check-ktcc-tls-client.py)确认两个入口均可用，错误信任文件被拒绝。[文件专项](../tests/stage2-desktop/sdk-files.c)使用公开测试证书，比较文件和内存摘要、目录和文件解析、PEM 和 DER 公钥往返。

[导出明细](KTCC-MBEDTLS-EXPORTS.csv)逐项记录库成员、符号类型和客机证据。新增 86 项摘要接口、80 项通用与分组接口、36 项流式与认证接口和 13 项公钥接口。合计 433 个函数和 2 个数据对象有独立运行记录，313 项仅有地址验证。11 库按库计 782/1,095 项有运行记录。此数不等于工具链或系统功能完成率。

KTCC 和 Mbed TLS 生成器复核通过。fasm2 重建涉及的编译器及静态库。开发盘核对 3,080 个文件、243/243 条固定路径和 51/51 条显式开发路径。按原清单继续记录 599 个产物及 1,073 条安装路径。未制作真机镜像。

## 1434. 编译工具链嵌入二进制资源与 SDK 逐项核查

原版 MuPDF 的 Makefile 用 `ld -r -b binary -z noexecstack` 导入字体。[K64 链接器](../user/ktcc/main.c)用 C 实现该用法，生成 ELF64 数据段、起止符号和绝对长度符号，支持在同一命令中切回 ELF 输入。AS 与 KTCC 的内联汇编和 libtcc 接受 `.incbin`。可从包含目录读取完整文件或指定区间，记录依赖并防止输出覆盖输入。资源按块直接读入目标段，目前单个输入上限 64 MiB，生成的符号最长 255 字节。这里覆盖了资源构建步骤，MuPDF 全程序移植另计。

[AS 和 LD 专项](../tests/stage2-desktop/check-ktcc-binutils.py)通过 53 条客机命令。包括预装工具和客机源码重建工具、跨 4 KiB 边界的切片、C 客户程序逐字节核对、依赖路径、越界和缺文件处理。[libtcc 专项](../tests/stage2-desktop/check-ktcc-libtcc.py)检查内存重定位后读取含零字节的资源，原版 19 项 ABI 测试通过。KTCC 客机自举两轮，编译器、ftw 客户程序的 ELF64 对象和可执行文件分别逐字节相同。

[SDK 逐项明细](KTCC-MBEDTLS-EXPORTS.csv)新增 84 条运行记录。大整数 43 项、随机数接口 24 项、日志回调及其配套接口 12 项、本地 TCP 收发 5 项。14 个客机 C 客户程序经过 42 条编译、链接和运行命令。以安装头文件、归档成员、客户程序未定义符号和成功运行日志交叉核对。mbedTLS 共有 517 个函数和 2 个数据对象有独立记录，另 229 项仅确认地址。11 个库合计 866/1,095 项（79.1%），工具链计分仍为 9/10。

[语言核查](PORT-LANGUAGES.md)补正 15 条记录，检查共享入口和跨目录的编译产物。对照 599 个产物的 1,073 条安装路径，固定清单内的 23 个原版 C 目标仍有 4 个含较多手写汇编。KTCC 与 Mbed TLS 生成器复核通过，fasm2 重建相关产物。开发盘静态核对 3,080 个文件、243/243 条固定路径、51/51 条显式开发文件路径。未运行普通应用，未制作真机镜像。

## 1435. KTCC 生成 Make 依赖规则，Weather 恢复 C 事件循环

[KTCC](../user/ktcc/README.md) 增加 -M、-MM 依赖扫描和 -MMD 编译时依赖输出。-MT 指定原样目标，-MQ 转义目标名，-MP 输出头文件空规则。系统头文件状态随嵌套包含继承。过滤只影响生成的规则，覆盖保护仍检查每个输入。多文件扫描全部成功后才写合并文件。原版独立 TinyCC 继续使用自己的 -MD 和 -MF 解析器。

[客机专项](../tests/stage2-desktop/check-ktcc-liboptions.py)核对命令行与 libtcc 的目标文件和规则逐字节一致，覆盖带空格的目录、重复包含、嵌套系统头文件、标准输出和后续输入失败。98 个批量输入、53 条 AS/LD 命令和 CLI 回归通过。独立 TinyCC 自举三代，最后两代映像相同。KTCC 自举两轮，编译器和 ftw 客户程序复现成功。

[Weather](../user/weather/README.md) 从原版 C 取出按钮枚举与事件循环。刷新、下载调度、响应缓冲和热键处理归入 C，通用网络、窗口和 PNG 仍由汇编适配。LLVM 18 生成目标代码后经 fasm2 装配，核对入口和构建结果，未运行普通应用。[语言清单](PORT-LANGUAGES.md)中原版 23 个固定 C 目标，仍有 MINIUNZ、GCC Gears、Shell 这 3 项包含较多手写汇编逻辑。

[X.509 客户程序](../tests/stage2-desktop/sdk-x509.c) 用公开请求和撤销列表示例核对 24 项格式接口。15 个客机 C 客户程序经 45 条命令编译、链接和运行。mbedTLS 逐项记录为 541 个函数和 2 个数据对象，剩余 205 项仅验证地址。11 库合计 890/1,095（81.3%）。开发盘核对 3,080 个文件、243/243 条固定路径和 51/51 条显式开发路径，未生成真机镜像。

[前一轮完整回归](https://github.com/myzhan/kolibrios64/actions/runs/53110746403)对应 e976a4b3，922/922 项通过。按该轮日志复算，计分表引用的 91 项全部通过，整体 36/50，得分 72/100。本轮本地专项单独记录。

## 1436. 原版命令行解析器、文件名展开与 GCC Gears

[KTCC SDK](../user/ktcc/README.md) 新增 getopt.h、fnmatch.h、glob.h。Mesa 10.6.0 的 getopt_long.c 保留上游原件，在构建中适配无进程环境的 K64 命令行。支持组合短选项、带值的长选项、可选参数和参数重排。getsubopt 使用新增 C 实现。MenuetLibC 的 fnmatch、glob、globfree 保留原件，构建时适配文件名匹配、目录枚举、排序和释放，支持 UTF-8 长文件名、原版 ... 递归目录、追加和前置空槽。单条路径上限 4,095 字节，目录递归最多 256 层。

[原版 jbig2dec 工具](../user/ktcc/libjbig2dec/cli/main.c) 已改用 SDK 参数解析器。保留针对输出短名称的 PBM 默认格式和非法选项退出状态。预装 KTCC 与自举 TinyCC 的 29 条命令通过。libc.a 的原版 175 项导出全部可解析。[SDK 客户程序](../tests/stage2-desktop/ktcc-commands.c)通过预装、显式 -lc、自举、libtcc 四种构建的运行检查，后两者生成的可执行文件字节相同。

[原版 Gears](../user/gears/README.md) 的 main.c 和 fps.c 经 KTCC 编译并从 TinyGL 导入 25 个入口。/KOLIBRIOS/3D/GEARS 的 KTCC 输出与 fasm2 装配的 128,408 字节逐字节一致。/SYS/3D/GEARS 保留独立的原汇编版本。未运行普通应用，窗口、全屏和内存不足时的缩放回退待实测。固定 23 个原版 C 目标中，仍含较多手写汇编逻辑的有 MINIUNZ 和 Shell。

[证书与请求写出专项](../tests/stage2-desktop/sdk-writer.c) 在单独的离线客机内完成 DER、PEM 写出与回读，新增 28 个写出接口与 5 个配套接口。mbedTLS 已有 574 个函数和 2 个数据对象的直接运行记录。11 库共 923/1,095（84.3%），172 项仅验证地址。开发盘核对 3,083 个文件、860 项静态导入、243/243 条固定路径和 51/51 条显式开发路径。未制作真机镜像。

## 1437. KTCC 正则库、Oberon 文件格式和应用源语言恢复

[MenuetLibC 正则库](../user/ktcc/menuetlibc/regex)保留原版 C 源文件。KTCC、libtcc 和 libc.a 提供 regcomp、regexec、regerror、regfree。小状态集的掩码、移位和阈值统一使用 64 位无符号字，较大状态集继续使用字节数组。[四种构建方式](../tests/stage2-desktop/check-ktcc-ftw.py)均通过基本与扩展表达式、捕获、回溯引用、含零字节的区间和 32/64 位边界测试。两轮客机编译器自举结果一致。正则匹配按字节处理。

[SDK 逐项运行记录](KTCC-MBEDTLS-EXPORTS.csv)新增 15 个 TLS 版本、配置与证书描述接口和 25 个公开证书数据格式接口。客机通过已安装头文件编译，核对 ELF 引用和运行日志。mbedTLS 累计 616/748 项，11 库合计 963/1,095 项（87.9%），含 946 个函数和 17 个数据对象。余下 132 项只核对到地址。

[OB07 文件模块](../user/ob07/lib/K64/File.ob07)增加六个兼容原版文件布局的读写方法。i386 整数保留 4 字节，K64 的 Read.Int 和 Write.Int 保留 8 字节。客机验证 27 字节混合记录、只读、短读和文件末尾。两轮编译器自举均与 317,792 字节种子一致。[FB2 的 Oberon 模块](../user/fb2read/README.md)中，XML、Encoding、LISTS、tables 原样引入，Strings 和 ReadFile 从原件生成适配代码。客机编译器已生成 Book 客户端。图形版 /SYS/FB2READ 仍用汇编，原版 GUI、排版和搜索等尚未接入。

[语言核查](PORT-LANGUAGES.md)覆盖 599 个产物、1,073 条安装路径。原版固定路径中的 23 个 C 目标均接入 C 编译代码。Shell 命令表、分派和脚本处理已回到 C，36 个可见命令含原版 31 个命令名。MINIUNZ 直接编译原 C 的中央目录读取、遍历与名称比较，仍共用 UNZ 汇编解压后端。独立 UNZ 与 KFar 产物在本次改动前后逐字节一致。系统 GRAPH 改用原版 C++ 解析、数值转换和插值，窗口和绘图仍用汇编。独立的 C 分支未改动。

本轮普通应用仅核对编译和静态接入。QEMU 开发盘核对 3,093 个文件、860 项静态导入、243/243 条固定路径、51/51 条显式开发文件路径。41 个原 C 项目共 395 份源码与头文件逐字节匹配，另 1 份保留此前脱敏。未制作真机镜像。[已完成的远端回归](https://github.com/myzhan/kolibrios64/actions/runs/53113869448)对应 8649faf3，925/925 项通过。整体仍为 36/50，工具链 9/10。

## 1438. AS 的 64 位表达式、C 地址偏移和原版图像浏览器

[KTCC 和 AS](../user/ktcc/README.md)支持嵌套 .include、.set、.equ、.equiv、条件汇编与 .error。保留原版 TinyCC 源码，在[生成时](../tools/ktcc_asm.py)适配。表达式与 .quad 支持完整 64 位常量、符号和段内偏移。别名目标需要已知段，.rept 的令牌回放中不支持 .include。C 前端现在把超过有符号 32 位位移范围的运行时地址运算交给寄存器计算。新增测试曾在符号地址加 4 GiB 时返回错误，修正后通过。

[客机 AS 和 LD](../tests/stage2-desktop/check-ktcc-binutils.py)共 68 条命令通过，覆盖预装与自编译工具、带重定位的 .quad、部分链接后执行、依赖和错误输出保护。与 fasm2 对照的 265 条 SIMD 指令逐字节一致。KTCC 自举、libtcc、目标文件、静态库、链接选项和编译器生成一致性检查通过。

[离线 SDK 互操作检查](../tests/stage2-desktop/sdk-signature.c)在客机内用临时测试数据核对格式往返、签名与验证接口，新增 20 项调用记录。mbedTLS 已运行 636/748 项。11 个库合计 983/1,095 项（89.8%），含 966 个函数、17 个数据对象。余下 112 项仍仅有地址解析记录。

[IMGVIEW](../user/imgview/README.md)保留原版八个文件，恢复 C++ 绘制和 BMP、PCX、TGA 类，经 LLVM 18 与 fasm2 编译。额外检查入口和生成代码。另有 BLOCKS、CUBETEXT、CUBELINE、LIFE2 四项仍从 C++ 改为 C。[FB2](../user/fb2read/README.md)引入原版 Search.ob07。已适配的 Book 客户端支持按正文建立索引、查找和报告 UTF-8 字节位置，客机 OB07 完成编译。原图形版仍待接入。普通应用未运行。

QEMU 开发盘检查 3,094 个文件、860 项静态导入、243/243 条固定路径和 51/51 条显式开发文件路径。未制作真机镜像。[较早的 87509733 回归](https://github.com/myzhan/kolibrios64/actions/runs/53115550691)已通过 927/927 项。验收仍为 36/50，工具链 9/10。

## 1439. KTCC 和 AS 的 64 位寄存器、四个原版 C++ 项目

[KTCC](../user/ktcc/README.md) 和 AS 共用的指令编码器支持 R8 至 R15 及各自的字节、字和双字寄存器，也接受 SPL、BPL、SIL、DIL、显式 RIP 相对寻址和带扩展索引的地址。内联汇编声明改写 R12 至 R15 时会保存并恢复对应寄存器。C 约束的自动分配仍限于原有八个寄存器，完整 GNU AS 兼容性仍有缺口。

[客机指令检查](../tests/stage2-desktop/check-ktcc-simd.py)的 414 条指令共 1,951 字节与 fasm2 一致，拒绝 23 条非法指令，验证了 4 GiB 以上的索引读取、跨调用的寄存器保存和原版 FFmpeg Snow SSE2。预装和客机重建的 AS/LD 通过 68 条命令。KTCC 自举、libtcc 与 ftw 客户端通过。生成器复查 27 个原版 KTCC 样例，并重建 79 个 mbedTLS C 编译单元。

[语言审计](PORT-LANGUAGES.md)新增 CUBELINE、CUBETEXT、BLOCKS、LIFE2 的原件和调用检查。四项恢复原版 C++ 代码，BLOCKS 保留 C 文件解析与窗口适配。LIFE2 用原版 SSE2 宏实现位图演化，最大棋盘双缓冲从约 2 MiB 降到 274 KiB。LLVM 18 编译后由 fasm2 组装，四项独立构建逐字节一致。未运行这四个应用。固定路径中的 23 个原版 C 目标仍有 22 个 C 主体和 1 个 C 与汇编混合的 MINIUNZ。

QEMU 开发盘读回 243/243 个固定路径和 51/51 个显式开发文件路径，静态检查 3,094 个文件、860 个导入，未制作真机镜像。[较早的卷标检查](https://github.com/myzhan/kolibrios64/actions/runs/53117264799/job/164484265214)因运行窗口位置变化超时。按失败截图增加第二个文字坐标，保留原卷标断言。

SDK 新增[离线互操作检查](../tests/stage2-desktop/sdk-agreement.c)，13 个新接口均有运行日志和客机 ELF 引用。mbedTLS 已覆盖 649/748 个导出，含 647 个函数和 2 个数据对象。11 个库合计 996/1,095 项（91.0%），余下 99 项只有地址解析证据。工具链仍为 9/10，总体验收为 36/50。

语言清单新增 16 个开发示例的源语言、生成文件和调用核对，两个 SDK Hello 主文件恢复原件并重编共享控制台。全部 515 个应用中 58 个明确标为原版 C，57 个仍以 C 为主体，1 个为混合实现。202 个应用没有上游语言结论，包含 K64 新增项。带上游源码和仅用仓库内文件两种模式生成的清单一致。

## 1440. KTCC 宏与 ELF64 符号、UDCLI 和 C 主程序恢复

[KTCC 和 AS](../user/ktcc/README.md) 支持带命名参数、默认值、必选和可变参数的宏，支持嵌套迭代、字符串条件和提前退出。独立 AS、内联汇编和 libtcc 共享实现。`.type` 和 `.size` 写入 ELF64 元数据，`.local`、`.comm` 和 `.lcomm` 支持局部零填充与公共符号。汇编与 C 的公共符号经 LD 部分链接后保留最大尺寸和最严格对齐。GNU 工具的选项和指令仍未全部覆盖。

[客机 AS/LD](../tests/stage2-desktop/check-ktcc-binutils.py) 完成 103 条命令。KTCC 选项、编译器自举、libtcc 和 ftw 客户端通过。414 条指令共 1,951 字节与 fasm2 相同，23 条非法指令被拒绝。原版 [UDCLI](../user/udcli/README.md) 的 C 前端接回文件、标准输入及十六进制输入，客机控制台检查通过 20 组。

[SDK 调用记录](KTCC-MBEDTLS-EXPORTS.csv)新增 6 项，覆盖非阻塞读写和证书接口。mbedTLS 已记录 655/748 个导出。11 个库合计 1,002/1,095（91.5%），含 985 个函数和 17 个数据对象。另有 93 项仅验证了地址解析。

[源语言审计](PORT-LANGUAGES.md)按 1,073 条安装路径合并为 599 项产物。515 个应用中新增 168 项来源记录，累计 481 项，34 项仍无结论。71 个纯 C 来源中 70 个有 C 主体，MINIUNZ 仍有手写汇编后端。恢复了 RasterWorks、Piton 和 PlayNote 的 C 入口或控制循环。复核了原版 C-- 子模块的 25 项源码和 KTERM 的原版汇编构建规则。KTERM 仍用 C 实现，尚未恢复原语言。

LLVM 18 和 fasm2 独立构建的三个应用与 UDCLI 均逐字节相符。普通应用只做构建和静态核对。QEMU 开发盘检查 3,094 个文件、860 个静态导入，原版固定路径 243/243、显式开发路径 51/51、快捷方式 36/36。没有制作真机镜像。

此前 [Shell 宿主测试](https://github.com/myzhan/kolibrios64/actions/runs/53123465979)缺少生成头文件，现复用原生生成器，控制台替身只模拟底层写入，编辑、列表和文件模型均通过，客机中的命令编辑、历史记录与折行也通过。[USB 回归](https://github.com/myzhan/kolibrios64/actions/runs/53119979398)在写盘时过早输入下一条命令，现等待对应命令与新提示符同时出现。混合控制器、EHCI 持久化写入和 objcopy-pe 的 56 条命令及 OVMF 启动均在当前引导程序和内核上通过。QEMU 清理等待上限从 10 秒增至 30 秒，超时依然报错。验收表维持 36/50，工具链 9/10。

## 1441. ELF64 节布局、已链接镜像剥离和 MINIUNZ 解压流程

[KTCC 和 AS](../user/ktcc/README.md) 读取 ELF64 节属性，支持嵌套的 `.pushsection`、`.popsection` 与 `.previous`，处理可写数据、NOBITS、构造和析构数组、合并项宽度、对齐跳过上限、填充及有符号和无符号 LEB128。非零编号子节尚不支持。客机预装与重建的 AS、LD 通过 124 条命令。测试程序写入 64 字节对齐的 1 MiB 零初始化区，目标文件小于 4 KiB。另通过 65,279 节输入输出、400 组 COMDAT、414 条指令与 fasm2 对照、编译选项、libtcc 和编译器自举。

[OBJCOPY 和 STRIP](../user/objcopy/README.md) 支持已链接的 AMD64 ELF64 可执行文件、PIE 和共享库的符号与调试信息剥离。高于 4 GiB 的地址、版本化符号、RELR 和 COPY 重定位等 51 条新检查通过。含 Kobra 和格式、地址检查共 210 条命令。保留装载布局，尚不支持这些镜像的布局改写、分离调试输出和归档内改写。

[SDK 导出记录](KTCC-MBEDTLS-EXPORTS.csv) 新增 25 个公开接口的离线互操作检查。客机客户端临时生成本地密钥，只交换公开参数。两次客机执行均通过 ELF 引用和调用日志核对。mbedTLS 共 680/748 项，含 678 个函数和两个数据对象。11 库合计 1,027/1,095（93.8%），68 项仍只有地址证据。工具链验收维持 9/10，总计 36/50。

[MINIUNZ](../user/miniunz/README.md) 恢复原 C 代码的本地头检查、成员名拆分和父目录处理。K64 的 C 代码适配 ZIP64、描述符、编码、覆盖策略、CRC 和分段提交。去除图形 UNZ 中过时的条件分支，清理前后 UNZ、KFar 和 MINIUNZ 三个文件分别逐字节相同。未运行普通应用。

[语言记录](PORT-LANGUAGES.md) 已覆盖 515 个应用的当前实现，481 个有上游语言证据。原版纯 C 的 71 个应用均有 C 主体，底层平台和解码例程仍可含汇编。剩余 34 个来源待确认的应用中，26 个用 C，1 个用 C 和汇编，3 个用 C--，4 个用汇编。此表不包含所有内核驱动。开发盘读回原版固定路径 243/243、显式开发路径 51/51、快捷方式 36/36、3,094 个文件和 860 个导入。没有制作真机镜像。

## 1442. 原版链接脚本、ELF64 分离调试和 KPM 的 C++ 包集合

[KTCC、LD 和 libtcc](../user/ktcc/README.md#native-layout-scripts) 支持原版脚本的入口、段选择、边界符号、对齐和整数数据。分段加载时重新计算符号和数据位置。测试在客机中把 AMD64 对象分别交给原版 13 份 `kolibri.ld` 和 MenuetLibC 的两份脚本，共 102 条命令。E80 脚本下三种入口生成的程序逐字节一致，执行时检查 4 MiB BSS、初始化数据及高地址的 `hEnd` 和 `Memory`。DLL 脚本仅验证可执行程序中的段布局。UXN 脚本内嵌的 32 位 MENUET01 头、任意表达式和 COFF DLL 输出仍未支持。

客机从安装的 C 源码重建 KTCC，两次产物逐字节一致。自举的 XD Pascal 和 C-- 分别编译并运行 Hello 和 Base64 样例。AS/LD 124 条命令、链接选项、libtcc、文件遍历和生成物复现检查通过。开发盘共 3,095 个文件，原版固定路径 243/243、显式开发文件 51/51、快捷方式 36/36，静态导入 860 项。没有制作真机镜像。

[OBJCOPY 和 STRIP](../user/objcopy/README.md) 支持从 AMD64 ELF64 链接镜像分离调试信息。OBJCOPY 可写入 GNU 调试文件名和校验值。LLVM 18 验证调试信息，并通过发布文件查回静态高地址、PIE、版本化共享库和 COPY 导入样例的函数及行号。通过 77 条 ELF64 命令、92 条 Kobra 和 44 条 zlib 回归及 Clang 专项。i386 链接镜像仍缺这组功能。

[KPM](../user/kpm/README.md) 重新使用原版 C 参数表、列表逻辑和 C++ 包集合读取函数。六个上游文件逐字节一致，语言审计检查 C 和 C++ 之间的调用。XML 读取经平台适配，仍为离线只读。未运行普通应用。515 个应用中 481 个有原版语言证据，已确认纯 C 来源的 71 个均含 C 主体。原版语言未确认的 34 个继续单列。

[验收表](PORTING-SCORE.md) 更新至完整通过的 `68aebb26`，928/928 项。当前工具链 9/10，SDK 导出接口调用证据仍为 1,027/1,095。总计 36/50，缺少新真机证据的项目沿用上次记录。

## 1443. XD Pascal 大程序、i386 调试文件、SOLITAIRE 与 BEAT 构建

[XD Pascal](../user/xdpk/README.md) 的原版入口和 `/PROGRAMS/XDPK.BIN` 现在都使用 Pascal 自举编译器。C 兼容前端单列为 `xdpkc`。显式声明 `{$APPTYPE CONSOLE}` 的程序从桌面启动时自动连接 TERM。编译器按需增长代码、初始化数据和重定位表，种子声明的全局数据由 10,644,754 字节降至 5,817,790 字节。该数值不含按需分配的堆内存。

超过 2 MiB 的输出自动采用内核的分段格式，也可指定 `-segments`。完整文件上限为 64 MiB。代码从 0x400000800 开始，初始化数据由加载器映射到不可执行的可写段。全局数据与路径缓冲区合计超过 256 MiB 时使用堆。客机 [32 条链接命令](../tests/stage2-desktop/check-xdpk-native-link.py) 通过，覆盖代码及初始化数据分别超过 2 MiB 的两个程序、257 MiB 数组首尾读写、64 位调试地址、智能链接、自举与 i386 目标。另验证桌面自动打开终端、两轮 Pascal 自举产物一致、两种布局下的双向 SysV 调用和回调、C 兼容前端及原版交叉编译。未测试 64 MiB 文件上限处的所有组合。

[OBJCOPY 和 STRIP](../user/objcopy/README.md) 补齐 i386 ELF32 链接镜像分离调试。Kobra 完整源码与默认样本各通过 119 条命令，AMD64 回归 77 条。LLVM 18 经 GNU 调试链接查回文件和行号。完整 Kobra 的 ELF 从 33,820 字节缩至 8,988 字节，转换成 MENUET01 后 4,416 字节与原件相同，未运行 i386 程序。

[SOLITAIRE](../user/solitaire/README.md) 从原版 C++ 提取建表、发牌及移牌实现，使用 C++ 窗口和 fasm2 入口，移除先前 C-- 版本。四份上游文件和生成代码调用链通过静态检查。原控制台交互适配为图形窗口，额外牌局文件只接受原布局。SOLITARE 是另一个程序。普通应用未在客机中运行。

[60950bbc 的 Actions](https://github.com/myzhan/kolibrios64/actions/runs/53134913348) 在构建 BEAT 时找不到 PlayNote 的 draw_text。现将[PCM 代码](../user/playnote/sample.c)单独编译给 BEAT，PlayNote 保留完整 C 入口。两者分别通过 fasm2。Shell 的 list、files 和 editor 三个宿主模型也已通过。完整 `K64_NATIVE_TEST=1 ./build_fasm2.sh --no-image` 通过，开发盘读回 3,096 个文件、860 个导入、243/243 固定路径、51/51 显式开发文件和 36/36 快捷方式。语言审计覆盖 599 个产物、1,074 个安装路径。本轮未制作真机镜像。工具链验收维持 9/10，整体 36/50。

## 1444. 全盘 x86-64 格式核对、Pascal 输出保护和 FB2READ 的 Oberon-07 入口

原版程序使用 MENUET01。[内核加载器](../kernel/app/app.inc)检查 K64APP01，SDK 的 ELF64 目标文件交给链接器处理。既有 64 位交叉工具保留生成其他格式的能力，不新增 32 位运行环境。两个 BIOS 加载器、一个启动扇区和两份 Pascal 启动模板单列。

[整盘检查](../tests/stage2-desktop/check-ventoy-image.py)遍历开发 RAM 盘的 3,098 个文件，984 个应用路径对应 515 个不同程序，8 个服务路径对应 7 个不同服务。992 条路径全部通过 K64APP01 文件头和入口检查。269 个额外的 FAT 短路径解析到相同文件。4 个独立目标文件和 25 条静态库路径中的 280 个成员都是 AMD64 ELF 可重定位文件。50 条动态库路径和 860 项静态导入通过检查。该结果只衡量安装格式，功能仍沿用[验收表](PORTING-SCORE.md)。

[XD Pascal](../user/xdpk/native/Linker.pas)复用代码缓冲区组装完整程序。FAT32 在整文件写入成功后再公布目录项。启用调试时先保留旧映射，最后更新可执行文件。程序写入失败时恢复旧映射或删除新增映射。两个文件分别提交，断电或介质移除仍可能使二者不一致。[43 条客机命令](../tests/stage2-desktop/check-xdpk-native-link.py)覆盖空间不足、只读、目录冲突、空映射和三阶段自举。宿主自举与客机原生、兼容前端的文件接口均通过检查。

[OBJCOPY 和 STRIP](../user/objcopy/README.md)支持已链接 ELF 调试节的压缩、解压、格式转换及分离调试组合。本轮 466 条工具链命令含 101 条已链接 ELF64 回归。旧 GNU 压缩格式在 LLVM 18 定位源码行之前需要解压或转换成 gABI。

[FB2READ](../user/fb2read/README.md)从原版 Encoding 和 Search 取用字符映射、折叠、匹配和索引过程。入口、换行和位置查找由 OB07 编译，原生编译和宿主交叉编译生成的 12,216 字节相同。fasm2 最终输出 34,891 字节，检查了唯一的桌面跳转地址和回调。窗口、XML 解析和历史仍有汇编，未运行阅读器。本轮只使用开发 RAM 盘。

## 1445. 原生链接表达式、归档固定名及 CEDIT 文档操作

原版 UXN 脚本的入口、内存末尾和栈顶都写入 32 位字段。[LD、KTCC 和 libtcc](../user/ktcc/ldscript.h) 现在将符号和字段表达式延迟到最终布局后求值。支持常量运算、前向引用、段首与长度、对齐、位置计数器和 K/M 单位。分段重排前清除紧凑地址。保留原版的输入段选择和 4 KiB 预留，以 QUAD 表记录五个 64 位指针。未经适配的 LONG 地址溢出时报错并保留已有输出。该项使用测试程序验证脚本，未运行 UXN。

[脚本测试](../tests/stage2-desktop/check-ktcc-ldscript.py) 通过 127 条客机命令，覆盖 15 份原版脚本、适配的 UXN 脚本、两种地址布局以及错误路径。三种链接入口生成的分段程序逐字节相同。[客机自举](../tests/stage2-desktop/check-ktcc-bootstrap.py) 连续两代编译器均为 1,258,240 字节，内容一致。第二代编译器生成的地址表测试返回 42。另通过独立 AS/LD 的 124 条命令、libtcc 的 19 个接口与 19 项原版 ABI 用例。

[AR 和 RANLIB](../user/ar/README.md) 的原生 C 实现补齐 GNU 的 f 修饰符和 elf64-x86-64 归档目标。固定名以 15 字节为限，拒绝截断 UTF-8 字符以及 thin 归档的外部路径。245 条客机命令覆盖同名前缀、成员物理偏移、时间戳、扩展节索引和互操作。

[CEDIT](../user/cedit/README.md) 保留上游 Text.ob07 与 Utils.ob07 文件。原生 OB07 编译文档替换、历史记录、选区、单词与字符移动、缩进和行编辑，使用 64 位缓冲区指针。核心 7,678 字节，两个入口偏移为 0 和 6,748。客机编译、宿主交叉编译和 fasm2 组装的核心字节一致。窗口、文件读写和查找匹配仍含汇编。未启动编辑器，T_EDIT 组装结果保持不变。

本轮开发 RAM 盘复核 992 个应用和驱动服务路径、50 个库路径和 860 个导入。243 个原版固定路径与 51 个显式开发文件路径均已匹配。功能验收仍为 36/50。

## 1446. 编号子节、归档目录、CEDIT 查找替换与 CubeText 纹理

[KTCC 的两步编译示例](../user/ktcc/README.md)将 hello.c 编译为 1,840 字节的 AMD64 ELF64 可重定位文件，再链接成 80,200 字节的 K64APP01。这里记录的是本轮宿主构建的大小。[应用加载器](../kernel/app/app.inc)要求原生程序头，不能直接启动 Linux ELF。开发 RAM 盘中的 515 个不同应用和 7 个不同驱动服务共 992 条原生路径。4 个独立目标文件和 25 条静态库路径中的 280 个成员均为 AMD64 ELF64 可重定位文件。保留原有的 64 位交叉工具。

[AS 和 KTCC](../tools/ktcc_subsections.c)在每个编译单元内合并编号为 0 至 8192 的子节，按最终偏移计算对齐、符号和重定位。支持嵌套保存与恢复、C 内联汇编和跨子节跳转。非零子节暂不接受 .org，标签差值要求两个标签位于同一连续片段。[136 条命令](../tests/stage2-desktop/check-ktcc-binutils.py)覆盖预装与客机自举 AS/LD，两个版本生成的测试目标文件一致，直接链接和部分链接后运行均返回 42。KTCC 自举两代均为 1,262,208 字节且逐字节相同。libtcc 的 19 个接口和 19 项上游 ABI 检查通过。

[OBJCOPY、STRIP](../user/objcopy/README.md) 的 C 实现保留 GNU 和 BSD 归档中的相对目录、同名成员和索引。252 条工具链命令通过，仍不支持 thin 归档。

[CEDIT](../user/cedit/README.md) 使用上游 Search.ob07 和 Text.ob07 的查找代码处理双向整词查找、单次替换、全部替换与撤销。客机、宿主和 fasm2 复现 11,955 字节的 Oberon-07 核心。输入框仍由汇编管理，单行上限 127 个 UTF-8 字节。[CubeText](../user/cubetext/k64/cubetext.cpp) 在切换显示模式时复用已解码的 RGB 纹理，修正静态文件缓存的释放。两项应用仅做编译和静态检查，切换全屏的运行结果待 CI 确认。

已复核 243 个原版固定路径、51 个显式开发文件、36 个快捷方式、50 个动态库路径和 860 项导入。[功能验收](PORTING-SCORE.md)仍为 36/50。

## 1447. KTCC 宽字符、CLINK 归档成员路径和 CEDIT 行索引

[KTCC](../user/ktcc/README.md#wide-strings-and-utf-8) 直接解析 UTF-8 宽字符、宽字符串和固定长度的 Unicode 转义。SDK 在 /KOLIBRIOS/DEVELOP/TCC/NEWLIB 保留原版 newlib 的 44 份 C 文件，打包后按字节核对。适配脚本从中构建 25 个宽字符串与内存函数、15 个多字节转换函数。使用 64 位地址及长度，wchar_t 表示一个 Unicode 标量。KTCC 和 libtcc 按需编译运行库，libc.a 提供相同的两个 AMD64 成员。暂未覆盖宽字符流和数字解析，空状态指针使用进程共享状态，多线程转换需要各自的 mbstate_t。

[宽字符专项](../tests/stage2-desktop/check-ktcc-wchar.py)用安装版自动链接、显式 CRT 与 libc.a 链接、客机重编 KTCC 和 libtcc 四种方式调用全部 40 个函数。18 条命令涵盖中文和四字节字符、分片转换、容量不足、非法标量、错误诊断和失败保留旧输出。两次生成的目标文件逐字节相同。KTCC 自举两代均为 1,300,240 字节，内容一致。原有 libc.def 的 175 个符号、libtcc 的 19 个接口和 19 项 ABI 检查通过。

[CLINK](../user/clink/README.md) 保留 C 实现，支持 GNU、BSD 和 Windows 归档中含相对目录的成员。53 条客机命令通过，11 组索引和目录组合的最终 AMD64 代码段与 LLVM 直接链接一致。暂不支持 thin 归档，单个归档至多 4,096 个成员，名称至多 255 字节。

[CEDIT](../user/cedit/README.md) 从原版 Lines.ob07 引入行向量访问过程，纵向导航、翻页、跳行、定位和搜索滚动迁回 Oberon-07。当前标签的行首偏移向量占 1,310,724 字节，编辑与撤销增量更新。核心为 16,283 字节，客机、宿主和 fasm2 复现一致，四个入口均已接线。界面绘制、按键分派和文件操作仍用汇编。只做构建和静态检查，交互待验证。

开发 RAM 盘共 3,144 个文件。992 条原生应用与驱动路径、50 条动态库路径、860 项导入和 25 条静态库路径的 282 个 AMD64 成员通过检查。原版固定路径 243/243，显式开发文件 51/51，快捷方式 36/36。[验收得分](PORTING-SCORE.md)仍为 36/50。

## 1448. 宽字符分类与数字解析、归档互转和编辑器文件编码

[KTCC 的宽字符运行库](../user/ktcc/README.md#wide-strings-and-utf-8)新增 29 个库函数和两个 intmax 内联函数。新增的 30 个原版 C 文件和 4 个头文件随 SDK 安装。六个按需编译的单元共使用 74 个原版 C 文件和 4 个头文件，已在开发 RAM 盘逐字节核对。字符分类沿用 newlib 的 Unicode 5.2 数据，终端列宽按原版区间处理，宽度有歧义的字符占一列。整数转换保留 64 位边界，浮点转换分别调用 strtof、strtod 和 strtold。宽字符流仍待实现。

[宽字符专项](../tests/stage2-desktop/check-ktcc-wchar.py)通过 23 条客机命令。覆盖 69 个运行库符号和 2 个内联函数，包括仅使用 wcstod 时自动拉入字符分类和转码依赖。自动链接、显式 libc.a、客机重编 KTCC 和 libtcc 四条构建路径通过。两代 KTCC 自举产物均为 1,410,768 字节，逐字节相同。原版 libc 的 175 个符号、libtcc 的 19 个接口和 19 项上游 ABI 回归通过。

[OBJCONV](../user/objconv/README.md) 从原版 C++ 编译。ELF64 与 AMD64 COFF 归档往返时保留相对目录、空格和同名成员，重建 GNU 与 Windows 索引。两项工具链专项的 102 条命令全部通过，含 56 条错误处理检查。默认提取仍使用基础文件名，目标冲突会在写入前拒绝。成员名上限 255 字节，不支持薄归档和嵌套归档。

[CEDIT](../user/cedit/README.md) 引入原版 RW.ob07、Encodings.ob07，文档编码、换行归一化、输出格式与相应的撤销和重做由 Oberon-07 实现。支持 UTF-8、带 BOM 的 UTF-8、CP866 和 LF、CRLF、CR。输入上限为 655,363 字节，归一化后为 320 KiB，暂不支持 Windows-1251 文件。客机和宿主编译与 fasm2 复现的核心均为 21,508 字节，五个入口通过静态核对。未运行编辑器，T_EDIT 产物不变。

开发 RAM 盘共 3,179 个文件。已核对 992 条原生应用和驱动路径、50 条动态库路径、860 项导入、4 个独立目标文件与 25 条静态库路径的 286 个 AMD64 成员。243 个原版固定路径、51 个显式开发文件和 36 个快捷方式全部匹配。[验收进度](PORTING-SCORE.md)仍为 36/50。

## 1449. 原生程序格式核验、宽字符流、Windows-1251 编辑与 GNU 薄归档

[内核装载测试](../tests/stage2-desktop/check-kpck-exec.py)用 fasm2 生成无需动态加载器或 libc 的 Linux x86-64 程序。直接启动该程序、其 KPCK 压缩版本和 ELF64 目标文件均返回 -1，随后可以继续运行 K64APP01 程序。KTCC 接收 x86-64 ELF64 可重定位文件，链接生成原生程序。随盘交叉工具自身也以 64 位运行。系统不提供 Linux 或原版 32 位程序的运行环境。

[KTCC](../user/ktcc/README.md#wide-strings-and-utf-8) 从原版 newlib 引入十个宽字符流接口。原版 84 份 C 源码和 4 个头文件随开发盘逐字节核对通过，七个运行库单元提供 79 个函数。流方向记录在 FILE 的标志位中，重开清除，定位保留。回退一次可保留一个完整 UTF-8 字符。共享流的并发访问需要调用方同步，fwprintf 等格式化宽字符接口待移植。

[宽字符专项](../tests/stage2-desktop/check-ktcc-wchar.py)通过 23 条命令，自动运行库、显式 libc.a、客机自举 KTCC 和 libtcc 均覆盖 79 个函数和两个内联入口。FAT 文件的中文、嵌入零、换行、四字节字符和跨 1,024 字节边界的输出均与预期一致。两代编译器均为 1,427,456 字节，内容相同。第二代成功编译 XD Pascal 和 C-- 并运行其示例。原 libc.def 的 175 个符号、libtcc 的 19 个入口、19 项 ABI 检查、流扫描、文件描述符和启动代码回归通过。

[CEDIT](../user/cedit/README.md) 复用原版 Oberon-07 的 Encodings.InitCP1251 与 RW.getCharCP1251，增加 Windows-1251 读写、搜索替换和转码。编码判断有歧义时可手动更正。已剥离 UTF-8 BOM 的文档不支持重新解释编码。客机 OB07 与宿主生成的核心均为 23,732 字节，五个入口、两张编码表和 fasm2 输出通过静态核对。未启动编辑器。

[CLINK](../user/clink/README.md) 从 C 代码构建，支持 GNU 薄归档中的 AMD64 COFF 和 BigObj，按索引选择外部成员，支持按偏移引用普通归档中的成员。91 条客机命令通过，19 组归档的最终代码段与 LLD 直接链接逐字节一致。65,537 节的 BigObj 经薄归档链接后与直接链接的完整产物相同。总输入限制 64 MiB，暂不支持递归薄归档。

[开发 RAM 盘静态核对](../tests/stage2-desktop/check-ventoy-image.py)覆盖 3,190 个文件。984 条应用路径对应 515 个不同的原生程序，8 条驱动服务路径对应 7 个不同的原生程序。另核对 50 条动态库路径、860 项导入、4 个独立目标文件和 25 条静态库路径下的 287 个 AMD64 成员。原版固定路径 243/243，显式开发文件 51/51，快捷方式 36/36。[验收得分](PORTING-SCORE.md)沿用 36/50。

## 1450. 宽字符格式化输出、双 Pascal 入口、标签与书签

[KTCC 的格式化输出](../user/ktcc/README.md#wide-strings-and-utf-8)加入 wprintf、fwprintf、swprintf 和三个 va_list 版本。保留原版 newlib C 的格式解析、整数参数读取、字段布局和字符串转换。浮点字段复用 K64 的 binary64 与 x87 格式化代码。字段宽度、字符串精度、%n 和返回值按宽字符计，文件位置按 UTF-8 字节计。浮点字段宽度上限 4,096，精度上限 1,074。暂缺位置参数、本地化分组及宽字符格式化输入。

[宽字符专项](../tests/stage2-desktop/check-ktcc-wchar.py)通过 28 条命令，验证八个运行库单元的 85 个函数和两个内联入口。四种编译与链接方式均检查中文、四字节字符、嵌入零、缓冲区截断、非法编码和 64 位数值。只引用 swprintf 时也能自动解析依赖。随盘 90 份 newlib C 文件和四个头文件与原版逐字节相同。两代自举编译器均为 1,464,928 字节且内容一致。libc.def 的 175 个符号、libtcc 的 19 个接口及 19 项 ABI 回归通过。

[编译器栈检查](../tests/stage2-desktop/check-compiler-stacks.py)修正原版 Pascal 编译器成为默认入口后遗留的路径假设。KTCC、XDPKC、C-- 三个 C 前端仍须保留 16 MiB 栈。Pascal 自举版 XDPK 使用自己的启动头，测试核对安装映射和原生单元路径。两版 Pascal 编译器分别编译运行原版 Hello，连同 2,048 层 C 表达式、失败回滚和 C-- 示例共十条客机命令通过。

[CEDIT](../user/cedit/README.md)新增原版 Tabs.ob07 和 CEdit.ob07，Oberon-07 处理标签管理、重复路径判定、书签和块编辑后的标记位置。四个标签各有 32 个书签，可双向循环跳转。客机 OB07、宿主交叉编译及 fasm2 核对通过，文档与块处理代码分别为 29,149 和 1,566 字节。CI 增加八份原文件的逐字节比对。未运行编辑器。双击空白处新建标签、中键关闭和变宽标签滚动仍待移植。

[OBJCONV](../user/objconv/README.md#gnu-thin-archives)以原版 C++ 为基础，支持 GNU 薄归档的 x86-64 ELF、AMD64 COFF 和 BigObj 外部成员。按归档目录解析相对路径，按当前文件大小读取，并保护输入及外部成员。转换写出独立普通库。暂不支持多层薄归档，全部外部成员必须可读。两项工具链回归共通过 142 条命令，其中 75 项验证出错后保留原输出。LLVM 检查索引，LLD 链接的代码段与直接输入一致。

[开发 RAM 盘静态核对](../tests/stage2-desktop/check-ventoy-image.py)覆盖 3,197 个文件。515 个不同的应用和七个不同的驱动服务均为原生 64 位。50 条动态库路径、860 项导入、四个独立目标文件和 25 条静态库路径下的 288 个 AMD64 成员通过检查。原版固定路径 243/243，显式开发文件 51/51，快捷方式 36/36。

## 1451. 宽字符格式化输入、CEDIT 多文档与薄归档转换

[KTCC](../user/ktcc/README.md#wide-strings-and-utf-8)在原版 newlib C 基础上加入 wscanf、fwscanf、swscanf 和三个 va_list 版本。复用格式解析和整数进制判断，直接用 64 位累加器读取长整数。浮点输入与已有运行库共用十进制和十六进制解析。字段宽度和 %n 按输入字符计数，窄字符串目的区须为每个字符预留最多四个 UTF-8 字节。暂不支持按位置编号的参数。

[宽字符专项](../tests/stage2-desktop/check-ktcc-wchar.py)通过 33 条客机命令，覆盖九个运行库单元、91 个函数及两个内联入口。自动链接、显式 libc.a、自举 KTCC 和 libtcc 均通过。另测单独引用 swscanf 的两种链接方式。随盘 96 份 newlib C 文件和四个头文件与原版逐字节一致。连续两代 KTCC 均为 1,491,488 字节，内容一致。流扫描、十六进制浮点、libc 导出及 libtcc 回归通过。

[CEDIT](../user/cedit/README.md)用原版 Oberon-07 的标签布局与事件代码恢复变宽标签、滚动箭头、双击空白处新建和中键关闭。标签上限从 4 提至 32，文档和撤销区按需分配物理页，关闭时释放。宿主与客机 OB07 生成的文档和块处理代码分别为 32,575 和 1,566 字节。fasm2 两次组装一致，T_EDIT 成品不变。当前仍采用固定画布和 8 像素字格。仅编译和静态核对，未运行编辑器。

[OBJCOPY 和 STRIP](../user/objcopy/README.md)共用 C 实现，按归档目录查找 GNU 薄归档的 AMD64 外部对象，支持按偏移引用普通库中的成员。写出自包含普通库并重建符号索引。多个输入共用外部文件时，写入前核对输出路径，避免改写尚未使用的成员。暂不支持薄归档嵌套薄归档。五组客机回归共 309 条命令通过，其中 57 条覆盖薄归档。LLVM 核对符号目录，KTCC 跨成员链接的程序返回 42。

[开发 RAM 盘静态核对](../tests/stage2-desktop/check-ventoy-image.py)覆盖 3,204 个文件。984 条应用路径对应 515 个不同的原生 64 位程序，8 条驱动服务路径对应 7 个不同的原生 64 位服务。50 条动态库路径、860 项静态导入、四个独立目标文件和 25 条静态库路径下的 289 个 AMD64 成员均通过。原版固定路径 243/243，显式开发文件 51/51，快捷方式 36/36。

## 1452. KTCC 区域设置与日期格式、CLINK 行号和 CEDIT 滚动

[KTCC](../user/ktcc/README.md#wide-strings-and-utf-8)启用原版 newlib 的 MAKE_WCSFTIME 分支和宽字符日期表。wcsftime 支持中文与四字节字符、ISO 周历及 64 位时间戳。沿用 K64 的 UTC 时钟，%s 在副本上调用 mktime。原版 libc.obj 的窄字符 strftime 保留原有格式行为。新增 locale.h，沿用 newlib C 的类别切换、组合名和回滚逻辑。setlocale 和 localeconv 支持 C、POSIX 和 C.UTF-8，空名称选择 C.UTF-8。没有地区语言包，切换名称不改变 UTF-8 编码与 C 排序规则。

[运行库专项](../tests/stage2-desktop/check-ktcc-wchar.py)的 38 条客机命令覆盖 11 个单元中的 94 个函数和两个内联入口。两种链接方式分别与 Python 独立计算的 3,600 个日期样本对照，覆盖 400 年中每个年界和 3 月 1 日。另测六个类别的查询、恢复、错误回滚和 lconv 全部字段。99 份 newlib C 源文件与七个头文件和上游逐字节相同。两代自举编译器均为 1,539,664 字节，内容相同。libc 导出、libtcc 和编译器再生成检查通过。客机编出的 XD Pascal 和 C-- 分别成功编译运行原版 Hello 与 Base64 示例。

[CLINK](../user/clink/README.md)原版合并对象时清空传统行号表。原生 C 版沿用 binutils 的重定位规则，保留 AMD64 COFF 与 BigObj 的行号及函数辅助记录。每个合并节最多 65,535 条，未扩展 CodeView 或 DWARF。122 条客机命令通过，含 31 条新增命令。LLVM 核对行号和函数记录，LLD 验证三组链接结果的代码段与直接链接相同。

[CEDIT](../user/cedit/README.md)复用原版 Scroll.ob07、CEdit.ob07 和 Text.ob07，加入双轴滚动条、箭头连发、拖动与滚轮操作。每个标签独立保存视口，键入后重新跟随光标。固定布局下滑块离开客户区即结束跟踪。九份原件核对通过。客机和宿主 OB07 生成的文档代码为 37,622 字节，块处理代码为 1,566 字节。fasm2 复验通过。未在本地启动编辑器。旧提交 f38eb040 的 open-paths 保存检查超时，后续 CI 将分开等待编辑和保存状态，并在内容不一致时报告首个差异字节。原因尚未确认。

[开发 RAM 盘静态核对](../tests/stage2-desktop/check-ventoy-image.py)覆盖 3,212 个文件，含 515 个不同的原生应用和七个不同的驱动服务。50 条动态库路径、860 项静态导入、四个独立目标文件及 25 条静态库路径下的 291 个 AMD64 成员均通过。原版固定路径 243/243，显式开发文件 51/51，快捷方式 36/36。

## 1453. 64 位对齐分配、原版 newlib 直接编译和编辑器尾部修复

[内核私有区](../kernel/app/memory-blocks.inc)新增 10.94 和 10.95。前者按绝对虚拟地址对齐，支持立即分配和首次访问时分配。对齐值为 1 字节至 8 GiB 范围的二次幂。扫描时跳过横跨候选地址的存活块，对齐空隙仍可用于其他分配。后者只接受存活块首地址，返回按页取整的虚拟长度，交还物理页不改变长度。单进程私有区上限仍为 8 GiB。

[KTCC](../user/ktcc/README.md#large-private-allocations)复用原版 newlib 的 malloc、free、calloc 和 realloc 包装函数。calloc 检查乘法溢出，复用内核分配物理页时的清零结果。新增九个分配接口，含 aligned_alloc、posix_memalign 和 reallocarray。102 份 C 文件和九个头文件逐字节核对通过。客机可用 heap.rsp 直接编译三份原版分配源码，生成含四个全局定义的 AMD64 可重定位对象。

[内存专项](../tests/stage2-desktop/check-ktcc-memory64.py)在 5,121 MiB 客机运行 11 条命令，两种链接方式均通过。覆盖 8 GiB 对齐、跨 4 GiB 读写、间隙复用、交还后读零、分配失败和稀疏搬迁。高端内存回收、libc 导出、libtcc、流和编译器自举通过。两代自举编译器均为 1,546,272 字节且内容相同。55 份 SDK 项目配方均编译为独立原生程序。客机编出的 XD Pascal 和 C-- 通过 Hello 和 Base64 示例。

[OBJCOPY 和 STRIP](../user/objcopy/README.md)在 AMD64 COFF 与 BigObj 中保留传统行号表和函数辅助记录。149 条客机命令通过，10 次对照链接的代码段与 LLD 直接链接相同。保留行号时尚未支持重排节内字节或显式重命名 .bf、.ef、.lf。[Lua 和 Luac](../user/lua/README.md)的宿主再生成流程固定了私有 C 运行库接口。LLVM 18 生成结果与使用同一编译器和旧依赖的原移植一致，fasm2 组装的两个原生程序各 148,554 字节。

[CEDIT](../user/cedit/README.md)复用 Oberon-07 的原版选词和鼠标处理逻辑，加入双击选词、Shift 扩选、拖选及越界滚动。尚未移植右键菜单和拖动已选文字。旧版 BYTE 变量使用 SYSTEM.PUT 时写入整个 64 位整数。[核心回归](../tests/stage2-desktop/check-cedit-core.py)独立复现缩进后文件尾出现 14 个零字节，两个复制方向改为 SYSTEM.PUT8 后通过原操作序列、384 组重叠移动和 320 KiB 边界检查。宿主和客机 OB07 编译结果一致，文档核心 39,066 字节，块操作 1,566 字节。FB2 阅读器的检索副本也改为单字节写入。未在本地启动普通应用。桌面文件保存和窗口交互仍待远端回归。

[开发 RAM 盘静态核对](../tests/stage2-desktop/check-ventoy-image.py)覆盖 3,222 个文件，含 515 个不同的原生应用和七个不同的驱动服务。50 条动态库路径、860 项静态导入、四个独立目标文件及 25 条静态库路径下的 292 个 AMD64 成员均通过。原版固定路径 243/243，显式开发文件 51/51，快捷方式 36/36。

## 1454. KTCC 原版字节串函数、COFF 调试标记和 CEDIT 命令菜单

[KTCC](../user/ktcc/README.md#byte-string-extensions)增加 21 个字节串与内存接口。原版 newlib 的 23 个 C 文件和 str-two-way.h 由 bytes.rsp 在客机直接编译，也以七个单元供 KTCC、libtcc 和 libc.a 链接。memmem 和 strcasestr 使用原版 Two-Way 搜索。长模式串从 32 字节开始用位移表。memrchr、rawmemchr、mempcpy 等使用 64 位 long 的对齐分支。strsep 对空余串返回空指针，swab 在长度为奇数时把末字节置零，均沿用上游语义。

[字节串专项](../tests/stage2-desktop/check-ktcc-bytes.py)核对四种链接方式。每种对照 Python 生成的 2,048 组搜索结果，另测 1,024 组长度和地址偏移以及跨 4 GiB 的反向查找、复制与搜索。检查全部 21 个外部引用、直接合并的目标文件及归档符号。125 份 newlib C 源文件和十个头文件与原版逐字节相同。19 个可选运行库单元及分配包装代码核对通过。两代自举 KTCC 均为 1,578,480 字节，逐字节相同。55 个 SDK 项目、内存专项、原版 libc 导出、libtcc、XD Pascal 和 C-- 编译示例通过。

[OBJCOPY 和 STRIP](../user/objcopy/README.md)在删除局部符号时保留存活函数的 .bf、.lf、.ef 调试记录，识别字符串表中的短名。删除 .bf 会删除对应子记录，单独删除 .lf 只移除行计数。TagIndex 为零时仅接受同节紧邻的关联。暂不支持重命名这些标记。97 条 COFF 客机命令通过，12 个中间产物的代码段与 LLD 对照一致。

[CEDIT](../user/cedit/README.md)复用原版 Menu.ob07 和 CEdit.ob07，实现撤销、重做、剪切、复制、粘贴、删除、全选七项右键命令及键盘导航。菜单在客户区内绘制。十份原件核对通过。宿主与客机 OB07 生成的文档核心均为 41,685 字节，块操作 1,566 字节。核心测试覆盖禁用状态、边缘定位、按下释放及键盘循环。未在本地启动普通应用，剪贴板的桌面交互待 CI 验证。

## 1455. 原语言驱动服务和原生请求校验

[K10TEMP](../drivers/sensors/k10temp.c) 的服务主体从手写汇编恢复为 C。保留原版驱动文件，直接编译其中的温度记录、read_temp_info 和 read_all_info。每次请求用内核快照读取同一节点的全部温度和阈值。PCI、SMN 访问和校准继续由内核执行。[寄存器夹具](../tests/stage2-cpu/k10temp-service.inc)调用同一份编译代码，验证两个节点对应的 13 个字段、负温度、缺失通道、节点越界和请求的高 32 位。仅替换了系统调用入口，未实测物理传感器。

[TEST_DRV](../drivers/examples/generate-oberon.py)恢复原版 Oberon-07 示例的服务过程，从原件提取请求结构与加法操作，按原生 SysV AMD64 约定接收请求和输出指针。操作码与长度为 64 位，整数输入与结果仍为四字节。宿主和客机 OB07 编译的回调均为 310 字节，与 fasm2 组装结果逐字节一致。404 组请求对照 C 示例，覆盖进位、错误码、长度高位和输出保护字节。服务登记及消息循环继续使用公用汇编入口。未在桌面加载示例。

[开发 RAM 盘静态核对](../tests/stage2-desktop/check-ventoy-image.py)覆盖 3,249 个文件，含 515 个不同的原生应用和七个不同的驱动服务。50 条动态库路径、860 项静态导入、四个独立目标文件及 25 条静态库路径下的 299 个 AMD64 成员均通过。原版固定路径 243/243，显式开发文件 51/51，快捷方式 36/36。[安装产物语言清单](PORT-LANGUAGES.csv)中上游标为 C、当前标为纯汇编的记录为零。统计不覆盖编入内核的驱动和原语言待确认的程序。

## 1456. KTCC 浮点原子操作、C-- 类型化内存访问和 CEdit 输入

[KTCC 和 libtcc](../user/ktcc/README.md) 支持 C11 的 `_Atomic(float)` 和 `_Atomic(double)`。比较交换按位区分正负零和 NaN 的载荷，复合赋值及浮点 fetch_add、fetch_sub 扩展用 CMPXCHG 循环实现。GNU 通用原子接口支持按大小对齐的 1、2、4、8 字节标量、结构体和联合体，比较失败时回写实测值。C11 原子聚合类型、long double、16 字节对象和指向变长数组的原子指针运算仍未支持。

[GNU 专项](../tests/stage2-desktop/check-ktcc-atomic.py) 40/40 和 [C11 专项](../tests/stage2-desktop/check-ktcc-stdatomic.py) 37/37 通过，包含 41 个错误输入，均未覆盖原输出。另核对了双线程竞争、libtcc 和自举编译器的目标文件。Clang 18 对原子整数的 `17 -= 1.25` 先将右值转成整数。此例单独按普通 C 表达式先计算再转换，KTCC 得到 15，同时覆盖负数方向。两代客机自举 KTCC 均为 1,581,680 字节，逐字节一致。55/55 个 SDK 项目编译通过，客机重建的 XD Pascal 和 C-- 分别通过 hello.pas 和 Base64 测试。

[C--](../user/cmm_compiler/README.md) 的 DS、ES 各支持九种原版类型。地址扩为 64 位，访问宽度沿用原版。客机验证了超过 4 GiB 的地址、实际读写字节、交换和原版 RGB 示例。目前使用平坦地址空间，未支持 CS、SS、FS、GS 段访问。

[CEdit](../user/cedit/README.md) 的 Oberon-07 输入代码恢复自动配对括号、Ctrl+U/L 大小写转换、选区字符与行数统计和反向选区的撤销重做。自动配对默认关闭，仅在本次会话生效，粘贴保持原文。五组核心测试通过，宿主和客机编译的文档核心均为 43,087 字节，块操作为 1,566 字节。未启动普通桌面应用。语言核对覆盖 599 个安装产物和 1,074 条路径。

## 1457. KTCC 自动分配 XMM、AMD64 符号范围和 CEdit 查找预览

[KTCC 和 libtcc](../user/ktcc/README.md) 内联汇编的 `x` 约束可从 XMM0 到 XMM15 分配寄存器。支持提前写入、读写操作数、具名或编号绑定和显式破坏列表。`xm` 输入在寄存器用尽时回退到内存。32 位和 64 位标量保留位模式，16 字节结构体通过 MOVDQU 读写。补齐标量单精度、双精度及打包双精度算术和转换等 27 条指令。尚未实现 GCC 向量类型、向量调用约定或通用 AVX 指令支持。

[SIMD 专项](../tests/stage2-desktop/check-ktcc-simd.py) 在原版 Mesa 10.6.0 的 _mm_shuffle_epi8 函数中以 16 字节结构体表示 __m128i，保留原函数体。256 组掩码共 4,096 个输出字节均符合预期。另核对原版 FFmpeg 2.8 Snow 的 12 种宽度。KTCC 与 fasm2 的 462 条指令共 2,233 字节完全一致。45 条客机命令覆盖 23 条非法指令、七个无效约束、失败后目标文件保护、libtcc 和自举编译器。两代 KTCC 均为 1,585,360 字节，逐字节一致。136 条 AS/LD 命令、15 组混合参数调用、55 个 SDK 项目编译和客机重建的 XD Pascal 及 C-- 示例通过。

[CEdit](../user/cedit/README.md) 在 Oberon-07 中复用原版搜索逻辑，查找框输入时预览匹配位置，选中完整标识符时提示其他同词。40 KiB 位图缓存匹配范围，预览保留原有选区、滚动位置和编辑历史。自动同词提示上限为 127 个字符，按默认文件类型配置决定大小写，尚未动态读取修改过的语言配置。六组核心测试通过，宿主与客机编译的文档核心均为 44,939 字节。未启动桌面应用，像素检查待 CI 验证。

[OBJCOPY](../user/objcopy/README.md) 对 AMD64 COFF 和 BigObj 支持 `-L`、`-G`、`--globalize-symbol` 和 `--strip-unneeded-symbol` 及其列表形式。保留重定位和弱别名依赖，重建库导出索引，在发布前拒绝重复提升或 COMDAT 绑定修改。未将这些操作扩展到短导入和 PE 映像。90 条 AMD64 命令和 31 条模式匹配命令通过，16 个产物与 LLD 的代码段一致。另通过 23 条大文件及错误恢复命令，覆盖 65,279 节的 COFF 和 104,865 节的 BigObj。

开发 RAM 盘静态核对通过。3,249 个文件中有 515 个内容不同的原生应用及七个独立驱动服务，原版固定路径 243/243。应用语言审计覆盖 481 项有上游语言记录的应用，其中纯 C 来源 71 项均保留 C 主体。34 项原版来源待确认。

## 1458. KTCC 的 SSE 接口、OpenJPEG 原版变换和 COFF 弱定义

[KTCC](../user/ktcc/README.md) 为原生 x86-64 定义 `__SSE__` 和 `__SSE2__`，安装四个头文件，共 114 个 SIMD 接口。16 字节且声明对齐至少 16 字节的结构体赋值用一对 MOVDQU，先读完整对象再写回。向量值在 C 层使用对齐记录，跨编译器用指针传递。尚未支持 GCC 向量表达式及其按值调用约定。SSSE3 和 SSE4.1 仍由调用方判断 CPU 能力。

[客机回归](../tests/stage2-desktop/check-ktcc-simd.py)用 KTCC 和 Clang 各自的头文件编译[同一份 C 源码](../tests/stage2-desktop/ktcc-intrinsics.c)，128 组输入输出一致。485 条汇编指令的 2,391 字节与 fasm2 一致。保留原版 Mesa 10.6.0 的 sse_minmax.c、streaming-load-memcpy.c 和 u_sse.h，适配平台头文件并提取 llvmpipe 三个掩码辅助函数。两种字节重排路径均通过，每轮覆盖 256 组重排、1,024 组边界掩码、364 组极值和 3,584 组流式复制。未构建完整 Mesa。两代自举 KTCC 均为 1,586,032 字节，逐字节相同。55 个 SDK 项目全部编译通过。

[OpenJPEG 1.4](../tests/stage2-desktop/check-ktcc-openjpeg.py) 去掉适配层强制关闭 SSE 的设置。安装库和客机 KTCC 使用原版逆颜色变换和 9/7 小波 SSE 代码，单独的 TinyCC 编译标量路径。18 个编译单元、21 个公开入口和 12 份交叉解码码流通过。开发 RAM 盘静态检查覆盖 3,253 个文件，515 份应用二进制和七个独立驱动服务。

[旧构建 d6fb4bd7](https://github.com/myzhan/kolibrios64/actions/runs/53151397817/job/164591173273) 的 ssl_client1 安装包比该轮客机链接结果少 336 字节。原生成流程只在重建外部库时刷新样例。现将四个样例纳入 KTCC 运行库的完整生成和检查流程。用客机重新编译和链接当前客户端，全部 941,112 字节与安装包相同。未在本地运行网络客户端。

[OBJCOPY](../user/objcopy/README.md) 为 AMD64 COFF 和 BigObj 添加 `-W`、`--weaken`、符号列表及通配符，保留原定义为私有后备。核对重定位、调试行号、归档索引、地址显著性表和 CLINK 强定义覆盖。104 条 AMD64 命令、31 条模式命令和 23 条大文件及错误恢复命令通过，23 份中间结果的代码段与 LLD 一致。没有重定位的直接调用不能改向，弱符号自身不触发归档提取。COMDAT、短导入和 PE 映像暂不支持此操作。

[CEdit](../user/cedit/README.md) 恢复查找、替换和跳转字段的 Tab 与 Shift+Tab 循环、独立 UTF-8 草稿、F3 面板内查找和反向搜索。仍逐个显示字段，保留 Ctrl+H 两步替换。七组文档核心测试通过，宿主和客机编译的文档核心均为 46,740 字节。未启动普通应用，桌面交互待远端验证。

## 1459. KTCC 的 128 位向量调用约定、COFF 节操作与 CEdit 保存选项

[KTCC](../user/ktcc/README.md) 的 `vector_size(16)` 和 `__vector_size__(16)` 支持 16 字节向量、按元素读写、等宽向量转换及部分 SSE2 算术。按 AMD64 的 SSE 和 SSEUP 分类，向量的两个半部共用一个 XMM 寄存器，两个普通 double 字段仍用两个寄存器。变参序言保留整个 XMM 槽位。同步重建 C 运行库、受影响的库和客户端，以及 SQLite 命令行快照。尚未实现其他向量宽度、隐式标量广播和全部 GCC 向量运算。

[向量专项](../tests/stage2-desktop/ktcc-vector.c) 分开编译调用者和被调用者，双向核对 KTCC 与 Clang 的返回、回调、结构体、联合体、寄存器用尽和变参。69 条 SIMD 命令、15 条混合参数命令、31 条变参命令和 24 条标量模式命令通过。核对 Mesa 原版 OpenCL 头中的 10 条向量声明、485 条 fasm2 指令编码及 114 个内置接口。OpenJPEG 的 12 份码流交叉解码通过。第二次自举生成的编译器与第一次逐字节相同，均为 1,589,072 字节。自举生成的 XD Pascal 和 C-- 分别编译运行原版示例。55 份 SDK 构建脚本均生成独立原生程序。客机重建的 ssl_client1 与打包副本逐字节一致，本地 TLS 客户端回归通过。

[OBJCOPY](../user/objcopy/README.md) 的 `--add-section`、`--update-section` 和 `--dump-section` 支持 AMD64 COFF 和 BigObj 可重定位对象。覆盖资源、符号、归档索引、重定位保护和大节号，134 条常规命令、25 条大文件及错误恢复命令和 4 组 LLD 链接比对通过。代码节及带行号的节只允许等长更新。归档导出需先提取单个成员。

[CEdit](../user/cedit/README.md) 恢复原版 Oberon-07 的保存时清除行尾空格与制表符选项，默认开启。关闭 Options → Trim at save 可保留行尾空白。开关在本次会话生效，保存不改动内存文本和撤销记录。8 组核心测试与 4 份完整文件比对通过，宿主和客机编译的文档核心均为 47,196 字节。未运行普通桌面应用，交互结果待远端验证。

开发用 FAT 文件系统核对通过，原版固定路径 243/243、开发文件 51/51、快捷方式 36/36，包含 515 个独立 x86-64 应用、7 个驱动服务和 25 个静态库中的 299 个 x86-64 对象。未制作真机镜像。[验收表](PORTING-SCORE.md) 记录较早提交 `9c092589` 的完整远端结果，本批另行跟踪。
