# Blocks

原生 x86-64 积木模型查看器，由原版 C++ 与 K64 适配层共同编译，通过 `/LIB/TINYGL.K64` 绘制。APP+ 的 Blocks 打开模型目录，选中 BJS 后按 Enter。直接运行 `/PROGRAMS/BLOCKS.BIN` 时默认显示单个黄色积木。

- Open、F3 或 O 键选择模型。方向键或拖动模型可旋转，滚轮或 +/- 缩放。
- 滑块选择装配步骤，Home 和 End 跳到首尾。空格切换只显示当前步骤。Esc 退出。
- 拖动右下角调整窗口，最小客户区为 450×109。改变尺寸时保留模型、视角、缩放和装配步骤，按新尺寸重建颜色缓冲区、深度缓冲区和显示列表。

只读取 BJS 的颜色常量和 `model_list`，不执行脚本或播放 `model_animat`。上限为 128 KiB、2048 块积木、32 个颜色常量。

`upstream/blocks.cpp` 逐字节保留自 `programs/bcc32/games/blocks/blocks.cpp`。生成器在临时副本中选取原版灯光、显示列表、层级变换、装配步骤筛选和输入处理。原版 `BlockList`、`SetLight` 与 `compile_list` 直接编译，`k64/blocks.patch` 将其余函数接到系统现有接口。`k64/app.cpp` 保留 `blocks_main` 的 C 调用约定，负责事件、工具栏和 TinyGL 上下文。`blocks.c` 的几何读取、BJS 校验与窗口调整逻辑同时供原生程序和 C11 检查使用。

在仓库根目录执行下列命令。生成使用 LLVM 18 和相邻原版 `kolibrios` 仓库的 TinyGL 头文件。`tools/gen-tinygl.py --blocks` 也使用相同的 C++ 编译入口。QEMU 测试读取最近构建的桌面镜像。

```sh
python3 -B tools/gen-blocks.py --clang clang-18
python3 -B tools/gen-blocks.py --clang clang-18 --check
python3 -B user/blocks/check.py
python3 -B tests/stage2-desktop/run-app-checks.py blocks
```
