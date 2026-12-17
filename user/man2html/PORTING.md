# man2html

解析器来自 KolibriOS 的 `programs/other/man2html`，保留 Richard Verhoeven 在 `src/man2html.c` 中的授权声明。修改 C 代码后在仓库根目录运行 `python3 tools/gen-man2html.py`，再按常规流程使用 fasm2 构建。生成的 `core.inc` 包含原生 x86-64 指令和每个进程独立的可写数据初值。

- `man2html /demo.man /demo.html` 将 HTML 写到指定文件。路径含空格时用双引号括起。
- `open /demo.man` 或 `man2html /demo.man` 将输出保存为 `/tmp0/1/demo.man.html` 并启动 WebView。同名临时文件会被覆盖。
- 输入为未压缩的 troff 或 mandoc 文本，单文件上限为 8 MiB。支持同目录和手册章节目录之间的 `.so` 引用，最多嵌套 16 层。实际可转换大小还受进程堆和输出卷剩余容量限制。

文件、控制台和内存分配与 UnRTF 共用 `user/common/document-runtime.h`。修改该头文件后要重新生成这两个应用。
