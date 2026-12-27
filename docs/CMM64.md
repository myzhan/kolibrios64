# 从 Kolibri C-- 源码生成原生 64 位程序

`tools/cmm64.py` 在宿主机处理 Kolibri C-- 的一部分语法，用 Clang 生成 x86-64 指令，再由项目的 fasm2 组装为 `K64APP01`。当前可直接编译原版窗口模板、窗口绘图、定时器、数组和集合示例，也可复用单独的函数或库。系统内也能通过 `cmm` 编译部分 C-- 源码，它与 `tcc` 共用 x86-64 后端。

## 在系统内生成并运行窗体

在“运行”里输入 `kol_f_edit`，放置控件后按 F2 保存默认项目 `/FORM.CED`。F5 预览 C-- 源码，F6 导出 `/FORM.C`，F7 打开编辑器。在“运行”中依次执行 `cmm -o /test.bin /form.c` 和 `/test.bin`。生成器提供按钮回调的函数框架，需自行填写事件逻辑。旧项目里嵌入的 32 位汇编仅随 CED 记录保留。

## 编译与运行

在 kolibrios64 根目录执行。默认使用相邻的 fasm2 和 macOS 引导程序。其他环境可通过 `FASM2_DIR`、`FASMG`、`CLANG` 指定工具。

```sh
python3 -B tools/cmm64.py user/cmm_timers/timers.c -o /tmp/timers.bin
python3 -B tools/cmm64.py tests/stage2-desktop/cmm/template.c -o /tmp/blank.bin
```

常规构建包含 timers、array、collections、window、menutest、console、math、rgb 和 info 九个示例。在桌面“运行”输入 `timers`，窗口从 Start! 开始每秒更新一次，计数到 10 时取消回调。程序和源码也装在 `/KOLIBRIOS/DEVELOP/C--/EXAMPLES/`。修改定时器或运行库后用以下命令更新常规构建使用的汇编文件。

```sh
python3 -B tools/cmm64.py user/cmm_timers/timers.c --emit asm -o user/cmm_timers/core.inc
```

`--emit asm` 产出供 fasm2 包含的代码段。入口和系统调用包装见 `user/common/cmm64.inc`。常规构建使用仓库内已生成的代码。新增应用可参照 `user/cmm_timers/cmm_timers.asm`，并加入构建脚本和桌面清单。

### 批量生成与清点

```sh
python3 -B tools/gen-cmm-apps.py --list
python3 -B tools/gen-cmm-apps.py --assemble search tmpdisk pipet
python3 -B tools/gen-cmm-apps.py --all --assemble -j 4
python3 -B tools/gen-cmm-apps.py --inventory build/cmm-apps-reference --programs ../kolibrios/programs
```

前两条分别列出本地入口、重新生成指定应用。第三条并行处理全部目标。`--assemble` 会用项目 fasm2 组装各自的入口，成功后才替换该应用的生成文件。临时二进制随编译结束清理，不更新磁盘镜像。只生成汇编时可省略此选项。部分应用有独立的系统调用或资源绑定，需从应用自己的 `.asm` 入口组装。Dicty 的生成器还会引入共享词典、Marat 语音和窗口缩放代码。

最后一条命令接受原版 `cmm_apps` 检出目录，读取各子目录 `Tupfile.lua` 中的程序入口，展开 `examples` 和 `misc` 的通配符。它只核对本地源文件、汇编入口和生成文件是否存在。实验程序另行统计。库及其他 KolibriOS 仓库不在分母内。若清理过 build 目录，也可传入另一个本地检出路径。常规构建不依赖该目录。

带上 `--programs` 时还会读取 `programs/games` 中单独使用 C-- 编译的 Tup 规则，包括 `.c--` 后缀的 FindNumbers 和 Mine。目前 `cmm_apps` 有 45 个入口，游戏目录另有 Clicks、FindNumbers、Flood-it 和 Mine 四个。这 49 个入口均有本地构建目标。另有六个实验入口和独立的 DLCMM，合计 56 个本地目标。入口统计只表示有对应构建目标，部分程序仍调用原生 C 或汇编后端。

Eolite 和 KFM2 通过各自的 `generate.py` 把 C-- 入口、共享模块和原生文件管理后端编译为同一单元。`user/eolite/` 下的 `events.cmm`、`commands.cmm` 处理事件和命令，`selection.cmm` 处理 Ctrl 和 Shift 选择，`pane-input.cmm` 负责上级目录菜单与面板点击，`worker-launch.cmm` 启动和跟踪后台文件操作。两个版本的 `settings.cmm` 分别维护 APP.INI 和 KFM2.CFG。

两个文件管理器都用 Eolite 子进程执行后台操作。单栏目录下的 `worker.cmm` 校验启动参数和剪贴板版本，`progress.cmm` 显示进度，`conflict.cmm` 处理同名选择，`merge.cmm` 遍历合并目录。`properties.cmm` 管理属性的三态选择和写入。文件列表格式校验、分块读写和目录扫描由共享的原生后端提供。

单栏的路径导航、历史、菜单和鼠标事件在 `user/eolite/navigation.cmm`。F10 设置页的绘制、按键、鼠标、字号和行高联动及默认路径校验都在 `options.cmm`。`settings.cmm` 读取系统字体选项，保存 APP.INI 里的 Eolite 设置和窗口位置。两个版本用 Ctrl+F 启动 Search，把当前目录作为 `--root ` 之后的完整参数传入。普通参数仍作为查询词。改动共享事件或命令后用 `python3 -B tools/gen-cmm-apps.py --assemble eolite kfm2` 同步更新两份输出。

两个版本各自的 `view.cmm` 负责主窗口绘制，共用 `user/eolite/panel.cmm` 里的路径缩写、文件图标和上级目录菜单。KFM2 浅色主题的 F1 至 F10 按钮沿用原版的蓝色编号和绿色操作区，深色主题使用系统按钮颜色。单栏的中键手势和空闲刷新在 `navigation.cmm`，文件属性在 `property-dialog.cmm`。在 Eolite 按 F1，再按 C 或点击复制按钮可复制完整路径。若有标记项，复制所在文件夹路径。

### 独立实验程序

原版 `experimental` 中有六个已知的独立编译脚本入口。六个入口均有本地目标，其中 KERNEL 只验证未实现调用的返回值。可在桌面“运行”中使用以下命令，源代码随盘放在 `/KOLIBRIOS/DEVELOP/C--/EXPERIMENTAL`。

- `brainfuck` 进入交互解释器，输入空行退出。也可在命令后加文件路径。使用居中的 30000 字节纸带，执行前匹配括号。Esc 可以中止正在运算的循环。
- `lisp` 支持文件和交互输入，空行退出。试试 `setq x 7` 和 `+ x 5`。保留原版 TEST、SLEEP、PRINT、INPUT、SETQ、DEFVAR、加减及比较。原版 STDCALL 直接使用 int 0x40，本版本未接入该接口。文件上限 32 KiB，嵌套上限 64 层。
- `armdemo` 在本地字节数组中演示 ARM 的相对地址加载和寄存器移位，输出 R1 和 R2。只支持部分无条件指令，不能装载 ARM 应用。
- `allocdemo` 重复分配、扩容和释放，检查内容及空闲块复用。按 Esc 停止。

- `kernprobe` 对应 KERNEL 样例。原版内核的 81 号表项指向 `undefined_syscall`。64 位程序不传入代码地址，只在收到 `CPU_ENOTSUP`（-6）时以 0 退出。可在 Shell 输入 `run /programs/kernprobe.bin` 查看退出码。
- `liza /MAIL0001.EML` 打开本地邮件。也可以在文件管理器里直接打开 EML 文件。

### Liza 收信

运行 `liza` 打开登录页。默认连接邮箱域名前加 `pop.` 的主机，端口 110，用户名取 @ 前面的部分。点 Settings，按空格关闭自动配置，填入主机和端口后按 Enter 应用。**目前只支持明文 POP3，请仅在可信测试网络使用测试账号。** 密码不会写入配置文件。995 端口和 pop.gmail.com 会在发送凭据前拒绝连接。

连接后自动读取第一封邮件。拖动分隔条可将列表高度调为 4 到 12 行。邮件列表和正文有各自的滚动条，滚轮作用于指针所在区域。上下方向键切换邮件，PgUp 和 PgDn 翻页，F5 刷新。F2 将原文保存为根目录下首个空闲的 `MAILnnnn.EML` 并用 TinyPad 打开。Esc 返回登录页，再按一次退出。每个邮箱最多 2048 封，单封小于 2 MiB。正文预览最多 65535 字节，支持 UTF-8 纯文本、Base64 和 quoted-printable。多段邮件选取非附件的纯文本部分，暂不渲染 HTML、提取附件或转换旧字符集。

### 应用入口

