; Real-mode NTLDR, BOOTMGR and IO.SYS paths into classic KolibriOS.
include 'upstream/mtldr/mtldr.asm'
assert start = 0D256h
assert boot_drive = 0DD98h ; installer patches file offset D98h
assert $ = 0F000h
