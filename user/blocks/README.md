# Blocks

原生 x86-64 积木模型查看器，参照 `programs/bcc32/games/blocks/blocks.cpp`，通过 `/LIB/TINYGL.K64` 绘制。APP+ 的 Blocks 打开模型目录，选中 BJS 后按 Enter。直接运行 `/PROGRAMS/BLOCKS.BIN` 时默认显示单个黄色积木。

- Open、F3 或 O 键选择模型。方向键或拖动模型可旋转，滚轮或 +/- 缩放。
- 滑块选择装配步骤，Home 和 End 跳到首尾。空格切换只显示当前步骤。Esc 退出。
- 拖动右下角调整窗口，最小客户区为 450×109。改变尺寸时保留模型、视角、缩放和装配步骤，按新尺寸重建颜色缓冲区、深度缓冲区和显示列表。

只读取 BJS 的颜色常量和 `model_list`，不执行脚本或播放 `model_animat`。上限为 128 KiB、2048 块积木、32 个颜色常量。

在仓库根目录执行下列命令。生成和宿主测试需要相邻的原版 `kolibrios` 仓库。QEMU 测试读取最近构建的桌面镜像。

```sh
python3 -B tools/gen-tinygl.py --blocks
python3 -B user/blocks/check.py
python3 -B tests/stage2-desktop/run-app-checks.py blocks
```
