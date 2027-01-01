# 移植语言核查

对照 KolibriOS `8d5545ae78b17a01ba5580f8ea35e7a8e899e357`，按安装入口和构建目标核查。
后续移植沿用对应版本的源语言。先引入原版源码，用该语言的编译器和工具链构建 x86-64 代码，ABI、系统调用和平台差异单独适配。需要 fasm2 封装时保留生成脚本和高级语言源文件。尚不能编译的目标记为缺口，不能用其他语言的简化版结项。

## 运行目标

所有移植程序、独立驱动服务和运行库都以 KolibriOS64 的 x86-64 ABI 为目标。应用使用 `K64APP01`。ELF64 可重定位文件和静态库用于链接。系统不直接执行 Linux ELF 或原版 `MENUET01`。交叉工具本身编译为 x86-64，其其他目标格式的输出不计入已移植程序。

[整盘检查](../tests/stage2-desktop/check-ventoy-image.py)遍历 FAT32，区分程序、服务、启动模板和链接输入。984 个应用路径对应 515 份不同内容，8 个独立驱动服务路径对应 7 份不同内容。按文件内容去重，额外的 FAT 短文件名不计入安装路径。此检查确认文件格式与入口布局，功能进度见[量化表](PORTING-SCORE.md)。

## 统计边界

[安装产物清单](PORT-LANGUAGES.csv)有 1,074 条安装路径，按构建产物合并为 599 项，含 515 个应用、46 个动态模块、24 个静态库、4 个目标文件、7 个独立驱动和 3 个 BIOS 文件。
[原版固定路径表](PROGRAM-PATHS.csv)占其中 243 项，含 241 个应用和两个加载器。其余项目含额外工具、示例、同名实现和 K64 新增程序。清单不含未打包源码树和编入内核的所有驱动。

515 个应用中，481 个有上游语言记录（93.4%）。34 个没有结论，含 K64 新工具、只取得预编译包的程序和暂时无法确定来源的客户端。来源明确的项目中，71 个原语言栏为纯 C，71 个均有 C 主体。未发现整项改为手写汇编的情况。该口径单列纯 C 来源，未包含 C/ASM、GNU 工具变体和其他混合项目。

额外来源包括 [76 个汇编目标](../tools/port_asm_origins.py)、[90 个编译目标](../tools/port_compiled_origins.py)、UDCLI 和 KTERM 的来源。编译目标核对原版路径、K64 源文件、编译输出和实际包含关系，另对特定入口检查调用指令。原版目录里有库源码时，仍需找到对应的应用入口才能判定应用语言。

515 个应用均有当前实现记录，其中 55 项只确定了原版汇编目标包含 C 代码，未细分各语言的功能占比。固定路径中的 118 个汇编应用根据逐项入口、`use64`、`K64APP01` 和生成输入复核。6 个从原汇编生成的游戏文件、Snake 关卡和 ZeroConf 消息表单独登记。

### 34 个原版来源待确认的应用

|K64 当前实现|数量|入口或工具|
|---|---:|---|
|C|26|BASE64、CHARSET、BMP2RAW、GIF2RAW、JPEG2RAW、PNG2RAW、DLLINFO、FLAC、FNAV、ICONV、IMGF、TLSLOOP、LIBGUI_DEMO、INI、FILEIO、DU、UNIQ、MD2VIEW、MINIMP3、RECLEVEL、RAWROT、SORTDIR、VORBIS、TTFVIEW、VMODE、DOC2TXT|
|C 和汇编|1|SPEECH 的文件处理和语音生成用 C，PCM 等待和报错窗口仍用汇编|
|C--|3|KosChess、JumpBump、Knight|
|汇编|4|ACPINFO、HWPROBE、SKIN、UPTIME|

[检查脚本](../tools/audit-port-languages.py)核对这些程序的当前源文件与调用入口。ACPINFO 对应的参考资料是驱动工程，原版 `drivers/devman/acpinfo/Makefile` 从两个 C 文件和一个汇编文件生成 `acpi.dll`。UPTIME 的独立窗口与原版 Shell 的 `cmd_uptime.c` 分开统计。目前四个汇编程序均缺少同一安装目标的原版独立程序证据。

