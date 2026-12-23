# 从 Ventoy 镜像提取 UEFI 启动文件

使用 Ventoy 时，直接复制 `build/fasm2/KolibriOS64.img` 到 Ventoy 数据分区。下面的步骤适用于想在 x86-64 UEFI 固件中直接选择启动文件的场景。

## 准备

用 `./build_fasm2.sh` 构建镜像，或使用可信来源提供的同名镜像。工具需要 Python 3 和本仓库中的 FAT32 解析器。在 macOS 或 Linux 挂载准备好的 FAT32 EFI 系统分区，确认挂载点，备份现有文件。工具接受目录路径，不会分区、格式化、修改固件启动项或替换已有文件。它允许先写入临时目录检查布局，因此不会替你判断目标目录是否属于正确的磁盘。

## 安装

将命令中的 `/mnt/esp` 换成已确认的挂载点。按用途选择其中一条命令。

```sh
python3 tools/install-uefi.py --mode disk --target /mnt/esp
python3 tools/install-uefi.py --mode usb --target /mnt/esp
```

| 模式 | 固件启动文件 | KERNEL64.BIN 和 RAMDISK.IMG 所在目录 |
| --- | --- | --- |
| disk | `EFI/KolibriOS64/BOOTX64.EFI` | `EFI/KolibriOS64/` |
| usb | `EFI/BOOT/BOOTX64.EFI` | `EFI/` |

可用 `--image` 指定镜像文件，`--sha256` 指定从可信渠道取得的整盘 SHA-256。工具检查镜像结构、引导程序、内核和桌面盘，写入后读回校验。若检测到同名文件或符号链接，先核实目标位置和原文件用途。安装成功后安全卸载分区。

## 启动

在 x86-64 UEFI 模式下关闭 Secure Boot，USB 模式选择对应启动盘。硬盘模式使用固件的文件启动功能或现有引导管理器，选择表中的独立路径。保留原文件名和目录层级。此方式不需要 BIOS 引导扇区或原版的 MTLDR、MTLD_F32。

桌面盘加载到内存，重启会丢失其中的更改。持久文件应另存到可写磁盘。已在 QEMU 验证两种启动路径及桌面应用启动，尚未在 NEC 小主机上验证。
