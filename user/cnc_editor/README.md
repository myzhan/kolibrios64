# CNC editor

从 APP+ 打开 CncEditor，或在 Files 中打开 .NC 文件。程序使用原版 `programs/other/cnc_editor` 的图标和折线坐标格式。它只编辑文件，不连接机床。

- 左键拖动平移，滚轮以指针为中心缩放，Home 重新居中。滚轮移到命令树时滚动列表。
- 单击树中的命令段后，右键选点，Shift 加右键切换多个点，Ctrl 加左键拖动框选。方向键可分别选中坐标重合的点。
- Enter 编辑单个选中点或新建点。Ctrl+C 复制，Ctrl+V 将最近的文本坐标追加到当前段末尾。Delete 删除选中点，每段至少保留一个点。
- Ctrl+N 新建圆形或矩形，Ctrl+O 打开，Ctrl+S 另存。已有修改时，新建、打开或关闭会询问是否保存。Enter 保存，D 放弃，Esc 取消操作。

NC 文件最多 1 MiB 和 32768 行。点坐标使用 X、Y 顺序，修改后保留至多六位小数。剪贴板单次最多 4096 字节。PNG 导出按整幅路径和每毫米像素数计算，单边上限 4096。

修改 C 代码后运行 `python3 -B tools/gen-cnc-editor.py`，再使用 fasm2 构建镜像。桌面测试使用 `python3 -B tests/stage2-desktop/run-app-checks.py cnc-editor`。