`taskbar /status` 从 `/SYS/SETTINGS/APPICONS.INI` 读取原版固定项和图标。超过五项时可翻页，F5 重载设置。`[taskbar]` 的 `attachement` 沿用原版拼写，0 到 3 分别对应下、左、上、右，只影响状态窗口的排列。常驻桌面任务栏继续使用 `TASKBAR.INI`。

WebView 的 `tabs.cmm` 负责标签宽度、选中项和关闭时的缓冲区复用。`cookies.cmm` 只在直连时保存会话 Cookie，区分主机和端口。空值及有效的非正 Max-Age 删除相应记录，不处理持久化或正数到期时间。

- `webview` 的事件、菜单、地址栏、搜索和查找在 `user/webview/webview.cmm` 中。排版、图像、网络和表单后端通过 `bindings.cmm` 和 `bindings.inc` 接入。
- `syspanel` 处理系统面板、游戏中心和 APP+。`taskbar` 无参时重读配置，`taskbar /status` 查看任务栏状态和窗口，F5 重载配置，Esc 退出。桌面仍负责绘制系统栏。
- `nextinst` 安装 KolibriNext 桌面主题。确认后会覆盖图标、Docky 和 APP+ 配置，移动任务栏并设置壁纸。各文件独立提交，安装前请备份自定义设置。
- `acpiinst` 也可从 DrvInst 的 ACPI/APIC 项启动。它将内核已解析的 PCI 中断路由导出到 `/SYS/DRIVERS/DEVICES.DAT`。没有可用路由时保留旧文件。
- `osupdate` 从 GitHub Release 下载 `KolibriOS64.img` 和对应的 `.sha256`。选择有足够空间的可写目录，校验通过后才把临时文件改为正式文件名。已有文件时可用 Check local。HTTPS 依赖 WebView 代理。同源校验只能发现内容不一致，启动前应通过可信渠道独立核对摘要。升级需另行从 Ventoy 启动新镜像。更新摘要实现时，在相邻目录放置原版 kolibrios，运行 `python3 -B user/osupdate/generate-sha.py` 重新生成 libcryptal 绑定。
- `cmmt` 是原版 C-- 窗口模板，`template` 仍是独立的汇编示例。
- `notify 文本` 启动 Notify 0.8，保留渐暗背景和点击关闭。`@notify` 保留 Notify 3 的句柄和进度控制。
- `pigex` 需要外部发行目录提供 `/kolibrios/games/pig/pig.zip` 和已挂载的 tmp0。它等待自己的 UNZ 子进程完成，只尝试启动带 `K64APP01` 头的程序。镜像不含游戏。
- `search` 使用 UTF-8 路径和文件名，支持粘贴。Tab 切换字段，Delete 清空当前字段，Enter 启动搜索，Esc 取消，F9 在 Files 中打开结果。搜索在工作线程中执行，按 ASCII 忽略大小写，其余字符按 UTF-8 精确匹配。上限为 4096 个待遍历目录和 512 个结果。
- `tmpdisk a2s64` 创建 64 MiB 的 tmp2，`tmpdisk d2` 删除 tmp2。省略容量时取空闲物理内存的五分之一，受 33 至 1024 MiB 的限制。命令行删除无需图形确认，操作前应先保存数据。

## 图像和桌面示例

运行 `rgb`，依次点 Draw 1、Draw 2 查看渐变，点 Background 把当前图像拉伸为桌面壁纸。壁纸仅在当前会话生效。运行 `info` 可在工作区右下角查看当前内核的应用签名和版本。两个示例都用 Esc 退出。

```sh
python3 -B tools/cmm64.py user/cmm_rgb/rgb.c --emit asm -o user/cmm_rgb/core.inc
python3 -B tools/cmm64.py user/cmm_info/info.c --emit asm -o user/cmm_info/core.inc
```

- `PutImage` 读取紧排列 BGR。`PutPaletteImage` 还支持 1、2、4、8 位索引色（高位在前）、模式 9 的单字节灰度、RGB555、RGB565 和 BGRX。裁剪后仍按原始行宽取像素。`draw_icon_32`、`draw_icon_16` 和 `draw_icon_16w` 需要先启动 `@RESHARE`。
- `BG_PaintMode` 的 1 表示平铺，2 表示拉伸。`BG_SetImageSize` 分配清零的 BGR 缓冲区，`BG_PutPixels` 的偏移和长度以字节计。越界写入后须重新设定尺寸才能用 `BG_Redraw` 提交。
- 默认窗口把画布放在静态数据之后，止于启动参数页之前。窗口客户区最多 480000 像素，实际容量还取决于静态数据大小。`DefineUnDragableWindow` 的宽高参数传末端坐标，实际宽度至少 128 像素，顶部须留出一个标题栏高度供窗口形状遮罩使用。

### libimg 图像对象

`../lib/obj/libimg.h` 由 `tools/cmm64/libimg.hpp` 静态提供。可沿用原版的 `load_dll(libimg, #libimg_init, 1)`，在重绘时调用 `draw`。例如在窗口创建后显示第一枚系统图标。

```c
libimg_image icons;
// 初始化时加载一次
icons.load("/SYS/ICONS32.PNG");
// 每次重绘时从源图 (0,0) 截取 32×32 像素
icons.draw(10,10,32,32,0,0);
```

- `img_from_file` 和 `img_decode` 返回 64 位句柄。PNG 支持普通扫描和 Adam7 交错，索引色支持 1/2/4/8 位，灰度还可用 16 位，灰度加透明度、RGB 和 RGBA 支持每通道 8/16 位。透明色按原始精度匹配，输出每通道 8 位 BGRA。
- BI_RGB BMP 支持 1/4/8 位索引色和 24/32 位真彩色，与 P5、P6（最大样本值 1 至 255）一样输出 BGR。ICO 和 CUR 可嵌入 PNG 或上述位图，优先选面积最大、同面积位深最高的可读图像。使用有效的 32 位透明通道，否则按 AND 掩码处理位图。编辑器只读取图像，不保留光标热点。
- TGA 支持原始和 RLE 压缩的真彩色及灰度图，输出 BGRA。WBMP 类型 0 保持 1 位单色，每行按字节对齐。
- TIFF 读取首个条带式图像，支持未压缩、PackBits、LZW 和 CCITT 一维压缩。根据方向标签调整像素，预乘透明度转换成直通透明度。经典 XCF（文件版本 0 至 3）按可见图层、偏移和蒙版合成一张带透明度的图像，不能单独编辑图层。XBM 支持 X11 字节及 X10 短整型行填充。
- ZX Spectrum 屏幕转储支持 6912 字节裸数据及带 17 字节头的 6929 字节文件。存在 FLASH 属性时生成两帧，帧间隔 0.32 秒。此格式没有固定签名，按文件长度兜底识别。
- JPEG 和 GIF 按文件头分别加载 `/LIB/CNV_JPEG.K64` 和 `/LIB/CNV_GIF.K64`。RGB 与 CMYK JPEG 解码为 BGR，灰度 JPEG 保留单通道。GIF 输出整幅 BGRA 帧，`previous` 和 `next` 是 64 位帧地址，`delay` 单位为百分之一秒。切换帧时先给 `image` 赋值，再调用 `set_vars()`。对任意一帧调用一次 `img_destroy` 即可释放整组，其他帧地址同时失效。
- `img_draw` 直接拷贝颜色，合成透明图层用 `img_blend`。`img_scale` 支持平铺、最近邻和双线性拉伸。`convert_into` 支持 BGR、BGRA、8 位灰度和 1 位单色互转。`load` 与 `convert_into` 成功后替换旧图，失败保留原图。
- 句柄、像素地址和函数返回值用 `addr`。例如编译原版 `user/webview/img-scaled.cmm` 时传入 `--address img_scaled --address _img --address scaled`，前端会合并 `img_scale stdcall (...); scaled = EAX;`。缩放成功后该函数释放旧图，调用方需更新 `image` 并调用 `set_vars()`。所有权结束时调用 `img_destroy`。图像结构的指针字段已经加宽，移植时须把固定偏移访问改成字段访问。

### ImageEditor Pro

在“运行”输入 `imgedit` 或 `imgedit /sys/icons18.png`。也可以从 APP+ 的 Misc 分组选择 ImgEdit。编辑器沿用原版深色工具栏和系统图标。初始客户区最大 800×600，拖动右下角可调整大小，最小为 640×320。最大化后使用工作区重新绘制。大图可用方向键、滚轮和滚动条查看。

