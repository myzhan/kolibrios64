; VBR template. Bytes 3..59h are filled from the volume's FAT32 BPB.
format binary
use16
include 'upstream/usb_boot/BOOT_F32.ASM'
relative_read = read
include 'fat32-abi.inc'
assert fat_start = 7A00h
assert data_start = 7A04h
assert boot_drive = 7A08h
assert $ = 7E00h
load entry_word word from 7C00h
load signature_word word from 7DFEh
assert entry_word = 58EBh
assert signature_word = 0AA55h
