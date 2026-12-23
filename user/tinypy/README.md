# TinyPy 1.2+SVN for KolibriOS64

从桌面运行以下命令。程序会打开 TERM，在系统内编译并运行脚本。

```text
/programs/tinypy.bin /kolibrios/develop/tinypy/hello.py
```

支持带双引号的参数。`ARGV[0]` 是脚本路径，`ARGV[1]` 起为用户参数。导入模块时先查 VM 缓存，再查脚本目录和当前目录下的 `.py`。编译结果保留在内存中。

本版复用 KolibriOS 的 `programs/develop/tinypy/tinypy/tinypy.c` 和 `bc.c`。四份原始字节码分别实现 tokenize、parse、encode 和 py2bc。移植修改包括 64 位数值及列表边界处理、异常恢复、文件读写、内存分配和数学函数。解释器与数学测试的授权见 [LICENSE.txt](LICENSE.txt)。内嵌的 TinyPy 脚本实现了 bitwise 的无符号 32 位运算接口。

支持 `sys`、`math`、`bitwise` 和 `file` 的打开、读写及关闭操作。单次加载文件最多 1 MiB。暂未移植 random、re、ksys、pygame 和 socket。TinyPy 只实现部分 Python 语法，适合运行受信任的 TinyPy 源码。

仓库已包含汇编产物 `core.inc`。修改移植层或更新上游后，在仓库根目录重新生成并按常规流程汇编 `tinypy.asm`。

```sh
python3 -B user/tinypy/generate.py --source ../kolibrios
python3 -B tests/stage2-desktop/check-tinypy.py --bin-dir build/fasm2
```

测试使用私有 FAT32 磁盘，其中 `test_math.py` 来自上游 `std_modules/math/tests.py`。
