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

分支推送、Pull Request 和手动触发都会执行构建及回归。Ubuntu runner 使用固定版本的 `myzhan/fasm2`，检查宿主契约、UEFI 镜像、QEMU 桌面交互、温度传感器、磁盘、网络和诊断启动。成功后可从 Actions 工件下载 `KolibriOS64.img` 及 SHA-256。推送 `v*` 版本标签时，回归通过后会将这两个文件上传到同标签的 GitHub Release。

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

原生探针检查空邮箱和空管道超时、短接收缓冲保留邮箱事件、管道读事件、写端退出后的 EOF，以及子进程退出事件与退出码回收。AC97snd 用例另检查停止状态下选择文件、取消和重新打开文件选择器。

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

用同一构建运行 `python3 tests/stage2-desktop/check-serial.py --bin-dir build/fasm2 --terminal`。用例验证桌面 Terminal 的无效波特率提示、CP866 字形和 ANSI 颜色、方向键及 Ctrl 组合键的逐字节发送、本地回显、串口重开和返回 Shell。GitHub Actions 的 QEMU 套件运行这两项串口测试。

## DHCP 自动配置

运行 `python3 tests/stage2-desktop/check-network.py /tmp/k64-dhcp --bin-dir build/fasm2 --dhcp`。用例通过 Network devices 发起 DHCP 请求，检查二层和 IPv4 广播、校验和、请求选项、异常或过期回复、NAK、有限重试，以及 ACK 后界面显示的 IPv4 地址、子网掩码、网关和 DNS。

运行 `python3 tests/stage2-desktop/check-dhcp-boot.py --bin-dir build/fasm2` 验证保存和冷启动。用例通过桌面切换 DHCP、静态、禁用和 Auto 模式，每次使用同一份可写 FAT32 磁盘冷启动，核对 DHCP 自动发包、静态 DNS 覆盖、手动恢复和 INI 注释保留。Auto 用例分别提供和省略 DHCP 回复，检查选择顺序、ARP 探测与通告、两种地址冲突、本链路 ICMP 和手动配置接管。

运行 `python3 tests/stage2-desktop/check-dhcp-renew.py --bin-dir build/fasm2` 验证有限租约。隔离 Ethernet 对端使用短租约检查 T1 单播、T2 广播、不同服务器的重绑定回复、续租校验和、重新获取租约，以及旧地址撤销后的 ARP 行为。

## SNTP 与 RTC 校时

运行 `python3 tests/stage2-desktop/check-network.py /tmp/k64-sntp --bin-dir build/fasm2 --sntp`。独立的 QEMU 网络对端提供 DNS 和 SNTP 响应，覆盖错误时间戳、错误端口、2036 年回卷、时区跨日以及真实 RTC 的日期和时分秒校时模式。

## TCP 服务端

先用 `K64_NATIVE_TEST=1 ./build_fasm2.sh` 编译原生测试探针，再运行 `python3 tests/stage2-desktop/check-network.py /tmp/k64-tcp-listen --bin-dir build/fasm2 --listen`。探针仅加入该用例的测试磁盘。

## QEMU 现代 VirtIO 网卡

`check-network.py` 默认添加传统 VirtIO 网卡。添加 `--nic virtio-net-pci-non-transitional` 可测试现代 PCI MMIO 接口。CI 在现代设备上运行 `--config` 和 `--dhcp`，检查 ARP、IPv4 校验和、近 MTU 双向帧、DNS、TFTP、静态网关和 DHCP。手动启动桌面时，`tools/run-qemu-debug.py --desktop --network` 使用现代设备。

## PCI 网卡和 ATA 磁盘

使用 `python3 tests/stage2-cpu/check-thermal.py` 可在 QEMU UEFI 中检查 AMD 温度传感器的 PCI 访问及 Intel DTS 读数。测试向原生驱动提供固定寄存器值，包括未识别设备、无效读数、SMN 索引、负温度钳制、Intel TjMax 与 MSR 不可用。物理温度读数需要真机确认。

