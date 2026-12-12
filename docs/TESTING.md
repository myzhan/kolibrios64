# KolibriOS64 测试使用指南

所有命令从仓库根目录执行。需要 Python 3 和项目 fork 的 fasm2。默认从同级目录 `../fasm2` 取汇编器，可用 `FASM2_DIR` 指定其仓库，或用 `FASMG` 直接指定主机可执行文件。虚拟机用例还需要 `qemu-system-x86_64`，OVMF 固件由仓库提供。磁盘一致性复核使用 macOS 的 `/sbin/fsck_msdos`，Linux 上可用 `fsck.fat -n`。

## 系统和测试架构

UEFI 引导器加载 64 位内核，传递固件内存图和显示信息。内核的 foundation 依次初始化内存管理、中断、输入、显示、块设备和文件系统，再进入桌面。普通构建由调度器运行 Ring 3 的 Files、CHIP-8 和原生程序。诊断构建启用确定性的开机自检，供宿主读取计数器和复现场景。

| 组件 | 职责 | 测试对应 |
| --- | --- | --- |
| `kernel/boot`、`kernel/core` | UEFI 交接、内核初始化和串口诊断 | 引导契约检查、QEMU 启动诊断 |
| `kernel/drivers` | 硬件初始化、寄存器与 DMA 队列 | IRQ、输入、GOP、VirtIO 块设备以及隔离网络端到端检查 |
| `kernel/cpu`、`kernel/mm`、`kernel/irq` | 处理器状态、页表、异常、中断和计时器 | 布局与保护检查、抢占和 Ring 3 故障用例 |
| `kernel/input`、`kernel/video`、`kernel/desktop` | 键鼠事件、显存输出、窗口合成与焦点 | 输入和像素模型、普通桌面键鼠与 VNC 调整尺寸 |
| `kernel/blk`、`kernel/fs`、`kernel/fsys` | VirtIO 块 I/O、FAT32 目录与簇链、用户态文件接口 | 队列与 FAT32 模型、Ring 3 文件调用、磁盘镜像一致性 |
| `kernel/app`、`user/` | 可执行文件装载、进程线程调度、窗口调用和应用 | CHIP-8 模型、原生探针、Files 和 CHIP-8 的端到端操作 |

宿主模块检查直接读取汇编探针和构建产物，验证接口布局及静态契约。模型负责独立算出磁盘内容、队列行为或期望画面。QEMU 检查器运行真实内核，通过串口、GDB stub、monitor、VNC 或磁盘副本收集证据。镜像生成器为各用例提供固定初始数据，测试在独立镜像上写入结果。

## 测试入口

| 层级 | 入口 | 检查内容 |
| --- | --- | --- |
| 宿主模块检查 | `tests/stage2-*/check.py` | CPU、内存、IRQ、输入、图形、桌面、块设备、FAT32、文件系统调用和应用加载。会编译布局探针，并在临时目录中验证故意破坏的实现能被检查发现。 |
| 宿主模型和引导检查 | `tests/stage2-*/` 下的模型、壁纸和像素检查器，以及 `tools/check-boot-contract.py` | 从独立模型或冻结素材生成期望值，校验 FAT32、VirtIO 队列、CHIP-8、像素和 UEFI 引导契约。 |
| QEMU 启动诊断 | `tools/run-qemu-debug.py --no-freeze` | 校验串口标记及顺序、内核计数器、IRQ、磁盘读取与截图。GDB stub 用来读取内部证据。 |
| QEMU 普通桌面 | `tests/stage2-desktop/check-runtime.py` | 通过真实键鼠操作检查窗口、焦点、无焦点按键处理、后台运行和文件预览。传入 VNC socket 时还校验宿主改变尺寸后的输出像素。 |
| QEMU 原生程序和可写 FAT32 | `tests/stage2-desktop/check-native.py` | 从 Files 启动 Ring 3 探针，检查装载错误、子进程快速退出及其状态回收、线程、futex、共享内存、原生库、进程间管道、IPC、FAT32 变更、空间不足回滚和 Files 操作，再用宿主 FAT32 模型检查磁盘。 |

## 准备构建和磁盘夹具

```sh
K64_NATIVE_TEST=1 OUTDIR=build/test-bin ./build_fasm2.sh
```

构建会生成普通内核、FAT32 的 `disk.img`、`disk-big.img`、`disk-app.img`、`disk-desktop.img` 和 `build/native-test/disk.img`。APP 检查生成 QEMU 诊断所用的 CHIP-8 模型证据。各 QEMU 用例都应从生成的镜像复制一份独立磁盘，复验写入用例时需要重新复制。

## GitHub Actions

分支推送、Pull Request 和手动触发都会执行构建及回归。Ubuntu runner 使用固定版本的 `myzhan/fasm2`，宿主契约和 QEMU 的桌面、存储、平台、网络用例分作五个并行作业。本地运行 `bash tools/check-ci.sh qemu` 仍会执行全部四组 QEMU 用例。全部回归通过后，推送 `v*` 标签会把桌面作业校验的 `KolibriOS64.img` 和 SHA-256 上传到同标签的 GitHub Release。

本地复跑 CI 的检查入口如下。两个阶段共用已构建的镜像。

```sh
K64_NATIVE_TEST=1 ./build_fasm2.sh
bash tools/check-ci.sh host
bash tools/check-ci.sh qemu
```

## 宿主全量检查

下面的命令执行 10 组模块检查和 7 组辅助检查。每个模块有自己的工件目录，适合并行执行。先完成准备构建，再启动检查。

```sh
(
    mkdir -p build/test-host
    status=0
    for check in tests/stage2-*/check.py; do
        module=$(basename "$(dirname "$check")")
        python3 "$check" --out "build/test-host/$module" \
            >"build/test-host/$module.log" 2>&1 || status=1
    done
    for check in \
        tests/stage2-app/chip8_model.py \
        tests/stage2-blk/virtqueue_model.py \
        tests/stage2-fs/fat32_model.py \
        tests/stage2-desktop/check-wallpaper.py \
        tests/stage2-fb/check-gui-judge.py \
        tools/test-boot-contract-checker.py; do
        name=$(basename "$check" .py)
        python3 "$check" >"build/test-host/$name.log" 2>&1 || status=1
    done
    python3 tools/check-boot-contract.py --artifact build/test-bin/BOOTX64.EFI \
        >build/test-host/boot-contract.log 2>&1 || status=1
    exit "$status"
)
```

复验单个模块时直接运行对应的 `check.py`。用 `--verbose` 查看每条断言，用 `--no-fixtures` 快速定位正向检查的差异。涉及检查规则或负向夹具时，复验该模块时要带上夹具。

```sh
python3 tests/stage2-fsys/check.py --out build/test-host/fsys-recheck --verbose
```

## QEMU 启动诊断

宿主 FS 和 APP 检查结束后，执行下面的诊断矩阵。脚本每次构建诊断内核，结束后自动关闭 QEMU。并行运行需要为每个实例传入不同的 `--port` 和 `--art-dir`。

```sh
qemu_diagnostic() {
    name=$1
    image=$2
    shift 2
    art="build/test-qemu/$name"
    mkdir -p "$art"
    cp "build/fs-v1/$image" "$art/disk.img"
    python3 tools/run-qemu-debug.py --no-freeze --display none \
        --disk "$art/disk.img" --art-dir "$art" "$@"
}

qemu_diagnostic storage disk-big.img --fs --fsprobe
qemu_diagnostic app disk-app.img --app --fs --fsprobe
qemu_diagnostic interactive disk-app.img --app-interactive --fs --fsprobe
qemu_diagnostic menu disk.img --menu
qemu_diagnostic five disk-app.img --five --fs --fsprobe
python3 tests/stage2-fb/check-gui-judge.py --five-art-dir build/test-qemu/five
```

`--gui-skip` 是额外的故障夹具。它需要在临时测试副本中将引导器的 `GOP_MAX_MODES` 改为 0，让固件保留原显示模式。常规启动故障先看对应目录的 `serial.log`、`qemu-debug.log` 和 `*-evidence.log`。需要断点时去掉 `--no-freeze`，按脚本输出的入口地址连接 LLDB 或 GDB。

## QEMU 普通桌面

在第一个终端启动桌面。VNC 用于测试调整尺寸，键鼠操作通过 QEMU monitor 发送。

```sh
art="$PWD/build/test-qemu/desktop"
mkdir -p "$art"
cp build/fs-v1/disk-desktop.img "$art/disk.img"
python3 tools/run-qemu-debug.py --desktop --mem 256 --disk "$art/disk.img" \
    --display "vnc=unix:$art/rfb.sock" --art-dir "$art"
```

在第二个终端执行检查。结束后在第一个终端用 Ctrl-C 退出 QEMU。若系统的 Unix socket 路径过长，把工件目录设为较短的绝对路径。

```sh
art="$PWD/build/test-qemu/desktop"
python3 tests/stage2-desktop/check-runtime.py "$art" --vnc-socket "$art/rfb.sock"
```

## QEMU 原生程序和可写 FAT32

普通镜像覆盖大文件、跨目录移动和 Files 操作。近满镜像保留 24 个空闲簇，用来验证覆盖回滚、大文件改名和递归复制失败时的回收，也在根目录扇区边界保留一个旧条目，检查创建文件后它仍不可见。

原生探针检查空邮箱和空管道超时、短接收缓冲保留邮箱事件、管道读事件、写端退出后的 EOF，以及子进程退出事件与退出码回收。启动参数用例检查跨页的 4095 字节参数、末字节恰好落在可读页末尾、未声明长参数的程序拒绝长参数，以及超限和缺页错误。WebView 用例验证新窗口与 Downloader 收到完整的长查询参数。AC97snd 用例另检查停止状态下选择文件、取消和重新打开文件选择器。

```sh
mkdir -p build/test-qemu/native build/test-qemu/near-full
cp build/native-test/disk.img build/test-qemu/native/disk.img
python3 tests/stage2-desktop/check-native.py --prepare-near-full \
    build/test-qemu/near-full/disk.img
```

选择一种镜像启动 QEMU。下面以普通镜像为例，近满用例将 `native` 换成 `near-full`。

```sh
art=build/test-qemu/native
python3 tools/run-qemu-debug.py --desktop --display none \
    --disk "$art/disk.img" --art-dir "$art"
```

在另一个终端运行对应的检查。检查器成功后会关闭 QEMU，然后可以从宿主做只读一致性检查。

```sh
art=build/test-qemu/native
python3 tests/stage2-desktop/check-native.py "$art" "$art/disk.img"
/sbin/fsck_msdos -n "$art/disk.img"

art=build/test-qemu/near-full
python3 tests/stage2-desktop/check-native.py --near-full "$art" "$art/disk.img"
/sbin/fsck_msdos -n "$art/disk.img"
```

主探针还检查父进程把管道写端移交给子进程、阻塞收发、缓冲回卷、读完后 EOF、断管和坏地址拒绝。它从测试镜像装载两页的 `K64LIB01` 模块，调用导出函数，验证非法模块及序号拒绝、卸载和过期句柄。

同一用例装载 `K64LIB02`，验证按名称和序号调用、代码指针与数据指针的重定位、独立实例的数据及零填充页、进程退出释放和地址复用。探针还检查文件读入只能写进数据页，并让子进程尝试执行零填充页，确认内核报告执行权限错误并保留父进程的数据。

`K64LIB03` 用例装载两个分支依赖同一个 `K64LIB02` 底层库的四模块依赖图。通过两次调用的返回值确认分支共用同一份底层状态。用例还检查循环依赖、缺失导出后的槽位回收、容量耗尽，以及关闭后重新打开时状态复位。失败阶段为 `K`。

可执行文件导入用例通过 `PROCESS_SPAWN_CHECKED` 启动带导入表的 `K64APP01`。子程序从第二页的导入槽调用库函数并读写库的 BSS，连续启动两次都须读到全零的初始数据。缺失导出返回 `-3`，磁盘映像中已写入非零值的导入槽返回 `-1`，两种情况均在进入用户态前被拒绝。失败阶段为 `!`。

同一探针还打开桌面随附的 `/LIB/UNICODE.K64`，检查原版码点和字素计数、有效字符宽度、截断与代理项拒绝，以及整段校验时对嵌入 NUL 的处理。失败阶段为 `:`。

加 `--library-sharing` 可运行共享库页用例。两个进程以相反顺序加载同两份库，使用不同地址空间和虚拟槽位。宿主从 QEMU monitor 读取实际页表，确认相同 RX 页映射至同一物理页，并检查重定位字节不同的 RX 页及 RW/NX 数据页各自独立。随后让子进程关闭库并退出，验证父进程的代码和数据仍可用。

文件信息检查在两个几何相同的临时 FAT32 卷上使用位置相同的短目录项。它验证跨卷句柄隔离、同卷已打开文件拒绝修改、属性与时间戳读回、单文件跨卷复制保留元数据、无效缓冲拒绝，以及 Files F10 的保存和取消。递归复制用例另检查目标根目录的属性和时间戳。


原生探针失败时，镜像根目录的 `FAIL.TXT` 记录单字符阶段标识，可在 `native-probe.asm` 和它引用的探针文件中搜索对应的 `r14b` 赋值。桌面像素失败时查看同名 PPM 截图及检查输出。重跑失败项前换一份磁盘副本，避免上次留下的文件影响预期状态。

FAT32 长名称用例使用同一个原生探针。先按本节准备构建应用，再生成带 UTF-16 长名称和损坏目录项的磁盘。

```sh
art=build/test-qemu/long-names
mkdir -p "$art"
python3 tests/stage2-desktop/check-native.py --prepare-long-names "$art/disk.img"
python3 tools/run-qemu-debug.py --desktop --display none \
    --disk "$art/disk.img" --art-dir "$art"
```

在另一终端运行 `python3 tests/stage2-desktop/check-native.py --long-names build/test-qemu/long-names build/test-qemu/long-names/disk.img`。探针检查跨簇查找、跨中转页枚举、打开、查询元数据及程序装载，也覆盖目录增长、别名冲突、长名称覆盖、复制、改名和删除。宿主核对保留文件的 UTF-16 目录项、内容和 FAT 镜像。桌面检查核对第二页的长名称、西里尔字形及缺字占位符，并在长名目录中预览、创建、改名和删除文件。

改名故障用例自行启动 QEMU，并在隔离内核中让跨扇区改名的目标发布返回 I/O 错误。它检查源文件恢复、目标仍不可见及暂存长名槽已回收。

```sh
art=build/test-qemu/rename-fault
mkdir -p "$art"
python3 tests/stage2-desktop/check-native.py --rename-fault-bin build/test-bin \
    "$art" "$art/disk.img"
```

目录移动用例在普通原生测试盘的副本上运行。按上文启动桌面后，给检查器传入 `--directory-move`。它验证带子文件的长名目录移动、根目录往返、自树拒绝，并通过 Files 的 F2 将目录移回。使用 `--directory-move-fault-bin build/test-bin` 或 `--directory-parent-fault-bin build/test-bin` 可自行启动相应故障夹具，分别覆盖目标发布失败和父项落盘后报告错误。两个夹具都读取磁盘上的 `..` 和子文件。

目录复制用例同样使用普通盘的副本。给检查器传入 `--directory-copy` 后，它会检查长名与多簇目录、拒绝复制到子树、拒绝覆盖和 Files F5。它也验证 Files 的递归删除提示、取消和确认，核对删除后回收的簇及其它副本的内容。MBR 双卷用例检查跨卷复制后的文件内容。近满盘用例核对失败复制后的簇分配集合。

当前运行时覆盖基于 QEMU 的虚拟设备和单核调度。真实硬件、异常断电、FAT 镜像或目录扇区写入失败仍需要专门的硬件或故障注入环境。

## QEMU MBR 双卷

以下用例创建两个独立 FAT32 主分区。它验证非法分区边界的拒绝、交替读取两个卷上的同名文件、分块写入的卷绑定、Files 鼠标和 F6 切换、跨卷复制及移动，以及 MBR 和各卷 FAT 镜像的完整性。普通场景核对移动后的长名、属性、时间戳和父项。生成与检查时都加上 `--near-full-move`，可改为验证近满目标盘回滚和源卷重叠链拒绝。

```sh
K64_NATIVE_TEST=1 OUTDIR=build/test-bin ./build_fasm2.sh
art=build/test-qemu/volumes
mkdir -p "$art"
python3 tests/stage2-desktop/check-volumes.py --prepare "$art/disk.img"
python3 tools/run-qemu-debug.py --desktop --display none \
    --disk "$art/disk.img" --art-dir "$art"
```

在第二个终端运行检查。成功后，检查器会提取两个卷的镜像并关闭 QEMU。

```sh
art=build/test-qemu/volumes
python3 tests/stage2-desktop/check-volumes.py "$art/disk.img" --art-dir "$art"
/sbin/fsck_msdos -n "$art/volume-0.img"
/sbin/fsck_msdos -n "$art/volume-1.img"
```

## QEMU Calendar 和 Processes

将 RTC 固定在 2024 年闰日，以验证 Calendar 的实际日期、跨年翻月、键盘和鼠标操作。用例还检查 Processes 的实时列表、取消和确认终止。

```sh
art=build/test-qemu/utilities
python3 tools/run-qemu-debug.py --desktop --display none \
    --rtc-base 2024-02-29T12:34:00 --art-dir "$art"
```

第二个终端运行检查，结束后在第一个终端用 Ctrl-C 关闭 QEMU。

```sh
python3 tests/stage2-desktop/check-utilities.py build/test-qemu/utilities
```

