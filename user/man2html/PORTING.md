# man2html

## 预装应用

`/KOLIBRIOS/UTILS/MAN2HTML` 由 `src/` 中的 C 解析器和 `runtime.c` 构建。直接启动时，程序通过 `/SYS/TERMINAL` 打开自身的实际安装路径。单文件预览调用 `/SYS/NETWORK/WEBVIEW`。旧盘仍可使用 `/PROGRAMS/` 下的 `.BIN` 别名。

- `man2html /demo.man /demo.html` 将 HTML 写到指定文件。路径含空格时用双引号括起。
- `open /demo.man` 或 `man2html /demo.man` 将输出保存为 `/tmp0/1/demo.man.html` 并启动 WebView。同名临时文件会被覆盖。
- 输入为未压缩的 troff 或 mandoc 文本，单文件上限为 8 MiB。支持同目录和手册章节目录之间的 `.so` 引用，最多嵌套 16 层。实际可转换大小还受进程堆和输出卷剩余容量限制。

修改预装版 C 代码后，在仓库根目录运行 `python3 tools/gen-man2html.py`，再按常规流程使用 fasm2 构建。生成的 `core.inc` 包含原生 x86-64 指令和每个进程独立的可写数据初值。文件、控制台和内存分配与 UnRTF 共用 `user/common/document-runtime.h`，修改该头文件后要重新生成这两个应用。

## 在客机中编译原版

`upstream/` 逐字节保留 KolibriOS 提交 `8d5545ae78b17a01ba5580f8ea35e7a8e899e357` 中 `programs/other/man2html` 的四个 C 文件和 `defs.h`，包括 Richard Verhoeven 的授权声明。系统将这五个文件安装到 `/KOLIBRIOS/DEVELOP/TCC/MAN2HTML/`。以下 Shell 命令按原 Tupfile 的顺序编译，假定已有输入文件 `/demo.man`。

```sh
cd /kolibrios/develop/tcc/man2html
run -c tcc -Werror man2html.c cgibase.c abbrev.c strdefs.c -o /stock
cd 0:/
run -c /stock /demo.man /compare.htm
```

原版先以写模式打开输出文件，再打开输入文件。请用独立的新路径保存结果，避免覆盖已有文件。预装版会检查输入、限制引用深度并在转换完成后写入。运行 `python3 tests/stage2-desktop/check-ktcc-man2html.py --bin-dir build/fasm2` 可在临时 FAT32 卷中重编原版，对照两版的 troff 和 BSD mandoc 输出。测试比较正文和索引，跳过格式不同的页尾时间。
