# Classic KolibriOS BIOS loaders

The six assembler inputs in `upstream/` preserve the bytes and paths under
`programs/hd_load/` at KolibriOS commit
`8d5545ae78b17a01ba5580f8ea35e7a8e899e357`. The files retain diamond's
authorship notices. The wrappers select the fasm2 binary format where
needed and assert the externally visible offsets. Both loaders start a
classic real-mode `KERNEL.MNT`. KolibriOS64 uses its own EFI boot path.

## Build

Run `boot/legacy/build.sh` from the repository root with the same fasm2
checkout and bootstrapped host as `build_fasm2.sh`. Override `FASM2_DIR`
and `FASMG` to select another checkout and host executable. The script
creates three ordinary files under `build/legacy/` and leaves disk images
and devices untouched.

| File | Bytes | Role |
| --- | ---: | --- |
| `MTLDR` | 8192 | Hard disk loader for MBR partitions with FAT32 or NTFS |
| `BOOT_F32` | 512 | FAT32 volume boot record template |
| `MTLD_F32` | 1182 | FAT32 second stage loaded by `BOOT_F32` |

## BIOS test inputs

For the NTLDR entry, place all of `MTLDR` at `0D00:0000` and start at
`0D00:0256`. The original register convention specifies ES = 0D00h,
DS = 07C0h, SS = 0, ESP = 7C00h and ESI = EDI = EBP = 0. The loader
scans the disk identified by the byte at file offset D98h (default 80h).
The BOOTMGR entry at `0000:7C00` copies the full 8192 bytes to
`0D00:0000` with DI = 0 and DF clear. The IO.SYS entry at offset
0100h retains its interactive prompt.

For a FAT32 test volume with 512-byte sectors, preserve the volume's BPB
and extended fields at offsets 03h through 59h inclusive when using
`BOOT_F32`. Place `MTLD_F32` in the root as an 8.3 file. Enter the
volume boot record at `0000:7C00` with DL set to the BIOS drive number.
An active partition entry at DS:SI supplies the starting LBA, otherwise
the BPB hidden-sector count applies. The BIOS needs INT 13h extended reads.
The volume boot record loads the second stage at `0000:8000`. It leaves
the boot record, scratch fields at 7A00h and FAT sector cache at 7E00h
resident. The second stage calls the routines checked by `fat32-abi.inc`.

Both paths expect `KOLIBRI.IMG` in the volume root. A standard test
input is a 1.44 MiB FAT12 image containing `KERNEL.MNT` in its root.
The loader copies the image to physical address 100000h and transfers
control to `1000:0000` with AX = 4C4Bh. DS:SI points to the loader
block with a version byte of 1, a flags word of 1 and a far pointer
to the first-sector write callback. The FAT32 second stage supplies
a null pointer. A read-only boot probe can inspect these fields without
calling the callback.