## QEMU 经典桌面、Run 和 Tinypad

`python3 tests/stage2-desktop/run-app-checks.py --jobs 3 classic clipboard tinypad` 集中验证 Tinypad 和 Clipboard Viewer。桌面用例通过键盘及鼠标建立选区，检查查找回绕、替换、剪切粘贴和超限剪切，最后从 FAT32 逐字节核对保存结果。

`tinypad` 用例另查多标签独立编辑、标签容量、打开或保存失败，以及标题栏关闭的保存、丢弃和取消路径。

用例检查启动壁纸、桌面图标和底部任务栏，从菜单启动 Run 并验证错误提示和成功启动，然后在 Tinypad 编辑、保存、重新打开文本，并校验磁盘内容。为此用例准备独立的可写磁盘副本。

```sh
./build_fasm2.sh
art=build/test-qemu/classic
mkdir -p "$art"
cp build/fs-v1/disk-desktop.img "$art/disk-desktop.img"
python3 tools/run-qemu-debug.py --desktop --display none \
    --rtc-base 2024-02-29T12:34:00 --art-dir "$art" --disk "$art/disk-desktop.img"
```

在另一个终端执行检查。完成后，在第一个终端用 Ctrl-C 退出 QEMU。

```sh
art=build/test-qemu/classic
python3 tests/stage2-desktop/check-classic.py "$art" "$art/disk-desktop.img"
```

经典桌面素材已随仓库提供。需要从同级目录的原版源码重新生成时，可运行 `python3 tools/gen-classic-desktop.py`，生成器需要 Pillow。

## QEMU Shell 与 Terminal

用例生成大文本夹具，验证 Shell 的路径、文件操作和退出状态，以及 Terminal 的流式输出、滚动、会话重启和关闭时回收阻塞的 Shell。
文件维护脚本覆盖递归 `mkdir`、`touch` 创建空文件与原地更新日期、`ren` 长文件名和 `rmdir` 空目录删除。宿主读取测试盘核对目录结构、文件内容和 FAT32 日期字段。
进程控制用例覆盖后台启动、等待最近的 PID、按名称结束多个进程和 PID 溢出。
别名用例覆盖启动配置、完整命令行匹配、多级展开、循环、列出已定义别名及拒绝重复定义。大文本用例通过 `more` 验证流式输出和 Terminal 滚动。

```sh
./build_fasm2.sh
art=build/test-qemu/console
mkdir -p "$art"
python3 tests/stage2-desktop/check-console.py --prepare "$art/disk.img"
python3 tools/run-qemu-debug.py --desktop --display none \
    --disk "$art/disk.img" --art-dir "$art"
```

在另一终端运行检查，再用 Ctrl-C 结束 QEMU。要重跑，在启动前重新生成测试镜像。

```sh
art=build/test-qemu/console
python3 tests/stage2-desktop/check-console.py "$art/disk.img" --art-dir "$art"
```

同一用例检查 UTF-8 字符的两个字节分属两次 console 写入时仍能正确显示，同时核对换行后的西里尔语文本。另外从 Shell 核对长文件名、带引号的路径读取、文件列表的单列与多列模式，以及方向键召回、编辑和 `history` 输出。批处理用例覆盖 `.shell` 启动脚本、BOM、混合换行、跨块注释、嵌套脚本、末行无换行、循环嵌套上限、无效控制字节及从启动参数执行脚本。重定向用例从 FAT32 读回创建、覆盖、跨扇区追加和批处理输出，检查文件行尾、引号、只读文件及非法目标。原生近满卷用例还验证追加空间不足时旧文件与 FAT 镜像保持一致。系统查询用例覆盖 RTC 日期、单调运行时间、内存统计、进程名称过滤和休眠参数。原生探针另验证扩展快照的缓冲区检查，以及分配和释放一页堆后进程内存计数的变化。

Shell 用例也检查 `about`、`ver cpu`、`ver kernel` 和 `kfetch` 的六个信息字段。电源用例从前台 Terminal 发送命令，检查 QEMU 报告关机或重新进入桌面。

电源回归还要求串口出现 `K64-POWER-EFI-RESET` 且没有 `K64-POWER-EFI-RETURNED`，以区分 UEFI `ResetSystem` 和原有的 QEMU ACPI 回退。真机关机无效时，请保留这两条标记（若存在）和固件版本。

同一 Shell 用例检查内置命令清单、按命令查帮助和未知命令提示。彩色夹具让 SGR 转义跨两个数据块，并在向上翻页后逐像素核对亮红字、蓝底、复位及反显。系统摘要用例同时核对标签与字段使用各自的颜色。

```sh
python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 2 shell-poweroff shell-reboot
```

## 原生驱动清单

`python3 tests/stage2-desktop/check-driver-inventory.py --bin-dir build/fasm2` 在双核 QEMU 中运行 Shell 的 `lsmod`，核对启用的图形、网卡、USB、ACPI 以及启动 RAM 盘和两块 VirtIO 磁盘。用例通过 QMP 插拔 FT232 串口适配器，并重新读取驱动清单检查增删。

## Fplay 视频播放器

`python3 tests/stage2-desktop/check-fplay.py --bin-dir build/fasm2` 在 QEMU 中检查 Multimedia 菜单、文件选择器、AVI 文件关联、无压缩 RGB 的行方向和填充、MJPEG 解码、暂停、跳转及截断文件报错。测试逐像素核对原版播放图标及全屏宽高比，验证进度条拖出窗口后的边界处理、放手后的暂停状态和停止回卷。测试还录制 QEMU 的 48 kHz 音频输出，检查源自 AVI 的 32 kHz PCM 音调。

格式夹具还覆盖 UYVY 打包色度、NV12 平面色度和省略 DHT 的 MJPEG。MP3 夹具用 97 字节的 AVI 音频数据块拆分 MPEG 音频帧，比较跳转前后录音中的音调。

## Fplay QuickTime MOV

`python3 tests/stage2-desktop/check-fplay-mov.py --bin-dir build/fasm2` 检查 Files 的 MOV 关联、扩展长度的 `mdat`、`co64` 及可变帧率定位，并验证样本偏移超出媒体区时拒绝文件。录音用例验证大端 PCM 和单段音频编辑跳过开头的音调。

## Fplay H.264 Baseline

`python3 tests/stage2-desktop/check-fplay-avc.py --bin-dir build/fasm2` 通过 Files 打开预先编码的 66 × 50 MP4。用例检查首帧的可见裁剪区域、按时显示的 P 帧、跨关键帧前跳和向后定位，并检查损坏的 `stss` 表。夹具包含三个交替的 I/P 帧组，P 帧的中心色块用于确认实际解码结果。运行用例只需仓库里的夹具，生成夹具使用 FFmpeg 的 `libx264` Baseline 编码器。

同一用例还播放包含 32 kHz AAC-LC 音轨的 MP4。它录制 QEMU 的 48 kHz 音频输出，验证播放开头的 523 Hz 音调，并向后半段跳转后验证画面与 740 Hz 音调。 用例对 HE-AAC v1/v2 执行相同的播放及跳转检查，并核对 v2 还原后的左右声道电平差异。960 样本的 AAC-LC 夹具使用人工构造的单频带噪声数据，验证正常输出非零 PCM。

多声道夹具覆盖带 Program Config Element 的 5.1 和编号配置的 7.1。测试录制左右声道，核对中置音调同时进入两侧、只有 LFE 的片段保持安静，以及跳转后左右环绕音调分别进入对应声道。

## Fplay 分片 MP4

`python3 tests/stage2-desktop/check-fplay-fragments.py --bin-dir build/fasm2` 使用 FFmpeg 生成的 H.264/AAC 文件。用例覆盖 48 个相对寻址分片、绝对寻址分片，以及首段在普通采样表中且后续分片继承前轨数据位置的混合文件。通过 Files 启动后检查首帧、首段音调、前后跳转及跳转后的 AAC 音频，并拒绝指向文件起点之前的分片偏移。

## 原生文件系统长路径

`python3 tests/stage2-desktop/check-long-paths.py --bin-dir build/fasm2` 使用 `K64_NATIVE_TEST=1` 构建得到的探针。用例在 FAT32 上创建、改名并读回跨用户页的 4095 字节路径，拒绝 4096 个路径字节，再核对 255 个 UTF-16 单元名称的新目录记录和旧记录的短名称回退。它还让 Run 从 4095 字节路径启动程序，并通过该程序写入的 `RANLONG.OK` 确认启动成功。随后用 Files 预览长文件名对应的内容，并经文件选择器把同一 UTF-8 路径返回给另一进程。探针核对全部字节后写出 `PICKLONG.OK`。

同一用例在 Terminal 中执行 Shell 脚本，核对默认卷绝对路径、显式 `0:` 路径和深目录下相对路径的复制结果。脚本还创建并进入 4095 字节路径的目录，通过 `..` 读取上一级文件，启动位于 4095 字节路径上的程序，并核对 4096 字节目标路径未创建文件。

## 临时盘、镜像盘和光盘路径

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 3 tmpdisk virtdisk atapi-ide atapi-mixed` 检查桌面上的挂载、浏览和介质切换。镜像盘用例让 Shell 进入无末尾斜杠的默认分区和第二分区，并核对从两个分区复制的内容。混合光盘用例从显式卷号切换到 IDE 和 SATA 光盘别名，逐字节校验复制结果。原生 ABI 探针另检查 `/tmp0` 在挂载时是目录、卸载后返回找不到。

## PasswordGen

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 2 passwordgen passwordgen-no-rng` 分别启用和隐藏 QEMU 的 `RDRAND`。正常用例从 APP+ 启动，检查数字及符号字符集、最大长度、空字符集和输入上限，并在 Clipboard Viewer 中核对复制后的字节数。无随机数用例从 Run 启动并核对错误提示。

## TinyBasic

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 1 tinybasic` 在 QEMU 中运行带 CRLF 和无换行末尾的 BASIC 文件，核对 GOSUB、算术求值、FAT32 会话记录、退出和重启。用例也直接调用 Terminal 的 `--exec`，检查带引号的程序路径、外部 IL 清单输出和 Ctrl+D。`python3 tools/gen-tinybasic.py` 从工作区的 32 位源码重新生成解释器的汇编，原始文件可用 `--original` 指定。

## QEMU Timer、Base Converter 与原生事件等待

以普通构建启动 QEMU。另开终端运行检查器，完成后用 Ctrl-C 退出 QEMU。

```sh
python3 tools/run-qemu-debug.py --desktop --display none \
    --art-dir build/test-qemu/event-apps
```

```sh
python3 tests/stage2-desktop/check-event-apps.py build/test-qemu/event-apps
```

用例通过原版菜单启动两款应用，检查 Timer 的计数推进、切回窗口和退出，以及进制转换器的键鼠操作、移位、非法输入和边界溢出。原生探针另检查系统调用 15 的参数校验、立即返回及有限超时。

## QEMU 时钟、扫描码、剪贴板和截图

以下每个检查使用独立的普通桌面会话。启动参数 `--art-dir` 指定的目录包含 monitor socket。需要写入与检查测试盘的用例使用 `--disk`。

| 检查器 | QEMU 参数 | 检查内容 |
| --- | --- | --- |
| `check-clocks-input.py` | `--rtc-base 2024-01-23T03:15:00` | 两款时钟的 RTC 显示和刷新，普通与 E0 扩展扫描码，最近 16 条历史。 |
| `check-clipboard.py` | 默认 | 光标移动和选区，应用间复制、剪切和粘贴，历史文本/十六进制、打开 Tinypad、拒绝过期条目和删除。 |
| `check-magnify.py` | 默认 | 放大结果与原像素一致，边缘取样和按键冻结。 |
| `check-capture.py` | `--disk <桌面盘副本>` | 原生截图预览、BMP、PNG 与定时录制，从 FAT32 读取并解码真实文件。宿主需要 Pillow。 |

前三个检查器接收 `art_dir` 参数，截图检查器额外接收该会话的磁盘路径。启动时使用 `--disk` 指定桌面盘副本，再另开终端检查。

```sh
art=build/test-qemu/capture
python3 tests/stage2-desktop/check-capture.py "$art" "$art/disk-desktop.img"
```

`check-keypanel.py`、`check-calculator.py` 和 `check-calcplus.py` 用相同方式运行，参数为各自的普通桌面会话目录。Hex editor、Diff Tool 和 EntropyView 用例先准备带文本及二进制夹具的磁盘。

```sh
art=build/test-qemu/binary-tools
mkdir -p "$art"
python3 tests/stage2-desktop/check-binary-tools.py --prepare "$art/disk.img"
python3 tools/run-qemu-debug.py --desktop --display none \
    --disk "$art/disk.img" --art-dir "$art"
```

在另一终端运行 `python3 tests/stage2-desktop/check-binary-tools.py build/test-qemu/binary-tools/disk.img --art-dir build/test-qemu/binary-tools`。用例核对 Heed 字形切换、字节搜索和最终写盘内容，以及 Diff 对齐和差异导航。EntropyView 用例通过 Run 传入一个超过 4 KiB 的文件，逐像素验证柱高，再检查无效路径和空文件。

## QEMU 搜索与网络

`check-search.py --prepare disk.img` 生成嵌套路径夹具。使用该镜像启动普通桌面，然后将会话目录传给检查器，验证查找、打开结果与 Files 预览。

网络检查器启动并关闭独立 QEMU。它在本机建立隔离 Ethernet 测试链路。

```sh
OUTDIR=build/test-network/bin ./build_fasm2.sh
python3 tests/stage2-desktop/check-network.py build/test-network/session \
    --bin-dir build/test-network/bin --config
```

网络检查覆盖 ARP、Ping、DNS、TFTP 和静态设置。使用 `check-charsets.py art_dir` 可对照原版字体文件检查字形像素和编码显示。


## QEMU PCI 枚举

PCI 检查器把 VirtIO 启动盘放到 PCI 桥后，添加非连续编号的多功能设备。检查原生查看器的翻页、重扫和保存，并对照 QMP 查询核对 FAT32 上的 `/PCI.TXT`。

```sh
OUTDIR=build/test-pci/bin ./build_fasm2.sh
python3 tests/stage2-desktop/check-pci.py build/test-pci/session \
    --bin-dir build/test-pci/bin
```


## QEMU 系统面板

检查器验证原版桌面快捷方式、开始菜单，以及面板中的 PCI Devices 和 CPU Info。测试还会核对原版图标、滚动行为和 CPUID 页面中的厂商、特性、缓存数据。

```sh
OUTDIR=build/test-panel/bin ./build_fasm2.sh
python3 tests/stage2-desktop/check-syspanel.py build/test-panel/session \
    --bin-dir build/test-panel/bin
```


## QEMU 全屏显示测试

检查器从 System Panel 启动 Display Test，验证全部 17 个图案的采样像素、全屏点击隔离、光标开关、退出恢复和重新启动。

```sh
OUTDIR=build/test-display/bin ./build_fasm2.sh
python3 tests/stage2-desktop/check-disptest.py build/test-display/session \
    --bin-dir build/test-display/bin
```


## QEMU Kolibri Image Viewer

```sh
art=build/test-qemu/kiv
mkdir -p "$art"
python3 tests/stage2-desktop/check-kiv.py --prepare "$art/disk.img"
python3 tools/run-qemu-debug.py --desktop --disk "$art/disk.img" --art-dir "$art"
```

在另一终端执行 `python3 tests/stage2-desktop/check-kiv.py build/test-qemu/kiv/disk.img --art-dir build/test-qemu/kiv`。检查器用独立图像夹具逐像素验证 BMP、PNM、翻转、全屏、相邻图像及幻灯片。TGA 夹具覆盖未压缩 BGR555、灰度透明度、非零色表起点、跨行 RLE、缓冲换页和坏文件后的旧图翻转。Netpbm 夹具覆盖 P1 至 P6、PBM 行末填充、跨缓冲区的注释和样本、二进制像素中的空白与井号，以及坏文件后继续翻转和全屏。PCX 夹具核对色彩平面、行填充、尾部色表、跨缓冲边界的 RLE 包和坏文件处理。WBMP 夹具覆盖同目录浏览、单像素、行填充和多字节宽度。其余用例验证大图原尺寸平移和 FAT32 上的墙纸记录。

## QEMU KIV 图像编辑

用 `python3 tests/stage2-desktop/check-kiv-edit.py --prepare <磁盘镜像>` 生成夹具，再用该镜像启动桌面。执行 `python3 tests/stage2-desktop/check-kiv-edit.py <磁盘镜像> --art-dir <工件目录>`。检查器用不对称图像验证双向旋转、翻转组合、拖选裁剪、取消选区、重复裁剪、全屏及 GIF 连续播放，并核对保存到 FAT32 的 BMP、PNG、PGM 和 RAW。用独立解码器对比 BMP、PNG 的尺寸和像素，逐字节检查 PGM 灰度与 RAW 的 RGB 顺序。用例也覆盖跨条带的垂直翻转、8192 像素宽的 PNG、回读和拒绝未知扩展名。ICO 和 CUR 夹具逐像素核对多尺寸拼图、多个嵌入 PNG、AND 遮罩、32 位透明度、RGB565、坏条目跳过及旋转。

## QEMU KIV GIF

用 `python3 tests/stage2-desktop/check-kiv-gif.py --prepare <磁盘镜像>` 生成夹具，再用该磁盘启动桌面。执行 `python3 tests/stage2-desktop/check-kiv-gif.py <工件目录>`，检查 LZW 可变宽码、字典饱和、交错行、局部调色板、透明色、帧处理方式和有限或无限循环。用例也在关闭应用后重新打开 640×480 图像，并验证动画在全屏中持续播放。

## QEMU KIV PNG

用 `python3 tests/stage2-desktop/check-kiv-png.py --prepare <磁盘镜像>` 生成夹具，再用该磁盘启动桌面。另一终端执行 `check-kiv-png.py <磁盘镜像> --art-dir <工件目录>`。用例逐像素检查三种 DEFLATE 块、五种行滤波、透明色、16 位灰度、垂直翻转和全屏，并验证 CRC 与 Adler-32 失败时保留上一张图。

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 3 kiv-png imgf webview` 并行检查 Adam7 的七个阶段、打包调色板、ICO 透明度、损坏阶段的回退、Image Filtering 的交错图像载入，以及 WebView 对交错图像的缩采样。