- Ctrl+O 打开图像。取消或读取失败时保留原图。
- 多帧 GIF 和带闪烁的 Z80 屏幕图用空格播放或暂停，Page Up 和 Page Down 切换帧。编辑操作会暂停播放并应用到所有帧，导出仅保存选中的一帧。播放时循环到手动暂停，零延时按 0.1 秒处理。长动画会受进程堆容量限制。
- Color depth 提供 24、32、mono 和 8gray。按原版取三个通道的整数平均值，灰度大于等于 127 时单色像素为白色。
- 在 Flip/Rotate 中按 Ctrl+H 或 Ctrl+V 翻转，Ctrl+L 或 Ctrl+R 旋转。
- Ctrl+K 或 Crop 进入裁剪，拖选源图区域，滚动后可用右键调整另一角。Enter 或 Apply 裁剪全部帧，Esc 或 Cancel 取消。应用后无法撤销。
- Scale 中用 Tab 切换宽高。Keep ratio 默认开启，按 Enter 或 Apply 应用。
- Ctrl+S 打开导出面板，选择 PNG、PNM 或 BMP 后点 Export。保存对话框默认给文件名加上 `_IEP`，写入完成后提交。Esc 退出编辑器。

```sh
python3 -B tools/cmm64.py user/imgedit/imgedit.c --emit asm -o user/imgedit/core.inc
```

### Icon Editor

从 Graphics → IconEdit 打开，或在“运行”输入 `iconedit /write.bmp`。不带参数时优先读取已有的 `/WRITE.BMP`，否则创建 32×32 画布。图标最大 256×256。窗口客户区最小 560×406，收窄时自动切换紧凑工具栏，放大后恢复先前选择的缩放比例。编辑器取第一帧的 RGB，保存时不保留透明通道。

- P、I、F、L、R、B、S、Q 分别切换铅笔、吸管、填充、直线、矩形、实心矩形、选区和屏幕取图。左右键分别使用颜色 1 和 2，点击当前色块交换两色。点击色块旁的六位颜色值打开系统取色器，Tab 可直接输入十六进制 RGB，回车确认，Esc 取消。下方渐变条从白色经过主色过渡到黑色，点击渐变条可连续取样，最近使用的 13 个颜色保留在下一行。点击屏幕取图工具后，在客户区单击采集鼠标周围的画面。
- Ctrl+方向键循环移动，Ctrl+L 和 Ctrl+R 旋转，滚轮或加减键缩放。Resize 输入 `48x32` 后按 Enter，保留左上角内容。Z、Y 撤销和重做，最多记录 24 步。
- S 拖框，Ctrl+A 全选。拖动选区保留原图，按住 Shift 开始拖动会用颜色 2 清空原位置。V 移至左上角，Delete 清空选区，Shift+Delete 清空画布。Esc 结束选区并保留修改。一次拖动可一步撤销。
- 有选区时，循环移动、翻转和旋转只处理选中内容。矩形旋转后若越界，会向画布内平移，放不下时保留原图。
- 选区可裁剪，用 Ctrl+C、Ctrl+X、Ctrl+V 与系统图像剪贴板交换 BGR24。无选区时复制整图，粘贴从左上角开始。粘贴后可直接拖动，超出画布的部分会被裁掉。Ctrl+T 在浅色和深色背景预览，按任意键返回。
- Ctrl+O 选择文件。Ctrl+S 在 `/tmp0/1` 目录下按序导出 `icon_1.png` 等，该目录不存在时使用根目录。Ctrl+Shift+S 打开另存为对话框，输入带 .bmp 或 .png 扩展名的路径后保存。F4 设置路径，F2 写入指定 BMP 或 PNG，F3 重读。Set BGR 将当前图像平铺到桌面。

C-- 可在鼠标事件中调用 `GetKeyModifier()` 查询当前修饰键和锁定键，同时更新 `key_modifier`。例如用 `GetKeyModifier() & (KEY_LSHIFT | KEY_RSHIFT)` 判断任一 Shift 是否按下。

C-- 引入 `../lib/obj/proc_lib.h` 后可以声明 `color_dialog picker;`，初始化时调用 `ColorDialog_init(#picker)`。每次设置 `picker.color` 为 24 位 RGB 后调用 `ColorDialog_start(#picker)`。仅在返回 `NativeProc::SUCCESS` 时采用结果。复用同一对象可保留取色器的十条历史。等待期间可通过 `picker.draw_window=draw_window` 处理重绘。

Liza 的图标使用原版数组声明 `byte letter_icons[sizeof(file "letter_icons.raw")] = FROM "letter_icons.raw";`。也可省略方括号内的长度。显式写出文件名时必须与 FROM 指向同一资源。

C-- 编译器支持 `dword CursorPencil = FROM "cursors/pencil.cur";` 形式的局部资源声明，路径相对源文件且限定在其目录内。生成的只读字节数组可传给 `CustomCursor.Load(#CursorPencil,sizeof(CursorPencil))`。Set 选用光标，Restore 恢复默认光标并保留句柄，Delete 释放句柄。

```sh
python3 -B tools/cmm64.py user/iconedit/iconedit.c --emit asm -o user/iconedit/core.inc
```

### 截图与图像保存

`CopyScreen` 把逻辑桌面的矩形从同一份内核快照分批拷贝成紧排列 BGR，成功返回 1。调用者需提供至少宽 × 高 × 3 字节的可写空间。`save_image` 直接使用 BGR 缓冲区，写入 PNG，成功返回 0，失败返回静态错误字符串地址。

```c
byte crop[100*50*3];
if (CopyScreen(#crop,20,30,100,50)) {
    addr error=save_image(#crop,100,50,"/CROP.PNG");
}
```

- `img_encode` 接收 24 位或 32 位图像，灰度和单色输入会在导出时转成 24 位。PNG 保留透明通道，使用未压缩的 DEFLATE 块。BMP 输出 24 位，PNM 输出二进制 P6。编码结果受进程堆容量限制。
- 可沿用 `img_encode stdcall(image, format, 0); data=EAX; size=ECX;`，声明 `addr data;` 和 `dword size;`。失败时两个结果都为零。使用完调用 `free(data)`。可参考 `tests/stage2-desktop/cmm/img-export.cmm`。
- `img_flip` 支持水平和垂直翻转，`img_rotate` 支持顺时针 90、180、270 度。图像句柄和像素地址都保持有效。旋转后调用对象的 `set_vars()` 更新缓存宽高。

### EasyShot 桌面应用

桌面菜单和 `/SYS/EASYSHOT` 使用 `user/easyshot/easyshot.c` 生成的原生程序。F6 在英俄界面间切换，保留录制状态和路径。Enter 或 Screenshot 临时隐藏窗口并按设定延时截图。Record 或 F2 切换定时截图，录制期间窗口保持可见。右侧菜单按钮可展开目录输入框和文件夹选择器。上下方向键或加减按钮调整延时，范围为 0 到 10 秒。连续截图的最短间隔是 1 秒。Esc 退出。

根目录从 `/EASY0001.PNG` 开始编号，其他目录从 `scr_1.png` 开始。程序跳过已有文件，目录不存在时停止录制。Ctrl+Print Screen 传入 `DIRECT`，静默保存一张截图后退出。

```sh
python3 -B tools/cmm64.py user/easyshot/easyshot.c --emit asm -o user/easyshot/core.inc
```

`cmm_screen_png(#path)` 在同一份快照上逐批读取像素并写入新文件，返回零表示成功。与 Screenshooter 共用 `user/common/screenshot-stream.inc` 中的快照和写盘逻辑。只有全部数据写完才提交，失败时取消写入。这个接口无需在进程堆里同时保存整幅画面和编码结果。

## 控制台和菜单示例

在桌面“运行”输入 `console`，原版示例会显示蓝底白字的 Console test，按 Enter 或 Esc 关闭。运行 `math` 后输入表达式并回车，空行退出。沿用上游从右向左的整数求值顺序，例如 `8-3-2` 得到 7。也可用 `math /TEST.TXT` 读取文件首行。运算使用 32 位无符号整数，结果按有符号十进制显示。除零或递归次数超过 128 时显示 Invalid expression。

引入 `../lib/obj/console.h` 后可保留原有的 `load_dll(libConsole, #con_init, 0)` 调用。控制台绑定随程序静态编译。桌面启动时默认显示 80×25 个字符，保留 300 行，可滚轮回看。通过原生控制台通道启动时，程序与终端交换 UTF-8 数据，C-- 端使用 CP866。光标定位、标题和历史缓冲区只在独立窗口中控制。终端模式支持顺序输出、颜色、按键和行输入。独立窗口支持光标定位和滚轮回看，上限为 100×37 个可见字符、512×4096 个缓冲字符。两种模式均未实现带回调的 `con_gets2`。

`con_write_string` 按长度输出，`con_write_asciiz` 按结束零字节输出。`con_printf` 支持 `%s`、`%c`、`%d`、`%i`、`%u`、`%x`、`%X` 和 `%%`，可指定宽度和补零。`con_gets(#buf,sizeof(buf))` 支持退格和 Esc 清行，缓冲区有空间时保留换行，始终为结束零字节留位。调用者须提供真实缓冲区容量。

运行 `menutest`，两个按钮分别从左边缘和右边缘对齐弹出菜单，重新打开时保留各自的选择。原版示例安装在 `/KOLIBRIOS/DEVELOP/C--/EXAMPLES/MENU`。在无参数 `main()` 中使用 `param` 或 `I_Param` 时，前端会将启动参数复制到可写的 4096 字节数组。`../lib/list_box.h` 提供原版 `llist`，支持行列选择、键盘翻页、鼠标命中和滚轮。方法声明与定义均可省略重复参数类型。

