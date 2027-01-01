# 64 位移植验收计分表 v1

以原版 `8d5545ae7` 为参照。为避免几百项编译器回归掩盖一个未解决的实机故障，暂定系统、驱动、工具链、应用和 NEC8 各占 20 分。每组 10 项，每项 2 分。通过得满分，失败或缺少证据得零分。总分表示这 50 项的验收进度，无法推算所有原版行为的实现比例或剩余工时。扩充清单时另开版本，保留旧分母。

**按 `9c092589` 的完整回归复算，验收得分 70/100，通过 35/50，失败 4 项，待验 11 项。** 自动项通过 32/33，手工项通过 3/17。三项手工失败沿用最近的 NEC8 实测结果。

| 验收组 | 通过 | 失败 | 待验 | 距离全通过还差 |
| --- | ---: | ---: | ---: | ---: |
| 系统 | 8/10 | 1 | 1 | 2 |
| 驱动 | 8/10 | 0 | 2 | 2 |
| 工具链 | 9/10 | 0 | 1 | 1 |
| 应用 | 7/10 | 0 | 3 | 3 |
| NEC8 | 3/10 | 3 | 4 | 7 |
| 合计 | 35/50 | 4 | 11 | 15 |

自动项取同一轮完整回归，同一行的检查必须全部通过。手工项按最近一次可见的真机反馈或对照记录更新。仿真结果只计入前四组。按相同手工记录回算，分数沿用 v1 清单。