[KPM](../user/kpm/README.md) 保留 C 和 C++。审计核对六份原版文件，并检查 C 入口经 `build_server_list` 调用 C++ 的 `load_collection_file`，以及 C++ 回调 C 的目录读取和内存分配函数。XML 读取经过平台适配，目前仅支持离线只读操作。

### 固定安装目标

|原版固定目标|数量|K64 代码核查|
|---|---:|---|
|C|23|23 项均查到 C 主体。部分应用仍有汇编的窗口或底层解码接口|
|C++ 主体|10|10 项均调用 C++ 编译代码。系统 GRAPH 的窗口与绘图仍用汇编|
|C 和 C++ 混合|1|DGen 用混合编译产物 core.dat|
|C--|30|均引入生成代码。WEBVIEW、DL、MBLOCKS、SYSPANEL 有手写汇编参与|
|Oberon-07|2|FB2READ 与 CEDIT 均使用编译后的 Oberon-07 代码，部分功能仍用汇编|
|汇编构建|175|53 项引入 C 代码，另 2 项使用 C--。118 个应用确认由汇编构建，另有两个 BIOS 文件|
|子模块|2|C-- 编译器已接入子模块原版 C++，K64 原生后端仍用 C。[KTERM 原版构建规则](../user/kterm/upstream/Tupfile.lua)用 FASM 汇编 kterm.asm，K64 入口调用 C 函数 kterm_main|

表中的 C 主体允许有平台适配，不能据此推断与原版逐字节相同。C-- 工程也用 `.c` 后缀，按构建规则区分。
编译器输出的 `.inc`、启动入口和手写的应用逻辑分别检查。
`reviewed_code` 的 `includes C` 表示原汇编目标含 C 实现，范围从局部功能到主程序。
`compiler output` 只表示找到本目录的编译生成标记。
空白和问号均表示没有确认该字段。静态追踪可能包含未启用的条件分支，生成的数据表和共享代码也可能出现于 `generated_inputs`。这些字段不能证明功能等价或运行时覆盖。

## C 源码与实际入口

[SDK 逐项记录](SDK-ENTRYPOINTS.csv)对照 41 个原版 C 源码项目。35 个项目能找到调用 C 的预装入口，共涉及 40 个不同产物，含多工具项目和混合实现。5 个项目的相关命令行工具仅见于 SDK，包括 UnZip60、JBIG2DEC、Vorbis、Expat 和 JPEG 工具。另一个 UNIMG 的原版安装入口对应 C--，SDK 中的 fat12.c 单列。此表与固定路径表有交集，不能相加。

* [RasterWorks](../user/rasterworks/rasterworks.c) 恢复原版 clayer 示例和 C 事件循环。此处与 BCC 示例、RasterWorks 库分开统计。
* [Piton](../user/piton/upstream/c_code.c) 从原版 C 编译启动、键盘和定时循环。平台适配留在补丁中。
* [PlayNote](../user/playnote/upstream/PlayNote.c) 从原版 C 主函数编译参数处理、帮助、错误显示和退出等待。K64 的 PCM 流式写入、排空和 KPCK 解压单独适配。
* [FONTCONV](../user/fontconv/README.md) 的参数模式曾用手写汇编复现 `contrib/other/font_conv/convert.c`。已恢复直接编译原 C，保留 `programs/other/font_conv/fontconv.asm` 对应的无参数双表用法。两次文件写入独立，第二次写失败不会回滚第一份。
* [MINIUNZ](../user/miniunz/README.md) 原先只编译了参数解析。现直接编译原版 miniunz.c 的列表、批量与单项解压流程和 unzip.c 的中央目录读取、遍历、DOS 时间转换与名称比较。原版 `do_extract_currentfile`、`makedir` 和本地文件头校验也已接回 C。K64 的 C 适配层检查 ZIP64、数据描述符、路径与 CRC，控制暂存写入和提交。底层读盘、解码和 UTF-8 校验仍用汇编。CLI 解析器沿用 Apple Clang 21 生成物，驱动部分由 LLVM 18 编译。SDK 的独立原版构建配方保留。
* [Weather](../user/weather/README.md) 现从上游 C 取出按钮枚举与事件循环，[events.c](../user/weather/events.c) 调度下载、定时和刷新。窗口、系统调用和共用 HTTP、DNS、PNG 仍使用汇编。客机 SDK 保留独立的原版 C 构建配方。
* [GCC Gears](../user/gears/README.md) 的原版 main.c 和 fps.c 与 K64 的 kosgl.c 用 KTCC 编译，导入 TinyGL 的 25 个入口。安装在 `/KOLIBRIOS/3D/GEARS`。另一个 `/SYS/3D/GEARS` 保留原版 asm_fork。
* [Shell](../user/shell/shell.c) 的命令表、分派、脚本与进程等待均已转回 C。36 个可见命令覆盖原版 31 个命令名。直接引入原版 iswhite、trim 和 kfetch 图表，其余命令主体为 K64 的 C 适配。汇编负责入口和系统调用，CMD 的独立汇编语法仅由 CMD 选择。
* PasswordGen、FoxHunt、2048、FlpyBird 和 `/KOLIBRIOS/UTILS/GRAPH` 的 C 编译入口已恢复。最后一个对应 `programs/other/graph/branches/tcc_current`，和下面的系统 GRAPH 分属两个构建目标。