修改上述示例后重新生成汇编。

```sh
for app in console math menu; do
    python3 -B tools/cmm64.py "user/cmm_$app/$app.c" --emit asm -o "user/cmm_$app/core.inc"
done
```

## 使用 Quark 文本查看器

在桌面“运行”输入 `quark`，用 Ctrl+O 打开系统文件选择器，或用 Ctrl+L 输入文件路径，也可直接运行 `quark /SETTINGS/APP.INI`。原版安装路径为 `/KOLIBRIOS/UTILS/QUARK`。打开本地文件后，Ctrl+I 或工具栏 Info 通过 Eolite 显示文件属性。无文件路径时切换状态栏的字节数和行号。Ctrl+F 查找，F3 和 Shift+F3 循环切换结果。按住 Shift 用方向键选择，或用鼠标拖选，然后按 Ctrl+C 复制。滚轮一次移动七行。Ctrl+上、Ctrl+下调整字号，Ctrl+Tab 打开编码列表，Ctrl+E 选择其他程序打开。选 Other 会进入系统的“打开方式”窗口。点击工具栏中的主题名称切换 Dairy 和 Cosmos。正文右键菜单提供复制选区、在文件夹中显示、复制路径。Esc 先关闭打开的菜单或输入栏，再退出程序。

`user/quark/data.cmm` 沿用原版英文说明、Dairy 和 Cosmos 配色与 INI 配置函数，设置保存在 `/SETTINGS/APP.INI` 的 Quark 节。调整窗口时按首个可见字节重新排版，保留选区与查找结果。再次启动时把保存的窗口位置和大小限制在当前桌面内，最小客户区为 640×250。文本缓冲区使用 64 位地址，行和匹配项使用相对字节偏移。修改源码后用以下命令生成常规构建用的代码。

```sh
python3 -B tools/cmm64.py user/quark/quark.c --emit asm -o user/quark/core.inc
```

当前限 2 MiB、不含 NUL 的文本。查看器只读，换行和制表符仅在显示副本中规范化。文件选择器不可用时自动切换到路径输入框。

在“运行”中输入 `docpack -q`，从文档菜单选择本地文档交给 Quark。输入 `docpack -q s` 直接查看系统调用手册。省略 `-q` 时沿用原版的 CEdit 入口。DocPack 通过线程 IPC 分块发送文本，接收完毕后再显示。Quark 的文档接收上限为 512 KiB，CEdit 为每标签 320 KiB。CEdit 用文档名显示标签，按 Ctrl+S 会提示另存为。

包含 `../lib/obj/iconv.h` 可用 `ChangeCharset(from, CH_CP866, #buffer)` 原地转换以 NUL 结尾的文本，返回缓冲区地址。支持 UTF-8、KOI8-R、CP1251、CP1252、ISO-8859-5 和 CP866 输入。自动模式优先识别 UTF-8，再按原版规则判断 CP1251 或 CP866。超出 CP866 字库的字符显示为问号。切换编码时从原始字节重新转换。该接口仅支持 CP866 输出。

读取 `mouse.vert` 的程序在启用 `EVM_MOUSE` 后可通过 `evMouse` 和 `mouse.get()` 获取有符号滚动步数，向下为正。

## 运行 C-- 下载管理器

默认 DL 的 `user/dl/storage.cmm` 负责自动命名、并发重名重试、提交、回滚和测速模式。`numbered-name.cmm` 给重名文件加上十进制序号和下划线，从末尾按完整 UTF-8 字符保留文件名，同时满足路径字节数和 FAT32 的 255 个 UTF-16 代码单元上限。`view.cmm` 根据传输状态选择按钮、提示文字和进度条颜色。下载总长度未知时保留空进度条。字节数和计时用 64 位整数，比例换算保留完整乘积。

默认 `dl` 和 `/SYS/NETWORK/DL` 由 `user/dl/dl.cmm` 驱动，解析命令行并处理事件、下载进度和完成动作，沿用原生流式传输和写盘实现。修改后运行 `python3 -B tools/gen-cmm-apps.py --assemble dl`。以下操作针对独立的 DLCMM 版本。

在常规构建的桌面“运行”输入 `dlcmm`，粘贴 HTTP 地址后按回车，Esc 取消。默认保存到 `/tmp0/1/Downloads`，没有该挂载点时用 `/Downloads`。优先采用服务器提供的安全文件名，重名时依次尝试 `1_` 到 `65535_` 前缀。超过 FAT 长文件名限制时，从原文件名开头按完整字符裁剪，保留扩展名。静默下载到指定位置可用 `dlcmm -i http://host/file.bin|/Downloads/file.bin`。显式路径只在成功接收完整响应后覆盖。HTTPS 依赖 APP.INI 中 WebView 的代理设置。

开始下载前，按 F3 或点击路径行选择目录，按 F2 指定文件名。另存为对话框会在覆盖已有文件前询问。关闭对话框不会启动下载，取消时保留原设置。长路径在窗口里只显示末尾，写盘使用完整 UTF-8 路径。

下载中按 Esc 取消，空闲时按 Esc 退出。失败后可改地址并按回车重试。下载成功后按回车打开文件，按 N 开始下一次下载。新下载保留目录，恢复自动命名。测速模式不显示目录选择按钮。

`user/dl/dlcmm.c` 通过同目录的 `controls.cmm`、`settings.cmm` 和 `progress.cmm` 复用原版控件、按键、配置读取和进度文字，目录与另存为操作由 `destination.cmm` 调用 PROC_LIB。入口 `void main(char *param)` 接收命令行。转换器拒绝递归包含。修改程序或运行库后执行以下命令更新常规构建用的汇编。

```sh
python3 -B tools/cmm64.py user/dl/dlcmm.c --emit asm -o user/dl/dlcmm.inc
```

下载进度按原版格式显示已接收的 MB 和速度。速度以两次采样的字节差和实际时间差计算，至少间隔两秒，开始新下载或跟随重定向时重新计时。

`http.receive(true)` 流式接收，按 `http.delivered()` 给出的长度使用 `http.span()`，在下一次接收或停止前写完。收到数据后不可切换到缓冲模式。读完重定向响应后用 `http.target()` 获取下一跳地址，最多跟随四次。成功响应的同一接口返回建议文件名。取消、短读或写入失败时丢弃暂存内容。

| 参数 | 下载成功后的行为 |
| --- | --- |
| 无参数或直接传 URL | 保留窗口，通知显示保存路径 |
| `-e URL` | 通知后关闭 |
| `-eo URL` | 打开文件并关闭下载窗口 |
| `-i URL` | 静默保存，下载失败返回非零退出码 |
| `-es URL`、`-ei URL` | WebView 图片操作，分别为仅保存、保存后启动 KIV，跳过自动解压和保存通知 |
| `-test [URL]` | 只显示接收字节数和平均速度。回车重试，完成后按 N 清空地址，Esc 取消传输或关闭空闲窗口 |

普通下载和静默下载在 ZIP 保存成功后启动 `/SYS/UNZ`，由它创建同名目录。`-eo` 对 ZIP 只启动一次 Unz。通知表示文件已保存，解压异步执行。暂未接入 7z 自动解压。

C-- 可调用 `notify(args)` 启动原版命令接口 `/SYS/@NOTIFY`。需要显示服务器提供的文件名时，使用 `cmm_notice(icon,title,body)` 直接提交两行 CP866 文本，每行 1 到 120 字节，避免将文件名解析为选项。

## io.h 文件和目录

引入 `../lib/io.h`。普通相对路径从程序所在目录解析，`./` 开头的路径使用进程工作目录，绝对路径直接传入内核。`io.path.path(name)` 返回解析后的路径，内部暂存区可能在下次调用时被覆盖。`io.path.file(name)` 返回原字符串中最后一个路径分量的地址。

```c
addr data=io.read("README.TXT");
if (data) {
    CreateFile(io.FILES_SIZE,data,"/COPY.TXT");
    free(data);
}
```

