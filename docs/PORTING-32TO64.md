# KolibriOS 32 → 64 位移植变更史

> 本文档由项目「变更史官」角色维护，记录从 32 位 KolibriOS 到 64 位实现的主要变化。
> 每项变化按四段式记述：**32 位做法 → 64 位做法 → 变更理由 → 证据文件**。
> 第 43 节记录 FAT32 切换。更早章节保留当时的存储实现和验证结果。
> 只记录已验证事实：以两个仓库的当前源码、契约断言与构建/测试脚本为准；
> 无法在仓库内核实的内容明确标注「待核实」，不作臆断。
>
> 路径约定：`kolibrios64/…` 相对 64 位仓库根（本仓库），`kolibrios/…` 相对
> 32 位基线仓库根（`../kolibrios/`，只读对照）；`fasm2/…` 相对 `../fasm2/`。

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
  **STAR=(0x20<<48)|(0x08<<32)**，SFMASK=0x200 恰清 IF，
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
- Calendar 的系统日期设置、本地化和原版 CPU 的使用率统计留待后续移植。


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

- 系统调用 13 的操作 21 到 24 提供 UDP 绑定、发送、接收和关闭。每个进程可独立占用一个端点，支持按需分配本地端口、校验和、返回来源地址和端口，以及进程退出清理。每个端点各缓存一份待发和待收数据报。参照 [RFC 768](https://www.rfc-editor.org/rfc/rfc768.html)。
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

TCP 位于 `kernel/net/tcp.inc`，通过现有网卡驱动收发 IPv4 包。最多八个连接槽，每个进程一个主动连接，握手、超时重传、按序交付、对端 MSS 和窗口、半关闭与退出回收均有实现。每条连接接收缓冲 8 KiB，同时最多一个未获确认的发送段。监听端口、选择确认、窗口缩放与完整拥塞控制仍待实现。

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

监听器和连接共用八个槽。单个监听器的 backlog 可设为 1 到 7。QEMU 用独立网段检查握手、积压限制、随第三次握手到达的数据、关闭监听器后保持已接受连接，以及 FIN 握手。现有客户端用例继续覆盖重传、部分确认与零窗口。

## 128. 原生进程间管道

原版 POSIX 层通过 `pipe2`、文件描述符和 4 KiB 环形缓冲传递字节流。64 位版在原生进程系统调用 10 的子功能 18–22 提供创建、读、写、关闭和向直接子进程移交端点。每个端点在所属进程的线程间可用，进程退出时自动关闭。缓冲为空或空间不足时可以等待，也可以请求立即返回。关闭写端后可读完剩余数据再收到 EOF，读端关闭后写入返回管道断开错误。

内核有 8 个管道槽。每个缓冲为 4096 字节，单次不超过 4096 字节的写入要么写完，要么等待或返回。原生接口和返回约定见 [pipe.inc](../user/common/pipe.inc)。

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

原生系统调用 13 子功能 68 校验日期和时间，保留 RTC 的二进制／BCD 和 12／24 小时模式。SNTP 客户端校验源地址、源端口、响应版本和请求对应的时间戳，并用 RTC 日期展开 2036 年后回卷的 NTP 秒数。客户端使用服务器发出时间，亚秒级时钟校准待补。

## 135. DHCP 自动获取 IPv4 配置

原版 Zeroconf 可通过 DHCP 获取接口地址、子网掩码、网关和 DNS。64 位版的 Network devices 增加 **DHCP (F4)**，在当前网卡上执行 Discover、Offer、Request、ACK。仅在确认租约后一次性更新四项设置。超时、服务器拒绝或手动接管时可保留或继续使用静态设置。原生系统调用 13 的子功能 69 和 70 分别启动获取和报告状态。

该阶段使用用户触发的一次性获取。启动自动获取、IPv4 链路本地地址回退和后台续租分别见后续章节。

## 136. IPv4 开机模式与 NETWORK.INI

启动时读取启动卷的 `/SETTINGS/NETWORK.INI`。选中的网卡使用原版的 `[ip1]`，该节没有模式时读取 `[ip?]`。识别静态 IPv4、DHCP、自动配置和禁用 IPv4。`dns_type=static` 可保留手工 DNS。初始镜像使用静态配置，启动 DHCP 失败时保留有效的静态后备设置。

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

Ctrl+F 按 ASCII 和 CP866 的大小写规则查找，F5 从光标继续并可回绕。Ctrl+H 输入查找项和替换项，每次替换一个匹配，替换项可以为空。原生 F2、F3、F4 文件快捷键继续使用，Ctrl+O 和 Ctrl+S 也可打开和保存。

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

PCI IDE 和 SATA AHCI 可识别 ATAPI 光驱，查询已插入数据盘容量，并把 2048 字节逻辑块交给现有 ISO9660／Joliet 读取层。光盘会作为只读物理卷出现在 Files 的 F6 列表，也可通过 `/cd0/1/` 或 `/sr0/1/` 访问。HDDInfo 显示相应的 ATAPI 传输方式。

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

原生 TCP 同时容纳 16 个活动套接字。主动关闭完成后，内核把连接四元组、序列号及应答状态移到独立的 256 项 TIME_WAIT 表，继续在 120 秒内识别并应答重发的 FIN。这样即可回收收发缓冲，让 FTP 重用被动端口并持续接受新连接。预留表用尽时，现有记录及等待时间会得到保留。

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

原生 `SYS_WAIT_EVENT` 可同时等待窗口输入、进程邮箱、指定管道可读和指定子进程退出。无数据时线程交回 CPU。邮箱消息、管道数据和子进程退出码继续通过原有接口读取。管道写端关闭时，读端也会收到可读事件，以便取到 EOF。等待指定管道或子进程前，内核验证端点所有权和父子关系。[原生事件接口](../user/common/events.inc)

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

扬声器驱动增加了按进程查询待播时长及取消队列的接口。MidAMP 通过该接口保留暂停位置，并以短批次续播。播放期间若有其他进程正使用扬声器，MidAMP 等待设备空闲。SMPTE 计时、目录批量添加、卡拉 OK 歌词和原版皮肤仍待移植。 [MIDI 文件规范](https://midi.org/standard-midi-files)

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

Docky 使用原版 32×32 图标与默认快捷方式顺序。快捷方式支持编辑名称、原生程序路径、参数和图标，可添加或删除，最多 16 个。配置保存至 `/SETTINGS/DOCKY64.CFG`，保存后即时生效。原版 KGB 保留图标和名称，待对应应用移植后接通。任务栏设置见第 249 节。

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

原版 `lsmod` 遍历已装载的驱动服务链表。64 位内核目前静态链接驱动，原生接口公开名称和状态，驱动的运行时装载和卸载仍待移植。[驱动对照](DRIVER-COMPATIBILITY.md) · [测试文档](TESTING.md#原生驱动清单)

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

这一阶段覆盖基记录内的普通数据流及驻留属性。外部空目录、稀疏和命名流的回收见第 373、374 节。内部索引键删除、树重平衡、递归删除、扩展记录回收和 NTFS 硬链接创建仍待移植。[测试命令](TESTING.md#ntfs)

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