## 额外工具与共享入口

以下六项在固定目标表之外。原件保存在各项目的 `upstream/`，LLVM 18 编译 C++，fasm2 组装入口与编译产物。审计会查找原版输入、启动调用与生成函数，带 `--upstream` 时还逐文件核对原件。

* [CUBELINE](../user/cubeline/k64/cubeline.cpp) 编译原版主循环和 FPS 计算。K64 使用专门的 GL_LINES 软件绘制后端。
* [CUBETEXT](../user/cubetext/k64/cubetext.cpp) 编译原版主循环、BMP 解码与 FPS 计算，使用 TinyGL 模块。文件接口限于内嵌的 logio.bmp。
* [LIFE2](../user/life2/k64/app.cpp) 使用原版 C++ 位图、编辑、菜单和键盘代码，复用原版 SSE2 宏。K64 负责窗口、文件和 64 位寻址。客户区固定为 500×400。
* [BLOCKS](../user/blocks/README.md) 恢复原版 C++ 的灯光、显示列表、层级变换与相机控制。BJS 校验、几何读取与窗口调整仍保留 C 实现。未执行 BJS 脚本或动画。

* [SOLITAIRE](../user/solitaire/README.md) 直接编译原版 C++ 的建表、发牌和移牌代码，使用 K64 的 C++ 窗口适配。另一个 SOLITARE 的来源和实现单独统计。
* [IMGVIEW](../user/imgview/README.md) 已恢复原版 C++ 的图像绘制、裁剪、缩放与 BMP、PCX、TGA 类。目录、文件访问、窗口管理和内存使用 K64 的 C++ 适配层。八个上游文件逐字节保留。

* 开发示例补查 16 项，覆盖九个 BCC32 C++ 示例、三个 C 库示例、SDK 的两个 Hello 程序，以及 TinyGL 的 Spin 与 TexObj。按完整产物路径区分同名程序。两个 [SDK 示例](../user/sdkhello) 的 C 和 C++ 主文件与上游逐字节一致，控制台使用共享的 C-- 适配。BCC 示例有 K64 平台改动。TinyGL 生成器直接读取上游示例。
* [BINCLOCK](../user/bcc_lib/binclock.c) 对应上游 `programs/develop/libraries/newlib_example/main.c`，使用 KTCC 的图形程序入口。[RECLEVEL](../user/reclevel/reclevel.c) 是 K64 新增的 C 录音电平工具，使用 KTCC 的命令行入口。两者的 fasm2 启动段均进入 C 编译生成的 `kt_entry`。
* [AR 和 RANLIB](../user/ar/README.md) 共用 ar.c 的 `tool_main`。[OBJCOPY 和 STRIP](../user/objcopy/README.md) 共用 objcopy.c 的 `object_main`。清单中的 `C (GNU)` 指上游 GNU binutils 参考源码。K64 使用适配自身文件格式的 C 实现，原发行版另附 binutils-kex 的二进制。
* [CMD](../user/cmd/cmd.asm) 复用 Shell 的 C 解释器和汇编后端。[LISTPLAY](../user/listplay/listplay.asm) 调用 AC97SND 的 C 播放引擎。SKINCFG 和 SKINSEL 的界面用汇编实现，读取压缩皮肤时调用 [KPack 的 C 解码器](../user/kpack/decoder.c)。MINIUNZ 有独立入口，与图形 UNZ 共用读取和解码例程。
* [Go 示例](../user/goexample/README.md) 从汇编入口调用 Go 的 Main。FP 目录内的 [EXAMPLE 和 RAY](../user/fp/examples/README.md) 及 [EXE2KOS](../user/fp/exe2kos/EXE2KOS.pas) 由 XD Pascal 编译。审计按安装产物区分同名的汇编例程。