- `io.read` 和 `io.readKPACK` 调用内核整文件装载，自动解压 KPCK。`io.buffer_data` 保存返回地址，`io.FILES_SIZE` 表示解压后的字节数。末尾额外补零，空文件也返回可释放的地址。失败时两个字段都清零。调用者负责释放每次成功读取的缓冲区。
- `io.read_path(path,limit)` 直接使用内核路径语义，解压结果超过字节上限时返回 0。Quark 的上限为 2 MiB。
- `io.write(path,text)` 重写文件。`io.file.write(offset,len,buf,path)` 在偏移为零时创建或重写，非零时更新已有文件。`io.file.read(offset,len,buf,path)` 读取原始字节。读写完整时返回 0，短读返回 1。
- `io.dir.load(path,DIR_ONLYREAL,DIR_UTF8)` 返回 UTF-8 目录快照，记录宽度为 560 字节。省略编码时使用 CP866 和 304 字节记录。`io.dir.position(i)` 返回文件名指针，越界返回 0。加载失败保留上一次快照，成功重载或 `io.dir.drop()` 后旧指针失效。`io.count(path)` 查询未过滤的条目总数。
- `io.copy(src,folder)`、`io.move(src,folder)` 把源文件或目录放入已有目标目录，保留原名，文件可能覆盖同名目标。`io.del(path)` 可递归删除目录。这三个接口成功返回 true。目录树操作受内核 FAT32 支持范围限制。仅删除文件或空目录可用 `io.file.del(path)`，成功返回 0。
- `io.size(path)` 返回文件或目录树占用的文件字节总数，失败返回 −1。每次调用重置 `io.count_files`、`io.count_dirs` 和 64 位 `io.FILES_SIZE`，目录数不含起始目录。`io.convert_size()` 使用 1024 进制和整数单位。
- `io.set(path,ATR_HIDDEN|ATR_READONLY)` 更新指定条目的标志。支持只读、隐藏、系统及相应的 `ATR_NOREADONLY`、`ATR_NOHIDDEN`、`ATR_NOSYSTEM`，同一属性不能同时要求设置和清除。时间字段保留。
- `WaitProcess(pid)` 等待指定子进程并返回退出值。等待失败时返回内核错误码。

## 窗口和控件

`GetScreenWidth()` 和 `GetScreenHeight()` 返回屏幕最后一个有效坐标，求宽高时要加 1。`GetStartTime()` 读取系统启动后的时钟计数。引入 `../lib/random.h` 后可用 `random(n)` 和 `randomize()`。正整数 n 的取值范围是 0 到 n−1，传 0 返回 0。DLCMM 在首次显示前计算随机偏移，限制在屏幕可用范围内，重绘时不重新取随机数。

在“运行”输入 `window`，能看到程序目录、按钮、两种字号的文字和放大的字符表。原版示例最后绘制字符表，部分字符会覆盖之前的内容。

- `io.dir.load(0, DIR_ONLYREAL)` 读取程序所在目录，跳过 `.` 和 `..`。用 `io.dir.count` 取条目数，`io.dir.position(i)` 返回指向 CP866 文件名的指针。再次成功加载或调用 `io.dir.drop()` 后，旧指针失效。
- `win.onbutton` 接收按钮编号。见 `tests/stage2-desktop/cmm/controls.c`，通过 `checkbox.draw` 注册方框和文字区域，在回调中调用 `checkbox.click` 判断并切换状态。没有 CHECKBOX 共享图像时，沿用原版绿色填充。

### 可调整大小的窗口

在创建窗口之前调用一次 `EnableWindowResize(最小客户区宽度, 最小客户区高度)`。初始宽高必须满足最小值。第一次 `DefineAndDrawWindow` 设置位置和大小，之后由内核处理拖动、最大化和还原。每次收到 `evReDraw` 都要重新查询尺寸并计算布局。

```c
proc_info Form;
void draw_window() {
    DefineAndDrawWindow(100,100,700,516,WINDOW_NORMAL,sc.work,"Editor",0);
    GetProcessInfo(#Form,SelfInfo);
    DrawBar(0,Form.height-24,Form.width,24,sc.dark);
}
```

可调整大小的窗口使用独立的进程内存块，容量受进程可用内存和系统窗口尺寸限制。改变尺寸后像素地址可能变化，应用应从自身数据重画内容。增长失败或拖动目标已改变时保留原画布和按钮，稍后重试。缩小时先让内核接受尺寸，再释放多余的页。

### 键盘输入

包含 `../lib/keyboard.h` 后，收到 `evKey` 时选择一个入口。默认使用字符模式，每次取一个事件。

- `GetKeys()` 返回 CP866 字节或原版导航键值。原先用返回值判断扫描码的程序应改用 `GetKeyScancode()` 或读取 `key_scancode`。松键时扫描码保留最高位。
- `GetKey()` 返回打包的 `key_editbox`，低字节为零，接下来两个字节依次为 `key_ascii` 和 `key_scancode`。`GetKeys()` 同样将打包值留在 EAX。快捷键未消费时可直接调用 `edit_box_key_c stdcall (#field,key_editbox)`。
- 三个入口都更新 `key_modifier`，记录按键入队时的左右 Shift、Ctrl、Alt、Win 和三个锁定键。屏幕键盘未标明左右侧的 Ctrl、Alt 按左侧处理。`GetKeyModifier()` 单独查询当前状态，适合鼠标拖动。

`SetKeyboardMode(1)` 将本程序切换到 Set 1 扫描码模式，`GetKeyboardMode()` 查询当前模式。此时 `GetKey()` 把扫描码放入 AH，高 16 位为零。`GetKeys()` 和 `GetKeyScancode()` 直接返回该字节。扩展键分两次读取，例如右方向键按下为 `E0 4D`，松开为 `E0 CD`。切回 `SetKeyboardMode(0)` 会丢弃尚未读取的第二个字节。桌面保留的快捷键仍由系统处理。

### 鼠标输入

包含 `../lib/mouse.h` 后，在 `evMouse` 中调用 `mouse.get()` 读取客户区坐标。按下和松开分别检查 `mouse.down` 和 `mouse.up`。松开时 `mouse.key` 保留刚刚释放的按钮，Quark 用 `(mouse.key & MOUSE_RIGHT) && mouse.up` 打开右键菜单。

- `lkm`、`pkm`、`mkm` 分别表示左、右、中键。`move` 表示坐标变化，读取该字段的程序会订阅无按键移动事件。`drag` 表示按住并移动。
- `click` 表示未拖动的单击。同一位置、同一按钮在系统双击间隔内再次点击时设置 `dblclick`。`vert` 和 `hor` 提供纵向及横向滚轮步数。
- 移动和失焦通过内核事件通知。按住按钮期间仍按系统时钟采样释放状态，不能还原采样间隔内的所有按键变化。

### 弹出菜单

引入 `../lib/gui/menu.h`，用 `open_lmenu(x,y,position,selected,text)` 打开菜单。坐标相对于客户区，定位方式为 `MENU_TOP_LEFT`、`MENU_TOP_RIGHT`、`MENU_BOT_LEFT` 或 `MENU_BOT_RIGHT`。预选项从 1 开始，传 0 默认选中首项。

```c
open_lmenu(mouse.x,mouse.y,MENU_TOP_LEFT,NULL,"Copy|Ctrl+C\n-\nCopy file path");
```

每行一个选项，单独的 `-` 表示分隔线，不占用编号。`|` 右侧是快捷键提示，快捷键处理由应用负责。支持换行转义和源码中的多行字符串。移动鼠标、按上下键、Home、End 或滚动鼠标切换选项，回车或左键确认，Esc 或点击客户区内菜单以外的位置取消。在 `evReDraw` 中调用 `get_menu_click()` 取走结果，然后重绘窗口。未选择时返回 0。

运行库将客户区坐标换算为桌面坐标，启动原生 64 位程序 `/SYS/DEVELOP/MENU`。菜单可跨出父窗口，失焦时关闭。`menu_process_id` 在菜单打开期间保存子进程 ID。事件循环只回收这个子进程，用退出码传回选项编号，随后清空 ID。应用在重绘事件中读取一次结果即可。

每个菜单最多 128 个选项。独立进程的启动参数可携带 4083 字节菜单文本。文本更长或程序无法启动时，运行库在父窗口内绘制，最多支持 4095 字节。超过容量时不打开菜单。

修改菜单程序后，运行 `python3 -B tools/cmm64.py user/lmenu/lmenu.c --emit asm -o user/lmenu/core.inc`。修改共享头文件后也要重新生成使用该头文件的应用汇编。

### PROC_LIB 文件选择器

包含 `../lib/obj/proc_lib.h` 后可以沿用原版的 `opendialog` 声明。下面的写法使用原版简单对话框模板，应用需提供无参数的 `void draw_window()` 重绘函数。

```c
#include "../lib/obj/proc_lib.h"
char default_dir[]="/sys";
od_filter filter2={8,"TXT\0\0"};
#include "../lib/patterns/simple_open_dialog.h"
```

启动时调用 `load_dll(Proc_lib, #OpenDialog_init, 0)` 和 `OpenDialog_init stdcall (#o_dialog)`。用户点击打开按钮后调用 `OpenDialog_start stdcall (#o_dialog)`。仅当 `o_dialog.status` 为 1 时使用结果。取消和失败都将状态清零，保留上次路径。返回值可区分取消（0）、成功（1）和不可用（2）。