准备和检查时追加 `--captured <运行过截图测试的 FAT32 镜像>` 可核对 Easyshot 生成的 1024×768 PNG。

## QEMU Palitra 与桌面背景

在普通 `--desktop` 会话运行 `python3 tests/stage2-desktop/check-palitra.py <art-dir>`。检查器从 Graphics 菜单启动 Palitra，验证六套调色板、主副色、透明度滑块和屏幕取色。它逐像素验证四种背景效果和保留的桌面图标、任务栏，再用 Run 验证 `N`、`D`、`H` 和 `B` 模式。

关闭 QEMU 后，用同一可写磁盘副本启动新会话。`check-palitra.py <新工件目录> --restored-disk <磁盘副本>` 会从 FAT32 读取背景记录并比对启动画面。追加 `--reference-frame <前次会话的 palitra-hidden-noise.ppm>` 可核对重启前后的实际像素。给包含损坏背景记录的独立磁盘副本启动，再用 `--fallback` 检查内置墙纸。在块设备以只读方式挂载的会话用 `--read-only-save` 验证保存失败提示及当前会话的背景。

## QEMU 菜单选择与 Pipet

在普通 `--desktop` 会话运行 `python3 tests/stage2-desktop/check-pipet.py <art-dir>`。用例核对主菜单与子菜单的悬停高亮、方向键和回车操作，再通过 Graphics 菜单启动 Pipet。用 KRuler 的像素验证鼠标箭头下取样、快速点击冻结、格内像素选择和剪贴板中的实际色值。

## QEMU 屏幕工具和小尺寸窗口

```sh
OUTDIR=build/screen-bin ./build_fasm2.sh
python3 tests/stage2-desktop/check-screen-tools.py build/test-qemu/screen-tools \
    --bin-dir build/screen-bin --disk build/fs-v1/disk-desktop.img
```

检查器从 Run 启动 KRuler 和 Mousepos，验证原版刻线、屏幕与窗口坐标、窗口 PID、置顶层的命中顺序，以及小窗口的拖动、最大化比例、恢复和最小化。

## QEMU HDD Info

检查器挂载带自定义序列号的 VirtIO 磁盘和两个 FAT32 分区，验证 Live 页的实际几何数据，并从镜像读取另存的 IDENTIFY、SMART 文件进行逐字节比对。

```sh
OUTDIR=build/test-hdd/bin ./build_fasm2.sh
python3 tests/stage2-desktop/check-hddinfo.py build/test-hdd/session \
    --bin-dir build/test-hdd/bin
```

同一检查器加 `--live` 会挂接 PCI IDE 和 SATA AHCI 数据盘，验证 IDENTIFY、实时 SMART、取消确认、停用和恢复 SMART，以及保存备份后的原版字序与双扇区校验和。加 `--live --reject-sata-change` 会让 QEMU 的 AHCI 设备拒绝一次诊断命令，随后核对同一块盘还能读取 SMART 并写入 FAT32。

## QEMU 多个 VirtIO 块设备

`python3 tests/stage2-desktop/check-virtio-disks.py --bin-dir build/fasm2` 从固件 RAM 盘启动。加 `--external` 从首个可用的外部 VirtIO 数据盘启动。两项测试都在三个有效设备前放一个空白设备，交替读写不同卷，验证只读盘拒绝写入，并在 HDD Info 核对每个设备的序列号、容量、队列大小和访问权限。

加 `--transport modern` 可使用仅提供现代接口的设备，加 `--transport mixed` 可混挂现代和传统设备。CI 同时检查 Q35 上的现代设备启动以及传统、现代设备混挂。HDD Info 还会核对每块盘使用的接口。

## 原生串口

先用 `K64_NATIVE_TEST=1 ./build_fasm2.sh` 构建探针，再运行 `python3 tests/stage2-desktop/check-serial.py --bin-dir build/fasm2`。QEMU 把 COM2 接到隔离的 TCP 字节流，两端核对超过软件队列长度的收发内容。探针另外检查配置校验、只读用户地址拒绝、进程独占和退出后重新打开。

用同一构建运行 `python3 tests/stage2-desktop/check-serial.py --bin-dir build/fasm2 --terminal`。用例验证桌面 Terminal 的无效波特率提示、CP866 字形和 ANSI 颜色、方向键及 Ctrl 组合键的逐字节发送、本地回显、串口重开和返回 Shell。

加 `--usb` 使用 QEMU 的 FT232 COM5。原生探针额外检查重开后的第一个报文、拥有打开句柄时拔出设备、旧设备槽释放，以及替换设备重新打开。组合 `--usb --terminal` 可从桌面验证 COM5 的收发。GitHub Actions 的 QEMU 套件运行 COM2 探针、Terminal 和 FT232 探针。

运行 `python3 tests/stage2-desktop/check-serial.py --acm-fixture` 可验证 CDC-ACM COM6 驱动。UEFI 夹具用描述符和控制器应答执行原生驱动，检查接口绑定、排除 RNDIS 描述符、SET_LINE_CODING 的 OUT 数据、DTR/RTS、收发队列回卷和关闭时撤销接收。该用例也加入了 CI。COM6 的真机收发另行验收。

## DHCP 自动配置

运行 `python3 tests/stage2-desktop/check-network.py /tmp/k64-dhcp --bin-dir build/fasm2 --dhcp`。用例通过 Network devices 发起 DHCP 请求，检查二层和 IPv4 广播、校验和、请求选项、异常或过期回复、NAK、有限重试，以及 ACK 后界面显示的 IPv4 地址、子网掩码、网关和 DNS。

运行 `python3 tests/stage2-desktop/check-dhcp-boot.py --bin-dir build/fasm2` 验证保存和冷启动。用例通过桌面切换 DHCP、静态、禁用和 Auto 模式，每次使用同一份可写 FAT32 磁盘冷启动，核对 DHCP 自动发包、静态 DNS 覆盖、手动恢复和 INI 注释保留。Auto 用例分别提供和省略 DHCP 回复，检查选择顺序、ARP 探测与通告、两种地址冲突、本链路 ICMP 和手动配置接管。

运行 `python3 tests/stage2-desktop/check-dhcp-renew.py --bin-dir build/fasm2` 验证有限租约。隔离 Ethernet 对端使用短租约检查 T1 单播、T2 广播、不同服务器的重绑定回复、续租校验和、重新获取租约，以及旧地址撤销后的 ARP 行为。

## SNTP 与 RTC 校时

运行 `python3 tests/stage2-desktop/check-network.py /tmp/k64-sntp --bin-dir build/fasm2 --sntp`。独立的 QEMU 网络对端提供 DNS 和 SNTP 响应，覆盖错误时间戳、错误端口、2036 年回卷、时区跨日以及真实 RTC 的日期和时分秒校时模式。

## TCP 服务端

先用 `K64_NATIVE_TEST=1 ./build_fasm2.sh` 编译原生测试探针，再运行 `python3 tests/stage2-desktop/check-network.py /tmp/k64-tcp-listen --bin-dir build/fasm2 --listen`。探针仅加入该用例的测试磁盘。

## Thread Info

`python3 tests/stage2-desktop/check-tinfo.py --bin-dir build/fasm2` 默认在双核 QEMU 中运行。原生探针核对调用者快照、参数和写入范围校验、同进程工作线程的等待状态与调度计数。桌面用例从 Run 启动 `tinfo`，检查窗口状态及目标不存在时的反馈。可用 `--cpus 1` 验证单核调度。

## 窗口层级与控制

`python3 tests/stage2-desktop/check-window-control.py --bin-dir build/fasm2` 在双核 QEMU 中通过两个重叠的原生窗口验证四档层级、同层激活顺序、按 PID 最小化与还原、Thread Info 层级顺序及无效参数。测试按像素检查前后关系，并验证置顶窗口覆盖在最大化的焦点窗口上时，鼠标命中置顶窗口、键盘仍送到焦点窗口。

## 非矩形窗口

`python3 tests/stage2-desktop/check-window-shape.py --bin-dir build/fasm2` 在双核 QEMU 中检查普通和最大化的遮罩窗口。原生探针验证标题栏和客户区透明像素、透过遮罩命中下层 PID 和接收点击、重复上传时拒绝错误地址、遮罩比例和遮罩值，以及清除后恢复矩形。

## System Monitor

`python3 tests/stage2-desktop/check-sysmon.py --bin-dir build/fasm2` 在双核 QEMU 中从 System Panel 打开监控器，检查系统盘容量、传感器面板切换和进程行右键打开 Thread Info。原生探针比较整机、进程和线程调度计数，并验证 FAT32 分批扫描期间写文件、删除文件和临时盘重建后的空闲量。

## Console Board

`python3 tests/stage2-desktop/check-dbgboard.py --bin-dir build/fasm2` 验证桌面和 System Panel 的入口、三种消息视图、应用消息颜色及 F2 打开 CEdit。探针将警告分两次写入，测试从宿主读回 FAT32 日志，核对旧内容是否保留、消息是否完整，并确认消息在单次运行内只追加一次。

## Hot Angles

`python3 tests/stage2-desktop/check-hot-angles.py --bin-dir build/fasm2` 从 System Panel 配置热角，检查指针进入角落只启动一次、离开后重新触发，以及按住 Shift 才触发。用例从 FAT32 读回配置，重新启动 QEMU，验证禁用的手势方向和带参数启动 Tinypad。

## Video Mode

`python3 tests/stage2-desktop/check-vmode.py --bin-dir build/fasm2` 从 System Panel 打开面板，实际改变 VirtIO GPU 的输出尺寸，验证确认、取消、超时恢复及手动模式下的宿主尺寸事件。用例通过私有 RFB 套接字请求尺寸，也检查宽屏黑边与 UEFI GOP 的当前模式显示。

## Docky

`python3 tests/stage2-desktop/check-dock.py --bin-dir build/fasm2` 从 System Panel 配置停靠条，验证四边定位、自动隐藏、满边显示和鼠标提示。用例新增一个带参数的快捷方式，读回 FAT32 配置，重启后从停靠条点击打开 Tinypad 文档。

## 任务栏

`python3 tests/stage2-desktop/check-taskbar.py --bin-dir build/fasm2` 通过 Panels 把任务栏移到顶部并增高，检查菜单方向和点击启动、重新定位的快捷方式、最大化窗口边界，以及重启恢复和隐藏任务栏后的 Ctrl+Esc。

`python3 tests/stage2-desktop/check-taskbar-tray.py --bin-dir build/fasm2` 在双核 QEMU 中从 Panels 设置启动布局和 CPU 仪表，检查托盘点击、键盘切换、CEdit 保存的 CP866 字节及重启恢复。用例还启动两个原生工作线程，检查仪表在空闲、忙碌和恢复空闲时的变化，并点击仪表打开 System Monitor。

同一用例也从修改过的 `LANG.INI` 和 `KEYMAP.KEY` 启动，检查三布局轮换、双 Shift、禁用和重分配 Alt 数字键、自定义字符写入 FAT32，以及原生任务栏配置的启动布局优先级。

## 原生键盘映射

`python3 tests/stage2-desktop/check-keyboard-map.py --bin-dir build/fasm2` 在双核 QEMU 中运行原生探针，检查三张 128 字节键盘表、拒绝无效地址和表号、替换保留扫描码、输出零字节、左右 Alt、Shift、Caps Lock、Ctrl 及切换布局后恢复。追加 `--usb` 可关闭 i8042 并通过 xHCI Boot 键盘重复同一用例。

## 输入诊断工具

`python3 tests/stage2-desktop/check-input-tools.py --bin-dir build/fasm2` 从桌面 FAT32 镜像启动 Keyboard ASCII codes 和 MouseState，核对 Shift、CP866、扩展键和 Esc 的读数，以及各鼠标键分别或同时按下时的掩码与高亮。

`python3 tests/stage2-desktop/check-ps2-explorer.py --bin-dir build/fasm2` 在双核 QEMU 中通过 QMP 注入 Explorer 侧键、左右滚动和连续两步竖滚，核对侧键状态、两轴独立事件、滚动方向和客户区坐标。

追加 `--legacy` 使用带 `ps2_legacy_wheels=1` 的启动卷，检查旧式双滚轮的正负偶数横向位移、奇数竖向位移及参数范围。Mouse 设置面板用例还检查 F3 保存和重启恢复。

追加 `--usb-reports` 使用关闭 i8042 的 xHCI 夹具，把鼠标的运动、按键及双轴滚轮分到三个报告 ID。用例核对第 32 键、侧键保持、横滚和竖滚的方向、窗口内坐标及按住按键拔出设备后的状态清除。

## Tinypad 长行滚动

`python3 tests/stage2-desktop/check-tinypad-scroll.py --bin-dir build/fasm2` 在双核 QEMU 中打开长行文本，检查双轴滚轮、标签页视口恢复、光标定位和滚动条。用例在横滚后点击文本并插入字符，再核对 FAT32 中保存的字节。

同一用例还检查右 Ctrl 加滚轮和键盘快捷键缩放，逐像素核对两倍字形与行距，并点击放大后的文字检查光标落点。

用例另从一个短文档验证按词移动、按词选择、覆盖模式、删除当前行和插入源码分隔线，再读回保存的 FAT32 文件。

## Period 元素周期表

`python3 tests/stage2-desktop/check-period.py --bin-dir build/fasm2` 从原版路径启动 Period，核对所选元素的序号、俄文名称、英文名称和原子质量。用例覆盖主表、镧系、锕系、118 号、空白格及 Esc 关闭。

## FAT32 调整文件长度与按偏移写入

`python3 tests/stage2-desktop/check-resize-file.py --bin-dir build/fasm2` 在双核 QEMU 中运行原生探针，验证同簇和跨簇调整、缩到空文件、前缀数据和扩展零填充、长文件名、打开句柄和只读保护。用例填满独立的 VirtIO 数据盘，检查部分扩展的实际长度、释放簇后的再分配和两份 FAT 一致性。

同一用例还验证按偏移覆盖、跨扇区写入、越过文件尾的零填充、无效指针和越界拒绝、零字节更新时间，以及磁盘写满时的实际写入量。

## 桌面全局快捷键

`python3 tests/stage2-desktop/check-classic-hotkeys.py --bin-dir build/fasm2` 通过 QMP 保持 Alt 按下，核对橙色任务栏预选和松开 Alt 才提交的窗口焦点。用例还检查主菜单、Run、最小化、关闭窗口和关机对话框，从 FAT32 读回直接截图的 PNG，并用数字键盘移动光标、点击任务栏及切换 NumLock。追加 `--usb` 可关闭 i8042，改用 xHCI Boot 键鼠执行同样的检查。

## Open 和 Beep

`python3 tests/stage2-desktop/check-open-beep.py --bin-dir build/fasm2` 从 Run 启动两个工具。用例打开带空格的文件，验证关联候选回退、强制选择程序、打开目录和直接启动原生程序。QEMU 录制 PC 扬声器音频并核对 Beep 的音高和重复播放。

## SearchAP 附加软件卷

`python3 tests/stage2-desktop/check-searchap.py --bin-dir build/fasm2` 并行启动两个 QEMU 来宾。用例分别检查启动时发现和首次扫描后插盘的重试。另验证 `/k` 与 `/kolibrios` 指向同一目录、拔盘使别名失效、替换盘复用卷号后仍需重新绑定，以及用原生设备路径显式选择目录。用同名目录代替 `kolibri.lbl` 会被扫描跳过。

## Autorun 启动列表

`python3 tests/stage2-desktop/check-autorun.py --bin-dir build/fasm2` 从可写 FAT32 镜像启动。启动探针记录收到的参数和内核节拍，用来核对启动顺序、负延时等待退出、正延时、带引号路径和参数、跳过无效行以及末行无换行。另用 `check-syspanel.py` 验证 Autorun 入口在 CEdit 中打开正确的文件。

## QEMU 现代 VirtIO 网卡

`check-network.py` 默认添加传统 VirtIO 网卡。添加 `--nic virtio-net-pci-non-transitional` 可测试现代 PCI MMIO 接口。CI 在现代设备上运行 `--config` 和 `--dhcp`，检查 ARP、IPv4 校验和、近 MTU 双向帧、DNS、TFTP、静态网关和 DHCP。手动启动桌面时，`tools/run-qemu-debug.py --desktop --network` 使用现代设备。

## Realtek RTL8169 PCI 网卡

`python3 tests/stage2-desktop/check-rtl8169.py --bin-dir build/fasm2` 用六种 MAC 签名运行独立内核。测试注入 PHY 反馈，检查分型号的 PHY 写入以及模拟 PLL 和 SC 时序配置。描述符通过 QEMU RTL8139C+ 的 DMA 引擎运行，验证 ARP、ICMP、近 MTU 帧和描述符回卷，桌面用例核对驱动名称。实体板卡仍待验证。