## 本轮恢复的编译器和工具

* [UDCLI](../user/udcli/README.md) 直接编译原版 C 前端和反汇编库。上游 16 份文件逐一比对，调用检查覆盖主函数、反汇编函数、文件和十六进制输入。
* [MenuetLibC ftw](../user/ktcc/menuetlibc/ftw.c) 保留上游 C 源码和头文件。[生成器](../tools/gen-ktcc.py)在构建时适配目录属性、路径长度和文件名，KTCC 自带运行库、libc.a 和 libtcc.a 共享同一份实现。

* [KTCC Mbed TLS](../user/ktcc/README.md#mbed-tls-compatibility-library) 的 gen_entropy 和 gen_random_ctr_drbg 直接编译原版 C，ssl_client1 保留原件并用 C 适配静态链接、输入和证书校验。tlsloop 是 K64 新增的 C 示例。四项经 KTCC 生成 x86-64 程序，再用 fasm2 装配。双端重建验证覆盖新装的两个程序。

* [XD Pascal](../user/xdpk/README.md) 的 `/KOLIBRIOS/DEVELOP/XDPASCAL/XDPK.KEX` 和 `/SYS/DEVELOP/XDPK` 均由 Pascal 编译器自举产生，使用原生 x86-64 后端。原版 i386 编译器源码和对应单元单独保留。
* [C--](../user/cmm_compiler/README.md) 原版路径内置 20 个上游 C++ 编译单元构建的 x86-64 编译器。`/B32`、`/MEOS`、`/COFF` 选择原版后端。默认 K64 输出沿用 C 前端和 KTCC。
* [TABLE](../user/table) 用 C++17 编译原版 parser.cpp 的适配副本。表格、窗口、文件读写和扩展公式仍有 K64 专用实现。这里只核查构建。
* [T2FASM](../user/t2fasm/README.md) 用 C++17 编译原版 t2fasm.cpp 的临时副本，语法与边界修正单独维护。C 运行库和 fasm2 入口负责平台适配。
* [SPEDUMP](../user/spedump) 保留 Delphi 原件及文件结构定义，解析和调用逻辑用 XD Pascal 适配 64 位环境。客机重建的 Pascal 载荷与安装版仅入口偏移字段不同，另有 fasm2 终端启动段。
* [TinyCC](../user/ktcc/README.md) 的 x86-64 编译器和 i386 交叉编译器均由原 C 源码配合 K64 适配层生成。OPJLUTS 从原版 t1_generate_luts.c 编译。预装 Tiny Libmaker 使用适配过的 C 版本，原版仍可通过 SDK 配方单独编译。

## 仍需按原语言恢复的项目

|范围|上游和当前实现|
|---|---|
|部分改写|[FB2READ](../user/fb2read) 用原生 OB07 编译程序入口、字符映射、搜索、换行与位置查找。复用原版 Encoding 和 Search 中的过程，索引分配按 64 位布局适配。XML 解析、界面、字体、链接与历史记录仍有手写汇编。|
|部分改写|[系统 GRAPH](../user/graph/k64/app.cpp) 用 C++ 编译原版解析器、数字转换和插值，窗口、文件读取和绘图仍用汇编。[CEDIT](../user/cedit) 用 OB07 编译块操作、文档编辑、撤销与重做、单词移动和大小写转换。复用原版 Text.ob07 与 Utils.ob07 的过程。文件、界面、查找和绘制仍有汇编。[WEBVIEW](../user/webview) 的 HTML、样式、表格和绘制包含手写汇编|
|编译器与工具|[C-- 编译器](../user/cmm_compiler/frontend.c) 的原版 C++ 后端只生成旧目标格式，K64 原生模式仍用 C。XD Pascal 的三个命令入口均使用 Pascal 自举版，C 兼容前端单列为 `/PROGRAMS/XDPKC.BIN`。AS 和 LD 是 KTCC 的 C 驱动，只支持 GNU 参数子集|
|其他改语言实现|LRL 从 Pascal 转为 C--。UXN 从 Zig 转为 C。原汇编的 TASKBAR 和 RESHARE 现用 C--。反向引入 C 的目标可在清单筛选 `includes C`，其中 FASM 的前端和 KIV 的部分解码器属于局部改动|
|驱动|[K10TEMP 服务](../drivers/sensors/k10temp.c)已恢复 C 的通道逻辑，[test_drv](../drivers/examples/upstream/drv.ob07) 已恢复 Oberon-07 回调。[AMD 温度寄存器](../kernel/drivers/sensors/k10temp.inc)和 [Intel CoreTemp](../kernel/drivers/sensors/coretemp.inc) 的访问与校准仍由内核汇编实现。ACPINFO 是快照诊断程序，与原 acpi.dll 驱动分开统计。|

在 515 个应用中，原版汇编、K64 主体为 C 的有 41 项，改用 C-- 的有 9 项，改用 C++ 的有 1 项。另有 55 项引入 C，范围可能只有一个功能。KTERM 已对照[原版仓库锁定的版本](https://git.kolibrios.org/b00bl1k/kterm/src/commit/3490117a33fe7950090ca4efe070bf3e6d2e1333)，原始 kterm.asm 和 Tupfile.lua 的 Git 对象编号均与子模块目录树一致。

原版 MARBLEMATCH3 的正式路径调用 [C 构建](../tools/gen-marble.py)，额外的 `/PROGRAMS/MARBLEMATCH3.BIN` 是 C-- 简化版。JUMPBUMP 的上游安装规则复制二进制，版本和 SDL 字串与 C 项目吻合，当前为 C-- 简化版，未能确认原件的精确源码。Knight、KosChess 也只有预编译包证据。PIG 的 C-- 简化版未安装，清单里的 PIGEX 是启动器。此类结果不能计为已完成同语言移植。

## 复核

```sh
python3 -B tools/audit-port-languages.py --upstream ../kolibrios
python3 -B tests/stage2-desktop/check-ventoy-image.py --ramdisk build/fs-v1/disk-desktop.img
python3 -B user/fb2read/generate.py --check --image build/user-fb2read/fb2read.bin
python3 -B user/cedit/generate.py --verify --source ../kolibrios --image build/user-cedit/cedit.bin
python3 -B tools/check-original-c.py --upstream ../kolibrios --ramdisk build/fs-v1/disk-desktop.img
```

原版目录未展开 `programs/cmm` 时，可以为第一条命令追加 `--cmm-source` 并指定版本 `86b0211da77c99ebba3a104d6df2085241bcca3e` 的独立子模块目录。未提供该目录时会报告跳过的 25 项。

CI 不依赖完整上游目录，检查清单、已登记的编译输入和已恢复程序的入口调用。第一条命令还对原汇编目标复核 Tup 规则，检查额外工具对应的上游源码路径，并对照 kos_mbedtls 的三个原版 C 示例文件。第二条检查 SDK 源码，当前 253 个 C 文件和 143 个头文件中 395 份与上游完全一致，Weather 一处注释脱敏。更新安装映射时，在审核源语言和生成器后用 `--write` 刷新安装清单，并检查差异。此检查不运行应用，不能自动判定任意新实现的原语言。