- `type` 为 0 时打开文件，1 时返回另存为路径，2 时选择目录。另存为不会创建或覆盖文件。
- 输出字段使用 `#数组名`。编译器记录每个字节数组的容量，完整路径、目录和文件名都能容纳时才一起写回。目录模式可省略目录和文件名缓冲区，见 `tests/stage2-desktop/cmm/dialog.c`。
- `od_filter.size` 包含开头 4 字节和各扩展名的 NUL 结束符。0 表示不过滤。绑定将其转换为原生过滤器长度。
- 实际选择由 `/LIB/PROC_LIB.K64` 调用 `/SYS/File Managers/OPENDIAL` 完成。旧版通信区名称和窗口几何字段保留在声明里，对话框位置由原生程序控制。

### BoxLib 编辑框、进度条和滚动条

包含 `../lib/obj/box_lib.h` 后，原版 `load_dll(boxlib, #box_lib_init, 0)` 装载 `/LIB/BOXLIB.K64`。控件保存自己的编辑位置和选区，绘图通过应用提供的回调进入窗口画布。修改库的 C 源码后运行 `python3 -B user/boxlib/generate.py` 更新 fasm2 使用的 `library.inc`。

- 编辑框的 `text` 和 `mouse_variable` 是 64 位地址。为 `text` 至少预留 `max+1` 字节。调用 `edit_box_set_text stdcall (#ed, "http://")` 设置初始内容。直接修改缓冲区后用 `EditBox_UpdateText` 重新计算长度。
- 收到 `evKey` 时先调用 `@GetKey()`，再调用 `edit_box_key stdcall (#ed)`。启用 `EVM_MOUSE` 后把 `evMouse` 交给 `edit_box_mouse stdcall (#ed)`。支持 Shift 选区、Ctrl+A、鼠标拖选、插入和覆盖、数字限制、密码遮罩及禁用状态。Ctrl+C、Ctrl+X 和 Ctrl+V 使用系统剪贴板。默认按 CP866 字节编辑。
- 编辑 UTF-8 路径时，在初始化文本前设置 `ed.flags |= ed_utf8`。调用 `EditBox_UpdateText` 时也要在标志中保留这一位。`max`、`size`、`pos`、`shift` 和 `offset` 仍以字节计。左右移动、删除和覆盖按 Unicode 码点处理，鼠标拖选和横向滚动按显示格计算。密码模式每个码点显示一个星号。
- `progressbar_draw stdcall (#pb)` 按当前值绘制。`progressbar_progress stdcall (#pb)` 加一后重绘。值超出范围时截到边界，范围为空时只画背景和边框。

`user/dl/controls.cmm` 保留原版 DL 的控件声明、常量和 `ProcessKeyPress`。测试入口 `tests/stage2-desktop/cmm/box.c` 将回车和 Esc 分别接到完成进度条和保存编辑结果。`dlcmm` 复用上述控件，默认入口 `dl` 保留自己的控件和键盘处理。

原版 `scroll_bar` 保留 88 字节布局。先设置位置和大小，`max_area` 为总行数，`cur_area` 为可见行数，`position` 为首行序号。将 `btn_height` 设为零可隐藏两端箭头，`ar_offset` 控制每次点击的步长。横向使用 `scrollbar_h_draw` 和 `scrollbar_h_mouse`。

```c
scrollbar_v_draw(#scroll);
// evMouse 中先读取一次鼠标，再把移动和释放事件交给滚动条。
mouse.get();
scrollbar_v_mouse(#scroll);
if (first!=scroll.position) {
    first=scroll.position;
    DrawPage();
}
```

拖动期间 `delta2` 为 1。离开轨道也要转交鼠标事件，松开后结束拖动。鼠标改变位置时控件将 `redraw` 置 1，应用处理后可将它清零。

### PathShow 路径显示

引入 `../lib/obj/box_lib.h` 后可沿用原版写法。下例在 112 像素内用 8×16 字体显示 `/sys/a...e.txt`。工作区使用具名的字节数组，转换器自动传递容量。两个指针在原生程序中均为 64 位，`temp_text_length` 保存源串的字节数。

```c
char full_path[]="/sys/apps/large/example.txt",short_name[15];
PathShow_data FileShow={0,90,15,8,112,1,1,0x123456,0xffffcc,#full_path,#short_name,0};
PathShow_prepare stdcall (#FileShow);
PathShow_draw stdcall (#FileShow);
```

默认按 CP866 字节计宽。对 UTF-8 路径可把 `PathShow_data.type` 设为 `PATHSHOW_UTF8`，工作区按字节分配并预留结尾零。也可直接调用 `DrawPathUTF8(x,y,width,font,ink,path)`。字体 0 和 1 分别为 6×9 和 8×16。路径过长时保留前六格和末尾，空间不足十格时优先保留末尾。打开和保存仍使用原始路径。

一般文字可用 `WriteTextUTF8(x,y,style,ink,text)`，其中 `0x80` 选小字，`0x90` 选大字。U+3000 至 U+9FFF 占两格，第一次显示时从 `/FONTS/CJK16.RAW` 加载字形。缺少字库时用问号占位并保留双格间距。其他字符使用内置 Unicode 字库，超出覆盖范围时显示问号。启用 `ed_utf8` 的编辑框接收当前键盘布局提供的 Unicode 码点，暂不支持中文输入法和组合字符整体编辑。

### 剪贴板

系统内的 `cmm` 和宿主生成器共用 `tools/cmm64/clipboard-slots.h`。可在系统内运行 `cmm -o /pick.bin /kolibrios/develop/c--/misc/pipet.c`，再运行 `/pick.bin`。单击冻结后用 C 复制十六进制色值，R 复制 RGB，P 重新取色，Esc 退出。

`../lib/clipboard.h` 支持 `Clipboard__CopyText`、`Clipboard__GetSlotCount`、`Clipboard__GetSlotData`、`Clipboard__SetSlotData` 和 `Clipboard__DeleteLastSlot`。索引从零开始，最近一项的索引为数量减一。读取失败返回零，成功返回调用者负责 `free` 的堆地址。槽位前两个 dword 分别存放含头部的总字节数和类型，文本另有一个 dword 存放编码。原始数据与图像的负载从偏移 8 开始。块文本使用类型 1，和普通文本一样从偏移 12 开始，保留原有换行及编码。文件列表格式转换仍未实现。

`Clipboard__CopyText` 按 CP866 写入。BoxLib 默认将 UTF-8、CP1251 和 KOI8-R 转为 CP866。`ed_utf8` 编辑框复制和剪切时写入 UTF-8，粘贴时接受 UTF-8、CP866、CP1251 和 KOI8-R。文本过长、含控制字符或无法转换时保留原选区。数字框还会检查每个字节是否为数字。

原版 WebView 的 `EventFormPaste` 和 `form_insert` 等函数保存在 `user/webview/form-paste.cmm`。它们使用原版的 256 字节表单字段，将换行和制表符转为空格。测试入口和地址标注见 `tests/stage2-desktop/cmm/paste.c` 和 `check-cmm64.py`。

## 文件操作

`../lib/fs.h` 可调用 `CreateDir`、`ReadDir`、`GetFileInfo`、`file_exists`、`get_file_size`、`CreateFile`、`WriteFile`、`ReadFile`、`DeleteFile` 和 `RunProgram`。这些接口使用内核路径解析。创建文件会截断旧内容，偏移写入要求文件已存在。完整读写返回 0，短读返回 1，错误沿用内核负值。

```c
dword data, size;
read_file("/CACHE/SITE.CSS", #data, #size);
if (data) {
    // size 不包含末尾补的零字节
    free(data);
}
```

编译这段原版写法时加 `--address data`，转换器会保留 `size` 的 32 位类型。省略地址标注会触发编译错误。读取失败时两个输出都为零。当前仅读原始字节，未接入 KPACK 自动解压。

`user/webview/cache-index.cmm` 取自原版 `browser/cache.h` 第 61 至 158 行及第 220 至 232 行。可将其与 `tests/stage2-desktop/cmm/files.c` 顺序拼接，使用 `--pointer _url --pointer _path --pointer u --pointer p --address data --pointer key_value --pointer key_name --pointer sec_name --pointer f_name` 编译。测试程序会写入临时磁盘的 `/CACHE`，并通过 LibINI 读取测试脚本准备的 `/INDEX.INI`。这段原版代码用于独立测试。主程序通过 `user/webview/disk-cache.cmm` 读写 RAM 盘上的 `_list_db.ini`，按原版分区保存路径和 URL，使用 64 位时钟检查到期时间。修改后用 `python3 -B user/webview/generate-css.py` 更新 `disk-cache.inc`。

WebView 主程序通过 `user/webview/cache-trim.cmm` 移植原版 `cache2_trim` 的淘汰顺序。`records`、`p` 和 `end` 使用 64 位地址，过期时间为 64 位时钟值。`asset-cache.cmm` 处理按需扩容、查询和记录搬移。它和共享磁盘缓存通过 `cache-policy.cmm` 共用大小限制及图片优先淘汰规则。磁盘分配新文件名时避开索引中的所有路径，包括文件已经丢失的记录。

