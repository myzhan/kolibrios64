# Free Pascal 示例的 x86-64 移植

两份程序分别移自原版 `programs/develop/fp/examples/src/example.pp` 和 `ray.pp`。在 KolibriOS64 中用原生 XD Pascal 的 `X64.KEX` 编译对应的 `.PAS`，依赖随编译器提供的 `System`、`KolibriOS` 和 `STARTUP.BIN`。

* **EXAMPLE** 显示俄文标题和按键提示。按数字 1 至 9 可听到不同音高，点击关闭按钮退出。字符高四位指定八度，低四位为 1 至 12 时播放，时长为 15 个时钟滴答。
* **RAY** 先显示随机生成的等离子高度图。按任意键进入地形视图，左右键每次旋转 13 度，上下键前进和后退，Esc 退出。保留原版 128 色调色板和 320×200 画面，采用原生 BGRX 位图接口。

`example.pas` 用 UTF-8 显示标题和正文。`ray.pas` 保留原版 CP866 字符串及 6×9 字体，修改时请保留其编码。
