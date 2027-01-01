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
| QEMU 原生程序和可写 FAT32 | `tests/stage2-desktop/check-native.py` | 从 Files 启动 Ring 3 探针，检查装载错误、子进程快速退出及其状态回收、线程、futex 按入队顺序唤醒（反向槽号）、共享内存、原生库、进程间管道、IPC、FAT32 变更、空间不足回滚和 Files 操作，再用宿主 FAT32 模型检查磁盘。 |

## 准备构建和磁盘夹具

```sh
K64_NATIVE_TEST=1 OUTDIR=build/test-bin ./build_fasm2.sh
```

构建会生成普通内核、FAT32 的 `disk.img`、`disk-big.img`、`disk-app.img`、`disk-desktop.img` 和 `build/native-test/disk.img`。桌面盘从 42 MiB 起按簇占用自动扩容，上限 148 MiB。UEFI 优先申请连续内存。分段加载时，首段为 36 MiB，后续最多七段。总容量不超过 64 MiB 时每段 4 MiB，超过 64 MiB 至 92 MiB 时每段 8 MiB，超过 92 MiB 时每段 16 MiB，末段按实际长度读取。QEMU 常规测试按启动盘字节数分配客机内存。50 MiB 及以下用 128 MiB，超过 50 MiB 至 80 MiB 用 160 MiB，超过 80 MiB 至 100 MiB 用 192 MiB，超过 100 MiB 至 128 MiB 用 224 MiB，更大的盘用 256 MiB。仅有封装镜像时使用 256 MiB。低内存 GOP 回退验证固定用 160 MiB 客机和 80 MiB 开发盘，仅装入启动面板、运行对话框、VMODE、CROPFLAT 和设置，确保 4K 内存申请失败后还能切至 1080p。缩放和编译模块测试使用 256 MiB。`python3 tests/stage2-fs/check-desktop-size.py` 检查默认容量、显式容量、自动扩容和引导上限。自动扩容时保留 6 MiB 加 65 KiB，供两份壁纸和设置写入。打包检查验证至少能容纳两份带头部的壁纸。基础文件系统布局测试仍使用 34 MiB 的固定几何参数。APP 检查生成 QEMU 诊断所用的 CHIP-8 模型证据。各 QEMU 用例都应从生成的镜像复制一份独立磁盘，复验写入用例时需要重新复制。

## GitHub Actions

分支推送、Pull Request 和手动触发都会执行构建及回归。Ubuntu runner 使用固定版本的 `myzhan/fasm2`，宿主、桌面、存储、平台和网络五组分别拆为 3、6、2、1、3 个并行作业。按各组的用例顺序轮流分配，每项只执行一次。例如 `K64_CI_PART=2 K64_CI_TOTAL=3 bash tools/check-ci.sh qemu-network` 单独运行网络组第二份。本地运行 `bash tools/check-ci.sh qemu` 仍会执行全部四组 QEMU 用例。全部回归通过后，推送 `v*` 标签会把桌面作业校验的 `KolibriOS64.img` 和 SHA-256 上传到同标签的 GitHub Release。

日常分支、Pull Request 和默认的手动运行均使用 `--no-image`。桌面作业把本次生成的加载器、内核和桌面 RAM 盘放进 QEMU 的虚拟 FAT 目录，验证屏幕键盘、动态缩放、Pascal、KTCC、AVRA 和 TLS 示例。宿主检查直接核对 RAM 盘清单与导入表。平台作业从三个文件验证安装、回滚和两个临时 UEFI 布局。即使工作目录里有旧版成品盘，也不会读取它。

仅在手动运行时勾选 `package_image` 或推送 `v*` 发布标签时才打包、核验并上传 Ventoy 镜像。该流程还会检查分区、校验和、从成品盘提取文件、损坏输入和安装器命令行。手动勾选只生成工作流工件，发布标签才创建 GitHub Release。

失败作业会上传 `regression-logs-<作业>-<分片号>`。等待桌面或硬件用例画面超时时，工件会保留最后一帧压缩截图。`run-app-checks.py` 把并行应用的证据分开放在各自的用例名目录下。硬件用例还会保存最近的 QEMU 和串口日志，PCM 波形校验失败会保留 WAV。网卡用例如果在 QEMU 启动前报 `not enough memory to complete the assembly`，失败发生在宿主汇编测试内核的阶段。

Linux 作业先用固定版本的 fasm2 自举汇编器。原宿主在初始 16 MiB 堆用尽后依赖低地址映射，装配较大的内核时可能因地址空间碎片而失败。`tools/ci-fasmg.sh` 仅在临时源码副本中把 ELF BSS 堆扩到 1,792 MiB，物理页按需分配。自举完成后用新宿主再次构建自己，逐字节比较两份可执行文件，再将同一宿主用于后续构建和回归。

桌面作业从 `KolibriOS/kolibrios` 的固定提交 `8d5545ae78b17a01ba5580f8ea35e7a8e899e357` 取出原版 KTCC 测试集、导出定义和文件操作源码，通过 `K64_KTCC_REFERENCE` 指定 `programs/develop/ktcc` 目录。未设置时，本地继续使用 `../kolibrios/programs/develop/ktcc`。

每项功能分别提交，按里程碑合并推送。每次推送后派一个 agent 按完整提交 SHA 跟踪 GitHub Actions，记录运行链接及各组结果。可用 `gh run list --commit "$(git rev-parse HEAD)"` 找到对应运行，再用 `gh run view RUN_ID --log-failed` 检查失败步骤。排队中和执行中的作业仍需跟踪。

在本地复跑日常 CI 时，两个阶段共用开发构建。

```sh
K64_NATIVE_TEST=1 ./build_fasm2.sh --no-image
K64_CI_PACKAGE=0 bash tools/check-ci.sh host
K64_CI_PACKAGE=0 bash tools/check-ci.sh qemu
```

单独运行 `tools/check-ci.sh` 且未指定 `K64_CI_PACKAGE` 时，仍按成品盘进行验证。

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

本地套接字探针覆盖双向独立收发、128 KiB 满缓冲、跨页回卷、端点转交、子进程退出、EOF、断管和失效句柄。应用用例 `info3ds` 和 `info3ds-user` 通过坐标子窗口修改顶点，核对保存后的模型并重新打开。

主探针还检查父进程把管道写端移交给子进程、阻塞收发、缓冲回卷、读完后 EOF、断管和坏地址拒绝。它从测试镜像装载两页的 `K64LIB01` 模块，调用导出函数，验证非法模块及序号拒绝、卸载和过期句柄。

原生库边界用例将零初始化状态放到 64 KiB 映射的最后 8 字节，同时拒绝声明跨度为 64 MiB 加 1 字节的模块。探针保留一份旧版库，再在两个不同槽位分别加载 `/LIB/TINYGL.K64`。两个实例各自初始化 16×16 画布并设置不同清屏颜色。先调用第二份库绘制蓝色并卸载，再调用第一份库绘制红色，逐项检查两块画布。该阶段的失败标记为 `g`。

同一用例装载 `K64LIB02`，验证按名称和序号调用、代码指针与数据指针的重定位、独立实例的数据及零填充页、进程退出释放和地址复用。探针还检查文件读入只能写进数据页，并让子进程尝试执行零填充页，确认内核报告执行权限错误并保留父进程的数据。

`K64LIB03` 用例装载两个分支依赖同一个 `K64LIB02` 底层库的四模块依赖图。通过两次调用的返回值确认分支共用同一份底层状态。再装载四个库占满八个槽位，检查第九次装载返回 ENOMEM。用例还检查循环依赖、缺失导出后的槽位回收，以及关闭后重新打开时状态复位。失败阶段为 `K`。

大模块测试使用 256 MiB 客机，从文件和内存分别装入原始模块以及压缩后小于和大于 64 KiB 的 KPCK 模块。每份模块的文件和解压结果各限 8 MiB，包含零填充区的映射最多 64 MiB。检查八层依赖、私有代码页执行、重定位、末尾写入、内存不足后的页面回收和重新装载。共享缓存只接收前 16 页中满足共享条件的只读代码页。

```sh
python3 -B tests/stage2-desktop/check-library-large.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-library-large.py --bin-dir build/fasm2 --high-memory
python3 -B tests/stage2-desktop/check-library-large.py --bin-dir build/fasm2 --audit-high
python3 -B tests/stage2-desktop/check-ktcc-shared.py --bin-dir build/fasm2
```

加 `--high-memory` 会启动 5,121 MiB 的客机，同时装载八份 64 MiB 模块。每份末页必须从零开始，各自写入不同的 64 位值，逆序释放时核对内容和空闲页总数。`--audit-high` 使用相同场景和隔离内核，在释放装载暂存区时检查每个解除映射的物理页地址。此配置中高端内存充足，若文件输入、内存输入或 KPCK 解压缓冲区占用低端物理页，测试内核就会将装载标为失败。默认 256 MiB 配置仍检查低端回退和内存不足后的回滚。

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

```sh
python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 2 utilities calendar-ru
```

运行器为两个用例分别启动 QEMU，RTC 从 2024 年 2 月 29 日 12:34 开始计时。用例通过任务栏时钟打开日历，注入键鼠事件并检查屏幕像素。写入只影响虚拟机的 RTC。

- `utilities` 检查闰日、翻月翻年、焦点、样式、日期与时间分别写入和取消、越界拒绝，以及进程列表、终止确认、退出清理和自身保护。
- `calendar-ru` 在临时系统配置中选择俄语，检查西里尔字母月份、周一起始的日期布局和快捷键切换月份。

## ImageView 图片查看器

`python3 tests/stage2-desktop/check-imgview.py --bin-dir build/fasm2` 检查 BMP、PCX 和 TGA 的显示像素，验证等比适配、平移、前后翻图、首尾循环、工具栏按钮和打开文件对话框。

## 英俄词典

`python3 tests/stage2-desktop/check-dictionary.py --bin-dir build/fasm2` 用词库原文和 CP866 字形核对精确查询、前缀、翻页、选词、长释义和最后一条词目。无结果时应清除旧内容。

## 用户态保护测试

`python3 tests/stage2-desktop/check-protection.py --bin-dir build/fasm2` 启动四核 QEMU，通过“运行”分别使用 `/sys/test` 和 `test` 打开测试窗口，依次点击七个按钮。每次确认窗口消失并继续启动下一个进程，最后从 BOARD 自动保存的 `/BOARDLOG.TXT` 核对七条记录的操作名、顺序和异常向量。

## Tiny BASIC 文件解释器和原生编译器

`python3 tests/stage2-desktop/check-tinybas.py --bin-dir build/fasm2` 在第一张临时 FAT32 盘上检查解释执行、格式化清单、C 翻译和原生编译。测试用宿主 Clang 编译生成的 C 程序，输入相同数据核对结果。第二张盘只装 Run、Terminal 和十个编译产物，用于检查独立运行、带符号的多变量输入、计算跳转、五类错误的行标签与退出码，以及六个随附示例的首轮交互。

## C-- 源码编译

`python3 -B tests/stage2-desktop/check-cmm-language.py --bin-dir build/fasm2` 编译运行原版 RGB 类，检查成员解析、同名参数、同类方法调用、二进制字面量、隐式返回、未对齐访问和交换操作数的副作用，另验证错误输入保留旧文件。

`python3 -B tests/stage2-desktop/check-cmm-experiments.py --bin-dir build/fasm2` 在临时 FAT32 盘放入输入文件，再从“运行”打开四个程序。检查 ARM 示例的两个寄存器结果、内存分配示例复用四个块、Lisp 的文件及交互求值、异常括号和深度限制。BrainF*ck 用例检查循环跳转、两侧越界、Esc 中止和键盘输入。Shell 还会启动 kernprobe 并检查退出状态，确认未注册的 81 号调用返回 -6。CI 中的任务名为 `cmm-experiments`。

在同一命令末尾加 `--guest` 可验证系统内编译。测试从镜像的 `/KOLIBRIOS/DEVELOP/C--/EXPERIMENTAL` 依次读取这五个程序的源文件，运行系统内的 CMM 编译器并检查退出状态和输出文件头，再对新生成的 `/test.bin` 执行相同检查。CI 任务为 `cmm-experiments-guest`。

`python3 -B tests/stage2-desktop/check-liza.py --bin-dir build/fasm2` 通过 OPEN 关联打开本地 EML，然后在 QEMU 里配置测试账号并收信。宿主机只在回环地址的随机端口启动模拟 POP3 服务，来宾使用 10.0.2.2 连接。用例检查分段响应、点转义、刷新、头部解码、多段正文、分隔条拖动、各窗格独立滚动、翻页和保存后的文件内容，并核对滚动列表期间不会重复下载邮件。无需外部邮箱。CI 任务名为 `liza`。

`python3 -B tests/stage2-desktop/check-cmm-tools.py --bin-dir build/fasm2` 先翻译 ACPI Install 的路由导出函数，检查 PCI 枚举、无路由、异常游标、写失败和 DEVICES.DAT 的记录布局。随后启动两个隔离的 QEMU 实例，依次验证任务栏固定项翻页、F5 重载、点击启动 OSUPDATE、未选择目录时的更新提示、KolibriNext 主题落盘和 OSUPDATE 本地校验。最后一项选择卷根目录，读取临时 EFI 镜像并计算 SHA-256。测试不访问网络，也不修改发布镜像。

`python3 -B tests/stage2-desktop/check-osupdate-local.py` 在宿主机模拟文件系统，用 hashlib 校验更新程序传入的数据块，覆盖短读、损坏的 EFI 分区、校验文件格式和摘要不匹配。

`python3 -B tests/stage2-desktop/check-eolite.py --bin-dir build/fasm2` 在两个目录放置同名文件，检查 Ctrl+F 只返回当前目录树下的结果。还检查另一窗口改名后目录条目总数不变时选中项的位置、F1 属性时间、复制名称和 Ctrl+Enter 打开新窗口。单栏、双栏的快捷键和文件操作还可分别用 `python3 -B user/eolite/check.py` 和 `python3 -B user/kfm2/check.py` 在宿主机检查。

`python3 -B tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 1 the_bus numbers numbers-ru mblocks clicks mine flood` 使用已构建的测试桌面。The Bus 从游戏中心启动，检查菜单首尾循环、暂停、继续及 Esc 返回菜单。FindNumbers 检查英文与俄文标签、完整排列、错误点击、顺序消除和重新开局。

`python3 -B tools/gen-cmm-apps.py --all --assemble` 只验证从 C-- 到各应用实际 fasm2 入口的编译链。运行时回归由桌面用例负责。`check-cmm64.py` 还覆盖原版模板的 Esc 关闭、属性读写、目录树统计及 PIGEX 等待 UNZ 子进程。PIGEX 用例将写标记文件的原生小程序放入 ZIP，在临时系统盘上检查 `/PIGEX.OK`。另由 `check-search.py` 检查含空格的长目录名和文件名，由 `check-tmpdisk.py` 检查命令行创建、拒绝错误删除参数及删除后其他卷保持不变。

`check-cmm64.py` 用同一段文本生成原始文件和 KPCK 文件，检查 Quark 打开两者后的正文位置与主题。`cmm/controls.c` 在客体程序目录创建临时子目录，检查中文长文件名、目录重载失败、偏移读写、空文件、损坏的 KPCK、复制、移动和递归删除。全部成功才绘制蓝色标记，原有 CP866 目录和复选框检查继续执行。

BoxLib 的 `cmm/box-host.c` 覆盖 UTF-8 光标、双格拖选、覆盖、密码遮罩及无效输入和容量不足时的选区保护。`check-cmm64.py` 在客体中先复制 CP866 文本，再启动 `box utf8` 粘贴、剪切并移动“中”，切到德语键盘输入 ö，最后检查 FAT32 上的 `/EDIT.TXT` 是否包含预期的 UTF-8 字节序列 `AZяя中ö`。

PathShow 宿主用例检查恰好填满、窄字段、原地缩写及输出缓冲区边界，宿主还覆盖截断、代理码点和过长编码。客体检查带背景的路径文字，从 CJK16 字库独立计算“中”的 16×16 和 12×9 点阵，核对后续 ASCII 字符位置。Eolite 的 `python3 -B user/eolite/check.py` 另查中文双格字符和西里尔字符的显示宽度。

BoxLib 宿主用例覆盖横纵滚动条的移动范围、两端箭头、抓取偏移、拖出边界、极小尺寸、空内容和 32 位最大行数。Quark 用例在浅色主题下检查滑块两端像素和实际显示的首行，验证抓住滑块下缘不会跳行、拖出轨道可到底、点击空白轨道可回到开头。ImageEditor 打开 800×700 的 PNG，通过画布左上角的定位像素检查横纵箭头各前进一个像素、拖到最右端和最下端。

`check-cmm64.py` 的 `keyboard-host.c` 用模拟队列检查一次读取、CP866 字符、导航键与数字小键盘、松键、左右修饰键、锁定键、屏幕键盘和编辑框打包值。还覆盖扫描码模式下的扩展键、事件掩码和切换模式时丢弃未读尾码。窗口模板按 F2 开启扫描码模式，收到右方向键完整的按下与松开序列后恢复字符模式，按 Esc 退出。Quark 的输入框使用 `edit_box_key_c`，DL 使用 `edit_box_key`。

`python3 -B tests/stage2-desktop/check-cmm64.py --bin-dir build/fasm2` 在宿主机检查语法转换、拒绝不支持的头文件与汇编，并检查菜单定位、滚动、分隔线和容量边界，执行 WebView 颜色、表单关键词和原版快捷方式解析函数的测试。随后用 Clang 和项目 fasm2 从原版 C-- 源码及测试入口构建三十一个程序，在 QEMU 中验证独立控制台的 VGA 配色、数学表达式编辑和除零、列表翻页和菜单选项记忆、父子控制台的 UTF-8 往返及跨 1024 字节队列写入、WebView 标签属性、含等号的链接、引号内的大于号、未闭合输入、嵌套的非对齐地址交换、随机数范围、WebView 地址判断、字符串查找返回值、重叠复制与偏移越界、Quark 调起 Eolite 文件属性和系统打开方式、编码与主题选择、菜单悬停和失焦关闭、在 Quark 右边缘打开菜单并核对窗口外的文字、右键菜单复制后粘贴搜索、按地址栏定位随机摆放的 DL 窗口、DL 进度文字和速度采样、空保存路径拒绝、C-- 双进程 IPC、跨页消息头、队列容量和锁、释放时注销、切回原生线程号格式、窗口模板退出、两种字号、相对目录长文件名、复选框的方框与标签点击、禁用状态、按钮回调、启动 @RESHARE 前后的复选框图像、索引色和真彩色裁剪、共享图标、壁纸分段写入和越界拒绝、RGB 两种渐变及拉伸壁纸、无标题栏信息窗口的签名和版本、两套 PNG 图标的 BGRA 校验和、分段 IDAT、损坏流拒绝、透明混合和 WebView 缩放、Base64 编码、定时器回调及取消、万项数组和字典、RGB 混色与历史记录分支。BoxLib 用例在宿主验证缓冲区边界、数值限制、密码遮罩和进度范围，在 QEMU 用原版 DL 按键处理验证选区替换、鼠标拖选、覆盖、回车、禁用及 Esc，再从磁盘检查编辑结果。剪贴板用例在 DL 编辑框中复制和剪切，另起进程运行原版 WebView 表单粘贴函数，核对槽位删除、非文本过滤、换行和制表符，再比较从 UTF-8 剪贴板和俄文键盘输入同一字符后写入磁盘的 CP866 字节。网络用例在宿主回环地址启动临时服务，QEMU 经用户模式网络访问。验证分块响应、短读、302、404、冲突的长度头、取消后再次发送表单及自定义请求头，并逐字节比对 FAT32 上的响应。C-- 文件选择器用例核对过滤、含空格的文件名、另存为不落盘、目录选择、错误过滤器和短缓冲区保护。Quark 用例检查文件选择和手工路径、取消时保留搜索、UTF-8 BOM、混合换行、双向滚轮、键盘选区、剪贴板查找、前后匹配和主题保存。宿主另对照 Python 编解码器验证六种输入编码及自动识别 UTF-8。C-- 测试盘将 `/PROGRAMS/DL.BIN` 映射到 DLCMM，启动 WebView 接收 ZIP 附件，检查地址栏、单次请求、文件内容和未自动解压。另检查非法管道句柄和传输中重复接手。DLCMM 用例通过命令行和窗口分别下载，核对多次重定向、服务器文件名、重名保存、短读和 404 保留原件，再从剪贴板粘贴地址，接收部分数据后点击取消并检查没有留下目标文件。目录用例由 F3 切换至根目录，再按 F2 指定含空格的文件名。重新打开并取消目录选择后核对原路径，按 N 开始新下载，先接收截断响应，再改地址重试，核对原件、自动命名及请求次数。另用本地 HTTP 服务验证第十次重名保存、带空格的 ZIP 自动解压、图片仅保存模式、桌面通知中的保存路径，以及测速重试两次请求均未写入文件。文件用例直接编译 WebView 缓存索引代码，检查偏移读写、短读、整文件读取、重复 URL 和超大图片淘汰，并从 FAT32 磁盘核对剩余文件和内容。配置用例将原版 WebView 和 DL 设置模块分别编译，动态装载 `/LIB/LIBINI.K64`，跨进程读写 `/SETTINGS/APP.INI`，检查默认值、原有配置节、CRLF 和缓存索引枚举回调。集合用例还会读取 BOARD 保存的日志，逐项核对补零、交换和弹出操作。工具设置见 [CMM64.md](CMM64.md)。

窗口缩放测试在宿主模拟内存块搬迁、扩容失败、拖动目标变化和缩容，核对回退时的尺寸、像素与按钮。QEMU 把 Quark 拉宽到 820×603，检查跨行文本重新排版，再关闭并重新打开验证窗口尺寸和主题。ImageEditor 用例检查最大化后的原始像素、还原、拖至最小尺寸及放大后的右下角手柄位置。

图像解码用例复用 KIV 的独立 PNG 编码器，在宿主逐像素比对 Adam7 七遍扫描结果。来宾检查 16 位透明色低字节、ICO 内嵌交错 PNG、CUR 掩码、索引色 BMP、跨行 TGA 压缩包和多字节宽度的 WBMP。截断扫描数据、缺失掩码或压缩包越界时，检查载入失败并保留原图。

C-- 图像测试还读取 Pillow 生成的 LZW TIFF，检查旋转后的尺寸和透明像素。复用 KIV 的 XCF 样本核对图层、蒙版和透明背景，并检查 X10 XBM 的短整型行填充。Z80 用例分别加载裸屏幕和带 17 字节头的闪烁屏幕，核对交错行、亮色和第二帧前景背景互换。加载损坏的 XCF、TIFF 和 XBM 后，原有第二帧仍应有效。

运行 `python3 tests/stage2-desktop/check-imgedit.py --bin-dir build/fasm2` 检查 ImgEdit 拖选、滚动后调整远角、取消、透明度和 GIF 多帧单像素裁剪。宿主解码导出的 PNG 并逐像素对照原图。

图像保存用例在来宾系统里翻转、旋转并写出 PNG、BMP、PNM，再用宿主 Pillow 独立读取 FAT32 中的文件，核对颜色、行序、透明度和跨 DEFLATE 块的大图。窗口绘制完成后按 S，通过 CopyScreen 截取已知像素并写盘，与桌面取色结果比对。ImageEditor Pro 用例加载 9×2 的 P6，取消打开对话框，检查灰度阈值、非字节对齐的单色图旋转和翻转，等比缩放至 18×4 后用保存对话框导出 PNG，检查磁盘文件尺寸和角点。

图像解码用例复用 zSea 测试素材，逐字节对比基线、渐进、CMYK 和灰度 JPEG 的输出，检查截断文件加载失败后原图是否仍可用。GIF 用例核对局部调色板、透明色、恢复前一状态和清除局部矩形，并从中间帧执行整组转换、缩放、旋转与释放。编辑器用例通过 Page Up、Page Down 和空格验证逐帧查看和播放回绕。

## TextEdit 和开发工具

`python3 -B tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 1 fasm` 在系统内驱动 FASM 源文件、结果和路径编辑框，检查鼠标拖选、插入和覆盖、剪贴板、长路径滚动、子目录输出、DBG、KolDbg 单步和 Tinypad 联动。

下面的脚本各自构造临时 FAT32 盘并启动 QEMU，互相独立。需要已完成的桌面构建。

```sh
python3 -B tests/stage2-desktop/check-t-edit.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-te-syntax.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-kol-f-edit.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-meforth.py --bin-dir build/fasm2
```

- TextEdit 逐像素核对 ASM、HTML、C++、自定义 CFG、压缩常量表和俄文词典。检查 F1 插入、F5 重载、撤销重做、CRLF 保存及共用代码的 CEdit 配色。
- TE_Syntax 先在宿主机把九份 SYN 转成汇编并用 fasm2 还原，逐字节比较。加 `--host-only` 可只运行这部分。虚拟机内测试损坏文件、KPCK 解包、编辑、保存、F9 调用 FASM，以及 F6 写入关联后 TextEdit 的高亮。
- Kol F Edit 验证控件布局与属性、撤销重做、项目往返和损坏文件处理，再由系统内 C-- 编译器编译导出的窗体，启动程序核对标签位置。
- meForth 执行原版启动脚本和局部变量库，检查 64 位运算、递归、循环、嵌套文件和交互错误恢复。编译词测试包含原版 `$"`、`ENDOF`、`ENDCASE`、词典查询、延后编译、执行令牌和字面量复制。图形示例还检查窗口、按键、控制台切换和扬声器录音频率。

## TinyTextEditor

`python3 tests/stage2-desktop/check-tte.py --bin-dir build/fasm2` 在临时可写磁盘上编辑 C 文件，检查高亮、增量搜索、行操作和退出保护，关机后按字节核对 CRLF 和新文件中的制表符。

## WebView 背景图

`python3 tests/stage2-desktop/check-webview-background.py --bin-dir build/fasm2` 在双核 QEMU 验证页面、块和表格单元格的背景像素。用四种颜色构成的 2×2 PNG 检查缩放、负偏移、边框、滚动和平铺。用宿主临时 HTTP 服务重定向样式表，检查相对路径和两个元素共用同一张图片时的实际请求次数。

## 文件管理、剪贴板、开发工具和演示

在仓库根目录执行 `python3 -B tests/stage2-desktop/check-名称.py --bin-dir build/fasm2`，将名称换成下表的脚本名中间部分。各组使用独立临时盘。

| 名称 | 核对内容 |
| --- | --- |
| `bcc-examples` | 窗口标题、空白模板、编辑框、复选框、整张 PNG 的 RGB 摘要、字体风格、TinyGL 旋转和复位 |
| `bcc-dialogs` | 两份原版文本图、TXT 筛选、长文件名、保存路径、文件夹选择、分别修改三个颜色和取消 |
| `bcc-lib` | RTC 的 BCD 位、数字、秒数变化，两个时钟的标题，Enter 退出和终端 hello |
| `testbitmap` | SDK 的 640×480 位图、XBM 位序、重叠复制、局部更新与边缘裁剪 |
| `sdl-audio` | 宿主测试 108 种采样组合、混音、裁剪和透明度。QEMU 录音验证双声道频率、单声道重采样，另查波形、暂停、音量和损坏 WAV |
| `lua` | 运行原版 Lua 脚本、交互控制台和计算器，检查模块、协程、异常、二进制文件读写和 Luac 字节码 |
| `kpm` | 逐项复算默认索引长度与 CRC32，在临时盘改动 TTFVIEW 末字节验证损坏检测，查询自定义 XML，检查筛选、缺失文件、非原生文件、长度和 CRC32 错误、拒绝安装 |
| `minimp3` | 宿主比对两段 MP3 各 64 次跳转与顺序解码的 PCM，QEMU 录音检查左右声道、单声道和定位 |
| `fontslib` | 排除错误文件头和截断 KSF，核对 CP866、编辑框输入及全部 256 个字形的像素 |
| `nnp` | 独立计算 50,000 次更新后的权重、偏置和分类颜色，检查模型保存、重置与重载 |
| `pixlib` | 检查 17 项导出、资源池、重叠复制、极端坐标裁剪、画刷、旋转圆环和独立 DDS 透明色测试图 |
| `truetype` | 通过 Open 启动字体预览，与宿主逐像素核对两种字体和西里尔字母，验证字号、输入与损坏文件恢复 |
| `ufmod` | 宿主检查 XM 接口，QEMU 验证两个示例、预设跳转、暂停、电平、音量与录音 |
| `buf2d` | 检查二维绘图、图像、文本、编辑、抖动滤镜和两页体素示例，核对导出名称及体素图像 |
| `vorbis` | 通过 Open 打开 Ogg，录制并校验 Vorbis 双声道和 Ogg FLAC，检查播放控制、截断文件与不支持的 Opus |
| `udcli` | 检查三种指令宽度、Intel 与 AT&T 格式、十六进制输入、偏移与长度，读取 FAT32 的 disasm.out 核验结果 |
| `flac` | Open 关联、动态库解码、跳转、循环、坏文件，以及立体声、Ogg FLAC 单声道和 5.1 混音录音 |
| `sdkhello` | SDK 的 C 与 C++ 控制台输出、标题切换、按键和 TERM 附着 |
| `sdltest` | 8 位窗口、全部 256 色、键鼠改变调色板、关闭和 32 位全屏动画 |
| `mfar` | 双栏排序、跨列移动、复制、同名冲突、移动、建目录、取消与确认删除、启动 Calc+ |
| `clip` | @CLIP 的 100000 字节分片读写、短缓冲、删除、跨窗口交换、热键粘贴和服务重启 |
| `archer` | ZIP 与 SFX 成员、TAR、GZIP、TGZ、裸流偏移、坏 CRC 保留旧文件及 PNG 像素 |
| `tinypy` | 原版 Clicker 窗口、按钮计数与关闭、解释器、文件、异常、上游数学、随机数和正则测试，另查状态恢复和空匹配 |
| `rb` | 独立启动、桌面右键入口、菜单导航和屏幕边缘定位 |
| `sb` | WAV 文件选择、播放、循环、定位、无效文件和录音采样 |
| `sb-mixer` | 分别追加 `--device sb16`、`--device ac97`、`--device hda` 检查主音量、双声道和 CD 控件可用性 |
| `scc` | 命令行、K&R、失败保留旧产物、图形工作区编译运行原版示例 |
| `format` | 临时卷、裸镜像、MBR、两份 FAT、卷标、写入中取消和空间不足 |
| `3detx60b` | 宿主渲染参考帧和虚拟机画面、移动、纹理及暂停 |
| `free3d` | 原版 0.6 纹理采样和键鼠控制 |
| `keyzxtst` | xHCI 键盘矩阵、多键、共享触点和 Num Lock |

## NetSurf 安装启动器

独立安装器的用例也会检查带空格的包路径、默认下载目录和已有目录保护。测试包中的程序只报告启动参数，浏览器页面渲染不在该组覆盖范围内。

`python3 tests/stage2-desktop/check-netsurf-launcher.py --bin-dir build/fasm2` 从桌面双击图标，验证缺包、拒绝 32 位和损坏的程序、清理临时目录、安装原生包和重启后加载。还会从 WebView 菜单打开当前页面，由包内测试程序在通知中回显收到的地址。此用例不验证浏览器渲染或联网。

## 桌面图标、GIFVIEW 与 JPEGVIEW

以下脚本位于 `tests/stage2-desktop/`，均使用 `python3` 启动并传入 `--bin-dir build/fasm2`。

- `check-icon-settings.py` 用原生探针验证图标配置的缓冲区、路径和位置校验，检查损坏文件回退、重启恢复、重置、KIC2 长参数、KIC1 读取溢出时缓冲区不变以及旧版本写入和重置被拒绝。
- `python3 tests/stage2-desktop/check-icon-ini.py --bin-dir build/fasm2` 用原版布局和额外的非网格快捷方式验证参数、路径映射、负锚点、拖动、重启和整批对齐。另从原版目录导入多段 UTF-8 长路径，等 FAT32 提交完整 KIC2 记录后再重启，双击验证 4095 字节参数并用 `/sys/@icon ini` 临时重载。
- `python3 tests/stage2-desktop/check-icon-popup.py --bin-dir build/fasm2` 连续启动两次，检查 [rbmenu] 的配置顺序、长标题点击、短程序名和绝对路径启动，以及快捷方式打开、属性、添加入口、锁定持久化、取消和确认移除，逐字节核对程序仍在盘上。
- `python3 tests/stage2-desktop/check-scrshoot.py --bin-dir build/fasm2` 通过桌面打开 Screenshooter，验证 BMP 自动保存、长路径模板、重名跳过、停止连拍和序号用尽。另用剪贴板夹具和俄文键盘输入检查中文双宽字形、光标和 FAT32 混合文字文件名。
- `python3 tests/stage2-desktop/check-serial.py --ftdi-fixture` 检查不同芯片的模式限制、控制包以及同步 GPIO 和 MPSSE 的收发。用 `--acm-fixture` 检查共享 USB 串口路径。
- `python3 tests/stage2-desktop/check-network.py /tmp/k64-netstat --bin-dir build/fasm2` 通过菜单打开 Netstat，用 PgUp、PgDn、鼠标和 Tab 检查回环与 VirtIO 的地址、掩码、MTU、IPv4 计数和六页循环。注入双向流量，检查收发速率上升及空闲归零，点击 Configure 打开 NETCFG 并返回。核对 ARP 已解析和等待项、短 TCP 段及错误校验和的丢弃计数。`--config` 还验证等待项到期、有效项保留及 TFTP 复用 Ping 的映射。回环探针另行核对 ICMP、UDP、TCP 与总包数的关系，确认本地访问不触发 ARP。
- `check-udp-queue.py` 检查套接字 TTL 默认值和越界拒绝，抓包核对广播、组播和最大 UDP 数据报的每个分片。`check-network.py --listen` 核对监听端口的 SYN-ACK 和接入后发送的报文均使用指定 TTL。
- `loopback-probe.asm` 在无网卡和等待 DHCP 两种环境下检查 UDP 来源过滤、切换对端时的队列保护、解除关联、过期句柄、TCP 监听与收发事件、EOF。连续查询同一可读事件不得消费数据。
- `python3 tests/stage2-desktop/check-udp-queue.py --bin-dir build/fasm2` 启动四次 QEMU。内核探针用固定样本检查 TCP 平滑往返时间、偏差、退避和零窗口探测上下限，同时核对序号回绕、多段在途、快速恢复和超时后的拥塞窗口。无网卡且禁用外部 IPv4、接入隔离网卡且 DHCP 等待应答时，`loopback-probe.asm` 将接口枚举、包数和字节数、 Ping、跨页 UDP、TCP 握手、双向收发和 EOF 的结果写入 `/LOOP.TXT`。默认使用 VirtIO。可重复指定 `--nic`，只为收发用例增加虚拟机。CI 使用 `--nic virtio-net-pci --nic tulip`，也可选 `e1000`、`e1000e`、`rtl8139`、`ne2k_pci` 或 `pcnet`。探针检查静态 ARP 写入、拒绝把组播 MAC 作为单播邻居、重复删除和主动通告。组播用例核对低 23 位映射、TTL、无 ARP、带选项的回包以及错误的组地址和源地址。宿主核对通告帧并检查本机投递、两类广播、来源过滤、广播后恢复单播、双端点 10 包队列、回绕与溢出。最后倒序发送 65507 字节 UDP 负载，核对 PEEK、短缓冲区重读、超长拒绝、完整回传和分片 ICMP 回显。最后使用私有内核运行 `network-input-model.inc`，检查 50 项 TCP 队列溢出、回绕、跨页数据、释放，以及 ARP 满表替换和过期。
- `python3 tests/stage2-desktop/check-network.py /tmp/k64-tcp --bin-dir build/fasm2 --tcp` 使用 TCP 时间戳核对 SYN、零窗口探测和数据重试间隔。对端发出两次重复 ACK 后改变窗口，再发三次重复 ACK，检查快速重传时机和未确认后缀。将携带 FIN 的 HTTP 响应段拆成多个 IPv4 分片，倒序送达后核对 TCP 确认号及 FAT32 文件内容。
- `python3 tests/stage2-desktop/check-lookup.py --bin-dir build/fasm2` 在私有网络上模拟 DNS 应答，检查 IPv4 简写、端口展开、异步 CNAME 解析、9 个并行查询逆序响应、域名不存在的返回值和交互模式。宿主用例 `network-lib-native` 使用 ASan 和 UBSan 检查取消、超时、分配失败和内存回收。
- `python3 tests/stage2-desktop/check-rawrot.py --bin-dir build/fasm2` 验证左右旋转、水平和垂直翻转、多帧坐标、像素内容及异常输入保护。
- `python3 tests/stage2-desktop/check-jpeg2raw.py --bin-dir build/fasm2` 将基线、渐进、CMYK 和灰度 JPEG 的 RAW 输出与 Pillow 逐字节比对，并检查截断输入。
- `python3 tests/stage2-desktop/check-gif2raw.py --bin-dir build/fasm2` 逐字节比对四组 RAW 输出，覆盖交错扫描、多帧动画和错误输入处理。
- `python3 tests/stage2-desktop/check-bmp2raw.py --bin-dir build/fasm2` 对六组 BMP 逐字节核对 RAW 输出，覆盖位域、RLE 和行序，并检查损坏输入对现有文件的保护。
- `python3 tests/stage2-desktop/check-png2raw.py --bin-dir build/fasm2` 对五组 PNG 逐字节比对 RAW 文件，检查输入非法时保留已有输出。
- `python3 tests/stage2-desktop/check-dllinfo.py --bin-dir build/fasm2` 检查 DLL.K64 的导出查询、多库绑定及初始化或符号查找失败后的回滚。
- `python3 tests/stage2-desktop/check-dialog.py --bin-dir build/fasm2` 用原版 ktcc 示例的 64 位移植检查 PROC_LIB 的文件筛选、另存为、目录选择、颜色返回和取消。
- `python3 tests/stage2-desktop/check-icon-drag.py --bin-dir build/fasm2` 用双核 QEMU 验证预览时磁盘保持不变、占用格拒绝、负锚点重启恢复、管理器自动刷新和未保存编辑保护。
- `check-desktop-icons.py` 在两次启动之间保留同一临时 FAT32 盘。检查右键菜单、方向键循环选择、Enter、Esc、原版快捷方式、图标新增和移动、改名、保存及重启后双击启动，再从屏幕右下角打开管理器删除该项。
- `check-gifview.py` 通过逐帧取样验证动画时间、透明和恢复、交错扫描、平移及损坏文件处理。
- `check-jpegview.py` 覆盖基线与渐进 JPEG、文件选择、幻灯片跳过损坏文件、壁纸拉伸与平铺，以及独立进程的解码请求。

## QEMU 经典桌面、Run 和 Tinypad

`python3 tests/stage2-desktop/run-app-checks.py --jobs 3 classic clipboard tinypad` 集中验证 Tinypad 和 Clipboard Viewer。桌面用例通过键盘及鼠标建立选区，检查查找回绕、替换、剪切粘贴和多页选区恢复，最后从 FAT32 逐字节核对保存结果。

`tinypad` 用例在输入框内移动光标、Shift 扩选、修改另存路径，核对 FAT32 文件和重开后的正文。Ctrl+F 和 Ctrl+H 检查逐标签记忆与预选。Tab 和 Shift+Tab 往返切换替换框，验证连续替换不会重新匹配新内容、空文本删除、鼠标取消及保存字节。Alt+X 检查多标签退出确认，经典桌面用例检查 F3 查找下一项。另查多标签独立编辑、标签容量、打开或保存失败，以及标题栏关闭的保存、丢弃和取消路径。随后用 F6 和鼠标切换选项，检查制表位、缩进、自动补括号、行号与点击位置。保存后读取 `/SETTINGS/TINYPAD.INI` 和 `/OPTS.TXT`，核对引号及注释中的空格，重启编辑器确认设置生效。

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 tinypad fasm` 还覆盖从 Tinypad 交给 FASM 的流程。Shift+F9 用例检查跨标签编译、取消另存、删除前一标签后目标索引变更、清除默认标记和关闭目标后的回退。用例复制原生示例到未命名标签，按 Ctrl+F9 另存并编译，对照宿主生成的程序字节，再按 F9 运行。最后插入错误指令并重编译，检查源码自动保存、诊断窗口、旧输出保持不变且没有重新启动。F10 和 FASM 的 F7 用例还检查 KolDbg 初始暂停、单步和终止，以及含空格的输出路径。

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

## Small C 编译器与工作台

用 `python3 -B user/scc/check.py` 校验源码和已生成的 `core.inc`。安装 LLVM 18 后运行 `python3 -B user/scc/build-native.py --check` 可重新编译并逐字节比较。修改 C 源码后去掉 `--check` 生成新版，再运行 `./build_fasm2.sh`。

`python3 tests/stage2-desktop/check-scc.py --bin-dir build/fasm2` 在客机验证 K&R 函数、指针、宏、参数、错误保护、原版 EXAMPLE.C 和工作台编译运行。SCC 使用 KTCC 生成应用，不接受旧的内联 i386 汇编块。

## QEMU Shell 与 Terminal

修改 Shell 的 C 源码后，用 `python3 -B user/shell/build-native.py` 生成 `native.inc`，再运行 `./build_fasm2.sh`。仓库内生成文件使用 LLVM 18，可用 `--check` 逐字节比较。Shell 和 CMD 共用 C 版路径处理、脚本读取、文件操作和系统命令。Shell 支持 echo 重定向，CMD 保留独立的 echo 语法。

```sh
cc -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/shell-path.c -o build/shell-path
build/shell-path
linker=-Wl,--gc-sections
if [ "$(uname -s)" = Darwin ]; then linker=-Wl,-dead_strip; fi
for name in shell-list shell-files; do
    cc -std=c11 -O2 -Wall -Wextra -Werror -ffunction-sections -fdata-sections "$linker" \
        "tests/stage2-desktop/$name.c" -o "build/$name" && "build/$name"
done
python3 tests/stage2-desktop/check-console.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-console-text.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-stdin.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-run-options.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-verbose.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-terminal-stdin.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-shell-tcc.py --bin-dir build/fasm2
python3 tests/stage2-desktop/check-cmd.py --bin-dir build/fasm2
```

`--bin-dir` 使用独立临时盘自动启动和关闭 QEMU。以下手动流程适合保留现场。

文本输入用例跨多次队列填充传递 12,013 字节。检查无效地址、非阻塞空读、连续 Ctrl+D，以及随后原始字节和按键的顺序。KTCC 用例检查预处理、生成目标文件、带头文件的依赖记录、编译失败保护、24 KiB 注释跨缓冲区、参数文件及 libtcc 重定向。另在 TERM 中输入一段 C 源码并按 Ctrl+D，确认前台程序返回 42 后能继续输入 Shell 命令。

Shell 脚本测试从 `#SHS` 调用随盘 ex1.c、ex4.c 和含空格路径的 C 文件。核对参数、键盘输入、状态码和脚本执行失败后的后续命令。解释器行只接受已识别的 tcc 名字与 `-run`。

用例生成大文本夹具，验证 Shell 的路径、文件操作和退出状态，以及 Terminal 的流式输出、滚动、会话重启和关闭时回收阻塞的 Shell。
宿主用例检查 70,000 个目录项、缓存分配失败后的回退、短读、文件时间和无效路径。客机用例在工作目录和 `/sys` 之间查找相对命令，检查绝对路径查找失败时不会执行同名程序。父 Shell 在脚本中切换目录，子 Shell 用相对路径写入文件，宿主从 FAT32 盘读取文件确认目录继承。
文件维护脚本覆盖递归 `mkdir`、`touch` 创建空文件与原地更新日期、`ren` 长文件名和 `rmdir` 空目录删除。`cp` 和 `mv` 覆盖已有目录及卷根目标、带空格与 UTF-8 的文件名、目录移动和多余参数。宿主读取测试盘核对目录结构、文件内容和 FAT32 日期字段。
覆盖脚本核对 `cp` 和 `mv` 替换 FAT32 同名文件后的内容、移动后源文件消失、自身复制拒绝，以及只读文件和被拒绝的移动源仍保持原样。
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

运行 `python3 -B tests/stage2-desktop/check-shell-editor.py --bin-dir build/fasm2` 检查 Shell 和 CMD 的 C 行编辑代码。宿主覆盖 UTF-8 多字节字符删除、历史重编辑和输入上限。QEMU 用 USB 键盘移动插入点、跨行增删字符、召回命令和清空当前行。Terminal 仅在读取命令时启用编辑键，行内插入点反显。Esc 清空非空行，空行时保留关窗行为。

用 `python3 tests/stage2-desktop/check-console-foreground.py --bin-dir build/fasm2` 在双核 QEMU 验证 `run -c`。Terminal 将方向键转为三个字节，紧接着发送带扫描码的普通键。探针逐个核对方向键的字节值和零扫描码，再通过字节流读取普通键。用例还核对嵌套子进程接收键盘输入、等待期间父进程的输入隔离、返回退出状态、装载失败后恢复 Shell，以及关闭 Terminal 后回收子进程。

### wrap_open 启动包装程序

`python3 tests/stage2-desktop/check-wrap-open.py --bin-dir build/fasm2` 使用普通桌面镜像中的原生包装程序。QEMU 夹具核对启动路径查询的长度、跨页输出、短缓冲区及只读缓冲区，并通过三个同目录目标验证空参数、已有引号和超过 127 字节的文件路径。

同一 Shell 用例检查内置命令清单、按命令查帮助和未知命令提示。彩色夹具让 SGR 转义跨两个数据块，并在向上翻页后逐像素核对亮红字、蓝底、复位及反显。系统摘要用例同时核对标签与字段使用各自的颜色。

```sh
python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 2 shell-poweroff shell-reboot
```

## 路径编码和动态通知

- `python3 tests/stage2-desktop/check-kpck-exec.py --bin-dir build/fasm2` 验证三种 KPCK 方法、挂起恢复、页面调整及损坏程序和非原生镜像拒绝。fasm2 生成独立的 Linux x86-64 静态可执行文件和 AMD64 可重定位文件。内核须拒绝直接启动这两类 ELF、KPCK 压缩的 Linux 程序和原版 MENUET01，随后仍能启动原生程序。另验证压缩库加载压缩依赖、三种路径编码及连续五次失败后的回滚。带编码的程序启动用例检查路径解码、调试挂起和无效指针。
- `python3 tests/stage2-desktop/check-directory-alias.py --bin-dir build/fasm2` 通过 SearchAP 绑定目录，验证完整路径分量匹配、冲突拒绝和 USB 拔出后重新绑定，同时检查设备根枚举、分区访问和拔出后的分页失效。
- `python3 tests/stage2-desktop/check-readlink.py --bin-dir build/fasm2` 在只读 EXT2 和 EXT4 上检查链接原文、长短链接、截断、终止符计数、坏地址和错误返回。
- `python3 tests/stage2-desktop/check-current-dir.py --bin-dir build/fasm2` 验证工作目录继承、线程隔离、相对路径、数字卷、三种编码和短缓冲区。检查子功能 78 的跨页写入、终止符空间不足以及 UTF-8 和 UTF-16LE 截断边界。
- `python3 tests/stage2-desktop/check-path-encoding.py --bin-dir build/fasm2` 覆盖 CP866、UTF-16LE、UTF-8、混合编码重命名、跨页代理对和非法输入。
- `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 notify` 还会启动 TEST_CTRL，检查共享内存控制下的滚动文字、图标、标题、进度和关闭。

## 原生驱动清单

以下脚本都位于 `tests/stage2-desktop/`，运行时传入 `--bin-dir build/fasm2`。

- `check-cd-audio.py` 检查 IDE 和 SATA 光驱、99 轨上限和异常音轨表。`check-cdp.py` 检查播放器界面并捕获实际下发的 MMC 命令。测试设备模拟 CD-DA 响应，不采集音频。
- `check-forward.py` 检查按名称和序号转发、错误回滚、重复装卸及原版两行输出。
- `check-dbgboard.py` 逐行检查 LogGroups 的分组阈值，以及有符号和无符号 64 位整数、十六进制与字符串。
- `check-template.py` 检查英法俄三种标题及关闭按钮。`check-example2.py` 和 `check-example3.py` 检查菜单、弹窗和原版返回码。
- `check-suspended.py` 与 `check-mutex.py` 各用 `--cpus 1` 和 `--cpus 4` 运行，分别覆盖挂起启动、父子控制和互斥锁等待队列隔离。后者还检查 1,024 个对象的容量、跨页复用、撤映射、旧句柄拒绝和物理页回收。
- `check-native.py` 的管道探针同时打开 192 条管道和一对本地套接字，在同一桶中先删除中间节点，逐个核对数据、EOF 与关闭后的句柄。单核和四核还检查等待者被终止后的排队顺序、短写与原子写竞争、满管道可写通知、双向读写事件、等待期间转交端点和带等待者退出。
- `check-mhc.py` 用独立编码器比对 100 万字节输入，核对损坏归档和覆盖确认。
- `check-rtl8139-tx.py`、`check-pcnet.py` 和 `check-intel-rings.py` 检查实际收发、队列回绕和模拟的延迟完成。
- `python3 tests/stage2-desktop/check-editbox.py --bin-dir build/fasm2` 核对四个输入框的焦点、选区、覆写、滚动和数字限制。
- `python3 tests/stage2-desktop/check-i8255x.py --bin-dir build/fasm2` 在 QEMU i82559c 上测试收发，模拟 MDI 断线、恢复和超时。加上 `--nic i82557a` 覆盖另一型号，两者均检查发送环回绕、命令重试和近 MTU 双向收发。
- `python3 tests/stage2-desktop/check-rtl8029.py --bin-dir build/fasm2` 检查 RTL8029 的 16 位通路和模拟 8 位回退，覆盖持续收发及桌面 Ping。
- `python3 tests/stage2-desktop/check-pasta.py --bin-dir build/fasm2` 在本机 HTTP 服务验证文件与剪贴板提交、取消、201 和 Location 检查，确认 307 不会重发内容。
- `python3 tests/stage2-desktop/check-hda-jack.py --bin-dir build/fasm2` 检查 D0 上电等待与超时、外置功放控制位保留、模拟输出选择、耳机切换、双声道硬件静音、增益恢复、命令环异常和单条命令回退。响应环模型还检查异步通知与同步命令交错、标签过滤、环尾回卷、溢出重采及超时重试。
- `python3 tests/stage2-desktop/check-bdfe.py --bin-dir build/fasm2` 检查设备根、分区、子目录导航项和分页计数。用 FAT32 模型逐字节核对目录头、分页、文件名编码、时间戳及越界处理，并在 VirtIO 和 IDE 盘上核对元数据、卷标和容量。
- `python3 tests/stage2-desktop/check-driver-services.py --bin-dir build/fasm2` 在双核 QEMU 检查服务注册、载入、请求、枚举和卸载，包括越界缓冲、长命令行、处理中途退出和失效句柄。
- `python3 tests/stage2-desktop/check-drv-test.py --bin-dir build/fasm2` 通过 CMD 运行原版测试程序，检查无效选项和两种加载方式的实际加法结果。
- `python3 tests/stage2-desktop/check-sis-ac97.py --bin-dir build/fasm2` 同时运行 AC’97 链路和编解码器上电夹具，核对 AD1819A 专用采样率、一般 VRA、固定 48 kHz、超时和回退行为。


`python3 tests/stage2-desktop/check-driver-inventory.py --bin-dir build/fasm2` 在双核 QEMU 中运行 Shell 的 `lsmod`，用 Infinity Mixer 触发声卡初始化，核对 AC97、私有 ACPI EC、两个 ACPI 电池槽、一个交流适配器、图形、网卡、USB、启动 RAM 盘和两块 VirtIO 磁盘。用例通过 QMP 插拔 FT232 串口适配器，并重新读取驱动清单检查增删。

## Fplay 视频播放器

`python3 tests/stage2-desktop/check-fplay.py --bin-dir build/fasm2` 在 QEMU 中检查 Multimedia 菜单、文件选择器、AVI 文件关联、无压缩 RGB 的行方向和填充、MJPEG 解码、暂停、跳转及截断文件报错。测试逐像素核对原版播放图标及全屏宽高比，验证进度条拖出窗口后的边界处理、放手后的暂停状态和停止回卷。测试还录制 QEMU 的 48 kHz 音频输出，检查源自 AVI 的 32 kHz PCM 音调。

格式夹具还覆盖 UYVY 打包色度、NV12 平面色度和省略 DHT 的 MJPEG。MP3 夹具用 97 字节的 AVI 音频数据块拆分 MPEG 音频帧，比较跳转前后录音中的音调。

AVI 的 A-law 和 μ-law 用例检查入队的 PCM 幅值、左右声道音调和跨 RIFF 数据块跳转。

## Fplay QuickTime MOV

`python3 tests/stage2-desktop/check-fplay-mov.py --bin-dir build/fasm2` 检查 Files 的 MOV 关联、扩展长度的 `mdat`、`co64` 及可变帧率定位，并验证样本偏移超出媒体区时拒绝文件。录音用例验证大端 PCM 和单段音频编辑跳过开头的音调。

紧凑采样表用例用 16 位字段索引 MJPEG 帧，用 4 位和 8 位字段索引 PCM。4 位表跨缓存页且样本数为奇数。截断的 16 位表必须被拒绝。

MOV 的 A-law 和 μ-law 用例覆盖两种音频描述版本，检查套用音轨编辑和跳转后的双声道 PCM。

## cObj 和 Startmus

`python3 tests/stage2-desktop/check-cobj-startmus.py --bin-dir build/fasm2` 通过 Run 启动 cObj，在 Terminal 验证 Unicode 库的导出名、匿名条目的序号和库文件缺失时的提示。随后运行 Startmus，从 QEMU 的 PC 扬声器录音按顺序核对起始音符和第 32 段之后的低音。

## FHT4A

`python3 tests/stage2-desktop/check-fht4a.py --bin-dir build/fasm2` 将基四例程与逐项 Hartley 变换比较，覆盖 16 个单位脉冲、随机样点和原版基准输入。QEMU 从 Terminal 启动原生程序，核对计时报告和参考系数通过后的退出码。

## CMD、RDInfo 和 Weather

- `python3 tests/stage2-desktop/check-cmd.py --bin-dir build/fasm2` 检查启动脚本、参数原样传递、HELLO 键盘输入、改名后的客户端、暂停取消和脚本结束。退出后检查 FAT32 中实际复制和改名的文件。
- `python3 tests/stage2-desktop/check-rdinfo.py --bin-dir build/fasm2` 在 RAM 盘和 8 GiB 稀疏 IDE 盘核对空间、分配单元和簇数，也覆盖缺失分区。
- `python3 tests/stage2-desktop/check-weather.py --bin-dir build/fasm2` 使用本机模拟服务核对长俄文城市名、半小时时差、窗口宽度变化、PNG 图标和两种手动刷新入口。不传 `--bin-dir` 时只检查配置和响应解析。

## Services 与 Font Converter

`python3 tests/stage2-desktop/check-services-fontconv.py --bin-dir build/fasm2` 从 QEMU 桌面启动两款工具，通过宿主 FAT32 解析器读取导出的驱动记录和批量、单文件两种模式下的字体文件，并逐字节核对字形结果。变宽字形表使用 LF 且末行无换行。格式错误的字形表通过 Terminal 检查退出码及输出目录。

## Rainbow

`python3 tests/stage2-desktop/check-rainbow.py --bin-dir build/fasm2` 从 Run 打开应用，核对首尾回绕、明暗色样的文字对比度、全屏切换、全屏翻页以及退出时恢复所选色样。

## Ghost Monitor

`python3 tests/stage2-desktop/check-gmon.py --bin-dir build/fasm2` 在双核 QEMU 桌面打开 Ghost Monitor，核对在线核数、曲线颜色、刷新间隔与四个标签页，并依次运行整数、x87、SSE2 和内存测试，检查每项的结果。

`python3 tests/stage2-cpu/check-thermal.py` 另用隔离寄存器夹具检查 IT87 探测，覆盖两组 Super I/O 端口、正负温度、禁用电压通道、8 位和 16 位风扇计数、停转、计数无效及禁用的监控单元。夹具拒绝对环境监控数据端口的写入。

同一夹具覆盖 W83697HF 和 W83627EHF。用例核对厂商签名、旧式与扩展寄存器页、负半度温度、未接温度探头、风扇分频和引脚复用、第 10 路 ADC 输入，以及采样后恢复寄存器页和逻辑设备选择。

同一夹具验证 SMBIOS 2.x／3.x 的主板厂商读取、校验和失败及截断，以及 Abit uGuru 的温度、风扇、11 路电压记录、超时上限和再次采样恢复。

## AC’97 和 HDA 输入

[NEC8 板载音频](NEC8-AUDIO.md)列出 Cannon Point PCI 模型、三路输出、双 ADC 和实际播放波形的验证命令。在标准桌面中按需启动 `HWPROBE --audio`，通过 QEMU 的 hda-output 核对编解码器标识、地址、模拟输出和自动切换掩码。省略 `--audio` 时不初始化音频。

`python3 tests/stage2-desktop/check-ac97-capture.py --bin-dir build/fasm2` 先用寄存器模型检查 ICH 和 SiS 输入寄存器、DMA 内容、FIFO 错误、复位超时和缓冲清理。再用 QEMU AC’97 静音输入验证描述符环回绕、暂停读取后继续、缓冲区校验、进程互斥、退出释放和线路输入重启。此用例不使用宿主麦克风，无法判断实体录音的音量和音质。

加 `--hda` 先在 EFI 模型中核对输入选择器、混音器隔离、播放节点保护和失败恢复，再使用 QEMU 的 hda-duplex、hda-micro 和 hda-output，分别检查线路输入、麦克风和纯输出设备。检查录音期间的播放，以及指定输入不存在时拒绝采集。

[录音多级选源](../tests/stage2-desktop/hda-input-branch-model.inc)随 HDA 模型运行。验证同一 ADC 上经不同选择器和混音器切换输入时的流、增益、电源恢复、过渡帧丢弃及 DP 播放隔离。

## Infinity Mixer

在 Run 输入 `infinity_mixer`。Home 和 End 调高、调低左声道，Page Up 和 Page Down 调节右声道。左右两侧的上、下色块也可以点击。Esc 关闭窗口。没有可用 PCM 输出时，窗口提示 `No PCM audio device`。

```sh
python3 tests/stage2-desktop/check-mixer.py /tmp/k64-mixer --bin-dir build/fasm2
```

可追加 `--device hda` 或 `--device ac97` 单测一种控制器。用例检查两根音量柱的 110 行颜色、键盘和鼠标操作、上限及联动状态。将左声道降六步后关闭窗口，播放 440 Hz 单声道音源。检查 QEMU 的双声道 WAV 峰值，HDA 左右比应为约 0.355，AC97 应为 1。两种模式的左声道都必须有衰减。`check-sis-ac97.py` 的链路夹具另行核对 AC’97 硬件主音量、耳机联动和寄存器访问失败。

## ListPlay

`python3 tests/stage2-desktop/check-ac97snd.py /tmp/k64-ac97snd --bin-dir build/fasm2` 也验证 ListPlay。用例通过 `.lap` 文件关联打开列表，分别从 DOS 绝对路径和含西里尔文件名的 Windows-1251 相对路径播放 MP3 和 WAV。QEMU 用键盘和鼠标选曲，检查自动换曲、末曲回绕、停止和退出，并核对两个音源的 PCM 录音。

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

## QEMU Timer、Uptime 与 Base Converter

```sh
python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 event-apps
```

用例通过“运行”启动 `/sys/timer`，检查初始时间和三个按钮的颜色，用鼠标开始、暂停、继续和复位，读取屏幕数字核对暂停与复位后计时保持停止。再启动 `uptime` 核对开机时长递增，最后通过 `/sys/develop/h2d2b` 检查进制转换器的键鼠操作、移位、非法输入和边界溢出。

`python3 tests/stage2-desktop/check-ventoy-image.py --bin-dir build/fasm2` 从 EFI 分区取出桌面 FAT32 卷，逐项比较安装清单中 `build/user-*/` 下的 BIN 文件和盘内字节，检查只读属性、K64APP01、标志、头长度和入口边界。还检查 K64LIB02/03 的导出表、静态导入的库路径、名称或序号、补丁槽和 KPM 索引。动态打开的库由对应应用用例覆盖。该检查需要同一轮构建的本地文件。原版路径和 `/PROGRAMS` 路径分别读取，同一构建产物只统计一次。

## QEMU 时钟、扫描码、剪贴板和截图

以下每个检查使用独立的普通桌面会话。启动参数 `--art-dir` 指定的目录包含 monitor socket。需要写入与检查测试盘的用例使用 `--disk`。

| 检查器 | QEMU 参数 | 检查内容 |
| --- | --- | --- |
| `check-clocks-input.py` | `--rtc-base 2024-01-23T03:15:00` | 两款时钟的 RTC 显示和刷新，普通与 E0 扩展扫描码，最近 16 条历史。 |
| `check-clipboard.py` | 默认 | 光标移动和选区，应用间复制、剪切和粘贴，历史文本/十六进制、打开 Tinypad、拒绝过期条目和删除。 |
| `check-magnify.py` | 默认 | 放大结果与原像素一致，边缘取样和按键冻结。 |
| `check-capture.py` | `--disk <桌面盘副本>` | Screenshooter 预览和 BMP、EasyShot 手动及定时截图、选择目录、无效路径、连续编号和 Ctrl+Print Screen。用 Pillow 从 FAT32 读取并解码真实文件，另检查 801×601 和 1367×793 的 BMP 行填充、PNG 尾行和像素。 |

前三个检查器接收 `art_dir` 参数，截图检查器额外接收该会话的磁盘路径。请用尚未保存过截图的桌面盘副本，预留至少 26 MiB 可用空间供 10 张截图使用。启动时使用 `--disk` 指定桌面盘副本，再另开终端检查。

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

`python3 tests/stage2-desktop/check-zeroconf.py --bin-dir build/fasm2` 使用 e1000e 和隔离 DHCP 对端。检查首次租约、忽略自身 ARP、冲突通知、断线重连、配置重载和停止。另用 `check-dhcp-boot.py` 覆盖冷启动、固定 DNS 和 Auto 回退。

`python3 -B tests/stage2-desktop/check-search.py --bin-dir build/fasm2` 自动创建测试盘并启动 QEMU。也可用 `check-search.py --prepare disk.img` 生成嵌套路径夹具。使用该镜像启动普通桌面，然后将会话目录传给检查器，验证 F3 选目录和取消、Tab 切换焦点、Enter 按文件关联打开与右键 Files 预览。再用 27 条结果检查滚动条拖动、窗口缩放和按可见行数翻页。

网络检查器启动并关闭独立 QEMU。它在本机建立隔离 Ethernet 测试链路。

```sh
OUTDIR=build/test-network/bin ./build_fasm2.sh
python3 tests/stage2-desktop/check-network.py build/test-network/session \
    --bin-dir build/test-network/bin --config
```

网络检查覆盖 ARP、Ping、DNS、TFTP 和静态设置。TFTPC 的 Octet 测试之后由 `check-tftpc.py` 切换 NetASCII，验证跨包的 CR LF 和 CR NUL、重复块、超时重传、空尾块及错误回滚。使用 `check-charsets.py art_dir` 可对照原版字体文件检查字形像素和编码显示。


## QEMU PCI 枚举

`tests/stage2-desktop/check-pci-topology.py` 接受 fasm2 汇编器路径，使用合成 CF8 和 ECAM 执行总线枚举代码。覆盖传统多功能槽位、ARI 功能号 0、65、255、失效链条、缓存复用、设备移除、重扫、多级桥和总线归属冲突。CI 的 `pci-topology-native` 会运行这组用例。

PCI 检查器把 VirtIO 启动盘放到 PCI 桥后，添加非连续编号的多功能设备。检查原生查看器的翻页、重扫和保存，并对照 QMP 查询核对 FAT32 上的 `/PCI.TXT`。

```sh
OUTDIR=build/test-pci/bin ./build_fasm2.sh
python3 tests/stage2-desktop/check-pci.py build/test-pci/session \
    --bin-dir build/test-pci/bin
```


F3 切到资源视图，F5 重扫后用 F2 导出 `/PCIRES.TXT`。检查器逐项比对两份报告中的设备地址与 ID，检查 BAR、上级桥归属、桥窗口、厂商能力和 MSI-X，然后切回设备列表。宿主测试 `tests/stage2-desktop/check-pci-resources.py` 接受 fasm2 汇编器路径，使用模拟配置空间覆盖 64 位地址、ROM、禁用状态、无效窗口、能力链循环、MSI/MSI-X 和 PCIe 链路。还会直接执行网卡唤醒、VirtIO 通知区域查找、ECAM 映射切换、扩展能力查找和报告生成代码，无需启动镜像。合成 MCFG 从总线 2 开始，检查映射基址计算、同一 BDF 的缓存复用及跨 BDF 重映射。

`check-setup.py` 的 q35 场景在两个根端口间切换，核对扩展能力快照的 BDF、AER 头和原始配置读取值。i440FX 场景检查缺少 MCFG、无效 BDF 及 PCI 访问关闭时的错误码。

同一场景随后启动 `acpinfo`，核对 RSDP 首行，翻页后用 F5 回到顶部，F2 导出 `/ACPI.LOG`。检查器从 FAT32 读取报告，验证根表、FADT、MADT、启用的 CPU、I/O APIC 和 IRQ 映射。

CI 的 `acpinfo-native` 用模拟的固件查表入口执行内核采集与应用文字格式化。夹具包含 64 位 APIC 地址覆盖、x2APIC、NMI、未知类型和截断条目，另检查 2048 条边界。该检查不启动 QEMU，也不覆盖 UEFI 内存描述符和固件校验和。

```sh
INCLUDE=../fasm2/include python3 tests/stage2-desktop/check-acpinfo.py \
  "${FASMG:-../fasm2/build/fasm2-bootstrap/fasmg-macos-x64}"
```

## QEMU 系统面板

检查器核对 29 项配置的路径均存在于编译后的面板程序，且对应 FAT32 文件都有原生程序头。随后验证原版桌面快捷方式、开始菜单，以及面板中的 Ghost Monitor、AMDtemp、Network Speed、PCI Devices 和 CPU Info。无网卡虚拟机核对默认测速地址和模式。测试还会核对原版图标、滚动行为和 CPUID 页面中的厂商、特性、缓存数据。通过 `/SYS/@OPEN` 打开 Tahoma.kf，另测解压后字形偏移超过 536576 字节的 KPCK 字体和损坏的压缩头，独立解码字形核对样句、粗体、平滑、色彩和字符表，另测缺失字体。

```sh
OUTDIR=build/test-panel/bin ./build_fasm2.sh
python3 tests/stage2-desktop/check-syspanel.py build/test-panel/session \
    --bin-dir build/test-panel/bin
```


运行 `python3 tests/stage2-desktop/check-bus-disconnect.py --bin-dir build/fasm2`，默认机器从面板点击 Bus Disconnect 并核对未匹配通知。第二次引导用临时内核替换驱动的 PCI 访问函数，模拟 VIA KT266。验证鼠标启用、F2 关闭、`kbd boot` 启用后重新打开，另查寄存器保留位。夹具不向宿主芯片组写入配置。

## QEMU 全屏显示测试

检查器从 System Panel 启动 Display Test，验证全部 17 个图案的采样像素、全屏点击隔离、光标开关、退出恢复和重新启动。

```sh
OUTDIR=build/test-display/bin ./build_fasm2.sh
python3 tests/stage2-desktop/check-disptest.py build/test-display/session \
    --bin-dir build/test-display/bin
```


桌面构建完成后，可在双核 QEMU 中集中检查不同尺寸下的九款全屏应用。

```sh
python3 tests/stage2-desktop/check-native-demos.py --bin-dir build/fasm2
```

用例在 1367×793 下核对 DispTest 的边界与网格、Rainbow 的色块、Newton 的中央行与上下对称、Web、Spiral 和 Zeroline 的颜色，以及 Cubeline 的标题与第二批线框。随后切到 800×480 检查 Crown 的点阵和左右黑边，以及 N-Sider 的菜单、缩放后的地面与两侧边界。用例读取 `build/fs-v1/disk-desktop.img`，退出时清理临时 QEMU 文件。

### QR Tool

`python3 tests/stage2-desktop/check-qrtool.py --bin-dir build/fasm2` 从内置二维码矩阵生成 PNG、BMP 和 JPEG。用例通过 Run 启动程序，检查预览像素与文本，覆盖选区替换、复制、粘贴、取消选图和重新打开无二维码的图片。另按原版路径启动并打开包含两个二维码的横向 BMP，检查两行结果。依赖 Pillow，无需安装二维码生成库。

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

## QEMU Gears

运行 `python3 tests/stage2-desktop/check-gears-4k.py --bin-dir build/fasm2` 在独立的 4K GOP 会话下检查 GCC 版。测试用 fasm2 组装临时加载器，验证全屏、旋转、恢复窗口和退出。

全屏旋转时暂停客机，从 CR3 遍历页表，逐页核对画布、影子缓冲区、全屏缓冲区和窗口。24,457 个物理页必须互不重复，仅允许内核读写，禁止执行。恢复窗口后全屏映射应消失，退出后窗口映射也应消失，画布和影子缓冲区保持原映射。

| 附加参数 | 预期分配 |
| --- | --- |
| `--memory 512`（默认） | 全部使用低端物理页 |
| `--memory 1088` | 将 64 MiB 放在 4 GiB 以上，耗尽后回退到低端物理页 |
| `--memory 5121` | 全部使用 4 GiB 及以上的物理页 |

运行 `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 1 gears`。用例先从菜单打开 TinyGL 版，检查暂停、视角、缩放和恢复动画。退出后从运行框打开 `/kolibrios/3d/gears`，检查窗口边界、三个齿轮的轮廓变化、F 切换全屏并恢复，以及再次全屏后按 Esc 返回桌面。

## QEMU 菜单选择与 Pipet

运行 `python3 tests/stage2-desktop/check-classic-pipet.py --bin-dir build/fasm2` 测试原版汇编入口 `/sys/develop/pipet`。用 KRuler 的黄黑边界比对 49 个采样点、红框位置、HEX 和分色数字，点击冻结后切换像素，验证重新取色、屏幕边缘及剪贴板内容。图形菜单里的 `develop/pipet` 指向该入口。在“运行”中输入 `pipet` 仍能单独打开 C-- 版。

在普通 `--desktop` 会话运行 `python3 tests/stage2-desktop/check-pipet.py <art-dir>`。用例核对主菜单与子菜单的悬停高亮、方向键和回车操作，再通过 Graphics 菜单启动 Pipet。用 KRuler 的像素验证鼠标箭头下取样、快速点击冻结、格内像素选择和剪贴板中的实际色值。

## QEMU 屏幕工具和小尺寸窗口

```sh
OUTDIR=build/screen-bin ./build_fasm2.sh
python3 tests/stage2-desktop/check-screen-tools.py build/test-qemu/screen-tools \
    --bin-dir build/screen-bin --disk build/fs-v1/disk-desktop.img
```

检查器从 Run 启动 KRuler 和 Mousepos，验证原版刻线、屏幕与窗口坐标、窗口 PID 和线程槽、置顶层的命中顺序，以及小窗口的拖动、最大化比例、恢复和最小化。方向键跨过窗口边界时核对色块与不含指针的像素值，按空格后检查采样点恢复跟随。

## Launch

`python3 tests/stage2-desktop/check-launch.py --bin-dir build/fasm2` 在双核 QEMU 中先用 `/sys/launch calendar` 检查无 Kobra 时的启动。随后从 Terminal 运行原生探针，向 `launch_reactive` 订阅启动事件。第一个目录提供无效映像，第二个目录提供带空格的程序名。子程序核对参数并立即发回一条线程消息，接收者比对内核报告的发送者 TID 和启动通知中的 TID。另检查绝对路径、禁用通知、缺失文件和未闭合引号。

`check-native.py` 按当前快照填满所有空闲进程槽，检查再创建一个进程时的错误码，再逐一发送消息并回收退出状态。等待事件测试分别覆盖有效的窗口缩放、线程消息和未定义事件位。

## Kobra

`python3 tests/stage2-desktop/check-kobra.py --bin-dir build/fasm2` 在临时 FAT32 镜像加入两个客户端共用的测试程序。双核 QEMU 启动后从 Terminal 创建后台服务和第二个客户端，核对注册、重复入组、错误请求、120 字节上限、群发顺序、二进制内容、发送者 PID、离组及进程退出后的目录清理。终端退出码 1 至 5 对应服务启动、注册、第二客户端就绪、首条广播、子进程和目录清理。阶段 7 至 11 检查独立线程收发、邮箱满、短缓冲区重读、旧 TID 失效、槽位复用及残留消息清理。

## ACPI 电池与 PCI 中断路由

```sh
python3 tests/stage2-desktop/check-battery.py --bin-dir build/fasm2
```

只检查驱动时可使用 `--host-only`。同时指定 `--assembler` 时，脚本用 fasm2 汇编内核实际引用的代码，在 x86-64 宿主进程中使用模拟 NVS 区，检查电池接口返回的全部 14 个字段。CI 中该项名为 `battery-native`。修改 C 源码或 `acpi-pci-routing.h`、`acpi-pci-types.h` 后用 `python3 tools/gen-acpi-battery.py` 同步汇编文件。

带 `--assembler` 的宿主用例还会执行 PCI INTx 路由查询。合成两级桥、ARI 总线、跨 DSDT/SSDT 的 PNP0C0F 链接和 MADT 覆盖，检查最近的路由表、引脚换算和冲突拒绝。此用例不向 I/O APIC 写入路由。

```sh
INCLUDE=../fasm2/include python3 tests/stage2-desktop/check-battery.py --host-only \
  --assembler "${FASMG:-../fasm2/build/fasm2-bootstrap/fasmg-macos-x64}"
```

动态夹具检查位掩码、局部变量、临时包、单位换算、条件返回、除零和无效写入目标。读取计数用来确认查询不会读取其他电池的参数，电池不在位时也不会读取容量。连续注入多个错误方法后，最后一个有效设备仍应可用。

跨表测试将电池、EC 设备、区域和字段拆成四张表，对全部 24 种顺序分别核对电量、时间及实际读取次数。原生夹具用模拟的 ACPI 表查找函数提供带表头的数据，执行内核的表收集例程，检查 X_DSDT、仅有 SSDT 和 32 张 SSDT 边界。另测命名资源、别名循环、重复字段与作用域冲突。

EC 夹具覆盖字符串和 EISA 两种 PNP0C09 标识、两种 I/O 资源描述、同一设备下的电池、跨表路径、重复读取合并和条件采样。错误场景包括共享控制器、端口不符、资源截断、区域越界、多控制器冲突及中途失联。原生汇编测试使用模拟状态寄存器检查 RD_EC 的命令顺序、输入缓冲区忙、输出等待、事务互斥和超时后拒绝下一笔请求。该测试不访问宿主机 I/O 端口。

宿主测试用 Clang 编译驱动，模拟 NVS 电量变化，检查越界区域、截断数据、空槽、零速率和未知容量。QEMU 注入两张 SSDT，分别提供 `_BIF` 和 `_BIX`。第二块电池的 `_BST` 在返回前更新包中的剩余容量。宿主测试还覆盖重复赋值、跨包引用和非法下标。通过桌面启动 BI 和 APM，核对电源状态、放电时间、鼠标点击与 F6 切换。无电池场景由下方 APM 用例覆盖。

## QEMU APM

运行 `python3 tests/stage2-desktop/check-apm.py --bin-dir build/fasm2`。从固件 RAM 盘引导，挂载两个独立的 FAT32 副本，在系统面板打开 APM。检查实际磁盘编号和电源状态，用键盘和鼠标操作取消及确认。QEMU 的 `ide_bus_exec_cmd` 跟踪必须显示两个不同设备各自收到缓存刷新、待机和空闲命令，取消时只能出现查询。结束后逐字节比对两块盘。

加 `--faults` 在临时内核中模拟介质代号过期、只读 IDE 和 AHCI 设备拒绝命令，核对失败提示、命令序列和后续状态读取。夹具和磁盘副本均在临时目录中自动清理。

## Shell 内存统计

`python3 tests/stage2-desktop/check-free.py --bin-dir build/fasm2` 从终端画面读取 `free` 和 `free -v`，核对页数、容量换算、内核堆大小和任务切换次数，也检查错误参数和帮助。`check-native.py` 另从 Ring 3 核对短缓冲区、只读目标、缺页计数增长及调度切换计数。

## 虚拟磁盘连续区间读写

`python3 tests/stage2-blk/check-image-runs.py` 在宿主机执行镜像驱动的汇编代码，用内存后端记录请求。覆盖连续簇合并、跨映射页、碎片拆分、短首尾簇、跨 32 位 LBA、缺失映射和写失败保护。需要 x86-64 或 macOS Rosetta，可用 FASM2_DIR 和 FASMG 指定工具链。

## QEMU HDD Info

检查器挂载带自定义序列号的 VirtIO 磁盘和两个 FAT32 分区，验证 Live 页的实际几何数据，并从镜像读取另存的 IDENTIFY、SMART 文件进行逐字节比对。

```sh
OUTDIR=build/test-hdd/bin ./build_fasm2.sh
python3 tests/stage2-desktop/check-hddinfo.py build/test-hdd/session \
    --bin-dir build/test-hdd/bin
```

普通用例还检查 Details 和 Commands 翻页、SMART 属性名称、Control 按钮与两种备份文件的路径。

同一检查器加 `--live` 会挂接 PCI IDE 和 SATA AHCI 数据盘，验证 IDENTIFY、实时 SMART、取消确认、停用和恢复 SMART，以及保存备份后的原版字序与双扇区校验和。加 `--live --reject-sata-change` 会让 QEMU 的 AHCI 设备拒绝一次诊断命令，随后核对同一块盘还能读取 SMART 并写入 FAT32。

## QEMU 多个 VirtIO 块设备

`python3 tests/stage2-desktop/check-virtio-disks.py --bin-dir build/fasm2` 从固件 RAM 盘启动。加 `--external` 从首个可用的外部 VirtIO 数据盘启动。两项测试都在三个有效设备前放一个空白设备，交替读写不同卷，验证只读盘拒绝写入，并在 HDD Info 核对每个设备的序列号、容量、队列大小和访问权限。

加 `--transport modern` 可使用仅提供现代接口的设备，加 `--transport mixed` 可混挂现代和传统设备。CI 同时检查 Q35 上的现代设备启动以及传统、现代设备混挂。HDD Info 还会核对每块盘使用的接口。

## RunOD

`python3 tests/stage2-desktop/check-runod.py --bin-dir build/fasm2` 从普通 Run 启动 RunOD，用 Insert 打开 Files 后取消，核对已有命令仍在。再用 Browse 选择名称含空格的测试程序，核对自动生成的引号，附加带引号的参数后用 Run 按钮启动。测试程序核对收到的参数并写出标记，同时检查 RunOD 显示启动结果且仍留在桌面。

同一用例检查 Heed 的 Save As。按 F4 打开原有路径输入框，再按 F3 浏览目标目录。在对话框中按 F4 输入新文件名，或按 Enter 选择已有文件并确认覆盖。用例检查取消后原输入仍在、非法文件名拒绝、含空格文件名创建，以及取消和确认覆盖后的 FAT32 文件内容。

## Files 批量操作

CI 中的 `files-batch-model` 编译 [files-batch-host.c](../tests/stage2-desktop/files-batch-host.c)，在宿主机模拟目录、文件流和剪贴板。它检查排序后跨行多选、预检冲突时零写入、部分完成时的失败项、取消与介质切换时的描述符和暂存区释放，以及剪贴板变化后的重试。该模型直接调用 Files 的 C 接口，键鼠分发和磁盘实际内容由桌面用例验证。

运行 `python3 tests/stage2-desktop/run-app-checks.py files-batch`。用例从 Run 启动 Files，在独立 FAT32 盘中按名称排序，跨页标记目录和带空格的长文件名。先制造目标重名，再复制和移动到不同目录，通过宿主侧 FAT32 读取器检查完整内容。删除阶段检查取消、递归清理、另一进程移除已选文件后拒绝继续，以及子目录只读文件导致部分完成时的数量和剩余文件。

同一用例通过 Ctrl+C、Ctrl+X 和 Ctrl+V 在 Files 与 Classic KFM 之间双向传递目录和长文件名。检查源窗口关闭后仍可粘贴、取消不改变磁盘、整批重名拒绝和成功移动后的源目录。原生探针另查 `SYSTEM_CLIP_POP_AT` 对过期版本和当前版本的处理。

以下宿主机检查无需镜像。它直接编译两个文件管理器共用的 C 实现，模拟剪贴板、文件状态与写入，覆盖截断记录、无效路径、介质变化、确认前替换剪贴板、移动期间写入新记录及部分失败。

```sh
cc -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined tests/stage2-desktop/file-transfer-host.c -o /tmp/k64-transfer
/tmp/k64-transfer
```

## Files 目录键盘导航

`python3 tests/stage2-desktop/check-files-navigation.py --bin-dir build/fasm2` 检查 Home、End、Page Up、Page Down、方向键跨页和 Ctrl+R。夹具的目录正好有两页，再通过 Shell 新增和删除第三页的唯一文件，验证刷新后能发现新一页，并在原页消失时回到最后一页。同一用例检查 Insert、全选、反选和清除，使用键盘及鼠标切换菜单，验证按大小排序时末页的空文件移到首页，恢复原始顺序后回到末页。

`python3 tests/stage2-desktop/run-app-checks.py --jobs 2 lod appplus-choose` 检查筛选后翻页、按类型排序、切换全部文件、恢复调用者的扩展名过滤，以及 APP+ 选目录时隐藏普通文件。`python3 tests/stage2-desktop/check-runod.py` 覆盖 RunOD 和 Heed 的打开、取消与另存为。

## CPU Speed

`python3 tests/stage2-desktop/check-cpuspeed.py --bin-dir build/fasm2` 用原生探针从 RTC 的连续秒边界独立测量 TSC，再和启动校准值比较。用例按校准值检查 CPU Speed 窗口里的 MHz 文本，并操作标题栏的关闭按钮。

## LAPIC 定时器屏蔽与待处理中断

`python3 tests/stage2-desktop/check-irq-pending.py --bin-dir build/fasm2` 构建隔离内核，在两个自检阶段开始前让 QEMU 的 LAPIC 定时器自然到期，确认请求在 IRR 中后才设置屏蔽，再检查两段自检及桌面启动。默认使用 xAPIC，可在支持 x2APIC 的 QEMU 上加 `--x2apic` 验证 MSR 路径。诊断内核沿用原有自检代码，其布局和负面夹具可用 `python3 tests/stage2-irq/check.py` 检查。

## UnImg

运行 `python3 tests/stage2-desktop/run-app-checks.py --jobs 2 unimg unrtf`，覆盖 Terminal 的成功自动退出、失败保留窗口和普通退出状态显示。UnImg 用例生成含两个 FAT、跨簇长文件名和碎片文件的软盘镜像。另测 DOS 改名后的短名回退、长名填充及损坏记录。分别检查指定目录与默认临时卷的文件内容，默认卷结果由 Shell 复制回测试盘。损坏的几何、循环簇链、共享簇、长文件名校验错误和越界路径均应在创建输出目录前被拒绝。

## CopyR

运行 `python3 tests/stage2-desktop/run-app-checks.py copyr`。用例在独立 FAT32 镜像中创建只读源文件和可写目标，从 Run 启动程序并比对状态文字像素。覆盖缺少参数、按键和点击关闭、跨簇覆盖、拒绝写入只读文件及源文件缺失。最后逐字节核对源文件和目标文件。

## GNU UnRTF

修改 `user/unrtf` 下的 C 源码后运行 `python3 tools/gen-unrtf.py`，再用 fasm2 构建桌面镜像。运行 `python3 tests/stage2-desktop/run-app-checks.py unrtf` 验证桌面 Run 拉起 Terminal 及版本号。随后 Shell 通过测试镜像的启动脚本依次运行转换任务。

测试从 FAT32 读回 HTML、纯文本、VT、PostScript、LaTeX、WPML 和解析树，核对格式标记及完整 SHA-256。参考值来自工作区 32 位目录的原始 C 源码，由宿主 Clang 单独编译。PostScript 参考程序修正了注释百分号的转义。另测含空格的文件名、自动补扩展名、超过单个写入块的文本、嵌套深度上限、内嵌图片提取与重名保护、跳过图片和行内输出。

## man2html

运行 `python3 tests/stage2-desktop/run-app-checks.py --jobs 2 man2html unrtf`。Shell 在独立 FAT32 镜像中转换手册页，测试读回标题、粗体、转义、链接、跨目录引用、索引和跨块输出，检查循环引用、无效输入以及源文件保护。随后通过 Open 打开含空格的 `.man` 路径，用 WebView 标签文字确认临时 HTML 已加载。两个程序共用的运行库有改动时，先重新生成两个程序的汇编并构建镜像。

## Free Pascal 转换工具和示例

`python3 tests/stage2-desktop/check-exe2kos.py --bin-dir build/fasm2` 在客机内用 X64 和 XDPK 分别编译随盘 Pascal 源码。检查 PE32 节顺序、跨 64 KiB 的零填充、BSS、参数、路径、栈和默认去扩展名规则。PE32+ 样本运行时写入数据并检查两个零填充区域。错误样本覆盖截断、导入、基址、机器类型、越界、入口和节重叠。转换失败后检查原件和已有结果。

`python3 tests/stage2-desktop/check-fp-examples.py --bin-dir build/fasm2` 在 QEMU 内重新编译两份 Pascal 示例并逐字节比对随盘程序。检查俄文标题和提示、按键音高、地形调色板、预览、移动、旋转及退出。

## SPEDump

`python3 tests/stage2-desktop/check-spedump.py --bin-dir build/fasm2` 先在宿主检查合成样本中的文件头、节名、导入名称、导入序号和导出名称，再检查截断文件及越界符号。QEMU 用例从 Run 打开包含空格的文件路径，核对 Terminal 的报告和成功退出码，另用截断文件验证诊断与非零退出码。

## System Settings

`python3 tests/stage2-desktop/check-setup.py --bin-dir build/fasm2` 从 System Panel 打开 System Settings，修改系统语言、PC 扬声器静音、标题字号、字体平滑及两个低层设置，核对原有 INI 键仍保留。用同一块盘冷启动后核对这六项。窗口标题的默认、灰度和子像素输出按点阵逐像素比较。QEMU 扬声器录音对照静音和取消静音时的 Startmus 输出，也检查只应用且未保存时文件内容保持原值。

PCI 用例核对冷启动后 PCI Device Enumerator 的禁用提示。原生探针检查关闭时枚举、配置读取与写入均返回权限错误，重新启用后 8、16 和 32 位读取与枚举记录一致，并拒绝无效设备号、寄存器偏移、宽度及未对齐请求。写入用例只操作 QEMU `pci-testdev` 配置空间的可写区域，逐一回读三种宽度，核对相邻字节及恢复原值。 [QEMU PCI 测试设备](https://github.com/qemu/qemu/blob/v8.2.0/hw/misc/pci-testdev.c)

i440FX 用例验证缺少 ECAM 时的错误结果。双核 Q35 用例用两条 PCIe 根端口交替访问不同的功能页，检查偏移 `0x100` 的 AER 能力头、按三种宽度修改其中一个根端口的可纠正错误掩码，以及另一个根端口保持原值。每次修改后恢复被测端口的原值。 [QEMU PCIe 根端口](https://github.com/qemu/qemu/blob/v8.2.0/hw/pci-bridge/gen_pcie_root_port.c)

## 原生串口

使用独立测试盘时可加 `--disk 路径`。脚本复制该盘后再启动，串口探针需要 SERPROBE.BIN 和 RUN.BIN，桌面交互需要 TERM.BIN 和 SHELL.BIN。探针检查 API 版本、7E2 和 8N1 切换，并拒绝八数据位搭配 1.5 停止位。

先用 `K64_NATIVE_TEST=1 ./build_fasm2.sh` 构建探针，再运行 `python3 tests/stage2-desktop/check-serial.py --bin-dir build/fasm2`。QEMU 把 COM2 接到隔离的 TCP 字节流，两端核对超过软件队列长度的收发内容。探针另外检查串口枚举的总数、短缓冲区、驱动名和占用状态，以及配置校验、只读用户地址拒绝、进程独占和退出后重新打开。

运行 `python3 tests/stage2-desktop/check-serial-event.py --bin-dir build/fasm2` 检查 COM2 的接收唤醒、持有者隔离、排空、清队列、关闭和进程退出。加 `--usb` 改测 COM5。运行 `python3 tests/stage2-desktop/check-serial.py --bin-dir build/fasm2 --rtdata` 检查键盘发送、无键鼠输入时的接收唤醒、32 字符回绕和内嵌零字节。该测试还需要 IR.BIN 和 /SYS/CDP，检查 IRMan 的握手、滚屏及指令 80 启动播放器。

用同一构建运行 `python3 tests/stage2-desktop/check-serial.py --bin-dir build/fasm2 --terminal`。用例验证桌面 Terminal 的 F5 刷新和端口描述、无效波特率提示、CP866 字形和 ANSI 颜色、方向键及 Ctrl 组合键的逐字节发送、本地回显、串口重开和返回 Shell。COM2 和 COM5 的桌面用例通过 F3、F4 和鼠标点击分别切换 DTR、RTS，检查两路输出互不影响，控制键没有混入发给对端的字节。COM2 用 F7 开关 BREAK，确认期间按下的普通键不会发出。COM5 另测载波状态和 RTS/CTS 模式下的自动控制。

加 `--usb` 使用 QEMU 的 FT232 COM5。原生探针额外检查 DTR 切换、调制解调器和线路状态、切换流控、重开后的第一个报文、拥有打开句柄时拔出设备、旧设备槽释放，以及替换设备重新打开。原生探针通过 QEMU 监控器热插拔设备，Terminal 用例在启动前接入 FT232 并等待来宾枚举。组合 `--usb --terminal` 可从桌面输入 230400、选择 XON/XOFF 并验证 COM5 收发。QEMU 跟踪核对实际送出的流控模式和控制字符。CI 覆盖 COM2 和 COM5 的原生探针与 Terminal。

运行 `python3 tests/stage2-desktop/check-serial.py --bin-dir build/fasm2 --usb --terminal --secondary` 同时接入两个 FTDI。COM5 连接空后端，Terminal 通过 COM7 与宿主交换数据。检查键盘和鼠标修改延迟、255 毫秒上限、切换端口时保留各自的选择、F5／F6 清队列后的收发、流控、调制解调器信号、关闭及重开。

运行 `python3 tests/stage2-desktop/check-serial.py --uart-fixture` 检查 16550 环回探测和单向清队列。常规 COM2 用例检查双向传输及端口所有权。

运行 `python3 tests/stage2-desktop/check-serial.py --ftdi-fixture` 检查 FTDI 型号及第一接口选择、8 和 12 Mbaud 专用编码、FT232AM 和 FT-X 分数分频，以及 512 字节收发包的状态头处理。夹具也检查独立 DTR／RTS 掩码、调制解调器查询的长短回复、四种流控请求，以及 FT232AM 拒绝延迟查询后的 xHCI 控制端点恢复。新增用例检查 7E2 格式下的 BREAK、延迟读写及空响应、事件字符与错误替换的退出清理、撤销单向传输时另一方向保持在途，以及清空后接收新数据。实体线路的握手行为仍待真机验证。

运行 `python3 tests/stage2-desktop/check-serial.py --acm-fixture` 可验证 CDC-ACM COM6 驱动。UEFI 夹具用描述符和控制器应答执行原生驱动，检查接口绑定、排除 RNDIS 描述符、SET_LINE_CODING 的 OUT 数据、DTR 和 RTS 的掩码写入、收发队列回卷、SEND_BREAK 及关闭时释放 BREAK 和撤销接收。中断端点用例包括 8+2 字节、9+1 字节和一次完成的 SERIAL_STATE，忽略过期 TRB 和其他接口的通知，检查 DCD、DSR、RI 和四种线路错误。通知端点在最后一个可用 TRB 发生 STALL，夹具检查驱动等待设备槽回收完成，清除端点停顿，复位并从翻转周期位后的环首重新接收状态。连续两次传输错误时应停止通知，双向批量收发继续工作。复位过程中拔出设备后不得再设置出队指针。CI 已接入该测试。COM6 的真机收发另行验收。

串口拥有者可对 COM2–8 调用 `SERIAL_MODEM_SET`，RDX 指定电平、R10 指定修改掩码。例子是 RDX=0、R10=1 只清除 DTR。`SERIAL_MODEM_GET` 在 COM6 和 COM8 返回最近的线路状态，低字节为调制解调器信号，高字节为线路错误。等待首条通知期间返回 `SERIAL_AGAIN`，无可用通知端点时返回 `APP_EINVAL`。`SERIAL_STATUS` 的 R8 累积打开期间的错误，读取后清零。

FTDI 夹具还核对异步 Bit Bang 模式请求、引脚读取、退出时先撤销在途 GPIO 发送再恢复 UART，以及停止端点失败时上报 I/O 故障。`python3 tests/stage2-desktop/check-ft232cc.py --bin-dir build/fasm2` 从桌面运行 FT232 Control Center，验证热插拔、COM5 和 COM7 各自的延迟读写、QEMU 拒绝 GPIO 后的错误提示及串口重新打开。

## DHCP 自动配置

运行 `python3 tests/stage2-desktop/check-network.py /tmp/k64-dhcp --bin-dir build/fasm2 --dhcp`。用例通过 Network devices 发起 DHCP 请求，检查二层和 IPv4 广播、校验和、请求选项、异常或过期回复、NAK、有限重试，以及 ACK 后界面显示的 IPv4 地址、子网掩码、网关和 DNS。

运行 `python3 tests/stage2-desktop/check-dhcp-boot.py --bin-dir build/fasm2` 验证保存和冷启动。用例通过桌面切换 DHCP、静态、禁用和 Auto 模式，每次使用同一份可写 FAT32 磁盘冷启动，核对 DHCP 自动发包、静态 DNS 覆盖、手动恢复和 INI 注释保留。另以 e1000e 和 NEC8 原始设置冷启动，丢弃首轮请求，拒绝第二轮，再拔插网线，核对新租约、DNS 和静态配置接管。Auto 用例分别提供和省略 DHCP 回复，检查选择顺序、ARP 探测与通告、两种地址冲突、本链路 ICMP 和手动配置接管。

运行 `python3 tests/stage2-desktop/check-dhcp-renew.py --bin-dir build/fasm2` 验证有限租约。隔离 Ethernet 对端使用短租约检查 T1 单播、T2 广播、不同服务器的重绑定回复、续租校验和、重新获取租约，以及旧地址撤销后的 ARP 行为。

## SNTP 与 RTC 校时

`python3 tests/stage2-desktop/check-sntp-host.py` 直接汇编客户端时间计算代码并用宿主 C 程序核对 12 组样例，无需启动 QEMU。可通过 FASM2_DIR、FASMG、CC 指定工具链。

运行 `python3 tests/stage2-desktop/check-network.py /tmp/k64-sntp --bin-dir build/fasm2 --sntp`。用 `--dns` 替换 `--sntp` 可单测 NSLookup，包括同一事务号、来自其他地址的 NXDOMAIN 不应抢先结束查询。SNTP 用例的独立 QEMU 网络对端提供 DNS 和 SNTP 响应，覆盖错误时间戳、非目标 IP 或端口发来的拒绝响应、2036 年回卷、时区跨日以及真实 RTC 的日期和时分秒校时模式。

## TCP 服务端

先用 `K64_NATIVE_TEST=1 ./build_fasm2.sh` 编译原生测试探针，再运行 `python3 tests/stage2-desktop/check-network.py /tmp/k64-tcp-listen --bin-dir build/fasm2 --listen`。探针仅加入该用例的测试磁盘。请求 backlog 100 时，检查前 20 个握手可挂起，第 21 个无法进入队列。接受一个连接并关闭监听器后，检查对端声明 MSS 9000 并协商时间戳时，单段包含 1448 字节数据及 12 字节选项，再延迟确认，让应用暂缓读取。发送端一次写入 131,073 字节，核对只接受 128 KiB，未收到确认时最多发出 16 KiB。对端逐段核对非整页重复图案，并验证有空间后写入的最后一字节能回绕到环首。逐包核对缩放后的窗口值，填满 128 KiB 后验证零窗口、重新开放及环形缓冲区回绕，全程逐字节核对 144,000 字节。通过 STREAM_PEEK 核对满窗口时有 131,072 字节可读、读完且收到 FIN 后返回零。第一个监听器验证未协商选项时的回退，拒绝截断或重复的时间戳。主动连接用例另检查时间戳和序号同时回绕、冲突重叠保留首份数据及先到 FIN 延迟交付。监听用例从最高页开始乱序注入，跨越位图页和序号符号位，验证旧报文不能扩大新窗口。关闭端口后分别检查 SYN 和 ACK 的复位响应，向关闭端口发送 RST 和损坏报文必须保持静默。

`python3 tests/stage2-desktop/check-pppoe.py --bin-dir build/fasm2` 在隔离的 QEMU 网线上模拟接入端，从 Run 启动 PPPoE。用例核对发现帧、服务名、Host-Uniq、Cookie、中继标识、LCP 回显和双向 PADT。错误来源、过期会话号、截断帧和错误长度不能触发回复。检查只覆盖控制流程，无需宽带账号。

`python3 tests/stage2-desktop/check-socket-servers.py --bin-dir build/fasm2` 使用普通桌面镜像，从 Run 启动 TCPServ 与 UDPServ。QEMU 将宿主回环端口转发到访客的 TCP 和 UDP 23 号端口。检查器验证 TCP 问候语、换行、控制字节的可见表示和对端关闭提示，以及 UDP 短报文、跨分片报文末尾的实际文字和退出后的端口重开。

## WHOIS

`python3 tests/stage2-desktop/check-whois.py --bin-dir build/fasm2` 从 Run 启动普通桌面镜像中的 WHOIS 客户端。QEMU 的本地网络对端提供 DNS 和 TCP 43 号端口应答，验证请求末尾的 CRLF、分段收到的转介字段、三段查询、带空格的 FAT32 输出文件名和原始响应字节。独立的无转介应答覆盖 Terminal 输出与退出状态。修改 C 源码后，运行 `python3 tools/gen-whois.py` 更新 fasm2 包含文件。

## Ping

`python3 tests/stage2-desktop/check-ping.py --bin-dir build/fasm2` 从 Run 启动命令行 Ping。对端解析域名，核对 TTL、1501 字节内容和分片。用例倒序返回分片，混入数据错误但校验和正确的响应和不匹配的 ICMP 引用，核对超时、不可达、TTL 耗尽、缓存命中后的耗时和统计。另用 65500 字节回环探测验证持续模式。Shell 前台用例中断等待中的请求，确认下一进程能继续探测。并发用例启动六个子进程，混合同目标探测、Tracert、重复及乱序响应、超时和进程提前退出，核对结果隔离与单次读取。

修改 Ping 或 Tracert 的 C 源码后，分别运行 `python3 tools/gen-ping.py` 或 `python3 tools/gen-tracert.py`。修改共享头 `user/common/net-console.h` 后两个命令都要运行。提交时保留生成的 core.inc，构建镜像时由 fasm2 汇编。

## Tracert

`python3 tests/stage2-desktop/check-tracert.py --bin-dir build/fasm2` 从 Run 启动 Tracert。本地对端核对 DNS、UDP 校验和与递增的 TTL，依次发送不匹配的 ICMP 引用、TTL 耗尽回包和目标端口不可达回包。用例检查静默一跳后的继续探测、两条 PTR 名称和成功退出。

## MPU-401 与 MIDI TEST

`python3 tests/stage2-desktop/check-mpu401.py --bin-dir build/fasm2` 启动一个 QEMU UEFI 寄存器夹具，检查探测、UART 模式复位重试、音符与静音控制字节、进程独占、忙等待超时和端口释放。普通桌面用例启动 MIDI TEST、点击播放，并核对没有 MPU-401 时的提示和退出行为。

## KolDbg 与受控子进程

在项目根目录运行以下专项。前两项在单核和四核下核对初始用户入口、等待系统调用时的寄存器、跨页读取、栈尾短读，以及无权限、已脱离和运行状态下的拒绝行为。

```sh
python3 tests/stage2-desktop/check-suspended.py --cpus 1 --bin-dir build/fasm2
python3 tests/stage2-desktop/check-suspended.py --cpus 4 --bin-dir build/fasm2
python3 tests/stage2-desktop/check-koldbg.py --bin-dir build/fasm2
```

受控进程探针覆盖首次进入用户态前修改寄存器、RIP 和 RSP 的页面权限、RFLAGS 特权位保护、等待中的系统调用拒绝写入及取消跟踪。还检查单步后的 RIP 和 TF、非法步数、无效线程槽及跨进程权限。KolDbg 界面用例用一段固定指令检查 `s 2`、F7 跨系统调用、下一条 NOP、子寄存器赋值、F8 跨函数调用、连续步过 LOOP、运行到地址和恢复执行，还检查加载符号、寄存器表达式、暂停目标的内存翻页和指令显示。桌面图标用例还验证双击 DEBUG 启动 MTDBG，并从 Development 菜单启动 KolDbg。

MTDBG 的宿主机测试加载 70,000 个符号，模拟内存分配失败并确认原符号表仍可用。分段 K64APP01 样本覆盖 9 MiB 文件、256 MiB BSS 边界和异常程序头。KolDbg 的客机测试载入 20,001 个符号，检查换表失败后的寄存器和符号查询。分段样本在 `0x400000031` 命中断点，分别检查暂停时的内存和退出后从文件还原的初值及零填充区。

MTDBG 的宿主机测试填满两页命令历史，模拟下一页分配失败，再跨页回到最早的记录并检查草稿光标。KolDbg 在 QEMU 中输入部分命令，按 ↑ 调出上一条，再按 ↓ 恢复、补全并执行。

KolDbg 从暂停的子进程进入帮助测试，检查三个分组、带多行用法的命令、未知主题和 Shift+PgUp/PgDn 日志翻页。随后在同一会话中用 PgUp/PgDn 翻看内存，验证两套操作互不干扰。

多地址跟踪覆盖 256 个执行断点加一个临时地址，检查空列表、超限、跨入未映射页的请求、不可执行的末项、提交后改写父进程缓冲和指令数上限。KolDbg 用例检查断点标记、重复命令、批量启停、非法编号整批拒绝、跨系统调用命中、循环重复命中及重载清理。

## XD Pascal 编译器

运行 `python3 -B tools/gen-ktcc.py --check`，对照 32 位仓库的 `projects2025`，逐字节检查全部 18 份 Pascal 示例、配套 PNG、两个单元及四份未改动的编译器源码，再验证原生输出、语法诊断和错误时的文件保护。客机测试使用 fasm2 生成的 XDPK，从镜像清单读取这些示例，编译并启动原生可执行文件。

```sh
python3 -B tests/stage2-desktop/check-xdpk.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-arrays.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-files.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-gui.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-pascal.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-cross.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-native.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-native-abi.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-native-crt.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-files.py --native --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-gui.py --native --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-arrays.py --native --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-methods.py --native --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-units.py --native --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-libimg.py --native --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-dialogs.py --native --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-tinygl.py --native --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-2026.py --native --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-2026.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-crt.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-units.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-methods.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-dialogs.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-libimg.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-xdpk-tinygl.py --bin-dir build/fasm2
```

用 `python3 -B tests/stage2-desktop/check-packaged-desktop.py build/check-pascal --bin-dir build/fasm2 --pascal` 直接启动成品盘。测试在随盘目录中调用 X64.KEX，编译并执行 INI_file_Read 和 SpiralMat，核对系统设置中的鼠标速度与螺旋矩阵的一行。QEMU 使用快照，生成的 KEX 不写回发布镜像。

原生自举用例只安装 Run、TERM、X64.KEX、单元、启动模板和源码。连续两次编译 XDPK.PAS，核对两个产物和随盘编译器的全部字节。用最后一代编译器生成并运行控制台程序，检查错误输入不会覆盖已有程序。宿主生成器还对照原版 `projects2026` 的 11 个文件，分别按默认模式和 `-nosmart` 编译。客机的 2026 用例检查每个窗口的图像及退出，另对 XDRUSH 检查按键按下和松开、暂停、恢复和提示音。

`native-abi` 用 fasm2 构建 K64LIB02 模块，核对混合传参中 9 个普通参数和 10 个浮点参数的值、5 个溢出栈槽、16 字节栈对齐、指针、var 回写、返回值、同步回调及 Pascal 的直接与间接调用。`native-crt` 验证原版两个 CRT 程序、颜色、光标、扩展键和缓冲输入。带 `--native` 的测试使用原生 Pascal 编译器及对应单元和库。默认版本继续验证原有 XDPK 前端。`check-spedump-pascal.py` 使用两条编译路径测试同一源码。

生成器对比七个原生 Pascal 库单元与上游的 136 项公开声明和常量。原生后端在宿主编译 18 个 2025 示例、11 个 2026 示例与 SPEDump。另测 12 个非法输入和旧版启动模板，验证失败时保留原输出。`native-abi` 让外部模块在回调前改写 R12 到 R15，验证 Pascal 全局变量可访问且模块寄存器已恢复。`units --native` 测试内存和导入回调、嵌套 INI 枚举、配置写回、DNS 成功和失败应答，以及异步请求的取消与重试。用 `python3 -B user/xdpk/img/build.py --check` 核对图像库的 C 源码与生成文件。

第一组检查终端、参数、输入编辑、调试映射和未使用过程的裁剪。第二组检查矩阵、排序回调、字符串、读入数字和运行时越界退出。第三组检查窗口外观、键盘事件、客户区坐标与鼠标三键。第四组检查源文件单元、私有符号、循环依赖、嵌套过程、指针、集合、变体记录和二进制文件。第五组在客机编译六份 Pascal 编译器源码，运行生成的 64 位交叉编译器，再检查它输出的 32 位 Hello 程序头和字符串。测试未执行该 32 位程序。第六组检查 CRT 光标、按键、清行和 15 色函数图。第七组检查 INI 读写、快捷键及隔离网络中的 IPv4 地址解析、异步取消和域名不存在的返回值。

| 客机测试 | 验证内容 |
| --- | --- |
| `arrays` | 上下界越界退出 201、开放数组长度转发。原生路径另测分组参数、嵌套和间接调用、值参数副本、C 调用的显式长度及跨 256 字节的重叠移动 |
| `methods` | 同名方法、接口签名、接收者只求值一次、修改原对象。用原版 raytracer 每像素采样一次，检查 640×480 PPM、天空和球体颜色 |
| `dialogs` | 扩展名过滤、目录选择、取消、颜色回传和重绘 |
| `libimg` | 原始 4 位索引 PNG、调色板、格式转换、裁剪、编码和 30,000 个双线性插值像素。另测 GIF 交错扫描、透明、帧处置、延时、超过 256 色时转 24 位及链表释放。PNM 覆盖 P1 至 P6、16 位大端采样、注释、行尾补位、二进制和 ASCII 往返及截断输入 |
| `tinygl` | 透视投影、颜色插值、持续旋转、缓冲区重建、客户区偏移、深度遮挡、二次曲面方向和纹理 |
| `files` | 文件属性、偏移和短读、文本输入、读写错误、目录枚举和当前目录 |

详见 [XDPK 运行说明](../user/xdpk/README.md)。

运行 `python3 -B tests/stage2-desktop/check-ventoy-image.py` 验证标准盘。测试核对 SHA-256、EFI 和内核文件、内嵌 RAM 盘、展开目录后的所有清单文件及程序导入表。开发时加 `--ramdisk build/fs-v1/disk-desktop.img` 可直接核对桌面文件和导入表，跳过外层封装检查。

## 录音电平

`python3 -B tests/stage2-desktop/check-reclevel.py --bin-dir build/fasm2` 在 QEMU 中使用静音输入。测试从运行窗口启动安装版 RECLEVEL，分别覆盖麦克风、线路输入和纯输出设备。麦克风用例还在客机内用 KTCC 重新编译随盘 C 源码。测试检查增益回读、声道顺序、采样帧数、静音峰值和错误返回。真实输入电平需另做[实机测试](NEC8-AUDIO.md)。

## Clink 静态库选择

开发内核和应用可用后，运行以下检查。最后一项使用原版 SDK 声音库和 LLVM 工具。原版仓库放在同级 `kolibrios` 目录时可直接运行，也可将 `K64_KTCC_REFERENCE` 指向原版 `programs/develop/ktcc`。

```sh
python3 -B tests/stage2-desktop/check-clink.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-clink-i386.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-clink-archive.py --bin-dir build/fasm2 --require-upstream --require-llvm
```

归档用例检查无索引、GNU、Windows 和 BSD/Darwin 格式，以及循环依赖、长名称、重名定义和错误保护。用 LLD 比较库内按需选取与直接提供对象文件时的代码及重定位。未安装原版源码时，去掉 `--require-upstream` 可使用替代样本。

## KTCC 客机自举

运行 `python3 -B tests/stage2-desktop/check-ktcc-bootstrap.py --bin-dir build/fasm2`。测试盘只预装 TCC、Run、TERM、源码和所需 SDK 文件。用随盘 TCC 编译第一代，再用第一代重新编译相同源码，逐字节比较两代程序。第二代负责构建 C 示例、XD Pascal 和 C-- 编译器。用新编译器构建并运行原版 Hello.pas 和 Base64 示例，检查输出。另检查编译失败是否保留上次产物。

`python3 -B tests/stage2-desktop/check-ktcc-union-init.py --bin-dir build/fasm2` 在客机用 KTCC 编译和执行包含多个匿名联合体的 C 程序。分别使用内嵌运行库和独立 libc.a，验证按顺序及按字段名初始化、多层嵌套、位域、静态和自动对象。初始化值过多的用例必须编译失败。

## KTCC 分离编译、静态库、共享库和 C 接口

开发测试使用 `./build_fasm2.sh --no-image` 生成内核、应用和桌面 RAM 盘。以下专项已加入 qemu-desktop 分组，分别用独立 FAT32 盘启动双核 QEMU。若宿主无法绑定 Unix socket，使用 `export K64_QEMU_MONITOR_PIPE=1` 可让使用 `tools/run-qemu-debug.py` 的桌面会话通过命名管道发送 HMP 命令。启动程序和检查程序需使用相同的环境变量，每个虚拟机使用独立的工件目录。

```sh
python3 -B tools/gen-ktcc.py --check
python3 -B tools/gen-ktcc-defs.py --check
python3 -B tests/stage2-desktop/check-packaged-desktop.py build/ktcc-packaged --bin-dir build/fasm2 --ramdisk build/fs-v1/disk-desktop.img --ktcc-module
python3 -B drivers/audio/generate.py --check
python3 -B tests/stage2-desktop/check-ktcc-sound.py --device hda --bin-dir build/fasm2
for test in alignas atomic stdatomic simd mixed varargs cli run options stdio tcclib libc object import shared clayer-libs con-gets2 con-input stat descriptors ini dialog boxlib tree menubar filebrowser tooltip ted ted-syntax ted-ui libimg img-scale tmpdisk samples socket sdl sound sdl-audio buf2d inputbox
do
    python3 -B "tests/stage2-desktop/check-ktcc-$test.py" --bin-dir build/fasm2 || exit 1
done
```

| 专项 | 验证内容 |
| --- | --- |
| alignas | 用 Clang 与 KTCC 双向传递高对齐结构体，对照 ELF64 节和对象地址，并用自举编译器验证局部变量、变长数组、重复声明及错误处理。 |
| atomic | GNU 通用原子操作用指针传入值和输出位置。核对 1、2、4、8 字节传送、结构体、联合体、比较失败回写、邻接保护值和参数单次求值。 |
| simd | 对照 fasm2 的 485 条指令，核对 XMM 绑定、读写共享、寄存器不足时的内存操作数和失败输出保护。用 Clang 独立编译 114 个 SIMD 接口，比较 128 组输入。KTCC 与 Clang 双向传递 16 字节向量，核对回调、结构体和联合体、寄存器耗尽、可变参数和自举前后对象。加 `--require-upstream` 后必须提供 Mesa 10.6.0 和 FFmpeg 2.8，覆盖原版 OpenCL 头中的 10 个向量类型、字节重排、光栅化掩码、无符号极值、流式复制和水平变换。 |
| stdatomic | 用 Clang 和 KTCC 编译同一组 C11 调用。检查浮点正负零、NaN 位模式、混合精度运算、比较交换与失败回写。两线程各更新单精度和双精度计数器 10,000 次，并核对整数、指针和锁。另在 KTCC 单测中用完整表达式验证整数原子对象与小数作加减法时的截断顺序。 |
| mixed | 混合整数和浮点字段、寄存器不足时的整对象栈传递、返回值及变参副本。 |
| varargs | 对照 Clang 与原版 MenuetLibC，验证寄存器保存区、栈参数和变参访问。 |
| options | 编译选项、字符符号、头文件选择、C99 扩展、GNU 汇编预处理、ELF COMMON 合并、无标准库入口及 10 个错误路径。 |
| run | 编译并前台运行 C 源码，传递空参数、含空格参数、长参数和字面量 @。验证键盘、退出码、-bench、警告选项及各类失败后的 FAT 簇和目录。 |
| tcclib | 执行随盘五个 TinyCC 示例，分别用隐式运行库和显式 -lc 检查分配式格式化、管道权限、双向流、模块作用域、引用计数、逐线程错误和重复卸载。 |
| stdio | 覆盖行缓冲、全缓冲、无缓冲、文件定位、刷新失败、流重定向、临时文件、退出回调及控制台输入。 |
| libc | 单独编译引用原版 libc.def 全部 175 个唯一导出名的翻译单元，链接后逐一检查地址，并运行字符串、路径和错误变量用例。 |
| object | 客机预处理 C、写依赖文件、分离编译、混合链接，拒绝截断的对象。编译运行 tiny_libmaker，检查归档符号索引、按需取出间接依赖、运行结果和出错后的文件保留。链接 fasm2 生成的原版 sprintf_test，核对混合参数的格式化输出。 |
| import | 链接 .def，核对 K64APP01 导入表、依赖文件、别名、序号零和八个模块的并存。测试函数指针、丢失的依赖及无效定义。 |
| shared | 用 -shared 生成带 Unicode 依赖的 K64LIB03 和 .def，核对内部指针重定位、静态初始化的外部数据指针、父子进程私有状态，以及失败时保留已有文件。再用原版 C 示例 defgen 从根目录模块重建另一份定义，独立链接并运行第二个客户端。 |
| clayer-libs | 先省略再指定 -lbox_lib、-limg，核对归档依赖、控件状态、BMP 和 PNM 像素及跨块 PNG 往返。第三个客户端同时调用对话框、INI、RasterWorks 和 MsgBox。第四个客户端用 -lconsole -lm -lc，检查控制字符回调、按键轮询和读取。 |
| con-gets2 | 对头文件内联和 -lconsole 两个版本发送真实按键。核对 Tab 补全、F1 帮助、上下键历史替换、跨行光标、长度上限、Esc 清空和回调提前结束。 |
| con-input | 对内联和静态库两条路径检查应用光标模式。C 客户端分段发送 CSI ? 1 h 和 CSI ? 1 l，核对方向键、Home、End 的 SS3 与 CSI 编码，以及编辑键、F 键、512 字节边界、标题和普通文件写入。只跟踪当前进程通过 KTCC 运行库送到终端的字节。 |
| stat | 用 TinyCC 自带的文件信息、目录和同一文件判断函数验证默认链接和显式 -lc 两条路径。检查 UTF-8 长文件名、属性、2038 年后的时间和错误码。 |
| descriptors | 验证原版 tcc_open、load_data、tcc_close 读取 ELF 对象，覆盖默认链接和显式 libc、64 位定位、截断、文件流共用、目录保护、管道与网络。加 `--require-upstream` 强制使用原版源码。缺少原版目录时使用 SDK 和等价的定位读取序列。 |
| dialog | 文件及颜色选择、取消、另存为、扩展名、目录选择、对话框复用。 |
| boxlib | 输入和全选、隐藏及恢复文本、滚轮、滚动条点击与拖动、进度条同步。 |
| ted | 在客机编译 C 编辑器，验证反向选区、跨行剪贴板、CP866、分组撤销与重做、保存后改写历史、大小写转换及搜索替换。宿主从 FAT32 逐字节核对 7 个输出，含空文件、跨块写入及两类 KPCK 分支还原。 |
| ted-syntax | 从桌面卷读取 9 份语法表并核对摘要。存在原版源码时同时解析 8251 条记录。客机验证词法边界、转义、词典和损坏文件恢复。 |
| ted-ui | 用 USB 鼠标键盘驱动编辑、拖选、滚动、覆盖及回调。按像素检查 ASM.SYN 的着色、F1 关键词和 CP866 说明。 |
| img-scale | 客机分别编译头文件内联版、静态库和共享模块调用程序。核对裁剪、整数倍、平铺、拉伸、四种等比适配、灰度、动画帧链接、延时、错误边界及预分配目标的完整性。 |
| libimg | 异常输入、像素格式转换、裁剪和边界。用独立 PNG 解码及缩放结果核对完整的 384×256 画面。 |
| tmpdisk | 两个客户端依次创建、访问和删除临时盘。核对服务版本、IOCTL 布局、容量边界、跨扇区读写、打开文件时的删除保护及槽位复用。 |
| samples | 客机在桌面盘副本上执行 build_all.sh，按样例目录核对 27 个不同程序的文件名、入口、分段长度、标志及 logo.png，等待 Eolite 窗口出现。 |
| socket | 无网卡环境分离编译 C 客户端，验证名称解析、内联汇编间接写入、128 轮双向 socketpair、UDP 和阻塞与非阻塞 TCP。 |
| sdl | 用 -lSDL 链接原版动画。另测按需链接、全屏恢复、键鼠、调色板、像素转换、裁剪及局部刷新。 |
| sound | 宿主逐帧检查 36 种 PCM、跨帧分包、流式回卷、队列满和退出回收。客机用 -lsound 编译，验证主音量持久化、跨进程隔离、环形信号和播放计时。对 AC97 和 HDA 录音核对定位、声道增益、重采样及两个进程叠加的帧数与幅值。 |
| sdl-audio | 客机分别用 -lSDL -lsound 和按需链接，检查 WAV、回调、锁、暂停、恢复和饱和混音。核对 AC97 录音中 24 kHz 大端双声道和 8 kHz 单声道脉冲的形状和间距。 |
| buf2d | 30 个原生二维导出、像素所有权、变换、透明混合、抖动及文字，逐像素比对 160×96 画面。 |
| inputbox | 七参数调用、重绘回调、编辑确认、取消恢复、UTF-8 截断、数值上下限及过短缓冲区。 |

HDA 用例将 QEMU WAV 定时器周期设为 1 毫秒，等测试脉冲播完再截屏核对终端。高负荷时可用 QEMU 的 `-trace enable=hda_audio*` 观察 `hda_audio_overrun`。AC97 与 HDA 的录音断言使用相同的帧数、增益和插值要求。

object 还从默认库目录链接 -lgb，核对依赖文件和八个绘图函数。ktcc-format 用 -lshell 和 -ltcc1 验证控制台交互以及高位为 1 的无符号 64 位整数与浮点数的转换。

object 用 `ktcc-headers.c` 测试 setjmp/longjmp 的嵌套、重复跳转、零值和负值，检查自动载入的 setjmp.o、语法错误后已有文件的保护、LP64 整数格式、浮点极值及非数。生成器在宿主只编译此用例，在客机运行后核对结果。

以下两项在 qemu-network 分组运行，不访问公网。network 使用隔离的以太网对端，检查 -lnetwork、DNS、HTTP 及 WHOIS 转介与报告。http 使用 QEMU 用户网络连接宿主回环 HTTP 服务，检查 GET、HEAD、分次发送 POST、二进制分块、两种流式缓冲及非法响应头。

```sh
python3 -B tests/stage2-desktop/check-ktcc-network.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-http.py --bin-dir build/fasm2
```

## 线程通信与 Thread Info

`python3 -B tests/stage2-desktop/check-ktcc-msgbox.py --bin-dir build/fasm2` 在客机直接编译原版 `libc.obj/samples/clayer/msgbox.c`，检查 main 返回后对话框仍可用。另用两个 C 编译单元验证回调数组中间的空槽、重设记录、取消和重用。CI 读取固定提交中的原版文件。独立检出时使用随盘示例。

`python3 -B tests/stage2-desktop/check-ktcc-boxlib-original.py --bin-dir build/fasm2` 在客机直接编译原版 `libc.obj/samples/clayer/boxlib.c`。检查复选框的两个打包坐标、编辑框的指针布局、首次调用自动加载、模块缺失后重试和关闭后重载。另操作原版窗口，验证输入、焦点、重复显示、滚动条和进度条。

`python3 -B tests/stage2-desktop/check-ktcc-clayer.py --bin-dir build/fasm2` 在双核 QEMU 内编译 MsgBox、RasterWorks 原版 C 示例及回调测试。依次点击确认、切换按钮、按回车、重开后取消，检查回调结果及正负行偏移的调色板位图。比较客机编译版与预编译版的完整 768×256 画布。两者共享同一字体库，字形和样式另由 `check-rasterworks.py` 验证。需要 RUN、TERM、TCC、RASTERWORKS 和两个图形库 MSGBOX.K64、RASTERWORKS.K64。

`python3 -B tests/stage2-desktop/check-ktcc-thread.py --bin-dir build/fasm2` 启动双核 QEMU，在临时 FAT32 盘内用 KTCC 编译七个原版 C 示例和三个专项用例。pipe.c 和 consoleio.c 检查线程间通信和终端颜色。ktcc-pipe.c 循环 32 次检查短写、环回、方向错误、重复关闭和断管。检查正常返回、exit 逆序执行及回调内新注册、NDEBUG 禁止求值、断言失败信息与退出状态。终端检查 futex 等待和唤醒、15 个写线程完成计数、自定义栈边界与退出复用。桌面检查对同一程序的多个窗口分别定位标题，点击按钮创建第三层线程，先关闭主窗口，再由子窗口继续创建并关闭线程。需要已组装的内核、RUN、TERM 和 KTCC。此项纳入 qemu-desktop 分组。

- `check-thread-shm.py --bin-dir build/fasm2 --cpus 4` 验证重复打开和关闭、工作线程退出与外部强制终止时的引用回收。CI 另跑单核。
- `check-tinfo.py --bin-dir build/fasm2 --cpus 4` 增加全局应用线程槽、空槽、旧 TID、跨页错误和按槽查看的界面检查。

- `check-native.py` 的 `exception-probe.inc` 覆盖不可用的处理入口和备用栈、重复非法指令、重新启用、页故障恢复及未捕获时的退出。单核和四核分别覆盖引导处理器和应用处理器上的异常路径。
- `python3 tests/stage2-desktop/check-ipc.py --bin-dir build/fasm2` 在 QEMU 打开两个 IPC 窗口，检查双向消息、POP 和接收进程退出。
- `python3 tests/stage2-desktop/check-libipc.py --bin-dir build/fasm2` 通过 Clang 和 fasm2 编译 C 客户端，在四核 QEMU 中验证连续不对齐消息、锁冲突、损坏长度、最大消息和线程唤醒。

- `check-native.py` 中的 `large-ipc-probe.inc` 让非页对齐的 64 KiB 接收区跨越 17 页，检查跨进程填满、溢出、自发重叠消息、注销和失败时保留原队列。子进程使用 `PROCESS_IPC_JOIN` 获取同一程序的父线程 TID，再以 `IPC_JOIN_EXTERNAL` 注册自己的独立队列。
- 同一探针的 `signal-probe.inc` 检查线程信号队列填满和回绕、跨页、无效接收地址、超时、跨进程唤醒及发送者退出。

`python3 tests/stage2-desktop/check-tinfo.py --bin-dir build/fasm2` 默认在双核 QEMU 中运行。原版 `/sys/tinfo` 默认显示调用线程，`/sys/tinfo 1` 查看第一个全局线程槽。检查器还会读取空槽、无效参数提示、闪烁指示点以及连续两次 CPU 计数。扩展版 `tinfo` 保留 PID、TID、线程索引和 `s 槽号` 参数。

IPC 测试检查 32 位事件掩码、高位等待事件快照、新旧邮箱同时就绪、独立读取、重复注册、未读消息随线程退出清理和旧 TID 失效。原生探针核对调用者快照、参数和写入范围校验、同进程工作线程的等待状态与调度计数，并通过返回的 TID 再次查询同一线程。桌面用例从 Run 启动 `tinfo`，检查窗口状态及目标不存在时的反馈。可用 `--cpus 1` 验证单核调度。

## 窗口层级与控制

`python3 tests/stage2-desktop/check-window-control.py --bin-dir build/fasm2` 在双核 QEMU 中通过两个重叠的原生窗口验证四档层级、同层激活顺序、按 PID 和 TID 最小化与还原、焦点查询、取消激活、批量最小化和驻留窗口例外、Thread Info 层级顺序及无效参数。测试检查卷起后的标题栏高度和零客户区高度，以及展开后的画面。置顶窗口覆盖在最大化的焦点窗口上时，还会核对鼠标命中和键盘焦点。任务栏用例覆盖上下停靠、窄面板正反向 Alt+Tab 跟随翻页、末页关闭回退、右键菜单和后台窗口恢复。

`python3 tests/stage2-desktop/check-thread.py --bin-dir build/fasm2` 在双核 QEMU 中运行 THREAD，按原版字体和位置核对 16 个重叠窗口，验证辅助窗槽用尽后仍可启动第二个进程、创建上限、逆序关闭、重新启动、主窗先关和最后一个工作窗退出。`check-native.py` 另从系统调用层检查线程容量及退出后复用。

`check-native.py` 的内存探针还覆盖 10.60 按页释放，检查舍入和越界、重复释放、IPC 接收区撤销、带空洞搬迁、用户读写和系统调用首次访问时的清零、私有内存计数、线程栈保护及退出回收。

`python3 tests/stage2-desktop/check-taskbar-paths.py --bin-dir build/fasm2` 在双核 QEMU 的顶部和底部任务栏下检查自定义快捷键、UTF-8 长路径、菜单几何参数和直接截图参数。顶部用例通过 @TASKBAR 恢复超过 4 KiB 的原版路径 INI，并逐字节核对原生设置未被覆盖。

`python3 tests/stage2-desktop/check-clip-examples.py --bin-dir build/fasm2` 启动 CLIP_PUT 和 CLIP_GET，检查跨进程文本读写、删除、空历史、编码识别和长内容截断。

同一用例覆盖顶部和底部任务栏菜单、取消、最小化和恢复，也会按标题定位同一进程的两个任务栏按钮，分别点击以选中、最小化和恢复窗口，再通过 Alt+Tab 切换线程窗口，核对键盘焦点、活动 TID、子窗关闭和窗口槽复用。打开三个辅助窗后让工作线程触发未处理异常，检查进程回收、父进程数据和焦点恢复。

## 非矩形窗口

`python3 tests/stage2-desktop/check-window-shape.py --bin-dir build/fasm2` 在双核 QEMU 中检查普通和最大化的遮罩窗口。原生探针验证标题栏和客户区透明像素、透过遮罩命中下层 PID 和接收点击、重复上传时拒绝错误地址、遮罩比例和遮罩值，以及清除后恢复矩形。

## System Monitor

磁盘面板测试同时挂载 EXT4 和带分段位图的 exFAT 外部卷，检查两者的容量行以及系统盘的容量行。

`python3 tests/stage2-desktop/check-sysmon.py --bin-dir build/fasm2` 在双核 QEMU 中从 System Panel 打开监控器，检查窗口拖动缩放、重新打开后从 APP.INI 恢复布局、空闲周期和系统盘容量、传感器面板切换、进程行右键打开 Thread Info、内存数字分组和排序、按 PID 保留选择及鼠标取消终止。原生探针比较整机、进程和线程调度计数，并验证 FAT32 分批扫描期间写文件、删除文件和临时盘重建后的空闲量。

## Console Board

`python3 tests/stage2-desktop/check-dbgboard.py --bin-dir build/fasm2` 验证桌面和 System Panel 的入口、三种消息视图、应用消息颜色及 F2 打开 CEdit。探针将警告分两次写入，测试从宿主读回 FAT32 日志，核对旧内容是否保留、消息是否完整，并确认消息在单次运行内只追加一次。

## Hot Angles

`python3 tests/stage2-desktop/check-hot-angles.py --bin-dir build/fasm2` 从原版 `HA.CFG` 首次导入热角，核对带空格的路径和含竖线的参数。再从 System Panel 配置热角，检查指针进入角落只启动一次、离开后重新触发，以及按住 Shift 才触发。用例从 FAT32 读回配置，重新启动 QEMU，验证禁用的手势方向和带参数启动 Tinypad。

## Video Mode

`python3 tests/stage2-desktop/check-vmode.py --bin-dir build/fasm2` 从 System Panel 打开面板，实际改变 VirtIO GPU 的输出尺寸，验证确认、取消、超时恢复及手动模式下的宿主尺寸事件。用例通过私有 RFB 套接字请求尺寸，也检查宽屏黑边与 UEFI GOP 的当前模式显示。

在 Video Mode 按 F6，逻辑桌面会跟随当前有效输出范围。再次按 F6 恢复默认尺寸。VirtIO 物理模式预览期间暂缓调整逻辑桌面。普通窗口最大化按逻辑工作区重排，全屏应用结束后恢复桌面。

`python3 tests/stage2-desktop/check-native-desktop.py --bin-dir build/fasm2` 在 256 MiB 内存的 GOP 和 VirtIO 来宾内核中验证原生尺寸。GOP 通过 EDID 夹具请求 3840×2160。VirtIO 通过私有 RFB 改变输出尺寸。用例读取应用显示的逻辑宽高，按像素检查最大化和还原、右侧的 System Panel 快捷方式与底部菜单。另用 128 MiB 来宾检查内存不足后的恢复。

### 大尺寸应用窗口与原生全屏

构建桌面后在仓库根目录执行以下命令。测试在临时 FAT32 镜像中加入探针、四色 PNG 和 AVI，使用双核、256 MiB 的 QEMU 来宾。

```sh
python3 tests/stage2-desktop/check-large-window.py --bin-dir build/fasm2
```

探针在 1920×1080 桌面申请 1800×960 客户区，检查四边绘制、越界拒绝、缩放遮罩、切换桌面尺寸后的裁剪与还原。缩至小窗口后读取空闲物理内存，确认原缓冲区已释放，再次扩大时检查旧内容已清空。

随后切换至 1367×793，按 F11 检查 KIV 与 zSea 的正向和垂直翻转画面，按回车检查 Fplay 视频。采样覆盖黑边和末行，按 Esc 后检查全屏画面消失。

### CropFlat

在 Run 输入 `cropflat XS800 YS480`，输出范围限制到屏幕左上角 800×480。Fit 模式将桌面按比例缩放到 640×480，两侧各留 80 像素。只输入 `cropflat XS1280` 时保留原高度限制。运行 `cropflat auto` 或在 Video Mode 按 F4 清除限制。当前限制只对本次启动有效。这条命令保留当前逻辑尺寸。

要改变应用可见的桌面尺寸，在 Run 输入 `cropflat logical XS800 YS480`。宽度支持 800 至 4096，高度支持 480 至 3072。省略的轴保持原值，任意一轴越界时两个值都不变。`cropflat logical auto` 恢复 1024×768。在 Video Mode 按 F5 或点击 Desktop 按钮可以依次切换 800×600、800×480、1024×768。物理输出范围仍由 F4 单独清除。

`python3 tests/stage2-desktop/check-cropflat.py --bin-dir build/fasm2` 在 VirtIO 和 GOP 上检查输出四边、单轴更改、超出物理尺寸时整体拒绝、USB 数位板定位、Video Mode 的有效区域及恢复。VirtIO 用例通过 RFB 缩小和放大宿主窗口，GOP 用例切换 Fit、Fill 和 Safe Area。两条路径还检查 800×480 的开始菜单点击、DispTest 全屏退出、奇数宽度及逻辑尺寸恢复。

## 共享图标

`python3 tests/stage2-desktop/check-reshare-sheets.py --bin-dir build/fasm2` 先从 /SYS 读取自定义的两个 RGBA 图集，再以尾部 CRC 错误和等字节数错误尺寸验证两种回退。客机分别用名称和整数键打开同一映射，逐字节检查透明度。保持读取端打开，改变系统工作区两种配色并发出刷新事件，复核 ICONS18W 的全部内容。

## Docky

`python3 tests/stage2-desktop/check-dock.py --bin-dir build/fasm2` 从默认启动项导入原版 DOCKY.INI，再从 System Panel 配置停靠条，验证 F4 切换分隔线、横竖方向的分隔位置、四边定位、自动隐藏、满边显示和鼠标提示。用例新增一个带参数的快捷方式，读回 FAT32 配置，重启后从停靠条点击打开 Tinypad 文档。

### DeskCfg

`python3 tests/stage2-desktop/check-deskcfg.py --bin-dir build/fasm2` 通过 `/deskcfg` 及应用名启动程序，检查停用时保存位置和满边模式、重启后仍保持停用、恢复所选停靠边及运行中切换位置。宿主比较配置记录并核对快捷方式字节保持一致。

## 任务栏

`python3 tests/stage2-desktop/check-panel-menu-paths.py --bin-dir build/fasm2` 从保存的禁用状态启动，在原路径运行 @TASKBAR 重载配置。顶部和底部各验证一次 @MENU，包括键盘开关、鼠标点击、程序不存在后重试、通过 @OPEN 将文档交给关联程序。测试程序记录收到的工作区坐标、路径及参数，关机后比较原来的配置文件。

`python3 tests/stage2-desktop/check-taskbar.py --bin-dir build/fasm2` 通过 Panels 把任务栏移到顶部并增高，检查菜单方向和点击启动、重新定位的快捷方式、最大化窗口边界，以及重启恢复、F5 重载 INI 后原生设置保持不变和隐藏任务栏后的 Ctrl+Esc。

`python3 tests/stage2-desktop/check-taskbar-tray.py --bin-dir build/fasm2` 在双核 QEMU 中从 Panels 设置启动布局和 CPU 仪表，检查托盘点击、键盘切换、CEdit 保存的 CP866 字节及重启恢复。用例还启动两个原生工作线程，检查仪表在空闲、忙碌和恢复空闲时的变化，并点击仪表打开 Ghost Monitor。另用自定义 TASKBAR.INI 验证仪表启动 System Monitor、时钟启动 Ghost Monitor，以及非法尺寸和开关值回退。

同一用例也从修改过的 `LANG.INI` 和 `KEYMAP.KEY` 启动，检查三布局轮换、双 Shift、Ctrl+Shift+S 保留当前布局、禁用和重分配 Alt 数字键、自定义字符写入 FAT32，以及原生任务栏配置的启动布局优先级。

## 原生键盘映射

`python3 tests/stage2-desktop/check-keyboard-map.py --bin-dir build/fasm2` 在双核 QEMU 中运行原生探针，检查三张 128 字节键盘表、拒绝无效地址和表号、替换保留扫描码、输出零字节、左右 Alt、Shift、Caps Lock、Ctrl 及切换布局后恢复。默认通过 xHCI 传送输入。

键盘探针第 5 阶段等待德语布局的分号键入队，再切换到俄语布局读取，检查得到 ö 和原始扫描码。下一次按 A 应得到 ф。随后分别用 Shift、右 Ctrl、左 Win、右 Win 和无修饰键按 F6，检查入队快照。第 6 阶段发布带终止符的 CP866 文本，检查 UTF-8 转换结果为 Жё。KFM 桌面用例另查名称编辑框的 Ctrl+X、Ctrl+A 和 Ctrl+V，通过 FAT32 实际目录验证最终文件名。

## 输入诊断工具

`python3 tests/stage2-desktop/check-input-tools.py --bin-dir build/fasm2` 从桌面 FAT32 镜像启动 Keyboard ASCII codes 和 MouseState，检查前台窗口滚轮累计值，核对 Shift、CP866、扩展键和 Esc 的读数，以及各鼠标键分别或同时按下时的掩码与高亮。

`python3 tests/stage2-desktop/check-usb-pointer-reports.py --bin-dir build/fasm2` 使用关闭 i8042 的 xHCI 夹具，把鼠标的运动、按键及双轴滚轮分到三个报告 ID。用例核对第 32 键、侧键保持、横滚和竖滚的方向、窗口内坐标及按住按键拔出设备后的状态清除。

## Tinypad 长行滚动

`python3 tests/stage2-desktop/check-tinypad-scroll.py --bin-dir build/fasm2` 在双核 QEMU 中打开长行文本，检查双轴滚轮、标签页视口恢复、光标定位和滚动条。用例在横滚后点击文本并插入字符，再核对 FAT32 中保存的字节。QEMU 的普通 USB 鼠标只提供一根滚轮轴。该用例复用 USB 指针测试的独立内核，将滚轮数据分别放入 Wheel 和 AC Pan 字段，经 HID 解码、窗口事件和编辑器处理后逐像素核对。

同一用例还检查右 Ctrl 加滚轮和键盘快捷键缩放，逐像素核对两倍字形与行距，并点击放大后的文字检查光标落点。

用例另从一个短文档验证按词移动、按词选择、覆盖模式、删除当前行和插入源码分隔线，再读回保存的 FAT32 文件。

编码用例用键盘和鼠标遍历 F7 菜单的六个方向，每次另存后对照 Python 编码结果。另检查跨标签粘贴、重新指定 KOI8-R 打开、无法转换的制表符号保留原文，以及 Windows-1251 扩展字母在原尺寸和两倍缩放时的像素。

## Period 元素周期表

`python3 tests/stage2-desktop/check-period.py --bin-dir build/fasm2` 从原版路径启动 Period，核对所选元素的序号、俄文名称、英文名称和原子质量。用例覆盖主表、镧系、锕系、118 号、空白格及 Esc 关闭。

## 分区内改名与路径编码

`check-path-encoding.py` 还覆盖显式编码的整文件载入、打开、定位、读取和目录枚举，对比两种文件状态接口的 64 字节输出，并检查无效标志和坏路径。

`python3 tests/stage2-desktop/check-rename-local.py --bin-dir build/fasm2` 使用单独的 FAT32 数据盘，检查相对源目录改名、分区内移动、长文件名、越界和目标冲突。路径编码专项 `check-path-encoding.py` 还检查显式编码与首字节标签冲突、双路径改名及目录名称编码。

## FAT32 调整文件长度与按偏移写入

`python3 tests/stage2-desktop/check-rewrite-file.py --bin-dir build/fasm2` 在独立的 FAT32 数据盘验证新建、截断、满盘复用已有簇及短写计数，并读回两份 FAT 比对。检查无效缓冲区、目录、只读文件和打开句柄受到保护。

`python3 tests/stage2-desktop/check-resize-file.py --bin-dir build/fasm2` 在双核 QEMU 中运行原生探针，验证同簇和跨簇调整、缩到空文件、前缀数据和扩展零填充、长文件名、打开句柄和只读保护。用例填满独立的 VirtIO 数据盘，检查部分扩展的实际长度、释放簇后的再分配和两份 FAT 一致性。

同一用例还验证按偏移覆盖、跨扇区写入、越过文件尾的零填充、无效指针和越界拒绝、零字节更新时间，以及磁盘写满时的实际写入量。

## 桌面全局快捷键

`python3 tests/stage2-desktop/check-classic-hotkeys.py --bin-dir build/fasm2` 通过 QMP 保持 Alt 按下，核对橙色任务栏预选和松开 Alt 才提交的窗口焦点。用例还检查主菜单、Run、最小化、关闭窗口和关机对话框，从 FAT32 读回直接截图的 PNG，并用数字键盘移动光标、点击任务栏及切换 NumLock。默认通过 xHCI 传送输入。

## Open 和 Beep

`python3 tests/stage2-desktop/check-open-beep.py --bin-dir build/fasm2` 从 Run 启动两个工具。用例打开带空格的文件，验证关联候选回退、强制选择程序、打开目录和直接启动原生程序。QEMU 录制 PC 扬声器音频并核对 Beep 的音高和重复播放。

## SearchAP 附加软件卷

`python3 tests/stage2-desktop/check-searchap.py --bin-dir build/fasm2` 并行启动两个 QEMU 来宾。用例分别检查启动时发现和首次扫描后插盘的重试。另验证 `/k` 与 `/kolibrios` 指向同一目录、拔盘使别名失效、替换盘复用卷号后仍需重新绑定，以及用原生设备路径显式选择目录。用同名目录代替 `kolibri.lbl` 会被扫描跳过。

## Autorun 启动列表

`python3 tests/stage2-desktop/check-autorun.py --bin-dir build/fasm2` 分别从原版目录和原生目录启动可写 FAT32 卷。探针核对启动顺序、负延时等待退出、正延时、带引号的 UTF-8 长路径、4095 字节参数、无效行和 BOARD 记录。两种布局都通过 System Panel 打开 CEdit 核对文件名。原版目录用例还验证超过 64 KiB 的列表和两次启动 @RESHARE 后的图标像素。另用 `check-syspanel.py` 验证 Autorun 入口在 CEdit 中打开正确的文件。

## QEMU 现代 VirtIO 网卡

`check-network.py` 默认添加传统 VirtIO 网卡。添加 `--nic virtio-net-pci-non-transitional` 可测试现代 PCI MMIO 接口。CI 在现代设备上运行 `--config` 和 `--dhcp`，检查 ARP、IPv4 校验和、近 MTU 双向帧、DNS、TFTP、静态网关和 DHCP。手动启动桌面时，`tools/run-qemu-debug.py --desktop --network` 使用现代设备。

使用默认网卡运行 `check-network.py /tmp/k64-ipv4 --bin-dir build/fasm2 --config` 会先检查可变 IHL、完整首部校验和、跨分片选项、非法长度、源路由拒绝和重组超过上限后相同 ID 的复用，再交错发送多组 IPv4 分片，检查乱序、缺片、重叠、非法标志、头部校验和、超时和 1500 字节边界，再由 DNS 应用解析倒序送达的分片应答。超时用例会等待 17 秒。

## RTL8139 OEM 网卡

`python3 tests/stage2-desktop/check-rtl8139-legacy.py --bin-dir build/fasm2` 将 QEMU 网卡分别以 RTL8138 和 D-Link OEM 的 PCI ID 枚举。夹具核对两代芯片的唤醒寄存器值，随后使用 QEMU 的传统 DMA 引擎检查 ARP、ICMP、近 MTU 收发和收发环回卷。Network status 用例核对驱动名称、载波断开和恢复。物理板卡的唤醒时序仍需实机验证。

## Intel 和 Realtek 的 MSI 与 INTx 收发

```sh
INCLUDE=../fasm2/include python3 tests/stage2-desktop/check-pci-intx.py \
    ../fasm2/build/fasm2-bootstrap/fasmg-macos-x64
```

CI 的 `pci-intx-native` 执行平台路由和网卡中断处理代码，模拟配置寄存器、I/O APIC 间接窗口及 Intel、Realtek 网卡状态。覆盖 MSI 的两种地址宽度、按向量屏蔽、写入失败后的逐项恢复以及 INTx 回退。检查 MSI/MSI-X 互斥、保留引脚与占用检测、读回失败恢复、未认领线路回退以及处理期间再次收包。此测试不能验证物理中断交付。运行系统中可通过 PCIDEV 按 F3 查看网卡的 GSI，产生网络流量后按 F5 重扫，检查 `armed` 是否变为 `seen`。没有这两个标记时网卡仍可走轮询路径。

CI 的 `intel-82574` 使用下面的命令。网络检查器在 ARP、ICMP 和多帧收发后启动 PCIDEV，使用 F3 和 F2 导出 `/PCIRES.TXT`。要求 `8086:10D3` 所在 BDF 的 MSI 能力行使用单向量且出现 `seen`。仅有 `armed` 或其他设备收到中断均会失败。此检查需要包含新版内核和 PCIDEV 的桌面构建。

```sh
python3 tests/stage2-desktop/check-network.py /tmp/k64-82574 \
    --bin-dir build/fasm2 --nic e1000e --config --require-msi
```

CI 的 `intel-82576` 同样检查导出的报告。要求同一 `8086:10C9` 的 MSI-X 行同时出现 `RX` 和 `TX`。链路变化单独记为 `link`，固定链路场景不要求触发。宿主机的 `pci-intx-native` 另行模拟 BAR3、三个表项、事件确认、恢复与回退。

```sh
python3 tests/stage2-desktop/check-network.py /tmp/k64-82576 \
    --bin-dir build/fasm2 --nic igb --config --require-msi
```

## Realtek RTL8169 PCI 网卡

`python3 tests/stage2-desktop/check-rtl8169.py --bin-dir build/fasm2` 用六种 MAC 签名运行独立内核。测试注入 PHY 反馈，检查分型号的 PHY 写入以及模拟 PLL 和 SC 时序配置。描述符通过 QEMU RTL8139C+ 的 DMA 引擎运行，验证 ARP、ICMP、近 MTU 帧和描述符回卷。首个签名还检查 32 个发送槽位和乱序回收，宿主逐帧核对 34 帧的顺序及内容。桌面用例核对驱动名称。实体板卡仍待验证。

`python3 tests/stage2-desktop/check-rtl8168.py --bin-dir build/fasm2` 使用 RTL8168E、两种 RTL8168DP、RTL8168H 和 RTL8105E 的 PCI ID 与 MAC 签名，核对 PHYAR 或 OCP 命令、百兆与千兆通告及 bus mastering 的启用顺序。随后使用 QEMU RTL8139C+ 的描述符 DMA 验证收发。夹具固定报告链路已连通。

同一用例使用 RTL8139C+ 的真实内存 BAR 覆盖 PCIe MMIO 路径，并在 I/O 解码关闭时验证 RTL8168H 和独立 RTL8139C+ 收发。RTL8105E 夹具返回过小的内存 BAR，检查回退到端口 I/O 后仍能收发。

## VIA Rhine PCI 网卡

`python3 tests/stage2-desktop/check-rhine.py --bin-dir build/fasm2` 在 QEMU 中使用真实 PCI 枚举，并在隔离内核中模拟五种 VIA Rhine 型号的端口寄存器、PHY 和 DMA。原生探针通过系统网络接口发出 ARP 和 ICMP，检查丢弃异常接收、32 项收发环回卷、发送挂起后的复位，以及链路断开后的恢复。实体网卡仍待验证。

## Atheros AR81xx 以太网

运行 `python3 tests/stage2-desktop/check-ar81xx.py --bin-dir build/fasm2`。两份临时内核使用 QEMU e1000 的 PCI 资源探测和映射两页 BAR0。测试替换设备 ID，通过独立的寄存器模型模拟百兆 L1C 和千兆 ALX。前者直接读取站点地址，后者从闪存回读。

模型检查 PHY 通告、DMA 地址和队列大小。发送队列先填满 127 项，完成 33 项后回卷重用，逐帧核对 160 帧。接收侧验证 128 项环上连续 160 帧的顺序、帧校验序列和批量回收，再注入索引错位、错误帧和超长帧。第二次 Ping 时暂停发送完成，等待驱动超时复位。随后断开链路并恢复为百兆半双工。用户态探针通过系统调用连续 Ping，确认收发环回卷后有效收包数为 51。

## NVIDIA nForce 以太网

运行 `python3 tests/stage2-desktop/check-forcedeth.py --bin-dir build/fasm2`。测试在临时目录中构建五份内核，使用 QEMU 的 `pci-testdev` 完成 PCI 枚举、BAR 探测和映射。夹具提供两代寄存器、PHY 和描述符状态，使用真实内核的以太网、ARP 和 ICMP 路径。测试结束自动清理临时镜像。

* `10de:01c3` 检查早期设备的发送标志。
* `10de:0066` 使用第一代描述符和百兆链路。
* `10de:0268` 使用第二代描述符，核对 A3 电源位、Cicada PHY 初始化及千兆 RGMII 协商。
* `10de:03e5` 和 `10de:0d7d` 使用线序 MAC 地址。
* 五组都验证四项发送队列的填满、按序回收和错误计数，并检查 DMA 缓冲区地址、错误帧、超长帧、缺少有效位、发送卡死恢复和断线后百兆半双工重连。再执行连续 Ping，使收发环回卷，最后核对有效收包计数。

## 3Com EtherLink XL PCI 网卡

`python3 tests/stage2-desktop/check-3c59x.py --bin-dir build/fasm2` 使用 QEMU 的 PCI 测试设备模拟 3c900、3c905B、3c555、3c575、3c556B、3CCFE575CT 和 3CCFE656。原生探针通过 ARP 和 ICMP 检查 EtherLink XL 的 16 项发送环与 32 项接收环、异常描述符、接收环回卷、发送超时恢复、链路重连及 MII 双工切换。CardBus 用例使用 QEMU 实际分配的 64 位 BAR2，检查 EEPROM 偏移、复位后的板卡供电和功能状态应答。支持 `membar-backed` 的 QEMU 还会回读应答值。实体板卡仍待验证。

同一入口覆盖 Vortex 3c590 和 3c595-MII 的 FIFO 路径，验证发送空间不足时保留待发帧、接收端等待完整帧、跳过坏帧和超长帧，以及超时后的恢复。夹具同时确认 PCI 总线主控保持关闭，链式 DMA 寄存器保持空闲。

EISA 用例设置零号主板槽、停用的网卡、未知设备和 EEPROM 无效的网卡，再在第四槽提供可用的 3c592 或 3c597。测试通过插槽 I/O 绑定网卡，用原生探针验证 FIFO 收发和恢复，并检查启动时跳过 PCI 延迟定时器配置。

## RDC R6040 PCI 网卡

`python3 tests/stage2-desktop/check-r6040.py --bin-dir build/fasm2` 在 QEMU 中枚举 PCI 测试设备，并用寄存器夹具覆盖两条 DMA 链、非默认 PHY 地址、异常接收、发送看门狗和全双工到半双工的重连。原生探针在真实 IPv4 栈中发起 ARP 和 ICMP 请求。

## Myson MTD80x PCI 网卡

`python3 tests/stage2-desktop/check-mtd80x.py --bin-dir build/fasm2` 在隔离内核中分别模拟 MTD800、MTD803 和 MTD891。发送环专项先填满 6 项，回收两项后重新入队，逐字节核对帧内容。用例覆盖片内 PHY、外接 PHY 的 Clause 22 读时序、千兆协商、异常帧丢弃、DMA 回卷、发送看门狗和断线后重新协商。原生用户态探针通过 IPv4 接口发起 ARP 和 ICMP 请求。

## SiS 900／7016 PCI 网卡

`python3 tests/stage2-desktop/check-sis900.py --bin-dir build/fasm2` 在 QEMU 中覆盖三个代表性修订的 MAC 地址读取，包括普通 EEPROM、APC 重载和共享 EEPROM 仲裁。夹具模拟串行时钟和 DMA，先填满 4 个发送槽，再部分回收并检查回卷后的帧。原生探针通过 ARP 与 ICMP 检查异常帧、描述符回卷、发送超时及重连后的速率与双工。

## USB 网卡

```sh
./build_fasm2.sh
python3 tests/stage2-desktop/check-network.py /tmp/k64-usb-rndis --bin-dir build/fasm2 --nic usb-net
python3 tests/stage2-desktop/check-network.py /tmp/k64-usb-ecm --bin-dir build/fasm2 --nic usb-ecm
python3 tests/stage2-desktop/check-network.py --ncm-fixture
```

前两条用例使用 QEMU 的 `usb-net` 设备。第一条以常规内核验证设备的首个 RNDIS 配置，第二条临时构建仅匹配 ECM 的内核，验证第二个 CDC-ECM 配置。测试涵盖 ARP、ICMP、USB 包边界、持续双向传输、桌面 Ping、网卡名称和跨控制器更换设备后的通信恢复。RNDIS 还在两块控制器上同时连接相同型号的设备，检查拔掉备用网卡后当前网卡仍可响应 ARP，以及拔掉当前网卡后备用网卡用自己的 MAC 响应。可加 `--config` 覆盖 DNS、TFTP 和静态网络设置。

CDC-NCM 用例以 UEFI 夹具驱动原生 xHCI 与 NCM 代码，检查 NTB16 协商、64 KiB 物理对齐、零长度包发送、单块多帧接收、循环指针表和越界数据。夹具还注入载波变化和 RNDIS 消息，检查断链时暂停发送、恢复状态、异步 EP0 短包和 Keepalive 应答。速度通知中途出错后，恢复端点收到的第一条载波通知应生效。Keepalive 应答期间遇到通知端点故障时，应先等待 EP0 空闲。夹具让清除停顿的请求也发生 STALL，再在 EP0 复位期间模拟拔出设备，检查没有继续提交传输。实体设备另行验证。

## PCI 网卡和 ATA 磁盘

使用 `python3 tests/stage2-cpu/check-thermal.py` 可在 QEMU UEFI 中检查 AMD 温度传感器的 PCI 访问及 Intel DTS 读数。AMD 夹具覆盖多节点、Family 15h 间接访问、Zen 与海光的根桥映射、两节点四根桥分组、不完整分组拒绝写入、临界温度、滞回温度、Tdie 偏移、负 CCD 温度和无效 CCD。Intel 夹具覆盖数字传感器有效位、TjMax 和 MSR 不可用。物理温度读数需要真机确认。

同一夹具还加载与 `k10temp.sys` 共用的 C 编译结果，用直接调用内核采样函数代替系统调用。依次检查显式节点 1、默认节点 0 的全部 13 个输出值及后方保护字节，再模拟设备缺失、节点越界和仅高 32 位出错的操作码及输入输出长度。错误请求须保持上一份结果不变。

`python3 tests/stage2-desktop/check-coretemp.py --bin-dir build/fasm2` 在 10 核 QEMU 中用执行采样的 CPU 自身的 APIC ID 生成模拟温度，保留真实核间中断路径。检查 CPUID 的 Sensors 页、定时刷新、第三号处理器缺少读数、跨页及返回。该用例不验证实体处理器的温度精度。

`python3 tests/stage2-desktop/check-amdtemp.py --bin-dir build/fasm2` 为两个旧式 AMD 节点注入 PCI 温度寄存器，从 Run 启动 AMD Temperature，经原版子目录加载 k10temp.sys，检查缺失的 Tdie 和 CCD，以及温度、标称上限、临界值、滞回温度、简洁模式、节点切换和缺失传感器提示。用例缩短测试版采样周期，核对 FAT32 上手动和自动保存的 Graph 文件。查看其他节点时采样仍来自启动录制时的节点。Graph 应能直接打开保存的曲线。

网络测试的 `--nic` 参数可以选择 `virtio-net-pci`、`tulip`、`rtl8139`、`ne2k_pci`、`pcnet`、`e1000`、`e1000-82544gc`、`e1000-82545em`、`e1000e`、`igb` 以及 Intel PRO/100 系列（如 `i82557b`、`i82550`、`i82559er`）。完整型号可用 `check-network.py --help` 查看。`e1000e` 对应 82574L，`igb` 对应 82576。两条 CI 用例检查近 MTU 帧回卷、桌面 Ping 和网卡名称，并通过 `--config` 检查 DNS、TFTP 与网络设置。磁盘测试使用临时稀疏镜像和两次冷启动，退出时清理。宿主文件系统需要支持稀疏文件。

`python3 tests/stage2-desktop/check-dec21x4x.py --bin-dir build/fasm2` 用 QEMU 的 Tulip 描述符 DMA 运行 DEC 21040 和 21041 的寄存器夹具。覆盖字节 PROM 轮询、21041 的 21040 兼容模式、两种串行 EEPROM 地址宽度、网卡名称，以及 ARP、ICMP 和连续接近 MTU 的帧。

`python3 tests/stage2-desktop/check-dec21140.py --bin-dir build/fasm2` 在同一 DMA 模型上增加 DEC 21140 的两种 SROM 介质夹具。一种核对固定 100BASE-TX 配置和 CSR12 链路位，另一种接收实际 MDIO 位流，核对 GPIO 复位顺序、第二个响应的 PHY、自动协商寄存器和 MAC 的 100 Mbps 全双工配置。同一命令也运行 21143 的五个夹具，分别验证 3 型 SROM 的 CSR15 初始化、SIA 的 10BASE-T 参数覆盖、SYM 的板级复位和活动低链路信号，使用默认寄存器配置的 BNC，以及内置 NWay 协商 100 Mbps 全双工、断链后连接旧式 10BASE-T，以及超时后检测固定 100BASE-TX 半双工。七个场景均验证桌面 Ping、ARP、ICMP、连续近 MTU 帧和网卡名称。原生 `--nic tulip --config` 额外覆盖 QEMU Tulip 的 MDIO 时序和桌面网络设置。

`python3 tests/stage2-desktop/check-tulip-direct.py --bin-dir build/fasm2` 分别为 AX88140 和 AN985 验证站点地址、组播哈希寄存器和 PHY 通告。两种夹具都检查四槽发送环初始状态、满环拒绝和回绕，再用 QEMU 的 Tulip DMA 执行 ARP、ICMP、连续近 MTU 收发和桌面网卡名称检查。QEMU 的 DEC 模型使用全收模式送入测试流量，直接过滤寄存器的写入由夹具逐项核对。

`python3 tests/stage2-desktop/check-tulip-pnic.py --bin-dir build/fasm2` 模拟两种 LC82C168 板卡。用例覆盖 EEPROM 和 MDIO 的忙轮询、外接 PHY 的通告写入，以及内置 NWay 从 100 Mbps 全双工在远端故障后重新协商至 10 Mbps 全双工。接收夹具验证孤立末段和损坏 FCS 被丢弃，FCS 末字节为零的跨描述符帧可恢复。随后通过 QEMU 的 Tulip DMA 验证 ARP、ICMP、近 MTU 双向收发和桌面网卡名称。

`python3 tests/stage2-desktop/check-tulip-macronix.py --bin-dir build/fasm2` 分别模拟初版 MX98713、MX98713A 和 MX98715。检查 SROM 中的 MAC 地址指针及扩展寄存器写入。外置 MII 用例核对 PHY 访问期间的端口选择位和协商后恢复的工作模式。内置 NWay 用例核对 100 Mbps 全双工、断链、旧式 10BASE-T 半双工及载波恢复。三种夹具均通过 QEMU 的 Tulip DMA 检查桌面网卡名称、ARP、ICMP 和近 MTU 双向收发。

`python3 tests/stage2-desktop/check-pcnet.py --bin-dir build/fasm2` 在 QEMU PCnet 的 DMA 和端口模型上模拟 FAST III 与 Home。FAST III 用例核对 SRAM 分区、非默认地址的 MII PHY、协商完成后的 MAC 双工设置。Home 用例从 DWIO 状态启动，核对复位后的端口访问、10BASE-T 选择及链路状态。两个用例均检查 ARP、ICMP、近 MTU 双向收发、桌面 Ping 和载波恢复。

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

`check-ahci-boot.py` 先用 EFI 寄存器模型验证 Partial 和 Slumber 的唤醒、忙端口保护与超时，再在 QEMU 验证启动和恢复。在两个临时镜像的卷尾各预留 137 个扇区，检查跨页读写、命令数、内存不足时的降级和写回内容。

多盘用例从固件 RAM 盘启动，同时挂载一个 AHCI 盘和两个 PCI IDE 盘。它通过 `/sd0/1`、`/hd1/1`、`/hd3/1` 写入，从数字卷和宿主回读，并用 HDD Info 核对各盘的序列号。Shell 从其他卷进入设备目录，列出分区再打开分区根目录。添加 `--ahci` 可改为验证两个 AHCI 控制器上的 `/sd0` 到 `/sd2`。

AHCI 高位 LBA 用例通过 QEMU 跟踪核对实际使用 FPDMA 命令和 tag 0。加 `--no-ncq` 会在隔离内核中屏蔽控制器能力，核对同一读写操作使用普通 DMA。宿主直接读取 SATA 镜像，检查数据跨重启保存。

AHCI 冷启动用例检查端口忙等待使用校准时钟。用三块 QEMU ICH9 SATA 盘模拟不同的固件遗留状态。第一个端口一直停在 DET=1，启动盘直到实际执行 COMRESET 才报告链路就绪，另一块盘的签名在复位后才可用。用例检查复位时 FIS 接收已启用、命令引擎已停止，并实际从恢复后的 SATA 盘启动、在两块盘上分别触发非排队 DMA 越界读取，确认失败后仍能从 Shell 读出各自的标记文件。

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

#### Cannon Point I219

执行 `python3 -B tests/stage2-desktop/check-intel-i218.py --i219 --bin-dir build/fasm2`。需要同一次构建生成的内核和桌面卷，NetStat 和 NetConfig 使用新的驱动编号 37。两份隔离内核将 QEMU 82574L 的设备标识分别替换为 15be 与 15bb，经过实际 PCI 分发。测试模拟 PCH PHY 页、SMBus 和集成闪存状态。第一份验证固件预载 MAC 和 SMBus 恢复，第二份校验从空白第一存储区切到有效第二存储区、32 位对齐读取、错误重试和板级 PHY 表。两份都核对千兆、百兆全双工、十兆半双工及断链时的间隔和页选择。实际网络收发使用 e1000e 的描述符与 DMA，验证 ARP、IPv4、持续近 MTU 流量、Ping、设备名称和载波切换。PHY 电气状态和物理网速仍需在实机测量。


同一脚本也覆盖 PCH Flash 回退。加 `--flash-only` 可单独运行。夹具清除 autoload 的 MAC，模拟带错误校验和的首个 bank 和有效的第二个 bank，中途注入一次可重试的读错误。用例确认第二个 bank 的 MAC 和 PHY 配置写入生效，并以该 MAC 执行网络收发和载波切换。

## 真机反馈

普通构建可从 UEFI 预载的 RAM 磁盘启动。支持的 GOP 帧缓冲会在 VMM 可用后显示启动错误。串口可选，诊断构建仍使用串口和宿主注入事件。普通内核检测 USB HID 键鼠。两者都缺失时仍可进入桌面查看提示。只有 USB 键盘可用时，按住左 Alt 再按方向键移动指针，按左 Alt+Enter 左击。USB 支持 xHCI 根端口和 USB 2.0 Hub 下游设备。存储已接入 PCI IDE、SATA AHCI、VirtIO、USB BOT 和 PCI SDHCI。SATA AHCI 端口插拔仍待真机验证，NVMe 待支持。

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


### ScreenRuler

`python3 tests/stage2-desktop/check-screenruler.py --bin-dir build/fasm2` 从 Run 启动 ScreenRuler，核对 4 倍采样、中心标记和屏幕边缘补黑。用例再用 Space 记录起点，以相差 30 和 40 像素的两点验证读数和 50 像素对角线。

### Refresh Screen

`python3 tests/stage2-desktop/check-refresh-screen.py --bin-dir build/fasm2` 在 QEMU 的 GOP 首帧写入后直接改写一处物理输出像素。用例确认打开 Run 时像素仍异常，再运行 `refrscrn` 并确认像素恢复。同一测试还在独立画布上验证最大化客户区。五种源尺寸分别用不透明复制和按位或合成，对照最近邻参考图检查全部像素、边距和行尾。原尺寸复制要求重采样行数为零，放大后每个源行只重采样一次。

### Keyboard Indicators

`python3 tests/stage2-desktop/check-keybi.py --bin-dir build/fasm2` 在 Key Indicators 保持可见时把焦点交给 Tinypad，然后用 USB 键盘切换三种锁定状态并恢复原值。

### USB 键鼠缺失与单设备回归

测试使用普通 EFI 启动路径，检查无输入控制器时的桌面提示。分别启动仅有键盘和仅有鼠标的配置，拔出并重新接入设备，用恢复后的设备打开开始菜单。

```sh
python3 tests/stage2-desktop/check-input-fallback.py build/test-usb/input \
    --bin-dir build/fasm2
```


### QEMU Clink 和 Obj2Def

运行 `python3 tests/stage2-desktop/check-obj2def.py --bin-dir build/fasm2`。用例通过 fasm2 生成 AMD64 COFF 对象，在临时 FAT32 卷上启动双核 QEMU，由 Terminal 执行批处理。宿主侧读取关机后的卷并检查结果。

- 交换输入顺序，核对 Clink 合并后的节对齐、外部定义、长符号名、ADDR64 和 REL32 重定位，再用 Obj2Def 提取跨对象导出名。
- 逐字节比较单对象、长路径、长符号表以及 Unicode 和 TinyGL 的 DEF 文件。
- 对照弱符号的辅助记录，核对强定义覆盖、循环拒绝和回退索引。将两组 32768 条重定位合并后再次链接，检查扩展计数和全部记录。
- 用成对对象覆盖七种 COMDAT 选择策略，核对主节、关联节与引用。设置 `K64_COFF_CLANG=clang` 可额外编译两个 Windows AMD64 目标的 C 对象，检查两个函数能否引用同一份 `selectany` 数据。
- 预置可写目标并检查 FAT 属性，同时验证正常覆盖与失败保留。错误输入包括重复定义、路径大小写冲突、i386 对象、截断文件、辅助符号引用、损坏的重定位和缺失的终止项。

### QEMU Backy 和 Socket debugger

运行 `python3 tests/stage2-desktop/check-socket-tools.py --bin-dir build/fasm2`。用例在临时 FAT32 卷上启动双核 QEMU，使用独立原生探针检查下列行为。

- Backy 备份裸文件名和带空格的路径，指定目标目录后，宿主机检查两份文件的时间戳格式并逐字节核对内容。另检查缺失的 `-o` 参数和不存在的源文件。
- 探针打开 UDP 54321 和 TCP 12345 监听端口，核对快照条数、短缓冲区未修改、只读地址拒绝写入、协议、状态和所属 PID。宿主机将快照与 Socket debugger 窗口的文字逐行对照。
- 子进程持有父进程的句柄值时仍不能读取或关闭该端点。同一端口关闭重开后旧句柄失效。探针保留默认 UDP 端点并再绑定 257 个端口，核对 259 项快照、短缓冲区原值及 PgUp、PgDn、Home、End 翻页。再打开 120 个 TCP 监听器，核对 379 项混合快照。
- 退出探针后从 Run 再次打开 `socketdbg`，确认 UDP 端点和 TCP 监听套接字全部释放。

### xHCI 枚举与 USB 键鼠

运行 `python3 tests/stage2-desktop/check-xhci.py build/dual-hosts --bin-dir build/fasm2 --dual-hosts-only`。QEMU 关闭 i8042，键盘接第一块 xHCI，鼠标和平板接第二块。用鼠标打开 TinyPad，键盘输入跨越事件环回绕，再拔掉指针设备，将鼠标接回第一块控制器及其热插入的 Hub。第二次启动故意让第一块控制器的命令失败，检查串口两条 `K64-USB-HOST` 的阶段依次为 06、08，并在第二块控制器上重复桌面操作。驱动清单测试还检查两块控制器、第二块上的 Hub 和第一块上的 FTDI 热插拔。

`python3 tests/stage2-desktop/check-irq-pending.py --bin-dir build/fasm2` 在自检等待循环关闭中断前读取 RFLAGS，验证第 20 次和第 10 次周期中断返回时 IF 已清零。另在两个阶段交界处注入待处理的 LAPIC 定时器请求。

真机在 UEFI 菜单有鼠标、进入 KolibriOS64 后鼠标无响应时，保持鼠标插在主机上冷启动，优先比较同一端口在固件菜单和桌面的行为。若键盘可用，按 Win+R 运行 `term --exec /programs/hwprobe.bin --audio`，记录报告中的 xHCI 行。有 COM1 时可保存 `K64-USB-HOST`、`K64-USB-PORTS` 和 `K64-USB-DEVICE`。主控记录的阶段为 `00` 未发现 PCI xHCI、`01` BAR0、`02` 寄存器、`03` 固件交接、`04` 就绪/复位、`05` DMA/启动、`06` 命令环、`07` 枚举、`08` 就绪。端口记录的 `total`、`pp`、`conn`、`oc` 分别为根端口总数、PORTSC 报告已供电、已连接、过流的数量（十六进制），`ppc` 表示主控是否支持独立控制根端口电源。`pp` 是寄存器读数，不是实测 USB 口的 5 V 电压。

启用 `K64_USB_DIAG=1` 的开发内核发现两块控制器时，前六行每三行为一组，随后是各自的 HID 端口诊断行。首行开头的 `USB 0018` 等标识对应串口 `K64-USB-HOST` 的 PCI BDF。两组各自统计端口和 HID，没有第二块时保留原来的 `USB-DIAG`。两块型号相同也可识别。运行 `python3 tests/stage2-desktop/check-xhci.py build/test-xhci/dual-diag --bin-dir build/usb-diag --dual-diagnostic-only` 可单独验证。

启用该选项后，内核在启动时显示 USB 主控信息。S 表示主控阶段，PP 表示已供电端口数和总端口数，C 表示连接数，OC 表示过流数。HID 是本主控已匹配的输入位掩码，USB 是所有控制器的合并值。01 表示键盘，02 表示指针，03 表示两者都有。RX=1 表示鼠标端点收到过非空报告。

[NEC 小主机诊断步骤](NEC8.md)包含 4K 显示与 USB 键鼠实机检查表。

`python3 -B tests/stage2-desktop/check-intel-cfl.py --bin-dir build/fasm2` 使用隔离的 fasm2 内核和四核 QEMU，在显示驱动边界模拟 Coffee Lake PCI 配置、寄存器映射和 AUX 回复。验证部分映射回滚、非线性平面、错误行距、无效分母、忙和延迟回复、通道未锁定、电源关闭与帧计数回绕及停滞。模拟 HPD 拔插、三次写入被拒后的回滚及停止重试，核对跨通道电平请求和 TPS1、TPS3、空闲、正常输出的转换。模拟音频路由在 DP 链路锁定后自动启用镜像，检查两个转换器的流标签和 F7 关闭效果。两次 3840×2160 启动分别核对 HWPROBE 和 VMODE 的显示像素。寄存器检查完成后，测试内核提供模拟的 DP 就绪状态，保留 QEMU HDA 的实际 DMA 和播放时钟。发送 F8 后检查左右声道分离、播放顺序和 750 Hz 波形，并检查 F7 关闭和设备不可用提示。测试使用 QEMU VGA 扫描输出，实际集显、DP 电气链路和主板接线仍需硬件验证。

在四核 QEMU 中模拟 Coffee Lake PCI 标识和 BAR2，使用客机实际页表与 IA32_PAT。先在检查末段低地址映射时注入错误并核对两处原属性。再正常启动，逐页检查 8,100 个 4 KiB 帧缓冲页及对应低地址映射，验证物理地址、写合并选择和用户态隔离。检查紧邻帧缓冲的下一页仍用原属性，四个核心均读回 PAT 的 WC 类型，VMODE 显示 `Framebuffer: PAT WC`。此用例不测量物理总线吞吐。

模拟光标寄存器和 GOP 尾部映射，检查少一个字节时拒绝使用、第三页映射失败回滚、已有光标平面保持不变、默认箭头位置更新、硬件地址生效和 Safe Area 切回。模拟电源关闭时只触发一次软件重绘，恢复供电后关闭遗留平面。模拟地址未生效时检查软件回退。此测试无法确认实机固件是否预留光标资源。

同一用例要求 Coffee Lake 启动画布为 3840×2160，行距 15,360 字节。F6 切换到缩放画布并切回，分别按两种坐标检查 VMODE 文本。F9 往返时检查启动按钮、任务栏首末行及黑边。模拟 NEC8 的默认启动和 F10 切换，检查内移后的任务栏、完整 4K 壁纸以及 USB 鼠标点击新位置后展开的菜单。通过 USB 鼠标拖动标题栏，在按住按钮时核对窗口位置，再移回并松开。夹具检查局部恢复路径已执行，逐像素比对窗口让出的区域。该用例不测量实体机器的帧率。

[EDID 分段读取测试](../tests/stage2-desktop/intel-dp-audio-fixture.inc)把第 7 块每次可返回的字节数依次限制为 1 到 15。每个节拍最多发出八次数据读取，逐次确认 STOP、段内偏移和 128 字节完整内容。另测末次请求只差一字节时从偏移 255 续读、续读超长、空回复、短 DPCD 和基础块读到第 24 字节时拔线。

[DP 音频通路测试](../tests/stage2-desktop/intel-dp-route-fixture.inc)在 HPD、音频时钟和扫描输出保持正常时改变 Intel 节点 8。检查健康状态无重复写入、两个使能位分别丢失、同时丢失且另一个无关位变化，以及写入被忽略、应答丢失和 GET 返回全 1。逐次核对下次检查时刻、重试次数、原控制值和模拟流所有者。

[DP 唤醒测试](../tests/stage2-desktop/intel-dp-wake-fixture.inc)让显示器保持 HPD 高电平并暂停扫描，检查重新探测的间隔、画面恢复、同端口速率变化时的音频时钟、模拟镜像、纯 DP 的首个样本和手动关闭。

### 在标准桌面按需查看硬件报告

真机使用标准 `KolibriOS64.img`。进入桌面后按 Win+R，输入 `term --exec /programs/hwprobe.bin --audio` 并回车。报告只在执行命令时打开，启动项保持不变。

```sh
python3 -B tests/stage2-desktop/check-nec8-image.py build/check-hwprobe
python3 -B tests/stage2-desktop/check-nec8-image.py build/check-hwprobe-dev \
    --ramdisk build/fs-v1/disk-desktop.img
```

第一条命令通过 QEMU 快照启动已有的 `build/fasm2/KolibriOS64.img`。第二条使用现有 RAM 盘和 `build/fasm2` 下的 EFI 与内核，可用 `--bin-dir` 改目录。两者都通过 USB 键盘调用运行窗口，核对四核在线、GOP 分辨率和行距、xHCI 端口与键鼠、HDA 输出和 PCI 列表标题。QEMU 请求 3840×2160，固件选择的模式可能不同。测试按实际画面尺寸核对报告，支持点阵和灰度字形。

### USB 主控调试信息

USB 诊断行仅供开发者用独立内核回归，无需生成或分发额外镜像。

```sh
K64_USB_DIAG=1 OUTDIR=build/usb-diag ./build_fasm2.sh --no-image
python3 tests/stage2-desktop/check-xhci.py build/test-xhci/usb-only \
    --bin-dir build/usb-diag --diagnostic-only
```

`USB-DIAG` 的 `F` 是请求固件交接前的 PORTSC.PP 端口数，`P` 是主控复位前和复位后尚未补电时的端口数。数值使用十六进制，`100` 表示该阶段尚未采样。`PP` 显示最近一次采样。有串口时，`K64-USB-RESET-POWER` 的 `fw` 和 `pp` 对应 `F` 和 `P`。如果进桌面时鼠标灯熄灭，请保持鼠标插在原端口拍下全部诊断行，再分别在拔下鼠标和插回原口后拍照，记录灯是否恢复。端口位只能反映主控报告的状态，判断 USB 供电电压需要测量 VBUS。

`ROOT32` 记录前 32 个 xHCI 根端口，每个十六进制掩码的最低位代表端口 1，横线表示尚未采样。`F`、`P`、`PP` 与上一行的供电阶段相同。`C` 为交接前与最近一次采样的连接掩码，`OC` 为最近一次过流掩码。桌面收到连接变化或过流变化事件后更新采样，每秒也复查一次。`W` 记录桌面接管后尝试恢复供电的根端口，置位仅表示驱动写过 PP，是否生效请核对 `PP`。若鼠标直连，拔出时 `C` 后半从 `00000078` 变为 `00000058`，变化位 `00000020` 对应根端口 6。可对照这一位在各阶段的供电状态。经外接 Hub 连接时，这一行只能看到 Hub 的上行连接。

诊断桌面上的 `HID1`、`HID2` 分别对应第一、第二块 xHCI，位编号与各自主控的 `ROOT32` 相同。`K` 和 `M` 标出当前绑定键盘和指针端点的根端口，数位板也计入指针。`RX` 标出当前指针端点收到过非空报告的根端口，拔出后清除。Hub 下多个设备会共用同一个根端口位。`OC` 记录本次启动以来观察到的过流或过流变化，包括控制器复位前的采样。`EDGE` 记录驱动补处理的连接或过流变化。`FAIL` 记录直连 USB 2.0 设备用尽枚举重试的端口。`T` 记录已请求回到 U0、至少 500 毫秒后仍报告挂起或 Resume 的根端口。后四项保留历史，不能单独说明当前设备状态。`T` 不含集线器下游端口的超时。

例如直连鼠标插在根端口 6，`ROOT32` 的 `C` 后半有 `00000020` 这一位而 `M` 没有，说明控制器检测到连接，驱动尚未绑定该端口的指针接口。如果 `M` 有这一位，移动鼠标后再看 `RX` 对应位能否置位。

外接 USB 2.0 Hub 进入轮询后，`HUB1` 和 `HUB2` 分别对应第一、第二块 xHCI。每项从右向左每四个十六进制数字对应一个 Hub 槽，槽号按分配顺序确定。每组的位 0 保留，位 1 到 15 对应下游端口 1 到 15。例如 `C=0000000000000006` 表示首个 Hub 的 1、2 号口有连接。`PP` 和 `C` 是最近采样的供电与连接，`OC` 记录过流或过流变化，`W` 记录额外供电请求的尝试。后两项在 Hub 移除或停止轮询时清除。判断恢复结果还需对照 `PP`、`HID` 和 `RX`。这些掩码不能测量物理电压。

`LINK32` 使用相同的端口编号。`RESET-C` 是主控复位前和刚复位后的连接掩码，复位后设备可能稍晚才重新连接。`EN` 是当前已连接且已启用的端口，`U3` 是当前已连接且处在挂起状态的端口。`WAKE` 标出本次启动尝试唤醒过的根端口，`OK` 标出随后观察到 U0 的根端口。`D` 标出已绑定设备的端口持续禁用后，驱动安排过重新枚举的根端口。它不表示重新枚举成功。三个累计掩码在拔插后仍会保留。它们不表示集线器下游的端口状态，也不能证明鼠标已有数据。对鼠标所在位，若 `PP` 仍为 1，先对照 `C` 后半、`EN` 和 `U3` 判断是否保持连接、启用或挂起。端口已启用也不能证明 HID 已绑定，还需查看 `HID` 和移动后的 `RX`。

诊断行的 `R=根端口/阶段.路由` 显示最近一次 USB 2.0 枚举重试，启动串口的 `retry` 保留启动时的读数。字段使用十六进制，路由 `00000` 表示直连，集线器下游端口从右到左排列。以 `05/2.00012` 为例，设备接在根端口 5 下第一级集线器的 2 号口、第二级的 1 号口，识别失败后触发重试。`00/0.00000` 表示未触发，`1` 表示分配地址失败，`2` 表示识别设备失败，`3` 表示 USB 2.0 根端口复位超时、启用位或速度异常，`4` 表示 HID 控制传输失败。第二次仍失败时，阶段码加 `8`，分别显示 `9`、`A`、`B`、`C`。该字段保留历史记录，需结合 `HID` 与 `RX` 判断鼠标当前是否工作。

使用 `--setup-retry-only` 验证 USB 2.0 根端口复位与 HID 初始化重试。临时内核隐藏键盘首次复位后的启用位，让鼠标首次配置时向 QEMU 设备发出不支持的请求以产生真实 STALL，并模拟数位板连续两次复位超时。直连场景核对 `07/B.00000`，集线器场景核对 `05/4.00002`。两种场景都关闭 i8042，以 USB 鼠标打开 Tinypad 并用 USB 键盘输入。

```sh
python3 tests/stage2-desktop/check-xhci.py build/test-xhci/setup-retry \
    --bin-dir build/fasm2 --setup-retry-only
```

使用 `--hub-disabled-only` 在关闭 i8042 的 QEMU 上测试 USB 2.0 集线器。端口 1 模拟一次键盘启用位丢失。端口 2 通过真实的 CLEAR_FEATURE(PORT_ENABLE) 连续禁用鼠标两次，拔插后再禁用一次。端口 3 模拟启动时复位完成但始终未启用。检查设备枚举、槽位释放和复位次数，再用鼠标打开 Tinypad 并从同一集线器的键盘输入。

使用 `--root-disabled-only` 在临时内核中模拟根端口启用位丢失。只改驱动读到的启用位，保留 QEMU 的设备、传输和槽位操作。检查键盘短暂禁用后仍可输入、鼠标重新枚举后能打开 Tinypad、持续禁用的数位板每次接入只重试一次。此用例无法模拟物理断电。

使用 `--root-resume-only` 在 QEMU 的键盘和鼠标已提交中断传输之后，将两个 USB 2.0 根端口写入 U3。夹具检查两端口的 Resume 持续时间、U0 读回和枚举记录，再用鼠标打开 Tinypad 并用键盘输入。使用 `--hub-resume-only` 则由 USB 2.0 集线器把鼠标端口挂起，核对恢复后鼠标和同一集线器上的键盘。两种测试都关闭 i8042。测试只修改临时内核。

`--root-resume-only` 还会模拟直连鼠标、空集线器和带数位板的集线器停留在 Resume。测试保留实际的连接、供电、启用和端口变化位，检查等待至少 51 个时钟节拍，只有直连鼠标经过一次 Disable Slot 和重新枚举，两个集线器都保持绑定。`--hub-resume-only` 在正常唤醒后热插数位板，模拟该端口持续报告挂起，检查重新枚举一次后停止重试，并在同一集线器的键盘上继续输入。

使用 `--root-edge-only` 在关闭 i8042 的 QEMU 中模拟固件交接时的过流变化、桌面启动前同一鼠标的重复连接变化，以及只留下连接变化位的数位板。两者的连接位始终为 1。检查旧设备槽全部释放后再绑定，分别只绑定一次。用鼠标打开 Tinypad 并输入字符，再逐像素检查 `HID1` 的端口位。夹具只改采样和事件时机，设备槽和 HID 传输仍由 QEMU 执行。

使用 `--root-reconcile-only` 检查桌面接管时的端口恢复。夹具跳过根端口 5 的首次键盘枚举并清除连接变化位，在桌面接管时清除根端口 6 的鼠标供电位。故意延长键盘的等待时间，核对鼠标先恢复、键盘随后就绪，稳定连接的设备只枚举一次。另模拟过流后恢复正常的空口和拒绝供电写入的空口。若驱动尝试给前者补电或反复写后者，夹具会关闭 xHCI 轮询，使后续 Tinypad 鼠标和键盘操作失败。

`--root-busy-only` 模拟键盘端口尚在热复位、鼠标第一次复位失败后仍忙三个轮询周期、平板一直忙。检查驱动没有重复发起复位或重置鼠标重试次数，鼠标和键盘依次完成枚举，随后用鼠标打开 Tinypad 并用键盘输入。运行命令为 `python3 tests/stage2-desktop/check-xhci.py /tmp/k64-root-busy --bin-dir build/fasm2 --root-busy-only`。

`--root-retry-only` 在键盘首次分配地址后模拟失败，在鼠标首次识别时模拟失败，并让平板持续识别失败。检查键鼠恢复、平板重试上限以及拔插后的输入。

Intel xHCI 在 `HCRST` 后等至少 1 ms 才读控制器寄存器。根端口电源夹具在 QEMU 寄存器中清除所有 PP 位，再启用 PPC 路径，并让补电操作在主控停止时被忽略。用例检查复位诊断值、主控启动后的端口补电和 USB 键鼠传输。夹具使用替代的 Intel PCI ID 检查复位等待路径。实体主机的端口电压和复位时序需真机确认。

```sh
python3 tests/stage2-desktop/check-xhci.py build/test-xhci/root-power \
    --bin-dir build/fasm2 --root-power-only
```

固件接管夹具模拟 BIOS 释放 xHCI 所有权，检查 OS 在控制器复位前完成交接，再用 USB 鼠标打开 Tinypad 并用键盘输入文字。

QEMU 将 USB 键盘、鼠标、平板和 UAS 控制器直接接到 xHCI 根端口。关闭 8042 时，普通构建应完成命令往返，读取设备和配置描述符，并在串口逐条报告端口、VID、PID 和接口类型。用例核对 USB 3 根端口上的 UAS、USB 2 根端口上的键鼠，以及平板的普通 HID 接口。纯 USB 场景用鼠标双击打开 Tinypad，经键盘输入带 Shift 和方向键的文本。输入跨过传输环与事件环边界。平板用例只保留 USB 键盘和绝对指针，在 1280×768 的输出中，通过 QMP 发送带左右边距的绝对坐标并双击打开 Tinypad。移除平板和鼠标后检查提示，并用左 Alt 和方向键移动指针、左 Alt+Enter 打开开始菜单。另一场景会把测得的 LAPIC 频率减半，并发送无效的 Disable Slot 命令，检查失败提示和桌面启动。

```sh
python3 tests/stage2-desktop/check-xhci.py build/test-xhci/handoff \
    --bin-dir build/fasm2 --handoff-only
```

输入恢复用例让键盘指示灯请求在 QEMU 的控制端点上触发 STALL，再对键鼠中断输入注入停滞与事务错误。检查鼠标能重新打开 Tinypad、丢失的组合键不会留下 Shift、连续错误只尝试恢复一次、鼠标停用后键盘仍然可用，以及拒绝清除停滞后重新插入键盘可以输入。串口 `K64-HID-RECOVERY` 记录设备槽、端点上下文索引和完成码。`cc=06` 表示停滞，`cc=04` 表示事务错误。`rearm=1` 表示驱动准备重新提交传输，后续输入是否到达还需结合应用操作判断。

QEMU 的 HID 设备拒绝对模拟停滞的端点执行 CLEAR_FEATURE。用例核对鼠标请求的完整 Setup 值后，在测试内核中改发 SET_IDLE 来模拟成功状态，键盘保留实际的拒绝响应。中断端点由真实 Stop Endpoint 命令进入 Stopped，随后由驱动设置出队指针并重新提交。控制端点走真实的 Halted 和 Reset Endpoint 路径。中断端点在实体设备上的停滞和复位仍待验证。

```sh
python3 tests/stage2-desktop/check-xhci.py build/test-xhci/hid-recovery \
    --bin-dir build/fasm2 --hid-recovery-only
```

多接口接收器用例在一把 QEMU 键盘的同一设备槽上增加一个 Boot 键盘接口和一个报告模式键盘接口。三者各自配置中断输入环。新增接口的控制请求转到 QEMU 的真实接口 0，额外两个输入端点不向 QEMU 提交传输。用例核对初始化和 Caps Lock 两次切换后各接口的控制传输完成顺序。在第三个接口的待处理 TRB 上模拟 Shift 按下，用真实键盘输入 B，拔掉整个接收器后再接一把键盘输入 c。Tinypad 应显示 `Bc`。此用例验证驱动的接口分配、事件路由、控制环共享和断开处理，实体接收器的传输仍需实测。

```sh
python3 tests/stage2-desktop/check-xhci.py build/test-xhci/receiver \
    --bin-dir build/fasm2 --receiver-only
```

使用 `--pointer-receiver-only` 检查同一设备槽的两个鼠标接口。QEMU 鼠标的真实中断端点按住左键。夹具在另一个端点的待处理 TRB 上注入三个鼠标集合的四种报告。ID 1、2 使用位图，ID 3 用两个四位选择值表示按钮 2、3、5、7、8。ID 4 是仅含按键的独立集合。检查合并掩码依次为 3、7、7、23、19、193、1、9、25、25、9，确保一个来源松开后，另一个来源仍然按住的侧键保持有效。拔出设备后，检查两个接口都已释放按键且设备槽已回收。宿主测试 `hid-pointer-host.c` 另测同一接口内鼠标、笔和单点触摸的坐标与按键隔离、最大报告 ID 255、短包及错误恢复。

```sh
python3 tests/stage2-desktop/check-xhci.py build/test-xhci/pointer-receiver \
    --bin-dir build/fasm2 --pointer-receiver-only
```

使用 `--shared-hid-only` 检查同一接口内的键鼠组合报告。夹具把 QEMU 键盘的 8 字节报告解释为修饰键、保留字节、三个按键和两个 12 位鼠标集合。每组含两个按钮、5 位有符号 X 和 Y 位移。按 A 时两组分别按住第 4、5 键并移动 1、2 个单位。首次接入使用 Boot 键盘接口，重接时改成只支持报告协议的接口。两轮都要收到 LED 输出完成事件，在 Tinypad 输入一个 a 并检测到鼠标合并按键掩码 24。按住按键拔出设备后，检查鼠标按钮清零且独立 USB 鼠标仍在设备列表中。

```sh
python3 tests/stage2-desktop/check-xhci.py build/test-xhci/shared-hid \
    --bin-dir build/fasm2 --shared-hid-only
```

使用 `--keyboard-media-only` 检查支持 Boot 协议的组合键盘。测试内核将 QEMU 键盘的右 Ctrl 和右 Shift 位描述为“下一曲”和“音量加”，保留真实的 USB 控制和中断传输。两次同时输入音量加和字母，核对音量从 5 升到 6、7，Tinypad 收到 `xy`，继续输入 `z` 后弹窗仍然可见。第二次调节时测试内核把编辑器提升到弹窗所在的置顶层，覆盖同层重绘。

随后按右 Ctrl+A 应输入小写字母并产生一对媒体事件。重新接入时让 Report 请求触发 STALL，回退到 Boot 后右 Shift+B 应输入大写字母。第三次接入时两次模式请求都触发 STALL，默认报告模式下右 Ctrl+C 应恢复媒体事件和小写输入。Tinypad 最终应显示 `xyzaBc`。

报告模式用例保留 QEMU 键盘真实的报告描述符和中断端点，首次接入时将接口标为非 Boot，核对 Caps Lock 的三次输出完成和 Tinypad 中的 `Abc`。按住 Shift+D 拔出设备，再接入时让切换 Boot 模式的请求触发 EP0 STALL。检查默认报告模式下的指示灯传输和小写 `e`。宿主模型另测按键位图、多报告编号、跨字节灯位、键盘和媒体共用接口、错误包与截断包。

```sh
python3 tests/stage2-desktop/check-xhci.py build/test-xhci/report-keyboard \
    --bin-dir build/fasm2 --report-keyboard-only
```

使用 `--nkro-only` 验证同时支持 Boot 协议和多键无冲报告的键盘。夹具在原有中断端点上把 A 的按下改为 A 至 H 八键同时按下，释放包仅保留报告编号。按住期间依次注入 ErrorRollOver、POSTFail、ErrorUndefined 三种位图，各自还包含 I 键。错误包应整体丢弃，恢复正常报告后不得重复输入。宿主测试另用独立修饰键报告核对先前的按键状态。Tinypad 连续两次收到 `abcdefgh` 后重新接入键盘，让 Report 模式的控制传输触发 STALL。检查 Boot 模式下按一次 A 只追加一个 `a`。

同一用例将 Num Lock 放到输出报告 3，Caps Lock 和 Scroll Lock 放到报告 9。在第一份报告发出后、确认前改变锁定状态。检查三轮掩码 0、7、0 对应的六次控制传输，逐项核对 wValue、长度、编号前缀和灯位。重新接入并回退 Boot 后不能复用旧报告。UHCI 和 OHCI 的 `check-usb1-keyboard.py --reports --both` 通过集线器检查两份输出报告和两次 Caps Lock 切换。宿主模型另测编号 255、全部八种掩码、跨字节字段、越界和混有厂商数据的输出报告。

```sh
python3 tests/stage2-desktop/check-xhci.py build/test-xhci/nkro \
    --bin-dir build/fasm2 --nkro-only
```

多键盘用例接入四把 USB 键盘。两把键盘分别使用原版映射到同一扫描码 0x2B 的 USB 用法 0x31 和 0x32。夹具交替释放、同时按下和切换这两个键，核对总共一次按下、一次释放，且中途保持自动重复。QEMU 把按键发送给其中一把，夹具在另一把的端点注入 Shift、重复的 B 用法和按键溢出报告。Tinypad 应显示 `\BC`。拔出按住 Shift 的键盘后，剩余键盘输入小写 `d`。测试检查四把键盘的 Caps Lock 指示灯更新完成，替换键盘接入时继承锁定状态。输入 E 后长按 F，文本应以 `\BCdEFF` 开头。

```sh
python3 tests/stage2-desktop/check-xhci.py build/test-xhci/keyboards \
    --bin-dir build/fasm2 --keyboards-only
```

多指针用例在 QEMU 接入一只相对鼠标和四台平板，确认驱动占用四个位置，第五台设备遇到容量限制。移除第五台后让相对鼠标按住左键，切换到 USB 平板后通过 QMP 发送绝对坐标。夹具检查平板自身没有按键、合并结果仍保留鼠标左键。拔掉鼠标后检查按键释放、USB 指针仍在线，并使用平板双击打开 Tinypad。`USB-DIAG` 的 `RX=1` 表示至少一个仍在线的指针收到过数据，不能据此区分具体设备。

```sh
python3 tests/stage2-desktop/check-xhci.py build/test-xhci/pointers \
    --bin-dir build/fasm2 --pointers-only
```

[应用多媒体键测试](../tests/stage2-desktop/media_hid.py)为测试内核提供 Consumer Control 报告描述符，用 QEMU USB 平板的 X 坐标传递六个按键位。每次操作都通过 xHCI 接收报告，检查按下和释放事件，再验证 MidAMP、AC97SND、ListPlay、FPlay、WebView 和 fNav 的响应。普通鼠标仍可独立使用。此测试未覆盖实体键盘的描述符枚举。GitHub Actions 的桌面分组为额外的测试内核构建预留时间，单组上限 105 分钟，其余分组仍为 60 分钟。

多媒体键测试将 QEMU 平板的前三个按键位描述为 Consumer Control 的音量增加、减少和静音。用 QMP 依次发送具名按键事件，检查音量弹窗从 5 格升到 6 格、回到 5 格并静音。保持静音键按下时拔掉设备，核对完整的六个 Set 1 按下与释放事件。宿主模型另外覆盖原版 18 个用法、数组选择值、分离的报告编号、指针和媒体共享报告，以及截断包。Fplay 的应用测试通过 QEMU 的媒体键检查播放、暂停和停止后回到首帧。 `check-ac97snd.py` 检查独立播放列表对主窗口的控制和 ListPlay 切歌，`check-midamp.py` 检查停止后重播、暂停与停止，`check-webview.py` 用浏览器前进和后退键核对页面标题。

```sh
python3 tests/stage2-desktop/check-xhci.py build/test-xhci/consumer \
    --bin-dir build/fasm2 --consumer-only
python3 tests/stage2-desktop/check-fplay.py --bin-dir build/fasm2
```

`--hid-descriptors-only` 将 QEMU 鼠标改为没有标准 Boot 协议编号的 HID 接口，在报告描述符条目前加入物理描述符条目。另一个接口声明了超出自身长度的条目数，与鼠标共用端点号。检查器要求驱动忽略该错误接口，向有效接口发送 `SET_IDLE`，在模拟设备返回 STALL 后恢复控制端点，读取真实鼠标报告描述符，最后双击打开 Tinypad。

```sh
python3 tests/stage2-desktop/check-xhci.py build/test-xhci/hid-descriptors \
    --bin-dir build/fasm2 --hid-descriptors-only
```

复合 HID 夹具在 QEMU 平板之前插入两个 HID 接口。第一项的报告描述符请求使 EP0 停滞，第二项返回没有可映射按键的 Consumer Control 描述符。用例核对停滞恢复和 xHCI 中断端点切换，再使用平板双击打开 Tinypad。追加 `--composite-only` 可单独运行该场景。

`--protocol-stall-only` 让 QEMU 在同一槽的键盘和鼠标接口上产生真实的控制端点 STALL。两个会话分别验证鼠标切换到 Boot 模式，以及两种模式请求都被拒绝后使用默认 Report 格式。两种情况下都用鼠标双击打开 Tinypad。

编号平板夹具还用 ID 11 和 12 测试混合坐标。开启边缘环绕并把相对速度调为两倍，检查屏幕底部向下移动、横向负位移和 32 位大位移限幅。串口应出现 `K64-MIXED-AXES-OK`。夹具通过真实 xHCI 完成事件送入非字节对齐的 17 位有符号 X、20 位无符号 Y、独立坐标范围、重排按钮和 12 位滚轮字段。四个 Report ID 分别携带 X、Y、按钮和滚轮，用例同时检查按键状态保留、未知 Report ID 与截断包，并在宽屏留边模式下双击打开 Tinypad。同一会话切换 Caps Lock、Num Lock 和 Scroll Lock，核对指示灯报告及完成事件。

可单独编译并运行 `tests/stage2-desktop/hid-pointer-host.c`，验证独立侧键、Consumer AC Pan 与音量键共享报告、12 位相对轴的符号扩展、跨字节双轴滚轮、32 键范围、短包、描述符截断、32 位无符号绝对坐标、单轴报告、混合轴同包与分包、不同应用集合的隔离。共享报告用例检查键盘和两个鼠标的非字节对齐字段、同一按键在两个来源之间切换、ID 255 上的相反滚动量、绝对和相对指针的优先级、多个触屏集合切换主触点、恢复时清空状态，以及额外布局容量边界。使用 `python3 tools/gen-hid-pointer.py` 重新生成内核使用的解析器汇编。宿主用例也覆盖笔尖与侧键、离开感应范围、触点有效性和拆分坐标。QEMU 笔与触屏夹具分别向 xHCI 完成路径送入标准 Pen 和 Touch Screen 报告，验证不活动时保持指针位置，以及有效点击能打开 Tinypad。

压力用例覆盖跨 Report ID 的压力转换、最小值和最大值夹取，以及释放后的归零。运行 `check-xhci.py <目录> --bin-dir build/fasm2 --digitizer-only` 可只启动笔和触屏两个 QEMU 夹具，检查实际 xHCI 完成路径中的半量程读数和释放标志。

```sh
python3 tests/stage2-desktop/check-xhci.py build/test-xhci/session \
    --bin-dir build/fasm2
```


### OHCI 和多控制器存储

`python3 tests/stage2-desktop/check-usb1-keyboard.py --both --reports --bin-dir build/fasm2` 在专用内核中让 OHCI 集线器的一次控制请求等到超时。等待期间连续输入 j、v、w，检查六次按下和松开报告均已处理，并核对编辑器里的完整文本。再用普通内核运行 `check-ehci.py --ohci --hub --hotplug`，验证拔出内层集线器后仍能输入完整命令，已拔出的盘不会收到写入。

`python3 tests/stage2-desktop/check-ehci.py --ehci-pair --bin-dir build/fasm2` 使用两块 EHCI，各挂一块地址为 1 的盘。换成 `--ohci-pair` 或 `--uhci-pair` 可检查其他主机。加 `--hotplug` 测试空总线启动后同时连接。脚本检查 lsmod 中的主机数和存储设备数，再验证写保护、换盘、相邻盘内容及关机后的 FAT32 数据。

`python3 tests/stage2-desktop/check-ehci.py --ohci --bin-dir build/fasm2` 在 PCI OHCI 的 1、2 号端口检查开机双盘、只读保护、换盘和写入持久化。串口标记为 `K64-OHCI-BOT-OK`。加 `--hotplug` 可在桌面就绪后同时插入双盘。

`python3 tests/stage2-desktop/check-usb-hosts.py --bin-dir build/fasm2` 用 RAM 盘启动，同机接入 xHCI、EHCI、UHCI、OHCI 各一块 FAT32 盘。检查四个不同的标记文件，再拔掉 usbhd1，分别写入 usbhd3、usbhd2 和 usbhd0。关闭虚拟机后从各自的镜像读取文件，核对编号和内容。

### UHCI 全速存储

`python3 tests/stage2-desktop/check-ehci.py --uhci --bin-dir build/fasm2` 选择 PIIX3 UHCI 的 1、2 号端口。开机双盘场景要求串口出现 `K64-UHCI-BOT-OK`。加 `--hotplug` 在空控制器启动后同时接入两块盘。共用下方 EHCI 的换盘、写保护与持久化断言。

`python3 tests/stage2-desktop/check-ehci.py --uhci-pair --bin-dir build/fasm2` 使用两块独立的 PIIX3 控制器，各接 1 号端口。两个设备都使用地址 1。默认验证开机双盘，加 `--hotplug` 验证两条总线同时接入。关机后分别核对介质内容。

### HID over I²C

- `python3 tests/stage2-desktop/check-i2chid.py --host-only` 在宿主模拟两项深度的接收 FIFO，验证 Intel 和 AMD 时序、重复起始、短帧和超长帧处理、断开、重复报告、超时及寄存器恢复。
- `python3 tests/stage2-desktop/check-i2chid.py --bin-dir build/fasm2` 还会构建隔离内核，模拟 PCI 配置、4 GiB 以上的 BAR 和 DesignWare 寄存器。QEMU 关闭 i8042，未接入 USB 输入设备，通过带编号的报告双击打开 TinyPad。需要 Clang 和 fasm2。修改驱动 C 文件后运行 `python3 tools/gen-i2chid.py` 更新汇编。
- `python3 tests/stage2-desktop/check-i2chid.py --bin-dir build/fasm2 --touchpad` 模拟精密触摸板，检查模式切换、按触点 ID 跟踪、滚动、轻触和拖动。在 QEMU 中用触摸板双击打开 TinyPad，再用 USB 键盘启动 tpreload 和调试板，核对重载结果。测试不覆盖物理总线和固件。

### USB 1.x 输入和周期调度

- `python3 tests/stage2-desktop/check-usb1-keyboard.py --bin-dir build/fasm2` 验证 UHCI，加 `--ohci` 验证 OHCI。关闭 i8042，移除 xHCI，通过目标控制器的集线器鼠标打开 TinyPad，用目标键盘打开集线器上的 FAT32 文件，核对修饰键、方向键、Caps Lock、重复输入和分支拔插。
- 加 `--both --tablet` 并行检查两种控制器，桌面就绪后通过同一条 QMP 连接依次执行 `stop`、`device_add` 和 `cont`。控制器恢复运行后，从集线器枚举绝对定位板，在 1280×768 输出的居中桌面双击 TinyPad。
- `check-xhci.py` 的 `--pointers-only` 用例同时按住 xHCI 和 OHCI 的左键，逐个拔掉设备，再用数位板双击，检查跨总线按键合并和释放。
- `python3 tests/stage2-desktop/check-usb1-keyboard.py --bin-dir build/fasm2 --both --reports` 临时编译一份测试内核，并行验证 UHCI 和 OHCI。保留 QEMU 控制传输和中断传输，强制鼠标使用 Boot 协议，模拟键盘报告模式、编号位图、媒体键和丢失释放包，检查回退及短包处理。
- `INCLUDE="$FASM2_DIR/include" python3 tests/stage2-desktop/check-usb1-periodic.py "$FASMG"` 直接执行两种帧表构造代码和 OHCI 完成链处理，检查调度频率、混合完成、越界地址和循环链。
- `check-ehci.py --hub` 的外层集线器另接键盘，用 lsmod 检查设备类型和数量，确保键盘不占磁盘编号。

### 两级 USB 集线器

运行 `python3 tests/stage2-desktop/check-ehci.py --uhci --hub --bin-dir build/fasm2`，也可将 `--uhci` 换成 `--ohci`。两个盘分别位于 1.1 与 1.2.1。增加 `--hotplug` 后从空控制器启动，接入两级集线器，换盘后拔掉内层集线器。检查旧路径写入失败、另一块盘仍能读写、接回分支后能读取新盘标记。

### EHCI 高速存储

`python3 tests/stage2-desktop/check-ehci.py --bin-dir build/fasm2` 通过现有桌面 RAM 盘引导，在独立 EHCI 控制器的 1、4 号端口接入只读和可写 FAT32 数据盘。默认检查串口 `K64-EHCI-BOT-OK`。加 `--hotplug` 时以空控制器启动，进桌面后暂停虚拟 CPU，同时接两块盘再恢复运行。两种场景均验证实际文件内容、写保护、第一块盘换盘后第二块盘的可用性和写入持久性。退出后用 FAT32 模型检查数据未串盘。与 xHCI 上的 USB 2.0 Hub 测试分别运行。

`check-ehci-transfer.py` 接受 fasm2 汇编器路径，运行实际 QH、qTD 构造代码，模拟控制器完成事件。覆盖控制阶段、批量 IN/OUT、短包、异常残余长度、STALL、端点切换位和恢复。宿主需支持 x86-64 或 Rosetta。

### USB 2.0 Hub

运行 `python3 tests/stage2-desktop/check-xhci.py /tmp/k64-hub-power --bin-dir build/fasm2 --hub-power-only`。夹具模拟独立端口开关。启动时四个端口分别已供电、未供电、有过流变化、正在过流，只有第二个端口应收到上电请求。随后注入鼠标持续掉电、键盘单次采样抖动和排队重连期间的过流，检查启动期过流锁定仍然生效，且过流端口不再占用重连队列。核对实际供电请求、等待时间、设备槽释放次数和诊断行，再通过鼠标打开 Tinypad 并用同一 Hub 上的键盘输入。使用 `--bin-dir build/usb-diag --dual-diagnostic-only` 验证双主控诊断行及第二块控制器的 Hub 热插拔。

`python3 tests/stage2-desktop/check-xhci.py /tmp/k64-hub-tt --bin-dir build/fasm2 --multi-tt-only` 给 QEMU 的全速 Hub 加入高速 Multi‑TT 描述符夹具，检查发出的接口请求与 xHCI Slot Context。两个会话分别覆盖接受切换和产生真实 STALL 后退回共享 TT，两级 Hub 用例在启动和热插拔时分别注入首次识别失败，检查重试路由、上游 TT 和鼠标双击。共享 TT 用例在启动及前两次运行时采样注入过流标志，提前复位会让用例失败。标志清除后，鼠标应能双击打开 Tinypad。

```sh
python3 tests/stage2-desktop/check-usb-storage.py build/test-usb-hub \
    --bin-dir build/fasm2 --hub
```

QEMU 在无 8042、无 RAM 磁盘的场景中挂接两级全速 Hub，启用各自的端口供电。键盘和 BOT 磁盘连接到第一级 Hub，鼠标连接到第二级 Hub。用例用鼠标打开 Tinypad，从 USB 磁盘读取文件，键盘修改后保存，并在 QEMU 退出后逐字节核对文件。运行中拔出磁盘后，重复打开刚才读取的文件必须失败，编辑器中已打开的内容保持可用。持续轮询后拔出级联 Hub，检查指针退出、外层键盘继续工作和受影响设备槽释放。接着在空的下游端口接入替换鼠标，并插入另一块 FAT32 磁盘，确认新鼠标响应、原卷号可以重新读到新盘里的内容。另一场景检查桌面启动后插入的 USB 磁盘可与 RAM、VirtIO 盘共存，拔出只撤销 USB 卷。用例需要支持 `usb-hub,port-power=on` 的 QEMU。

根端口替换鼠标和运行时接入 Hub 后枚举其下游鼠标，由 `check-xhci.py` 一并验证。

### USB BOT 磁盘

`--superspeed` 用 QEMU 跟踪根端口复位和端点启用。冷启动从已训练链路的 USB 磁盘进入桌面，并检查端口没有再次复位。热插拔时夹具让第二块磁盘进入 Warm Reset 分支，确认控制器完成复位后可读取新盘。两块磁盘的 Bulk In 和 Bulk Out Endpoint Context 均检查 `Max Burst Size=15`，对应设备声明的每次突发最多 16 个包。

```sh
python3 tests/stage2-desktop/check-usb-storage.py build/test-xhci/superspeed \
    --bin-dir build/fasm2 --superspeed
```

用例从独立 EFI 介质启动，关闭 8042，省去固件 RAM 磁盘和 VirtIO 磁盘，然后挂接 USB 键盘、鼠标和 USB BOT 磁盘。只读场景验证应用装载、文件读取、拒绝保存及介质拔出，并逐字节核对镜像。可写场景覆盖原文件和另存新文件，核对主副 FSInfo 的分配提示均已清除，再从相同磁盘冷启动并重读两份内容。

```sh
./build_fasm2.sh
python3 tests/stage2-desktop/check-usb-storage.py build/test-usb/session \
    --bin-dir build/fasm2
python3 tests/stage2-desktop/check-usb-storage.py build/test-usb/reset \
    --bin-dir build/fasm2 --fault-recovery
python3 tests/stage2-desktop/check-usb-storage.py build/test-usb/aliases \
    --bin-dir build/fasm2 --aliases
python3 tests/stage2-desktop/check-usb-storage.py build/test-usb/dual --bin-dir build/fasm2 --dual-hosts
python3 tests/stage2-desktop/check-usb-storage.py build/test-usb/luns \
    --bin-dir build/fasm2 --luns
python3 tests/stage2-desktop/check-usb-storage.py build/test-usb/large \
    --bin-dir build/fasm2 --large
python3 tests/stage2-desktop/check-usb-storage.py build/test-usb/removable \
    --bin-dir build/fasm2 --removable
```

故障夹具在隔离构建中让 GET MAX LUN 返回 STALL，检查默认控制端点复位后仍可访问 LUN 0。随后改写一次读取的 BOT 状态包签名，检查本次打开失败、再次打开成功。
设备路径夹具同时挂载 `/usbhd0` 和 `/usbhd1`，分别写入并校验宿主镜像。拔出首盘后，原生探针检查其旧文件和设备目录句柄返回 I/O 错误。Shell 从第二块盘回读原数据，再验证替换盘沿用首盘的路径。`--dual-hosts` 把两块盘接到不同控制器的 3 号端口，再把替换盘接到第二块控制器的 4 号端口，回读三份宿主镜像。
多 LUN 夹具用 QEMU 的 `usb-bot` 接口连接三个 SCSI 逻辑单元。它检查前两个 LUN 分别落盘、第三个 LUN 保持只读，以及拔掉接口后两个 LUN 的旧句柄失效。[QEMU USB 文档](https://www.qemu.org/docs/master/system/devices/usb.html)
大磁盘用例创建稀疏 GPT 镜像，唯一可挂载的 FAT32 分区从 LBA 2³² 之后开始。用例从该 USB 磁盘引导并写入文件，再只读取宿主镜像的分区范围做字节核对，最后冷启动回读。
换卡用例以空槽和另一块有数据的 LUN 启动。保留 USB 接口，用 QEMU 监控命令插卡、弹出及直接换卡。检查 `/usbhd0` 恢复后的内容、旧卷的文件和目录句柄失效，以及同接口另一 LUN 的旧句柄仍可读取。[QEMU Monitor 文档](https://www.qemu.org/docs/master/system/monitor.html)

### PCI NVMe

```sh
python3 -B tests/stage2-desktop/check-nvme.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-nvme-recovery.py --bin-dir build/fasm2
```

两个用例仅访问临时镜像。第一个需要支持稀疏文件的宿主文件系统。按照 [QEMU NVMe 文档](https://www.qemu.org/docs/master/system/devices/nvme.html)配置独立命名空间。使用无桌面 RAM 盘的固件启动，跳过空命名空间，再用 ID 9 的 SSD 进入桌面。在 HDD Info 查看序列号、队列深度、命名空间和健康日志，随后用 Tinypad 保存文件。两次启动分别使用 512 字节 MBR 盘和 4 KiB GPT 盘，后者的 FAT32 分区在 2 TiB 以后。FAT32 卷本身仍采用 512 字节扇区。

用四核 RAM 盘启动第三次，接入两个控制器、三个命名空间，按 /nvmeN/1/ 的路径读回文件并另存到第三个卷。宿主独立检查各分区文件和保护区。检查 QEMU 队列跟踪时，跳过固件自身的命令，验证内核建立 I/O 队列、读取健康日志、绕回队列及最后一次写入后的 Flush。

第二个用例使用单独构建的测试内核，模拟从 PCI D3hot 返回 D0 时丢失 BAR。用真实 QEMU 设备检查 4 KiB MBR、跨四个逻辑块的非对齐写入、前后扇区保留、只读拒写、边界及错误恢复。错误分支只放宽一次读取的内核容量检查，要求设备拒绝请求，用户缓冲不变，随后正常读取。不会向越界地址发写命令。

### PCI SDHCI

`python3 tests/stage2-desktop/check-sdhci.py --bin-dir build/fasm2` 用运行 PIO 的 SDSC 字节寻址卡检查外挂 FAT32，用运行 ADMA2 的 SDHC 块寻址卡检查无固件 RAM 盘启动。两种镜像均在桌面写入后冷启动回读，并在宿主校验分区表和文件内容。写保护用例在隔离内核中注入 CSD 写保护位，核对读取成功、保存失败和磁盘内容完整。ADMA2 夹具通过块设备入口读写 65 个扇区，检查跨分块的数据完整性，并使用 QEMU 跟踪确认发出了多块读写命令。

总线模式检查跟踪 SCR、ACMD6 和 CMD6，核对 SDHC 主控切换到四线、High Speed 及 50 MHz 时钟。SDSC 用例关闭主控的 High Speed 能力位。写保护夹具同时注入一次四线切换失败，确认驱动重新枚举后以单线模式继续读卡。

热换卡探针用私有表跨桌面循环保留文件描述符，每次轮询前恢复到文件系统工作表，让拔卡处理路径负责作废旧句柄。夹具从空槽启动，使用 QEMU 运行时介质更换插入 SDSC、拔出后替换为分区起始位置不同的 SDHC。检查卷号复用、拔卡后路径消失，以及从原卡打开的文件句柄在新卡挂载后仍返回 I/O 错误。

同一个会话随后启动 Files，在 SD 卷打开删除对话框再弹出介质。用例检查 Files 返回系统卷、移除 SD 卷入口，并在再次插卡后显示入口和卡中的文件。

### PCI IDE 总线主控 DMA

`python3 tests/stage2-desktop/check-ata.py` 用 QEMU 跟踪核实超过 LBA28 范围的 FAT32 读写确实使用 DMA，并检查写入内容跨通道重启仍可读取。`--dma-recovery` 在隔离构建中模拟内存不足，验证 130 扇区按 64、64、2 读取。恢复分配后核对 DMA 和 PIO 读写 258 扇区的内容和命令数，LBA28 分为 256 和 2，LBA48 使用一条命令。随后注入一次 DMA 完成错误。失败请求不得改写调用者缓冲，下一次读取应使用 PIO，HDDInfo 应显示当前模式。

加 `--slow-ide` 会限制 QEMU IDE 数据盘的读写操作速率。用例继续检查 DMA、写入后的冷启动读回，以及宿主直接读取磁盘时的内容。`--dma-recovery` 同时验证启动时的轮询时钟校准成功，并检查回退 PIO 后 258 个扇区的读写、命令数和写入边界。


## IconEdit

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 1 iconedit` 从 Graphics 菜单启动应用，调整窗口到紧凑布局、最大化再还原，核对画笔落点和撤销历史。按原版 CUR 文件的调色板、掩码及热点检查七个工具光标。检查倒序调色板的首尾色块和边界、渐变亮度位置与连续取样、最近用色、系统取色器输入和取消、两色共享取色历史。用 Q 取样时检查 Esc 取消后保留重做记录，确认后只增加一次撤销。Ctrl+T 检查第二色在四种背景上的透明预览。Ctrl+Shift+S 另存为 BMP 后，独立读取文件并比对调整尺寸后的图像。测试覆盖 BMP 加载及错误回退、左右键绘制、翻转、旋转、平移、撤销重做、矩形和区域填充、剪贴板复制粘贴、裁剪、调整画布、清空、重读和背景平铺。宿主用 Pillow 解码指定路径的 BMP、PNG 和自动编号 PNG，逐像素比对。

选区用例通过渐变 BMP 检查反向拖框的高亮，再逐像素核对未着色的实时预览。覆盖普通拖动和 Shift 拖动、移动到原点、整次拖动撤销、局部循环平移、翻转、旋转、删除、贴边矩形旋转、全选和粘贴后拖动。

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

`python3 tests/stage2-desktop/check-xcf.py --bin-dir build/fasm2` 通过文件关联打开多图层 XCF，核对隐藏层、负偏移、蒙版、图层不透明度及 Multiply 的合成像素。用例另检查原始索引色、多分块 RLE 灰度、同目录浏览、zSea 加载，以及错误图层指针和截断数据后仍可查看上一张图像。夹具给 QEMU 分配 256 MiB，供 RAM 盘、2048×1536 显示缓冲和解码堆共同使用。

## WebView 排版与纯文本

在支持 x86-64 程序的宿主上，可用以下命令独立检查 WebView 的文字定位、UTF-8 复制和查找。脚本用 fasm2 汇编浏览器实际使用的 `text-records.inc`，再用 C 构造排版记录，覆盖空页面、双倍字号、跨行、内部图标、俄文大小写、不可断空格、重叠匹配、126 字节查询、500 个匹配项和 5 万个字符。临时文件自动清理。

```sh
INCLUDE="$PWD/../fasm2/include" python3 tests/stage2-desktop/check-webview-text.py ../fasm2/build/fasm2-bootstrap/fasmg-macos-x64
```

桌面 CI 通过 `run-app-checks.py --jobs 1 webview` 运行完整浏览器用例，包含本地 HTTP 对端。先由转换服务写入 Cookie，再检查另一端口的页面、CSS 和图片仍可复用缓存，随后检查带本站 Cookie 的请求绕过缓存。`webview` 还检查地址栏拖选、反向选择、剪切、复制前缀、替换后缀和中文宽字符。粘贴多行文本失败后，原选区应继续高亮。Ctrl+F 查找栏会检查反向拖选、剪贴与命中数更新，以及剪切和恢复单个中文宽字符。

集中回归时，`webview` 的 SELECT.HTM 用例从链接开始拖选，通过地址栏验证剪贴板文本，反向拖选后从右键菜单复制，再粘贴到查找栏。用例检查当前和其他匹配项的颜色、Shift+F3 和 Shift+Enter 回绕、鼠标切换匹配项、长查询滚动、俄文粘贴和全选多行文字。`CJK.HTM` 检查中文查询的选区和剪贴板操作，`FIELDS.HTM` 检查焦点移到表单后查询栏是否保留。

`webview` 用例通过 Ctrl+E 打开 APP.INI，检查默认搜索和 Ctrl+Enter 强制搜索生成的地址。测试盘没有配置外部代理，搜索应提示 HTTPS 不可用。回环服务保持请求未完成时，检查地址栏下方的进度条，再按 F5 取消。SIZED.HTM 使用固定颜色的 GIF，按像素检查懒加载来源、候选图、单边缩放、CSS 宽高、最大宽度及后续文字位置。远端 GIF 用例还要求双后缀移除后保留查询参数。

`webview` 用例通过 Files 打开长 UTF-8 文件名，分别用 Backspace 和 Delete 删除一个俄文字母，再检查新页面标题。另一组目录的路径超过 2048 字节，页面通过相对地址加载 GIF 和 DOCX。测试检查地址栏剪切、粘贴、重复粘贴超长时保留原值，以及前进和后退后恢复的文档正文。

运行 `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 dl`，用宿主回环 HTTP 服务验证测速。服务分八块发送 38,912 字节，检查结果字节数、重试请求和截断响应报错，并确认没有保存 speed.zip。

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 3 webview httpget dl` 从桌面验证列表编号、分隔线、删除线、行内颜色和右对齐的实际像素，并核对本地和 HTTP 纯文本保留标签、实体和换行。HTTPGet 和 Downloader 使用同一 HTTP 响应解析器。

WebView 表格用例按实际像素位置核对自动列、固定像素列、百分比列、表头对齐、不同列数的行和省略结束标签的排版。用例也检查嵌套表格内容留在原单元格，以及表格后的正文恢复原边距和颜色。

同一 WebView 用例还检查本地、HTTP 和内嵌 GIF，验证内嵌 PNG、无填充的 Base64、无效数据的替代文本，以及 `data-large-image` 与 `data-src` 的地址优先级。

字符编码用例核对 Windows-1251 的 HTML 声明和图片替代文字、CP866 纯文本和框线字符、XML 的 KOI8-R 声明、KOI8-U 的乌克兰语字形及 UTF-8 BOM 的优先级。HTTP 用例确认响应声明优先于 HTML 声明，手动切换用例检查浏览历史能恢复所选编码。

同一用例核对 Windows-1252 的重音字母、欧元符号和省略号，验证本地及 HTTP 页面能在独立的标签页显示源码、浏览历史恢复显示模式、相对 iframe 链接、带 BOM 的 Internet Shortcut 以及快捷方式循环的退出条件。

WebView 的图片链接夹具检查 Tab 聚焦后自动滚动、Ctrl+Enter 新标签、Ctrl+单击和 Shift+中键新窗口。链接操作和剪贴板用例一起跑可用 `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 3 webview clipboard dl`。WebView 用例在 `RADIO.HTM` 检查方向键跳过禁用项、首尾循环、无名单选框相互独立、图片标签切换复选框。另检查表单控件、文字标签和折叠标题的手形指针，以及文字和图片链接悬停时原版手形光标的像素、`alink` 颜色、底栏地址及移开后的恢复。再操作右键菜单、键盘选择和图片中键，确认剪贴板中的实际路径、独立窗口与标签页、跨页面锚点及 Downloader 在 FAT32 上写入的内容。

用 `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 3 webview cedit dl` 验证浏览器与编辑器、下载管理器的联动。WebView 用例确认 Ctrl+N 和 Ctrl+J 打开相应窗口，F2 直接打开本地文件，两次编辑同一个 HTTP 页面会留下两个与服务器响应正文逐字节一致的 FAT32 副本。F11 隐藏图片时保留替代文本，测试服务记录到的只有页面请求，再按 F11 会恢复图片。

`check-webview-text.py` 直接编译 C-- 历史和标签页模块，验证新建、切换、关闭和缓冲区复用。历史页夹具用七条 4095 字节的地址检查 HTML 转义、翻页链接、刚好写满和差一个字节时的边界。`check-http-proxy.py` 编译同一份地址栏及 Cookie 处理源码，检查多响应、主机和端口隔离、Secure 过滤、Max-Age 删除及容量限制。测试分配器每次扩容都移动内存，也能模拟分配失败。用例覆盖 301 条访问记录、4095 字节地址、重复访问、后退后另开分支和释放。QEMU 的 `check-webview.py` 在独立标签页连续打开 9 个本地页面，验证历史翻页、从旧记录打开页面再返回，以及一路退回首页。

资源缓存测试覆盖宿主和 QEMU。`check-http-proxy.py` 用 fasm2 编译实际缓存代码，由 `webview-cache.c` 模拟扩容失败和内存搬移，检查 8 MiB 总预算、256 KiB 图片边界、样式表保留顺序、64 位过期时间及刷新后的空间回收。页面缓存使用同一份汇编输出，检查四个槽位的轮换、最长 URL、256 KiB 正文、编码和刷新。`webview-disk-cache.c` 用模拟文件系统检查索引更新失败回滚、同地址不同类型、过期、孤立文件清理和非法路径。另测两个 URL 的资源大小与过期时间相同且第一个文件丢失的情况，确认第二个网址的内容不会从第一个网址读出。`check-webview.py` 在 QEMU 内创建 33 MiB 的 tmp0，连续打开两个共享 14 张图片和一个样式表的页面，再通过 Ctrl+N 打开新进程。检查两个窗口的渲染像素和 HTTP 请求列表，第二个进程应只请求主文档。

启动参数用例从 Run 使用 `/sys/network/webview` 和 `webview` 连续打开本地文件，检查新标签页以及关闭后的原页恢复。`-source` 和 `-new` 单独打开窗口。网络用例还通过剪贴板传递长地址，核对 Run 转发至已有窗口、Shell 使用 `-new` 打开新窗口及服务端收到的完整路径。

WebView 下载用例先通过链接菜单保存 `LINK.BIN`，再访问大于 256 KiB 的同名文本附件。核对 DL 的完成提示、FAT32 上新旧文件的内容和服务端请求次数。随后提交表单，核对分块返回的二进制文件，确认没有追加 GET 请求。最后让服务端提前关闭连接，检查 DL 的中断提示和下载目录。页面加载还覆盖了 103 临时响应携带附件头的情况。

独立下载用例中，服务端先发 13 字节且不声明长度。等待 DL 显示接收进度后，让 WebView 打开另一页并退出，再放行剩余数据和 FIN。核对文件完整且服务端只收到一次下载请求。

页面右键菜单用例在普通文本和页面空白处打开菜单，检查标签和快捷键、悬停高亮、回车、方向键循环、右下角定位和 Esc 关闭。用两个本地页面验证前进和后退，打开源码标签页后返回，再核对 CEdit 收到的文件名。

同一 WebView 用例检查 Ctrl+H 和菜单打开的标签页历史、Shift+Tab 切换标签页，以及 Ctrl+方向键的前进后退。HTTP 夹具使用带 `&amp;` 字面量的长查询参数，检查历史页的可见文字和再次打开时服务器收到的完整地址。

地址栏用例输入带端口且省略协议的地址。中键关闭位于当前标签页左侧的后台标签，确认当前锚点仍然可见。HTTP 夹具核对关闭后台标签时的请求次数，并延迟一个响应以检查 F5 取消和工具栏重新加载。

DOCX 夹具覆盖 Store 和 DEFLATE 两种 ZIP 成员、Word 正文的段落和制表符、Ctrl+U 源代码、F2 的 XML 副本及原生文件关联。缺失主 XML 和解包后超过 256 KiB 的文档返回错误。测试从 FAT32 检查 XML 副本的原始字节，并核对临时解包目录已清理。

格式夹具逐像素检查粗体、斜体、下划线、删除线、文字颜色和右对齐，也核对关闭样式后正文恢复普通字形。表格探针检查三列不等宽、横跨前两列的单元格、第三列在两行间保持对齐，以及表格后的正文位置。

纵向合并夹具覆盖缺省与显式续接、横纵组合并、被合并区域内的嵌套内容、失配和孤立续接。像素探针核对相邻列的位置、跨行文字占用的高度，以及合并在表格末行结束时后续正文的位置。

长地址用例将 WebView 复制的 URL 粘贴到桌面 Run 和 Terminal。Run 用例覆盖 Ctrl+A 替换、Home 定位及插入程序名，Terminal 用例粘贴超过 1024 字节的地址并从 Shell 启动应用。宿主 HTTP 服务核对这两条路径收到的完整查询字符串。

## zSea 图像查看器

`python3 tests/stage2-desktop/check-zsea-bmp.py --bin-dir build/fasm2` 检查压缩和位域 BMP 浏览、打开失败后保留画面、旋转及 PNG 导出的像素内容。

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 zsea kiv-png kiv-jpeg` 验证 Graphics 菜单启动 zSea、文件信息、四种目录排序、缩放档位、全屏和选项保存。日期用例在 FAT32 目录中写入独立的修改日期，核对日期顺序。选项用例核对取消后不保留更改、配置的方向键步长、预览文件名、PNG 双线性缩放及垂直翻转的像素，以及重启应用后恢复设置。两个 KIV 用例验证共用的 PNG、JPEG 和 XBM 解码。

zSea 专项还检查全屏翻页及首尾定位、退出后缩放恢复、小键盘操作和左右 Ctrl+O 打开文件。壁纸测试验证独立窗口的拖动、重复激活、关闭和主窗切图，再按像素检查平铺、拉伸、横纵裁剪和自定义居中底色，核对缓存与配置。

## 剪贴板与大选区

宿主机可直接检查汇编转换函数，要求能执行 x86-64 程序的 macOS 或 Linux、C 编译器以及本地 fasm2。以下示例使用 macOS 上的引导汇编器。

```sh
INCLUDE="$PWD/../fasm2/include" python3 tests/stage2-desktop/check-clipboard-codec.py ../fasm2/build/fasm2-bootstrap/fasmg-macos-x64
```

脚本在临时目录汇编应用共用的转换函数，用 Python 编码表对照 CP866、Windows-1251 和 KOI8-R 的全部字节、UTF-8 回转、边界容量及非法序列。失败时同时核对输入不变。该检查不需要磁盘镜像。

- 原生探针检查无效编码写入、快照返回编码、两字节与三字节 UTF-8 转换和失败时源缓冲区内容。
- `check-cedit.py` 在不同进程之间复制俄文，分别检查 CP866 的 CRLF 文件和 UTF-8 的 LF 文件实际保存字节。

- `check-native.py` 的 Ring 3 探针分别写入 8192 字节文本和原始数据，在第 4088 字节的分页边界两侧取样，检查版本过期时目标不变、缓冲区不足、末字节回读、失败操作不通知，以及事件合并和掩码保留。
- `check-classic.py` 使用 Tinypad 整篇剪切并恢复 `/EXAMPLE.ASM`，另存后按 LF 规范化结果逐字节比较。
- `check-clipboard.py` 在查看器保持打开时从 Base Converter 复制，再检查历史列表。另覆盖 F4 打开 Tinypad 和拒绝过期版本。
- `check-cedit.py` 使用随系统提供的 `SYSFUNCS.TXT` 检查整篇剪切、粘贴和连续两次撤销。该文件超过旧版每标签页的 80 KiB 撤销容量。

## Shared resources

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 reshare` 从 Development 菜单启动查看器，逐像素校验四个共享资源标签页，并确认关闭窗口后重新打开仍能访问资源。

`check-native.py` 的普通 ABI 用例另外覆盖多页共享区的尺寸检查、跨进程只读映射、禁止执行、创建者关闭后保留现有映射、进程故障后的引用回收和再次创建时的清零。

## Files 和 Classic KFM 的文本编辑

CI 中的 `files-edit-model` 直接调用 Files 的输入、点击和绘制函数，覆盖双列字符的鼠标定位、Shift 正反向选择、局部剪切粘贴、字符边界和 4095 字节上限。`kfm-batch-model` 检查只替换文件名主体时保留扩展名。两个模型均在宿主运行，不需要构建镜像。

`check-files-batch.py` 的桌面用例在 F2 预填的中文文件名中插入字符，再通过 F4 将原名粘贴为新文件的内容，宿主按 VFAT 长名和 UTF-8 字节核对结果。`check-runod.py` 检查另存为拒绝 `bad/name`，以及新建和确认替换流程。

## Classic KFM

`check-kfm.py` 在测试卷加入 `/AAC/中文.TXT`。窗口放大后，逐像素比较改名框里的两个 16×16 字形，用鼠标在中间插入 x，再从宿主按 VFAT 长名读取 `中x文.TXT` 并核对内容。宿主编辑用例还检查双列字符的中点点击与列宽不足时的截断。

维护字库时可运行 `python3 tools/gen-cjk16.py /path/to/unifont-16.0.04.hex.gz --check`。脚本验证原始压缩包的 SHA-256，并逐字节比对仓库内的点阵。去掉 `--check` 可重新生成字库。

`check_name_editor` 和 `check_named_transfer` 覆盖未标记时编辑目标名、标记后批量确认、UTF-8 字符删除、长名称滚动、取消、无效名称、目标重名以及普通文件、大文件和目录的改名复制与移动。`check-kfm.py` 在窗口放大后用鼠标取消一次 F5，再点到扩展名前插入字符并确认，最后用 F6 替换整个名称。宿主检查两个目录中的文件名及文件内容。

`tests/stage2-desktop/kfm-batch-host.c` 的 `check_large_panes` 模拟双栏各加载 12,000 项，检查重排、刷新和返回上级后的光标位置，再限制堆大小检查截断、另一栏的名称和内存回收。`check_info` 模拟 24 层嵌套目录，交替使用长名和短名，在子目录后放置文件，核对返回上级时没有重复统计或遗漏。另查中止后关闭全部句柄，以及某一层打不开时继续统计其他标记项。

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 kfm` 从 System 菜单进入 File Managers，再启动 Classic KFM。用例检查左右栏独立浏览、选卷、按大小排序和目录统计，并在宿主核对批量复制、移动目录树、新建文件夹、取消及确认删除的 FAT32 结果。F9 用例检查键盘打开对话框、取消、从底部按钮创建空文件，以及同名时保留文件内容。 用例还逐像素核对原版工具栏和 6×9 字形，检查非活动栏独立排序、工具栏复制及 Shift+F6 重名保护。改名成功后从 FAT32 卷核对新旧路径和文件内容，最后拖大窗口并检查右栏路径和重命名弹窗位置。

`atapi-tray` 用例另从 KFM 选盘菜单操作 IDE 托盘，并检查恢复后打开相应卷。

## MidAMP

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 1 midamp` 从 Multimedia 菜单启动播放器，读取含有独立速度轨和运行状态的 MIDI，验证播放、暂停、移调、损坏文件拒绝和播放列表保存。QEMU 扬声器录音由宿主独立测量音高。

同一用例通过 Files 文件夹选择器导入扩展名大小写混合的 `.KAR` 和名称超过 256 个 UTF-8 字节的 MIDI，回读 MIDAMP.LST 核对路径，再双击播放并从扬声器录音中识别 SMPTE 音轨。用例还验证了暂停时切换时间显示、Shift 选择范围、Ctrl 取消一项、删除后的列表持久化，以及暂停曲目移到新位置后继续播放。host 分组的 `midamp-timebase` 检查四种帧率的精确播放时长、速度事件处理和非法时间基准的拒绝。

标题栏的卷起按钮保留暂停位置。用例从 Run 验证 `midamp w /original/song.mid` 加载后等待，以及 `midamp h /original/song.mid` 卷起播放并在曲目结束后关闭窗口。

## Pixie Audio

`python3 tests/stage2-desktop/check-pixie.py --bin-dir build/fasm2` 验证独立帮助窗口、迷你窗口拖动、滚动条和翻页键、Multimedia 菜单、WAV 关联、目录列表、指定曲目优先和自动换曲。第二首播放的 WAV 文件名超过 256 个 UTF-8 字节，覆盖目录枚举和隐藏播放器的参数传递。宿主从 QEMU 录音核对音调顺序，从 FAT32 镜像核对列表移除、取消删除与确认删除的结果。测试从旧版 `PIXIE.INI` 启动，逐像素核对原版播放条和紧凑皮肤，拖动两个模式的窗口并在重启播放器后检查各自的位置及目录。

## C-Media CMI8x38

`python3 tests/stage2-desktop/check-cmi8x38.py --bin-dir build/fasm2` 在隔离内核中用 QEMU PCI 测试设备提供配置空间，并用寄存器夹具模拟 CMI 原生 DMA 游标。用户态探针通过实际 PCM 系统调用提交音频。夹具检查 48 kHz 和模拟混音器编程、单声道展开、DMA 环回卷、无效游标后的停机与下一次立体声播放。

## ForteMedia FM801

`python3 tests/stage2-desktop/check-fm801.py --bin-dir build/fasm2` 在隔离内核中用 QEMU PCI 测试设备和 FM801 寄存器夹具，验证驱动探测、AC’97 主通道、48 kHz 双缓冲 DMA、两个周期边界、单声道展开，以及无效 DMA 计数后的立体声恢复。数据经用户态 PCM 系统调用提交。真机模拟输出仍需验证。

`python3 tests/stage2-desktop/check-emu10k1x.py --bin-dir build/fasm2` 通过相同的原生 PCM 测试程序验证 CT0200 的模拟路由、AC’97 初始化、三路 IEC-958 状态、启停时其他通道触发位的保留、28 位 DMA 列表、环回卷、单声道展开及无效游标后的立体声恢复。

`python3 tests/stage2-desktop/check-geode-ac97.py --bin-dir build/fasm2` 并行启动 CS5535／AD1819A 和 CS5536／AC’97 模型。用例核对 PCI 绑定、编解码器速率、PRD 循环跳转、单声道展开和 DMA 错误后的立体声重启。

## SiS 7012 AC’97

`python3 tests/stage2-desktop/check-sis-ac97.py --bin-dir build/fasm2` 用隔离内核把 QEMU 的 AC’97 设备接到 SiS 路径。夹具交换状态与剩余计数寄存器，校验模拟输出门控及以字节计的 DMA 描述符，再交给 QEMU 的 AC’97 DMA 播放。宿主录音核对连续八段音调、左右声道及原版 KPCK 样本波形。实体控制器仍待验证。

## VIA AC’97

`python3 tests/stage2-desktop/check-via-ac97.py --bin-dir build/fasm2` 用隔离的 QEMU PCI 寄存器夹具运行 VT82C686、VT8233A 和 VT8251 三个变体。测试程序通过原生 PCM 系统调用提交数据，夹具按驱动实际写入的描述符读取 DMA 样本，核对 AC-link、各变体的输出格式、单声道展开、环回卷、VT8251 的环末重启动作和故障后恢复立体声。实体模拟输出仍待验证。

## GOP 宽屏与像素格式

六组 CTA 首选列表用例均保留 1920×1080 基础时序。检查跨扩展选择 3840×2160，引用后续 CTA 块的第三个详细时序得到 2560×1440，跳过不支持的引用，显式选择基础块时序，以及长度越界、校验错误和中间扩展损坏时的回退。按最终帧的实际尺寸与桌面像素判定。

DisplayID 用例由 fasm2 组装测试引导器，注入 EDID 基础块、CTA 和 DisplayID 扩展。验证 Type I 的 2560×1440、Type VII 首选 3840×2160、基础块与 CTA 的优先级、无首选标记时的回退，以及内层校验错误、块越界、不完整时序、隔行和修订 2 的颜色标志。各次启动在短路径临时目录内创建 ESP，退出后保留日志和帧截图。

用例在 QEMU 标准 VGA 上逐像素核对 800×600、1920×1080、2560×1440、3840×2160 和 3200×2400 下的桌面与留边。允许 4K 输出的环境分别注入 1080p 首选模式和仅由探测协议提供的 1080p EDID，确认两条路径都能选中 1080p。其他用例验证缺失或无效 EDID 的回退、模式切换失败时尝试其他模式，以及 RGBX 物理红蓝通道顺序。

4K 与 RGBX 用例还连续移动光标，检查新位置的缩放像素和旧位置恢复后的背景。4K 用例在同一启动中通过 `Ctrl+Alt+F9` 切换三种视口，逐像素检查画面、清空或重绘留边以及安全区中的局部刷新。16:9 的铺满和安全区用完整 Home 原图作为默认背景，等比模式仍使用旧的 4:3 裁片；宿主从原始 PNG 独立解码并叠加快捷方式作为期望。另用只有 USB 键盘和平板的 GOP 夹具，从安全区缩放后的物理坐标点击底部开始菜单。模拟器不能重现实体显示器的过扫描或测量真机帧率。

另用 `check-packaged-desktop.py --resize` 启动发布镜像。确认桌面六处像素匹配原版素材后，再比较 140 个键盘事件前后的桌面。比较失败时，CI 在 failures/desktop 下保留 initial.ppm.gz 和 keyboard.ppm.gz。随后通过 RFB 调整 VirtIO GPU 的扫描输出，覆盖长宽比变化、901×677 的奇数尺寸、4096×3072 大尺寸和恢复原尺寸。每次调整后逐像素比较静态区域。任务栏时钟可能跨分钟，比较时跳过时间文字。CPU 负载条允许高度变化，逐行检查红绿颜色、填充方向和缩放后的行边界。

```sh
./build_fasm2.sh
python3 tests/stage2-desktop/check-gop-scanout.py build/gop \
    --bin-dir build/fasm2
```

## MiniZip

`python3 tests/stage2-desktop/check-minizip.py --bin-dir build/fasm2` 在普通桌面镜像里通过 Run 和 Shell 的 `run -c` 启动 MiniZip。宿主使用 Python ZIP 读取器核对跨块 DEFLATE、不可压缩数据、空文件、带空格的文件名、直接存储、ZipCrypto、追加后保留旧条目与注释，以及输入文件缺失时保留原归档。同一用例还检查 MiniUnz 的目录恢复、扁平解压、传统加密、多块数据、错误密码、越界路径和 CRC 失败后保留原文件。修改 C 源码后用 `python3 tools/gen-minizip.py` 更新 fasm2 包含文件。

## QEMU Unarchiver Unz

运行 `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 unz`。通过两个浏览按钮选择归档和目标目录。测试文件 `fixtures/unz-password.zip` 由 Info-ZIP 生成，第一项未加密，后两项分别为存储和 DEFLATE，测试密码为 `pass`。用例核对密码遮挡、取消、输错后的文件状态、重新输入、单项和批量解压，以及 FAT32 修改时间。

用例在同一进程中从较大的归档切换到只含一个长名称成员的 ZIP，解压后核对完整 UTF-8 路径和文件内容。下列命令用于手动观察。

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

## 进程热键和文件复制

- `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 2 numcalc copy2` 用 QMP 注入两次连续 NumLock，确认分别启动两个计算器，并检查单实例、修饰键过滤与焦点变化。Copy2 在独立盘验证跨簇文件、空文件、重名确认、自复制和缺失源文件。
- `check-native.py --cpus 4` 的线程探针检查结束阻塞线程、跨核终止另一进程的工作线程，以及复用槽位后旧 TID 失效。自定义栈用例覆盖 64 KiB 栈、32 KiB 深度、预置栈数据、非法边界和退出后复用。

## 皮肤与汇编语法高亮

- `python3 tests/stage2-desktop/check-mv.py --bin-dir build/fasm2` 检查 MeView 的 BMP 位深、RLE8、坏文件、独立文件窗、信息窗拖动后的失焦、重新激活和关闭与超大壁纸。测试盘额外提供 BOOT 模式所需的 BMP。
- `python3 tests/stage2-desktop/check-slovarik.py --bin-dir build/fasm2` 检查原版词典、检索、切换词典和 CP866 俄文词典文件名重新加载。
- `python3 tests/stage2-desktop/check-planet-v.py --bin-dir build/fasm2` 用临时 SAS.Planet 缓存检查平移、缩放、跨层补图、大坐标、书签保存、窗口最大化和恢复。加 `--host-only` 可单独检查 3840×2160 布局、裁切与调整失败后的恢复。
- `python3 tests/stage2-desktop/check-exif.py --bin-dir build/fasm2` 需要 Pillow 和 C 编译器。宿主测试检查 EXIF.K64 导出顺序、TIFF 字节序、偏移和截断，QEMU 检查 GPS、Nikon 厂商备注、缩略图、另存副本、重新打开和文件管理器关联。
- `python3 tests/stage2-desktop/check-skinsel.py --bin-dir build/fasm2` 测试原版皮肤、KPCK、列表分隔符、失效路径和启动皮肤配置保留。
- `python3 tests/stage2-desktop/check-tinypad-scroll.py --bin-dir build/fasm2` 同时验证汇编高亮、自定义颜色、选区、滚动裁剪与缩放。

## Personal 配色表

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 personal` 使用默认皮肤启动桌面，检查四页配色、按键和鼠标翻页，以及从 Clipboard Viewer 读回点选的颜色。

## 文件管理器与浮点转换

- `python3 user/eolite/check.py` 检查进度条像素、未校验记录的绘制、合并子文件的字节计数、中文长路径冲突和符号链接属性保护，也测试设置解析、字体及属性页复制路径的内容和失败反馈。`python3 tests/stage2-desktop/check-eolite.py --bin-dir build/fasm2` 在临时 FAT32 盘上启动 Eolite，检查中键导航、双窗口增删后的空闲刷新与选中项保留、F1 单选、多选混合属性与递归修改，验证 F10 保存后重新启动能恢复设置，并核对 APP.INI 中其他应用的内容。还检查后台复制、移动、删除、父窗口刷新及同名文件的跳过、替换和记住选择。目录合并覆盖嵌套目录、只读目标、跳过文件保留和源目录清理。关机后直接核对 FAT32 文件内容。
- `python3 tests/stage2-desktop/check-kfm2.py --bin-dir build/fasm2` 检查双栏文件管理器的右键菜单、跨栏复制粘贴和后台任务，关机后直接读取 FAT32 核对源文件、覆盖结果和目录合并。和 `check-menu-launch.py` 共用 `kfm2_visible`，根据默认主题的活动路径栏和一排十个蓝绿功能键识别窗口。`python3 -B user/kfm2/check.py` 另测浅色与深色主题，以及不同窗口宽度下的按键边界。

- `python3 user/kfm2/check.py` 用宿主模拟文件系统检查双栏、排序、图标、选项和第六卷。`python3 tests/stage2-desktop/check-menu-launch.py` 在 QEMU 检查左上角的 KFM2 图标、Tab 切换活动面板、KFar 图标和 MENU.DAT 级联启动。相邻的 Eolite 图标启动独立单栏程序，检查按下方向键后高亮行变化。Files 用例从 System → File Managers → Files 启动，路径坐标统一在 `check-runtime.py` 的 `FILES_CLICKS`。
- `python3 tests/stage2-desktop/check-kfar.py` 验证查看器查找逻辑。`python3 tests/stage2-desktop/check-kfar-editor.py --bin-dir build/fasm2` 检查 F7、Shift+F7、文本和十六进制高亮、未命中提示、编辑保存、F8 编码切换和 Shift+F8 菜单。
- `python3 tests/stage2-desktop/check-kfar-zip.py "$FASMG"` 直接运行汇编解压例程，检查 CRC、路径、重复项、失败回滚和换盘。`python3 tests/stage2-desktop/check-kfar-zip-ui.py` 在 QEMU 中进入 ZIP 子目录，用 F5 提取并检查持久化内容。
- `python3 tests/stage2-desktop/check-str-double.py "$FASMG"` 检查十进制字符串和浮点位模式转换。汇编探针使用与构建相同的 fasm2 和 INCLUDE 环境。
- `check-native.py` 的四核原生探针包含 `memory-block-probe.inc`，检查跨页清零、错误地址释放、原地调整、搬移保留数据、失败回滚、IPC 清理与进程内存统计。整文件加载测试检查跨页文件、错误路径和目录，另用八组 KPCK 样例验证解码、跳转还原、损坏输入、内存回收和 XMM0 保留。
- `check-native.py` 的四核用例在八个文件描述符均占用时执行按路径读取和按索引读目录，并检查 EOF、总数、跨页、权限及原有游标。

## 环形内存和 SynergyC

- `check-native.py` 的默认探针检查三页环形内存、跨边界的用户访问与内核拷贝、去重计数、释放和 NX。四核 `--smp-parallel` 探针让另一核在同一地址重新映射后读写两个视图，检测残留的旧映射。
- `python3 tests/stage2-desktop/check-synergyc.py --bin-dir build/fasm2` 用本机临时 TCP 端口模拟服务端。检查启动和回车不联网、本地点击后连接、跨环形缓冲区边界的消息头、远端点击和键盘按下、本机 Esc 撤销会话及释放按键。临时盘从已有桌面镜像提取应用，测试配置不写入发布盘。
- `python3 user/eolite/check.py` 检查单栏布局、历史与文件操作。SynergyC 的宿主模型在 `user/synergyc/check.c`，CI 使用 ASan 和 UBSan 运行。

## MTDBG 和 KFar 编辑器

- `python3 tests/stage2-desktop/check-kfar-editor.py --bin-dir build/fasm2` 用临时可写 FAT32 盘启动 QEMU，在 KFar 打开 UTF-8 文件，使用 F4 编辑和 F2 保存。随后在 MTDBG 加载 KFar，核对代码基址。关闭虚拟机后直接读取磁盘上的文件，检查原中文及 CRLF 行尾。支持 `K64_TEST_DESKTOP_MANIFEST` 指定桌面快照。
- `check-mtdbg.py` 接收 fasm2 路径。使用实际 x86-64 表达式解析器及模拟系统调用，检查除零、符号、异常程序头、重新装载和命令历史。

## MENU 和 KFar

- `python3 tests/stage2-desktop/check-menu-launch.py --bin-dir build/fasm2` 在 QEMU 双击桌面 KFAR，再通过运行窗口启动 MENU，打开系统开始菜单使其失焦关闭。重新启动 MENU，逐层打开 System、File Managers、KFAR。两次均需出现双栏并可用 F10 退出。可用 `--disk` 指定临时桌面盘。
- `check-menu.py` 接收 fasm2 汇编器路径。宿主检查器使用 Clang 的 ASan、UBSan 校验菜单文件、级联布局和形状遮罩，再执行替换了系统调用的原生启动器，验证失焦、Esc 和窗口外点击。
- `python3 tests/stage2-desktop/check-kfar.py` 检查双栏、掩码、排序、复制和新建目录对话框、UTF-8 文本与十六进制查看器、时间排序及 F4 编辑器保存失败后的恢复。

## MOS3DE 和 3DTCUB10

`python3 tests/stage2-desktop/check-mos3de.py --bin-dir build/fasm2` 使用桌面镜像启动一次 QEMU。先按原贴图颜色检查 MOS3DE 的旋转、指针缩放和 Esc 退出，再检查 3DTCUB10 的原版标题、动画和任意键退出。

有相邻的 32 位源码目录时，可运行 `python3 -B user/mos3de/check.py` 检查原始资源和扫描线边界。另一个用例 `python3 -B user/3dtcub10/check.py` 需要 x86-64 执行环境和 fasm2，运行 512 帧并检查贴图变化。两项均无需镜像。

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

`python3 tests/stage2-desktop/check-draw-text.py --bin-dir build/fasm2` 用原版字形生成参考像素，比较窗口截图和用户内存位图，涵盖文字编码、缩放、裁剪、数字格式与越界检查。

`python3 tests/stage2-desktop/check-draw-primitives.py --bin-dir build/fasm2` 对照客户区像素核对原版画点、矩形、线段、反色、渐变和边界裁剪。MGB 应用专项另查这些绘图路径的集成。

`python3 tests/stage2-desktop/check-blitter.py --bin-dir build/fasm2` 按像素独立判断源、目标边界，检查跨边界复制、反向行距、客户区坐标和标题栏保护。高内存用例使用 1088 MiB 的 Q35 客机，将低地址分配上限设为 1 GiB。用户程序核对高地址池的空闲字节数，分配 3 MiB 堆并跨两个页表反向提交位图。释放后重复调用必须返回地址错误。

内核接口可用 `python3 tests/stage2-desktop/check-put-image.py --bin-dir build/fasm2` 独立验证。它比较九种格式的实际像素，并覆盖奇数宽度、正负行偏移、裁剪及越界拒绝。

动画检查器从 2D Demos 菜单启动 Plasma、UnvWater、MoveBack 和 Tube。它核对 Plasma 的正弦纹理与调色板、UnvWater 边缘的蓝色波纹、MoveBack 灰度异或图案及 Tube 两次旋转后的取色与跨帧衰减，并检查动画变化。前三项按 Esc 返回桌面，Tube 用空格验证任意键退出。重复截图复用同一个 PPM 文件。

在独立的新桌面会话中可继续运行以下用例。每个用例使用自己的 FAT32 副本和 QEMU monitor 目录。

| 检查器 | 核对行为 |
| --- | --- |
| `check-polygon-demos.py <工件目录>` | Firework 粒子、TranTest 批绘、Cube 随鼠标改变投影、Web 全屏退出，以及 Tinyfrac 的定点像素、输入与整幅平铺桌布。 |
| `check-orbit-demos.py <工件目录>` | Eyes 原版位图和两种鼠标方位、点击退出，Spiral 几何与色相变化，Waved area 和 Crown 的旋转点阵，以及 Ray tracing 的彩色光照与关闭按钮。 |
| `check-buddhabrot.py <工件目录>` | 等待 1 亿个样本渲染结束，核对整个 600×600 蓝色通道的 SHA-256，再检查 F8 拉伸桌布。TCG 执行时间较长。 |
| `check-labyrinth.py <工件目录>` | 与独立定点射线模型核对迷宫贴图、键盘移动、碰撞、鼠标转向及退出。 |
| `check-example.py <工件目录>` | 从开发菜单用 Tinypad 打开原生示例，再启动对应的可执行文件并核对文字。 |

## Fire 与 Fire2

从 Run 输入 `/DEMOS/FIRE` 或 `/DEMOS/FIRE2`。测试在同一个 QEMU 桌面中依次启动两项演示，检查 Fire 的动画、传播方式、速度和三套调色板，再检查 Fire2 的五芒星火焰和退出。

```sh
python3 tests/stage2-desktop/check-fire.py --bin-dir build/fasm2
```

## Flag

从 Run 打开 `/KOLIBRIOS/DEMOS/FLAG`。定向用例检查原版标志的透视波动，按 P 暂停并比对画面，恢复动画后用 Esc 退出。

```sh
python3 tests/stage2-desktop/check-flag.py --bin-dir build/fasm2
```

## Circle

从 Run 输入 `/KOLIBRIOS/DEVELOP/EXAMPLES/CIRCLE` 打开异形窗口示例。QEMU 用例检查原版 32×32 掩码的全部格子，核对透明处显示桌面、空格键保持窗口打开，以及客户区蓝色按钮关闭窗口。

```sh
python3 tests/stage2-desktop/check-circle.py --bin-dir build/fasm2
```

运行以下命令验证 Checkbox、Optionbox 和 Luhna。用例在同一台 QEMU 中通过 Run 启动三个程序，核对方框、标签字形、初始选择、点击范围、组间独立性、重复选择和关窗。Luhna 用 `18`、`19`、`109`、`1a` 检查通知文本和关闭操作。 测试盘临时加入 `colors-probe.asm`，检查默认颜色表、长度边界、无效地址、跨页读写、短写保留尾部和重绘事件消费。最后逐像素核对已打开的 Optionbox 改色后仍保留两组选择。 随后安装 AreaSq，核对 24×24 最大化按钮的轮廓和背景，尝试加载截断的 SKN，验证错误通知和原皮肤保留，再恢复 Shkvorka。

```sh
python3 tests/stage2-desktop/check-widgets.py --bin-dir build/fasm2
```

运行 `python3 tests/stage2-desktop/check-drvinst.py --bin-dir build/fasm2`，检查原版驱动目录、内核绑定信息、缺包提示和 32 位程序拒绝路径。用例只在临时镜像中追加测试条目，使用 Appearance 验证原生程序分派，不安装硬件驱动。

运行 `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 mgb`，通过文件关联加载 104 字节基准记录，编辑两列注释并复制结果。QEMU 执行全部 15 项，测试从 FAT32 读回保存的分数和注释，再重新打开文件、取消第二次测试并检查截断记录的提示。测试只要求每项完成至少一次，避免把宿主或虚拟机的速度当作固定阈值。`check-dock.py` 另测重新启动后从 KGB 图标打开 MGB。

运行 `python3 tests/stage2-desktop/check-bbench.py --bin-dir build/fasm2`，从系统面板进入 BirdBench，先单选整数测试并取消，再执行全部 17 项。随机读写使用另外预留 8 MiB 的测试盘。128 MiB 内存启动用例使用发行桌面盘。测试在独立的 FAT32 镜像中核对临时目录清理、HTML 报告数量、各项速率、校准导出值和对照表，同时检查 WebView 页签。此用例不设性能门槛。随后使用与 VMODE 相同的客机内存预算、启动内存盘和 2048×1536 VirtIO 显卡重新启动，检查系统面板启动 BirdBench、内存复制与打开报告的完整流程。

运行 `python3 tests/stage2-desktop/check-appearance.py --bin-dir build/fasm2`，从系统面板打开 Appearance，切换 AreaSq 和 Dawn，验证临时壁纸的取消删除、确认删除及默认项保护，拖动屏保滑块至两端，检查 FAT32 配置和壁纸缓存。再次启动后核对拉伸后的桌面像素和屏保时间，再禁用屏保。测试使用独立可写磁盘。

`check-skincfg.py` 先启动 DeskCfg 和 Skin Config，选择 AreaSq，核对应用前后的标题栏与预览，输入 RGB 值，检查导出的 40 字节 DTP、另存的 SKN 和 INI 其他字段。切换 3D 和 Flat 时检查按钮上下两行的 RGB 值及后台 DeskCfg 重绘。随后从同一 FAT32 盘冷启动，从原版系统面板打开 Skin Config 核对按钮样式，并用 Checkbox 验证标题栏和工作区配色。最后用配置了截断 SKN 的 RAM 盘启动，检查默认皮肤回退和保存提示。

```sh
python3 tests/stage2-desktop/check-skincfg.py --bin-dir build/fasm2
```

`check-skin-dialogs.py` 在独立可写盘上测试 Files 按扩展名筛选、带空格的文件名、短 DTP 拒绝、颜色对话框确认和取消、取消换肤及另存。退出 QEMU 后读取 FAT32 文件，核对导出的十项颜色和原文件内容。

```sh
python3 tests/stage2-desktop/check-skin-dialogs.py --bin-dir build/fasm2
```

运行 `python3 tests/stage2-desktop/check-kiv-wallpaper.py --bin-dir build/fasm2`，检查原版 1920×1080 壁纸与镜像内文件一致。测试通过 Run 调用 KIV，按平铺和拉伸两种模式逐像素比对 FAT32 上的完整背景缓存，再关闭图片启动参数验证冷启动。另用 701×357 的彩色图案核对重复边界和非整数缩放。

运行 `python3 tests/stage2-desktop/check-eskin.py --bin-dir build/fasm2`，通过随镜像提供的启动列表加载 ESkin。测试使用双颜色 PNG，分别核对平铺、拉伸与文件缺失时的背景以及三次启动后的 KPCK 标题栏。在平铺用例中用 KIV 切换到拉伸，再用 Palitra 改为渐变，逐次核对 FAT32 上的 INI 字段。

`python3 tests/stage2-desktop/check-packed-skin.py --bin-dir build/fasm2` 使用 Python LZMA 独立构造三种 KPCK 皮肤，在 QEMU 验证直接安装、预览、损坏和超限输入拒绝、原文件保留、启动副本逐字节比对和冷启动恢复。

## KMatrix

从 Run 输入 `/KOLIBRIOS/DEMOS/KMATRIX`，按数字键 1 至 8 选颜色，按反引号切换前景、背景和首字符颜色，使用加减键调速。用例覆盖全屏字符雨、调色、`@ss` 模式的 RGB 参数与鼠标唤醒，以及 `--shell` 的窗口化文本布局。

```sh
python3 tests/stage2-desktop/check-kmatrix.py --bin-dir build/fasm2
```

## FlatWav 三维波面

从 Run 打开原版路径 `/3D/FLATWAV`。QEMU 用例检查三角网格的深度色、连续帧变化和红白旗色，点击 Color 和 Speed 各两次验证切换和复原，最后用 Esc 返回桌面。

```sh
python3 tests/stage2-desktop/check-flatwav.py --bin-dir build/fasm2
```

## QEMU 空闲屏保

先用 `python3 tests/stage2-desktop/check-screensaver.py <测试盘> --prepare` 生成一分钟空闲配置的桌面盘。像上例一样启动该盘，再运行 `python3 tests/stage2-desktop/check-screensaver.py <工件目录>`。用例等待两次实际空闲超时，分别通过移动鼠标和按键唤醒，通常至少耗时两分钟。正式镜像的配置位于 `/SETTINGS/SYSTEM.INI`。

`check-zeroline.py` 同样支持 `--prepare`，使用原版 Zeroline 路径和一分钟空闲阈值。用例检查彩线动画、`ZERO` 全黑、`ASSM` 的源码字形和空闲启动后移动鼠标唤醒。

`python3 tests/stage2-desktop/run-app-checks.py newfract` 通过 Run 打开 Newton fractal 窗口和 `@ss` 全屏模式，以独立复数模型核对调色板颜色和上下对称像素，并检查按键和鼠标退出。

## 一次构建，批量验证桌面应用

`qjulia` 用例通过原版路径启动，使用独立标量模型比对四元数曲面和地面的灰度采样，覆盖相机视角、两盏光源和软阴影。最后按 Esc 退出。

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 2 life2 life3` 可一起检查两个入口。Life3 宿主测试检查滑翔机平移、重复坐标、容量和错误回滚。QEMU 从原版路径载入两组 #P 坐标，逐像素验证振荡器、静物的年龄颜色、单步和连续演化、暂停、窗口最大化与恢复、平移及滚轮缩放。再通过 Files 过滤并打开 RLE 文件，确认滑翔机经过四代向右下平移一格。

`life2` 用例从原版路径启动并加载带负坐标和 CRLF 换行的 Life 1.05 图样。随后绘制三格振荡器，验证两次单步演化，再通过扩展名过滤的 Files 对话框导入 LifeBin 图样。

`life` 用独立 Conway 模型核对两组原始种子的同步演化，并检查随机初始场产生的蓝色像素。`cslide` 从原版路径启动，检查 RGB 通道端点、按住滑块拖动时的色块变化，以及打包颜色的十进制显示。

`transp` 用会独立重绘的底层窗口检查 RGB 合成。用例覆盖普通和最大化状态下的下层重绘、还原、拖动及关闭，并验证非法合成模式会被拒绝。

`latency` 检查原生窗口的对数坐标、实时样本计数、直方图像素和 Esc 退出。`3dspiral` 用独立几何模型核对多个深度切片的透视投影和动画变化。

`genfiles` 用例从原版路径启动应用，通过 Start 生成 37 个文件。宿主核对镜像中的 36 进制文件名、零长度、同名文件截断，以及写入只读文件、目录无效和数量溢出时镜像保持原样。

`madmouse` 用例通过 QEMU 相对鼠标、小键盘和绝对手写板验证边缘跳转及角落优先级。结束后台进程后，用例检查 MouseCfg 中的环绕设置重新生效。

`lod` 用例从原版路径启动工具，覆盖取消选择、多扩展名和混合大小写、目录导航及筛选后的双向翻页。最后通过 Tinypad 的正文核对含空格的文件路径已传给原生应用。

`animage` 用例从画笔色块启动 ColorDialog，核对色相、明暗区、RGB 滑块、十六进制输入和选色历史。测试在取消后继续绘图，通过实际像素验证画笔保持上一次确认的颜色。

`fspeed` 用例在一次性 FAT32 镜像上通过文件选择器启动读写测速。测试先取消只读采样并核对数据保持原样，再完成一档读写采样，核对速率结果以及写入区间和文件长度。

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

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 2 fb2read fb2-config` 同时验证默认和自定义阅读器配置。后者替换默认字体为无效数据，改从 INI 指定的 KPCK 文件加载字体。测试核对五种日间颜色，移除 18 号字形后检查 16 和 20 号之间双向缩放。用标题栏关闭和 Esc 分别退出，重启后核对章节画面、已访问链接、前进后退、字号和夜间主题。再从 FAT32 中核对换书后的历史记录和配置路径。

`graph` 覆盖菜单启动、Files 双击、文件名插删、Tinypad 编辑以及函数和折线坐标。QEMU 像素与 Python 独立计算的曲线逐列抽样比较。

运行 `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 2 gears graph` 可同时检查两个 Gears 和两个 Graph 入口。Graph 用例还会通过运行框启动 `/kolibrios/utils/graph`，核对同屏公式与乱序点列、插值边界、对数和三角函数、带符号的幂、语法错误位置、重新加载及帮助窗口。

`associations` 用 FAT32 测试盘验证 Files 的原版格式文件关联、丢失程序时继续查找、循环配置回到字节预览，以及用 F8 选择程序或用 F4 输入路径。测试从宿主读取盘上的配置，检查默认关联写回及其余配置内容。

`table` 从原版菜单加载一份带公式的 `.TBL`，用像素检查验证重算、循环引用、相对引用粘贴与拖填。宿主直接读取 FAT32，核对原版表格的行高列宽、公式保存和 CSV 的计算结果。用例还检查错误文件加载后原表仍可使用，以及从 Files 打开已保存表格。

`tmpdisk` 从 System 菜单启动，检查默认网格、原版磁盘图标、稀疏卷号下的跨列选择、F6 切换槽位列表、自动选择空闲盘号、调整容量和卸载确认，创建两个临时盘，在 Files 中创建文件，用 F6 切盘，并卸载其中一个卷。原生探针另测 33 MiB 和 1 GiB 的容量边界、跨临时盘复制、活动句柄和未提交写入时拒绝卸载，以及卸载后复用编号。

`virtdisk` 构造包含两个 MBR FAT32 分区的 RAW 文件，并打散源文件的簇链。用例通过 Run 的命令参数和 Disk images 窗口分别挂载只读、读写镜像，在 Files 浏览两个分区，检查只读和源文件保护，再从宿主读取镜像核对写入和另一分区的原始内容。用例还同时挂载 GPT 和无分区表的 FAT32 镜像，验证 GPT 扫描跳过 EFI 系统分区，以及卸载其中一个镜像后仍可访问另一个。

`virtdisk-iso` 构造普通 ISO9660、包含 Unicode 文件名的 Joliet 和根目录区段损坏的镜像。QEMU 用例从 Run 或 Files 挂载镜像，检查跨块列目录、预览和定位读取、只读保护、复制文件和目录树，以及损坏的镜像无法挂载。宿主从 FAT32 源盘读回复制结果，并核对两份原始镜像的字节。

同一用例还构造由三个不连续区段组成的文件，核对目录只显示一个条目，区段长度未对齐时读取会跳过填充，并从 FAT32 逐字节比对文件复制和目录树复制的结果。标识不一致的区段链必须报告读取失败。

交错 Joliet 夹具同时包含单个交错区段，以及混用连续区段和两种交错布局的文件。夹具用不同内容区分数据、间隙、扩展属性和对齐填充。QEMU 验证预览到文件尾、从镜像复制文件与目录树、拒绝越过卷边界的文件单元。宿主从 FAT32 逐字节核对复制结果。

`atapi-ide` 和 `atapi-mixed` 把这些数据盘作为 QEMU 光驱介质。用例核对原版风格的设备路径、文件预览和定位读取、复制结果及运行时换盘。原生探针在换盘前打开文件和目录，确认换盘后旧句柄的读、定位和列目录均失败，重新打开能读到新盘内容。混合配置还会在空托盘插盘，通过 Files 的 F6 找到新卷，并用 HDDInfo 核对两类传输方式。运行前用 `K64_NATIVE_TEST=1 ./build_fasm2.sh` 构建测试探针。

`atapi-tray` 启动 CD Tray，用键盘操作 IDE 光驱，再用鼠标操作 AHCI 光驱。QEMU 监视器核对有盘和无盘托盘状态，原生探针检查弹出后旧句柄失效，重新装载同一张盘后再次打开能读到数据。

`notify` 从 Run 执行原版路径 `/sys/@notify` 及短命令，逐像素检查标题、多行正文、进度条、禁止点击关闭、另一进程更新与关闭，以及更高卡片避让现有卡片。用例还检查无效更新不会清除现有通知、普通通知会自动消失，以及 Shell 显示句柄后可据此关闭通知。`thashview` 同时覆盖已有单行通知接口、图标和焦点。

`python3 tests/stage2-desktop/check-optical-sessions.py` 构造有两棵目录树的数据盘。测试内核在实际 ATAPI 命令完成后替换 TOC 回包，验证最后会话的 Joliet 目录能分别读取两个会话的文件、越界会话地址会回退到会话零，以及换入单会话光盘后会重置起始位置。最后换入交错数据盘，核对通过 IDE ATAPI 读取文件头和末尾。SATAPI 用例核对 64 KiB 数据与两次 READ(10) 命令，并模拟多页分配失败后的单页读取。该脚本还检查 12 个就绪场景和 11 个读错误场景，并按实际发送的 READ(10) 命令数验证缓存、批量读取、重试上限与单块回退。模拟光驱响应覆盖 512、1024、2048、4096 字节逻辑块的容量换算与跨块读取。

光驱专项在 IDE 和 AHCI 命令完成后注入短 REQUEST SENSE 响应，检查有效长度、尾部清零、截断拒绝及后续读盘。夹具模拟事件响应，检查介质状态和活动卷恢复。QEMU 监视器另行核对两路锁盘、AHCI 非强制退盘开仓、换盘后重新锁定及 IDE 强制换盘。

下载文件名可在宿主独立验证。以下命令先翻译下载器的 `numbered-name.cmm`，再与 HTTP 文件名解析器一起汇编为 x86-64 代码，检查响应头参数优先级、百分号解码、UTF-8 和 FAT32 长度边界、重名编号以及写入缓冲区边界。需要能运行 x86-64 程序的宿主和 C 编译器，无需磁盘镜像。

```sh
INCLUDE="$PWD/../fasm2/include" python3 tests/stage2-desktop/check-http-filename.py ../fasm2/build/fasm2-bootstrap/fasmg-macos-x64
INCLUDE="$PWD/../fasm2/include" python3 tests/stage2-desktop/check-http-proxy.py ../fasm2/build/fasm2-bootstrap/fasmg-macos-x64
```

第二条命令还会将带有多条 Set-Cookie 的 103 和 302 响应逐字节送入 HTTP 解析器，检查下一次请求的 Cookie、主机和端口隔离、代理隔离、删除和容量边界。它也会运行 WebView 的 HTML 标签解析和表单提交代码。用例逐字节比较 GET 和 POST 请求，检查中文、HTML 实体、隐藏字段、禁用控件、首个提交按钮和提交目标覆盖。307 和 308 检查同源重发与跨源拒绝，301、302 和 303 检查请求体已移除。

WebView 样式回归使用 `check-cmm64.py` 中的两个宿主程序。`cmm/values-host.c` 验证变量回退、循环、百分比基准、引号和除零。`cmm/layout-host.c` 验证宽窄容器、小数间距、多列重复和定位。`check-webview-background.py` 还在 QEMU 中打开 `/GRID.HTM`，核对宽 320 像素的三列网格。两侧列各宽 40 像素，两个间距各占 8 像素，中央列应收缩至 224 像素。

WebView 的标签扫描由三个入口验证。`check-cmm64.py` 从 C-- 源码生成宿主代码，对照布局和 CSS 查询返回的地址和长度，检查截断注释、带引号的属性以及无终止符的键名。`check-http-proxy.py` 用汇编入口检查属性匹配。`check-webview.py` 通过 FIT.HTM 的裁剪颜色和点击后的页面标题验证属性中的撇号、多个等号、注释、大小写和重复链接。

`check-http-proxy.py` 还会临时汇编 WebView 的 CSS 解析、选择器匹配、声明处理和图片尺寸计算代码，在简化的标签栈上比较颜色、文字样式位、对齐和图片宽高。用例覆盖后置样式表、分组和嵌套选择器、优先级、`!important`、隐藏表单、关闭 CSS 和容量边界。集中运行 `webview` 时，`STYLES.HTM` 检查隐藏区域是否留白、文字对齐和配色，`SIZED.HTM` 检查图片的类选择器是否限制实际绘制宽度。

外部 CSS 的宿主用例在模拟传输完成后调用实际的样式表解析和排队代码，检查相对路径、媒体条件、相同链接的请求次数、按文档位置覆盖和资源上限。不会发出真实网络请求。桌面用例在测试盘放入带 UTF-8 BOM 的 `LAYOUT.CSS`，并通过回环服务依次返回缺失样式表、重定向和有效 CSS。检查最终背景色、文档地址和请求顺序，确认重复链接只请求一次、打印样式表和隐藏图片没有被请求。

CSS 导入检查为每个模拟请求提供单独的响应，并可指定重定向后的地址，核对最终请求路径、请求次数和层叠结果。桌面用例通过 `LAYOUT.CSS` 导入 `CSS/CHILD.CSS` 和同目录的 `HIDE.CSS`。网络用例要求 `/styles/final.css` 只触发一次 `/styles/sub/hide.css` 请求，并检查回指父表的片段链接不会再次下载。

响应缓存用例在宿主逐字节投递 HTTP 响应，用模拟时钟检查两秒有效期在第 199 和 200 个时钟节拍的边界。检查页面与资源隔离、片段复用、查询页和 POST 排除、重定向、禁用缓存的响应头及强制刷新。宿主固定注入字符集编号，实际 Content-Type 解析由桌面场景覆盖。

桌面用例切换标签后检查 `/text` 的纯文本显示，打开 `/legacy` 源码检查 ISO-8859-5 解码，两页都只请求一次。访问 `/reuse/a` 和 `/reuse/b` 时检查背景色和 PNG。第二页只请求 HTML，后退、前进应零请求。F5 重新下载当前 HTML、CSS、PNG，后退仍可命中另一个页面。菜单 Clear cache 和 Ctrl+F5 应让两个页面的缓存同时失效。

CI 的 `webview-text` 直接汇编运行 WebView 的文本布局与编辑例程。输入框用例验证 UTF-8 两到四字节字符、容量不足时保留全选、双列字符的半格边界、水平滚动、无效码位和密码掩码。桌面脚本另从网页复制中文到地址栏、查找框和表单，验证点击插入、查找计数与密码显示。

同一宿主测试通过 `webview-tabs.inc` 调用实际标签管理例程，用小缓冲区代替完整网页，检查五页上限、关闭中间页、缓冲区复用、传输中切换和源码编码。桌面脚本通过 `/tab-body` 返回带序号的 `no-store` 页面，检查切换和查看源码后请求次数仍为一次，按 F5 后增至两次。

`check-http-proxy.py` 还用原版 `calc.htm` 的表达式核对排版坐标，并检查变量大小写、回退、循环、除零及溢出时旧样式是否保留。

选择器测试沿用原版 `iswhere.htm` 的匹配与排除条件，并核对属性中的逗号、嵌套优先级、链接颜色、首尾子项、反向计数以及混合同级标签的同类型位置。

颜色测试涵盖原版渐变选色、透明色标、父级底色混合、RGB 边框和大幅缩进后保留文本宽度。`check-webview-background.py` 另用 QEMU 验证图片未覆盖的区域是否显示正确底色。

中文正文测试在 `check-webview-text.py` 中逐一设置 16×16 字形的每个像素，核对原尺寸与 12×9 紧凑字形的位序、合并结果和选区边界。`check-http-proxy.py` 的模式 88 解码 UTF-8 及 HTML 实体，比较两个汉字和四个拉丁字母对下一表格列的影响。`check-webview.py` 打开本地 `/CJK.HTM`，按字库逐像素核对混排正文，再点击单字链接的右半侧。

字号测试由 `check-webview-text.py` 检查不同字号下的字符半格选择边界，`check-http-proxy.py` 检查配置值、CSS 单位换算、无效声明和层叠优先级。桌面测试读取经典字库核对 `FONTS.HTM` 中的西里尔小字、嵌套字号结束后的坐标和下一行的小字链接。在 `/text` 上用快捷键和菜单来回切换，检查行距、APP.INI 写回及请求次数。

上下标用例让 `check-webview-text.py` 直接运行排版、换行和选择代码，检查整词移行时的前一行高度、搜索高亮后保留的偏移、下标与下一行的点击边界，以及复制公式时的换行。标签测试还覆盖 CSS 覆盖 HTML 上标和带前缀的 DOCX 属性。桌面场景在 `FONTS.HTM` 中核对公式位置并点击下标链接，在 `FORMAT.DOCX` 中按字库像素核对同一行的上下标。

图片混排用例在宿主调用 WebView 的行内图片放置、行结束和链接命中逻辑，检查 1000 像素高的图旁文字仍能查找复制、图片后的整词换行、四种垂直对齐及居中链接的半开区间。桌面场景通过 `FLOW.HTM` 核对空 alt 预留空间、块级图片、同行图片和换行后的文字，通过 `LINKED.HTM` 核对居中图文和中键打开链接，并检查远程转换后的两张图片在同一行显示。

图片裁剪测试由 `check-http-proxy.py` 把编号像素交给原生 `paint_images`，逐格比对 16×14 帧缓冲区和未绘制的边框。覆盖原始尺寸与解码尺寸不同的位图、横向和纵向裁剪、留白、滚动偏移及 65535 像素高的布局框。桌面用例打开 `FIT.HTM`，检查同一双色 PNG 分别靠左、靠右裁剪以及底部对齐的等比缩放，点击留白区应打开 `STYLES.HTM`。

浮动图片测试分三层。`check-http-proxy.py` 验证 HTML 属性、CSS 优先级和外边距展开。`check-webview-text.py` 调用原生排版代码，检查左右浮动、分侧清除、窄行恢复、整词换行和链接点击边界。`check-webview.py` 的 `FLOAT.HTM` 检查两张图片之间的文字位置，以及全宽占位图下方的横线。

列表测试使用 `check-http-proxy.py` 的模式 88。宿主程序将简化的 HTML 测试页交给原生标签解析、样式匹配、列表和换行代码，按每条 20 字节读取字符记录。检查编号与正文的间距、嵌套列表返回后的序号、自动换行、隐藏标记、颜色和下划线。桌面用例在 `STYLES.HTM` 分别定位编号和正文，并检查列表下方的横线。

WebView 的 `check-http-proxy.py` 模式 85 解析 HTML 并返回第一个 label 所关联的控件名称。普通表单提交用例另核对外部控件归属、请求参数的顺序和大小写不同的 ID。桌面脚本用 `FIELDS.HTM` 检查点击标签后的复选框状态。

模式 88 的折叠内容测试将 details 放在文档开头，传入参数 `1` 时调用原生切换例程，按展开前后的字形序列检查嵌套摘要和隐藏内容。桌面 `FOLD.HTM` 从摘要点击开始，验证重新排版时保留输入、切回标签时保留展开状态、刷新后恢复默认状态。

模式 88 同时调用原生空白处理和 HTML 表格排版，验证 CRLF、制表符、禁止换行、显式滚动回退、跨列宽度和窄表格。裁剪字符的横坐标为 65535。桌面场景 `SPACE.HTM` 检查相邻单元格不被覆盖，并比对 301 像素宽的表格中跨两列与普通三列的边界。`check-webview-text.py` 另测浮动图片旁整词下移和前缀保留。

模式 88 还覆盖整表预扫描和跨行占位。用后续行的宽度验证前面行的横坐标，用三行文字跨两行的单元格验证右侧第二行和下方内容的纵坐标。另测交错跨度、表格提前结束、连续表格、隐藏行列、脚本内标记及嵌套表格。`SPACE.HTM` 桌面场景检查跨行内容和下方正文的位置，`TABLES.HTM` 检查跨列表头居中及嵌套内容。

嵌套表格使用 `check-http-proxy.py` 的两种输入模式。模式 88 检查 HTML 子表百分比宽度、父子行列合并、样式恢复、默认及自定义间距、超过 16 层和文档截断。模式 87 把 Word 主文档 XML 交给原生 DOCX 标签解析器，核对内层列比例、外层纵向合并、延续格隐藏及表后正文坐标。该模式不经过 ZIP 解压，桌面回归另用 `FORMAT.DOCX` 和 `VMERGE.DOCX` 检查完整文件。

模式 86 直接调用 WebView 的表格绘制代码，返回 16×14 像素缓冲区。用例逐像素核对外框、间距、内框、背景色优先级、上下滚动裁剪和嵌套背景位移。模式 88 另查单元格垂直对齐后的文字坐标。`SPACE.HTM` 的桌面检查覆盖边框颜色和居中文字。

CSS 边框测试在模式 88 检查四边宽度、零宽重置、优先级和窄单元格的内容坐标，在模式 86 检查上下滚动时外框与内框的颜色。`SPACE.HTM` 另采样单元格右边、表格右边及底边，覆盖小画布之外的区域。

模式 88 同时检查 HTML 自动列宽、居中和右对齐、窄表压缩、换行、实体、隐藏内容和指定宽度的图片。跨列标题分别放在数据行前后，检查列宽是否一致。`SPACE.HTM` 中 180 像素宽的双列表格按 9 与 3 个等宽字符分配空间，第二列应从表格左边起第 135 像素处开始。依赖等宽列的裁剪用例显式指定 `table-layout:fixed`。

嵌套表格用例检查混合字号、样式恢复、预格式化制表位、CSS 宽度覆盖、隐藏子表和延迟解析百分比。桌面 `SPACE.HTM` 用 `A<small>BC</small>D` 组成 28 像素的第一列，子表第二列由 CSS 指定为 56 像素，外层的 Next 应从表格左边起 84 像素处开始。

表格行组在模式 88 检查省略结束标签、跨行高度、逻辑内边距、隐藏行组和父子选择器。在模式 86 检查空行背景填充。`TABLES.HTM` 最后一张表隐藏表头，表体为 42 像素高的绿色行。蓝色文字距单元格左边 4 像素，下方保留 2 像素。表后的 Restored 应恢复页面默认样式。

模式 88 也接受以普通文字开头的 HTML，结束时和正式程序一样结算最后一行。行高用例覆盖不同单位、继承、压缩上限、空行、跨样式自动换行和表格行。块布局用例覆盖嵌套定义列表、隐式闭合、逻辑边距和列表缩进。`check-webview-text.py` 检查 40 像素行高与 30 像素图片共处时文字和图片的位置，以及复制结果。桌面 `TABLES.HTM` 额外检查引用块内的两行相隔 31 像素，说明项比术语右移 40 像素，列表结束后文字回到页面左边。

普通块在模式 88 检查宽度上下限、百分比、自动外边距、盒模型、正负垂直外边距、换行及表格内的样式隔离。模式 86 对比完整页面和截断页面中空块的嵌套背景与底边。`TABLES.HTM` 的居中块宽 120 像素，左右红边各 2 像素，绿色背景。与下一块相邻的 12 和 8 像素外边距合并后应间隔 12 像素。

浮动块和表格在模式 88 检查左右环绕、按内容取宽、嵌套清除、容量上限、空间不足时下移、表格列平移和单元格隔离。模式 86 检查下移后的背景像素。`FLOAT.HTM` 在图片测试后追加左侧绿色内容块和右侧黄色表格。Wrap 与 Next 应在两者之间显示，Lower 回到左边缘，Clear 位于右侧表格下方。

基础地址和自动跳转用例使用同一宿主命令检查 HTML 解析、相对路径、无效主机和端口、空表单动作、源码模式、延时和连续跳转限制。集中跑 `webview` 时，回环站点在链接和图片后声明基础地址，检查实际请求和地址栏。随后访问 `/move`，确认跳转后按 Alt+Left 返回上一页且只请求过一次中间页。

图片转换用例在宿主检查 `image_converter` 配置、SVG/SVGZ 和 WebP 后缀、原图优先、HTML 实体、尺寸参数、片段移除和 URL 上限。运行 `run-app-checks.py` 的 `webview` 用例时，测试框架为本次虚拟机分配回环端口并写入测试盘的 APP.INI。模拟转换器只接受预期参数，拒绝带有 Cookie 的转换请求。桌面截图检查 SVG 保持比例和 JPEG 显示。无需连接公共转换服务。

集中回归的 `webview` 用例还会在宿主回环服务提供 `/forms`，通过 QEMU 操作表单控件，检查重置、选项切换、密码掩码和禁止密码进入 URL，并核对两次 POST 的路径、类型、请求体和最后一次 GET。三次请求的 Cookie 应依次为 `sid=first`、`sid=second`、无 Cookie。

第二条命令检查 APP.INI 解析、地址与关键词分类、强制搜索、UTF-8 参数编码、超长搜索保留原文、无代理时拒绝 HTTPS、普通 HTTP 直连、代理请求转义、长 URL、重定向和文件名。它在宿主内存中比较完整请求，不访问网络。集中回归的 `dl` 用例另在回环地址启动临时代理，通过测试盘的 APP.INI 指定端口，核对跳转后的查询参数和 FAT32 中的 `RELAY.BIN`。WebView 用例保留未配置代理的场景。

集中回归时执行 `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 3 webview httpget dl`，覆盖 WebView 传递超过 2047 字节的下载链接、地址和保存路径的剪贴板操作、中文与西里尔字母混合的文件名、同名下载和非法转义路径回退。

`httpget` 从 Network → Clients 操作下载器，临时启动宿主回环 HTTP 服务并逐字节核对 FAT32 中的下载结果。独立 TCP 对端可控制丢包、分段、部分确认和 DNS 回答。测试目录仅保留最近一张网络窗口截图。

```sh
python3 tests/stage2-desktop/run-app-checks.py httpget
python3 tests/stage2-desktop/check-network.py /tmp/kolibri-net --bin-dir build/fasm2 --tcp
```

`cedit` 从 DocPack 向 CEdit 和 Quark 分块发送完整系统调用手册，检查 CEdit 的另存为提示、全文行数、Quark 的首尾内容和返回菜单后再次打开 INI 文档。还核对原版工具栏、字形、跳行、搜索替换、多标签编辑、剪贴板、撤销与重做和 FAT32 保存。

`dl` 检查 F2 另存为、取消目录选择、下载中切换自动关闭、完成后在 Eolite 定位和按关联打开。并发用例同时启动两个下载进程，让后启动的进程先完成，逐字节检查两个文件。首个响应先发送 32 字节后等待，测试逐像素检查进度条的已下载宽度、剩余空白和边框，也核对空闲、完成和失败状态。另测隐藏模式、显式目标、截断响应、非法附件名和 ZIP 自动解压。`check-stream-media.py` 使用临时 RAM 盘和只读 USB 盘，验证跨设备复制文件与目录、移动拒绝及暂存文件改名提交。结束后自动删除测试镜像。

```sh
python3 tests/stage2-desktop/run-app-checks.py --jobs 2 dl httpget
python3 tests/stage2-desktop/check-stream-media.py --bin-dir build/fasm2
```

`webview` 从 Welcome 打开原版 HTML，对照字库和 PNG 检查像素，验证搜索、标签切换、网络图片、跳转后的相对链接及浏览历史。可用 `python3 tests/stage2-desktop/run-app-checks.py webview` 单独运行。

`snake` 检查原版菜单、配置读写、转向与反转、关卡碰撞和重生。`tetris` 在 QEMU 内用按键摆放真实方块，与独立棋盘模型对照消行、分数和重开。`flpybird` 从实际帧读取鸟的位置与管道缺口，按空格飞过并核对分数及结束画面。`classic` 还会对照 14 个游戏快捷方式的原始图标。

```sh
python3 tests/stage2-desktop/run-app-checks.py --jobs 3 snake tetris flpybird
```

运行 `python3 tests/stage2-desktop/run-app-checks.py --jobs 2 numbers numbers-ru foxhunt games-custom`，通过 Win+R 启动两款游戏，`games-custom` 另测从自定义游戏中心相对路径启动。`numbers` 和 `numbers-ru` 分别在英语和俄语环境中按原版 6×9 字库识别全部 81 个数字，检查错序点击、F2 洗牌、剩余计数、完整通关和重新开始。`foxhunt` 用 QEMU 快照重玩同一局，先从失败画面读取四只狐狸的位置，再独立计算同行、同列和对角线提示，检查提示与标记互斥、胜利锁定和 New 重置。

`sw` 用左右键逐艘布舰，检查长度、方向和禁邻规则，再通过自动布舰完成一局人机对战。可用 `python3 tests/stage2-desktop/run-app-checks.py --jobs 2 sw mine` 同时验证右键边沿与组合键。


## VNC Viewer

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 vncc` 从经典菜单连接宿主回环上的 RFB 测试服务。用例校验真实的 DES 密码响应、三个协议版本、Raw、CopyRect、RRE、TRLE 混合帧以及连续 ZRLE 矩形，然后对照屏幕像素和远端收到的键盘、按键和滚轮报文。ZRLE 用例让第一个矩形跨 TCP 接收窗口，第二个矩形引用同一 zlib 字典，并检查解压出的多余数据会被拒绝。远端光标用例发送 80×70 的指针，按像素检查热点、透明遮罩、空形状恢复背景和移出远端画面后的默认箭头。测试也覆盖远端调整尺寸、越界矩形、缺失调色板和断开后的重新连接。

## 鼠标设备、Dino 与 Telnet

`usb-wheel` 还检查 WebView 滑块拖到页首和页尾、松开后的滚轮滚动。

`mousecfg` 先启动 MouseMul 和 Mad Mouse，检查驻留状态、F1 和点击关闭以及原有 INI 内容。随后驱动 USB 鼠标，通过面板像素和磁盘上的 INI 检查按键、滚轮、速度、小键盘和重启恢复。`mousecfg-serial` 给第二个 UART 接入 QEMU Microsoft Mouse，检查三键和相对移动。`usb-wheel` 关闭 i8042，从 xHCI 键鼠打开 Welcome，检查滚轮向下滚出标题，再向上返回标题。

`dino` 从桌面启动，按原版图集识别跳跃和下蹲姿态，等待碰撞后重开并检查最高分。`telnet` 在宿主回环地址起临时服务，从 Network 菜单连接，核对分段协商、实际回复字节、屏幕颜色和正常断开。

```sh
python3 tests/stage2-desktop/run-app-checks.py --jobs 3 mousecfg mousecfg-serial usb-wheel dino telnet
```

`ftpc` 通过原版 FTP 菜单连接宿主临时起的双通道服务，核对筛选、目录变更、协议日志、被动模式回退和逐字节的上传下载。负例在发送部分数据后返回 426，校验 FAT32 上原文件完整。`reversi` 从 Game Center 启动，独立计算合法翻子结果并核对整盘棋与重开。

`python3 tests/stage2-desktop/check-ftpd.py /tmp/k64-ftpd --bin-dir build/fasm2` 从原版 Network → Servers 菜单启动服务端。宿主客户端通过仅绑定宿主回环地址的 QEMU 转发端口连接，验证并行登录、账户权限、目录隔离、PASV/EPSV/PORT、目录管理及二进制传输。用例逐字节核对超过两倍 TCP 发送环容量的文件，再连续下载 24 次，检查 TIME_WAIT 期间可重用被动端口。覆盖上传期间先确认数据已经写入暂存区，再关闭服务并检查 FAT32 中原文件和其他账户的数据。

```sh
python3 tests/stage2-desktop/run-app-checks.py --jobs 2 ftpc reversi
```

`xonix` 用原版图块核对地图和玩家轨迹，并独立解码 FAT32 高分文件。`kosilka` 检查内置关卡和重试，`kosilka-pack` 使用临时磁盘上的双关测试包检查换关与通关。

`kpack` 在临时磁盘中放入原版字体和两种带过滤的 KPCK 样本，从桌面操作压缩、解包和错误目标。宿主用 Python LZMA 独立解码，并逐字节比较 FAT32 输出。`c4` 从 Game Center 打开四子棋，核对原版 PCX 颜色、电脑应手、三种连线和满列处理。

```sh
python3 tests/stage2-desktop/run-app-checks.py --jobs 2 kpack c4
```

`animage` 从桌面打开图形编辑器，逐像素核对七种原版 CUR 光标、热点和离开画布后的恢复，检查 1 倍和 2 倍缩放坐标。导入 GIF 首帧、TIFF、XBM 和 XCF 后核对像素、PNG 另存和损坏文件回退。用例使用真实鼠标绘图，检查撤销、重做、选区及整幅画布的系统剪贴板传输。拖动硬轮廓时检查预览替换和多段连接，反向选区后检查边界拖移、右键取消和粘贴裁剪。Clipboard Viewer 的缩略图与独立解码后缩放的 BMP 逐像素比对，并检查图像和十六进制切换。通过 FAT32 读取导出的 BMP 和 PNG，用 Pillow 比较像素，也从宿主生成的图像反向验证导入。原生 ABI 探针另外检查堆隔离、收缩清零、图像剪贴板跨页读写及末尾短读。

`fasm` 从桌面编译并运行示例，将 FAT32 上的结果与宿主编译结果逐字节比对，然后检查长文件名头文件、SIMD 指令和错误恢复。镜像构建器的目录导入、Unicode 名称、跨簇目录和短名冲突由 `python3 tests/stage2-fs/fat32_model.py` 验证。

`appplus` 从原版快捷方式进入附加软件面板并启动 FTPC。`appplus-choose` 通过 Files 的目录选择器设置两个目录别名，启动程序并传递参数。`appplus-volume` 在单独的 FAT32 卷上安装样本程序，检查 APP+ 自动寻找附加目录。`donkey` 在 Game Center 启动原版游戏，核对字模、车道和暂停恢复。

`notes` 从 APP+ 打开便笺，核对原版复选框像素，修改、勾选及删除不同条目，并从 FAT32 回读笔记。`donkey` 另外录制 QEMU 的 PC 扬声器，分别验证换道和碰撞音序。

`playnote` 在 QEMU 中挂载 AC’97 设备并录制 WAV，验证跨过整个 DMA 环的八段音频，再将压缩采样的输出与宿主独立解码的波形对齐。`beat` 从 APP+ 打开原版节拍器，用键鼠调整速度、拍号和重音，检查录音中强弱拍的次序。两项均使用临时音频文件。手动启动时可通过 `--pcm-audio coreaudio` 将 PCM 路由到 macOS 宿主。

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 playnote-es1370` 使用 QEMU 的 ES1370 做同一套录音对照，覆盖 48 kHz 到 44.1 kHz 的转换、单声道扩展和 DAC2 DMA 环回卷。

`python3 tests/stage2-desktop/check-mp3info.py /tmp/k64-mp3info --bin-dir build/fasm2` 用 Run 和 Files 验证 MP3 Info。按 F3 选择超过 256 个 UTF-8 字节的文件名并检查返回的音轨标签。测试样本覆盖 MPEG 2.5、截断数据、跨块首帧、Xing 统计、ID3v2.4 页脚和 ID3v1.1 音轨。

`python3 tests/stage2-desktop/check-ac97snd.py /tmp/k64-ac97snd --bin-dir build/fasm2` 从 Files 打开 M3U，验证超过 256 字节的 UTF-8 相对路径、自动换曲、暂停、恢复、停止和标题栏关闭。QEMU 录音核对 32 位源码树附带的 `data/common/sine.mp3` 和带奇数字节元数据块的 32 kHz 立体声 WAV 的音高及左右声道关系。测试生成标准 XM 和 XMStrip 模块，核对普通差分和 ModPlug ADPCM 的两个乐段音高，验证暂停后按 End 跳转，以及拒绝样本数据截断的文件。

同一用例从独立播放列表窗口暂停、切换曲目并检查当前曲目高亮。关闭列表时主播放器继续运行，关闭主播放器时列表自动退出。两首曲目的循环用例检查顺序、末曲回绕和关闭循环后的停止状态，并从录音量化左右声道衰减，确认换曲时保留平衡。另通过 Run 执行 `ac97snd -h /walk.wav`，逐帧核对桌面与任务栏，并录制 PCM 验证单曲完整播放。

`python3 tests/stage2-desktop/check-volume.py /tmp/k64-volume --bin-dir build/fasm2` 从 System Panel 打开 Volume，核对原版图形和鼠标、键盘操作。用三种频率的录音测量 5 档、满档和静音的实际信号，并用同一块 FAT32 盘冷启动核对静音恢复。冷启动用例也检查 Ctrl+Alt+方向键、弹窗复用和 MyKey 精确绑定优先级。

`python3 tests/stage2-desktop/check-hda-pci.py "$FASMG"` 在 x86-64 宿主或 Rosetta 下执行驱动的 PCI 初始化代码。设置 `INCLUDE` 指向 fasm2 的 include 目录。夹具检查配置寄存器的访问宽度、修改范围及探测失败时的恢复。

`playnote-hda` 和 `playnote-hda-ich9` 使用相同音源测试 Intel HDA。前者使用 ICH6 上的线路输出，后者使用 ICH9 上地址为 2 的扬声器编解码器。手动验证 HDA 时运行 `python3 tools/run-qemu-debug.py --desktop --pcm-device hda --pcm-audio coreaudio`。

`python3 tests/stage2-desktop/check-hda-jack.py --bin-dir build/fasm2` 在隔离内核中模拟同时具有扬声器和耳机的编解码器，验证触发式插孔先测量后读取、测量超时和恢复、共享路径、外部放大器、插入与拔出、静音命令失败后的恢复，以及固件禁用检测时的输出。

`playnote-sb16` 与 `playnote-sb16-alt` 用相同音源测试 Sound Blaster 16，分别使用 `0x220`／DMA 5 和 `0x240`／DMA 6。后一项同时配置一块没有编解码器的 HDA 控制器，验证系统能回退到 SB16。宿主检查左右声道、八个频率的顺序和 KPCK 样本波形。

`lines` 从 Game Center 打开 Color Lines，读取棋盘和三个预告颜色，通过鼠标选择、取消、移动，再验证补子、F2 重开和退出。同一用例用宿主 C 编译器运行对局规则，覆盖路径阻塞、四向交叉消除、补子触发消除和满盘纪录。

`ataka` 从 Arcade 启动游戏并比对原版标题和盾牌像素，测试四方向切换、加血、扣血、暂停继续、重开和失败返回菜单。从 QEMU 录制的 WAV 检查格挡与漏接的音调。

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 2 soko freecell solitare codemaster` 可并行复验。Soko 先用宿主 C 编译器检查三种规则、异常输入和全部 66 个关卡集，再用 QEMU 核对原版皮肤、翻页、推箱、重开、输入文件名和 Microban 第一关通关。镜像检查逐字节比对各个数据文件。

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 2 lasertank bomber` 检查 Laser Tank 的菜单、翻页、射击搭桥、暂停和通关，以及 Bomber 的选关、音量、翻滚和投弹。音频用例用原始飞机声重采样后的双声道波形与 AC97 录音比对。具备同级原版源码目录时，`python3 tools/gen-lasertank.py --check` 可重新生成汇编，并在宿主以未定义行为检测器检查 48 关的四个起始方向、射击和移动。

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 2 tanks rforces fara arcanii` 检查 Tanks 弹道和碰撞、Rocket Forces 鼠标射击、Fara 排行榜持久化以及 Arcanii 操作。每个实例使用独立磁盘。

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 2 almaz megamaze phenix` 验证 Almaz 采集和射击、MegaMaze 各玩法的初始画面和操作、Phoenix 帮助、暂停、弹药及胜利界面。三款程序可在含原版源码的工作区运行各自的 `tools/gen-应用名.py --check`，确认提交的资源与转换结果一致。

| 验证内容 | 命令 |
| --- | --- |
| Dungeons 画面、交互与方向键 | `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 dungeons` |
| Dungeons 宿主通关探针，需原版源码、Clang 和 Pillow | `python3 tools/gen-dungeons.py --check --probe` |
| KTerm 连接串口，对端从 TCP 读取真实字节 | `python3 tests/stage2-desktop/check-serial.py --bin-dir build/fasm2 --kterm`，加 `--usb` 测 FTDI |
| OBJCONV 转换格式及重定位记录 | `python3 tests/stage2-desktop/check-objconv.py --bin-dir build/fasm2` |
| TinyCC 在系统内编译、运行、传参及失败保护 | `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 ktcc` |
| TinyCC 字符串、64 位数值边界、跨 64 KiB 读写及 FAT32 内容核对 | `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 ktcc-streams` |
| TinyCC 共享文件偏移、缓冲、临时文件生命周期和 DEF 解析 | `python3 -B tests/stage2-desktop/check-ktcc-dup.py --bin-dir build/fasm2` |
| EasyShot 英俄切换、目录输入、定时截图和 PNG 校验 | `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 easyshot` |
| BarsCfg 双面板设置、独立开关、快捷方式草稿及位置恢复 | `python3 tests/stage2-desktop/check-barscfg.py --bin-dir build/fasm2` |
| 系统内 C-- 原例编译、窗口输入、控制台及定时回调 | `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 cmm-compiler` |
| 系统内 C-- 数学解释器、集合输出和一万项数组及字典 | `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 cmm-containers` |
| 系统内 C-- 目录、控件、图像、背景、ABI 版本和 Notify 两种构建的逐像素对照 | `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 cmm-graphics` |
| 系统内编译 Pipet，采样、冻结、复制两种色值，由第二个程序读写剪贴板，并在 ClipView 检查块文本 | `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 cmm-pipet` |
| 预装 Pipet 边缘取色和剪贴板、Hex 保存、Diff 对齐、EntropyView 图表 | `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 pipet binary-tools` |
| 系统内 C-- 菜单回传和 PigEx 解压启动 | `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 cmm-helpers` |
| ClipView 缩放、保留当前条目、文本和十六进制预览，Dicty 输入框编辑 | `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 2 clipview dicty` |
| Diff 文件选择、重复行对齐、首处差异、分屏和横向滚动 | `python3 tests/stage2-desktop/check-diff.py --bin-dir build/fasm2` |
| Notes 标题栏拖动、重启恢复位置、行编辑和 DL 下载 | `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 2 notes dl` |
| DL 总时限、提交前超时和测速 | `python3 tests/stage2-desktop/check-dl-timing.py` |
| Appearance 控件预览、列表导航和设置保存 | `python3 tests/stage2-desktop/check-appearance.py --bin-dir build/fasm2` |
| DGen 带空格路径、双人控制、改键重载、GST 存取档和复位 | `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 dgen` |
| UEFI 安装校验、冲突及写入回滚 | `python3 tests/stage2-desktop/check-install-uefi.py --bin-dir build/fasm2` |

UEFI 安装测试加 `--qemu` 会在临时目录构建模拟 U 盘和硬盘，分别启动桌面并运行 CHIP-8，还会检查硬盘私有目录缺少 RAM 盘时拒绝混用默认目录的文件。仓库的 OVMF 在本地未枚举 USB 启动盘，USB 用例优先使用 QEMU 或系统 ovmf 包的固件。可以通过 `K64_USB_OVMF` 指定支持 USB 启动的完整 x86-64 固件文件。测试无需连接真实磁盘。


`tools/gen-ktcc.py --check` 在宿主机运行编译器探针，检查多文件链接、无法解析的符号、超大数据段及禁止覆盖输入。它还会用本地 Clang 重新生成汇编并比对，编译器版本会影响生成结果。

`rdsave` 用例按完整启动盘容量设置客机内存。源盘预置 Docky 配置，避免第一次进入桌面自动写入配置。测试先尝试保存到源盘，再导出到另一块 FAT32 盘，逐字节比较整个镜像，包括空闲扇区。

`python3 tests/stage2-blk/check-image-runs.py` 覆盖 RAM 盘连续和分段访问、跨段写入及导出。配合 `python3 tests/stage2-mm/check.py` 检查 BootInfo 中分段地址的范围、类型、对齐和重叠。

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 2 arkanoid invaders` 在 QEMU 中检查 Arkanoid 的挡板边界、砖块变化、四次发球、姓名编辑、重开及 FAT32 成绩重载。Invaders 以原版 GIF 像素校验菜单、敌阵、移动、发射和暂停，宿主用例另查八组阵型、计分、关卡切换及榜单编码。

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 2 heliothryx marble` 检查两个共用 RS 运行库的游戏。Heliothryx 用例识别菜单高亮条、缩放、生命值和弹药条，覆盖射击、弹药恢复、暂停、继续、退出，并检查 AC97 录音的采样率和波形。

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 2 fridge klavisha` 在宿主检查课件边界、换行、错误和速度统计。QEMU 验证普通及压缩课件、俄语输入、重试和游戏中心启动，并对照原始图片检查 Fridge 的翻转、通关、重开和退出。

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 checkers` 先在宿主交叉检查走法生成和执行，包括开局、连吃、反吃、升王、电脑应手、棋谱分支和 32 局固定种子的随机走子。QEMU 识别 24 枚棋子，验证鼠标走子、电脑合法应手、棋谱前后翻看、旋转、新局、双人模式和 `-ssf` 曲面棋盘。

`python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 21days` 先用宿主 C++17 编译器验证字符串、切片、扩容和数字格式化。QEMU 按 CP866 字形检查菜单、七页引言、教程、调速上下限、成就和退出确认。通过状态栏数字验证时间回溯的余额限制、处理消息后的收入和未读计数。

`codemaster` 先在宿主验证消行计分、114 个词条的猜字和胜负、拼图旋转及通关。随后在同一 QEMU 桌面依次运行三个应用，检查按住鼠标变位、暂停恢复、键鼠分别选字及单格四次旋转的像素。测试从镜像所用的压缩文件提取原版位图，不依赖相邻源码树。

`solitare` 在宿主检查 4096 个种子的发牌、整列拖放、归位计分、胜利动画和重玩。QEMU 从牌角识别点数和花色，验证七列开局、非法拖放回退、24 张底牌互异和翻完后回收。

`freecell` 对 QEMU 画面中的牌面点数和花色逐一解码，验证开局 52 张牌各出现一次，再拖牌检查空闲单元与非法落点。宿主规则用例覆盖整叠移动、空位限制、基础牌堆和胜局判定。另从运行框打开 `/kolibrios/games/freecell`，验证空桌、New game 发牌、反色选中、单张转移、重发和 Exit。该分支的宿主测试检查 4096 个种子各连续发牌 4 次，另测临时槽、异色交替和归位。可集中运行本批游戏及目录用例。

```sh
python3 tests/stage2-desktop/run-app-checks.py --jobs 3 lines ataka freecell games-custom
```

`thashview` 通过 APP+ 和 Files 选择镜像内的 `EXAMPLE.ASM`。宿主用 Python `hashlib` 独立计算 MD5、SHA-1、SHA-256，逐个与来宾窗口中的十六进制摘要比对。随后用实际按钮复制、粘贴并验证摘要相符和一位不同两种结果。

同一用例核对三条纵向排列的通知及原版图标，点击关闭其中一条后继续向校验工具键入字符，再等待超时并核对桌面像素恢复。普通原生 ABI 探针覆盖通知的空输入、超长文本、非法图标、不可读地址和换行符。


Cubeline 和 N-Sider 的应用检查分别覆盖 APP+ 的线框动画和全屏切换，以及 Game Center 的关卡、编辑器、导出和 FAT32 存档。两项可以共用一次构建。

```sh
python3 tests/stage2-desktop/run-app-checks.py --jobs 2 cubeline nsider
```

### Marble Match 3

```sh
python3 tests/stage2-app/check-native-fasm.py
python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 2 marble marble-save
```

主机用例检查代码和数据段的对齐填充。桌面 CI 中的 `marble` 从游戏中心启动程序，按棋子颜色寻找可消除的相邻交换，检查选择框、分数变化和 Esc 返回与退出，并检查 QEMU 录制的 AC97 波形。

`marble-save` 额外等一整局结束，从临时 FAT32 卷读取 `/MARBLE.DAT`，检查四字节最高分，再开始新一局。该长用例可以单独运行。

### 窗口尺寸变化

```sh
mkdir -p build/ci
cc -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/resize-client.c -o build/ci/resize-client
build/ci/resize-client
python3 tests/stage2-desktop/check-window-control.py
python3 tests/stage2-desktop/check-thread.py --bin-dir build/fasm2
python3 tests/stage2-desktop/run-app-checks.py --jobs 2 dicty fnav
```

宿主机模拟扩容失败以及查询与确认之间再次拖动，核对旧画布保留、重试及缩小后的堆长度。窗口控制探针检查未注册调用、非法最小尺寸、过期确认和跨进程请求。Dicty 在 QEMU 中拖动右下角，逐像素核对最小尺寸、最大化和还原后的释义字形。fNav 检查扩展名列与状态栏的位置，并核对还原后可见的文字。

### Dicty 与 Speech

```sh
mkdir -p build/ci
cc -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/dicty-model.c -o build/ci/dicty-model
build/ci/dicty-model
python3 tests/stage2-desktop/run-app-checks.py dicty
```

宿主机逐个用小写词头查询两份词库，另测重复与残缺记录。对 Marat 的 314 个音节核对采样偏移、重采样后的长度和截断输入。QEMU 从 APP+ 进入 Dicty，核对 F6 界面切换、俄文剪贴板往返、英俄和俄英释义字形、未命中提示、长文本滚动和启动参数。测试用例还启动独立 Speech，并将 AC97 录音中的音节与原版采样逐段比对。

### fNav 与 Classic KFM

CI 中的 `fnav-model` 直接编译 [fnav-host.c](../tests/stage2-desktop/fnav-host.c)，用模拟的目录读取和堆分配调用检查 12,000 项排序与历史恢复、32,768 项上限、读取中断、内存不足及切换目录后的空间回收。该用例还覆盖中文光标定位和西里尔字母跳转，无需系统镜像。桌面用例另行检查在两个汉字之间插入字符，并用剪贴板里的原名创建空文件，核对 FAT32 上两个文件的内容。

同一模型用模拟文件服务检查删除预检失败、目录任务等待后取消、分块复制中断和重试。取消时检查写入暂存区、目录任务和源文件描述符是否释放。桌面脚本使用 KFM 的跨块文件 `LARGE` 校验复制、改名、移动后的完整内容，再复制并删除嵌套目录，确认源目录仍可读取。

`tools/check-ci.sh` 中的 `kfm-batch-model` 直接编译 KFM 的 C 实现，用模拟文件服务检查全选、反选、后续项重名时零写入、预检后源项变化、部分移动后中止、双栏刷新及目录树删除。桌面用例还在复制两个文件后用 Ctrl+A 全选并再次复制，核对进度结果和 FAT32 目录，确认后续重名会阻止第一个目录被复制。

大文件用例在宿主模拟短读、源长度变化、暂存失败、空间不足、目标抢先创建和中途取消，检查文件描述符 0 也能正确关闭。桌面 KFM 用例复制有非整块尾部的 B.TXT，比较 FAT32 源和目标的全部内容、属性、创建时间、访问日期和修改时间。原生探针 `native-probe.asm` 的 `check_stream` 检查复制提交时的源属性不符、目标已存在、长度不符和非只新建模式，并在拒绝后验证撤销或常规提交流程。

跨卷移动也使用上述宿主失败用例，另外检查同卷大文件只重命名、源描述符被占用、目标已发布但源清理失败时刷新两栏。双卷用例 `tests/stage2-desktop/check-volumes.py` 运行原生探针的 `check_stream_move`。探针先用未读到文件尾的描述符提交，再用已读完的描述符提交，分别验证参数错误和额外打开的描述符阻止移动。关闭额外描述符后重试同一暂存流，宿主核对第一卷不再包含 SMFROM.BIN，第二卷 SMTO.BIN 包含完整的 16 KiB 数据和 173 字节尾部。

KFM 粘贴用例检查损坏的尾部记录、异常计数、1025 项列表、确认后重名以及剪贴板或介质在传输中变化。取消和部分移动后保留剪切记录，完整移动成功后按版本移除。桌面用例 `check-files-batch.py` 让 Files 复制后退出，在 KFM 中先取消再确认，逐字节核对超过 16 KiB 的文件和子目录，随后从 KFM 剪切回 Files。双卷探针还在源和目标创建前分别查询路径卷号。

KFM 批处理宿主用例模拟分步目录复制的进度、取消、空间不足和任务占用。原生目录复制用例 `check-native.py --directory-copy` 在子目录中创建 98,317 字节文件，分别检查部分复制后取消、源目录写入使任务失效和重试成功。探针在各步之间尝试打开目标，确认发布前不可见。宿主比对源和目标文件内容、时间属性和独立簇链，并遍历卷中所有可达目录及文件，检查新分配的簇是否有遗漏。

分步目录移动和删除的宿主用例覆盖取消、空间不足、占用和提交后的清理失败。双卷原生探针 `check_tree_jobs` 在长目录名下创建空文件、大文件和 34 个额外条目，分别取消移动与删除。探针在遍历暂停后打开已经检查过的空文件或大文件，要求提交返回占用错误，关闭后重新发起操作。宿主 `check-volumes.py` 对两个卷检查 FAT 副本和新分配簇的可达性。

`kfm-batch-host.c` 检查目录操作遇到 `TREE_WAIT` 后的重复等待、恢复和 Esc 取消。`check-native.py --directory-copy` 的 `check_parallel_trees` 让父进程暂停向 tmp7 的复制。子进程尝试取消父任务、卸载 tmp7 和向同一目标发起复制，分别应得到 −1、−12 和 −16。随后子进程从同一源复制到 tmp8，再带着一个未完成任务退出。父进程恢复后检查两个目标的嵌套文件、未发布的目录名和临时盘卸载结果。

宿主用例 `tests/stage2-desktop/file-navigation-host.c` 检查 KFM 原版图标映射、错误索引、缺少结束标记、滚动条两端和拖动方向。CI 中对应 `file-navigation-model`。

KFM 桌面用例逐像素检查上级目录、文件夹和 TXT 图标，并测试数字键盘、目录上的 F4 和选盘列表首尾跳转。fNav 在子目录修改排序后返回，检查光标是否仍指向同一目录。通过 QMP 输入侧键测试前进与后退，在 60 个文件的目录中拖到底部并点击轨道向上翻页。

`python3 tests/stage2-desktop/run-app-checks.py --jobs 2 fnav kfm` 为两个应用分别创建临时 FAT32 卷，fNav 卷额外包含一个超过 223 字节的 UTF-8 文件名。fNav 用例通过原版字体字形核对地址、目录、排序和多选，通过磁盘文件内容检查复制、移动、重命名、新建和删除。另测右键菜单、中键导航和两个桌面入口。粘贴覆盖 Esc 取消、鼠标确认、重名拒绝、退出后再次粘贴及 Files 接收。随后从 KFM 用 F4 打开长文件名，检查 Tinypad 保存后的原路径和内容。KFM 用例覆盖双栏和卷选择，防止共用文件接口引入回归。

### 长路径接收端

`python3 tests/stage2-desktop/run-app-checks.py --jobs 2 kiv-png zsea animage cedit rtfread fb2read unz` 可一起检查这些应用。KIV 用不同图案检查前后切换，ANIMAGE 按颜色数量检查 BMP 位深、调色板顺序、行补齐和位打包，导出后逐像素比对，CEdit 检查保存是否写回原长文件名。RtfRead 用红、蓝两种标题区分原文档和新文档，FB2Read 核对长路径书籍的 CP1251 字形。zSea 运行原有浏览回归，和 KIV 共用目录读取代码。

### CncEditor

```sh
mkdir -p build/ci
cc -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/cnc-document.c -o build/ci/cnc-document
build/ci/cnc-document
python3 tests/stage2-desktop/run-app-checks.py cnc-editor
```

宿主机检查原版样例的 511、11、14 个点分组，并覆盖移动选区、混合换行、坐标精度、无效输入和写入容量。QEMU 从 APP+ 进入，在参数框中缩到最小窗口，用 Tab 切换字段并还原。创建矩形后选中重合点中的首点并修改横坐标，保存 NC，再放大窗口、最大化、还原并导出 PNG。检查临时 FAT32 卷里的 NC 内容和 PNG 尺寸、像素。随后打开原版样例，切换整体与分段视图，另存为后逐字节比对。

### Guide

`python3 tests/stage2-desktop/run-app-checks.py --jobs 2 guide webview` 并行检查本地手册和浏览器。Guide 用例从 APP+ 进入，通过 Tab 和回车访问两张子页并返回，用俄文标题字形确认页面。随后点击四个 DocPack 链接和 FASM 手册，检查 CEdit 标签，并用 Ctrl+End 核对手册末行。硬件页面中更改系统配置的工具不在此用例内。

### LogEl

修改电路模型或编辑器后用 `python3 tools/gen-log-el.py` 更新汇编。附加 `--assets ../kolibrios/programs/media/log_el` 可重新打包图标和光标。完成桌面构建后运行以下检查。

```sh
cc -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/log-el.c -o build/user-log_el/model
build/user-log_el/model user/log_el/examples/*.txt
python3 tests/stage2-desktop/run-app-checks.py --jobs 2 log-el appplus
```

宿主模型对原版 16 个电路执行解析、保存和重读，比对元件、标签和全部导线单元。用 `MN_4BIT.TXT` 遍历 16×16 种输入，每组推进 900 个节拍，读取八个输出位核对乘积。另测运行中切换与门输入和损坏的文本。QEMU 从 APP+ 打开编辑器，核对缩放数字、绘线、绝缘交叉、放置元件和 FAT32 保存，再从 Run 传入 `AND_2.TXT`，检查输入切换、输出电平和停止复位。

### Image Transform

`python3 tools/gen-vox-creator.py --transform` 从 C 生成 x86-64 汇编。附加 `--toolbar ../kolibrios/programs/media/img_transform/toolbar.png` 可重新打包原版图标。修改公共解码器后再运行一次不带参数的生成器以同步 Vox Creator。

```sh
cc -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/img-transform.c -o build/user-img_transform/model
build/user-img_transform/model
python3 tests/stage2-desktop/run-app-checks.py --jobs 2 img-transform vox-creator appplus
```

宿主检查恒等映射、奇数边界、倾斜平行四边形和零宽选区。QEMU 从 APP+ 启动，打开 256×128 测试图，拖动角点、方向键微调、数字键选点，切换预览和尺寸。开启两条辅助线后保存，通过 FAT32 模型读回 PNG，逐像素对比，再检查取消打开和窗口放大。Vox Creator 用于验证共享解码器的六种输入格式和 VOX 输出。

### Simple Paint 和 Pic4

修改 C 源码后用 `python3 tools/gen-media.py` 重新生成两个应用的 `core.inc`，再通过 fasm2 构建桌面镜像。运行以下命令检查 APP+ 入口和桌面交互。

```sh
python3 tests/stage2-desktop/run-app-checks.py --jobs 2 paint pic4 appplus
```

Paint 检查连续黑线的笔宽、红线覆盖、窗口放大后保留笔迹和白色擦除。Pic4 检查预览、三种通道偏移、四个条带宽度、平铺、拉伸、纯色背景和 `pic4 boot`。壁纸取样点要避开 APP+、图标和鼠标。修改内核壁纸路径后再运行 `check-kiv-wallpaper.py` 和 `check-deskcfg.py`。

### Vox TGL

```sh
mkdir -p build/ci
cc -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/vox-tgl.c -o build/ci/vox-tgl
build/ci/vox-tgl user/voxel/models/*.vox
python3 tests/stage2-desktop/run-app-checks.py --jobs 3 vox-tgl vox-creator vox-mover voxel
```

宿主机检查全实心模型旋转后的六向遮挡、粗细体素交界面、对角法线、第 11 层读写及 9 个随盘文件。QEMU 从 APP+ 打开两个相邻体素，验证 10 个外露面、八张视图、方向键和鼠标旋转、外框、平滑光照和自动旋转。切换到第 1 层后应为 1 个体素和 6 个面。保存后对比原始字节，并通过 Run 打开 House1。

运行 `python3 tools/gen-tinygl.py --vox-tgl` 可单独生成查看器汇编、动态导入表和原版图标。修改共用的 `user/voxel/tree.h` 后，还需重新生成 Vox Creator、Vox Mover 和 VoxelEditor。

### Vox Mover

```sh
mkdir -p build/ci
cc -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/vox-mover.c -o build/ci/vox-mover
build/ci/vox-mover user/voxel/models/*.vox
python3 tests/stage2-desktop/run-app-checks.py --jobs 2 vox-mover voxel
```

宿主机逐个检查 9 个原版模型的平移坐标、颜色和源树编码，另测旋转、层级选择及越界回绕。QEMU 从 APP+ 进入，打开临时卷中的两个角点，绕 Z 旋转后施加 (−1, +1, −1) 偏移，重复预览并保存。测试逐字节核对源文件和输出文件，再让 VoxelEditor 打开结果，检查两个切面的颜色。

使用 `python3 tools/gen-voxel.py --mover` 更新汇编。重新提取原版图标时加上 `--toolbar ../kolibrios/programs/media/voxel_editor/utilites/toolbar_m.png`。改动共享视图代码后也需执行不带参数的 `python3 tools/gen-voxel.py`。

### Vox Creator

```sh
mkdir -p build/ci
cc -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/vox-creator.c -o build/ci/vox-creator
build/ci/vox-creator
python3 tests/stage2-desktop/run-app-checks.py --jobs 2 vox-creator appplus
```

宿主机检查纹理尺寸不匹配、黑色透明、三面颜色优先级、内部体素剔除、分层生成、追加与旋转。QEMU 从 APP+ 启动，通过 Files 依次选择 PNG、BMP 和 JPEG，保存后独立解析 FAT32 中的 VOX，检查 8³ 立方体外壳全部 296 个体素的坐标和颜色。第二组大纹理覆盖 TIFF、XCF 和 XBM、缓冲区扩容及停止生成。最后在 VoxelEditor 中核对已保存的三面颜色。

修改 C 代码后运行 `python3 tools/gen-vox-creator.py`。重新提取原版图标时加上 `--toolbar ../kolibrios/programs/media/voxel_editor/utilites/toolbar.png`，需要 Pillow。修改共享的 `user/voxel/render.h` 或 `tree.h` 后还应运行 `python3 tools/gen-voxel.py`。

### VoxelEditor

```sh
mkdir -p build/ci
cc -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/voxel-model.c -o build/ci/voxel-model
build/ci/voxel-model user/voxel/models/*.vox
cc -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/voxel-layout.c -o build/ci/voxel-layout
build/ci/voxel-layout
python3 tests/stage2-desktop/run-app-checks.py voxel
```

宿主机逐个读取 9 个模型，绕每个轴各转四次，检查重新编码的每个字节。另测截断树、重复方向、节点回收和跨层级操作。voxel-layout 使用模拟 INI 值和鼠标事件调用实际绘制代码，覆盖默认配置、自定义窗口、工具栏换行边界、两种相机、跨分区的粗体素和滑块拖动。另测文件缓冲区扩容、分配失败以及模型容量上限。

QEMU 从 APP+ 启动，绘制、复制、擦除并切换切面。缩到 550×390 后使用切面滑块和第二行工具，再最大化、还原并拖回原尺寸。另存为后检查临时 FAT32 卷中的八叉树字节并重新打开。House1 覆盖旋转复位、光照切换和 2×2 采样，Transfiguration 检查大模型初始分区和滚动条。

QEMU 逐像素核对四种工具指针的颜色、热点和透明区，检查格雷码调色板、单个体素的深度明暗、正视缩略图和 Shift 绘制。宿主机用例还检查两套深度表各层级的对称性和缩放前后的混色值。

改动 C 源码后运行 `python3 tools/gen-voxel.py` 重新生成汇编。只有重新提取原版工具资源时才需要 Pillow，命令为 `python3 tools/gen-voxel.py --toolbar ../kolibrios/programs/media/voxel_editor/toolbar.png`。

### Info3DS

运行 `python3 tests/stage2-desktop/run-app-checks.py --jobs 2 info3ds info3ds-user`。两项检查分别从 APP+ 启动 Pro 与 User。Pro 检查结构树折叠、十六进制内容和内存删除标记。User 检查骑士模型关闭和恢复材质时的画面变化。两者都检查平滑着色、线框覆盖面积与恢复实体后的画面校验值。

Pro 还会打开独立坐标窗口，将第一个顶点的 X 改为 123.5，选择前两个顶点并平均 X。关闭子窗口后检查主窗口预览变化，通过 F2 另存为 `/edited.3ds`。用例从临时 FAT32 镜像读回文件，逐字节比较删除版本块、修正根长度和更新坐标后的结果，同时确认原文件未改动。最后再次打开子窗口，检查主窗口关闭时子窗口也退出。

宿主机用例直接编译客户端使用的解析器，检查 21 个原版模型、骑士材质分配、截断输入、嵌套深度、STL 拆分、删除后的长度、坐标输入、三轴平均和非法顶点更新。可单独运行以下命令。

```sh
mkdir -p build/ci
cc -std=c11 -Wall -Wextra -Werror tests/stage2-desktop/info3ds-model.c -o build/ci/info3ds-model
build/ci/info3ds-model user/view3ds/house.3ds user/view3ds/models/*
```

### Blocks

运行 `python3 tests/stage2-desktop/run-app-checks.py --jobs 2 blocks tinygl`。Blocks 从 APP+ 进入模型目录，在 Files 按 Enter 通过文件关联打开小鸟。F3 在 Files 中会进入十六进制预览。测试比较旋转前后和复位后的画面，操作装配滑块与 Show active level，检查单步显示时积木覆盖面积缩小，最后按 Esc 返回目录。

### M2View

执行 `python3 tests/stage2-desktop/run-app-checks.py --jobs 2 md2view cubeline`。M2View 用例在临时 FAT32 镜像中构造一个三角形模型和带行填充的 PCX，核对配置指定的调色板颜色、Open 文件关联与无贴图显示。越界顶点索引及越过行尾的 PCX 游程应进入可退出的错误窗口。

随后从 APP+ 启动随附的双模型场景，检查动画、暂停、相机旋转和恢复、文字开关、线框、顶点、恢复贴图、全屏往返及退出。比较相机恢复时只取视口内容，排除帧率文字。

### GLU

运行 `python3 tests/stage2-desktop/run-app-checks.py --jobs 2 tinygl glu`。两个 QEMU 实例共用构建结果，分别运行三款基础示例和三款曲面示例。

`glu` 从 Run 依次启动 glu0、glu1 和 glu2，检查三种材质颜色、旋转后反向恢复、缩放及退出。两款有光照的示例还检查每种材质的色阶、点与线框的像素覆盖面积、恢复填充后的画面校验和，以及按住左键移动后的画面变化。用例检查图形行为，尚未与原版逐像素比对。

### CubeText 和屏保入口

`python3 tests/stage2-desktop/check-cubetext.py --bin-dir build/fasm2` 在双核 QEMU 检查标题、FPS 标签、图像颜色与原版 BMP 调色板的匹配、相邻帧变化、F 全屏往返和 Esc 退出。随后用 `@ss` 启动，检查无标题全屏持续旋转、单像素鼠标移动唤醒及终端运行 `/SYS/@SS` 的返回状态。`check-appearance.py` 检查设置页的 CubeText 和 Newton 条目。

### TinyGL

六个示例均通过 K64APP01 导入表动态链接 `/LIB/TINYGL.K64`。修改导出或导入表后，通过 `python3 tools/gen-tinygl.py` 重新生成汇编，再执行 `K64_NATIVE_TEST=1 ./build_fasm2.sh` 同步更新桌面和原生探针镜像。

执行 `python3 tests/stage2-desktop/run-app-checks.py --jobs 2 tinygl textures1`。TinyGL 用例在同一个 QEMU 桌面依次通过 Run 启动三个程序，逐次验证退出后回到桌面。

- Spin 检查线框像素数量、颜色变化及连续帧差异。
- TexObj 检查纹理白底、左右交换后左侧主色的改变及同色时的旋转。
- Array0 检查插值色阶和覆盖面积。分别绕两个轴旋转并反向恢复，放大后缩回，每次恢复都比较视口校验和。

并行的 `textures1` 单独检查 Globe，它使用自己的绘制代码。

### Globe

运行 `python3 tests/stage2-desktop/run-app-checks.py textures1`。用例从 APP+ 打开 Globe，检查经纬网、黄色数值和北太平洋与澳大利亚的相对位置，分别用左右和上下方向键旋转再转回。鼠标缩放后通过键盘恢复，比较画面校验和，最后恢复经纬网并用 Esc 返回 APP+。

### 3dsHeart

运行 `python3 tests/stage2-desktop/run-app-checks.py --jobs 2 3dsheart cubeline` 可并行检查两款动画。3dsHeart 用例从 APP+ 启动，比较连续截图中的模型面积、颜色和画面变化，检查旋转、四种着色模式、调色、画家算法、缩放和 Esc 退出。检查结果不能证明每帧与 32 位版逐像素一致。

### APP+ ASCII View

运行 `python3 tests/stage2-desktop/run-app-checks.py asciivju`。用例从桌面进入 APP+ 的 ASCII View，核对 CP866 字形、翻页、方向键回卷、网格空隙、鼠标切换字体及代码读数。


## 文件系统卷标

QEMU 探针读取 FAT32、EXT4、exFAT、NTFS、XFS、ISO 9660 和 Joliet 卷标，覆盖 CP866、UTF-16、访问不同卷及错误缓冲区。Files 界面验证当前 EXT 卷的标签，并检查同一虚拟光驱换盘后的标签更新。

```sh
python3 tests/stage2-desktop/check-volume-label.py --bin-dir build/fasm2
```

## EXT 数据卷

容量查询覆盖带日志的只读 EXT4 卷、EXT2 空闲块用尽及回收后的计数。

原生文件信息写入的用例分别验证 EXT2 和 EXT4 的访问日期和修改时间。通过符号链接设置时间后核对目标 inode，检查无效闰日、旧 inode 的 2038 年溢出、不可变文件和日志保护卷。宿主重算 EXT4 inode 校验和，并逐字节核对卷镜像。用例随 EXT 套件运行，也可单独执行。

```sh
python3 tests/stage2-desktop/check-ext.py --timestamps-only --bin-dir build/fasm2
```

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

容量查询验证了从备份引导区挂载的卷、可写卷删除后的空闲计数、跨两次调用继续扫描非连续位图、忽略尾部填充位，以及拒绝循环 FAT 链。

`python3 tests/stage2-desktop/check-exfat.py --bin-dir build/fasm2` 在 QEMU 挂载 MBR 类型 07 的 exFAT 夹具。用例通过备份引导区恢复发现，按卷内的大小写表查找 UTF-8 名称，核对跨簇目录项、连续文件、碎片文件、未初始化尾部和递归复制。原生探针验证目录枚举、文件统计、定位和读取。另有两个引导区均无效的卷，并逐字节检查源盘未被修改。

同一脚本并行验证可写卷上的属性及时间戳更新、目录项校验值重算、跨簇文件删除、连续和碎片化分配回收以及空目录删除。用例覆盖打开描述符、只读属性、非空目录和错误分配位图对删除的阻止。宿主逐字节比较预期盘面，也核对备份引导挂载的卷保持原样。

## XFS

`python3 tests/stage2-desktop/check-xfs.py --bin-dir build/fasm2` 在 QEMU 中挂载 XFS v4 整盘和 v5 MBR 分区。用例覆盖内联目录、目录块、UTF-8 名称、逐字节大小写匹配、跨 allocation group 的读取、稀疏和未写入区段、递归复制到 FAT32，以及损坏的 inode CRC 拒绝。原生探针通过文件描述符列目录、查询大小和定位读取。宿主比较两块源盘的全部字节，确认它们保持只读。

探针还核对目录枚举和 stat 的修改时间，以及文件属性接口的访问日期、创建时间和百分秒。夹具覆盖 v4 的旧时间格式、启用 Bigtime 的 v5 卷上混用两种 inode 时间格式、2106 年的创建时间和无效纳秒字段。

extent 映射夹具涵盖 inode 内联表、v4 磁盘叶节点、v5 磁盘分支和叶节点，以及通过 B 树读取 v5 根目录。文件包含第一个键之前的空洞、未写入区段和跨叶空洞。原生探针验证 CRC 错误、归属 inode 错误或分隔键与叶节点不一致时，读取返回 I/O 错误。

目录索引夹具覆盖 v4 的块内索引和独立叶索引，以及 v5 多层目录树。两个同哈希文件置于相邻叶节点，中间有一条作废索引。宿主核对两个文件的不同内容，并检查损坏的 v5 目录索引无法用于打开文件。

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

覆盖保存用例检查同长度覆盖、非驻留数据替换、切换为驻留数据及清空文件。宿主核对四个名称读取同一份新数据、命名流仍存在及旧簇回收。空间不足时逐字节比较原卷。第二个新数据簇的写入故障须保留原内容、MFT 记录、目录索引和两份待修复标记。`--copy-only` 运行 CI 中的 Shell 同卷及跨卷复制用例，覆盖驻留文件、跨数据块的 20 KiB 文件、已有硬链接与命名流、别名自复制和跨卷移动。宿主核对 NTFS 源路径消失后原簇已回收，并验证只读目标、命名流及空间不足时源文件保留。

`--delete-only` 运行 NTFS 删除回归，GitHub Actions 的 QEMU 作业也使用这一入口。用例检查目录记录复用、非空目录拒绝删除、长名和 DOS 短名共同摘除、其他硬链接保留及最后一个链接的簇回收。外部叶节点写入失败时，文件记录和簇仍保留，卷保持待修复状态。

`--rename-only` 检查 NTFS 同卷改名，包括 DOS 别名、13 个 UTF-16 单元的名称、仅大小写变化、已有目标冲突，以及普通文件与目录树跨父目录移动。用例覆盖祖先名称位于扩展 MFT 记录中的移动，并验证拒绝移入后代、过期的父目录序列号以及长短名的父引用相冲突。改用较长名称的用例验证驻留 I30 根提升、外部叶节点分裂，以及空间不足时原卷逐字节保持一致。宿主核对原 MFT 记录序号、子项的父引用、硬链接、命名流和数据簇。GitHub Actions 在存储作业中运行该入口。

分隔键改名用例覆盖驻留根、外部分支、前驱或后继替换、仅改大小写和跨目录移动。目标叶节点满时，宿主核对索引分配长度、索引位图和文件记录序号。摘除空子树并扩容的用例确认写入新索引时保留旧根仍可到达的槽数据。

同卷覆盖移动用例核对源 MFT 引用、目标的其他硬链接、DOS 别名和命名流分配。用例覆盖替换空目录、拒绝非空目标或文件类型冲突，以及目标分隔键摘除后重新定位源键。另在写入被覆盖文件的 MFT 记录时注入故障，检查目标的旧分配仍被保留、卷继续拒绝写入，重启后可读取新名称。

空目录删除用例覆盖多层外部索引、驻留和非驻留索引位图，以及根节点已收回但仍保留分配空间的情况。带重解析键的目录、未分配的子块、游离索引块及重叠映射必须在写盘前拒绝。卷分配位图写入故障时，宿主核对目录键已摘除、簇和记录槽仍保留，且主卷和镜像保持待修复标记。

数据流回收用例覆盖逻辑尺寸大于卷的稀疏文件、带实际分配的普通及稀疏命名流、全空洞文件和负向簇差值。宿主核对恰好释放夹具记录的物理簇。跨流重叠、物理簇数不符、未声明的空洞和簇位图缺位必须拒绝，测试逐字节比对失败后的源盘。

内部索引键删除用例覆盖驻留根上的前驱替换、左叶为空时的后继替换，以及从多层外部分支寻找替代键。替代项原叶节点写入故障时，宿主检查父索引已保留新键、源叶和原文件记录未释放，重启后仍能复制替代项对应的文件。

空子树回收用例覆盖驻留根和多层外部分支，核对从右侧摘除空子树后仍能读取左侧内部键对应的文件。注入目录位图写入故障时，宿主检查外部分支已切换、空槽仍处于占用状态、原文件记录未释放，主卷和镜像保留待修复标记。

元数据用例通过 DOS 短名修改属性及时间，再通过其他硬链接读取。宿主核对 MFT、两个外部索引块和驻留索引根中的时间与属性。用例还覆盖世纪闰年、创建时间的小数部分、只读属性清除、指定时间的新建和零字节写入。

索引插入用例沿多层目录树写入三个叶节点，并在新增目录中继续写入文件。宿主核对键顺序、文件引用和分隔键，另测 MFT 扩展记录中的驻留索引、已满叶节点、未分配子块和跨游程写入中断。

索引扩容用例将几乎填满 MFT 的驻留索引迁到分布在四个物理游程中的外部块，并在扩容后再创建目录。空间不足时原卷应逐字节保持一致。写入第三个游程失败时，原索引根保持驻留，重启后仍可读取旧文件。

叶节点分裂用例检查两边的键、提升到根的分隔键、子块 VCN 和旧槽位图位。写入第二个新叶时注入故障，确认父记录和原叶逐字节保持一致，并在重新启动后读取原文件。

扩展 FILE 记录用例通过属性列表定位索引根、分配属性和位图，验证新节点落盘后提交的是索引所属的扩展记录。另一夹具把分配属性拆到两个扩展记录，并让一个复用槽横跨映射分界。宿主验证两个分配记录逐字节保持一致、相邻有效叶节点保留，以及物理游程重叠时拒绝分裂。创建和改名均有定向用例，故障后的旧目录另行重启验证。

跨记录追加映射用例检查首段长度和末段 VCN。位图扩容夹具将末段映射放在根所属的 FILE 记录并填满旧位图。写入首段或最终根记录时注入故障，核对盘上中间状态，以及重启后旧目录仍可读且新增条目尚未发布。

分离位图用例在提交根时注入故障，检查新旧槽位同时占用的位图和未改动的旧根。另用已完成写入的根和实际捕获的中间位图构造根已提交、位图尚未清理的镜像。重启后通过文件查找和原生目录枚举验证两种状态分别只返回旧根或新根可达的名称。

末段映射写满用例核对新记录的 MFT 分配位、基记录引用、VCN 范围及从零编码的首个 LCN。创建路径检查子文件和映射扩展记录占用不同槽位。属性列表写入故障夹具保留已刷盘的新记录，重启后通过原有索引读取旧目录。

多扩展记录夹具用 64 KiB 索引节点和 256 个离散簇触发一次分裂生成两个 MFT 记录。宿主检查记录引用、首个 LCN 和连续 VCN，还会在写入第二个记录时注入故障并重启来宾，验证旧目录仍可访问。

属性列表夹具填满基 FILE，覆盖驻留列表迁移和跨两个物理游程的非驻留列表扩容。宿主核对列表条目、私有属性及旧簇归还，并在重启后读取新文件。注入基 FILE 写入故障后，重启检查原目录仍可读，新增条目未发布，旧列表簇仍处于分配状态。

空槽复用用例分别提供一个和两个可复用的槽位，中间放置一个仍被引用的兄弟叶节点。宿主检查子块引用、新写入的位置、卷分配位图和故障后的旧目录。两个槽位均可复用的夹具没有空闲簇。空槽与有效叶节点共用物理簇的损坏夹具必须被拒绝，磁盘内容保持原样。

索引根增高用例覆盖分隔键放不下，以及分隔键能插入但索引分配属性增长后超出基记录容量两种情况。用例验证新根指向外部分支、原兄弟叶节点保持原样并能跨两层继续新建。若新分支写入失败，父记录和原目录保持原样，重启后仍可读取原文件。

多层分裂用例在两个外部祖先之下分裂满叶，逐个核对两个新叶和两个新分支的引用，并比较原路径和旁支。注入最后一个祖先节点写入故障，确认驻留根和旧索引不变，重启后仍能打开原文件。

向上分裂用例从满叶和两个满外部分支开始，核对七个新块发布后的完整键顺序、树深和旧槽释放。另测空间不足时原盘保持原样，以及最后一个新分支写入失败后重启读取旧目录。

### 字形、工作区、AudioPCI、PrMK 和弹性布局专项

在仓库根目录执行。沿用 CI 的 `bin` 构建目录、`FASMG` 汇编器和 `INCLUDE` 搜索路径。

```sh
python3 tests/stage2-desktop/check-draw-text.py --bin-dir "$bin"
python3 tests/stage2-desktop/check-taskbar-paths.py --bin-dir "$bin"
python3 tests/stage2-desktop/check-prmk.py --bin-dir "$bin"
python3 tests/stage2-desktop/check-es1371.py "$FASMG"
python3 tests/stage2-desktop/check-http-proxy.py "$FASMG"
```

前三项在 QEMU 中检查原版字形参考图、任务栏与工作区、MKP 示例和计算器存取。后两项在宿主运行原生机器码。AudioPCI 端口模型检查寄存器写入顺序和失败路径，实际声音输出需另测。WebView 用字形坐标检查等宽列、百分比宽度、收缩、换行、对齐、导航链接间距和嵌套容器。

### 主题、VIA 音频、T2FASM 与网格布局

```sh
python3 tests/stage2-desktop/check-packed-skin.py --bin-dir "$bin"
python3 tests/stage2-desktop/check-via-ac97.py --bin-dir "$bin"
python3 tests/stage2-desktop/check-t2fasm.py --bin-dir "$bin"
python3 tests/stage2-desktop/check-http-proxy.py "$FASMG"
```

前三项使用 QEMU，分别覆盖压缩主题启动与失败回滚、VIA 编解码器初始化与 DMA 重启、文件和控制台源码转换。最后一项在宿主执行 WebView 排版代码，检查网格列宽、跨列定位、命名区域、嵌套列表、百分比高度和窗口相对单位。原版网页 `grid.htm`、`gridareas.htm` 和 `gridfit.htm` 可用于目视对照。

### 计时、FM801、ICONV 与网页定位

```sh
python3 tests/stage2-desktop/check-bbench.py --bin-dir "$bin"
python3 tests/stage2-desktop/check-fm801.py --bin-dir "$bin"
python3 tests/stage2-desktop/check-via-ac97.py --bin-dir "$bin"
python3 tests/stage2-desktop/check-iconv.py --bin-dir "$bin"
python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 2 guide man2html
python3 tests/stage2-desktop/check-webview-background.py --bin-dir "$bin"
python3 tests/stage2-desktop/check-http-proxy.py "$FASMG"
python3 tests/stage2-desktop/check-webview-text.py "$FASMG"
```

BirdBench 检查计时边界、17 项测量、取消和报告。FM801 和 VIA 共享编解码器初始化代码，驱动变更后一起检查。覆盖耳机能力标志、浮空读取和静音寄存器。ICONV 验证动态加载、跨块编码转换和出错时保留目标文件。WebView 的 QEMU 测试读取图片四角和背景像素，滚动后检查固定角标与绝对定位内容。宿主测试检查字形坐标、中文宽度和选择范围。

Guide、Man2HTML 和 BirdBench 复用 `check-webview.py` 中的 `tab_label` 判断标题。Guide 根据屏幕中的链接下划线点击本地文档，检查俄文页面往返、DocPack 和 FASM 手册末行。修改字体或标签布局时一起运行这三项。

### 指针归中、PRO/100 发送环、Base64 与 CSS 表格

```sh
python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 1 labyrinth
python3 tests/stage2-desktop/check-i8255x.py --bin-dir "$bin"
python3 tests/stage2-desktop/check-i8255x.py --bin-dir "$bin" --nic i82557a
python3 tests/stage2-desktop/check-base64.py --bin-dir "$bin"
python3 tests/stage2-desktop/check-http-proxy.py "$FASMG"
python3 tests/stage2-desktop/check-webview-background.py --bin-dir "$bin"
```

`labyrinth` 通过 Free3D 检查指针相对移动、前台切换、空格释放和重捕获。PRO/100 默认用 i82559c，第二条网卡命令换用 i82557a。两者均检查超过 16 个发送槽的帧序列、ARP、ICMP 和桌面 Ping。Base64 覆盖动态库、文件转换和控制台输出。

网页宿主测试比较单元格坐标、嵌套表格、样式覆盖和高度裁剪后的文字位置。QEMU 用 80 像素高的四色图片检查 20 像素高的可见区域，底行应保持原图上半部的颜色，下一行应为后续块的背景。

### R6040、QS 和网页表单联动

```sh
python3 tests/stage2-desktop/check-r6040.py --bin-dir "$bin"
python3 tests/stage2-desktop/check-qs.py --bin-dir "$bin"
python3 tests/stage2-desktop/check-http-proxy.py "$FASMG"
python3 tests/stage2-desktop/check-webview-background.py --bin-dir "$bin"
```

R6040 使用寄存器和 DMA 模型，检查 16 个发送槽能否同时保留各自的帧，以及部分完成后能否按序回收。QS 检查八种数值的排序和文件输出。WebView 的宿主检查覆盖兄弟选择器、空元素和网格折叠，QEMU 在本地页面点击标签，核对面板和幻灯片变化，再比较圆角控件内外的像素。

### 背景原图、目录排序和网页控件布局

```sh
python3 tests/stage2-desktop/check-background-read.py --bin-dir "$bin"
python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 1 pic4
python3 tests/stage2-desktop/check-sortdir.py --bin-dir "$bin"
python3 tests/stage2-desktop/check-http-proxy.py "$FASMG"
python3 tests/stage2-desktop/check-webview-background.py --bin-dir "$bin"
```

背景探针检查平铺和拉伸前的原图，覆盖紧凑 BGR 上传、非对齐写入、跨行、末尾和无效地址。PIC4 验证各颜色通道的偏移。SORTDIR 检查动态库加载、目录优先、排序方式和输出文件。网页宿主检查按源码顺序读取字形，验证 CSS 排序、换行、行高和控件宽度。QEMU 先点击居中的文字，再点击下一行的圆点，核对选中颜色、面板内容和下方色块的位置。

### UTILS 和 UTF-8 目录比较

```sh
python3 tests/stage2-desktop/check-utils.py --bin-dir "$bin"
python3 tests/stage2-desktop/check-files-navigation.py --bin-dir "$bin"
python3 tests/stage2-desktop/check-sortdir.py --bin-dir "$bin"
python3 tests/stage2-desktop/run-app-checks.py --bin-dir "$bin" --jobs 1 zsea
```

UTILS 验证原版示例、科学计数法、极小值和错误输入。Files 使用两页目录检查大小排序、同值顺序和反序。SORTDIR 在同一块临时 FAT32 盘上验证 CP866 命令行输出和 KIV 浏览俄文、中文图片的次序。zSea 通过不同颜色和时间戳的图片检查排序方式、保存设置及重启后播放。


### Word 正文提取

`python3 tests/stage2-desktop/check-doc2txt.py --bin-dir build/fasm2` 通过 Run 调用 DOC2TXT，回读 FAT32 文件核对分片流、大小扇区表、CP866、UTF-8、原版固定偏移和失败时保留旧文件。若同级目录含原版 zSea 的两份 DOC 手册，还会检查其俄文正文。


### 内核版本、LibINI 和长路径

* `check-bbench.py` 的时钟探针一并验证 18.13 的版本记录和 ABI 签名。
* `check-libini.py` 在虚拟机中执行 INI 命令，核对跨读取块的换行、枚举顺序、快捷键、数字、颜色、保存和写入失败时的原始内容。
* `run-app-checks.py --jobs 2 fasm kpack` 从桌面启动原生工具，FASM 的 include 路径超过 256 字节。用例同时检查 TinyPad 的另存、编译、运行和失败后保留旧输出。
* 单跑 FASM 使用 `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 1 fasm`。通过界面复选框和原版 `-d` 参数生成符号，从 FAT32 盘读回机器码与 CRLF 符号行，检查全局标签、局部标签、虚拟数据地址及常量过滤。KolDbg 执行 `? start` 应返回 `0000000100400018h`。失败重编译应保留旧的 BIN 和 DBG。
* `check-e80.py` 在含有 CHIP-8 文件的目录中按 SNA 扩展名过滤，打开超过 256 个 UTF-8 字节的快照路径。`check-hot-angles.py` 和 `check-dock.py` 选取超长程序路径，回读第二版配置，再重启验证程序路径和文档参数。

上述脚本位于 `tests/stage2-desktop/`，运行时加 `--bin-dir build/fasm2`。


### 桌面启动记录与输入框

`python3 tests/stage2-desktop/check-action-settings.py --bin-dir build/fasm2` 用双核 QEMU 从第一版 Docky 和热角记录启动，验证 127 和 4095 字节参数、未终止字段的拒绝和失败后旧值保留。第二次启动载入前次输出，检查旧接口读溢出时不改缓冲区，再缩短参数并逐字节核对第一版输出。

`python3 tests/stage2-desktop/check-inputbox.py --bin-dir build/fasm2` 启动原生 InputBox 示例，验证模态输入、窗口位置、确认、取消和数值溢出。


### 消息框与显示参数

`python3 tests/stage2-desktop/check-msgbox.py --bin-dir build/fasm2` 在双核 QEMU 中启动 USE_MB，用五组原版消息检查焦点循环、鼠标选择、回调、内容替换和关闭。

`python3 tests/stage2-desktop/check-large-window.py --bin-dir build/fasm2` 同时验证 61.1 至 61.3 的显示参数。探针分别查询桌面和物理输出，在 1367 像素宽的桌面上核对每行实际字节数及对齐。

### 消息板、网卡、绘图库和归档

以下命令在仓库根目录运行。QEMU 专项使用当前构建产物，运行前确认桌面磁盘和程序版本一致。

- `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 --jobs 1 board` 检查 FIFO 零字节、溢出、独立快照和 Tinypad 回读。
- `python3 tests/stage2-desktop/check-forcedeth.py --bin-dir build/fasm2` 用五种寄存器模型检查收发、超时复位和中断恢复。另用同目录的 `check-pci-intx.py` 检查共享中断和轮询回退。
- `python3 tests/stage2-desktop/check-gblib.py --bin-dir build/fasm2` 对比原版示例的全部像素。有同级 kolibrios 源码时可运行 `python3 user/gblib/check.py`，用 ASan 和 UBSan 检查随机图形及边界。
- `python3 tests/stage2-desktop/check-kfar-zip-ui.py --bin-dir build/fasm2` 从对侧面板提取普通及加密成员，检查取消、错误密码、重试、实际文件内容和 FAT32 时间戳。宿主测试 `python3 tests/stage2-desktop/check-kfar.py` 另覆盖 UTF-8 退格和预检途中取消。

### 光标句柄、AR81xx、向量绘图和递归搜索

在 tests/stage2-desktop 下的以下脚本均可从仓库根目录用 Python 运行，QEMU 脚本接受 `--bin-dir build/fasm2`。

- `check-large-window.py` 检查无效热点、失效句柄、切换和删除。用 `run-app-checks.py --bin-dir build/fasm2 voxel log-el` 验证工具实际显示。
- `check-ar81xx.py` 与 `check-pci-intx.py` 覆盖两种 AR81xx 模型及 PCI 中断路由。
- `check-vectors.py` 验证原版示例的移动、缩放、旋转和退出。
- `check-kfar.py` 检查掩码、跨 32 KiB 边界的内容搜索、CP866、取消和换盘。`check-kfar-zip-ui.py` 在 QEMU 中操作 Alt+F7，核对嵌套路径、预览返回和面板选中项。

### CUR、R6040、LIBIO 和 KFar 屏幕切换

- `python3 tests/stage2-desktop/check-cursor-load.py --bin-dir build/fasm2` 在双核 QEMU 中逐像素核对原版箭头、热点、掩码和色深，并检查损坏数据与 UTF-16LE 路径。
- `python3 tests/stage2-desktop/check-r6040.py --bin-dir build/fasm2` 检查 MDIO 超时、直连协商、交换芯片初始化及链路恢复。
- `python3 tests/stage2-desktop/check-libio.py --bin-dir build/fasm2` 用 FILEIO 调用动态库并核对 FAT32 内容。
- `python3 tests/stage2-desktop/check-kfar.py` 检查两个未保存的编辑器、退出确认、换盘及结果列表恢复。`python3 tests/stage2-desktop/check-kfar-editor.py --bin-dir build/fasm2` 在 QEMU 中检查 F12、标题栏关闭、中文显示和保存后的文件。临时清单须包含 KFar、Run、MTDBG 和 CJK16.RAW。

### 窗口坐标、文件管理器、动态数组和网卡中断

- `python3 tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 orbit-demos` 以 Eyes 验证窗口外坐标。`check-mos3de.py` 检查移出窗口时的缩放行为。
- `python3 tests/stage2-desktop/check-window-control.py --bin-dir build/fasm2` 检查窗口控制参数、最大化与还原、层级和命中测试。
- `python3 tests/stage2-desktop/check-kfar-editor.py --bin-dir build/fasm2` 操作 Alt+F9、四种面板布局、剪切粘贴和 Shift+F5，验证同名保护和副本的实际内容。宿主 `check-kfar.py` 还覆盖剪贴板错误、混合换行、超长粘贴与多列翻页。
- `python3 tests/stage2-desktop/check-uniq.py --bin-dir build/fasm2` 使用动态加载的 ARRAY 库核对计数、筛选、大小写和含零字节的行。
- `check-pci-intx.py` 和 `check-r6040.py` 增加 R6040 收发中断、链路变化和异步复位恢复检查。

### KFar 设置、输入快照、PCnet 和 DU

- `python3 tests/stage2-desktop/check-kfar-editor.py --bin-dir build/fasm2` 使用私有可写 KFAR.INI。验证左右 Ctrl、目录跳转和失败提示、两个面板退出再启动后的排序及布局、未改动配置的原始字节和从关联菜单启动 MTDBG。需要 LIBINI.K64 和 /SETTINGS/KFAR.INI。
- `python3 tests/stage2-desktop/check-input-tools.py --bin-dir build/fasm2` 检查 MouseState 对扩展输入报告的显示。
- `python3 tests/stage2-desktop/check-pcnet.py --bin-dir build/fasm2` 检查 FAST III 和 Home 的收发、载波和中断。配合 `check-pci-intx.py` 检查 PCI 路由。
- `python3 tests/stage2-desktop/check-du.py --bin-dir build/fasm2` 检查第二块 FAT32 卷根的递归统计、多层目录、长文件名、跨批次读取、空文件和无效路径。测试还用 fasm2 组装 fs-callback-probe.asm，核对目录复制、同卷移动、递归删除的路径和通知顺序，以及单文件通知和失败操作。

- `python3 tests/stage2-desktop/check-background-event.py --bin-dir build/fasm2` 检查背景变更范围、并集、线程隔离和唤醒。
- `python3 tests/stage2-desktop/check-charset.py --bin-dir build/fasm2` 核对三张映射表、嵌入 NUL、分块边界、空文件和已有目标文件。
- `python3 tests/stage2-desktop/check-workarea.py --bin-dir build/fasm2` 用双核 QEMU 验证工作区裁剪、最大化、异形遮罩和恢复。
- `python3 tests/stage2-desktop/check-fastcall.py --bin-dir build/fasm2` 校验短测 TSC 输出、基线扣除和非法参数。
- `python3 tests/stage2-desktop/check-sysxtree.py --bin-dir build/fasm2` 验证原版图标像素、扩展名排序和文件名绘制边界。一个进程复制文件，退出后另一个进程粘贴，用 F7 和磁盘按钮切换卷，最后在宿主读取两个 FAT32 目标文件核对内容。xtree-dialog-probe.asm 用标准管道接口验证扩展名过滤、选择目录和另存为，并检查新目标尚未创建。
- `python3 tests/stage2-desktop/check-rasterworks.py --bin-dir build/fasm2` 检查 ktcc 示例的六种文字样式、拉丁及西里尔字符和字号。
- `python3 tests/stage2-desktop/check-bgitest.py --bin-dir build/fasm2` 通过 BGITest 检查 LIBGFX 绘制的字体列表、帮助、旋转、样式、对齐、缩放和复位。

### 新增原生库宿主检查

`clang -Wall -Wextra -fsanitize=address,undefined user/libcrash/library.c user/libcrash/check.c -o /tmp/k64-libcrash-check && /tmp/k64-libcrash-check` 验证 CRC32、MD5、SHA-224 和 SHA-256 标准向量与分块输入。

`clang -Wall -Wextra -Werror -fsanitize=address,undefined user/libmpg123/library.c user/libmpg123/check.c -o /tmp/k64-mpg-check && /tmp/k64-mpg-check` 对照单声道和双声道 PCM，覆盖分块输入、短读、文件测长、跳转及 EOF。

`python3 -B user/piton/check.py` 检查标题像素、转向、增长、暂停、重开和碰撞。

`python3 tests/stage2-desktop/check-unicode.py --bin-dir build/fasm2` 在 QEMU 中检查 UNICODE.K64 三组原版 UTF-8 样本的 codepoint 和 grapheme 输出。`clang -Wall -Wextra -Werror -fsanitize=address,undefined tests/stage2-libgui/host-controls.c -o /tmp/libgui-host && /tmp/libgui-host` 检查 libGUI 控件树、几何、回调和边界。

`python3 tests/stage2-desktop/check-libgui.py --bin-dir build/fasm2` 在 QEMU 中启动 LIBGUI_DEMO，验证窗口、进度条、按钮点击和进度脉冲。

### KTCC 目录与标准库示例

运行 `python3 -B tests/stage2-desktop/check-ktcc-dir.py --bin-dir build/fasm2`。需要已组装的内核、RUN、TERM 和 KTCC。脚本在双核 QEMU 和临时 FAT32 盘上编译运行目录示例、字符串复制、时间格式化和 abort，检查终端文字及退出状态。额外的 ktcc-dir.c 检查小缓冲区、相对路径、空目录、长短文件名、跨批读取、目录定位、重复打开和删除。该脚本已加入 qemu-desktop。

### KTCC 格式化输出

运行 `python3 -B tests/stage2-desktop/check-ktcc-format.py --bin-dir build/fasm2`。宿主使用 clang（可通过 CLANG 指定）将固定种子生成的 12,000 个十进制格式和 4,096 个十六进制格式的 binary64 样本与系统 snprintf 逐字节对比。客机另测 `%a`、`%A` 和 x87 `long double` 的精度、舍入及极值。随后用已组装的内核、RUN、TERM 和 KTCC 在双核 QEMU 临时盘内编译十个程序。ktcc-dll.c 循环装载 Unicode 库、查符号、调用计数函数并卸载，defgen.c 生成的定义文件按字节核对四个导出名和顺序。shell_test.c 查询终端 PID，输入 ab、退格、c 和回车后核对 ac，再检查单键读取。file_io.c 检查追加、分块写入、定位回读和退出清理，默认写入 131585 字节。ktcc-math.c 另测无符号 64 位整数与三种浮点类型互转。math_test.c 和 ktcc-math.c 覆盖 31 个数学函数、x87 控制字恢复、次正规数、带符号零、无穷和 NaN。libc_test.c 和 ktcc-scan.c 覆盖十进制浮点输入、字段宽度、指数、x87 常量、整数极值与 LP64 除法。ktcc-format.c 检查参数传递、舍入、截断及含零字节的文件输出，stdio_test.c 自动输入四行。该项已加入 qemu-desktop。

### KTCC 字节串和内存操作

运行 `python3 -B tests/stage2-desktop/check-ktcc-bytes.py --bin-dir build/fasm2`。在客机分别使用默认运行库、显式链接 `libc.a`、以 `bytes.rsp` 直接编译原版 C 源码和嵌入式 libtcc。每条路径将 2,048 组 `memmem` 和 `strcasestr` 的结果与 Python 逐项对照，覆盖 31、32、33 字节分支、重复模式、嵌入零及高位字节。缓冲区的终止符紧靠分配末端。在稀疏区的第 56 字节偏移和其后 4 GiB 处写入相同标记，反向搜索必须返回较高地址。复制和子串搜索另测跨 4 GiB 边界。再测 128 种长度和八种地址偏移，核对探针中的 21 个未定义引用及原版合并对象、归档索引中的对应定义。

### KTCC 浮点、UTF-8 和宽字符流

```sh
python3 -B tests/stage2-desktop/check-ktcc-hexfloat.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-stream-scan.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-wchar.py --bin-dir build/fasm2
```

- `check-ktcc-hexfloat.py` 在 x86-64 或可运行 x86-64 程序的 macOS 宿主上，对照系统 `strtof`、`strtod` 和 `strtold` 完成 36,000 次十六进制输入转换。客机覆盖舍入边界、次正规数、无穷、NaN、字段宽度和文件分隔符。
- `check-ktcc-stream-scan.py` 先用二进制文件和终端按键验证读取位置、宽度与跨行输入。随后用内置运行库和显式 `-lc` 各编译执行一次 `ktcc-wide-scan.c`，检查 UTF-8 字符范围、按字节计数的 `%n`、缓冲区边界、四字节分隔符回读、截断序列及 `EILSEQ`。
- `check-ktcc-wchar.py` 核对 libc.a 中十一个成员的 94 个符号与两个内联函数。区域设置检查六个类别、组合名称恢复、失败回滚、UTF-8 转换和 lconv 的全部字段。自动链接、显式 `-lc`、客机自举编译器和 libtcc 使用同一份 UTF-8 源文件。检查流方向、短缓冲区、嵌入零、四字节字符回退、非法编码和标准流重定向。另测单独引用 wcstod、swprintf、swscanf 或 wcsftime 的按需链接、64 位整数、x87 精度、缓冲区截断和按宽字符计数的字段。宽字符扫描覆盖字符集与范围、跳过赋值、超长数字、读回分隔符和 %n 计数。日期测试用 Python 的公历和 ISO 周历生成 3,600 个样本，在自动链接和显式链接两种模式核对 400 年的年界、3 月 1 日、年内日序与带符号 UTC 秒数。从 FAT 读回四个输出文件核对字节。

### 原版 TinyCC 测试和 libtcc

从仓库根目录运行。测试使用同级 `kolibrios/programs/develop/ktcc/source/tests` 和 `fasm2`，也可用 `FASM2_DIR` 和 `FASMG` 指定汇编器。先完成 `./build_fasm2.sh`。

```sh
python3 -B tests/stage2-desktop/check-ktcc-upstream.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-libtcc.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ar-mri.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-symbols.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-add-symbol.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-imports.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-interleave.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-padding.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-address.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-ihex.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-srec.py --bin-dir build/fasm2
```

[批处理程序](../tests/stage2-desktop/ktcc-batch.asm)在同一台 QEMU 中依次创建独立控制台会话。每条记录含有符号的 64 位退出状态、32 位输出字节数和原始输出。宿主等待完整记录再比较结果。

- `check-ktcc-upstream.py` 运行 tests2 的 79 个用例、pp 的 13 个用例、vla_test.c 和两个 main 返回路径。按原版 Makefile 排除非标准数组赋值和 ARM64 专项。000 没有参考输出，按 binary32 转换计算。46 会读取自己的源码，测试盘使用 LF 换行。83 旧参考把 0.1 写为一位小数，源码中的 %f 要求六位，已用 Clang 核对。比较时按行归并水平空白，忽略最后一行的终止换行。另核对 FRED.TXT 和临时文件清理。
- `check-ktcc-keyboard.py` 用原版 sys/ksys.h 核对 106 个扫描码常量，分别链接内嵌运行库与 libc.a。USB HID 输入验证小键盘和扩展按键、E0 前缀、按下与释放、后台组合热键。
- `check-ktcc-title.py` 分别用内嵌运行库和 libc.a 对照 11 组窗口标题像素，覆盖 CP866、UTF-16LE、UTF-8、无标记文本、无效编码和截断边界。
- `check-shell-tcc.py` 直接运行带 tcc 解释器行的 C 源文件，核对带空格的头文件目录、宏、静态库、前台输入、字面参数和退出状态，检查错误选项与不完整的引号。
- `check-ktcc-getc.py` 验证原版 getc()、putc(ch) 与标准流参数写法、参数只求值一次以及函数指针。直接运行上游 dir_example.c 和随盘示例，核对创建目录、重名、枚举及切换工作目录。
- `check-ktcc-defines.py` 核对原版 -dM 和 -dD 的注释格式、初始宏、头文件的定义与取消定义顺序、长字符串及 -P1 行标记。用 KTCC 再次编译预处理结果，检查标准输入和文件保护，并在 libtcc 中连续处理字符串和文件。
- `check-ktcc-std-address.py` 分开编译旧式 FILE 指针引用和全局流地址，在 4 GiB 以上核对地址，分别链接内嵌运行库和 libc.a。用 freopen 重定向后核对三个文件及再次打开的目标。
- `check-ktcc-whois-source.py` 在客机中原样编译 `libc.obj/samples/whois.c`，运行文件打开失败路径。原版 str_replace 少分配一个终止字节，测试的临时副本只把这处 malloc(c) 改为 malloc(c + 1)。隔离网卡提供 DNS 和 TCP 43 号端口应答，检查转介、分段响应、文件与终端输出。
- `check-ktcc-libtcc.py` 运行原版 libtcc_test.c 和 abitest.c 中启用的 19 项。核对原版重定义 EXIT_FAILURE 的警告、每项返回结果、回调、可写数据、诊断、跨上下文加载对象、tcc_run 和重建后的编译器。另验证普通 -ltcc 链接和直接启动程序。
- `check-objcopy-add-symbol.py` 在客机中添加绝对符号和节内符号，检查重定位、排序、高节号扩展表、归档索引及无效输入的原文件保护，并用 KTCC 链接和执行。加 `--require-llvm` 强制使用宿主 LLVM 复核。
- `check-objcopy-imports.py` 核对 Windows 静态库中的 COFF、BigObj 和短导入记录。检查同名 DLL 成员、两张符号索引、长文件名和错误时的文件保护。加 `--require-llvm` 验证 LLVM 生成的库经客机修改后能用 lld-link 链接。
- `check-objcopy-interleave.py` 核对分组反转、按间隔抽取连续字节、尾组不足和 PE 地址间隙，检查输出重叠、错误参数及原文件保护。客机用 KTCC 链接资源对象。加 `--require-llvm` 检查转换后的 ELF64 和 AMD64 COFF 文件。
- `check-objcopy-padding.py` 核对 ELF64、PE 和原始资源的间隙填充和尾部补齐，包括 4 GiB 以上装载地址、交织提取、重叠和溢出拒绝。加 `--require-llvm` 逐字节对比 LLVM 生成的二进制。
- `check-objcopy-address.py` 通过 ELF64 目标和归档、PE 与 COFF 资源验证节地址的设置和增减、按输入名匹配、通配优先级、地址越界、输出重叠保护以及 KTCC 链接运行。加 `--require-llvm` 核验 64 位虚拟地址和外部重定位。 另测 `--change-addresses`、`--adjust-vma`、`--change-start`、`--adjust-start` 和 ELF64 入口设置。检查显式节规则、64 位进位、下溢防护、归档重建与 Intel HEX 和 S-record 转换。固件地址仍限 32 位。
- `check-objcopy-ihex.py` 验证 Intel HEX 的 00 至 05 记录、稀疏地址、跨 64 KiB 边界、校验和及写入失败保护。加 `--require-llvm` 启用与 LLVM 的双向比对。非零 CS 的 03 记录按 GNU 格式单独核验。
- `check-ktcc-verbose.py` 通过 KTCC 和 libtcc 核对三级详细输出，覆盖嵌套头文件、静态库、定义文件、找不到的路径和预处理文件内容。
- `check-objcopy-srec.py` 核对 Motorola S-record 的地址宽度、记录长度、S5/S6 计数、入口地址、校验和、非法输入保护和 Intel HEX 稀疏数据互转。可加 `--require-llvm` 交叉检查转换后的 Intel HEX。
- `check-ar-mri.py` 检查脚本和交互输入，使用普通 ar 重读保存的库。`check-objcopy-symbols.py` 检查 ELF64 绑定、ELF64 与 COFF 名称映射、重定位和 KTCC 链接结果。两组均检查错误时的文件保护。

四核原生探针中的 [check_memory_library](../tests/stage2-desktop/library-probe.inc) 覆盖无效地址、长度上限、连续 16 次截断输入、匿名模块加载、源缓冲区清零后按名称调用和卸载。

### TinyCC 综合测试与归档互操作

```sh
python3 -B tests/stage2-desktop/check-ktcc-tcctest.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-libtcc.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ar-coff.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-archive.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-kpck-exec.py --bin-dir build/fasm2
```

- 综合测试以原版 tests/tcctest.c 的原始字节构建参考程序和客机输入。需要能运行 x86-64 程序的 Clang 环境，Apple Silicon 使用 Rosetta。参考头仅将 GNU 整数格式 %Ld、%Lu、%Lx 转成宿主接受的 ll 写法。五行 %p 保留指针值并统一十六进制表示。其余输出逐字节核对。默认、GCC_MAJOR=4、先生成 ELF64 再链接、两代自举和静态链接共六条路径。自举产物另作二进制比较。
- [libtcc 输出用例](../tests/stage2-desktop/ktcc-outputs.c)覆盖五种输出类型、普通与无 CRT 启动、外部数据地址、按需和整库链接、生成动态库并加载、预处理字符串与文件，以及错误输出保护。预处理保留原版 -P 生成的行间空白。
- [ar COFF](../tests/stage2-desktop/check-ar-coff.py)默认使用 fasm2、Clink 和 KTCC。将 K64_COFF_CLANG 和 K64_COFF_LLD 指向 clang 和 lld-link 可额外检查 MSVC 目标文件和宿主链接器能否使用客机索引。[objcopy 归档测试](../tests/stage2-desktop/check-objcopy-archive.py)覆盖整库变换、重定位、长成员名、未索引归档、映射重建和输出保护。
- [KPCK 探针](../tests/stage2-desktop/kpck-exec-probe.asm)在只读映像中嵌入压缩 K64LIB03，检查解压后大小越界、数据截断、压缩依赖损坏九次后的槽位回收，再按内存和路径两种方式打开并调用模块。

### KTCC 外部目标文件与嵌入式选项

在完成 fasm2 全量构建后运行以下客机测试。

```sh
python3 -B tests/stage2-desktop/check-ktcc-archives.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-sizes.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-sections.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-libmaker.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ar-xindex.py --bin-dir build/fasm2 --require-llvm
python3 -B tests/stage2-desktop/check-objcopy-coff.py --bin-dir build/fasm2 --require-llvm
python3 -B tests/stage2-desktop/check-objcopy-xindex.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-sections.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-liboptions.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-batch.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-ldscript.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-bsd.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ar-coff.py --bin-dir build/fasm2
```

- [归档链接](../tests/stage2-desktop/check-ktcc-archives.py)调用 Clang 交叉编译带调试和展开信息的 x86-64 ELF 文件。检查 GOT、可合并字符串、递归提取、整库链接、部分链接和运行结果。固定样本包含 64 位 GNU 目录和两种字节序的 BSD 目录。大端测试覆盖 32 位、64 位、有序和无序目录，另有一个首个长度在两种字节序下均可落入文件范围的样本。设置 `LLVM_AR` 或安装可发现的 llvm-ar 后还会生成 GNU、BSD 和 Darwin 三组普通目录。
- [符号大小](../tests/stage2-desktop/check-ktcc-sizes.py)把 fasm2 生成的两个 ELF64 引用改为 SIZE32 和 SIZE64，检查部分链接保留带符号加数、程序和模块运行结果、32 位下溢和上溢，以及缺少大小的动态导入拒绝。
- [大节表链接](../tests/stage2-desktop/check-ktcc-sections.py)覆盖 400 组 Clang COMDAT、65,279 个普通节和跨过普通编号上限的首个输出。测试用 64 MiB 临时盘存放多份大对象。Clang 另生成实际节号超过 65,535 的 ELF64，KTCC 和 libtcc 先后部分链接，核对输出字节、重定位和执行结果。非法节表和符号索引不得破坏旧文件。
- [tiny_libmaker](../tests/stage2-desktop/check-ktcc-libmaker.py)分别在宿主和客机编译原 C 工具，比较超过 4 MiB 的归档、符号索引及错误输入后的文件内容。再核对前 15 字节相同的两个长文件名、填充字节与最终链接。
- [ar 扩展编号](../tests/stage2-desktop/check-ar-xindex.py)检查来自 Clang 和 KTCC 的目标，核对 GNU 索引、特殊符号、损坏输入和客机执行结果。LLVM 复核成员和符号。
- [COFF 大节表](../tests/stage2-desktop/check-objcopy-coff.py)在 128 MiB 客机中验证普通 COFF、BigObj v2、PE32 与 PE32+、混合归档和坏表处理，使用 llvm-readobj 核对重定位和关联节。两项带 `--require-llvm` 的命令均可省略该选项来允许跳过不可用的 LLVM 检查。
- [扩展节编号改写](../tests/stage2-desktop/check-objcopy-xindex.py)检查 objcopy 和 strip 改写 ELF64 节表、重排局部与全局符号、压缩高编号 COMDAT 组并处理混合归档。检查损坏输入的输出保护，使用 KTCC 链接执行。加 `--require-llvm` 可强制用 llvm-readelf 复核。
- [大节表改写](../tests/stage2-desktop/check-objcopy-sections.py)验证 objcopy 和 strip 在 ELF64 普通编号上限附近新增、删除和重排节，检查符号、重定位和组成员映射。用 KTCC 链接并执行结果，再处理大小不同的归档成员。
- [链接脚本与归档组](../tests/stage2-desktop/check-ktcc-ldscript.py)在客机编译有循环依赖的两个静态库，用 KTCC 和 libtcc 验证 `GROUP` 与命令行分组。检查单次扫描失败、相邻组隔离、thin 成员、嵌套相对路径、依赖输出、脚本递归和失败后原文件保护。
- [大批量编译](../tests/stage2-desktop/check-ktcc-batch.py)用嵌套列表和 `-x` 分别编译 98 个 C 与汇编输入，检查每个 ELF64 对象及合并依赖，再部分链接并执行。命令行和两次独立创建的 libtcc 上下文各排队 98 个库请求。另测 4,096 个参数、越界和批次末尾的输出冲突，核对原文件保持不变。
- [嵌入式编译](../tests/stage2-desktop/check-ktcc-liboptions.py)用命令行和库接口构建同一份 C 程序。比较映像、调试文件、依赖清单及退出值。依赖清单仅替换输出目标名。另检查选项重置、延迟解析库、动态库导出和错误保护。用目录占用最终输出路径，验证调试、模块定义和依赖文件回滚。
- [归档改写](../tests/stage2-desktop/check-objcopy-bsd.py)在 QEMU 里运行 C 版 objcopy 与 strip，并用 KTCC 链接结果。可将 `LLVM_BIN` 指向含 llvm-ar、llvm-nm 的目录，添加 `--require-llvm` 强制启用宿主复核。这里验证的是归档容器及其中的 ELF64 和 AMD64 COFF 成员，未验证 Mach-O。
- [COFF 索引](../tests/stage2-desktop/check-ar-coff.py)可将 `K64_COFF_CLANG`、`K64_COFF_DLLTOOL`、`K64_COFF_AR` 和 `K64_COFF_LLD` 分别指向 clang、llvm-dlltool、llvm-ar 和 lld-link，复核 BigObj、短导入和真实导入库。

[原版 KTCC 导出检查](../tests/stage2-desktop/check-ktcc-sdk-exports.py)直接读取 32 位仓库的 `programs/develop/ktcc/bin/lib/*.def`。按库去掉重复行和注释。针对每个已接入的库生成一个独立的 C 文件，引用全部导出名，在客机里链接并检查解析出的地址。RasterWorks 的 `cntUTF-8` 用链接器提供的 C 名称 `cntUTF_8`。测试打印尚未接入的定义文件及名称数。它仅检查链接和加载，参数布局与调用结果仍由各库专项验证。

```sh
python3 -B tests/stage2-desktop/check-ktcc-sdk-exports.py --bin-dir build/fasm2
```

### KTCC 归档、调试信息和 Mbed TLS

下列用例均使用 fasm2 构建的程序。生成器需要相邻目录的原版 KolibriOS 源码。检查归档时可将 `LLVM_BIN` 指向 LLVM 18 的 bin 目录。

```sh
python3 -B tools/gen-ktcc.py --check
python3 -B tools/gen-ktcc-mbedtls.py --check
python3 -B tests/stage2-desktop/check-ktcc-debug.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ar-bsd.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-clang.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-zlib.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-mbedtls.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-network.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-packaged-desktop.py build/test-tls --bin-dir build/fasm2 --ktcc-mbedtls
```

- `check-ktcc-debug.py` 核对 65,540 个全局变量、入口和源码行标签，检查写入失败后保留已有文件。KolDbg 自动加载调试文件后，按函数和行号设置断点并读取变量。
- `check-ar-bsd.py` 检查成员名、两种字节序的 32 位和 64 位索引、MRI 合并，以及遇到损坏归档时保留原文件。大端样本用 Python 独立解析，并交给客机 KTCC 链接执行。
- `check-objcopy-clang.py` 检查 Clang 可重定位对象、独立调试文件、调试文件名填充和校验值。KTCC 直接链接、部分链接和归档链接后都运行测试程序。
- `check-objcopy-zlib.py` 检查 ELF64 和 GNU 两种 zlib 调试节的压缩、解压、格式转换、重定位、静态归档以及异常输入保护。加 `--require-llvm` 比对解压内容并用 llvm-dwarfdump 验证输出。
- `check-ktcc-mbedtls.py` 在开启和关闭 RDRAND 的虚拟 CPU 上执行 C 程序。检查用户区间、只读页、长度上限、七个兼容回调、原版自测、证书解析、48 KiB 文件和内存中双端 TLS 1.2 通信。关闭 RDRAND 时要求随机数读取失败，检查目标缓冲区保持原值。
- `check-ktcc-network.py` 在隔离虚拟网卡上测试 Mbed TLS 的五个套接字入口，包括 DNS、分段 TCP 响应、EOF、重复关闭和域名不存在。该测试不访问公网。
- 成品盘测试先启动随盘的 TLS 示例，再从盘上的 C 源码和静态库重新构建并运行。模型中的随机指令只用于检查接口行为。

### USB 输入快速回归

```sh
python3 -B tests/stage2-desktop/check-xhci.py build/usb-input-only --bin-dir build/fasm2 --input-only
```

`--input-only` 直接使用指定目录的内核，测试 USB 2 和 USB 3 枚举、键鼠操作、拔插及运行中接入的集线器。该用例使用标准 VGA 显示和桌面内存盘。`check-nec8-image.py` 在标准桌面核对 GOP 模式，`check-intel-cfl.py` 单独验证 4K 场景。双控制器和首控制器失败用例可用 `--dual-hosts-only` 单独执行。省略模式参数运行完整故障注入套件，需为多个内核、磁盘和帧缓冲快照预留空间。

### ar 成员路径与 objcopy 节名前缀

```sh
python3 -B tests/stage2-desktop/check-ar-paths.py --bin-dir build/fasm2 --require-llvm
python3 -B tests/stage2-desktop/check-objcopy-prefix.py --bin-dir build/fasm2 --require-llvm
```

- `ar` 用 66 条客机命令检查 `P` 选项、GNU 和 BSD 归档、薄归档、同名成员匹配、提取冲突与 KTCC 链接。LLVM 复核 GNU 文件名表和符号索引。
- `objcopy` 用 20 条客机命令检查 `--prefix-sections` 和 `--prefix-alloc-sections`，核对重定位、节组、归档索引、COFF 和失败时的输出保护。LLVM 对照覆盖分配节前缀。移除 `--require-llvm` 后，未找到 LLVM 工具时仍可运行客机检查。

### ar 时间戳和增量更新

运行 `python3 -B tests/stage2-desktop/check-ar-times.py --bin-dir build/fasm2 --require-llvm`。35 条客机命令检查默认确定性归档、`U` 保存时间、`ru` 仅替换更新的成员、`xo` 恢复修改时间，以及重复文件名和损坏输入。日期覆盖闰日、2100 年和 FAT 上界 2107 年，精度为两秒。KTCC 链接执行结果应从 11 变为 42。LLVM 检查更新后的成员目录和符号索引。省略 `--require-llvm` 可在缺少 LLVM 时单独执行客机检查。

### Objcopy 和 Strip 文件日期

运行 `python3 -B tests/stage2-desktop/check-objcopy-dates.py --bin-dir build/fasm2 --require-llvm`。27 条命令检查 `-p` 和 `--preserve-dates` 对另存、原地修改、多个输入和归档的影响。分别比较访问日期和修改时间，确认输出不继承只读位，使用 KTCC 和 LLVM 复核目标文件。FAT 访问日期只精确到天，修改时间精确到两秒。设置时间失败时已写出的内容仍保留。

### KTCC 节组与薄归档联动

```sh
python3 -B tests/stage2-desktop/check-ar-thin.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-group.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-groups.py --bin-dir build/fasm2
```

[联动测试](../tests/stage2-desktop/check-ktcc-groups.py)在同一台客机中运行 ar、objcopy、strip、KTCC 和链接生成的程序。Clang 的 C++ 输入只用于生成内联函数和静态变量的 ELF64 节组。交换对象顺序后，程序应分别返回 42 和 50。丢弃重复的组时，另一份定义独有的未解析引用也应消失。对部分链接产物逐项验证组签名、成员、重定位和帧描述项。

单独的 C 输入开启覆盖率插桩，验证保留完整映射后直接链接及再次链接都能运行。另一条 PC64 重定位带非零加数，程序通过地址运算核实其值。可用 `LLVM_AR` 指定 llvm-ar，另测相对路径、缺失的未选中成员、错误代理和 llvm-readelf 的组表。包含这些 LLVM 用例时合计 47 条命令。

完整构建会在应用程序全部成功后重新生成 KPM 目录。如果单独重建编译器或工具，请在重新生成 FAT32 桌面盘之前同步包大小和 CRC32。

```sh
python3 -B user/kpm/generate.py --catalog-only build/user-kpm/packages.xml
```


### VMODE 双声道试听和 KTCC 启动对象

```sh
python3 -B tests/stage2-desktop/check-vmode-dp.py
python3 -B tests/stage2-desktop/check-ktcc-crt.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-cryptal.py --bin-dir build/fasm2
```

VMODE 宿主测试以 10 ms 为一步执行 C 事件循环，验证键盘和鼠标、48 个立体声块、左右静音隔离、峰值、过零次数、等待、超时、静音、播放权及中断。实际显示器能否发声请按 [NEC8 听测步骤](NEC8.md#dp-独立播放与镜像)确认。

KTCC 启动测试检查 ELF64 符号、参数和引号、启动与退出、部分链接、自定义入口以及显式链接 libc。Cryptal 测试在客机执行随盘库的 C 自检，重编 10 个源文件后用 tiny_libmaker 重新归档，比对字节，再链接自检。测试覆盖兼容性和功能。

## 高地址物理内存与原生编译器

使用已构建的标准桌面目录。常规 CI 运行高地址内存基本用例和 Oberon-07 自举。完整堆用例会实际写入 1 GiB，运行前应为 QEMU 预留足够内存。

```sh
python3 -B tests/stage2-desktop/check-highmem.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-highmem.py --bin-dir build/fasm2 --full-heap
python3 -B tests/stage2-desktop/check-nec8-image.py build/check-nec8-high --ramdisk build/fs-v1/disk-desktop.img --highmem
python3 -B tests/stage2-desktop/check-ob07.py --bin-dir build/fasm2
```

高地址物理页的内核映射会根据 CPU 的 PDPE1GB 能力选择 1 GiB、2 MiB 或 4 KiB 页。两个大内存用例各用开启和关闭 PDPE1GB 的四核 CPU 启动一次。宿主通过 QEMU 读取 CR3，遍历 PML4 第 256 项下的全部页表。逐级检查仅内核可访问、可写、不可执行，并比较两次启动的物理区间、页大小和内核报告的高端总量。

`--full-heap` 另用 fasm2 构建隔离的测试内核。将高地址分配器看到的 GOP 范围改成跨越 2 MiB 边界的两个字节，检查相邻两个 4 KiB 页被排除、其余地址仍有映射，再核对 1 GiB 分配与释放。

基本用例在 5121 MiB 客机中申请 96 MiB。完整用例在 8193 MiB 客机中申请 1 GiB，覆盖两个 PDPT 表项。两种用例还会启动以下配置。

- 1088 MiB 客机将 64 MiB 放在物理地址 4 GiB 以上。申请 96 MiB 时高端空闲计数必须降到零，剩余部分来自低端。校验所有字节并释放后，计数必须完全恢复。
- 192 MiB 客机完全使用低端内存，高端总量和空闲计数应始终为零。

探针逐步检查镜像环形缓冲区、单页共享内存、1 MiB 共享区、futex 对象、管道、本地套接字和剪贴板。这些对象共占用 271 个物理页。接着创建 1 GiB 的稀疏 FAT32 临时盘，根索引、二级索引及格式化元数据使占用增至 277 页。写入 8 KiB 文件后为 281 页。清空用户缓冲区，重新打开文件，逐字节验证数据。删除临时盘后必须回到 271 页，释放其余对象后必须回到基线。纯低端内存用例执行相同的文件操作，高端页计数应始终为零。释放后再检查堆首次清零、跨页文件读写、缩小再扩展、越界拒绝和释放计数。高端内存可用时，宿主从物理地址 `0x100000000` 起读取 24 MiB，核对至少 3000 页完整标记。

共享区的固定记录仍为 2,112 字节。目录保存物理页号，每 2 MiB 数据使用一页索引。另一个探针分配 513 页，跨越两个索引页，检查初始清零、边界两侧读写和最后一次关闭后的回收。高端内存充足时，新增页数由 515 回到零。

稀疏内存块探针预留 6 MiB，依次写入中间和末尾的区间，撤销中间一页，再次访问并检查清零，同时核对末页内容，最后释放整块。高端内存充足时相对基线的页数依次为 1、5、3、5、0，覆盖索引页的分配、压缩和重建。

在 `check-native.py` 中同时使用 `--boot-bin-dir build/fasm2 --cpus 4 --memory-mib 5121 --library-sharing`。宿主从两个进程的 CR3 逐级读取页表，核对代码、数据、用户栈、同步页和三个库地址的物理页号及权限。同步页与内容相同的只读库页必须共享，私有数据与重定位后内容不同的库页必须分开。

`--highmem` 用例在 8192 MiB 客机的标准桌面调用 HWPROBE，检查 CPU 行中显示的内存位数和 MiB 单位。

Oberon-07 用例在客机中从随盘源码自举两次，逐字节比较种子和两次产物，并执行示例、错误定位、文件与堆复用检查。手工运行方法见[编译器说明](../user/ob07/README.md)。

## C 私有块、导出定义与目标文件工具

以下用例在临时目录运行，退出时回收测试磁盘。内存用例为 QEMU 配置 5121 MiB，普通分配会实际写入物理内存。稀疏区只提交访问过的页。请区分虚拟地址跨度、已提交容量和单个可执行文件的装载上限。

```sh
python3 -B tests/stage2-desktop/check-ktcc-memory64.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-impdef.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-patterns.py --bin-dir build/fasm2
```

首项在客机中编译 C 程序并执行两次，覆盖跨 4 GiB 的范围、丢弃、首次访问、重新分配、失败保护和退出清理，再检查含 9 MiB 数据的 ELF64 目标文件和部分链接结果。第二项从随盘 C 源码构建工具，并用预装版本处理 PE32+ 和原生模块。第三项检查通配符、列表、节、符号和重定位的对应关系。

## 大程序、归档和顺序读取

在仓库根目录运行下列用例。每项自动回收临时测试盘。最后一条使用 LLVM 校验分离的调试信息，未安装 LLVM 时可省略 `--require-llvm`。

```sh
python3 -B tests/stage2-desktop/check-ktcc-segments.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-image-stack.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-stack.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-compiler-stacks.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-fat-stream.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ar-large.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objcopy-large.py --bin-dir build/fasm2 --require-llvm
```

独立主栈用例在 128 MiB 客机里预留 128 MiB，检查稀疏访问、上下边界、禁止执行、压缩启动、非法字段和反复重启。KTCC 测试用 5 MiB 局部数组和工作线程检查 `-stack`，在三个新页上验证进程内存统计变化，其中两页由内核首次写入。另检查分段、导入、直接执行、libtcc 输出与错误保护。

在 5,121 MiB 客机中再分别加载 512、513、1,024 和 1,025 页的可执行映像。连同 512 页工作区，跨越内联目录及下一页索引的边界。相对第一个进程，后面三个进程分别多占 2、513 和 515 个高端页。首次写入 128 MiB 主栈的两端后计数为 518，包含两个栈页和一页位图。重新运行第一个程序时计数必须恢复。

随盘编译器测试核对 KTCC、XDPKC 和 C-- 三个 C 前端的 16 MiB 栈保留量。在客机编译 2,048 层括号的 C 表达式，检查报错退出后旧文件仍可执行。XDPKC 和默认的 Pascal 自举版 XDPK 分别编译运行原版 Hello，后者从随盘 NATIVE/UNITS 加载启动代码和单元。另编译运行 C-- Base64 示例。

装载用例使用 5121 MiB 客机，检查普通及压缩文件、错误头、页保护、导入数据、工作线程和重复启动。顺序读用例在计时区间外校验全部字节，另查跨簇短读、文件尾、定位失败和描述符复用。比较性能时单独运行同一用例，记录三次客机 TSC 计数的中位数。归档用例比较解包前后的字节，检查符号目录并用 KTCC 链接和执行。


## KPack 与 KPACKL

```sh
python3 -B tests/stage2-desktop/run-app-checks.py --bin-dir build/fasm2 kpack
python3 -B tests/stage2-desktop/check-te-syntax.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-kpackl.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-kernpack.py --bin-dir build/fasm2
```

桌面版检查原版压缩字体、两种分支过滤、文件往返与失败保护。命令行版在 K64 中原地压缩 12 MiB 的分段程序并执行，宿主机使用独立 LZMA 实现核对内容。语法编辑器回归检查共享读写代码。

KERNPACK 测试把 K64 生成的两份自解压样本分别交给 BIOS 虚拟机启动，检查有无相对分支两种情况下的完整内存转储。若已安装 mtools 并有含未压缩内核的原版调试软盘，可给最后一条命令加 `--classic-image /path/to/kolibri.img`。该用例在临时副本替换内核，通过 0xe9 调试端口检查面板、图标和自动运行脚本。

## Clink 与 Obj2Def

在原版源码与本仓库并列放置时，可以运行以下命令。最后一项检查 `../kolibrios/data/common/lib` 中的四个原版对象，移除 `--require-upstream` 可单独运行本地夹具。

```sh
python3 -B tools/gen-coff-tools.py --check
python3 -B tests/stage2-desktop/check-clink.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-obj2def.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-obj2def-objects.py --bin-dir build/fasm2 --require-upstream
python3 -B tests/stage2-desktop/check-obj2def-xindex.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-obj2def-bigobj.py --bin-dir build/fasm2
```

Obj2Def 的两个大对象专项覆盖 ELF64 扩展节编号、AMD64 BigObj v2、65,536 条 ADDR64 重定位与坏表保护。两组都用 KTCC 链接生成的定义，运行 Unicode 客户端并检查返回值。

Clink 探针构造超过 65535 节的 AMD64 BigObj 和超过 65535 个符号的 COFF 文件，检查重定位、局部符号、弱引用和归档目录。Obj2Def 探针生成 ELF64 和 COFF 导出表，检查输出、非法输入时的原文件保护，以及 KTCC 使用导出定义链接和执行。

### 64 位共享帧和 KTCC 内存接口

```sh
python3 -B tests/stage2-desktop/check-ktcc-shm.py --bin-dir build/fasm2 --full
python3 -B tests/stage2-desktop/check-fasm-cli.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objconv-large.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-objconv-bigobj.py --bin-dir build/fasm2 --require-llvm
python3 -B tests/stage2-desktop/check-objconv-extended.py --bin-dir build/fasm2 --require-llvm
python3 -B tests/stage2-desktop/check-objconv-archive.py --bin-dir build/fasm2 --require-llvm
python3 -B tests/stage2-desktop/check-objconv-imports.py --bin-dir build/fasm2 --require-llvm
```

共享内存用例在 5121 MiB 和 192 MiB 客机中现场编译三个 C 程序。分别创建命名区和带公开名称的 64 位整数键区，核对线程按名打开、进程按键打开时地址一致，并在关闭进程映射后复查线程保留的引用。每轮逐像素核对 3840×2160 帧，检查只读进程写入异常、跨页文件访问、私有页丢弃、三种编码的路径和总空闲页数。低内存配置连续两次尝试分配 1 GiB 并核对回滚。`--full` 还在大内存配置下连续两次成功分配 1 GiB 并访问末字节。该参数会增加宿主内存用量。

FASM 命令行测试逐项核对 18,002 个标签的名称和 64 位地址，覆盖多遍汇编与失败后保留原输出。测试还检查超过 9 MiB 的文件嵌入。

FASM 用例对照宿主 fasm2 生成的 ELF64，并经 KTCC 链接运行。Objconv 用例验证 65,536 条重定位的 COFF 与 ELF64 往返、BigObj 输入和出错时的文件保护。

Objconv 的高节号专项用 Clang 生成 AMD64 BigObj v2，转换为 ELF64 后检查节数、扩展符号索引、COMDAT、弱别名和重定位。使用 LLVM 对照并交给 KTCC 链接执行。单个输入与输出各限 64 MiB，转换保留原机器码的调用约定。

[反向转换](../tests/stage2-desktop/check-objconv-extended.py)将 Clang 生成、KTCC 部分链接后的高节号 ELF64 分别转成 AMD64 BigObj v2。核对符号、节组与重定位，转回 ELF64 后链接运行。失败用例检查保留已有输出。

[归档成员转换](../tests/stage2-desktop/check-objconv-archive.py)在 GNU 和 Windows 静态库中验证高节号对象、符号重命名与跨成员链接，核对 GNU 大端目录、Windows 排序目录和 BSD 长名。损坏的输入应保留原有输出。

[导入库测试](../tests/stage2-desktop/check-objconv-imports.py)用含短导入记录和 65,537 节 BigObj 的混合库核对成员提取、DLL 名称、序号和 Windows 双索引。只转换选中的普通对象，KTCC 客户端应返回 42。整库转换遇到导入记录时拒绝写入。存在 `llvm-dlltool` 时还检查真实导入库和重复成员名。

### KTCC 文件、窗口、剪贴板及系统诊断

```sh
python3 -B tools/compare-ktcc-api.py --unmatched
python3 -B tools/gen-ktcc.py --check
python3 -B tests/stage2-desktop/check-ktcc-file.py --bin-dir build/fasm2 --require-upstream
python3 -B tests/stage2-desktop/check-ktcc-file-storage.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-dup.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-ctype.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-clipboard.py --bin-dir build/fasm2 --require-upstream
python3 -B tests/stage2-desktop/check-ktcc-window.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-memory64.py --bin-dir build/fasm2
```

剪贴板专项还在 512 MiB 的客机里用 KTCC 编译 [4K 图像测试](../tests/stage2-desktop/ktcc-clip-capture.c)。前台程序建立 3840×2160 逻辑桌面，独立进程验证快照所有权。按行读取原始 BGRX，逐像素比对 BGR24 的整屏、右下角和跨页裁剪区。分配共享区使空闲内存少于整图所需，确认失败后空闲页数、历史版本和已有条目不变。创建者退出后，控制台程序重发图像并比对全部 24,883,228 字节。

运行 `python3 -B tools/check-develop-workflows.py --group utilities --bin-dir build/fasm2` 可以复验菜单、笔记、文件管理、搜索和两个截图工具。截图专项只安装原版程序路径，在同一张快照上反向选取包含最后一列和最后一行的区域，比对裁剪和恢复后的 BMP。另检查 EASYSHOT 的 PNG、ClipView 的历史顺序和预览像素。

原版源码放在 `../kolibrios` 时，文件专项直接编译原版 KTCC 的 `rename.c`、`remove.c` 和 `sys/dir.c`，剪贴板专项提取原版 PasswordGen 的复制函数。没有原版树时，可去掉两条客机命令的 `--require-upstream` 运行本地用例。文件测试检查跨 4 GiB 偏移不回绕、短读字节数、目录记录编码、工作目录截断和子进程参数。测试盘使用 FAT32，不能据此证明超过 4 GiB 的单文件可写。

文件流存储专项让同一份 C 程序分别使用 KTCC 内嵌运行库与 `CRT0.O -lc`。它检查调用者提供的 FILE 存储、目录拒绝、重开、刷新失败和退出写回，最后从宿主读回 FAT32 文件内容。

字符分类专项在两个链接方式下逐项比对 257 个表项、11 个掩码、函数指针和大小写转换。CI 从固定原版提交检出 `libc.obj/source/ctype/is.c`。设置 `K64_KTCC_REFERENCE` 时要求该文件存在。独立检出 64 位仓库时可用测试内置的原版表值。

窗口专项检查两个线程窗口重叠处的颜色和键盘焦点，同时验证失效线程标识。内存专项在 5121 MiB 客机中核对内存页、内核堆、缺页计数、版本记录及包含零字节的诊断输出，再测试稀疏内存和大目标文件。

`check-ktcc-memory64.py` 连续两次运行同一程序。程序用空闲物理页计数核对整个 8 GiB 私有区的初次预留只新增一个索引页。它在 2 MiB 区间内分别保留 1、63、64、65、127、255、511 和 512 页，检查缩小、扩展、尾部重用和首次触页，再让 1 GiB 稀疏块错开一页搬迁，验证已写数据、空洞、相邻块和新增尾页。最后以未释放的预留退出，下一次运行再次分配完整区间。

同一测试固定 4 GiB 偏移处的映射，再在其后 64 个不同的 2 MiB 区间中各写入一页。重复交还含未触页区间的范围后，空闲物理页数必须回到写入前的值。重新读出应为零，保留的映射应不变。连续分配的另一个用例验证部分交还后仍保留后段数据、相邻块的起始记录及其原地扩展能力。

`ktcc-alignment.c` 分别用内置运行库和显式链接的 `libc.a` 编译运行。测试在对齐间隙中放置跨越候选地址的存活块，检查分配器避开该块并复用剩余间隙。再按 8 GiB 对齐预留超过 4 GiB 的空间，核对首地址、页取整大小、交还后读零和释放后的查询。另测非法对齐、乘法溢出、搬迁及 `realloc` 与 `reallocf` 失败时原块的存活状态。

### KTCC 背景、USB 输入、时钟、任务和电源

以下脚本使用临时 FAT 卷和 QEMU 客机。日期、时间、任务终止和电源操作均在客机内执行。

```sh
for name in background keyboard mouse rtc terminate power; do
    python3 -B "tests/stage2-desktop/check-ktcc-$name.py" --bin-dir build/fasm2 || exit 1
done
python3 -B tests/stage2-desktop/check-cursor-load.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-synergyc.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-bootstrap.py --bin-dir build/fasm2
```

背景和键盘各检查默认链接及显式链接 `libc.a`。鼠标专项在启动器完成移动后定位，按逻辑分辨率对比 32×32 的文件、内存、原始像素光标及恢复后的箭头，再验证 USB 左键与模拟按键共存、物理 Esc 取消和键盘权限隔离。SynergyC 专项复测显式输入会话。

RTC 专项覆盖 BCD、闰日、世纪保留和非法值。任务专项检查调用者主线程保护、工作线程退出、槽位复用、跨进程关闭和失效标识。电源专项先在前台申请重启，再从同一临时卷启动并关机，检查两次 UEFI ResetSystem 记录、第二次内核启动标记及 QEMU 关机状态。该测试不覆盖原版从 RAM 盘重载内核。

### KTCC 设备开关、显示、系统目录和 RAM 盘导出

`check-ktcc-ramdisk.py` 还会生成一个 1,440 KiB 的逐扇区编号镜像，作为固件 RAM 盘传入。此时从外部 FAT32 盘启动桌面。第一轮用系统内编译的 C 程序验证只读 A 盘、可写 B 盘、非法盘号及外部卷 0 的文件导出。第二轮在 RDsave 输入 `/FD/1/x` 检查拒绝，再输入 `/FD/1` 确认成功提示。每次均核对源数据、目标全部 2,880 个扇区和相邻盘。另在普通 FAT32 RAM 盘启动时挂一张空白软盘，确认容量不符时内容不变。

```sh
for name in sysheaders access drawlimits blitter dirkey ramdisk; do
    python3 -B "tests/stage2-desktop/check-ktcc-$name.py" --bin-dir build/fasm2 || exit 1
done
python3 -B tests/stage2-desktop/check-directory-alias.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-blitter.py --bin-dir build/fasm2
```

头文件专项按清单分别生成 C 源文件，依次包含目标头、主头和目标头，在客机中以 `-Werror` 编译。设备专项只读取模拟 PCI 主桥，核对访问开关与无关设置。显示专项在 2048×1536 输出上切换到 853×537，检查实际黑边、指针、逻辑尺寸和超范围拒绝。位图专项比较整个 320×200 客户区，覆盖 4 GiB 以上源地址和反向行距。

目录专项使用两次独立启动，验证 63 字节字段、跨进程目录读写、SearchAP 绑定与原生保留名。导出专项先编译客机程序，再将程序作为启动 RAM 盘上的 Run，另挂一个临时 FAT32 卷。验证拒绝写入自身、父目录缺失、覆盖旧文件和整个镜像的内容。客机逐块核对源版本，宿主机从目标卷取回文件，与包含末尾空闲扇区标记的源镜像逐字节比较。

## 中英文固定宽度文字

`python3 -B tests/stage2-desktop/check-terminal-cjk.py --bin-dir build/fasm2` 启动两次。点阵盘检查 512 字节边界的 UTF-8、双格覆盖、换行、退格和颜色。灰度盘按字形覆盖率和前后景色逐像素比对。HWPROBE 的按需启动测试能同时识别两种渲染方式。

## 直接编译原版 PasswordGen 和 Graph

使用带 KTCC 的 64 位桌面，在可写卷上打开终端。以下命令直接读发行目录的源文件，示例输出到已挂载的 `/tmp0/1`。目录不存在时可改用其他可写目录。

```sh
tcc /kolibrios/develop/tcc/passwordgen.c -o /tmp0/1/pw.bin
tcc /kolibrios/develop/tcc/graph/main.c /kolibrios/develop/tcc/graph/func.c /kolibrios/develop/tcc/graph/parser.c -o /tmp0/1/g.bin
```

[PasswordGen](../user/passwordgen/passwordgen.c) 和 [Graph](../user/graph/tcc_current/) 的四个 C 文件和两个头文件从原版 `8d5545ae7` 原样收录。两个 QEMU 专项先检查源文件摘要，再实际编译、链接和运行。PasswordGen 验证两个构建产物逐字节相等。Graph 分开编译后目标文件的对齐填充可能不同，测试分别运行两个产物并比较曲线采样结果。原版 Graph 的 `isalpha` 用来识别空白字符，`isdigit` 也由应用实现。额外的测试使用自定义分类函数，检查 `strtol` 和 `sscanf` 仍能解析十六进制值和限宽十进制值。

桌面预装版使用同一份原版源码以及单独的 C 适配层。PasswordGen 的原始编译版按原程序使用 `srand(time(0)*2/3)` 和 `rand()`，仅用于源码兼容性验证。预装版通过系统调用取得随机字节，拒绝不能等分的区间，随机源不可用时报告错误。Graph 预装版对原版的参数声明差异进行适配，并先检查文件和表达式边界。两个程序都用 fasm2 组装。保留现有生成器的宿主工具版本可用以下命令检查生成结果。

```sh
python3 -B tools/gen-passwordgen.py --clang /usr/bin/clang --upstream ../kolibrios --check
python3 -B tools/gen-graph.py --clang /opt/homebrew/opt/llvm@18/bin/clang --upstream ../kolibrios --check
python3 -B tools/check-develop-workflows.py --group media-c --bin-dir build/fasm2 --jobs 2
```

前两条命令使用本轮 macOS 上的编译器路径。其他主机可指定相应版本的 Clang。第三条同时复验 ANIMAGE、ICONEDIT、PIXIE、PALITRA 和 FILLSCR 的原路径以及图像文件、取色、背景配置和音频输出。

## 原版 C 游戏在 64 位系统内编译

桌面版的 TCC 目录提供源码。以下命令使用已经挂载的可写卷 `/tmp0/1`。

```sh
tcc /kolibrios/develop/tcc/flpybird/flpybird.c -o /tmp0/1/bird.bin
tcc /kolibrios/develop/tcc/foxhunt/foxhunt.c -o /tmp0/1/fox.bin
tcc -I/kolibrios/develop/tcc/2048 /kolibrios/develop/tcc/2048/k64.c -o /tmp0/1/tiles.bin
```

- Floppy Bird 的 C 和图像头文件均保持原样。客机 KTCC 原样编译，预装版通过同一 KTCC 后端和 fasm2 启动代码构建。回归比较整个可执行文件，另验原版内联绘图的像素、矩形、直线、文字、缓冲区和错误诊断。
- FoxHunt 的主文件和 globals.h 保持原样。all.h 将游戏用到的接口映射到 64 位窗口、事件和绘图服务。客机测试盘不预装 FoxHunt，程序必须由 KTCC 编译生成。
- 2048 的 8 个 C 文件和 7 个头文件保持原样。k64.c 将它们合并编译，适配 Menuet、32 位内联中断及指针宽度。原来的 72 字节存档可在两版间互读。单格数值超过 99999 时显示为 2 的幂。额外用例检查无可移动方块、错误存档和只读介质。
- 2048 和 FoxHunt 的预装版用 Clang 18 从同一份 C 生成汇编，再由 fasm2 组装。原版 32 位启动文件和旧系统库不参与链接。

完成开发构建后，用以下命令复验。原版参考目录固定在 `8d5545ae78b17a01ba5580f8ea35e7a8e899e357`。第一项从 FAT32 盘读回 41 个项目的 253 个 C 文件和 143 个头文件，并和原版、清单中的本地文件比对。395 个文件逐字节一致。Weather 仅将第二段注释内的示例密钥替换为固定占位符，检查仍覆盖该文件其余全部字节。

```sh
python3 -B tools/check-original-c.py --upstream ../kolibrios --ramdisk build/fs-v1/disk-desktop.img
python3 -B tools/check-develop-workflows.py --group games-c --bin-dir build/fasm2 --jobs 2
python3 -B tests/stage2-desktop/check-ktcc-2048.py --bin-dir build/fasm2 --edge
python3 -B tests/stage2-desktop/check-ktcc-foxhunt.py --bin-dir build/fasm2 --original ../kolibrios/programs/games/foxhunt
python3 -B tools/gen-2048.py --check --clang /opt/homebrew/opt/llvm@18/bin/clang --upstream ../kolibrios
python3 -B tools/gen-foxhunt.py --check --clang /opt/homebrew/opt/llvm@18/bin/clang --original ../kolibrios/programs/games/foxhunt
python3 -B tools/gen-ktcc.py --check --clang /usr/bin/clang
```

KTCC 生成器的检查还会重编 SQLite CLI，比较内嵌运行库和 fasm2 启动段。运行库变更后，使用 `python3 -B user/ktcc/sqlite/build.py --refresh` 更新快照，再运行生成器检查和 `check-ktcc-sqlite.py` 的客机回归。

## 在系统内用一条命令编译原版 C 项目

在桌面开发盘内打开终端，指定可写的输出位置。下面假设已挂载可写卷 `/tmp0/1`。

```sh
tcc @/kolibrios/develop/tcc/build/tinycc.rsp -o /tmp0/1/cc64
tcc @/kolibrios/develop/tcc/build/i386.rsp -o /tmp0/1/cc32
tcc @/kolibrios/develop/tcc/build/tte.rsp -o /tmp0/1/te
tcc @/kolibrios/develop/tcc/build/beat.rsp -o /tmp0/1/beat.bin
tcc @/kolibrios/develop/tcc/build/clink.rsp -o /tmp0/1/clink.bin
tcc @/kolibrios/develop/tcc/build/obj2def.rsp -o /tmp0/1/obj2def.bin
tcc @/kolibrios/develop/tcc/build/thashview.rsp -o /tmp0/1/hv.bin
tcc @/kolibrios/develop/tcc/build/weather.rsp -o /tmp0/1/weather.bin
tcc @/kolibrios/develop/tcc/build/tinypy.rsp -o /tmp0/1/tp.bin
tcc @/kolibrios/develop/tcc/build/shell.rsp -o /tmp0/1/shell.bin
tcc @/kolibrios/develop/tcc/build/backy.rsp -o /tmp0/1/backy.bin
tcc @/kolibrios/develop/tcc/build/libmaker.rsp -o /tmp0/1/maker.bin
tcc @/kolibrios/develop/tcc/build/impdef.rsp -o /tmp0/1/impdef.bin
tcc @/kolibrios/develop/tcc/build/scc.rsp -o /tmp0/1/scc.bin
tcc @/kolibrios/develop/tcc/build/avra.rsp -o /tmp0/1/avra.bin
tcc @/kolibrios/develop/tcc/build/unimg.rsp -o /tmp0/1/unimg.bin
tcc @/kolibrios/develop/tcc/build/unrtf.rsp -o /tmp0/1/rtf.bin
tcc @/kolibrios/develop/tcc/build/minizip.rsp -o /tmp0/1/minizip.bin
tcc @/kolibrios/develop/tcc/build/miniunz.rsp -o /tmp0/1/miniunz.bin
```

把文件名换成下表中的项目名，保留 `.rsp`。参数文件使用绝对路径，包含所需的编译选项、源码顺序和链接库，输出路径由调用者选择。

| 类别 | 参数文件名，不含扩展名 |
| --- | --- |
| 工具链 | `tinycc`、`i386`、`avra`、`epep`、`clink`、`obj2def`、`tinybas`（1.0.4）、`tinybasic`（IL）、`tinypy`、`libmaker`、`impdef`、`scc`、`lua`、`luac`、`fontconv` |
| 系统与文件工具 | `shell`、`backy`、`minizip`、`miniunz`、`unzip60`、`funzip`、`unimg`、`unrtf`、`tte`、`kpack`、`kobra`、`elements`、`outline` |
| 图像和音频 | `qrtool`、`beat`、`cjpeg`、`djpeg`、`jpegtran`、`rdjpgcom`、`wrjpgcom`、`vencode`、`vdecode`、`vchain`、`vfile`、`vseek`、`opjluts`、`jbig2dec` |
| 应用及演示 | `graph`、`kmatrix`、`man2html`、`passwordgen`、`thashview`、`weather`、`gears`、`sdltest`、`sdlold`、`e80` |
| 游戏 | `2048`、`flpybird`、`foxhunt` |

`python3 -B tests/stage2-desktop/check-ktcc-recipes.py --bin-dir build/fasm2` 使用没有这些应用预装产物的测试盘，在同一次启动中编译 41 个项目。检查 55 份不同的 K64APP01 文件，并逐个核对 `-MD` 依赖记录中出现的 253 个不同的原版 C 输入。2048 使用外部兼容入口包含原版文件，Weather 额外链接地址适配代码。程序行为另由各专项检查。

用 `python3 -B tests/stage2-desktop/check-ktcc-recipes.py --bin-dir build/fasm2 --tinycc` 验证另一条编译路径。预装 KTCC 只负责生成第一代编译器，自举版编译同一组 55 个程序。测试核查依赖，用新生成的 KPack 解包、重压和还原字体，再把这批输出中的 Clink、SCC、Kobra、Gears 和 E80 分别放入独立客机运行。SCC 的五个样例由主机和客机 fasm2 分别汇编并逐字节比对。Gears 检查 25 个 TinyGL 导入函数、旋转、帧率显示和全屏切换。

`epep.rsp` 用原版 Clink 所附的 EPEP 报告程序读取常规 i386、AMD64 COFF 和 PE32、PE32+。独立适配层保留超过 4 GiB 的地址和栈、堆大小。直接编译 `clink/epep/example.c` 供普通 COFF 使用。测试包括 fasm2 生成的 PE64 和 Clink 合并输出。BigObj 和 KPCK 未纳入此命令行程序。

`e80.rsp` 编译原版 E80、键盘映射和 Z80 解释器。适配层独立提供文件、窗口、消息框和 16 位地址回绕。测试盘使用自制诊断快照，核对键盘输入、SNA 和 SCR 数据，以及同一执行片内 IX 和 IY 越过地址边界的读取。

### 在系统内解析 XML

```text
tcc @/kolibrios/develop/tcc/build/elements.rsp -o /tmp0/1/elements
tcc @/kolibrios/develop/tcc/build/outline.rsp -o /tmp0/1/outline
/tmp0/1/elements /tmp0/1/input.xml
/tmp0/1/outline -
```

准备一份可信的 XML 文件。省略文件名或传入 `-` 时从控制台读入，以 Ctrl+D 结束。UTF-16 文档请通过文件输入。`elements` 显示元素层级，`outline` 同时列出属性。

运行 `python3 -B tests/stage2-desktop/check-ktcc-expat.py --bin-dir build/fasm2`。两个编译器分别编译原版 Expat 及两个程序，按字节核对输出和错误信息。流式测试让中文标签跨过 8192 字节边界，检查恰好 16 KiB 的输入、内部实体、默认属性和空文档。文件测试覆盖大小端 UTF-16、Latin-1、320 条记录、截断及路径不存在。原版参考仓可用时，另读 Mesa 的 `wayland-drm.xml`。

### 在系统内重建 jbig2dec 0.11

```sh
python3 -B tools/gen-ktcc-jbig2dec.py --check
python3 -B tests/stage2-desktop/check-ktcc-libjbig2dec.py --bin-dir build/fasm2
```

生成器核对 167020 字节的 `libjbig2dec.a` 和 24 个公开入口。两套客机编译器重建原版库、交叉链接、运行原版算术编码和 Huffman 自测。专项构造 37×29 黑白 MMR 页面，分片输入顺序文件、随机访问文件和分开的全局及页面流，逐页比对 28 页 PBM。测试只用合成数据，见 [终端示例和许可来源](../user/ktcc/README.md#build-and-test-jbig2dec-011)。

用 `python3 -B tests/stage2-desktop/check-ktcc-jbig2dec.py --bin-dir build/fasm2` 验证命令行。KTCC 与自举 TinyCC 各自从 `BUILD/JBIG2DEC.RSP` 编译并执行，核对标准输出、文档摘要、单页 PNG 的黑白像素、三页 PBM 的完整字节和分离输入。脚本还验证错误退出、保留已有文件和多页 PNG 失败后的清理。

### KTCC 的命令行和文件名处理

```sh
python3 -B tests/stage2-desktop/check-ktcc-ftw.py --bin-dir build/fasm2
```

从 libc.a 的索引查找 ftw、getopt、fnmatch、glob 各组函数和数据符号。用预装 KTCC、显式 CRT0.O 与 -lc、自举第二代 KTCC、libtcc 分别生成命令行客户程序，在客机核对参数排列、错误返回、长文件名、嵌套目录、通配符、偏移和追加。自举编译器与 libtcc 的客户程序逐字节比较。

### 在系统内重建 OpenJPEG 1.4.0

```sh
python3 -B tools/gen-ktcc-openjpeg.py --check
python3 -B tests/stage2-desktop/check-ktcc-openjpeg.py --bin-dir build/fasm2
```

第一条命令核对 308606 字节的 `libopenjpeg.a`。第二条用 KTCC 和自举 TinyCC 分别编译并交叉链接，核对 21 个公开入口。宿主 Clang 独立编译原版 C 与时钟适配，交叉验证 79×53 的有符号 12 位灰度 J2K、分为四块的 RGB JP2 和不可逆 9/7 变换的 J2K。原版 `dwt.c` 的两个指针转整数警告来自低四位对齐检查。检查安装库和客机 KTCC 编译产物中的两处 SSE 小波变换入口，以及客机头文件依赖。另一个 TinyCC 前端编译同一份源码的标量路径。示例见 [终端命令](../user/ktcc/README.md#build-and-test-openjpeg-140)。

运行 `python3 -B tests/stage2-desktop/check-ktcc-opjluts.py --bin-dir build/fasm2`，使用两套编译器分别直接编译原版 `t1_generate_luts.c`，再用 `BUILD/OPJLUTS.RSP` 加入可选输出路径。核对标准输出、独占创建、目录缺失和参数错误。两个生成的头文件均与上游 9977 字节的 `t1_luts.h` 完全相同。测试从 `t1.c` 所在目录移除预存表格，交换两个编译器生成的头文件，检查依赖及 ELF64 对象与参考构建的一致性。

### 重建 Vorbis 库

```sh
python3 -B tools/gen-ktcc-libvorbis.py --check
python3 -B tests/stage2-desktop/check-ktcc-libvorbis.py --bin-dir build/fasm2
```

第一项核对 `libvorbis.a`、`libvorbisfile.a` 和 `libvorbisenc.a`。第二项在客机内用 KTCC 和自举 TinyCC 重编原版库、核对 78 个公开入口，交叉链接并验证单声道 5033 帧合成样本、注释、流结束、精确定位和无效数据。宿主机用 Clang 独立编译同版 C 源码，双向验证编码结果。可通过 `CLANG` 指定编译器。

### 在系统内运行五个 Vorbis 示例

运行 `python3 -B tests/stage2-desktop/check-ktcc-vorbis-tools.py --bin-dir build/fasm2`。两套编译器使用盘内参数文件编译原版示例。输入为两份自行合成的双声道正弦测试信号。核对每页 CRC、帧数、声道波形、已有文件保护和错误返回。再将两段编码结果合并为含 22008 帧的逻辑链，要求两种解码路径完整读回两段数据。两份 `vseek` 各执行原版 5000 次字节、采样和时间定位。

[终端命令](../user/ktcc/README.md#build-and-test-vorbis)使用 44 字节文件头、双声道、44100 Hz、16 位 PCM 的 WAV 输入。`vdecode` 和 `vfile` 输出小端有符号 16 位交错 PCM，无 WAV 文件头。`vseek` 把完整测试数据读入内存，请选用较短的双声道输入。

### 在系统内读写 Ogg 封装

```text
tcc @/kolibrios/develop/tcc/libogg/build.rsp -o /tmp0/1/ogg.o
tcc /kolibrios/develop/tcc/libogg/selftest.c -logg -o /tmp0/1/ot
/tmp0/1/ot write /tmp0/1/data.ogg
/tmp0/1/ot read /tmp0/1/data.ogg
```

运行 `python3 -B tools/gen-ktcc-libogg.py --check` 核对静态库，再运行 `python3 -B tests/stage2-desktop/check-ktcc-libogg.py --bin-dir build/fasm2`。KTCC 和自举 TinyCC 运行原版位流与封装自测，分别链接盘内库和两份重建库。测试从盘中读回合成数据，独立核对空包、255 字节包的结束标记、70000 字节跨页包、64 位位置、CRC 错误后的恢复和截断拒绝。该用例只验证 Ogg 封装层。

### 在系统内重建 Lua、luac、FontConv 和 FunZip

[KTCC 手册](../user/ktcc/README.md#build-the-original-tinycc-0926-driver) 给出四个工具的编译命令。专项测试直接执行客机编出的文件。Lua 解释器和 luac 分别用到 33 和 22 个原版 C 文件，共享 21 个。FunZip 与 UnZip 共享 3 个 C 文件。

```sh
python3 -B tests/stage2-desktop/check-ktcc-lua.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-fontconv.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-funzip.py --bin-dir build/fasm2 --require-upstream
```

- Lua 检查两套编译器生成的 luac 输出能否逐字节匹配，并交叉执行单文件和去调试信息的多文件字节码。覆盖交互提示符、脚本参数、模块查找、协程、错误恢复、子进程退出码、二进制读写和计算器按钮。图形脚本从运行框启动，命令行脚本使用终端。
- FontConv 直接用 `-run` 运行原版 `convert.c`，再用参数文件开启 4 KiB 文件缓冲。独立解码两个原版文本字库，各核验 256 个字形。固定宽度输出 2304 字节，可变宽度输出 2560 字节。另测跨页 CRLF、最后一行无换行、输入错误和文件打开失败。
- FunZip 检查普通 ZIP 的首个条目和单段 gzip 输入，覆盖存储、Deflate、流式数据描述符、截断、CRC 和长度错误。指定 `-o` 只创建新文件，失败时清理本次输出。参考树提供 `testmake.zip`。未启用加密输入，也未验收分卷和 ZIP64。

### 编译原版 UnZip、QR Tool 和 JPEG 工具

```sh
tcc @/kolibrios/develop/tcc/build/unzip60.rsp -o /tmp0/1/uz
/tmp0/1/uz -l /kolibrios/develop/tcc/sqlite.zip
tcc @/kolibrios/develop/tcc/build/qrtool.rsp -o /tmp0/1/qr
/tmp0/1/qr
tcc @/kolibrios/develop/tcc/build/cjpeg.rsp -o /tmp0/1/cjpeg
tcc @/kolibrios/develop/tcc/build/djpeg.rsp -o /tmp0/1/djpeg
/tmp0/1/cjpeg -progressive /tmp0/1/in.ppm /tmp0/1/a.jpg
/tmp0/1/djpeg -bmp /tmp0/1/a.jpg /tmp0/1/decoded.bmp
```

为图像示例准备 `in.ppm`，并使用尚未存在的输出文件名。QR Tool 可用 Ctrl+O 选择文件。UnZip 使用原版 `kolibri/kos32.c`，提取文件时把空格换成下划线。当前构建不支持加密压缩包。Zip64 测试使用小文件的 64 位目录结构，未覆盖超过 FAT32 单文件上限的数据。

```sh
python3 -B tests/stage2-desktop/check-ktcc-unzip60.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-qrtool.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-libjpeg.py --bin-dir build/fasm2
```

专项分别检查解压、UTF-8 路径和 CRC 报错，二维码预览、识别、复制和粘贴，以及 JPEG 渐进编码、缩放、灰度、无损旋转和注释读写。libjpeg 6b 的 46 个原版 C 文件和 11 个头文件单独计入库清单。KTCC 在客机内逐个编译后由 `tiny_libmaker` 重新归档，核对全部 48 个公开入口和 300,246 字节的库文件。用 `LIBJPEG/BUILD.RSP` 生成单个 ELF64 目标，和两份静态库分别链接解码器，比较三份 PPM 输出。

### 用原版 TinyCC 编译、链接并执行 K64 程序

两个 TinyCC 0.9.26 都运行在 64 位客机中，分别生成 x86-64 和 i386 的 ELF 文件。`TINYCC` 下的 9 个 C 文件、8 个头文件、`stab.def` 和 `COPYING` 与原版一致。两个构建各编译其中 8 个 C 文件，区别在于目标代码生成器。专用配置和 C 适配文件位于 `TINYCC/K64`。以下命令使用上面生成的 `cc64`，运行结果应为 `fib(12) = 144`。

```sh
/tmp0/1/cc64 @/kolibrios/develop/tcc/build/tinycc.rsp -o /tmp0/1/cc2
/tmp0/1/cc2 -run /kolibrios/develop/tcc/examples/ex3.c 12
/tmp0/1/cc2 /kolibrios/develop/tcc/examples/ex3.c -o /tmp0/1/fib
/tmp0/1/fib 12
```

- `check-ktcc-tinycc.py` 在 QEMU 内分别验证 ELF32 和 ELF64 机器号、地址宽度和静态链接入口。64 位适配层修正 RELA 加数、节表对齐和 `main` 末尾的隐式返回。十六进制浮点字面量直接按目标精度舍入，测试核对三种正无穷常量、x87 最大有限值和最小正次正规数。第一代由预装 KTCC 编译，后两代由上一代直接编译并链接。还验证嵌套参数文件、多文件强制包含、IPC 对齐、时间格式化和独立的汇编输入。后两代的目标文件和最终程序分别逐字节相同，第三代还编译运行了原版 ex1、ex3 和 ex5。
- `check-ktcc-tinycc-shared.py` 在客机中重建 x86-64 TinyCC，交叉链接安装版 KTCC 与自编版的共享模块和客户端。检查 K64LIB03 导出表、64 位指针修正、进程私有 BSS、运行时加载、纯数据模块和失败时旧产物的保留。使用 `-nostdlib -shared` 时单独核对 ELF64 的 ET_DYN 类型。
- `check-ktcc-tinycc-suite.py` 与预装编译器的 `check-ktcc-upstream.py` 共用 79 个 C 用例和 13 个预处理用例。C 用例分别走自编版的原生 `-run` 和 `-c` 加预装 KTCC 链接两条路径。检查原版预期输出、编译错误和程序返回值。
- 自编版保留 ELF 目标的 Linux 版本字样，缺少外部 strip、环境变量和跨架构自动切换。32 位目标需要另供匹配的头和库。i386 ELF 仅检查生成结果，未在 K64 上执行。
- `check-ktcc-tte.py` 验证原版 TTE 和预装版的同键编辑结果、查找、剪贴板、退出保护、长行、新建文件和版本通知。自编版使用 74×17 的 Terminal，按字节索引，Ctrl+V 经终端输入单行。
- `check-ktcc-beat.py` 用客机编译的 Beat 调整速度和拍号，通过 QEMU AC97 录音核对重音、普通拍交替。采样优先取自程序所在目录，缺少时读取 SDK 中的两份原始 RAW 文件。

```sh
for test in ktcc-tinycc ktcc-tinycc-shared ktcc-tinycc-suite ktcc-recipes ktcc-tte ktcc-beat ktcc-kpack ktcc-kobra ktcc-sdltest ktcc-gears ktcc-epep ktcc-e80 develop-paths
do
    python3 -B tests/stage2-desktop/check-$test.py --bin-dir build/fasm2 || exit 1
done
```

### 从原版 C 编译 AVRA、UnRTF 和 libpng

AVRA 1.3.0 的 12 个 C 文件和 5 个头文件直接来自 `contrib/toolchain/avra/src`。独立 C 适配层处理流缓冲、函数声明、包含文件生命周期和 COFF 的 32 位磁盘字段。用以下命令组装包含 `.include "m16def.inc"` 的示例。建议用单独的输出目录，原版可能在汇编失败前就已创建文件。

```sh
/tmp0/1/avra.bin -I /kolibrios/develop/avra/include /tmp0/1/demo.asm
```

两版 AVRA 均对 45 份原始定义文件运行了测试。31 份能正确组装读取 RAMEND 高低字节的指令，14 份因原版设备表缺项而报错。详见 [AVRA 说明](../user/avra/README.md)。另与宿主参考程序比对 HEX、EEPROM、AVR Studio 对象、清单、符号表和 COFF，排除时间戳和输入路径差异。

GNU UnRTF 0.18.1 使用 `programs/media/unrtf` 中的 16 个 C 文件和 17 个头文件。独立入口处理最外层属性栈、长词、图片开关和文件输出。可用 `/tmp0/1/rtf.bin --text /tmp0/1/doc.rtf -o /tmp0/1/doc.txt` 写入新文件。HTML、文本、VT、PS、LaTeX、WPML 和语法树转储的测试样本与预装版逐字节相同。原版 `ps.c` 的转义会产生警告，PS 支持仍不完整。预装版保留额外的 Unicode 控制字和图片重命名处理。

libpng 1.6.5 按库单独统计。用以下命令在客机重编 15 个原版单元并运行示例。`-lpng16` 与 `-lpng` 均可使用。

```sh
tcc @/kolibrios/develop/tcc/libpng/build.rsp -o /tmp0/1/png.o
tcc /kolibrios/develop/tcc/libpng/pngcopy.c -lpng16 -lz -lm -o /tmp0/1/pngcopy.bin
/tmp0/1/pngcopy.bin /tmp0/1/in.png /tmp0/1/out.png
```

复验时，客机另用 TINY_LIBMAKER 重建静态库，比较全部 453,692 字节和 241 个要求的导出符号。测试包括调色板透明度、交错 16 位灰度、压缩文本和截断输入后的恢复。可在仓库根目录运行以下命令。

```sh
python3 -B tools/gen-ktcc-libpng.py --check
for test in avra ktcc-avra avra-includes ktcc-unrtf ktcc-libpng image-conversion-paths
do
    python3 -B tests/stage2-desktop/check-$test.py --bin-dir build/fasm2 || exit 1
done
```

### 从原版 Small-C 源码到 fasm2

在开发盘终端中，先按上表生成 `/tmp0/1/scc.bin`。下列命令用该编译器读取原版示例和相邻的 `klib.h`，再让系统内的 fasm2 从同一目录加载 `INTRINS.ASM`。

```sh
/tmp0/1/scc.bin /kolibrios/develop/tcc/scc/example/example.c -o /tmp0/1/sample.asm
/sys/develop/fasm --include /kolibrios/develop/tcc/scc/example/ /tmp0/1/sample.asm /tmp0/1/sample.bin
```

重建的编译器本身是 64 位 K64APP01，目标是原版 i386。示例生成的 2,014 字节 MENUET01 文件仅核对头部和组装结果，未在 64 位系统中执行。要生成 64 位程序，可使用预装 SCC 的原生编译流程。

- `scc.rsp` 编译原版 `cc1.c` 至 `cc4.c`，由单独的 C 入口包含 `GETARG.C`。`-fimplicit-long` 将未指定类型的旧式全局声明和隐式函数返回值设为 64 位。普通 `int` 仍为 32 位，`-fno-implicit-long` 恢复默认行为。Small-C 私有头将编译器内部的工作字扩至 64 位，保留 `cc.h` 描述的 32 位输出布局。原版仍限制标识符为 8 字符。
- 适配层按各输入文件的目录解析包含文件，支持多文件和 `-o`，用文件事务避免出错后覆盖原输出。测试将常量、宏与变量、K&R 函数调用、多文件调用和原版示例交给客机和宿主机的 fasm2，逐字节对比 5 份输出。

### 原版 Tiny Impdef 和 UnImg

`impdef.rsp` 默认生成读取 PE32+ 的版本，在参数文件之后追加 `-UTCC_TARGET_X86_64` 可生成读取 PE32 的版本。原版假定导出表和名称能用同一个节换算地址。交叉验证包括原版 `libpng16.dll` 的 241 个名称。预装工具保留跨节解析和 K64 模块支持。

`unimg.rsp` 通过独立的 C 入口包含 `fat12.c` 并链接 `-lconsole`。测试从 1.44 MiB FAT12 镜像解出分散簇文件、整簇文件和空文件，与 `/SYS/UNIMG` 对比，并运行解出的 C 文件。原版未单独创建空目录，非 ASCII 或跨不相邻位置的长文件名会回退到短别名。

```sh
python3 -B tests/stage2-desktop/check-ktcc-kr.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-scc.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-impdef.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-unimg.py --bin-dir build/fasm2
```

### 原版归档工具与 zlib

`libmaker.rsp` 直接编译原版 `tiny_libmaker.c`，归档成员名限 15 字节。SDK 中的增强版 `TINY_LIBMAKER.C` 仍可用于长文件名。MiniZip 和 MiniUnz 共用原版源码目录，两个参数文件均链接 `-lz`，在外部 C 文件中处理 64 位文件接口和 ZIP32 字段。当前仅验证 ZIP32，成员名应短于 256 字节，未支持 ZIP64 或 AES。

开发盘带有 `libz.a`。以下第一条命令从原版 zlib 1.2.8 的 15 个 C 文件生成一个 ELF64 可重定位对象。第二条使用预装静态库，也可以将 `-lz` 换成刚生成的 `/tmp0/1/zlib.o`。

```sh
tcc @/kolibrios/develop/tcc/zlib/build.rsp -o /tmp0/1/zlib.o
tcc /kolibrios/develop/tcc/zlib/selftest.c -lz -o /tmp0/1/ztest.bin
/tmp0/1/ztest.bin /tmp0/1/test.gz
```

在宿主机运行以下检查，分别验证静态库生成、时间戳、原版归档工具、库重建及 ZIP 文件互通。

```sh
python3 -B tools/gen-ktcc-zlib.py --check
python3 -B tests/stage2-desktop/check-ktcc-utime.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-original-libmaker.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-zlib.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-minizip.py --bin-dir build/fasm2
```

### 原版入口与 64 位适配

KTCC 的 `-include` 可以把适配头放在原版源文件前处理。以 Backy 为例，下面这条命令展开了参数文件，主输入仍是原版的 `Backy.c`。

```sh
tcc -Werror -include /kolibrios/develop/tcc/backy/k64.h /kolibrios/develop/tcc/backy/backy.c -o /tmp0/1/backy.bin
```

多个 `-include` 按顺序处理，对每个 C 或预处理汇编输入生效。内部运行库和不预处理的汇编输入不加载这些头。支持 `-E`、`-MD` 和 libtcc 的 `tcc_set_options`，原版文件的文件名及行号保留。

- Backy 的适配头提供文件接口、日期转换和路径检查。与预装版交叉核对 7 份备份，包括 UTF-8 文件名、空文件及二进制内容。原版一次读入整个文件，同秒同名备份可覆盖。预装版保留独占创建行为。
- TinyPy 的 `vm.c` 包含原版 `tpmain.c`，处理负整数和带符号的指数。另用 C 适配文件和窗口接口。测试脚本编译、无源码导入缓存、异常、二进制文件、Clicker 和 SDL 局部更新。原版模块列表未启用 socket。
- Shell 的 `shell64.c` 包含原版 `shell.c`，连同 31 个命令和 7 个模块一起编译。检查英语和俄语版本、嵌套脚本、别名、重定向、文件操作和交互历史。`lsmod` 显示原生驱动名称、类型和实例数。关机、终止进程和旧版共享内存协议未实测。

```sh
python3 -B tests/stage2-desktop/check-ktcc-include.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-backy.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-tinypy.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-shell.py --bin-dir build/fasm2
```

## 在客机中编译原版 Tiny BASIC、Man2HTML 和 KMatrix

开发盘保留两个独立的 Tiny BASIC 项目。1.0.4 的 `build.txt` 按原版 Tupfile 的顺序列出 12 个 C 文件，另一个 IL 解释器只有一个 C 文件。两者的预装版都从仓库内的原版文件生成，构建时在临时目录应用 64 位适配。客机 KTCC 直接使用盘上的原版代码。

```sh
python3 -B user/tinybas/generate.py --check --upstream ../kolibrios --clang /usr/bin/clang
python3 -B tools/gen-tinybasic.py --check --clang /usr/bin/clang
python3 -B tests/stage2-desktop/check-ktcc-tinybas.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-basic.py --bin-dir build/fasm2 --original ../kolibrios/programs/develop/tinybasic/TinyBasic.c
python3 -B tools/check-develop-workflows.py --group tools-c --bin-dir build/fasm2 --jobs 2
python3 -B tests/stage2-desktop/check-ktcc-kmatrix.py --bin-dir build/fasm2 --original ../kolibrios/programs/demos/kmatrix --uhd
```

前两条命令复验生成的 fasm2 输入，使用本轮 macOS 的系统 Clang。客机 1.0.4 测试盘不含预装解释器。测试检查交互输入、解析失败、列表输出和 C 生成。对同一段 BASIC，手工调用 KTCC 编译 C 与原版 `-Oexe` 异步调用 KTCC 的产物须逐字节一致，均须打印 `PRODUCT 42`。另用 3 MiB 静态数组检查 `-nobss`，包括文件大小、每页初值和写入。IL 版执行脚本后再键入表达式验算。

`tools-c` 运行 [Man2HTML](../user/man2html/PORTING.md)、KMatrix、TinyHashView 和 Weather。Man2HTML 比较两版转换后的正文和索引，跳过格式不同的页尾时间。KMatrix 两版使用同一份原版 main.c，兼容接口独立放在项目头文件中。可选的 `--uhd` 通过 QEMU 模拟 3840×2160 的 GOP 输出，切换到原生桌面后检查预装版的右侧字形和底行覆盖。该项不测真机帧率。

[TinyHashView](../user/thashview/README.md) 直接链接 `-lcryptal`。两版读取同一份二进制文件，检查 MD5、SHA1、SHA256 和双向复制粘贴。原版粘贴要求 CP866 标签，预装版复制时已设置该标签。

[Weather](../tests/stage2-desktop/check-ktcc-weather.py) 先直接编译原版两个 C 文件，在没有配置时核对通知。再用参数文件链接外置 `k64.c`，为原版地址补上 HTTPS，并只接收原程序会处理的重绘和按钮事件。测试使用隔离的 QEMU 转发和虚拟配置，比较预装版及重编版的气压、湿度、风速、图标和刷新效果。WebView 中继可见完整请求，测试用离线占位符，不需要真实密钥。未验证公网天气服务。

## 用原版 C 链接器和导出工具生成 64 位程序的接口

```sh
python3 -B tests/stage2-desktop/check-ktcc-union-init.py --bin-dir build/fasm2
python3 -B tests/stage2-desktop/check-ktcc-clink.py --bin-dir build/fasm2 --require-upstream
python3 -B tests/stage2-desktop/check-ktcc-obj2def.py --bin-dir build/fasm2 --require-upstream
python3 -B tests/stage2-desktop/check-ktcc-coff-pipeline.py --bin-dir build/fasm2
```

- KTCC 通过 `<assert.h>` 提供 `static_assert`。原版 Clink 的 `Symbol` 包含一个 18 字节的联合体、两个指针和两个索引。测试检查整项复制、嵌套初始化、推断数组长度和函数调用次数，拒绝把不兼容的结构体作为首个标量字段。
- 客机编译[原版 Clink](../user/clink/README.md)，使用原版三个 COFF 样本和 fasm2 生成的两个对象，核对重定位、符号名、顺序、对齐和错误时的输出。原版链接失败可能留下不完整文件，预装版测试另验旧输出保持不变。
- 客机编译[原版 Obj2Def](../user/obj2def/README.md)。原版在内联地址为零时提前停止。预装版能从重定位恢复合法的零偏移，支持原版宏的单 DWORD 终止符，检查截断、损坏的指针和错误时的输出保护。
- 联合测试用 fasm2 生成两份 i386 输入，客机里的原版工具合并后提取 `wide.def`。同一客机用 KTCC、Objconv 和预装的两个工具把两个 C 文件编译成 ELF64，转成 AMD64 COFF 合并，提取 `joined.def`，再转回 ELF64 构建 `/LIB/WIDE.K64`。两个 DEF 均能链接同一份 C 客户端，统一导入路径大小写后两个程序须逐字节一致。两种动态链接和直接静态链接都须把 4294967303 加上 4294967296 得到 8589934599。旧对象仅提供接口描述，运行的代码全部为 x86-64。