`page-cache.cmm` 用四个循环槽位保存页面正文、纯文本模式和编码。匹配 URL 时忽略片段，按 F5 会先使已有副本失效。修改后运行 `python3 -B user/webview/generate-css.py` 更新 `asset-cache.inc`。

## 进程通信

引入 `../lib/ipc.h` 后，可以沿用原版 Quark 接收文档时的字段偏移。将保存地址的 `dword` 改为 `addr`，或给编译器传入 `--address bufpointer`。长度和进程号仍用 `dword`。

- 主线程用 `IpcSetArea(bufpointer, bufsize)` 注册 8 字节对齐的私有缓冲区，容量为 17 至 65536 字节。成功返回 0，失败保留旧队列。用 `IpcSetArea(0,0)` 注销。释放包含队列的 C-- 堆块时也会注销。
- 发送方调用 `SendIpcMessage(pid, data, size)` 向目标进程主线程送达数据。返回 0 表示成功，1 表示未注册，2 表示队列被锁，3 表示容量不足，4 表示目标不存在。单条消息最多 65520 字节。
- 接收方用 `SetEventMask(EVM_IPC)` 和 `@WaitEventTimeout(200)` 等待 `evIPC`。队列未清空时事件持续有效。随后启用 `EVM_REDRAW` 可取得首次重绘。
- 偏移 0 和 4 分别存放锁和已用字节数。首条记录的发送进程号、长度、正文分别位于偏移 8、12、16。下一条紧跟正文，无填充。连续接收时应原子取得队列锁，处理所有记录后把已用字节数复位为 8，再释放锁。

完整的双进程示例见 `tests/stage2-desktop/cmm/ipc.c`。DocPack 的分块协议使用 64 位线程号，现有 Quark 继续通过专用接收函数处理。

## 动态装载 LibINI

`tools/cmm64/ini.hpp` 通过内核的库装载和按名称查找接口调用 `/LIB/LIBINI.K64`。函数签名取自 `user/libini/libini.h`。库句柄保留到进程退出，缺少库或必要导出时结束进程。

```c
#include "../lib/obj/libini.h"
_ini ini;
char settings_file[256], proxy_address[256];
void main() {
    load_dll(libini, #lib_init, 1);
    ini.path = GetIni(#settings_file, "app.ini");
    ini.section = "WebView";
    ini.GetString("proxy_address", #proxy_address, sizeof(proxy_address), NULL);
}
```

`GetIni` 依次检查 `/kolibrios/settings/` 和 `/sys/SETTINGS/`，找不到时使用 K64 的 `/SETTINGS/`。目标应为字符数组。支持 `GetInt`、`SetInt`、`GetString` 和 `SetString`。用 `ini_enum_keys stdcall (path, section, #callback)` 枚举键，原版回调依次收到值、键、节名、文件名。字符串仅在回调期间有效，返回零可提前停止。枚举节名可参照 `tests/stage2-desktop/cmm/dl-settings.c`。

原版 `downloader/settings.h` 和 `browser/settings.h` 分别保存在 `user/dl/settings.cmm` 和 `user/webview/settings.cmm`。专项测试将两份代码分别编入独立程序，验证共享配置。DLCMM 直接包含 DL 设置模块。

## HTTP 下载和表单

C-- 的 `../lib/obj/http.h` 由 `tools/cmm64/http.hpp` 绑定到 `/LIB/HTTP.K64`。示例见 `tests/stage2-desktop/cmm/http.c`。调用顺序如下。

1. 声明全局 `_http http;`，用 `load_dll(libHTTP, #http_lib_init, 1)` 装载。应用可将附加请求头的地址写入 `http.headers`，默认发送英文 Accept-Language。
2. 调用 `http.get(#url)` 或 `http.post(#url, #form, size)`。返回零表示启动失败。POST 使用表单编码，请求行、头和正文合计不得超过 21,131 字节。
3. 循环调用 `http.receive()`，每次处理至多 4096 字节网络数据。`receive_result` 归零表示请求已结束。没有网络进展时，传输超时为 5 秒。
4. 先检查 `http.flags & HTTP_GOT_ALL_DATA`，再检查 `http.status_code`。例如完整的 404 响应也会置位。重定向由应用通过 `http.header_field("location", #buf, sizeof(buf))` 获取目标并决定如何处理。
5. 保存时使用 `content_received` 作为二进制长度。响应缓冲区由对象管理，下一次接收时地址可能改变。`http.stop()` 可以中途取消，也可在完成后释放响应，随后原指针失效。

收到 WebView 的 `-wv 管道读端` 参数时，可用 `http.adopt(reader, info)` 接手当前响应。`reader` 是表示句柄的十进制字符串，`info` 是保持到 `http.stop()` 的 `http_handoff` 变量。接手成功后直接循环调用 `http.receive(true)`。观察到 `FLAG_GOT_HEADER` 后，`info.url`、`info.kind` 和 `http.target()` 分别给出最终地址、处理方式和建议文件名。处理方式 1 表示保存，2 表示保存后交给 KIV。只移交解析正文需要的信息，`header_field` 无法取得原始响应头。接手失败返回零，已有传输保持原状。

每个进程只允许一个活动传输。整包缓冲受进程堆限制，容量上限 32 MiB，含末尾零字节。HTTPS 地址仍依赖 APP.INI 中显式配置的 HTTP 代理，代理可以读取流量。没有原生 TLS。原生库接口见 `user/libhttp/http.h`，支持按块消费响应。

## 对象方法与集合

在“运行”输入 `array`。原版例程先向数组和字典各写入 10,000 项，再显示改动过的三行。预期结果为 `9990 345`、`120 222` 和 `123 Okey`。输入 `collections` 会自动打开 BOARD，展示整数和字符串集合的操作结果。

```sh
python3 -B tools/cmm64.py user/cmm_array/array.c --emit cpp -o /tmp/array.cpp
python3 -B tools/cmm64.py user/cmm_array/array.c --emit asm -o user/cmm_array/core.inc
python3 -B tools/cmm64.py user/cmm_collections/collections.c --emit asm -o user/cmm_collections/core.inc
```

包含对象方法的源码走独立的 C++17 编译路径，不依赖 C++ 标准库。前端可从 `Type::method` 定义补全简单结构体中省略的参数类型，处理函数体前的局部变量和窗口回调前向引用。用 `--emit cpp` 可以查看中间代码。

- `tools/cmm64/objects.hpp` 提供 window、Array、Dictionary、collection_int 和 collection。字典复制键并逐字节比对，值可容纳 64 位地址。字符串集合在 pop、drop 和截断时释放对应副本。容器使用原生进程堆，按大小复用已释放的块。
- 编译器可直接处理 `../lib/patterns/rgb.h` 和 `../lib/patterns/history.h`，包含路径支持两种斜杠。历史记录模块在转换时适配字符串指针、空列表后退和前进分支截断。RGB 模块支持只含连续 EAX 赋值的隐式返回。
- 容器的内存布局已改变。直接访问旧版树节点、字符串偏移表或把对象按固定字节数复制的代码仍须单独迁移。

## 字符串和条件赋值

`../lib/strings.h` 目前提供下列接口。前端也会识别通过原版 GUI 等头文件间接使用这些函数的代码。字符串按字节读取，大小写转换限 ASCII。

| 调用 | 结果 |
| --- | --- |
| `strchr(s,c)` | 第一次出现的地址，未找到或查找零字节返回 0 |
| `strrchr(s,c)` | 最后一次出现的位置，从 1 开始，包含结束零字节，未找到返回 0 |
| `strstr(s,t)` | 匹配起始地址，空模式或未找到返回 0 |
| `strstri(s,t)` | 忽略大小写，返回匹配之后的地址，空模式或未找到返回 0 |
| `strnlen(s,n)` | 最多读取 n 字节的长度 |
| `strncmp(a,b,n)`、`strcmpi(a,b)` | 分别按长度上限比较、忽略大小写比较，相等返回 0 |
| `strlwr(s)`、`replace_char(s,a,b,n)` | 原地转小写、在指定的 n 字节内替换字符 |
| `__isWhite(c)`、`strchrw(s,n)` | 识别空格、制表符、回车、换行，后者返回前 n 字节内首个空白的地址或 0 |
| `chrlnum(s,c,n)` | 统计前 n 字节中 c 的出现次数，遇到字符串结尾停止 |
| `strltrim(s)`、`strrtrim(s)`、`strtrim(s)` | 分别原地去除左侧、右侧或两侧空白 |
| `strcpy(dst,s)`、`strcat(dst,s)`、`chrcat(dst,c)` | 复制、追加字符串、追加单个字节 |
| `strncpy(dst,s,n)` | 最多复制 n 字节，再写入结束零字节 |
| `strncat(dst,s,n)` | 追加到总容量 n 以内，包含结束零字节，按可用空间截短 |