网络测试的 `--nic` 参数可以选择 `virtio-net-pci`、`tulip`、`rtl8139`、`ne2k_pci`、`pcnet`、`e1000`、`e1000-82544gc`、`e1000-82545em`、`e1000e`、`igb` 以及 Intel PRO/100 系列（如 `i82557b`、`i82550`、`i82559er`）。完整型号可用 `check-network.py --help` 查看。`e1000e` 对应 82574L，`igb` 对应 82576。两条 CI 用例检查近 MTU 帧回卷、桌面 Ping 和网卡名称，并通过 `--config` 检查 DNS、TFTP 与网络设置。磁盘测试使用临时稀疏镜像和两次冷启动，退出时清理。宿主文件系统需要支持稀疏文件。

```sh
./build_fasm2.sh
python3 tests/stage2-desktop/check-network.py /tmp/k64-rtl8139 --bin-dir build/fasm2 --nic rtl8139 --config
python3 tests/stage2-desktop/check-ata.py
python3 tests/stage2-desktop/check-ata.py --ahci
python3 tests/stage2-desktop/check-ata.py --ahci --external
python3 tests/stage2-desktop/check-ata.py --ahci --external --gpt
python3 tests/stage2-desktop/check-ata.py --multiple
python3 tests/stage2-desktop/check-ata.py --multiple --ahci
python3 tests/stage2-desktop/check-ata.py --ebr
python3 tests/stage2-desktop/check-ata.py --ebr --ahci
```

多盘用例从固件 RAM 盘启动，同时挂载一个 AHCI 盘和两个 PCI IDE 盘。它分别写入三个卷，从客户机和宿主回读，并用 HDD Info 核对各盘的序列号和循环切换。添加 `--ahci` 可改为验证两个 AHCI 控制器上的三块 SATA 盘。

EBR 用例从只有逻辑 FAT32 卷的数据盘启动，核对两卷独立写入。夹具带有覆盖后续 EBR 的分区记录和指向前一个 EBR 的链接。

GPT 用例在超过 2 TiB 偏移处放置 FAT32 数据分区。首次启动写盘，随后用测试内核在读取主表后注入 CRC 错误，验证冷启动从备份表发现数据卷。主备分区表皆损坏时，内核拒绝使用混合 MBR 中指向 EFI 分区的条目。

## 真机反馈

普通构建可从 UEFI 预载的 RAM 磁盘启动。支持的 GOP 帧缓冲会在 VMM 可用后显示启动错误。串口可选，诊断构建仍使用串口和宿主注入事件。普通内核会分别探测 8042 键盘和鼠标。两者都缺失时仍可进入桌面查看提示。只有 PS/2 键盘可用时，按住左 Alt 再按方向键移动指针，按左 Alt+Enter 左击。普通内核探测 xHCI 根端口；已有 PS/2 输入按类型优先使用，缺失的键鼠可由 USB Boot HID 补充。存储已接入 PCI IDE 和 SATA AHCI；NVMe、USB Hub 子设备和热插入仍待支持。

**统一桌面镜像**。QEMU 的 `--desktop` 默认直接启动 `build/fasm2/KolibriOS64.img`，分配 256 MiB 客户机内存以容纳高分辨率输出。需要验证磁盘写入和重启持久化时，使用 `--desktop --disk <测试盘>`。

**Ventoy 启动**。运行 `./build_fasm2.sh`，将 `build/fasm2/KolibriOS64.img` 作为单个文件复制到 Ventoy U 盘的大数据分区。固件选择 U 盘的 x86-64 UEFI 启动项，关闭 Secure Boot，然后在 Ventoy 菜单选中镜像，按 Enter。默认模式即可。镜像内含 EFI 引导器、内核和桌面 FAT32 内存盘。系统卷上的改动仅在本次启动有效。

可用 `python3 tests/stage2-desktop/check-ventoy-image.py` 检查最终镜像的分区边界及内嵌文件是否与本次构建一致。已在 QEMU 的 Q35、xHCI USB 存储和 OVMF 环境，从 Ventoy 1.1.18 菜单启动到桌面。真机反馈请附上 Ventoy 版本以及菜单左下角显示的固件模式。