`python3 tests/stage2-desktop/check-rtl8168.py --bin-dir build/fasm2` 使用 RTL8168E、两种 RTL8168DP、RTL8168H 和 RTL8105E 的 PCI ID 与 MAC 签名，核对 PHYAR 或 OCP 命令、百兆与千兆通告及 bus mastering 的启用顺序。随后使用 QEMU RTL8139C+ 的描述符 DMA 验证收发。夹具固定报告链路已连通。

同一用例使用 RTL8139C+ 的真实内存 BAR 覆盖 PCIe MMIO 路径，并在 I/O 解码关闭时验证 RTL8168H 和独立 RTL8139C+ 收发。RTL8105E 夹具返回过小的内存 BAR，检查回退到端口 I/O 后仍能收发。

## VIA Rhine PCI 网卡

`python3 tests/stage2-desktop/check-rhine.py --bin-dir build/fasm2` 在 QEMU 中使用真实 PCI 枚举，并在隔离内核中模拟 VIA Rhine 的端口寄存器、PHY 和 DMA。原生探针通过系统网络接口发出 ARP 和 ICMP，检查丢弃异常接收、描述符回卷、发送挂起后的复位，以及链路断开后的恢复。实体网卡仍待验证。

## 3Com EtherLink XL PCI 网卡

`python3 tests/stage2-desktop/check-3c59x.py --bin-dir build/fasm2` 使用 QEMU 的 PCI 测试设备模拟 3c900、3c905B、3c555、3c575、3c556B、3CCFE575CT 和 3CCFE656。原生探针通过 ARP 和 ICMP 检查收发、异常描述符、接收环回卷、发送超时恢复、链路重连及 MII 双工切换。CardBus 用例使用 QEMU 实际分配的 64 位 BAR2，检查 EEPROM 偏移、复位后的板卡供电和功能状态应答。支持 `membar-backed` 的 QEMU 还会回读应答值。实体板卡仍待验证。

同一入口覆盖 Vortex 3c590 和 3c595-MII 的 FIFO 路径，验证发送空间不足时保留待发帧、接收端等待完整帧、跳过坏帧和超长帧，以及超时后的恢复。夹具同时确认 PCI 总线主控保持关闭，链式 DMA 寄存器保持空闲。

EISA 用例设置零号主板槽、停用的网卡、未知设备和 EEPROM 无效的网卡，再在第四槽提供可用的 3c592 或 3c597。测试通过插槽 I/O 绑定网卡，用原生探针验证 FIFO 收发和恢复，并检查启动时跳过 PCI 延迟定时器配置。

## RDC R6040 PCI 网卡

`python3 tests/stage2-desktop/check-r6040.py --bin-dir build/fasm2` 在 QEMU 中枚举 PCI 测试设备，并用寄存器夹具覆盖两条 DMA 链、非默认 PHY 地址、异常接收、发送看门狗和全双工到半双工的重连。原生探针在真实 IPv4 栈中发起 ARP 和 ICMP 请求。

## Myson MTD80x PCI 网卡

`python3 tests/stage2-desktop/check-mtd80x.py --bin-dir build/fasm2` 在隔离内核中分别模拟 MTD800、MTD803 和 MTD891。用例覆盖片内 PHY、外接 PHY 的 Clause 22 读时序、千兆协商、异常帧丢弃、DMA 回卷、发送看门狗和断线后重新协商。原生用户态探针通过 IPv4 接口发起 ARP 和 ICMP 请求。

## SiS 900／7016 PCI 网卡

`python3 tests/stage2-desktop/check-sis900.py --bin-dir build/fasm2` 在 QEMU 中覆盖三个代表性修订的 MAC 地址读取，包括普通 EEPROM、APC 重载和共享 EEPROM 仲裁。夹具模拟串行时钟和 DMA，原生探针通过 ARP 与 ICMP 检查异常帧、描述符回卷、发送超时及重连后的速率与双工。

## USB 网卡

```sh
./build_fasm2.sh
python3 tests/stage2-desktop/check-network.py /tmp/k64-usb-rndis --bin-dir build/fasm2 --nic usb-net
python3 tests/stage2-desktop/check-network.py /tmp/k64-usb-ecm --bin-dir build/fasm2 --nic usb-ecm
python3 tests/stage2-desktop/check-network.py --ncm-fixture
```

前两条用例使用 QEMU 的 `usb-net` 设备。第一条以常规内核验证设备的首个 RNDIS 配置，第二条临时构建仅匹配 ECM 的内核，验证第二个 CDC-ECM 配置。测试涵盖 ARP、ICMP、USB 包边界、持续双向传输、桌面 Ping、网卡名称和更换设备后的通信恢复。可加 `--config` 覆盖 DNS、TFTP 和静态网络设置。

CDC-NCM 用例以 UEFI 夹具驱动原生 xHCI 与 NCM 代码，检查 NTB16 协商、64 KiB 物理对齐、零长度包发送、单块多帧接收、循环指针表和越界数据。夹具还注入载波变化和 RNDIS 消息，检查断链时暂停发送、恢复状态、异步 EP0 短包和 Keepalive 应答。实体设备另行验证。

## PCI 网卡和 ATA 磁盘

使用 `python3 tests/stage2-cpu/check-thermal.py` 可在 QEMU UEFI 中检查 AMD 温度传感器的 PCI 访问及 Intel DTS 读数。AMD 夹具覆盖多节点、Family 15h 间接访问、Zen SMN、临界温度、滞回温度、Tdie 偏移、负 CCD 温度和无效 CCD。Intel 夹具覆盖数字传感器有效位、TjMax 和 MSR 不可用。物理温度读数需要真机确认。

`python3 tests/stage2-desktop/check-amdtemp.py --bin-dir build/fasm2` 为两个旧式 AMD 节点注入 PCI 温度寄存器，从 Run 启动 AMD Temperature，验证温度、临界值、滞回温度、简洁模式、节点切换和缺失传感器提示。用例缩短测试版采样周期，核对 FAT32 上手动和自动保存的 Graph 文件。查看其他节点时采样仍来自启动录制时的节点。Graph 应能直接打开保存的曲线。

网络测试的 `--nic` 参数可以选择 `virtio-net-pci`、`tulip`、`rtl8139`、`ne2k_pci`、`pcnet`、`e1000`、`e1000-82544gc`、`e1000-82545em`、`e1000e`、`igb` 以及 Intel PRO/100 系列（如 `i82557b`、`i82550`、`i82559er`）。完整型号可用 `check-network.py --help` 查看。`e1000e` 对应 82574L，`igb` 对应 82576。两条 CI 用例检查近 MTU 帧回卷、桌面 Ping 和网卡名称，并通过 `--config` 检查 DNS、TFTP 与网络设置。磁盘测试使用临时稀疏镜像和两次冷启动，退出时清理。宿主文件系统需要支持稀疏文件。

`python3 tests/stage2-desktop/check-dec21x4x.py --bin-dir build/fasm2` 用 QEMU 的 Tulip 描述符 DMA 运行 DEC 21040 和 21041 的寄存器夹具。覆盖字节 PROM 轮询、21041 的 21040 兼容模式、两种串行 EEPROM 地址宽度、网卡名称，以及 ARP、ICMP 和连续接近 MTU 的帧。

`python3 tests/stage2-desktop/check-dec21140.py --bin-dir build/fasm2` 在同一 DMA 模型上增加 DEC 21140 的两种 SROM 介质夹具。一种核对固定 100BASE-TX 配置和 CSR12 链路位，另一种接收实际 MDIO 位流，核对 GPIO 复位顺序、第二个响应的 PHY、自动协商寄存器和 MAC 的 100 Mbps 全双工配置。同一命令也运行 21143 的五个夹具，分别验证 3 型 SROM 的 CSR15 初始化、SIA 的 10BASE-T 参数覆盖、SYM 的板级复位和活动低链路信号，使用默认寄存器配置的 BNC，以及内置 NWay 协商 100 Mbps 全双工、断链后连接旧式 10BASE-T，以及超时后检测固定 100BASE-TX 半双工。七个场景均验证桌面 Ping、ARP、ICMP、连续近 MTU 帧和网卡名称。原生 `--nic tulip --config` 额外覆盖 QEMU Tulip 的 MDIO 时序和桌面网络设置。

```sh
./build_fasm2.sh
python3 tests/stage2-desktop/check-network.py /tmp/k64-rtl8139 --bin-dir build/fasm2 --nic rtl8139 --config
python3 tests/stage2-desktop/check-ata.py
python3 tests/stage2-desktop/check-ata.py --ahci
python3 tests/stage2-desktop/check-ata.py --ahci --external
python3 tests/stage2-desktop/check-ata.py --ahci --external --no-ncq
python3 tests/stage2-desktop/check-ata.py --ahci --external --gpt
python3 tests/stage2-desktop/check-ata.py --multiple
python3 tests/stage2-desktop/check-ata.py --multiple --ahci
python3 tests/stage2-desktop/check-ata.py --ebr
python3 tests/stage2-desktop/check-ata.py --ebr --ahci
python3 tests/stage2-desktop/check-ahci-boot.py --bin-dir build/fasm2
python3 tests/stage2-desktop/check-ahci-hotplug.py build/test-ahci-hotplug --bin-dir build/fasm2
```

多盘用例从固件 RAM 盘启动，同时挂载一个 AHCI 盘和两个 PCI IDE 盘。它通过 `/sd0/1`、`/hd1/1`、`/hd3/1` 写入，从数字卷和宿主回读，并用 HDD Info 核对各盘的序列号。Shell 从其他卷进入设备目录，列出分区再打开分区根目录。添加 `--ahci` 可改为验证两个 AHCI 控制器上的 `/sd0` 到 `/sd2`。

AHCI 高位 LBA 用例通过 QEMU 跟踪核对实际使用 FPDMA 命令和 tag 0。加 `--no-ncq` 会在隔离内核中屏蔽控制器能力，核对同一读写操作使用普通 DMA。宿主直接读取 SATA 镜像，检查数据跨重启保存。

AHCI 冷启动用例用三块 QEMU ICH9 SATA 盘模拟不同的固件遗留状态。第一个端口一直停在 DET=1，启动盘直到实际执行 COMRESET 才报告链路就绪，另一块盘的签名在复位后才可用。用例检查复位时 FIS 接收已启用、命令引擎已停止，并实际从恢复后的 SATA 盘启动、从 Shell 读出两块盘各自的标记文件。

AHCI 热插拔用例通过隔离内核模拟单个 SATA 端口的 DET 变化，并使用 QEMU ICH9 的复位、命令和 DMA 路径。Ring 3 探针验证拔盘后旧文件与目录句柄均返回 I/O 错误，另一块盘的旧句柄继续可读。随后在相同 `/sdN` 下读写替换盘，在宿主核对落盘内容，并用一次实际发往 QEMU SATA 盘的越界 FPDMA 读取验证命令错误后的重新挂载。实体控制器上的链路通知仍待验证。

EBR 用例从只有逻辑 FAT32 卷的数据盘启动，核对两卷独立写入。夹具带有覆盖后续 EBR 的分区记录和指向前一个 EBR 的链接。

GPT 用例在超过 2 TiB 偏移处放置 FAT32 数据分区。首次启动写盘，随后用测试内核在读取主表后注入 CRC 错误，验证冷启动从备份表发现数据卷。主备分区表皆损坏时，内核拒绝使用混合 MBR 中指向 EFI 分区的条目。

### Intel 8254x 光纤和 SerDes 网卡

`python3 tests/stage2-desktop/check-intel-fiber.py --bin-dir build/fasm2` 用九份隔离内核验证 PCI 型号探测、Microwire 读地址、普通 DMA 描述符、Ping 和连续近 MTU 收发。夹具转接 82542 的早期寄存器及新旧型号的复位路径，并模拟 82545GM／82546GB 的光学 PHY，核对幅度、VCO 写入及恢复原来的寄存器页。双口 82546 夹具还检查第二端口地址和载波切换。实体 1000BASE-X 协商需真机验证。

### Intel 8254x 铜缆网卡

`python3 tests/stage2-desktop/check-intel-copper.py --bin-dir build/fasm2` 运行 82540EP 板载、82543GC 铜缆、82545GM、82546EB 第二端口和 82546GB 四口版夹具。用例检查 NVM 地址、PHY 初始化、ARP／Ping 和持续近 MTU 流量，并用 QEMU 切换载波来检查 Network status。I/O 与 CTRL_DUP 的复位写入由夹具转发到 QEMU e1000 的 CTRL。加 `--gpio-only` 单独运行 82543GC，夹具从驱动的 GPIO 时钟和数据状态解码 Clause 22 指令并提供 PHY 响应。原生 QEMU 的 `e1000`、`e1000-82544gc` 和 `e1000-82545em` 也可通过 `check-network.py --nic` 分别验证。

同一脚本默认也运行 82541EI 和 82541GI 夹具，追加 `--igp-only` 可只运行这两项。夹具检查 IGP 页选择、早期和第二版校准写入、恢复 PHY 发射配置及 MDI／MDIX 设置，再通过 QEMU 的 EEPROM 自动装载和描述符 DMA 检查双向收发和载波切换。

追加 `--82547-only` 只运行 82547EI 和 82547GI 夹具。早期型号用例校验模拟的 PHY 熔丝修正，并将发送位置移到半双工 FIFO 边界附近。夹具确认等待期间描述符尾指针未前进，FIFO 恢复后对端收到完整的原帧；第二版用例走常规收发和载波切换。

追加 `--id-variants-only` 运行四个铜缆型号的 PCI ID 夹具。82546GB 以第二端口验证 MAC 地址和载波切换。两个 82544 夹具以 QEMU `e1000-82544gc` 模拟 PCI-X 模式，检查每个发送描述符的 DMA 末字节位于奇数 DWORD，并核对对端收到的变长近 MTU 帧。

运行 `python3 tests/stage2-desktop/check-intel-i218.py --bin-dir build/fasm2` 验证 I218-V (2) 的 D0 启动及 SMBus 恢复。两份隔离内核使用 QEMU `e1000e` 的 EEPROM、MAC 和 DMA，夹具模拟 PCH PHY 的 MDIO 地址、分页及协议切换，检查软件信号量、OEM 位、MDI／MDIX、自协商和恢复后的完整收发。

同一脚本也覆盖 PCH Flash 回退。加 `--flash-only` 可单独运行。夹具清除 autoload 的 MAC，模拟带错误校验和的首个 bank 和有效的第二个 bank，中途注入一次可重试的读错误。用例确认第二个 bank 的 MAC 和 PHY 配置写入生效，并以该 MAC 执行网络收发和载波切换。

## 真机反馈

普通构建可从 UEFI 预载的 RAM 磁盘启动。支持的 GOP 帧缓冲会在 VMM 可用后显示启动错误。串口可选，诊断构建仍使用串口和宿主注入事件。普通内核会分别探测 8042 键盘和鼠标。两者都缺失时仍可进入桌面查看提示。只有 PS/2 键盘可用时，按住左 Alt 再按方向键移动指针，按左 Alt+Enter 左击。USB 支持 xHCI 根端口和 USB 2.0 Hub 下游设备。存储已接入 PCI IDE、SATA AHCI、VirtIO、USB BOT 和 PCI SDHCI。SATA AHCI 端口插拔仍待真机验证，NVMe 待支持。

**统一桌面镜像**。QEMU 的 `--desktop` 默认直接启动 `build/fasm2/KolibriOS64.img`，分配 256 MiB 客户机内存以容纳高分辨率输出。需要验证磁盘写入和重启持久化时，使用 `--desktop --disk <测试盘>`。

**Ventoy 启动**。运行 `./build_fasm2.sh`，将 `build/fasm2/KolibriOS64.img` 作为单个文件复制到 Ventoy U 盘的大数据分区。固件选择 U 盘的 x86-64 UEFI 启动项，关闭 Secure Boot，然后在 Ventoy 菜单选中镜像，按 Enter。默认模式即可。镜像内含 EFI 引导器、内核和桌面 FAT32 内存盘。系统卷上的改动仅在本次启动有效。

可用 `python3 tests/stage2-desktop/check-ventoy-image.py` 检查最终镜像的分区边界及内嵌文件是否与本次构建一致。已在 QEMU 的 Q35、xHCI USB 存储和 OVMF 环境，从 Ventoy 1.1.18 菜单启动到桌面。真机反馈请附上 Ventoy 版本以及菜单左下角显示的固件模式。

普通引导器按显示器的 EDID 在固件提供的 RGBX 或 BGRX GOP 模式中选择输出。可用分辨率取决于固件提供的模式和 64 MiB 帧缓冲映射预算。没有有效 EDID 时会参考固件当前模式及可用的整数缩放模式。GOP 桌面默认 4:3 等比显示，`Ctrl+Alt+F9` 可实时在等比、铺满（拉伸）、安全区（每边预留 5%）之间循环；不会改变物理信号或逻辑分辨率，设定只保留到本次关机。黑屏或裁切反馈请注明主机输出接口、转接器，以及显示器 OSD 报告的输入分辨率和缩放设置。

手工制作独立 EFI 介质时，将以下文件放入 FAT EFI 系统分区。

| 构建文件 | EFI 分区路径 |
| --- | --- |
| `build/fasm2/BOOTX64.EFI` | `EFI/BOOT/BOOTX64.EFI` |
| `build/fasm2/KERNEL64.BIN` | `EFI/KERNEL64.BIN` |
| `build/fs-v1/disk-desktop.img` | `EFI/RAMDISK.IMG` |

