# TinyPy 1.2+SVN for KolibriOS64

从桌面运行以下命令。程序会打开 TERM，在系统内编译并运行脚本。

```text
/programs/tinypy.bin /kolibrios/develop/tinypy/hello.py
```

支持带双引号的参数。`ARGV[0]` 是脚本路径，`ARGV[1]` 起为用户参数。导入模块时先查 VM 缓存，再查脚本目录和当前目录下的 `.py`。编译结果保留在内存中。

本版复用 KolibriOS 的 `programs/develop/tinypy/tinypy/tinypy.c` 和 `bc.c`。四份原始字节码分别实现 tokenize、parse、encode 和 py2bc。移植修改包括 64 位数值及列表边界处理、异常恢复、文件读写、内存分配和数学函数。解释器与数学测试的授权见 [LICENSE.txt](LICENSE.txt)。内嵌的 TinyPy 脚本实现了 bitwise 的无符号 32 位运算接口。

已包含 `sys`、`math`、`bitwise`、`file`、`random`、`re` 和 `ksys`。文件支持打开、读写和关闭，单次加载最多 1 MiB。暂未移植 pygame 和 socket。

## 图形脚本

从桌面“运行”启动原版 Clicker 示例。点击按钮增加数字，点击标题栏关闭按钮退出。

```text
/programs/tinypy.bin --gui /kolibrios/develop/tinypy/clicker.py
```

`--gui` 让脚本直接拥有窗口。TERM 下的子进程无法创建独立窗口。图形模式下请用 `ksys.debug_print` 向调试板输出信息。窗口使用桌面装饰，尺寸按客户区计算。原版 `create_button(x, y, height, width, id, color)` 的高度在宽度之前。一次重绘最多注册 256 个按钮，`get_event()` 返回 1 表示重绘、2 表示按键、3 表示按钮。关闭按钮编号为 1。

## 随机数与正则表达式

`random` 沿用上游 MT19937、分布函数和 625 项状态向量，支持 seed、setstate、jumpahead 和 shuffle。`re` 默认采用 Emacs 语法，也可在编译时选择其他语法。模式长度上限为 4096 字节，每次匹配或批量检索最多执行 1000 万条正则指令。

```python
import random
import re

random.seed(5489)
print(random.random())
rx = re.compile("([a-z]+)([0-9]+)", re.AWK_SYNTAX)
m = rx.search("test42")
print(m.group(1), m.group(2))
```

TinyPy 只实现部分 Python 语法，适合运行受信任的 TinyPy 源码。

仓库已包含汇编产物 `core.inc`。修改移植层或更新上游后，在仓库根目录重新生成并按常规流程汇编 `tinypy.asm`。

```sh
python3 -B user/tinypy/generate.py --source ../kolibrios
python3 -B tests/stage2-desktop/check-tinypy.py --bin-dir build/fasm2
```

测试使用私有 FAT32 磁盘，其中 `test_math.py` 来自上游 `std_modules/math/tests.py`，`tests/rng.py` 来自 `std_modules/random/tests.py`，`tests/regex.py` 和 `tests/testsuite.py` 来自 `std_modules/re/`。