普通引导器按显示器的 EDID 在固件提供的 RGBX 或 BGRX GOP 模式中选择输出。可用分辨率取决于固件提供的模式和 64 MiB 帧缓冲映射预算。没有有效 EDID 时会参考固件当前模式及可用的整数缩放模式。桌面以 4:3 等比显示。黑屏反馈请注明使用的主机输出接口和转接器，以及画面是否在选择镜像后消失。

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


无 COM1 和 VirtIO 的回归用例使用 QEMU 的标准 VGA 和固件 GOP。它验证桌面启动、RAM 磁盘内文件读写、原镜像字节未改动，以及缺少启动盘时的屏幕错误消息。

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

QEMU 将 USB 键盘、鼠标、平板和 UAS 控制器直接接到 xHCI 根端口。关闭 8042 时，普通构建应完成命令往返，读取设备和配置描述符，并在串口逐条报告端口、VID、PID 和接口类型。用例核对 USB 3 根端口上的 UAS、USB 2 根端口上的键鼠，以及平板的普通 HID 接口。纯 USB 场景用鼠标双击打开 Tinypad，经键盘输入带 Shift 和方向键的文本。输入跨过传输环与事件环边界。移除鼠标后检查提示，并用左 Alt 和方向键移动指针、左 Alt+Enter 打开开始菜单。启用且检测到 PS/2 输入时，应继续使用该路径。另一场景会把测得的 LAPIC 频率减半，并发送无效的 Disable Slot 命令，检查失败提示和桌面启动。

```sh
python3 tests/stage2-desktop/check-xhci.py build/test-xhci/session \
    --bin-dir build/fasm2
```


### USB BOT 磁盘

用例从独立 EFI 介质启动，关闭 8042，省去固件 RAM 磁盘和 VirtIO 磁盘，然后挂接 USB 键盘、鼠标和 USB BOT 磁盘。只读场景验证应用装载、文件读取、拒绝保存及介质拔出，并逐字节核对镜像。可写场景覆盖原文件和另存新文件，核对主副 FSInfo 的分配提示均已清除，再从相同磁盘冷启动并重读两份内容。

```sh
./build_fasm2.sh
python3 tests/stage2-desktop/check-usb-storage.py build/test-usb/session \
    --bin-dir build/fasm2
python3 tests/stage2-desktop/check-usb-storage.py build/test-usb/reset \
    --bin-dir build/fasm2 --fault-recovery
```

故障夹具在隔离构建中改写一次读取的 BOT 状态包签名，检查本次打开失败、再次打开成功。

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

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 1 ircc` 从原版网络菜单启动客户端，通过宿主的临时本机监听核对注册、分段 PING/PONG、加入频道、成员及主题显示、发言、动作、私聊、改名和断开连接。

## MidAMP

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 1 midamp` 从 Multimedia 菜单启动播放器，读取含有独立速度轨和运行状态的 MIDI，验证播放、暂停、移调、损坏文件拒绝和播放列表保存。QEMU 扬声器录音由宿主独立测量音高。

## C-Media CMI8x38

`python3 tests/stage2-desktop/check-cmi8x38.py --bin-dir build/fasm2` 在隔离内核中用 QEMU PCI 测试设备提供配置空间，并用寄存器夹具模拟 CMI 原生 DMA 游标。用户态探针通过实际 PCM 系统调用提交音频。夹具检查 48 kHz 和模拟混音器编程、单声道展开、DMA 环回卷、无效游标后的停机与下一次立体声播放。

## GOP 宽屏与像素格式

用例在 QEMU 标准 VGA 上逐像素核对 800×600、1920×1080、2560×1440、3840×2160 和 3200×2400 下的桌面与留边。允许 4K 输出的环境分别注入 1080p 首选模式和仅由探测协议提供的 1080p EDID，确认两条路径都能选中 1080p。其他用例验证缺失或无效 EDID 的回退、模式切换失败时尝试其他模式，以及 RGBX 物理红蓝通道顺序。

另用 `check-packaged-desktop.py --resize` 启动发布镜像，通过 RFB 调整 VirtIO GPU 的扫描输出，覆盖长宽比变化、901×677 的奇数尺寸、4096×3072 大尺寸和恢复原尺寸。每次调整后逐像素比较画面。