RAM 磁盘的修改在关机后丢失。从 UEFI 启动项进入后，记录以下信息。

- 机器型号、CPU、固件版本，存储控制器和键鼠类型。
- 本次构建来源、构建日期和是否使用诊断构建。有自定义修改时附 `BOOTX64.EFI` 与 `KERNEL64.BIN` 的 SHA-256。可在 macOS 用 `shasum -a 256` 计算。
- 从选择 UEFI 启动项开始的步骤、预期结果、实际结果和发生频率。
- 能看到画面时附照片或视频。黑屏或重启时请拍下黑屏前最后一个画面与大约等待时间。
- 有可用 COM1 时附从开机开始的纯文本串口日志，参数为 `115200 8N1`。如果只来得及记录几行，保留最后的 `K64-*-OK` 与完整错误行。报告 USB 探测结果时，也保留所有 `K64-USB-DEVICE` 行。


无 COM1 和 VirtIO 的回归用例使用 QEMU 的标准 VGA 和固件 GOP。它验证桌面启动、通过 `/rd/1` 保存并从卷 0 回读、用 Shell 列出 `/rd` 中的分区并进入，以及缺少启动盘时的屏幕错误消息。用例还核对固件镜像字节未改动，`/rd` 拒绝删除。Shell 用例另从 VirtIO 启动，验证缺少 RAM 盘时 `/rd` 和 `/rd/1` 不会落到外部盘的同名目录。

```sh
./build_fasm2.sh
python3 tests/stage2-desktop/check-hardware-boot.py build/test-gop/session \
    --bin-dir build/fasm2
```


### PS/2 缺失与单设备回归

测试使用无 COM1、无 VirtIO 的普通 EFI 启动路径。第一个场景关闭 QEMU 的 8042 控制器，检查桌面提示。后两个场景在临时内核中分别模拟鼠标和键盘握手超时，核对单设备提示，并用可用的设备打开开始菜单。

```sh
python3 tests/stage2-desktop/check-input-fallback.py build/test-ps2/input \
    --bin-dir build/fasm2
```


### xHCI 枚举与 USB 键鼠

真机在 UEFI 菜单有鼠标、进入 KolibriOS64 后鼠标无响应时，保持鼠标插在主机上冷启动，优先比较同一端口在固件菜单和桌面的行为。若桌面缺少鼠标，拍下顶部的 `USB xHCI: ...` 状态行；有 COM1 则保存 `K64-USB-HOST`、`K64-USB-PORTS` 和 `K64-USB-DEVICE`。主控记录的阶段为 `00` 未发现 PCI xHCI、`01` BAR0、`02` 寄存器、`03` 固件交接、`04` 就绪/复位、`05` DMA/启动、`06` 命令环、`07` 枚举、`08` 就绪。端口记录的 `total`、`pp`、`conn`、`oc` 分别为根端口总数、PORTSC 报告已供电、已连接、过流的数量（十六进制），`ppc` 表示主控是否支持独立控制根端口电源。`pp` 是寄存器读数，不是实测 USB 口的 5 V 电压。

没有 COM1 或普通镜像没有状态行时，使用诊断镜像。顶端的 `USB-DIAG` 与 PS/2 探测结果无关，始终可见；先冷启动拍一次，再移动鼠标或拔插后拍一次。`S` 是主控阶段，`PP` 是 PORTSC 报告已供电数/端口总数，`C` 是连接数，`OC` 是过流数，`HID` 和 `PS2` 分别是 USB 和 PS/2 已匹配的输入位掩码（`01` 键盘、`02` 鼠标），`RX=1` 表示当前 USB 鼠标端点收到过非空数据包。USB 鼠标与物理 PS/2 鼠标可以同时使用；键盘仍优先保留已工作的 PS/2 路径。

```sh
K64_USB_DIAG=1 OUTDIR=build/usb-diag ./build_fasm2.sh
python3 tests/stage2-desktop/check-xhci.py build/test-xhci/diag \
    --bin-dir build/usb-diag --diagnostic-only
```

Intel xHCI 在 `HCRST` 后等至少 1 ms 才读控制器寄存器。根端口电源夹具在 QEMU 实际寄存器中清除所有 PP 位，再启用 PPC 路径，检查内核重新置位以及 USB 键鼠在真实传输环上工作。夹具使用替代的 Intel PCI ID 检查复位等待路径，不等于真机电压或复位时序验证。

```sh
python3 tests/stage2-desktop/check-xhci.py build/test-xhci/root-power \
    --bin-dir build/fasm2 --root-power-only
```

固件接管夹具在 xHCI 交接前模拟一个可工作的 PS/2 键鼠。原生驱动取得控制权后，该模拟输入消失；用例关闭 QEMU 的 i8042，并用真正经过 xHCI 的 USB 键鼠打开 Tinypad 和输入文字。

QEMU 将 USB 键盘、鼠标、平板和 UAS 控制器直接接到 xHCI 根端口。关闭 8042 时，普通构建应完成命令往返，读取设备和配置描述符，并在串口逐条报告端口、VID、PID 和接口类型。用例核对 USB 3 根端口上的 UAS、USB 2 根端口上的键鼠，以及平板的普通 HID 接口。纯 USB 场景用鼠标双击打开 Tinypad，经键盘输入带 Shift 和方向键的文本。输入跨过传输环与事件环边界。平板用例只保留 USB 键盘和绝对指针，在 1280×768 的输出中，通过 QMP 发送带左右边距的绝对坐标并双击打开 Tinypad。移除鼠标后检查提示，并用左 Alt 和方向键移动指针、左 Alt+Enter 打开开始菜单。启用 8042 时，用例会显式切换 QEMU 的鼠标输入，确认 USB 与 PS/2 两只鼠标都能操作。另一场景会把测得的 LAPIC 频率减半，并发送无效的 Disable Slot 命令，检查失败提示和桌面启动。

编号平板夹具通过真实 xHCI 完成事件送入非字节对齐的 17 位有符号 X、20 位无符号 Y、独立坐标范围、重排按钮和 12 位滚轮字段。四个 Report ID 分别携带 X、Y、按钮和滚轮，用例同时检查按键状态保留、未知 Report ID 与截断包，并在宽屏留边模式下双击打开 Tinypad。同一会话切换 Caps Lock、Num Lock 和 Scroll Lock，核对指示灯报告及完成事件。

可单独编译并运行 `tests/stage2-desktop/hid-pointer-host.c`，验证 12 位相对轴的符号扩展、跨字节双轴滚轮、32 键范围、短包、描述符截断、32 位无符号绝对坐标、单轴报告和不同应用集合的隔离。使用 `python3 tools/gen-hid-pointer.py` 重新生成内核使用的解析器汇编。宿主用例也覆盖笔尖与侧键、离开感应范围、触点有效性和拆分坐标。QEMU 笔与触屏夹具分别向 xHCI 完成路径送入标准 Pen 和 Touch Screen 报告，验证不活动时保持指针位置，以及有效点击能打开 Tinypad。

```sh
python3 tests/stage2-desktop/check-xhci.py build/test-xhci/session \
    --bin-dir build/fasm2
```


### USB 2.0 Hub

```sh
python3 tests/stage2-desktop/check-usb-storage.py build/test-usb-hub \
    --bin-dir build/fasm2 --hub
```

QEMU 在无 8042、无 RAM 磁盘的场景中挂接两级全速 Hub，启用各自的端口供电。键盘和 BOT 磁盘连接到第一级 Hub，鼠标连接到第二级 Hub。用例用鼠标打开 Tinypad，从 USB 磁盘读取文件，键盘修改后保存，并在 QEMU 退出后逐字节核对文件。运行中拔出磁盘后，重复打开刚才读取的文件必须失败，编辑器中已打开的内容保持可用。持续轮询后拔出级联 Hub，检查指针退出、外层键盘继续工作和受影响设备槽释放。接着在空的下游端口接入替换鼠标，并插入另一块 FAT32 磁盘，确认新鼠标响应、原卷号可以重新读到新盘里的内容。另一场景检查桌面启动后插入的 USB 磁盘可与 RAM、VirtIO 盘共存，拔出只撤销 USB 卷。用例需要支持 `usb-hub,port-power=on` 的 QEMU。

根端口替换鼠标和运行时接入 Hub 后枚举其下游鼠标，由 `check-xhci.py` 一并验证。

### USB BOT 磁盘

用例从独立 EFI 介质启动，关闭 8042，省去固件 RAM 磁盘和 VirtIO 磁盘，然后挂接 USB 键盘、鼠标和 USB BOT 磁盘。只读场景验证应用装载、文件读取、拒绝保存及介质拔出，并逐字节核对镜像。可写场景覆盖原文件和另存新文件，核对主副 FSInfo 的分配提示均已清除，再从相同磁盘冷启动并重读两份内容。

```sh
./build_fasm2.sh
python3 tests/stage2-desktop/check-usb-storage.py build/test-usb/session \
    --bin-dir build/fasm2
python3 tests/stage2-desktop/check-usb-storage.py build/test-usb/reset \
    --bin-dir build/fasm2 --fault-recovery
python3 tests/stage2-desktop/check-usb-storage.py build/test-usb/aliases \
    --bin-dir build/fasm2 --aliases
python3 tests/stage2-desktop/check-usb-storage.py build/test-usb/luns \
    --bin-dir build/fasm2 --luns
python3 tests/stage2-desktop/check-usb-storage.py build/test-usb/large \
    --bin-dir build/fasm2 --large
python3 tests/stage2-desktop/check-usb-storage.py build/test-usb/removable \
    --bin-dir build/fasm2 --removable
```