最后五个写入函数接受命名字符或字节数组。可用 `#数组`、`#数组+常数` 或 `#数组+变量` 指定起点，例如 Quark 用 `strcpy(#ss_param+3,#path)` 在 `-p ` 后面接上文件路径。转换器保留数组容量。偏移越界或放不下要求写入的内容时返回 false，保留原数据。成功返回 true。裸地址无法推断可写范围，编译时会报错。

原版 WebView 用 `IF (! url_from_file = strstri(_data, "URL=")) RETURN false;` 查找快捷方式的地址。前端会先给简单变量赋值，再判断结果。保存地址的变量要用 `addr` 或 `--address`，保存 `strrchr` 结果的变量仍用整数。可参考 `tests/stage2-desktop/cmm/shortcut.cmm`。

## 交换和内存访问

`a >< b;` 交换相同宽度的两个可写值，支持变量、成员、数组元素和 DS/ES 访问。两个地址按从左到右的顺序各计算一次。Quark 用它整理反向选区，WebView 用 `DSBYTE[val-1] >< DSBYTE[fixeq];` 还原链接参数中的等号。DS/ES 可以嵌套，支持未对齐的 16、32、64 位读写。调用者负责检查字节地址和可用长度。

## 客机 Base64 示例

镜像保留原版 `cmm_apps/lib/base64.h` 的内容。用客机 C-- 编译器编译并运行示例。

```text
cmm -o /enc.bin /kolibrios/develop/c--/examples/encode.c
term --exec /enc.bin
term --exec /enc.bin /data.bin
```

无参数时输出示例字符串的编码。给出单个文件路径时，在可写 FAT32 卷上分块读入二进制数据并新建同路径加 `.b64` 的文件，已有输出保持原样。本地相对引用可嵌套 16 层，源码总量上限 1 MiB。支持 `:dword` 字符串表和 `inline`。直接作为 DS 或 ES 基址的 dword 形参、独立局部量和简单游标会按地址宽度处理。数组元素和结构成员仍按声明宽度存储，复杂指针关系需显式使用 `addr`。

## 迁移指针

`byte`、`word`、`dword` 和 `qword` 分别占 1、2、4、8 字节。普通整数、颜色和定时器编号继续用 dword。地址和回调占 8 字节。原版源码常把地址也放进 dword，移植时须标出这些变量。可以查看翻译后的 C 代码核实。

```sh
python3 -B tools/cmm64.py tests/stage2-desktop/cmm/base64.h \
  --address data --address buffer --address end --emit c -o /tmp/base64.c
```

`--address` 将指定名字的 dword 声明转为 64 位字节地址，保留按字节加减的语义。`--pointer` 将指定名字的 dword 转为 `char *`。两种标注对本次翻译单元内的同名声明都生效。存在同名不同义的局部变量时，先拆分模块或在源码中显式标类型。生成程序时启用指针截断和 64 位转 32 位隐式缩窄诊断。

## 复用现有模块

`user/webview/tag.cmm` 保留了原版 `browser/engine/tag.h` 的 `_tag::get_next_param`。用 `--address get_next_param` 同时转换方法声明和定义的返回类型，其他参数见 `check-cmm64.py` 的 `tag_flags`。外层 `parse` 和桌面 WebView 共用 `tag-scan.cmm` 里的标签名、注释和结束位置扫描函数。需要独立副本时，`_tag::get_next_param` 从后向前将属性加入两个集合。

WebView 的 CSS 源码在 `user/webview/css-*.cmm`。数值、选择器、背景和 Flex 分别生成汇编，Flex 还包含 Grid 和定位模块。运行 `python3 -B user/webview/generate-css.py` 同步生成文件，再用 fasm2 汇编 `webview.asm`。生成器和宿主测试共用 `css_source.py` 展开本地 C-- 文件，标签扫描和颜色函数分别按各自的指针类型转换。改动结构时需保持与汇编使用的字段偏移一致。

桌面 WebView 的布局和 CSS 选择器通过 `wv_attr_span` 查询同一份 HTML 原文。返回值是原文中的地址和字节长度，页面释放后失效。布尔属性和空字符串的长度为 0，缺失的属性地址为 0。重复属性取第一项。修改 `tag-scan.cmm` 后运行 `python3 -B user/webview/generate-css.py` 更新 `css-selectors.inc`，再用 fasm2 汇编 WebView。

WebView 直接复用 `tools/cmm64/patterns/history.h`。独立翻译 C-- 模块时，`pattern_source()` 从类外定义补全方法声明的参数类型。`user/webview/history-storage.cmm` 提供带页面状态的集合，扩容后原地址可能失效，汇编侧只保存记录下标。`history.cmm` 按每页七条记录生成历史页，分别对链接属性和可见文字做 HTML 转义。点击时仍使用完整原始地址。修改后运行 `python3 -B user/webview/generate-css.py` 重新生成 `history.inc`。

WebView 的 `user/webview/hit.cmm` 将原版 `engine/hit.h` 的 `frag_at` 适配到 20 字节排版记录。生成器将 `records`、`metrics`、`f` 标记为 64 位地址。每次排版时从当前字体取得普通和下沉字符的命中尺寸。返回值是最上层字符的下标，−1 表示继续查找控件和图片。链接和标签都使用这个下标，标签内的链接可独立打开。

`user/webview/form-hit.cmm` 适配原版 `engine/form.h` 的控件命中、手形指针判断和单选框分组。控件地址和表单归属地址为 64 位，坐标、计数和类型仍为 32 位。生成器从模块中的数字常量生成 fasm2 断言，确保字段偏移和 `form-state.inc` 一致。修改这两个命中模块后运行 `python3 -B user/webview/generate-css.py` 更新 `hit.inc`。

`user/webview/find-run.cmm` 复用原版 `engine/hit.h` 的页内查找规则。输入是解码后的 BMP 字符和排版记录。生成器将 `records`、`query`、`hits` 和 `f` 转为 64 位地址，每个命中用两个 32 位下标记录起点和终点后一项。搜索忽略行内图标，遇到换行、分隔线或裁掉的文字时停止匹配。修改后运行 `python3 -B user/webview/generate-css.py` 更新 `find-run.inc`。

WebView 的 `user/webview/colors.cmm` 来自原版 `browser/engine/colors.h`。运行 `python3 -B user/webview/generate-css.py` 时，生成器调用 `translate(..., pointers=('_s',))`，把调色板放进只读区并生成临时头文件。64 位适配层把 CSS 字节区间复制到限长缓冲区，供原版 GetColor 转小写。透明通道、渐变和 rgb() 继续由 64 位代码处理。

`user/webview/keywords.cmm` 复用 `browser/engine/style.h` 的 `css_name_idx` 和 `css_kw`。原版把地址和长度都声明为 dword。生成器把 `_name`、`_v` 转为字符指针，把 `_list`、`p`、`e` 转为 64 位地址，保留 `_n` 的整数宽度。颜色表、表单控件类型和提交方法共用这两个函数。调用表单适配函数前先把属性解码到独立的 16 字节缓冲区，避免将网页原文改成小写。

同一生成器将 `user/webview/special.cmm` 编译成 `special.inc`。该模块按原版 `browser/engine/special.h` 的顺序保留 38 个命名实体，重写了 `GetUnicodeSymbol` 的输出方式。输入为 & 之后的地址和结束地址，返回值高 32 位表示消耗的字节数，低 32 位保存字符。原版用多个 ASCII 字符近似显示的符号在这里保留为 Unicode，方便复制和表单提交。当前要求分号结尾，数字实体限于基本多文种平面。

原始输入取自 `cmm_apps` 提交 `d8a5b5d16d0b94a5c8103af1b562bc676172b529` 的 `examples/window.c`、`lib/gui/checkbox.h`、`examples/array.c`、`examples/collections.c`、`lib/patterns/rgb.h`、`lib/patterns/history.h`、`examples/timers.c`、`template/t.c`、`lib/base64.h` 和 `browser/engine/colors.h`，保留代码内容并清理行尾空白。正常构建不依赖本地参考仓库。

## 支持边界

- 前端处理部分大写控制语句、连写条件、`loop()`、省略重复参数类型、`#变量`、`@函数`、`DSBYTE` 等访问，以及部分方法调用。字符串和注释与代码分开处理。
- `tools/cmm64/runtime.h` 提供窗口创建、基本绘图、事件、按键、鼠标、主题色和定时器。按已实现的函数绑定少量原版头文件。未知头文件和内联汇编会报错。
- 当前运行库仅支持一个窗口，画布上限 480,000 像素，文本支持 6×9 和 8×16 字形。原版 MEMSIZE、窗口样式和字体参数未全部复现。进程信息只提供自身的部分字段。
- 尚缺复杂结构体声明、通用寄存器表达式、LibINI、HTTP、BoxLib 和 PROC_LIB 以外的动态库绑定与大量 GUI、文件和网络接口。上游 DL 和 WebView 尚不能原样整包编译，DLCMM 已针对 64 位接口改写主循环和保存逻辑。原版 32 位二进制不参与执行。
