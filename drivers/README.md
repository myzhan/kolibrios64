# 64 位驱动服务

本目录存放可按需加载的原生服务。直接操作寄存器、中断和 DMA 的硬件驱动仍在 [kernel/drivers](../kernel/drivers)。内核只负责服务登记和跨进程的数据传递。每个服务使用独立的 Ring 3 进程，扩展名沿用原版，文件格式为 K64APP01。

## 试用

在运行框输入 `loaddrv asm_drv`。打开 Services 或在 Shell 运行 `lsmod`，可看到 `asm_drv`。输入 `loaddrv -u asm_drv` 可卸载它。LoadDrv 的结果显示在调试板。

在 CMD 输入 `drv_test`，按 1 选择汇编示例，按 2 选择 C 示例。两个选项分别通过名称和完整路径加载服务，将 43 和 532 作为两个 32 位整数传入。程序会显示返回值并检查它是否为 575。退出测试程序后服务仍然驻留。另可用 `loaddrv test_drv` 加载 [Oberon-07 示例](examples/upstream/drv.ob07)。三个示例都保留两个 32 位整数相加的协议。原版 Oberon 过程由 OB07 编译为 AMD64 代码，使用 64 位地址和长度字段，结果写入四个字节。

## 编写服务

以 [asm_drv.asm](examples/asm_drv.asm) 或 [c_drv.c](examples/c_drv.c) 为例。[service.inc](service.inc) 提供入口、注册、请求循环和退出处理。模块提供以零结尾的 `service_name` 和遵守 System V AMD64 调用约定的 `service_proc`。修改 C 源码后在仓库根目录运行 `python3 drivers/examples/generate.py`，再用项目的 fasm2 构建。生成的 [c_drv.inc](examples/c_drv.inc) 随源码保存。

- 服务名区分大小写，最多 15 个 ASCII 字母、数字、下划线或连字符。文件名去掉扩展名后必须等于注册名。
- 处理函数的 RDI 指向请求，RSI 指向结果缓冲区，RDX 为内核记录的调用线程 TID。先检查操作码、输入长度和输出容量。成功时 EAX 返回写入的字节数，失败时返回负错误码。输入和输出各最多 4096 字节。
- 流式服务可用 `define DRIVER_PUMP 函数名` 在每次接收前处理设备队列。返回非零时轮询请求，空闲时让出一个时钟节拍。返回零时阻塞到下一次请求或卸载。
- 需要启动参数时，在 include 前用 `define DRIVER_INIT 函数名` 指定初始化函数。RDI 指向以零结尾的参数，EAX 非零则终止注册。`define DRIVER_EXIT 函数名` 可指定正常卸载时的清理函数。
- 每个服务同一时间接受一个请求，忙时返回 -12。请求等待上限为 500 个系统时钟节拍。驱动退出后旧句柄失效。内核最多登记 8 个服务，并受系统剩余进程槽限制。

支持正值错误码的服务可在包含入口前指定 `define DRIVER_SEPARATE_STATUS 1`，此时 EAX 返回有符号状态，EDX 返回有效输出字节数。

用 `python3 -B drivers/examples/generate-oberon.py --verify --image build/drivers/test_drv.sys` 在客机重编译 Oberon 示例，核对驱动入口和 fasm2 生成的代码。独立测试比较 C 和 Oberon 两个回调的返回值及输出范围。

## 临时盘

[tmpdisk.sys](disk/tmpdisk.asm) 通过原版 IOCTL 0 查询版本 1，1 创建盘，2 删除盘。创建请求是紧密排列的四字节扇区数和一字节盘号，删除请求只传盘号。每扇区 512 字节，容量从 33 MiB 到 1024 MiB，可按单个扇区递增。盘号 0 至 9 分别对应 `/tmp0/` 至 `/tmp9/`。已占用或不存在的盘号返回 2。打开文件占用卷时，删除返回 -12。

