# KolibriOS 64

An x86-64 port of KolibriOS, built with fasm2.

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

## Desktop features

- The desktop follows the original English layout with the Home wallpaper, shortcut grid, bottom taskbar and grouped Menu.
- **CHIP-8** runs Tetris. Press Enter to start, use the arrow keys to play, and press Esc to close.
- The system volume uses FAT32. **Files** also opens data volumes formatted as exFAT, EXT, NTFS, or ISO 9660. File operations depend on the volume format.
- **Calendar** browses dates. **Processes** manages application tasks. **Run** launches programs, and **Tinypad** edits and saves text.
- **Timer** shows system uptime. **Base Converter** converts and shifts 64-bit values.
- **Shell** runs file and process commands in **Terminal**, with scrollback and child exit status.
- Apps run together with timer-preempted threads. Drag windows by their title bars and switch between them from the taskbar.
- On physical hardware, UEFI boot selects an available display mode using the monitor's advertised preference when available. In QEMU, drag the window edge to resize the guest while it runs. The desktop keeps its 4:3 aspect ratio.

This software is based in part on the work of the Independent JPEG Group.

[Porting notes and verification](docs/PORTING-32TO64.md)
