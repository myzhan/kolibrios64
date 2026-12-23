# Kolibri meForth x64

从桌面运行 `/PROGRAMS/MEFORTH.BIN`。可追加一个脚本路径，执行完会进入交互模式。输入 `WORDS` 查看词典，`.S` 查看栈，`BYE` 退出。

```forth
: sq DUP * ;
12 sq .
: fact DUP 2 < IF DROP 1 ELSE DUP 1- RECURSE * THEN ;
10 fact .
INCLUDE /SYS/LOCALS.F
: sum 2 LOC 32 !1 10 !2 @1 @2 + UNLOC ;
sum .
```

三次输出依次为 144、3628800 和 42。启动时加载原版 `/SYS/AUTOLOAD.F`，随后修正其中相对路径会重复拼接的问题。`pwd` 显示脚本目录，`cd work` 让 `INCLUDE more.f` 从该目录下的 `work/` 读取文件。

## 图形与声音示例

从桌面启动 meForth 后输入以下两行。

```forth
INCLUDE /SYS/EXAMPLE.F
new_me
```

示例加载 `/SYS/MENUET.F`。按字母键会显示按键并通过 PC 扬声器发声。按反引号切换到控制台，再按反引号恢复图形，按其他键回到交互提示符。点击右上方的蓝色方块关闭应用。

窗口、文本、按钮、事件和声音分别使用原生词 `K-WND`、`K-PRINT`、`K-BUTTON`、`K-EVENT` 和 `K-NOTE`。`K-KEY` 和 `K-BTN` 读取事件数据，`WINDOW` 恢复原来的控制台。图形窗口借用桌面控制台的画布，尺寸范围为 128×32 至 640×384。附加到 TERM 时仅支持文本交互。示例保留原版 CP866 编码的俄文。

本版采用 64 位整数单元，地址为 128 KiB 数据区内的偏移。每个源文件最多 64 KiB，嵌套输入最多 6 层。冒号定义编译为内部指令。暂不支持 x86 汇编词、原 32 位系统调用、浮点及直接操作图形硬件的示例。