驱动与桌面 TmpDisk 使用相同的内核卷。卸载服务后数据留在内存中，删除卷或重启后数据丢失。C 客户端见 [tmpdisk_work.c](../user/ktcc/tmpdisk_work.c) 和 [sys/tmpdisk.h](../user/ktcc/include/sys/tmpdisk.h)。

## 温度传感器

运行 `amdtemp` 会按原版路径加载 [k10temp.sys](sensors/k10temp.asm)。也可用 `loaddrv k10temp` 按名称加载。没有检测到受支持的 AMD 节点时，服务会在注册前退出。

[服务主体](sensors/k10temp.c)使用 C 实现。生成器从[原版驱动](sensors/upstream/k10temp.c)直接提取结果结构、`read_temp_info` 和 `read_all_info`。每次请求由内核读取一次指定节点的快照，C 服务从同一份快照读取温度和阈值。硬件探测、寄存器访问及型号校准仍在内核。执行 `python3 -B drivers/sensors/generate.py --clang clang-18` 更新编译结果，增加 `--check` 可复核，再用 fasm2 组装。

操作 0 不带输入时读取节点 0，也可传入一个 32 位节点号。输出缓冲区必须正好 52 字节。[13 个有符号整数](../user/common/k10temp.inc) 按顺序表示 Tctl、Tdie、8 个 CCD、Tmax、Tcrit 和滞回温度，单位为千分之一摄氏度，缺项为 -1。

## 主音量和 PCM 混音

`loaddrv SOUND` 加载 [SOUND.SYS](audio/sound.asm)。操作 0 返回版本 0x01000100。操作 6 写入一个有符号 32 位音量值，操作 7 读回当前值，单位为 0.01 dB。主音量沿用原版 Volume 的 11 个档位，范围为 -4790 到 0，间隔 479。超出范围时取边界值，静音读作最低档。设置与桌面快捷键共用同一份状态和 VOLUME.DAT。操作 9 返回当前 DMA 块内的立体声帧位置，空闲或仅支持整块进度时返回 0。

[INFINITY.SYS](audio/infinity.c) 接收 [libsound](../user/ktcc/sound.c) 的请求，最多混合 32 路 PCM。静态缓冲上限为每个 32 MiB，流式缓冲为 64 KiB，环形缓冲按格式分成两个等长区。每次写入最多携带 4088 字节，客户端自动分包。句柄归创建进程所有，环形补数信号发给创建线程。调用者退出后驱动回收私有块。修改混音器源码后运行 `python3 -B drivers/audio/generate.py`，再用 fasm2 构建。

## 调用接口

[drivers.inc](../user/common/drivers.inc) 定义 SYS_SYSTEM 操作码和字段偏移。IOCTL 的指针、服务句柄和长度都是 64 位值。内核向服务复制请求编号、操作码、输入输出长度和输入内容。接收成功时另在 RDX 返回调用者 TID。

| 原版 | 原生操作 | 用途 |
| --- | --- | --- |
| 68.16 | 144 | 按名称加载 /SYS/DRIVERS 下的 SYS 文件，重复加载返回原句柄 |
| 68.21 | 145 | 从 /SYS/DRIVERS/ 或 /kolibrios/drivers/ 及其子目录加载 SYS 或 DLL，可传启动参数 |
| 68.17 | 146 | 提交六个 64 位字段组成的 IOCTL，RAX 返回状态，RDX 返回字节数 |
| 68.30 | 147 | 通知服务退出，等待进程结束 |
| 注册与处理 | 148–150 | 服务主线程注册、等待请求和回复 |
| 68.31 | 151 | 查询服务链表，句柄 0 表示表头，前后链接均为句柄 |
| 非阻塞接收 | 216 | 服务主线程轮询请求，空闲返回 0，卸载时返回 -3 |

服务列表仅包括注册成功的可加载服务。104 号快照还包括当前绑定的内核硬件驱动。