故障夹具在隔离构建中让 GET MAX LUN 返回 STALL，检查默认控制端点复位后仍可访问 LUN 0。随后改写一次读取的 BOT 状态包签名，检查本次打开失败、再次打开成功。
设备路径夹具同时挂载 `/usbhd0` 和 `/usbhd1`，分别写入并校验宿主镜像。拔出首盘后，原生探针检查其旧文件和设备目录句柄返回 I/O 错误。Shell 从第二块盘回读原数据，再验证替换盘沿用首盘的路径。
多 LUN 夹具用 QEMU 的 `usb-bot` 接口连接三个 SCSI 逻辑单元。它检查前两个 LUN 分别落盘、第三个 LUN 保持只读，以及拔掉接口后两个 LUN 的旧句柄失效。[QEMU USB 文档](https://www.qemu.org/docs/master/system/devices/usb.html)
大磁盘用例创建稀疏 GPT 镜像，唯一可挂载的 FAT32 分区从 LBA 2³² 之后开始。用例从该 USB 磁盘引导并写入文件，再只读取宿主镜像的分区范围做字节核对，最后冷启动回读。
换卡用例以空槽和另一块有数据的 LUN 启动。保留 USB 接口，用 QEMU 监控命令插卡、弹出及直接换卡。检查 `/usbhd0` 恢复后的内容、旧卷的文件和目录句柄失效，以及同接口另一 LUN 的旧句柄仍可读取。[QEMU Monitor 文档](https://www.qemu.org/docs/master/system/monitor.html)

### PCI SDHCI

`python3 tests/stage2-desktop/check-sdhci.py --bin-dir build/fasm2` 用运行 PIO 的 SDSC 字节寻址卡检查外挂 FAT32，用运行 ADMA2 的 SDHC 块寻址卡检查无固件 RAM 盘启动。两种镜像均在桌面写入后冷启动回读，并在宿主校验分区表和文件内容。写保护用例在隔离内核中注入 CSD 写保护位，核对读取成功、保存失败和磁盘内容完整。ADMA2 夹具通过块设备入口读写 65 个扇区，检查跨分块的数据完整性，并使用 QEMU 跟踪确认发出了多块读写命令。

总线模式检查跟踪 SCR、ACMD6 和 CMD6，核对 SDHC 主控切换到四线、High Speed 及 50 MHz 时钟。SDSC 用例关闭主控的 High Speed 能力位。写保护夹具同时注入一次四线切换失败，确认驱动重新枚举后以单线模式继续读卡。

热换卡夹具从空槽启动，使用 QEMU 运行时介质更换插入 SDSC、拔出后替换为分区起始位置不同的 SDHC。检查卷号复用、拔卡后路径消失，以及从原卡打开的文件句柄在新卡挂载后仍返回 I/O 错误。

同一个会话随后启动 Files，在 SD 卷打开删除对话框再弹出介质。用例检查 Files 返回系统卷、移除 SD 卷入口，并在再次插卡后显示入口和卡中的文件。

### PCI IDE 总线主控 DMA

`python3 tests/stage2-desktop/check-ata.py` 用 QEMU 跟踪核实超过 LBA28 范围的 FAT32 读写确实使用 DMA，并检查写入内容跨通道重启仍可读取。`--dma-recovery` 在隔离构建中强制使用 LBA28，逐字节校验跨多个 PRD 和命令的 130 扇区读取，再注入一次完成错误。失败请求不得改写调用者缓冲，下一次读取应使用 PIO，HDDInfo 应显示当前模式。


## IconEdit

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 1 iconedit` 从 Graphics 菜单启动应用，检查 BMP 的加载与拒绝、调色板、绘制和擦除、三种翻转、清空、保存重读和背景平铺。宿主用 Pillow 独立解码保存的 BMP，并逐像素核对。

## Image Filtering

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 2 imgf animage` 检查 Graphics 菜单入口、BMP 和 PNG 读写、滤镜复位和叠加。宿主用 Pillow 独立核对灰度 PNG 和反色镜像 BMP 的全部像素。ANIMAGE 用例同时验证共享编解码改动。

## IRC 客户端

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 1 ircc` 从原版网络菜单启动客户端，通过宿主的临时本机监听核对注册、分段 PING/PONG、加入频道、成员及主题显示、发言、动作、私聊、改名和断开连接。还会在连接中切换 CP866、CP1251 和 UTF-8，核对西里尔字形、PONG 的原始字节以及 CTCP 请求和回复。

## 辅助处理器和核间中断

```sh
python3 tests/stage2-desktop/check-smp.py build/test-smp --bin-dir build/fasm2
```

默认启动一台有 4 个逻辑处理器的 q35 虚拟机，核对各 CPU 完成系统调用 MSR 校验和定向核间中断应答后的在线数、共享内核页的跨核 TLB 失效，以及辅助处理器的用户态进入、系统调用和本地定时器抢占与恢复。随后打开 CPUID，核对 `Online OS processors` 和普通应用在辅助核心执行的串口标记。用 `--machine pc --cpus 1` 可走单核回退场景。在交互式 QEMU 中可给 `tools/run-qemu-debug.py --desktop` 加上 `--smp 4`。

用 `--cpus 32` 可验证大规模枚举、分批自检和桌面调度，CI 也运行该场景。用 `--x2apic` 可在 4 核配置中覆盖 x2APIC。超过 255 核时测试自动要求 QEMU 提供 x2APIC，宿主的 QEMU 必须支持在 TCG 中模拟该功能。

```sh
python3 tests/stage2-desktop/check-smp.py build/test-smp-288 --bin-dir build/fasm2 --cpus 288
```

本地 QEMU q35 已验证 256 和 288 核配置。288 核也通过了同一进程的双线程并行与共享页重映射测试。

构建时启用 `K64_NATIVE_TEST=1` 后，可用以下命令通过 Files 启动同进程双线程探针。QEMU monitor 会核对两个用户线程同时在不同核心上运行、CR3 一致，并等待共享页重映射的磁盘结果。4 核场景要求两个线程均运行于辅助核心。CI 另测启动核心与唯一辅助核心并行执行的 2 核场景。

```sh
mkdir -p build/test-smp-native
cp build/native-test/disk.img build/test-smp-native/disk.img
python3 tests/stage2-desktop/check-native.py build/test-smp-native build/test-smp-native/disk.img \
    --boot-bin-dir build/fasm2 --cpus 4 --smp-parallel
```

## JPEG 和 XBM 解码

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 2 kiv-jpeg imgf animage` 用 Pillow 独立生成并解码基线、渐进、灰度和 CMYK 样例。用例核对两个查看器的像素和损坏文件回退、ANIMAGE 导入后另存 BMP，以及 Image Filtering 的反色与 PNG 导出。查看器用例也逐像素检查 X10 与 X11 的 XBM 位序、行填充和截断回退。
同一个 KIV 用例生成两种 ZX Spectrum 屏幕文件，核对跨行取样、亮色、FLASH 的两个相位、同目录切换和错误尺寸回退。

### ScrV 与 FillScr

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 2 scrv kiv-png` 通过 Run 打开原生 ScrV，核对原始屏幕、带 17 字节头且路径含空格的文件、静态 FLASH 相位、无效文件和 Esc 退出。随后用原版 FillScr 路径设置四色背景，核对 RGB 字节顺序、无效分量和随机填充。同一批验证 KIV 中共享解码器的动画和文件浏览功能。

### FLI Player

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 fliplayer` 从 Run 打开 FLI，再从 Files 打开 FLC。QEMU 用例逐像素检查两种调色板、BRUN、LC、SS2、COPY 和 BLACK 块，验证暂停期间画面不变、停止和循环，以及损坏帧提示。修改 C 源码后，用 `python3 tools/gen-fliplayer.py` 更新 fasm2 包含文件。
该用例还核对原始、PackBits、LZW TIFF 的像素，覆盖多条带、水平差分、`.tif` 与 `.tiff` 同目录切换及无效目录偏移回退。
CCITT 1D 夹具检查低位优先码流的像素，并验证破坏条带码字后当前图片仍可查看。

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 webview` 检查本地渐进 JPEG、损坏 JPEG 后继续加载图片，以及通过无扩展名 URL 加载超过 128 KiB 的 HTTP JPEG。用例同时检查 PNG、页面重定向和历史。

## XCF 图像

`python3 tests/stage2-desktop/check-xcf.py --bin-dir build/fasm2` 通过文件关联打开多图层 XCF，核对隐藏层、负偏移、蒙版、图层不透明度及 Multiply 的合成像素。用例另检查原始索引色、多分块 RLE 灰度、同目录浏览、zSea 加载，以及错误图层指针和截断数据后仍可查看上一张图像。

## WebView 排版与纯文本

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 3 webview httpget dl` 从桌面验证列表编号、分隔线、删除线、行内颜色和右对齐的实际像素，并核对本地和 HTTP 纯文本保留标签、实体和换行。HTTPGet 和 Downloader 使用同一 HTTP 响应解析器。

WebView 表格用例按实际像素位置核对自动列、固定像素列、百分比列、表头对齐、不同列数的行和省略结束标签的排版。用例也检查嵌套表格内容留在原单元格，以及表格后的正文恢复原边距和颜色。

同一 WebView 用例还检查本地、HTTP 和内嵌 GIF，验证内嵌 PNG、无填充的 Base64、无效数据的替代文本，以及 `data-large-image` 与 `data-src` 的地址优先级。

字符编码用例核对 Windows-1251 的 HTML 声明和图片替代文字、CP866 纯文本和框线字符、XML 的 KOI8-R 声明、KOI8-U 的乌克兰语字形及 UTF-8 BOM 的优先级。HTTP 用例确认响应声明优先于 HTML 声明，手动切换用例检查浏览历史能恢复所选编码。

同一用例核对 Windows-1252 的重音字母、欧元符号和省略号，验证本地及 HTTP 页面能在独立的标签页显示源码、浏览历史恢复显示模式、相对 iframe 链接、带 BOM 的 Internet Shortcut 以及快捷方式循环的退出条件。

链接操作和剪贴板用例一起跑可用 `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 3 webview clipboard dl`。WebView 用例操作右键菜单、键盘选择和图片中键，确认剪贴板中的实际路径、独立窗口与标签页、跨页面锚点及 Downloader 在 FAT32 上写入的内容。

用 `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 3 webview cedit dl` 验证浏览器与编辑器、下载管理器的联动。WebView 用例确认 Ctrl+N 和 Ctrl+J 打开相应窗口，F2 直接打开本地文件，两次编辑同一个 HTTP 页面会留下两个与服务器响应正文逐字节一致的 FAT32 副本。F11 隐藏图片时保留替代文本，测试服务记录到的只有页面请求，再按 F11 会恢复图片。

同一 WebView 用例检查 Ctrl+H 和菜单打开的标签页历史、Shift+Tab 切换标签页，以及 Ctrl+方向键的前进后退。HTTP 夹具使用带 `&amp;` 字面量的长查询参数，检查历史页的可见文字和再次打开时服务器收到的完整地址。

DOCX 夹具覆盖 Store 和 DEFLATE 两种 ZIP 成员、Word 正文的段落和制表符、Ctrl+U 源代码、F2 的 XML 副本及原生文件关联。缺失主 XML 和解包后超过 256 KiB 的文档返回错误。测试从 FAT32 检查 XML 副本的原始字节，并核对临时解包目录已清理。

格式夹具逐像素检查粗体、斜体、下划线、删除线、文字颜色和右对齐，也核对关闭样式后正文恢复普通字形。表格探针检查三列不等宽、横跨前两列的单元格、第三列在两行间保持对齐，以及表格后的正文位置。

纵向合并夹具覆盖缺省与显式续接、横纵组合并、被合并区域内的嵌套内容、失配和孤立续接。像素探针核对相邻列的位置、跨行文字占用的高度，以及合并在表格末行结束时后续正文的位置。

长地址用例将 WebView 复制的 URL 粘贴到桌面 Run 和 Terminal。Run 用例覆盖 Ctrl+A 替换、Home 定位及插入程序名，Terminal 用例粘贴超过 1024 字节的地址并从 Shell 启动应用。宿主 HTTP 服务核对这两条路径收到的完整查询字符串。

## zSea 图像查看器

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 zsea kiv-png kiv-jpeg` 验证 Graphics 菜单启动 zSea、文件信息、四种目录排序、缩放档位、全屏和选项保存。日期用例在 FAT32 目录中写入独立的修改日期，核对日期顺序。选项用例核对取消后不保留更改、配置的方向键步长、预览文件名、PNG 双线性缩放及垂直翻转的像素，以及重启应用后恢复设置。两个 KIV 用例验证共用的 PNG、JPEG 和 XBM 解码。

## Shared resources

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 reshare` 从 Development 菜单启动查看器，逐像素校验四个共享资源标签页，并确认关闭窗口后重新打开仍能访问资源。

`check-native.py` 的普通 ABI 用例另外覆盖多页共享区的尺寸检查、跨进程只读映射、禁止执行、创建者关闭后保留现有映射、进程故障后的引用回收和再次创建时的清零。

## Classic KFM

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 kfm` 从 System 菜单进入 File Managers，再启动 Classic KFM。用例检查左右栏独立浏览、选卷、按大小排序和目录统计，并在宿主核对批量复制、移动目录树、新建文件夹、取消及确认删除的 FAT32 结果。

`atapi-tray` 用例另从 KFM 选盘菜单操作 IDE 托盘，并检查恢复后打开相应卷。

## MidAMP

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 1 midamp` 从 Multimedia 菜单启动播放器，读取含有独立速度轨和运行状态的 MIDI，验证播放、暂停、移调、损坏文件拒绝和播放列表保存。QEMU 扬声器录音由宿主独立测量音高。

## Pixie Audio

`python3 tests/stage2-desktop/check-pixie.py --bin-dir build/fasm2` 验证 Multimedia 菜单、WAV 关联、目录列表、指定曲目优先和自动换曲。宿主从 QEMU 录音核对音调顺序，从 FAT32 镜像核对列表移除、取消删除与确认删除的结果。测试从旧版 `PIXIE.INI` 启动，逐像素核对原版播放条和紧凑皮肤，拖动两个模式的窗口并在重启播放器后检查各自的位置及目录。

## C-Media CMI8x38

`python3 tests/stage2-desktop/check-cmi8x38.py --bin-dir build/fasm2` 在隔离内核中用 QEMU PCI 测试设备提供配置空间，并用寄存器夹具模拟 CMI 原生 DMA 游标。用户态探针通过实际 PCM 系统调用提交音频。夹具检查 48 kHz 和模拟混音器编程、单声道展开、DMA 环回卷、无效游标后的停机与下一次立体声播放。

## ForteMedia FM801

`python3 tests/stage2-desktop/check-fm801.py --bin-dir build/fasm2` 在隔离内核中用 QEMU PCI 测试设备和 FM801 寄存器夹具，验证驱动探测、AC’97 主通道、48 kHz 双缓冲 DMA、两个周期边界、单声道展开，以及无效 DMA 计数后的立体声恢复。数据经用户态 PCM 系统调用提交。真机模拟输出仍需验证。

## SiS 7012 AC’97

`python3 tests/stage2-desktop/check-sis-ac97.py --bin-dir build/fasm2` 用隔离内核把 QEMU 的 AC’97 设备接到 SiS 路径。夹具交换状态与剩余计数寄存器，校验模拟输出门控及以字节计的 DMA 描述符，再交给 QEMU 的 AC’97 DMA 播放。宿主录音核对连续八段音调、左右声道及原版 KPCK 样本波形。实体控制器仍待验证。

## VIA AC’97

`python3 tests/stage2-desktop/check-via-ac97.py --bin-dir build/fasm2` 用隔离的 QEMU PCI 寄存器夹具运行 VT82C686、VT8233A 和 VT8251 三个变体。测试程序通过原生 PCM 系统调用提交数据，夹具按驱动实际写入的描述符读取 DMA 样本，核对 AC-link、各变体的输出格式、单声道展开、环回卷、VT8251 的环末重启动作和故障后恢复立体声。实体模拟输出仍待验证。

## GOP 宽屏与像素格式

用例在 QEMU 标准 VGA 上逐像素核对 800×600、1920×1080、2560×1440、3840×2160 和 3200×2400 下的桌面与留边。允许 4K 输出的环境分别注入 1080p 首选模式和仅由探测协议提供的 1080p EDID，确认两条路径都能选中 1080p。其他用例验证缺失或无效 EDID 的回退、模式切换失败时尝试其他模式，以及 RGBX 物理红蓝通道顺序。

4K 与 RGBX 用例还连续移动光标，检查新位置的缩放像素和旧位置恢复后的背景。4K 用例在同一启动中通过 `Ctrl+Alt+F9` 切换三种视口，逐像素检查画面、清空或重绘留边以及安全区中的局部刷新。16:9 的铺满和安全区用完整 Home 原图作为默认背景，等比模式仍使用旧的 4:3 裁片；宿主从原始 PNG 独立解码并叠加快捷方式作为期望。另用只有 USB 键盘和平板的 GOP 夹具，从安全区缩放后的物理坐标点击底部开始菜单。模拟器不能重现实体显示器的过扫描或测量真机帧率。

另用 `check-packaged-desktop.py --resize` 启动发布镜像，通过 RFB 调整 VirtIO GPU 的扫描输出，覆盖长宽比变化、901×677 的奇数尺寸、4096×3072 大尺寸和恢复原尺寸。每次调整后逐像素比较画面。

```sh
./build_fasm2.sh
python3 tests/stage2-desktop/check-gop-scanout.py build/gop \
    --bin-dir build/fasm2
```

## QEMU Unarchiver Unz

```sh
art=build/test-qemu/unz
mkdir -p "$art"
python3 tests/stage2-desktop/check-unz.py --prepare "$art/disk.img"
python3 tools/run-qemu-debug.py --desktop --disk "$art/disk.img" --art-dir "$art"
```

在另一终端运行 `python3 tests/stage2-desktop/check-unz.py "$art/disk.img" --art-dir "$art"`。用例从经典菜单和 Run 启动 Unz，核对选择、翻页、单文件及整包解包。宿主直接从 FAT32 镜像比对 Store、DEFLATE、空文件和嵌套目录，并检查目标重名和 CRC 失败时的落盘结果。无窗口用例从 Run 验证带引号及重复的成员选择，从 Shell 验证默认目录、缺失成员和参数错误的退出状态。ZIP64 用例用小体积归档验证 64 位字段、最大长度注释、延后尺寸描述符，并检查越界尺寸、多卷标记和损坏字段返回失败。名称用例检查 CP437、UTF-8 和 Info-ZIP Unicode Path 的窗口字形、VFAT 长文件名及原始内容，并覆盖 CRC 错误和不合法 UTF-8。

`unz -m <字节数>` 可限制每个待提取成员的解包大小。WebView 的 DOCX 定向用例覆盖该限制与隐藏解包模式的联动。

## QEMU MyKey 全局快捷键

普通构建后复制 `build/fs-v1/disk-desktop.img`，以该副本启动桌面。运行 `python3 tests/stage2-desktop/check-mykey.py <工件目录> <磁盘副本>`，验证键名、自定义名称、左右精确捕获、任一侧回退、参数、磁盘配置、拒绝重复组合、第 15 条的编辑及前台按键隔离。关闭 QEMU 后用同一磁盘冷启动，在新工件目录运行同一命令并追加 `--restored`，验证恢复和删除。冷启动场景也可通过关闭 8042 并直接连接 xHCI Boot 键鼠运行。

运行 `python3 tests/stage2-desktop/check-mykey.py --make-import-disk <导入测试盘>` 生成带 `/MYKEY.INI` 的磁盘。用该磁盘启动桌面，再运行 `python3 tests/stage2-desktop/check-mykey.py <工件目录> <导入测试盘> --imported`。用例核对旧格式的左右修饰键、原生程序路径映射、参数、重复和无效条目跳过、F4 提交后启动程序，以及零条可用时保留现有配置。`/OEM.INI` 用例核对 CP866 到 UTF-8 的实际落盘内容，并验证第 15 条可见、第 16 条被跳过。旧原生磁盘可以用 `--restored` 复验 `KHK1` 和 `KHK2` 迁移。


## QEMU Debug Board

用 `K64_NATIVE_TEST=1 ./build_fasm2.sh` 构建。运行 `python3 tests/stage2-desktop/check-board.py <测试盘> --prepare` 生成带诊断消息探针的桌面盘。用该盘启动 QEMU，再运行 `python3 tests/stage2-desktop/check-board.py <测试盘> --art-dir <工件目录>`。

用例核对原版菜单及桌面快捷方式、消息切换、纵向窗口、拒绝超容量窗口与无效写入、回绕后的完整落盘顺序、自动保存和 F2 打开 Tinypad。画面检查使用 6×9 原字库逐像素核对西里尔字母、制表线、序号符号和第 80 列，另行检查翻页后的文本、Tinypad 的 8×16 CP866 字形，以及编辑保存后的文件字节。以 `-serial none` 启动时，可为验证命令添加 `--no-serial`，通过桌面画面和内核消息页确认启动日志。

## e80 ZX Spectrum 模拟器

`python3 tests/stage2-desktop/check-e80.py --bin-dir build/fasm2` 从经典菜单启动 e80，并用自制的 48K SNA 快照验证 Z80 指令执行、颜色与键盘按下和释放。用例还检查损坏的栈地址、快照回存和恢复、SCR 导出以及重新启动 ROM。

## Uxn／Varvara 模拟器

`python3 tests/stage2-desktop/check-uxn.py --bin-dir build/fasm2` 通过 Run 加载自制 ROM。夹具用像素验证双图层与精灵、屏幕向量、控制器和鼠标的按下及释放、普通文件读入、F1 缩放及四路音频结束向量。

## QEMU 二维演示

用普通桌面镜像启动一个新的 QEMU 会话，与检查器共用工件目录。在第一个终端启动虚拟机，桌面出现后在第二个终端运行检查器。

```sh
mkdir -p /tmp/k64-demos
cp build/fs-v1/disk-desktop.img /tmp/k64-demos/disk.img
python3 tools/run-qemu-debug.py --desktop --display none --art-dir /tmp/k64-demos \
    --disk /tmp/k64-demos/disk.img

# 第二个终端
python3 tests/stage2-desktop/check-indexed-demos.py /tmp/k64-demos
```

检查器从 2D Demos 菜单启动 Plasma、UnvWater、MoveBack 和 Tube。它核对 Plasma 的正弦纹理与调色板、UnvWater 边缘的蓝色波纹、MoveBack 灰度异或图案及 Tube 两次旋转后的取色与跨帧衰减，并检查动画变化。前三项按 Esc 返回桌面，Tube 用空格验证任意键退出。重复截图复用同一个 PPM 文件。

在独立的新桌面会话中可继续运行以下用例。每个用例使用自己的 FAT32 副本和 QEMU monitor 目录。

| 检查器 | 核对行为 |
| --- | --- |
| `check-polygon-demos.py <工件目录>` | Firework 粒子、TranTest 批绘、Cube 随鼠标改变投影、Web 全屏退出，以及 Tinyfrac 的定点像素、输入与整幅平铺桌布。 |
| `check-orbit-demos.py <工件目录>` | Eyes 原版位图和两种鼠标方位、点击退出，Spiral 几何与色相变化，Waved area 和 Crown 的旋转点阵，以及 Ray tracing 的彩色光照与关闭按钮。 |
| `check-buddhabrot.py <工件目录>` | 等待 1 亿个样本渲染结束，核对整个 600×600 蓝色通道的 SHA-256，再检查 F8 拉伸桌布。TCG 执行时间较长。 |
| `check-labyrinth.py <工件目录>` | 与独立定点射线模型核对迷宫贴图、键盘移动、碰撞、鼠标转向及退出。 |
| `check-example.py <工件目录>` | 从开发菜单用 Tinypad 打开原生示例，再启动对应的可执行文件并核对文字。 |

## QEMU 空闲屏保

先用 `python3 tests/stage2-desktop/check-screensaver.py <测试盘> --prepare` 生成一分钟空闲配置的桌面盘。像上例一样启动该盘，再运行 `python3 tests/stage2-desktop/check-screensaver.py <工件目录>`。用例等待两次实际空闲超时，分别通过移动鼠标和按键唤醒，通常至少耗时两分钟。正式镜像的配置位于 `/SETTINGS/SYSTEM.INI`。

## 一次构建，批量验证桌面应用

```sh
K64_NATIVE_TEST=1 ./build_fasm2.sh
python3 tests/stage2-desktop/run-app-checks.py --jobs 2
```

每项检查在宿主临时目录中启动自己的 QEMU 和可写 FAT32 副本。退出后回收镜像、截图和声音录制。可在命令末尾列出用例，例如 `piano fifteen games games-custom`。Piano 用例解析 QEMU 录制的 WAV 检查三个音高。两个 Game Center 用例分别核对原版配置和替换过的 FAT32 配置。列表见脚本的 `--help`。


View3DS 用例覆盖原版房屋、多对象与截断的 3DS、ASC、二进制 STL，以及从 Files 双击带科学计数法坐标的文本 STL。五子棋用例用独立评分算法验证电脑的应手。扫雷用例通过 QEMU 临时快照重玩同一盘，检查踩雷、双键开格、逐格数字和胜局锁定。Just Clicks 用独立棋盘计算每次消除后的重力和空列合并。Pong 用例分别从桌面和 Game Center 启动两个不同的原版游戏。

批量运行时，各虚拟机共享一份 EFI 启动镜像，通过写时复制隔离改动。普通用例从同一份桌面盘副本启动；使用专用配置的用例生成自己的测试盘。所有临时镜像均在宿主临时目录中自动清理。


`sudoku` 检查输入、求解、取消文件对话框、损坏题面和 FAT32 保存。用例 `poweroff` 和 `reboot` 分别等待 QEMU 的关机状态和第二次完整启动。`rdsave` 把 EFI 提供的 RAM 盘和持久化目标置于两个设备，保存后比较整个镜像。`rdsave-no-image` 覆盖普通磁盘启动。`lights` 与 `mblocks` 从原版 Game Center 打开游戏并实际完成一局。

`2048` 用原版存档验证四向合并与持久化。`rtfread` 从 LITT 字体独立解码笔画，与屏幕像素对照，并覆盖格式切换、打开文件及损坏文档。`rsquare` 对照细胞自动机模型校验手动与定时演化。`pipes` 旋转实际游戏棋盘并接通终点，`msquare` 验证两位数字模、棋盘缩放与行列合计。

`fb2read` 从桌面打开书籍，使用原版 Tahoma 文件计算期望笔画与平滑色，再核对目录、注释超链接、返回、搜索、文件选择和损坏 XML。

`graph` 覆盖菜单启动、Files 双击、文件名插删、Tinypad 编辑以及函数和折线坐标。QEMU 像素与 Python 独立计算的曲线逐列抽样比较。

`associations` 用 FAT32 测试盘验证 Files 的原版格式文件关联、丢失程序时继续查找、循环配置回到字节预览，以及用 F8 选择程序或用 F4 输入路径。测试从宿主读取盘上的配置，检查默认关联写回及其余配置内容。

`table` 从原版菜单加载一份带公式的 `.TBL`，用像素检查验证重算、循环引用、相对引用粘贴与拖填。宿主直接读取 FAT32，核对原版表格的行高列宽、公式保存和 CSV 的计算结果。用例还检查错误文件加载后原表仍可使用，以及从 Files 打开已保存表格。

`tmpdisk` 从 System 菜单创建两个临时盘，在 Files 中创建文件，用 F6 切盘，并卸载其中一个卷。原生探针另测 33 MiB 和 1 GiB 的容量边界、跨临时盘复制、活动句柄和未提交写入时拒绝卸载，以及卸载后复用编号。

`virtdisk` 构造包含两个 MBR FAT32 分区的 RAW 文件，并打散源文件的簇链。用例通过 Run 的命令参数和 Disk images 窗口分别挂载只读、读写镜像，在 Files 浏览两个分区，检查只读和源文件保护，再从宿主读取镜像核对写入和另一分区的原始内容。用例还同时挂载 GPT 和无分区表的 FAT32 镜像，验证 GPT 扫描跳过 EFI 系统分区，以及卸载其中一个镜像后仍可访问另一个。

`virtdisk-iso` 构造普通 ISO9660、包含 Unicode 文件名的 Joliet 和根目录区段损坏的镜像。QEMU 用例从 Run 或 Files 挂载镜像，检查跨块列目录、预览和定位读取、只读保护、复制文件和目录树，以及损坏的镜像无法挂载。宿主从 FAT32 源盘读回复制结果，并核对两份原始镜像的字节。

同一用例还构造由三个不连续区段组成的文件，核对目录只显示一个条目，区段长度未对齐时读取会跳过填充，并从 FAT32 逐字节比对文件复制和目录树复制的结果。标识不一致的区段链必须报告读取失败。

交错 Joliet 夹具同时包含单个交错区段，以及混用连续区段和两种交错布局的文件。夹具用不同内容区分数据、间隙、扩展属性和对齐填充。QEMU 验证预览到文件尾、从镜像复制文件与目录树、拒绝越过卷边界的文件单元。宿主从 FAT32 逐字节核对复制结果。

`atapi-ide` 和 `atapi-mixed` 把这些数据盘作为 QEMU 光驱介质。用例核对原版风格的设备路径、文件预览和定位读取、复制结果及运行时换盘。原生探针在换盘前打开文件和目录，确认换盘后旧句柄的读、定位和列目录均失败，重新打开能读到新盘内容。混合配置还会在空托盘插盘，通过 Files 的 F6 找到新卷，并用 HDDInfo 核对两类传输方式。运行前用 `K64_NATIVE_TEST=1 ./build_fasm2.sh` 构建测试探针。

`atapi-tray` 启动 CD Tray，用键盘操作 IDE 光驱，再用鼠标操作 AHCI 光驱。QEMU 监视器核对有盘和无盘托盘状态，原生探针检查弹出后旧句柄失效，重新装载同一张盘后再次打开能读到数据。

`notify` 从 Run 执行原版路径 `/sys/@notify` 及短命令，逐像素检查标题、多行正文、进度条、禁止点击关闭、另一进程更新与关闭，以及更高卡片避让现有卡片。用例还检查无效更新不会清除现有通知、普通通知会自动消失，以及 Shell 显示句柄后可据此关闭通知。`thashview` 同时覆盖已有单行通知接口、图标和焦点。

`python3 tests/stage2-desktop/check-optical-sessions.py` 构造有两棵目录树的数据盘。测试内核在实际 ATAPI 命令完成后替换 TOC 回包，验证最后会话的 Joliet 目录能分别读取两个会话的文件、越界会话地址会回退到会话零，以及换入单会话光盘后会重置起始位置。最后换入交错数据盘，核对通过 IDE ATAPI 读取文件头和末尾。

`httpget` 从 Network → Clients 操作下载器，临时启动宿主回环 HTTP 服务并逐字节核对 FAT32 中的下载结果。独立 TCP 对端可控制丢包、分段、部分确认和 DNS 回答。测试目录仅保留最近一张网络窗口截图。

```sh
python3 tests/stage2-desktop/run-app-checks.py httpget
python3 tests/stage2-desktop/check-network.py /tmp/kolibri-net --bin-dir build/fasm2 --tcp
```

`cedit` 从 DocPack 打开完整系统调用手册，并核对原版工具栏、字形、跳行、搜索替换、多标签编辑、剪贴板、撤销与重做和 FAT32 保存。

`dl` 同时启动两个下载进程，让后启动的进程先完成，逐字节检查两个文件。另测隐藏模式、显式目标、截断响应、非法附件名和 ZIP 自动解压。`check-stream-media.py` 使用临时 RAM 盘和只读 USB 盘，验证跨设备复制文件与目录、移动拒绝及暂存文件改名提交。结束后自动删除测试镜像。

```sh
python3 tests/stage2-desktop/run-app-checks.py --jobs 2 dl httpget
python3 tests/stage2-desktop/check-stream-media.py --bin-dir build/fasm2
```

`webview` 从 Welcome 打开原版 HTML，对照字库和 PNG 检查像素，验证搜索、标签切换、网络图片、跳转后的相对链接及浏览历史。可用 `python3 tests/stage2-desktop/run-app-checks.py webview` 单独运行。

`snake` 检查原版菜单、配置读写、转向与反转、关卡碰撞和重生。`tetris` 在 QEMU 内用按键摆放真实方块，与独立棋盘模型对照消行、分数和重开。`flpybird` 从实际帧读取鸟的位置与管道缺口，按空格飞过并核对分数及结束画面。`classic` 还会对照 14 个游戏快捷方式的原始图标。

```sh
python3 tests/stage2-desktop/run-app-checks.py --jobs 3 snake tetris flpybird
```

`sw` 用左右键逐艘布舰，检查长度、方向和禁邻规则，再通过自动布舰完成一局人机对战。可用 `python3 tests/stage2-desktop/run-app-checks.py --jobs 2 sw mine` 同时验证右键边沿与组合键。


## VNC Viewer

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 vncc` 从经典菜单连接宿主回环上的 RFB 测试服务。用例校验真实的 DES 密码响应、三个协议版本、Raw、CopyRect、RRE、TRLE 混合帧以及连续 ZRLE 矩形，然后对照屏幕像素和远端收到的键盘、按键和滚轮报文。ZRLE 用例让第一个矩形跨 TCP 接收窗口，第二个矩形引用同一 zlib 字典，并检查解压出的多余数据会被拒绝。远端光标用例发送 80×70 的指针，按像素检查热点、透明遮罩、空形状恢复背景和移出远端画面后的默认箭头。测试也覆盖远端调整尺寸、越界矩形、缺失调色板和断开后的重新连接。

## 鼠标设备、Dino 与 Telnet

`mousecfg` 驱动 PS/2 鼠标，通过面板像素和磁盘上的 INI 检查按键、滚轮、速度、小键盘和重启恢复。`mousecfg-serial` 给第二个 UART 接入 QEMU Microsoft Mouse，检查三键和相对移动。`usb-wheel` 关闭 i8042，从 xHCI 键鼠打开 Welcome，检查滚轮向下滚出标题，再向上返回标题。

`dino` 从桌面启动，按原版图集识别跳跃和下蹲姿态，等待碰撞后重开并检查最高分。`telnet` 在宿主回环地址起临时服务，从 Network 菜单连接，核对分段协商、实际回复字节、屏幕颜色和正常断开。

```sh
python3 tests/stage2-desktop/run-app-checks.py --jobs 3 mousecfg mousecfg-serial usb-wheel dino telnet
```

`ftpc` 通过原版 FTP 菜单连接宿主临时起的双通道服务，核对筛选、目录变更、协议日志、被动模式回退和逐字节的上传下载。负例在发送部分数据后返回 426，校验 FAT32 上原文件完整。`reversi` 从 Game Center 启动，独立计算合法翻子结果并核对整盘棋与重开。

`python3 tests/stage2-desktop/check-ftpd.py /tmp/k64-ftpd --bin-dir build/fasm2` 从原版 Network → Servers 菜单启动服务端。宿主客户端通过仅绑定宿主回环地址的 QEMU 转发端口连接，验证并行登录、账户权限、目录隔离、PASV/EPSV/PORT、目录管理及二进制传输。用例连续下载 24 次，检查 TIME_WAIT 期间可重用被动端口。覆盖上传期间先确认数据已经写入暂存区，再关闭服务并检查 FAT32 中原文件和其他账户的数据。

```sh
python3 tests/stage2-desktop/run-app-checks.py --jobs 2 ftpc reversi
```

`xonix` 用原版图块核对地图和玩家轨迹，并独立解码 FAT32 高分文件。`kosilka` 检查内置关卡和重试，`kosilka-pack` 使用临时磁盘上的双关测试包检查换关与通关。

`kpack` 在临时磁盘中放入原版字体和两种带过滤的 KPCK 样本，从桌面操作压缩、解包和错误目标。宿主用 Python LZMA 独立解码，并逐字节比较 FAT32 输出。`c4` 从 Game Center 打开四子棋，核对原版 PCX 颜色、电脑应手、三种连线和满列处理。

```sh
python3 tests/stage2-desktop/run-app-checks.py --jobs 2 kpack c4
```

`animage` 从桌面打开图形编辑器，使用真实鼠标绘图，检查撤销、重做、选区及整幅画布的系统剪贴板传输。Clipboard Viewer 的缩略图与独立解码后缩放的 BMP 逐像素比对，并检查图像和十六进制切换。通过 FAT32 读取导出的 BMP 和 PNG，用 Pillow 比较像素，也从宿主生成的图像反向验证导入。原生 ABI 探针另外检查堆隔离、收缩清零、图像剪贴板跨页读写及末尾短读。

`fasm` 从桌面编译并运行示例，将 FAT32 上的结果与宿主编译结果逐字节比对，然后检查长文件名头文件、SIMD 指令和错误恢复。镜像构建器的目录导入、Unicode 名称、跨簇目录和短名冲突由 `python3 tests/stage2-fs/fat32_model.py` 验证。

`appplus` 从原版快捷方式进入附加软件面板并启动 FTPC。`appplus-choose` 通过 Files 的目录选择器设置两个目录别名，启动程序并传递参数。`appplus-volume` 在单独的 FAT32 卷上安装样本程序，检查 APP+ 自动寻找附加目录。`donkey` 在 Game Center 启动原版游戏，核对字模、车道和暂停恢复。

`notes` 从 APP+ 打开便笺，核对原版复选框像素，修改、勾选及删除不同条目，并从 FAT32 回读笔记。`donkey` 另外录制 QEMU 的 PC 扬声器，分别验证换道和碰撞音序。

`playnote` 在 QEMU 中挂载 AC’97 设备并录制 WAV，验证跨过整个 DMA 环的八段音频，再将压缩采样的输出与宿主独立解码的波形对齐。`beat` 从 APP+ 打开原版节拍器，用键鼠调整速度、拍号和重音，检查录音中强弱拍的次序。两项均使用临时音频文件。手动启动时可通过 `--pcm-audio coreaudio` 将 PCM 路由到 macOS 宿主。

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 playnote-es1370` 使用 QEMU 的 ES1370 做同一套录音对照，覆盖 48 kHz 到 44.1 kHz 的转换、单声道扩展和 DAC2 DMA 环回卷。

`python3 tests/stage2-desktop/check-mp3info.py /tmp/k64-mp3info --bin-dir build/fasm2` 用 Run 和 Files 验证 MP3 Info。测试样本覆盖 MPEG 2.5、截断数据、跨块首帧、Xing 统计、ID3v2.4 页脚和 ID3v1.1 音轨。

`python3 tests/stage2-desktop/check-ac97snd.py /tmp/k64-ac97snd --bin-dir build/fasm2` 从 Files 打开 M3U，验证相对路径、自动换曲、暂停、恢复、停止和标题栏关闭。QEMU 录音核对 32 位源码树附带的 `data/common/sine.mp3` 和带奇数字节元数据块的 32 kHz 立体声 WAV 的音高及左右声道关系。测试生成标准 XM 和 XMStrip 模块，核对普通差分和 ModPlug ADPCM 的两个乐段音高，验证暂停后按 End 跳转，以及拒绝样本数据截断的文件。

同一用例从独立播放列表窗口暂停、切换曲目并检查当前曲目高亮。关闭列表时主播放器继续运行，关闭主播放器时列表自动退出。两首曲目的循环用例检查顺序、末曲回绕和关闭循环后的停止状态，并从录音量化左右声道衰减，确认换曲时保留平衡。另通过 Run 执行 `ac97snd -h /walk.wav`，逐帧核对桌面与任务栏，并录制 PCM 验证单曲完整播放。

`python3 tests/stage2-desktop/check-volume.py /tmp/k64-volume --bin-dir build/fasm2` 从 System Panel 打开 Volume，核对原版图形和鼠标、键盘操作。用三种频率的录音测量 5 档、满档和静音的实际信号，并用同一块 FAT32 盘冷启动核对静音恢复。冷启动用例也检查 Ctrl+Alt+方向键、弹窗复用和 MyKey 精确绑定优先级。

`playnote-hda` 和 `playnote-hda-ich9` 使用相同音源测试 Intel HDA。前者使用 ICH6 上的线路输出，后者使用 ICH9 上地址为 2 的扬声器编解码器。手动验证 HDA 时运行 `python3 tools/run-qemu-debug.py --desktop --pcm-device hda --pcm-audio coreaudio`。

`python3 tests/stage2-desktop/check-hda-jack.py --bin-dir build/fasm2` 在隔离内核中模拟同时具有扬声器和耳机的编解码器，验证共享路径、外部放大器、插入与拔出、静音命令失败后的恢复，以及固件禁用检测时的输出。

`playnote-sb16` 与 `playnote-sb16-alt` 用相同音源测试 Sound Blaster 16，分别使用 `0x220`／DMA 5 和 `0x240`／DMA 6。后一项同时配置一块没有编解码器的 HDA 控制器，验证系统能回退到 SB16。宿主检查左右声道、八个频率的顺序和 KPCK 样本波形。

`lines` 从 Game Center 打开 Color Lines，读取棋盘和三个预告颜色，通过鼠标选择、取消、移动，再验证补子、F2 重开和退出。同一用例用宿主 C 编译器运行对局规则，覆盖路径阻塞、四向交叉消除、补子触发消除和满盘纪录。

`ataka` 从 Arcade 启动游戏并比对原版标题和盾牌像素，测试四方向切换、加血、扣血、暂停继续、重开和失败返回菜单。从 QEMU 录制的 WAV 检查格挡与漏接的音调。

`freecell` 对 QEMU 画面中的牌面点数和花色逐一解码，验证开局 52 张牌各出现一次，再拖牌检查空闲单元与非法落点。宿主规则用例覆盖整叠移动、空位限制、基础牌堆和胜局判定。可集中运行本批游戏及目录用例。

```sh
python3 tests/stage2-desktop/run-app-checks.py --jobs 3 lines ataka freecell games-custom
```

`thashview` 通过 APP+ 和 Files 选择镜像内的 `EXAMPLE.ASM`。宿主用 Python `hashlib` 独立计算 MD5、SHA-1、SHA-256，逐个与来宾窗口中的十六进制摘要比对。随后用实际按钮复制、粘贴并验证摘要相符和一位不同两种结果。

同一用例核对三条纵向排列的通知及原版图标，点击关闭其中一条后继续向校验工具键入字符，再等待超时并核对桌面像素恢复。普通原生 ABI 探针覆盖通知的空输入、超长文本、非法图标、不可读地址和换行符。


Cubeline 和 N-Sider 的应用检查分别覆盖 APP+ 的线框动画和全屏切换，以及 Game Center 的关卡、编辑器、导出和 FAT32 存档。两项可以共用一次构建。

```sh
python3 tests/stage2-desktop/run-app-checks.py --jobs 2 cubeline nsider
```

### APP+ ASCII View

运行 `python3 tests/stage2-desktop/run-app-checks.py asciivju`。用例从桌面进入 APP+ 的 ASCII View，核对 CP866 字形、翻页、方向键回卷、网格空隙、鼠标切换字体及代码读数。


## EXT 数据卷

`python3 tests/stage2-desktop/check-ext.py --bin-dir build/fasm2` 使用独立生成的 MBR EXT2、GPT EXT4 和整盘 EXT4 夹具。通过 Files 验证目录显示和文件读取，通过 Shell 复制到 FAT32 后逐字节比对直接块、间接块、extent 和稀疏区。用例还检查区分大小写、拒绝缺少日志却设置了恢复标志的卷以及原始卷字节保持一致。

链接用例覆盖相对和绝对目标、需要从数据块读取的长链接、链接后继续查找子路径、失效链接和自循环。递归复制逐字节核对嵌套目录和链接内容，并检查目录回环失败后 FAT32 上没有残留目录。

校验夹具覆盖旧式 CRC16 和两种 CRC32C 种子，以及 HTree 根、内部节点和叶块。单独破坏超级块、块组描述符、inode、extent、目录叶块和 HTree 节点的校验数据，确认卷无法挂载或相应文件无法读取，同时同一卷上的正常文件仍可复制。

原生探针验证链接读取的短缓冲区截断、NUL 终止、零容量和无效地址，以及普通文件的错误返回。用例还通过 Shell 读取失效链接，通过 Files 核对 EXT2 的闰日修改时间和访问日期，并验证 EXT4 的 2100 年时间与创建时间小数。

写入用例跨块覆盖 EXT2 和 EXT4 文件，再通过来宾重新读取，核对文件内容和 inode 校验值。它还确认文件尾、空洞、未初始化 extent 和带日志的卷会拒绝写入，最后通过 Hex editor 保存一个字节并比对磁盘变化范围。

扩容探针验证 EXT2 间接块范围的稀疏读零、EXT4 超过 4 GiB 的长度与定位、已打开句柄在扩容和缩短后的 EOF，以及跨原文件尾写入时的零填充。预分配夹具在原文件尾以外放入已初始化的数据块，验证扩容前会清零该块，并拒绝需要释放该块的缩短请求。

块分配用例从空文件开始跨块写入，核对未覆盖字节清零、inode 块数、磁盘位图、两级空闲块计数及校验值。它还验证相邻 EXT4 块合并进同一个 extent，以及用完 EXT2 卷的最后两个空闲块后继续写入会报告空间耗尽。

回收用例先填满 EXT2 的最后两个可用数据块，再将文件缩短至零并重用这些块。EXT4 用例缩短已经合并的内联 extent 后再次分配，同时验证原文件尾以外的初始化块和未写入预分配块都已归还位图。宿主核对最终磁盘内容、块数、空闲计数和校验值。

目录创建用例通过 Shell 在 EXT2 上创建空文件，在 EXT4 上创建带空格的文件名并追加数据。宿主检查 inode 位图、两级空闲 inode 计数和被修改的目录块，并核对现有目录项和文件数据。

重命名和删除用例覆盖原地改名、较长名称迁入同目录空位、失效链接删除、硬链接计数、打开描述符对删除的阻止，以及普通文件删除后的 inode 和数据块重用。宿主检查目录内容和位图校验。

跨目录移动用例依次移动普通文件、绝对符号链接和包含这些条目的目录，检查移动后的文件内容。目录内的相对链接通过更新后的 `..` 重新解析。用例同时验证拒绝把目录移入自身子树，并逐项核对父目录链接计数和三个目录块的校验值。

新建及删除目录用例在 EXT2 和 EXT4 上从新目录通过 `..` 访问父目录文件。EXT4 用例验证 `rmdir` 拒绝非空目录，移除其中的文件后可删除目录。宿主核对目录块校验、两级空闲计数、块组目录计数、父目录链接数和数据块回收。

目录扩容用例填满两个 EXT4 线性目录。Shell 在直接块目录内新建子目录，在内联 extent 目录内迁入符号链接，再读取迁入后的内容。宿主验证新目录块的校验尾、原目录映射、追加映射、目录长度和空闲块计数。

一级间接块探针在 EXT2 稀疏文件中写入第 14 个逻辑块，检查写入字节和前方零填充，再截断并重用回收的数据块和间接表。只剩一个空闲块时，探针检查需要同时分配表和数据的写入会返回空间不足，并通过后续分配确认空闲块仍可用。

多级间接块探针在 EXT4 的传统映射文件中写入超过 4 GiB 处的两个三级间接块，截断后读取保留的数据块，再清空文件并通过二级间接块重新分配。EXT2 的空间不足用例确认缺少四个可用块时拒绝创建三级分支。宿主核对最终的空闲块计数、位图、inode 校验值和各级指针。

递归删除用例用 Shell 删除包含子目录、符号链接和外部硬链接的 EXT4 树。宿主核对释放的 inode、块位图和目录校验值，并确认树外的硬链接目标仍可读取。原生探针检查有打开描述符的子文件会阻止整棵树的删除，关闭描述符后可重试。另用链接计数异常的目录检查预检失败后，目录和文件仍保留。

链接创建用例通过 Shell 在 EXT2 创建相对短链接、指向同一符号链接 inode 的硬链接和普通文件硬链接。用例确认同名链接不会覆盖原目标，目录硬链接及跨卷硬链接会被拒绝。EXT4 用例创建、读取并删除块存储的长链接。宿主核对内联目标字节、共享 inode、链接计数、分配位图及回收后的空闲计数。

外部 extent 写入用例通过 Shell 向深度为二的 EXT4 extent 树追加数据，并从来宾重新读取。宿主核对新增 extent、叶节点校验、长度、inode 块数和两级空闲块计数，同时确认内层索引、相邻叶和原数据保持一致。原生探针检查需要修改首个索引键的位置仍会拒绝分配。

未写入 extent 用例先覆盖内联映射。外部叶用例从三块预分配区间中间开始部分写入，验证两侧仍读零，再连续写入并检查合并。宿主核对原物理块、未覆盖字节清零、叶节点校验，以及 inode 块数和两级空闲块计数。

外部树回收用例先截断深度为二的 EXT4 文件，再读取保留的左侧映射。Shell 删除截断后的文件，宿主核对空根、释放的数据块与三个树节点、更新后的校验和空闲计数。原生探针验证右端叶校验损坏时拒绝截断。

extent 增长专项在独立 EXT4 夹具上填满一个包含 340 项的外部索引及其最右叶。一次写入令索引和叶依次分裂，另一文件的稀疏写入触发内联根提升。宿主核对新旧节点的记录、校验值、分配位图和计数。常规 EXT 用例另外验证在旧首键之前写入后，通过两级索引能读回新块。

HTree 写入专项在两层 Half-MD4 索引中创建和删除文件，用含非 ASCII 字节的名称验证跨范围改名，并往返移动整个索引目录。另一卷覆盖无符号 TEA 和 Legacy 路径。宿主验证条目落在相应叶块，并核对 inode 计数、叶校验值和未改动的索引。

满 HTree 用例分别填满根索引和内部索引，并使目标叶没有足够空间。创建和同目录改名分别触发根提升及内部索引分裂。宿主核对叶分界、新旧条目、索引校验、位图与空闲空间，确认改名的旧记录已删除。

目录自动转换用例在支持 DIR_INDEX 的卷上写满单块线性目录，再创建名称触发 HTree 转换。LARGEDIR 用例填满两级索引，验证根提升后分裂下层节点和叶块。宿主核对目录 inode、原条目、迁移后的哈希分布、索引校验和空闲块计数。

## EXT4 内部日志恢复

`python3 tests/stage2-desktop/check-ext-journal.py --bin-dir build/fasm2` 并行运行传统和现代 VirtIO PCI 以及 USB BOT 块设备夹具。核对 CRC32 v1、CRC32C v2 和 v3、无校验日志、环形回绕、事务编号回绕、撤销、转义、未提交尾部和空日志。通过来宾复制恢复后的文件，关机后逐字节核对卷内容，包括两个超级块的持久化状态。损坏提交、损坏数据、指向日志自身的记录和只读介质夹具的字节保持一致。

异步日志夹具覆盖数据未完整落盘、尾部提交校验错误、损坏事务后仍存在有效提交、无校验的异步日志，以及提交块完整头部之后保留旧字节。恢复成功时核对已提交事务的持久化内容，拒绝挂载时比对整盘原始字节。

## exFAT

`python3 tests/stage2-desktop/check-exfat.py --bin-dir build/fasm2` 在 QEMU 挂载 MBR 类型 07 的 exFAT 夹具。用例通过备份引导区恢复发现，按卷内的大小写表查找 UTF-8 名称，核对跨簇目录项、连续文件、碎片文件、未初始化尾部和递归复制。原生探针验证目录枚举、文件统计、定位和读取。另有两个引导区均无效的卷，并逐字节检查源盘未被修改。

同一脚本并行验证可写卷上的属性及时间戳更新、目录项校验值重算、跨簇文件删除、连续和碎片化分配回收以及空目录删除。用例覆盖打开描述符、只读属性、非空目录和错误分配位图对删除的阻止。宿主逐字节比较预期盘面，也核对备份引导挂载的卷保持原样。

## NTFS

`python3 tests/stage2-desktop/check-ntfs.py --bin-dir build/fasm2` 启动包含 NTFS 数据盘的 QEMU。用例覆盖 MFT 镜像回退、分段 MFT、驻留和非驻留数据、负向簇差值、稀疏区域和未初始化尾部。目录夹具包含驻留索引、分配索引、未使用索引块、Unicode 名称及 DOS 别名；过期文件引用和损坏的索引更新序列必须被拒绝。原生探针验证目录枚举、文件统计、定位和跨稀疏区读取。测试结束后逐字节比较源盘。

写入用例验证驻留属性跨更新序列位置的覆写、跨物理簇游程的覆写，以及在稀疏文件的已分配区内写入。脏日志、休眠卷、卷元数据和只读文件必须拒绝写入。失败请求不得留下部分修改。测试逐字节比较源盘，并核对从 NTFS 导出的文件。加 `--write-only` 可只运行写入用例。

同一夹具还覆盖数据位于扩展记录内的驻留文件、跨记录的数据区、驻留和非驻留属性列表，由扩展记录提供索引根、位图和部分索引块的目录，以及跨记录的 `$UpCase` 表。过期的扩展记录引用会令复制失败，来宾不会创建目标文件。

MFT 引导夹具覆盖单个属性和多个扩展记录两种布局。多段布局包含两个按顺序加载的扩展记录和超过一页的映射数据。来宾读取第二页映射范围内的文件记录，宿主同时检查基记录镜像回退及不可达引导引用的拒绝。

容量用例核对分布在多个 MFT 记录的 `$Bitmap`、分批扫描和尾位屏蔽，并检查短位图及稀疏位图返回错误。写入用例另外核对清空日志时的覆写，以及首个页头擦除而第二个重启页仍显示脏状态时的保护。

写入用例也验证了推进已初始化长度、对跨越稀疏洞的间隙补零，以及主 `$Volume` 与镜像的标记一致性。QEMU 的 `blkdebug` 在补零阶段注入块写错误，宿主逐字节检查两份待修复标记均保留。去掉注入并重新挂载后，来宾验证仍可读出旧数据、未提交数据不可见，且卷拒绝新写入。[QEMU 块错误注入](https://www.qemu.org/docs/master/devel/testing/blkdebug.html)

扩容用例覆盖驻留数据增长、分散空闲簇、数据属性后面的命名流、容量统计刷新及空间不足时的盘面一致性。另一场景在分配位图刷盘后对文件记录注入 I/O 错误，核对重新挂载后的旧文件尺寸、新簇保留状态，以及主卷和镜像的待修复标记。

截短用例覆盖切分游程、负向簇差值、截到零长度、重新增长时的零数据、释放簇的再分配及容量统计。另验证已空闲的待释放簇和重叠游程会使操作失败，源盘保持不变。位图释放的 I/O 故障用例重新挂载卷，核对较短文件、未释放的簇和两份待修复标记。

驻留转换用例覆盖跨扇区的原始驻留值、分散空闲簇、空文件、同一记录内的命名流，以及转换后的跨簇写入。另一场景在复制第二个扇区时注入 I/O 错误。重挂载后核对原驻留值保持完整，新簇仍被保留，卷保持只读。

越过文件尾的写入用例通过原生调用直接扩展驻留文件、空文件和非驻留文件，核对补零间隙、目录长度、保留预分配簇和空间不足时不改盘。故障用例在原文件尾之前写入 5 字节，再向新簇写入时注入 I/O 错误。重挂载后核对返回的 5 字节已生效、文件长度仍为原值、新簇保持占用，卷拒绝继续写入。

目录索引写入用例覆盖基记录和扩展记录中的驻留索引根，以及由两个不同 I30 属性游程组成的 `INDX` 块。用例核对扩容、截短、越过文件尾的写入及目录长度，并检查未分配的索引块保持原样。在写第二段索引块时注入 I/O 错误后，宿主核对已提交的文件记录和两份待修复标记，重新挂载的来宾拒绝读取混合序列号的索引块。

多文件名用例通过 DOS 短文件名写入，再通过跨目录硬链接扩容。从四个名字导出文件，逐字节核对内容并比较各自的目录键。两个 4 KiB 外部索引块及一个驻留索引根参与更新，其中两个名字共用同一索引块。宿主检查每次操作只推进该块一次更新序列。过期硬链接引用和修复数组与目录键重叠的索引块均须在写盘前被拒绝。

新建用例通过 Shell 在驻留目录索引中新建目录和文件，然后重新打开并复制新文件。宿主读取 MFT 和目录，核对有序插入、大小写重名、已用记录复用和位图写回。夹具分别使用驻留和非驻留的 `$MFT::$BITMAP`。父目录写入故障用例要求原目录索引保持原样、分配位仍被占用、两份卷标记均保持待修复。

覆盖保存用例检查同长度覆盖、非驻留数据替换、切换为驻留数据及清空文件。宿主核对四个名称读取同一份新数据、命名流仍存在及旧簇回收。空间不足时逐字节比较原卷。第二个新数据簇的写入故障须保留原内容、MFT 记录、目录索引和两份待修复标记。

`--delete-only` 运行 NTFS 删除回归，GitHub Actions 的 QEMU 作业也使用这一入口。用例检查目录记录复用、非空目录拒绝删除、长名和 DOS 短名共同摘除、其他硬链接保留及最后一个链接的簇回收。外部叶节点写入失败时，文件记录和簇仍保留，卷保持待修复状态。

空目录删除用例覆盖多层外部索引、驻留和非驻留索引位图，以及根节点已收回但仍保留分配空间的情况。带重解析键的目录、未分配的子块、游离索引块及重叠映射必须在写盘前拒绝。卷分配位图写入故障时，宿主核对目录键已摘除、簇和记录槽仍保留，且主卷和镜像保持待修复标记。

数据流回收用例覆盖逻辑尺寸大于卷的稀疏文件、带实际分配的普通及稀疏命名流、全空洞文件和负向簇差值。宿主核对恰好释放夹具记录的物理簇。跨流重叠、物理簇数不符、未声明的空洞和簇位图缺位必须拒绝，测试逐字节比对失败后的源盘。

元数据用例通过 DOS 短名修改属性及时间，再通过其他硬链接读取。宿主核对 MFT、两个外部索引块和驻留索引根中的时间与属性。用例还覆盖世纪闰年、创建时间的小数部分、只读属性清除、指定时间的新建和零字节写入。

索引插入用例沿多层目录树写入三个叶节点，并在新增目录中继续写入文件。宿主核对键顺序、文件引用和分隔键，另测 MFT 扩展记录中的驻留索引、已满叶节点、未分配子块和跨游程写入中断。

索引扩容用例将几乎填满 MFT 的驻留索引迁到分布在四个物理游程中的外部块，并在扩容后再创建目录。空间不足时原卷应逐字节保持一致。写入第三个游程失败时，原索引根保持驻留，重启后仍可读取旧文件。

叶节点分裂用例检查两边的键、提升到根的分隔键、子块 VCN 和旧槽位图位。写入第二个新叶时注入故障，确认父记录和原叶逐字节保持一致，并在重新启动后读取原文件。

空槽复用用例分别提供一个和两个可复用的槽位，中间放置一个仍被引用的兄弟叶节点。宿主检查子块引用、新写入的位置、卷分配位图和故障后的旧目录。两个槽位均可复用的夹具没有空闲簇。空槽与有效叶节点共用物理簇的损坏夹具必须被拒绝，磁盘内容保持原样。

索引根增高用例覆盖分隔键放不下，以及分隔键能插入但索引分配属性增长后超出基记录容量两种情况。用例验证新根指向外部分支、原兄弟叶节点保持原样并能跨两层继续新建。若新分支写入失败，父记录和原目录保持原样，重启后仍可读取原文件。

多层分裂用例在两个外部祖先之下分裂满叶，逐个核对两个新叶和两个新分支的引用，并比较原路径和旁支。注入最后一个祖先节点写入故障，确认驻留根和旧索引不变，重启后仍能打开原文件。

向上分裂用例从满叶和两个满外部分支开始，核对七个新块发布后的完整键顺序、树深和旧槽释放。另测空间不足时原盘保持原样，以及最后一个新分支写入失败后重启读取旧目录。
