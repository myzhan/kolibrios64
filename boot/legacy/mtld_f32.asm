; BIOS FAT32 second stage. The VBR supplies the disk I/O routines.
include 'upstream/usb_boot/mtldr.asm'
include 'fat32-abi.inc'
assert start = 8000h
assert write1st = 0
assert $ <= 10000h