| 已结束的回归 | 单项通过 | 验收项 | 得分 | 失败的回归检查 |
| --- | ---: | ---: | ---: | --- |
| [44374e7](https://github.com/myzhan/kolibrios64/actions/runs/52715791871) | 786/788 | 34/50 | 68 | bcc-lib、ktcc-blitter |
| [6d17b75](https://github.com/myzhan/kolibrios64/actions/runs/52760838125) | 789/790 | 35/50 | 70 | ktcc-file-storage |
| [31af219](https://github.com/myzhan/kolibrios64/actions/runs/52763602858) | 790/792 | 34/50 | 68 | ntfs-rename、ktcc-file-storage |
| [8cfa25e](https://github.com/myzhan/kolibrios64/actions/runs/52766870615) | 792/793 | 35/50 | 70 | ktcc-file-storage |
| [d52cf88](https://github.com/myzhan/kolibrios64/actions/runs/52772294270) | 795/795 | 36/50 | 72 | 无 |
| [e25af18](https://github.com/myzhan/kolibrios64/actions/runs/52774890741) | 796/796 | 36/50 | 72 | 无 |
| [e2b7646](https://github.com/myzhan/kolibrios64/actions/runs/52777593504) | 797/798 | 35/50 | 70 | bcc-lib |
| [b69fb29](https://github.com/myzhan/kolibrios64/actions/runs/52781615066) | 800/801 | 35/50 | 70 | bcc-lib |
| [82e9934](https://github.com/myzhan/kolibrios64/actions/runs/52784853840) | 804/804 | 36/50 | 72 | 无 |
| [49a848e](https://github.com/myzhan/kolibrios64/actions/runs/52787494765) | 805/806 | 36/50 | 72 | smp-scale |
| [2a17547](https://github.com/myzhan/kolibrios64/actions/runs/52792055826) | 808/808 | 36/50 | 72 | 无 |
| [42bd042](https://github.com/myzhan/kolibrios64/actions/runs/52794682026) | 810/811 | 36/50 | 72 | cmm64 |
| [8b19470](https://github.com/myzhan/kolibrios64/actions/runs/52796888123) | 812/812 | 36/50 | 72 | 无 |
| [2560e70](https://github.com/myzhan/kolibrios64/actions/runs/52799860163) | 814/814 | 36/50 | 72 | 无 |
| [36bcf63](https://github.com/myzhan/kolibrios64/actions/runs/52803338005) | 816/816 | 36/50 | 72 | 无 |
| [8ee8cc5](https://github.com/myzhan/kolibrios64/actions/runs/52808504160) | 820/820 | 36/50 | 72 | 无 |
| [04c2a3a](https://github.com/myzhan/kolibrios64/actions/runs/52811619476) | 824/824 | 36/50 | 72 | 无 |
| [1789766](https://github.com/myzhan/kolibrios64/actions/runs/52831598451) | 845/846 | 36/50 | 72 | shell-console |
| [02d0e5d](https://github.com/myzhan/kolibrios64/actions/runs/52836404952) | 849/852 | 36/50 | 72 | shell-console、cmm64、heart |
| [25a8a9f](https://github.com/myzhan/kolibrios64/actions/runs/52865499093) | 853/855 | 36/50 | 72 | cmm64、heart |
| [7479fd0](https://github.com/myzhan/kolibrios64/actions/runs/52879821397) | 858/859 | 36/50 | 72 | ktcc-sqlite |
| [d039f98](https://github.com/myzhan/kolibrios64/actions/runs/52919241528) | 867/867 | 36/50 | 72 | 无 |
| [85bc6da](https://github.com/myzhan/kolibrios64/actions/runs/52940099142) | 870/870 | 36/50 | 72 | 无 |
| [16a9839](https://github.com/myzhan/kolibrios64/actions/runs/52952466345) | 873/873 | 36/50 | 72 | 无 |
| [63fb7dd](https://github.com/myzhan/kolibrios64/actions/runs/52955868019) | 877/877 | 36/50 | 72 | 无 |
| [dad61a1](https://github.com/myzhan/kolibrios64/actions/runs/52958996261) | 882/882 | 36/50 | 72 | 无 |
| [40515623](https://github.com/myzhan/kolibrios64/actions/runs/52974395249) | 901/901 | 36/50 | 72 | 无 |
| [9ac9dd3a](https://github.com/myzhan/kolibrios64/actions/runs/52978006455) | 904/904 | 36/50 | 72 | 无 |
| [6bc0ba98](https://github.com/myzhan/kolibrios64/actions/runs/52981560941) | 904/904 | 36/50 | 72 | 无 |
| [b154fa63](https://github.com/myzhan/kolibrios64/actions/runs/52984852181) | 906/907 | 36/50 | 72 | rb |
| [42812955](https://github.com/myzhan/kolibrios64/actions/runs/52988885260) | 905/909 | 36/50 | 72 | 3c59x、mtd80x、sis900、native-desktop |
| [0ba09fad](https://github.com/myzhan/kolibrios64/actions/runs/52992564836) | 906/911 | 35/50 | 70 | 3c59x、mtd80x、sis900、native-desktop、refresh-screen |
| [9169c909](https://github.com/myzhan/kolibrios64/actions/runs/52994998996) | 909/914 | 35/50 | 70 | 3c59x、mtd80x、sis900、native-desktop、refresh-screen |
| [740b115f](https://github.com/myzhan/kolibrios64/actions/runs/53104787271) | 920/920 | 36/50 | 72 | 无 |
| [e976a4b3](https://github.com/myzhan/kolibrios64/actions/runs/53110746403) | 922/922 | 36/50 | 72 | 无 |
| [8649faf3](https://github.com/myzhan/kolibrios64/actions/runs/53113869448) | 925/925 | 36/50 | 72 | 无 |
| [87509733](https://github.com/myzhan/kolibrios64/actions/runs/53115550691) | 927/927 | 36/50 | 72 | 无 |
| [32722c44](https://github.com/myzhan/kolibrios64/actions/runs/53117264799) | 928/929 | 36/50 | 72 | volume-label |
| [ef8a4f81](https://github.com/myzhan/kolibrios64/actions/runs/53118630654) | 928/928 | 36/50 | 72 | 无 |
| [7b659ec6](https://github.com/myzhan/kolibrios64/actions/runs/53119979398) | 926/928 | 36/50 | 72 | usb-hosts、objcopy-pe |
| [68aebb26](https://github.com/myzhan/kolibrios64/actions/runs/53121500821) | 928/928 | 36/50 | 72 | 无 |
| [c7356fec](https://github.com/myzhan/kolibrios64/actions/runs/53141575926) | 928/930 | 36/50 | 72 | cubetext、compiler-stacks |
| [2833759c](https://github.com/myzhan/kolibrios64/actions/runs/53143400703) | 929/931 | 36/50 | 72 | cubetext、compiler-stacks |
| [f38eb040](https://github.com/myzhan/kolibrios64/actions/runs/53144913978) | 928/932 | 36/50 | 72 | cubetext、compiler-stacks、open-paths、cedit-path |
| [ddf1b35a](https://github.com/myzhan/kolibrios64/actions/runs/53146694245) | 929/932 | 36/50 | 72 | compiler-stacks、open-paths、cedit-path |
| [76619caf](https://github.com/myzhan/kolibrios64/actions/runs/53148333271) | 930/933 | 36/50 | 72 | compiler-stacks、open-paths、cedit-path |
| [9c092589](https://github.com/myzhan/kolibrios64/actions/runs/53149746281) | 929/933 | 35/50 | 70 | taskbar-tray、compiler-stacks、cedit-path、open-paths |

按 `9c092589` 完整日志复算，宿主 99/99、桌面 632/636、存储 112/112、平台 30/30、网络 56/56，11/15 个分组成功。验收表引用的 91 项独立检查通过 90 项。taskbar-tray 在切换俄语键盘后等待 CEdit 保存 layout.txt 超时，截图显示编码错误。另三项失败涉及 Pascal 编译器入口的栈大小、CEdit 保存后的文件尾部出现 NUL 和 open-paths 等待 demo source.c 保存超时。后续提交 `90de4a57` 分别检查两版 Pascal 编译器，`249ae03a` 增加 open-paths 保存诊断，`db667a42` 修复 CEdit 复制不足八字节的尾部时覆盖相邻内容的问题。后续远端结果按对应提交单独记录。自动 DHCP、底边指针和 DP 播放沿用最近一次真机记录。

## 源码与清单覆盖

以下按原版 `8d5545ae7` 统计。第 1424 轮补齐两条 BIOS 引导文件路径。各行有重叠，单独跟踪，不计入验收分数。

| 检查范围 | 匹配数 | 比例 | 缺口 |
| --- | ---: | ---: | --- |
| 原版发行脚本的固定程序路径 | 243/243 | 100% | 241 个应用路径和 2 个 BIOS 引导路径 |
| 其中的开发工具路径 | 26/26 | 100% | 功能需逐项核对 |
| 字面 FASM 构建规则的程序名称 | 257/265 | 97.0% | 8 个没有同名候选 |
| 原版 KTCC `sys/ksys.h` 命名入口 | 130/130 | 100% | 参数、返回值及错误处理需逐项核对 |
| 桌面 C 测试源码中出现调用语法的入口 | 130/130 | 100% | 仍需核对执行分支和实际行为 |

[逐程序对照表](PROGRAM-PATHS.csv)列出原版构建目标、安装路径、64 位产物。按原版源码目录计，开发 26/26、系统 35/35、文件 8/8、网络 17/17、媒体 14/14、模拟器 3/3、演示 29/29、游戏 52/52、C-- 26/26、测试 8/8、其他 23/23、引导工具 2/2。

在本地 QEMU 测试用 FAT32 盘上，按原版路径读回的 243 个文件均与构建产物逐字节一致。241 个应用路径检查原生程序头和入口范围，两个 BIOS 引导文件检查实模式交接代码。此项不验证进程启动、动态导入、交互操作或行为一致性。CI 的 `original-paths` 检查固定映射和当次构建产物。可用 `python3 tools/compare-program-paths.py --check-map docs/PROGRAM-PATHS.csv --ramdisk build/fs-v1/disk-desktop.img` 复核。更新原版或安装路径时，用 `--reference-map docs/PROGRAM-PATHS.csv` 导出后审查差异。

清单含 515 份不同的应用程序产物，36/36 个桌面快捷方式找到目标。运行 `python3 tools/compare-program-paths.py --fasm-targets --unmatched` 查看路径与名称差异。[KTCC 入口对照表](KTCC-API-REFERENCES.csv)列出 130 个入口、18 个安装头文件和 42 份出现这些入口名称的 C 测试源码。与 `50772df` 相比，直接引用从 109 项增至 130 项。运行 `python3 tools/compare-ktcc-api.py --reference-map docs/KTCC-API-REFERENCES.csv --unmatched` 可刷新表格并列出未匹配的入口。脚本扫描 `tests/stage2-desktop/*.c`，跳过注释和字符串，未统计 Python 生成的 C 代码、汇编调用和间接调用。测试中的函数定义也可能被匹配。出现调用语法无法证明分支执行或结果正确。

原版发布脚本另有 51 条开发目录的显式文件路径，开发盘 51/51 逐字节读回成功。其中 28 条与 243 项清单重复。此项不展开目录通配符，不计入功能通过数。

[SDK 专项](../tests/stage2-desktop/check-ktcc-sdk-exports.py)在客机解析 11 份原版定义文件的全部 1,095 个引用。同一名称在不同库分别计数。10 个库的导出已有逐项执行记录。加上 mbedTLS 的 680 项，共 1,027/1,095 项（93.8%），其中函数 1,010 项，数据 17 项。余下 68 项均来自 mbedTLS。记录一次成功调用不代表参数组合和错误路径已全部覆盖。

| 原版定义文件 | 已核对 | 专项证据 |
| --- | ---: | --- |
| libc | 175/175 | [无自动运行库链接](../tests/stage2-desktop/check-ktcc-libc-exports.py)和[交互控制台](../tests/stage2-desktop/check-ktcc-clayer-libs.py) |
| box_lib | 95/95 | [四个独立客户程序](../tests/stage2-desktop/check-ktcc-box-exports.py) |
| console | 20/20 | [键盘、光标、属性与行输入](../tests/stage2-desktop/check-ktcc-clayer-libs.py) |
| dialog、msgbox | 8/8、3/3 | [对话框、回调、取消与版本](../tests/stage2-desktop/check-ktcc-dialog-imports.py) |
| http | 10/10 | [两种链接方式及本地收发](../tests/stage2-desktop/check-ktcc-http.py) |
| network、ini、rasterworks、img | 4/4、10/10、4/4、18/18 | [导出表与调用日志](../tests/stage2-desktop/check-ktcc-sdk-exports.py) |
| mbedTLS | 680/748 | [逐项记录](KTCC-MBEDTLS-EXPORTS.csv)与[客机编译、链接和执行检查](../tests/stage2-desktop/check-ktcc-mbedtls-exports.py) |


### 原版 C 源码直接编译

[源语言与预装入口检查](PORT-LANGUAGES.md)区分 SDK 配方、预装编译产物和手写汇编逻辑。

在本地 FAT32 测试盘上，按 [源码清单](../tools/check-original-c.py) 同时比对原版、本地文件和盘内文件。第 1423 轮覆盖 41 个应用与工具源码项目、253 个 C 文件和 143 个头文件。其中 395 个文件逐字节相同，Weather 只替换了注释中的示例密钥。另行比对 Clink、Obj2Def、TinyPy 和 Weather 所用 JSON 库的许可。此处只统计纳入清单并能在客机编译的源码，尚无全仓库原版 C 项目总数。

[批量编译测试](../tests/stage2-desktop/check-ktcc-recipes.py)用盘内参数文件从 41 个项目编译 55 个独立程序，逐一检查原版 C 依赖。Expat 的两个示例共享一份解析器，MiniZip 和 MiniUnz 共享一个源码目录，TinyCC 的两个目标和 IJG 的五个工具各自共享源码目录。[Clink](../tests/stage2-desktop/check-ktcc-clink.py) 和 [Obj2Def](../tests/stage2-desktop/check-ktcc-obj2def.py) 均从原版 C 在客机重编。[联合测试](../tests/stage2-desktop/check-ktcc-coff-pipeline.py)验证原版工具生成的导出定义可链接原生 64 位模块。两个工具的安装路径均不在原版 243 项固定路径清单中，未增加该项计数。

第 1407 轮增加 [Backy](../tests/stage2-desktop/check-ktcc-backy.py)、[TinyPy](../tests/stage2-desktop/check-ktcc-tinypy.py) 和 [Shell](../tests/stage2-desktop/check-ktcc-shell.py)。新增 55 个原版 C 文件和 11 个头文件，全部与原版逐字节一致。64 位系统调用及数据宽度适配单独维护。三者均在 QEMU 中运行新编译的程序，保留原预装版本。Shell 的原安装路径已有操作记录，Backy 和 TinyPy 不在固定清单内。

第 1408 轮新增[原版 TinyCC 归档工具](../tests/stage2-desktop/check-ktcc-original-libmaker.py)和 [MiniZip 与 MiniUnz](../tests/stage2-desktop/check-ktcc-minizip.py)。这三个程序使用的 6 个 C 文件和 5 个头文件与原版逐字节相同。共享库 [zlib](../tests/stage2-desktop/check-ktcc-zlib.py) 单独统计，15 个 C 文件和 11 个头文件均与原版一致。客机重建的静态库与预装库逐字节一致，共 168,014 字节。

第 1409 轮新增 [Small-C](../tests/stage2-desktop/check-ktcc-scc.py)、[Tiny Impdef](../tests/stage2-desktop/check-ktcc-impdef.py) 和 [UnImg](../tests/stage2-desktop/check-ktcc-unimg.py)，新增 7 个 C 文件和 2 个头文件，均与原版相同。Small-C 的示例、示例头和汇编运行库另验，不计入编译器源码数量。客机和宿主机 fasm2 的 5 组组装结果完全一致。原版示例的 i386 输出尚未运行。

第 1410 轮新增 [AVRA](../tests/stage2-desktop/check-ktcc-avra.py) 和 [UnRTF](../tests/stage2-desktop/check-ktcc-unrtf.py)，共增加 28 个 C 文件和 22 个头文件。两版 AVRA 均能使用 [45 份芯片定义](../tests/stage2-desktop/check-avra-includes.py)中的 31 份，另 14 份被设备表拒绝。[libpng](../tests/stage2-desktop/check-ktcc-libpng.py) 与 zlib 另计，两库合计 30 个 C 文件、20 个头文件。

第 1411 轮新增 [TinyCC 的两个目标](../tests/stage2-desktop/check-ktcc-tinycc.py)、[TTE](../tests/stage2-desktop/check-ktcc-tte.py) 和 [Beat](../tests/stage2-desktop/check-ktcc-beat.py)，合计增加 13 个原版 C 文件和 10 个头文件。另验 `stab.def`、TinyCC 许可证和两份节拍采样。原版 x86-64 编译器通过 [92 个原版用例](../tests/stage2-desktop/check-ktcc-tinycc-suite.py)，第二、三代编译器的 378,168 字节逐字节相同。生成 K64APP01 仍使用预装 KTCC 完成链接。

第 1412 轮新增 [UnZip 6.0](../tests/stage2-desktop/check-ktcc-unzip60.py)、[QR Tool](../tests/stage2-desktop/check-ktcc-qrtool.py) 和 [五个 IJG 工具](../tests/stage2-desktop/check-ktcc-libjpeg.py)，共增加 37 个原版 C 文件和 17 个头文件。另计的 zlib、libpng 和 libjpeg 三个库合计 76 个 C 文件和 31 个头文件。KTCC 数学库新增 `rint`，覆盖四种舍入模式。更新后原版 TinyCC 的第二、三代编译器均为 378,200 字节，逐字节一致。

第 1413 至 1414 轮加入 KPack、Kobra、两个 SDL 示例、Gears、EPEP 和 E80。原版 TinyCC 的 x86-64 自举版可独立链接并执行 K64 程序，已验证 38 份参数文件。预装 KTCC 覆盖全部 42 份。两组数字共享同一批输入，不能相加。新增专项不改变固定路径操作或实机验收分数。

第 1415 轮新增 Clink、SCC、Kobra 和 Gears 的自举编译及运行检查。两条编译路径均通过 42/42，覆盖同一组 35 个项目。编译覆盖率仅针对开发盘中的参数文件。

第 1416 轮新增 [Lua 和 luac](../tests/stage2-desktop/check-ktcc-lua.py)、[FontConv](../tests/stage2-desktop/check-ktcc-fontconv.py) 和 [FunZip](../tests/stage2-desktop/check-ktcc-funzip.py)。预装 KTCC 和客机自举的 TinyCC 同时达到 46/46。新增的 36 个 C 文件和 24 个头文件均与原版逐字节相同。四个程序均已运行，未增加下表的固定路径操作记录。

第 1417 轮新增 [Expat 的两个 XML 工具](../tests/stage2-desktop/check-ktcc-expat.py)，包括 7 个原版 C 文件和 13 个头文件。两套编译器均完成 48/48 份参数文件的编译。两个工具均已运行，固定路径操作计数不变。

[libogg](../tests/stage2-desktop/check-ktcc-libogg.py) 的 2 个 C 文件和 5 个头文件另计。与 zlib、libpng、libjpeg 合计 78 个 C 文件、36 个头文件。两套编译器分别运行原库自测和跨页读写测试。

第 1418 轮加入 [libvorbis 1.3.7](../tests/stage2-desktop/check-ktcc-libvorbis.py) 的 22 个 C 文件、46 个头文件，分为核心、文件解码和编码三个静态库。加上先前单独核对的四个库，共 100 个 C 文件和 82 个头文件。

[Vorbis 五个原版示例](../tests/stage2-desktop/check-ktcc-vorbis-tools.py) 另计为一个源码项目。预装 KTCC 和自举 TinyCC 均编译出 53/53 个程序，五个示例均在客机运行。固定路径验收数不变。

第 1421 轮加入 [OpenJPEG 1.4.0](../tests/stage2-desktop/check-ktcc-openjpeg.py)，原版库编译 17 个 C 文件，另用一个本地 C 时钟适配。24 个头文件和两个停用的原版 C 文件也逐字节核对。连同之前单独计数的库，共 117 个参与编译的原版 C 文件和 106 个头文件。

[OPJLUTS](../tests/stage2-desktop/check-ktcc-opjluts.py) 单独计入工具项目。两套编译器各完成 54/54 份参数文件，并用对方生成的头文件重编 Tier-1 模块。固定路径验收数不变。

第 1423 轮加入 [jbig2dec 0.11](../tests/stage2-desktop/check-ktcc-libjbig2dec.py)，原版库编译 16 个 C 文件，核对 19 个头文件，原版 `memcmp.c` 仅存档。单独计数的库累计编译 133 个原版 C 文件，核对 125 个头文件。

[jbig2dec 命令行](../tests/stage2-desktop/check-ktcc-jbig2dec.py) 使用两个原版 C 文件，计入工具项目。两套编译器各完成 55/55 份参数文件，固定路径验收数不变。

### 固定路径操作验收

固定分母为 [PROGRAM-PATHS.csv](PROGRAM-PATHS.csv) 中的 243 个原版路径。已记录 **107 项**指定操作（44.0%），其中 105 项测试应用，另 2 项从原路径读回引导程序后在 QEMU BIOS 下验证。余下 136 项均已映射。未记录表示下表没有按此口径验收的证据。已有的其他回归测试仍然有效。

| 原版源码目录 | 已核对操作 | 覆盖率 | 未记录 |
| --- | ---: | ---: | ---: |
| develop | 26/26 | 100.0% | 0 |
| fs | 8/8 | 100.0% | 0 |
| emulator | 3/3 | 100.0% | 0 |
| system | 35/35 | 100.0% | 0 |
| network | 3/17 | 17.6% | 14 |
| media | 7/14 | 50.0% | 7 |
| demos | 1/29 | 3.4% | 28 |
| games | 2/52 | 3.8% | 50 |
| cmm | 15/26 | 57.7% | 11 |
| testing | 0/8 | 0.0% | 8 |
| other | 5/23 | 21.7% | 18 |
| hd_load | 2/2 | 100.0% | 0 |
| 合计 | 107/243 | 44.0% | 136 |

| 记录版本 | 通过的本地专项 | 指定操作有记录 | 已映射待核对 | 未映射 | 本批新增记录 |
| --- | ---: | ---: | ---: | ---: | ---: |
| `17897664` | 34 | 69/243 | 172 | 2 | 基准 |
| `228f696f` | 37 | 76/243 | 165 | 2 | 7 |
| `02d0e5d0` | 39 | 81/243 | 160 | 2 | 5 |
| `25a8a9f6` | 42 | 87/243 | 154 | 2 | 6 |
| `7479fd05` | 46 | 94/243 | 147 | 2 | 7 |
| `8c3fc94e` | 48 | 96/243 | 145 | 2 | 2 |
| `d039f984` | 50 | 98/243 | 143 | 2 | 2 |
| `6d30b7f9` | 52 | 100/243 | 141 | 2 | 2 |
| `a5e176a3` | 53 | 103/243 | 138 | 2 | 3 |
| `d72f1e40` | 54 | 105/243 | 136 | 2 | 2 |
| 第 1424 轮 | 55 | 107/243 | 136 | 0 | 2 |

上表按已通过的专项累计。第 1424 轮新增 2 项引导文件测试。

运行 `python3 tools/porting-score.py --remaining --export-paths build/porting-paths.csv` 可导出全部 243 行记录。安装映射取自 CSV，操作记录取自以下明细表。

每个路径只计一次。分类取原版源码目录，例如安装在 EMUL 下的 DGEN_OPEN 属于 `programs/fs/wrap_open`。同一程序需要多个专项时，须全部通过。每项只说明列出的行为，完整行为对照仍待验。

### BIOS 引导程序

[专项测试](../tests/stage2-desktop/check-legacy-loaders.py)使用临时盘和最小测试内核，检查两条原版引导链。原有 64 位 UEFI 启动流程保持不变。

| 路径 | 验证行为 | 结果 |
| --- | --- | --- |
| `/SYS/HD_LOAD/MTLDR/MTLDR` | 从固定入口扫描 MBR 分区，读取 FAT32 上的 KOLIBRI.IMG，装入分片的 FAT12 内核并交接参数 | 通过 |
| `/SYS/HD_LOAD/USB_BOOT/MTLD_F32` | 配套 FAT32 引导扇区查找并运行二级加载器，读取同一测试内核并交接参数 | 通过 |

### 从原版路径运行的开发工具抽验

| 路径 | 验证行为 | 结果 |
| --- | --- | --- |
| `/SYS/DEVELOP/FASM` | 生成 ELF64，输入有错时保留成功产物，另验桌面 --cli 在没有短路径时输出完全相同的对象 | 通过 |
| `/KOLIBRIOS/DEVELOP/UTILS/OBJCONV` | 将该对象转换成 AMD64 COFF 再转回 ELF64，保留可链接符号 | 通过 |
| `/KOLIBRIOS/DEVELOP/TCC/TCC` | C 调用转换后的汇编函数，传入 4,294,967,303，返回 8,589,934,599，编译错误不破坏原程序，另验无短名和带空格的桌面启动路径 | 通过 |
| `/KOLIBRIOS/DEVELOP/C--/C--` | 编译 Base64 工具，核对编码和缺失文件报错。另用原版 SPHINX 输出 B32、MENUET01 和含 i386 重定位的 COFF，检查源文件与头文件保护 | 通过 |
| `/SYS/DEVELOP/H2D2B` | 鼠标双向选择、拖出边界、双击、插入覆盖、剪贴板和键盘输入 | 通过 |
| `/SYS/DEVELOP/COBJ` | 列出原版 dither、4 个 KPCK 库及客机汇编的 libunicode 的导出名称，拒绝损坏的对象 | 通过 |
| `/KOLIBRIOS/DEVELOP/TINYBASIC/TINYBASIC` | 将 BASIC 转成 C 并用客机 KTCC 编译，核对跳转、返回栈、异常和 LANDER 的 20 轮输入 | 通过 |
| `/KOLIBRIOS/DEVELOP/EXAMPLES/CONGET` | 编辑输入行，空行退出 | 通过 |
| `/KOLIBRIOS/DEVELOP/EXAMPLES/TESTCON2` | 核对 256 种 VGA 属性、滚动回看和退出状态 | 通过 |
| `/SYS/DEVELOP/MTDBG` | 打开客机 KTCC 生成的带栈设置和调试符号的程序，定位源码行、数据和 BSS，损坏的 .dbg 回退到 .map | 通过 |
| `/KOLIBRIOS/DEVELOP/KOLDBG` | 核对同一产物的符号与初始数据，另验挂起启动、断点、单步、读取运行中进程的内存和恢复运行 | 通过 |
| `/SYS/DEVELOP/HEED` | 跨行和跨页搜索、相对跳转、逆序选区和剪贴板操作，保存重开并两次逐字节核对 FAT32 文件 | 通过 |
| `/SYS/TINYPAD` | 用 KTCC 编译单个 C 源文件，定位错误、修正并运行，另验跨标签保存、头文件诊断与 KolDbg 加载符号 | 通过 |
| `/SYS/DEVELOP/ENTROPYV` | 区分前缀相同的长路径，检查直方图、缺参及读文件错误，重载失败时保留原结果 | 通过 |
| `/SYS/DEVELOP/CHARSETS` | 鼠标翻页、放大和读键，用 ClipView 核对字符及扫描码的十进制、十六进制四条记录 | 通过 |
| `/SYS/DEVELOP/CEDIT` | 双向移动多行、缩进与反缩进、整组撤销重做、书签跟随，保存 UTF-8 和 CP866 文件并验证容量不足时原文不变 | 通过 |
| `/SYS/DEVELOP/MSTATE` | 居中打开，按下和释放五个 USB 鼠标按钮，核对复合状态、变化掩码及双向滚轮 | 通过 |
| `/SYS/DEVELOP/SCANCODE` | 字节及组合视图、16 条历史、Esc、E0 扩展键、E1 Pause、Ctrl 和 NumLock 状态 | 通过 |
| `/KOLIBRIOS/DEVELOP/EXAMPLES/CIRCLE` | 核对 128×128 全部像素、透明区和按钮边界，普通按键不关闭，点击蓝色按钮后恢复背景 | 通过 |
| `/KOLIBRIOS/DEVELOP/EXAMPLES/THREAD` | 创建 16 个窗口，测试线程上限、独立进程及主窗口关闭后由工作线程继续创建窗口 | 通过 |
| `/KOLIBRIOS/3D/TEST_GLU1` | 核对三色材质、点线面模式、旋转、拖动和缩放复原 | 通过 |
| `/KOLIBRIOS/3D/TEST_GLU2` | 核对三色材质、点线面模式、旋转、拖动和缩放复原 | 通过 |
| `/KOLIBRIOS/3D/TEXTURES1` | 地球贴图、经线、旋转、工具栏与键盘缩放，退出后恢复桌面 | 通过 |
| `/SYS/3D/GEARS` | 三组齿轮着色与动画，暂停、转动相机、缩放、继续及退出 | 通过 |
| `/KOLIBRIOS/3D/INFO3DS/INFO3DS` | 编辑块树、启动独立坐标窗口、修改及平均顶点坐标，保存新文件并逐字节核对两个 3DS 文件 | 通过 |
| `/KOLIBRIOS/3D/INFO3DS/INFO3DS_U` | 切换材质、平滑着色和线框模式，核对预览恢复 | 通过 |

前四项由 [develop-paths](../tests/stage2-desktop/check-develop-paths.py) 在同一台客机中依次运行 10 条命令。另起客机检查桌面 FASM 通过终端重新启动的路径。其余项目见 [h2d2b](../tests/stage2-desktop/check-h2d2b.py)、[cobj-coff](../tests/stage2-desktop/check-cobj-coff.py)、[tinybas](../tests/stage2-desktop/check-tinybas.py)、[console-examples](../tests/stage2-desktop/check-console-examples.py)、[mtdbg-ktcc](../tests/stage2-desktop/check-mtdbg-ktcc.py)、[koldbg](../tests/stage2-desktop/check-koldbg.py)、[heed](../tests/stage2-desktop/check-heed.py)、[tinypad-ktcc](../tests/stage2-desktop/check-tinypad-ktcc.py)、[entropyview-charsets](../tests/stage2-desktop/check-entropyview-charsets.py)、[cedit-path](../tests/stage2-desktop/check-cedit-path.py)、[mstate-scancode](../tests/stage2-desktop/check-mstate-scancode.py)、[circle](../tests/stage2-desktop/check-circle.py)、[thread](../tests/stage2-desktop/check-thread.py) 和 [develop-3d](../tests/stage2-desktop/check-develop-3d.py)。`python3 tools/porting-score.py --remaining` 对照 CSV 核对路径、去重并列出未记录的路径。运行该命令只复算已有记录，不启动客机。

### 文件工具及模拟器的原路径操作

| 路径 | 验证行为 | 结果 |
| --- | --- | --- |
| `/SYS/LOD` | 取消、按多种扩展名过滤、将带空格的文件路径交给 TinyPad 并显示内容 | 通过 |
| `/SYS/FILE MANAGERS/OPENDIAL` | 去掉 FILES.BIN 后分页和排序，返回上级目录恢复选中项，切换文件过滤器 | 通过 |
| `/KOLIBRIOS/UTILS/KFM/KFM` | 复制和移动至子目录，回读文件，检查原目标中的文件未改变 | 通过 |
| `/SYS/FILE MANAGERS/KFAR` | 指定单项和多选目标目录，检查重名时整批停止，核对跨目录移动与副本 | 通过 |
| `/KOLIBRIOS/UTILS/MINIZIP/MINIZIP` | 从终端和 Shell 压缩、追加，独立读取 ZIP 数据并检查相对路径 | 通过 |
| `/KOLIBRIOS/UTILS/MINIZIP/MINIUNZ` | 列表、指定成员解压、保留目录与平铺模式、缺失成员报错 | 通过 |
| `/SYS/UNZ` | 原版文件和目录选择器、F5 解压、拒绝覆盖及从 Shell 使用相对路径 | 通过 |
| `/KOLIBRIOS/EMUL/DGEN/DGEN_OPEN` | 向同目录的模拟器传入带空格的测试文件名，核对程序运行画面 | 通过 |
| `/KOLIBRIOS/EMUL/DGEN/DGEN` | 自编 68000 和 Z80 诊断程序、显示、GST 存取、重置、双手柄及配置持久化 | 通过 |
| `/KOLIBRIOS/EMUL/CHIP8/CHIP8` | 自编指令测试绘图、等待按键、异或擦除和相邻像素显示 | 通过 |
| `/KOLIBRIOS/EMUL/E80/E80` | 48K ROM、Z80 快照、按键按下和释放、无效栈、保存及恢复 | 通过 |

文件和模拟器专项为 [LOD](../tests/stage2-desktop/check-lod.py)、[文件管理器](../tests/stage2-desktop/check-managers-paths.py)、[压缩工具](../tests/stage2-desktop/check-archive-paths.py) 和 [模拟器](../tests/stage2-desktop/check-emulator-paths.py)。测试盘移除了对应程序的短路径别名。KFM 和 KFar 本轮支持已有目标目录，缺少的目录仍需先创建。

### 系统程序的原路径操作

| 路径 | 验证行为 | 结果 |
| --- | --- | --- |
| `/SYS/SHELL` | 从脚本所在目录调用原路径 TCC，编译和运行两份程序，核对错误后继续执行、C 脚本及配置文件优先级 | 通过 |
| `/SYS/TERMINAL` | 无参数打开串口设置，显式进入交互 Shell 或运行已编译的程序，回读磁盘输出 | 通过 |
| `/SYS/DEVELOP/BOARD` | 原版内核日志前缀、分段写入、单实例、长路径导出，F2 打开 CEdit | 通过 |
| `/SYS/DEVELOP/DBGBOARD` | 切换用户和内核视图，检查折行颜色、阻止重复实例，逐字节核对追加日志 | 通过 |
| `/SYS/RUN` | 从 SYS 启动带空格的程序，识别引号后紧接的参数，查找旧短路径、浏览、取消和报错 | 通过 |
| `/SYS/DOCPACK` | 打开内置手册与离线 FASM 手册，逐字节比对 CEdit 另存结果，验证 Quark 512 KiB 边界和超限拒绝 | 通过 |
| `/SYS/CROPFLAT` | 实测逻辑与物理裁切、重复参数、单轴更改、非法尺寸和自动恢复全屏 | 通过 |
| `/SYS/@OPEN` | 从独立工作目录启动原版配置指定的编辑器，改写并回读 C 和汇编源码，强制打开选择器 | 通过 |
| `/SYS/SEARCHAP` | 使用带空格的长目录绑定 /kolibrios，保留独立 /k 目标，检查 Board 诊断 | 通过 |
| `/SYS/LAUNCHER` | 按原路径读取自动启动列表，核对空白、注释、引号、长参数、等待与错误项后继续执行 | 通过 |
| `/SYS/LOADDRV` | 从启动列表载入真实服务，验证 IOCTL 结果、参数内容、重复句柄、卸载再加载和错误诊断 | 通过 |
| `/SYS/CPU` | 核对进程负载、64 位周期、私有内存、线程表、过滤、终止、默认启动、运行程序及 END 确认后重启 | 通过 |
| `/SYS/TINFO` | 右键检查工作线程的 TID、优先级、事件和完整地址，复用槽位后仍能识别原线程已退出 | 通过 |
| `/SYS/MAGNIFY` | 逐像素核对鼠标下的 40×30 采样、冻结与恢复、边界及卷起行为 | 通过 |
| `/SYS/MOUSEMUL` | 验证重复调用、NumLock、八向移动、按住释放、动态步长和 MouseCfg 停用 | 通过 |
| `/SYS/CALENDAR` | 核对月份列表、焦点切换、星期、客机时钟和闰日选择 | 通过 |
| `/SYS/COLRDIAL` | 用原版 68 字节共享区读取线程槽、位置、选色历史、小键盘确认和标题栏取消结果 | 通过 |
| `/SYS/MYKEY` | 按原路径读取 INI，新增、编辑、取消、导出及重载，退出后使用全局快捷键带参数启动程序 | 通过 |
| `/SYS/ZKEY` | 独立接收程序核对 Shift、Caps、扩展键、德语和俄语布局、SCAN 只发扫描码及 ASCII 恢复文本 | 通过 |
| `/SYS/APM` | 核对电池剩余秒数、SATA 和 IDE 序列号、容量、取消及分别待机和唤醒的指令序列 | 通过 |
| `/SYS/END` | 取消关机、切换并保存自动保存选项、保存失败拦截重启、关闭选项后重启 | 通过 |
| `/SYS/RDSAVE` | 按配置选择外部文件，后台保存 2880 个扇区，关机后逐字节核对 | 通过 |
| `/SYS/ESKIN` | 通过启动器读取原版 SYSTEM.INI，加载 KPCK 皮肤和 KIV 壁纸，冷启动后核对样式 | 通过 |
| `/SYS/SKINCFG` | 拒绝过短 DTP，应用和导出配色，编辑后核对 SKN 和 INI，独立测试无皮肤模式 | 通过 |
| `/SYS/GMON` | 读取可用内存、TSC 频率，持续压测、再次点击停止，检查单次 8192 批验证和运行中退出 | 通过 |
| `/SYS/HDD_INFO` | 使用 OPENDIAL 和 UTF-8 长路径分别读写 IDENTIFY、SMART 报告，核对校验错误、取消和保存失败 | 通过 |
| `/SYS/SETUP` | 保存 64 KiB 原版配置，冷启动恢复，BOOT 重新应用速度、加速度及双击延时，拒绝超限文件 | 通过 |
| `/SYS/@SS` | 运行中重新加载空闲计时，满一分钟启动原路径 Spiral，检查画面变化、鼠标唤醒和无配置退出 | 通过 |
| `/SYS/@TASKBAR` | 通过启动项从禁用状态重载上下停靠的原版配置，核对工作区、菜单按钮和保留的 KTB1 | 通过 |
| `/SYS/@MENU` | 读取原版 MENU.DAT，菜单键开关、子菜单、缺少程序后重试、启动带空格的相对路径及转交 @OPEN | 通过 |
| `/SYS/@ICON` | 单实例常驻，接收含 4095 字节参数的快捷方式，拒绝重复和无效数据，检查点击和冷启动恢复 | 通过 |
| `/SYS/@DOCKY` | 从超过 64 KiB 的配置导入 16 项，检查参数传递和单独停用时保留快捷方式 | 通过 |
| `/SYS/@NOTIFY` | 检查常驻帮助、分散的图标和标题标记、多行文字、进度条与关闭 | 通过 |
| `/SYS/@RESHARE` | 启动发布者及查看器，另一进程读取原版 36 字节元数据和四个图集，验证同址、只读和引用计数 | 通过 |
| `/KOLIBRIOS/UTILS/AMDTEMP` | 使用模拟服务检查指定传感器、节点切换、负温度、自动保存和 OPENDIAL 手工保存结果一致 | 通过 |

[任务栏与菜单](../tests/stage2-desktop/check-panel-menu-paths.py)、[桌面快捷方式和停靠栏](../tests/stage2-desktop/check-desktop-launchers-paths.py)及[通知、共享资源和温度工具](../tests/stage2-desktop/check-service-tools-paths.py)从原版安装路径启动。系统目录的 35 项均有专项记录，仍需核对各程序的其他行为。

[Shell 与 Terminal](../tests/stage2-desktop/check-shell-paths.py) 移除 SHELL.BIN、TERM.BIN 和 TCC.BIN，分别核对返回值 37、38、1 和 39。[Board 与 DbgBoard](../tests/stage2-desktop/check-board-paths.py) 使用 LOGGROUPS 和跨批次写入探针。[RunOD](../tests/stage2-desktop/check-runod.py) 去掉 RUNOD.BIN，还验证旧安装仅保留 FILES.BIN 时的选择器回退。[文档和裁切](../tests/stage2-desktop/check-doc-tools-paths.py) 核对文件内容与实际显示边界。[程序关联](../tests/stage2-desktop/check-open-paths.py) 使用原版 assoc.ini 和独立工作目录。[启动及驱动](../tests/stage2-desktop/check-startup-paths.py) 记录加载服务句柄和实际应答。[进程及线程](../tests/stage2-desktop/check-task-tools-paths.py) 通过独立负载核对线程生存期和重新启动。[指针工具](../tests/stage2-desktop/check-pointer-tools-paths.py) 逐像素核对放大结果并注入 USB 数字小键盘输入。[日历和颜色对话框](../tests/stage2-desktop/check-calendar-color-paths.py) 测试原路径和共享区。[快捷键和虚拟键盘](../tests/stage2-desktop/check-key-tools-paths.py) 通过独立程序记录收到的参数和按键。[电源和 RAM 盘](../tests/stage2-desktop/check-power-tools-paths.py) 核对保存结果及失败时的关机保护。[皮肤和配色](../tests/stage2-desktop/check-skin-tools-paths.py) 使用三次启动核对应用、持久化及独立配色。[监控和磁盘诊断](../tests/stage2-desktop/check-monitor-tools-paths.py) 核对持续运行和报告回读。[设置和屏保](../tests/stage2-desktop/check-setup-tools-paths.py) 运行完整的空闲周期。

### C、C-- 和媒体程序

| 路径 | 验证行为 | 结果 |
| --- | --- | --- |
| `/SYS/MOUSECFG` | 调整双击延时，确认原版 SYSTEM.INI 从 64 更新至 72，后续程序仍保留该值 | 通过 |
| `/KOLIBRIOS/UTILS/APPEARANCE` | 加载原版屏保超时，拖动滑块保存为一分钟，冷启动复核 | 通过 |
| `/SYS/MEDIA/KIV` | 命令行指定平铺，独立核对壁纸像素和重新启动所需的程序及参数 | 通过 |
| `/SYS/FILE MANAGERS/EOLITE` | 使用带空格的原路径启动，F10 切换大图标与字号，核对 APP.INI 和重启后状态 | 通过 |
| `/SYS/DEVELOP/DIFF` | 比对 CRLF 和 LF 文件，检查第 10001 行差异，重读失败保留两侧结果，成功后刷新 | 通过 |
| `/SYS/DEVELOP/CLIPVIEW` | Ctrl+C 恢复历史条目并保留格式和编码，测试原始数据和从原路径调用 HEED、TINYPAD、CEDIT | 通过 |
| `/SYS/APP_PLUS` | 等待 SEARCHAP 延迟挂载，检查无附加卷时的提示和继续打开选项 | 通过 |
| `/SYS/SYSPANEL` | 读取原版配置，通过 /k 启动带空格和逗号参数的外部程序，使用相对路径启动 BARSCFG | 通过 |
| `/SYS/BARSCFG` | 调整任务栏和 Docky，核对原版 INI、F5 重载、快捷方式保留和只读保护 | 通过 |
| `/SYS/DEVELOP/MENU` | 用 LMENU 传递参数并回写选项，检查键盘、鼠标、取消、短映射和原版客户端 | 通过 |
| `/KOLIBRIOS/UTILS/NOTES` | 打开带空格路径，移动条目并保留 CRLF 和 CP866 内容，两窗口写冲突后 F5 重读 | 通过 |
| `/SYS/FILE MANAGERS/KFM2` | 从指定目录启动搜索，回到原窗格选中首屏以外的文件并改名，用剪贴板复制后核对 FAT32 内容 | 通过 |
| `/SYS/SEARCH` | 按指定路径递归搜索，排除目录外同名项，从结果打开 KFM2 或 Eolite 并定位文件 | 通过 |
| `/SYS/SCRSHOOT` | DIRECT 跳过已有文件，反向选择两角，裁剪保存 BMP，Ctrl+C 复制，F6 恢复整图后逐字节核对 | 通过 |
| `/SYS/EASYSHOT` | 隐藏窗口后分别复制和保存 PNG，用 ClipView 读取两种截图的顺序、类型和字节数 | 通过 |
| `/KOLIBRIOS/MEDIA/IMG_TRANSFORM` | 读取由客机编译的 PNG 示例生成的图片，设置四个控制点并导出，逐一核对 32,768 个像素 | 通过 |
| `/KOLIBRIOS/MEDIA/ZSEA/ZSEA` | 从原路径打开导出图片，核对尺寸、原大预览的全部像素、放大及还原 | 通过 |
| `/SYS/MEDIA/ANIMAGE` | 从历史剪贴板读取图片，裁剪、撤销和重做，导出 PNG 后逐像素比对 | 通过 |
| `/SYS/MEDIA/ICONEDIT` | 平移大图、裁剪选区、跨程序粘贴，核对 BMP 与 PNG | 通过 |
| `/SYS/MEDIA/PIXIE` | 从 APP.INI 恢复紧凑窗口，切歌并检查 AC97snd 输出和配置 | 通过 |
| `/SYS/MEDIA/PALITRA` | 屏幕取色到第二槽，保存背景设置并通过 ESkin 重放 | 通过 |
| `/SYS/MEDIA/FILLSCR` | 431 字节参数绘制 6×6 色块，验证所有 36 格的颜色 | 通过 |
| `/KOLIBRIOS/UTILS/PASSWORDGEN` | KTCC 直接编译原版 C，与安装版分别选取字符集和生成，安装版编辑后经 ClipView 核对 | 通过 |
| `/KOLIBRIOS/UTILS/GRAPH` | KTCC 编译 3 个原版 C 文件，直接及分步链接，两种产物和安装版各采样两条曲线共 54 点 | 通过 |
| `/KOLIBRIOS/UTILS/MAN2HTML` | 从原路径转换手册，核对原版 4 个 C 文件在客机编译后的 HTML 正文和索引，另验引用、输入保护和 WebView 预览 | 通过 |
| `/KOLIBRIOS/UTILS/THASHVIEW` | 从原路径及客机重编版读取同一二进制文件，核对三种校验值、打开文件对话框、双向剪贴板和匹配结果 | 通过 |
| `/KOLIBRIOS/UTILS/WEATHER` | 原路径及客机重编版从隔离的本地服务读取相同样本，核对气压、湿度、风速、图标和手动刷新，另验无配置提示 | 通过 |
| `/KOLIBRIOS/DEMOS/KMATRIX` | 原路径启动检查版本、全屏调色及退出，KTCC 重编原版 main.c，验证速度诊断、80×25 模式和鼠标唤醒 | 通过 |

第 1402 轮新增[图像编辑](../tests/stage2-desktop/check-image-editor-paths.py)、[取色、背景和音乐播放器](../tests/stage2-desktop/check-color-media-paths.py)、[PasswordGen](../tests/stage2-desktop/check-passwordgen-paths.py) 和 [Graph](../tests/stage2-desktop/check-graph-paths.py)。两个 C 程序共 4 个 C 文件、2 个头文件，测试逐个核对原版文件摘要。`/SYS/GRAPH` 对应另一个 C++ 版本，独立计数。

第 1401 轮复验脚本覆盖[菜单与笔记](../tests/stage2-desktop/check-editing-paths.py)、[文件管理与搜索](../tests/stage2-desktop/check-cmm-files-paths.py)和[截图工具](../tests/stage2-desktop/check-capture-paths.py)。

[比对和剪贴板](../tests/stage2-desktop/check-developer-extras-paths.py)与[面板工具](../tests/stage2-desktop/check-panel-extras-paths.py)分别验证 DIFF、CLIPVIEW、APP_PLUS、SYSPANEL 和 BARSCFG。

[联合测试](../tests/stage2-desktop/check-preferences-paths.py)移除四个程序的短别名，在同一卷放置不同内容的两份 SYSTEM.INI。原版配置的前缀超过 16 KiB。核对修改保留注释、无关节以及备用配置的原始内容。

### 原版 C 游戏

| 路径 | 验证行为 | 结果 |
| --- | --- | --- |
| `/KOLIBRIOS/GAMES/2048` | 原版路径和客机 KTCC 版依次读取同一存档，验证合并、分数、最高分、重开与回读 | 通过 |
| `/SYS/GAMES/FLPYBIRD` | KTCC 原样编译并逐字节比对预装版，从原路径启动，检验两档速度、穿管得分、碰撞和重开 | 通过 |

FoxHunt 也通过了客机编译、胜负、重开和退出测试。原版固定路径表未收录该程序，因此分母和分子均不计它。[源码核查与复验方法](TESTING.md#原版-c-游戏在-64-位系统内编译)列出五个应用的适配范围。

### 有线网络程序的原路径操作

[有线网络测试](../tests/stage2-desktop/check-network-paths.py)在 QEMU e1000e 上加载 NEC8 配置，在启动网络程序前检查 DHCP 租约。测试盘不提供这三个程序的备用路径。真机自动获取地址仍需单独确认。

| 路径 | 验证行为 | 结果 |
| --- | --- | --- |
| `/SYS/NETWORK/NETSTAT` | 核对 MAC、IP、掩码、网关、DNS 和 MTU，从配置按钮进入 NETCFG | 通过 |
| `/SYS/NETWORK/NETCFG` | 按 F4 重新获取 DHCP 租约，确认后返回 | 通过 |
| `/SYS/NETWORK/@ZEROCONF` | 检查连接通知和 reload 后的新 DHCP 交换，stop 后断网不再发出通知 | 通过 |

### 在同一版内核上复验原路径

完成开发构建后，可运行 `python3 tools/check-develop-workflows.py --group all --bin-dir build/fasm2 --jobs 2`。默认从同级 `kolibrios` 仓库读取原版参考文件。指定其他目录时，将 `K64_KTCC_REFERENCE` 指向相同目录结构中的 `programs/develop/ktcc`，保留 `data/common` 下的对象和原版 libunicode 源码。测试不需要制作真机镜像。

脚本核对 CSV 中选定的源码目录，分别保存日志。默认只跑开发工具的 15 个专项。`--group files-emulators` 跑 4 个专项，`--group system` 跑 17 个专项，`--group preferences` 跑 1 个联合专项，`--group extras` 跑 2 个专项，`--group utilities` 跑 3 个专项，`--group media-c` 跑 5 个专项，`--group games-c` 跑 2 个专项，`--group tools-c` 跑 4 个专项，`--group network` 跑 1 个专项，`--group all` 跑全部 54 个专项。一个专项涉及多个路径时，只在整个专项通过后才计入。KolDbg 的两个专项都必须通过。任一专项失败即返回非零状态并列出该轮无法确认的路径。运行结果不会自动改写文档或给 v1 的应用组加分。

## 逐项验收记录

| 组别 | 验收项 | 状态 | CI 检查名或手工证据 |
| --- | --- | --- | --- |
| 系统 | UEFI 启动和桌面初始化 | 通过 | boot-contract desktop |
| 系统 | 4 GiB 以上分配和图形上传 | 通过 | highmem gears-4k-high |
| 系统 | 多核调度、线程与互斥 | 通过 | smp native-smp-parallel-4 mutex-four |
| 系统 | 进程保护和通信 | 通过 | protection ipc |
| 系统 | FAT32、长路径、目录复制 | 通过 | stage2-fs fat32_model long-paths native-directory-copy |
| 系统 | NTFS 文件复制、改名和删除 | 通过 | ntfs-copy ntfs-rename ntfs-delete |
| 系统 | DHCP 续租和 TCP 双向连接 | 通过 | dhcp-boot dhcp-renew tcp-active tcp-listen |
| 系统 | 窗口层次、重绘和任务栏 | 失败 | window-control window-shape refresh-screen taskbar-tray |
| 系统 | 130 个 ksys 入口逐项对照正常与错误返回 | 待验 | 手工，130/130 同名且有 C 测试引用，缺逐项行为对照表 |
| 系统 | 中断分发和定时器 | 通过 | stage2-irq irq-pending pit-latency |
| 驱动 | USB 2.0 存储及热插拔 | 通过 | ehci-storage ehci-hotplug |
| 驱动 | USB 3.x、双主控与键鼠 | 通过 | usb-superspeed usb-dual-hosts usb-keyboards usb-pointers |
| 驱动 | AHCI 热插拔与 NVMe 恢复 | 通过 | ahci-hotplug nvme-recovery |
| 驱动 | Intel 和 Realtek 有线收发 | 通过 | intel-i219 rtl8168 rtl8169 |
| 驱动 | HDA 和 AC97 播放与采集 | 通过 | hda hda-capture ac97snd ac97-capture |
| 驱动 | Coffee Lake 显示与 DP 音频寄存器模拟 | 通过 | intel-cfl vmode-dp |
| 驱动 | USB 串口和 UART | 通过 | serial-usb serial-uart |
| 驱动 | 设备清单、驱动装载和服务调用 | 通过 | driver-inventory drvinst driver-services |
| 驱动 | 原版范围内的硬件型号逐项初始化和读写核对 | 待验 | 手工，见 DRIVER-COMPATIBILITY.md，排除 Wi-Fi 和 PS/2 |
| 驱动 | NEC8 各型号的固件、核显、网卡、声卡组合验证 | 待验 | 手工，缺跨机型记录 |
| 工具链 | fasm 汇编和命令行 | 通过 | native-fasm fasm-cli |
| 工具链 | KTCC 自举与原版 TinyCC 样例 | 通过 | ktcc-bootstrap ktcc-upstream ktcc-tcctest |
| 工具链 | libtcc 嵌入、共享模块和链接 | 通过 | ktcc-libtcc ktcc-shared ktcc-linker |
| 工具链 | KTCC 图形与声音库 | 通过 | ktcc-blitter ktcc-libimg ktcc-sound-hda |
| 工具链 | XD Pascal 原生与交叉编译 | 通过 | xdpk-native xdpk-cross |
| 工具链 | C-- 语言与源码编译 | 通过 | cmm-language cmm-source |
| 工具链 | 归档、COFF 和 ELF 对象转换 | 通过 | ar-coff objcopy-coff objcopy-elf32 clink-i386 |
| 工具链 | BCC 库和实例 | 通过 | bcc-lib bcc-examples |
| 工具链 | 原版 SDK 各库导出接口逐项运行核对 | 待验 | 手工，地址解析不覆盖调用行为 |
| 工具链 | 紧凑布局下的 libc 文件流 | 通过 | ktcc-file-storage |
| 应用 | 文件管理器、批量操作和压缩包 | 通过 | files-nav kfm kfar-zip-ui |
| 应用 | 终端中文和文本编辑 | 通过 | terminal-cjk tinypad-clipboard tinypad-scroll |
| 应用 | 图片浏览和背景设置 | 通过 | jpegview kiv-wallpaper zsea-bmp |
| 应用 | 音频解码和视频播放 | 通过 | flac vorbis fplay-avc |
| 应用 | 网页与 FTP 服务 | 通过 | webview ftpd |
| 应用 | 桌面外观、图标和快捷键 | 通过 | appearance icon-drag classic-hotkeys |
| 应用 | 成组游戏交互抽验 | 通过 | tanks-rforces-fara lasertank-bomber stock-games |
| 应用 | 原版固定路径逐项启动及主要操作 | 待验 | 手工，243/243 路径匹配，107/243 有指定操作记录 |
| 应用 | 原版非固定安装目标逐项核对 | 待验 | 手工，简单 FASM 规则还有 8 个名称未匹配 |
| 应用 | 原版配置、文件格式与跨程序调用逐项比对 | 待验 | 手工，缺完整行为矩阵 |
| NEC8 | 真机经 Ventoy 进入桌面 | 通过 | 手工，用户反馈已启动并提供桌面照片 |
| NEC8 | VMODE 可切换至 4K | 通过 | 手工，用户反馈切换成功 |
| NEC8 | 有线网卡手动获取地址 | 通过 | 手工，用户反馈点击 DHCP 后可获取地址 |
| NEC8 | 启动后自动获取地址 | 失败 | 手工，最近真机启动未自动获取地址，默认 DHCP 修订待复测 |
| NEC8 | USB 2.0 和 3.0 各端口键鼠及重插 | 待验 | 手工，缺逐端口记录 |
| NEC8 | 4K 全屏无黑边且任务栏可见 | 失败 | 手工，默认 4K 下底部任务栏和指针不可见，边缘修订待复测 |
| NEC8 | 4K60 拖动帧间隔 P95 ≤ 18.67 ms，采样到提交 P95 ≤ 33.33 ms | 待验 | 手工，已反馈体验改善，缺实机帧间隔和延迟数据 |
| NEC8 | DP 左右声道播放 | 失败 | 手工，VMODE F8 最近报 playback failed，播放修订待复测 |
| NEC8 | 本机模拟音频输出 | 待验 | 手工，缺独立播放记录 |
| NEC8 | 4K 中英文文字平滑且清晰 | 待验 | 手工，曾反馈锯齿，缺新版实机反馈 |

运行 `python3 tools/porting-score.py --remaining` 复算并列出尚未通过的项目。用 `--logs` 指向同一轮 GitHub Actions 日志 ZIP 或其解压目录可重算自动项。工具核对 15 个分组的检出版本和日志结尾，输出分组统计和失败检查。另加 `--compare-logs 上轮.zip` 会列出新增、恢复、转失败和消失的检查。核实差异后再更新表中状态、链接与统计。实机项只依据真机记录更新。[验收范围](PORTING-32TO64.md#11-复刻验收范围)和[显示计时定义](DISPLAY-PERFORMANCE.md)。


### 导出可核查的明细

运行 `python3 -B tools/porting-score.py --remaining --export-paths build/porting-paths.csv --export-checks build/porting-checks.csv`。第一份 CSV 包含 243 个原版目标的安装位置、指定操作和对应脚本。第二份 CSV 包含 50 项验收结果和证据。加上 `--logs` 和完整的 Actions 日志 ZIP 时，自动验收行附带提交版本、失败及缺失的检查。手工行沿用最近记录。CI 的 `porting-score` 检查核对分组总数、逐项清单与复验脚本的对应关系。运行具体脚本的结果另计。

保留前一轮导出的路径 CSV 后，运行 `python3 -B tools/porting-score.py --compare-paths build/previous-paths.csv --export-paths build/porting-paths.csv`。程序会先确认两轮的原版路径集合完全一致，再列出新增、移除、净变化和覆盖率的百分点变化。这里统计每条路径是否已有指定操作记录，同一路径增加更多操作时不重复计数。

提供完整日志时，路径 CSV 还列出对应 CI 检查名、同名专项结果和版本。每个路径关联的检查全部成功才记为通过，任一失败记为失败，其余按缺检查或无专项区分。旧提交中的同名脚本可能覆盖不同操作，因此这列只用于追查对应版本的回归情况，不更改本地操作记录或 50 项验收得分。