```sh
./build_fasm2.sh
python3 tests/stage2-desktop/check-gop-scanout.py build/test-gop-wide/session \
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

## QEMU MyKey 全局快捷键

普通构建后复制 `build/fs-v1/disk-desktop.img`，以该副本启动桌面。运行 `python3 tests/stage2-desktop/check-mykey.py <工件目录> <磁盘副本>`，验证键名、自定义名称、左右精确捕获、任一侧回退、参数、磁盘配置、拒绝重复组合、第 15 条的编辑及前台按键隔离。关闭 QEMU 后用同一磁盘冷启动，在新工件目录运行同一命令并追加 `--restored`，验证恢复和删除。冷启动场景也可通过关闭 8042 并直接连接 xHCI Boot 键鼠运行。

运行 `python3 tests/stage2-desktop/check-mykey.py --make-import-disk <导入测试盘>` 生成带 `/MYKEY.INI` 的磁盘。用该磁盘启动桌面，再运行 `python3 tests/stage2-desktop/check-mykey.py <工件目录> <导入测试盘> --imported`。用例核对旧格式的左右修饰键、原生程序路径映射、参数、重复和无效条目跳过、F4 提交后启动程序，以及零条可用时保留现有配置。`/OEM.INI` 用例核对 CP866 到 UTF-8 的实际落盘内容，并验证第 15 条可见、第 16 条被跳过。旧原生磁盘可以用 `--restored` 复验 `KHK1` 和 `KHK2` 迁移。


## QEMU Debug Board

用 `K64_NATIVE_TEST=1 ./build_fasm2.sh` 构建。运行 `python3 tests/stage2-desktop/check-board.py <测试盘> --prepare` 生成带诊断消息探针的桌面盘。用该盘启动 QEMU，再运行 `python3 tests/stage2-desktop/check-board.py <测试盘> --art-dir <工件目录>`。

用例核对原版菜单及桌面快捷方式、消息切换、纵向窗口、拒绝超容量窗口与无效写入、回绕后的完整落盘顺序、自动保存和 F2 打开 Tinypad。画面检查使用 6×9 原字库逐像素核对西里尔字母、制表线、序号符号和第 80 列，另行检查翻页后的文本、Tinypad 的 8×16 CP866 字形，以及编辑保存后的文件字节。以 `-serial none` 启动时，可为验证命令添加 `--no-serial`，通过桌面画面和内核消息页确认启动日志。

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

`atapi-ide` 和 `atapi-mixed` 把这些数据盘作为 QEMU 光驱介质。用例核对原版风格的设备路径、文件预览和定位读取、复制结果及运行时换盘。原生探针在换盘前打开文件和目录，确认换盘后旧句柄的读、定位和列目录均失败，重新打开能读到新盘内容。混合配置还会在空托盘插盘，通过 Files 的 F6 找到新卷，并用 HDDInfo 核对两类传输方式。运行前用 `K64_NATIVE_TEST=1 ./build_fasm2.sh` 构建测试探针。

`atapi-tray` 启动 CD Tray，用键盘操作 IDE 光驱，再用鼠标操作 AHCI 光驱。QEMU 监视器核对有盘和无盘托盘状态，原生探针检查弹出后旧句柄失效，重新装载同一张盘后再次打开能读到数据。

`notify` 从 Run 执行原版路径 `/sys/@notify` 及短命令，逐像素检查标题、多行正文、进度条、禁止点击关闭、另一进程更新与关闭，以及更高卡片避让现有卡片。用例还检查无效更新不会清除现有通知、普通通知会自动消失，以及 Shell 显示句柄后可据此关闭通知。`thashview` 同时覆盖已有单行通知接口、图标和焦点。

`python3 tests/stage2-desktop/check-optical-sessions.py` 构造有两棵目录树的数据盘。测试内核在实际 ATAPI 命令完成后替换 TOC 回包，验证最后会话的 Joliet 目录能分别读取两个会话的文件、越界会话地址会回退到会话零，以及换入单会话光盘后会重置起始位置。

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
