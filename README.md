# KolibriOS 64

An x86-64 port of KolibriOS, built with fasm2.

Applications and driver services run as native x86-64 `K64APP01` images.
The SDK uses ELF64 objects and archives as linker inputs. The kernel
does not run Linux ELF executables or original 32-bit `MENUET01` binaries.
Cross-compilers such as TCC-I386 are themselves native x86-64 programs.

![KolibriOS 64 desktop after boot](docs/desktop-current.png)

## Run on macOS

Install Python 3 and QEMU, and place the project's fasm2 checkout beside
this repository or set `FASM2_DIR`. The launcher builds and boots the same UEFI image used by Ventoy.

```sh
python3 tools/run-qemu-debug.py --desktop
```

## Boot with Ventoy

Run `./build_fasm2.sh` to build the desktop image without launching QEMU.
Copy `build/fasm2/KolibriOS64.img` to
the large data partition on your Ventoy USB drive. Boot the USB in **x86-64
UEFI** mode with Secure Boot off and select **KolibriOS64.img**.
In both QEMU and Ventoy, the desktop runs from RAM and changes on the system
volume last until reboot.

[Install directly on a mounted FAT32 EFI partition](docs/UEFI-INSTALL.md)

The desktop uses USB HID keyboards and mice. See the [NEC small PC guide](docs/NEC8.md) for USB diagnostics and 4K DisplayPort checks.

## Desktop features

- The desktop follows the original English layout with the Home wallpaper, shortcut grid, bottom taskbar and grouped Menu.
- **CHIP-8** runs Tetris. Press Enter to start, use the arrow keys to play, and press Esc to close.
- The system volume uses FAT32. **Files** also opens data volumes formatted as exFAT, EXT, NTFS, or ISO 9660. File operations depend on the volume format.
- **Calendar** browses dates and sets the system clock. **Processes** manages application tasks. **Run** launches programs, and **Tinypad** edits and saves text.
- **Timer** shows system uptime. **Base Converter** converts and shifts 64-bit values.
- **Shell** runs file and process commands in **Terminal**, with scrollback and child exit status.
- Apps run together with timer-preempted threads. Drag windows by their title bars and switch between them from the taskbar.
- UEFI uses the monitor's preferred resolution when available. In **Video Mode**, press **F6** to match the desktop to the display or follow QEMU VirtIO window resizing. Press **F6** again to restore the default 1024×768 desktop. On GOP, **Ctrl+Alt+F9** cycles **Fit**, **Fill**, and **Safe Area**.
- On 16:9 GOP displays, **Fill** and **Safe Area** use the complete 16:9 Home wallpaper instead of stretching the old 4:3 crop. To use a custom widescreen wallpaper, open a 16:9 image in **KIV** and press **W** or click **Wall**.

This software is based in part on the work of the Independent JPEG Group.

[Porting notes and verification](docs/PORTING-32TO64.md)
