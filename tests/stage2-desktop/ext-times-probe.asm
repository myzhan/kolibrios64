use64
include '../../user/common/file-info.inc'
include '../../user/common/file-write.inc'
include '../../user/common/disk.inc'

org 0x100400000
        db 'K64APP01'
        dd 24, start - 0x100400000
        dq 0

virtual at 0x100600000
info rb FILE_INFO_SIZE
status dq 2
end virtual

macro set_times path,record,mask,expected
        inc     ebx
        lea     rsi,[path]
        lea     rdx,[record]
        mov     r10d,mask
        mov     edi,MUTATE_SET_FILE_INFO
        mov     eax,11
        syscall
        cmp     rax,expected
        jne     report
end macro

macro get_times path,accessed,modified
        inc     ebx
        lea     rsi,[path]
        lea     rdx,[info]
        mov     edi,MUTATE_GET_FILE_INFO
        mov     eax,11
        syscall
        test    rax,rax
        jnz     report
        cmp     word [info+FILE_INFO_ACCESSED],accessed
        jne     report
        cmp     dword [info+FILE_INFO_MODIFIED],modified
        jne     report
end macro

macro fat_date year,month,day
        dw      ((year-1980)*512 + month*32 + day)
end macro

OLD_ATIME = (2024-1980)*512 + 2*32 + 28
OLD_MTIME = ((2024-1980)*512 + 2*32 + 29) shl 16 + 12*2048 + 34*32 + 28
EXT2_ATIME = (2036-1980)*512 + 2*32 + 29
EXT2_MTIME = ((2037-1980)*512 + 12*32 + 31) shl 16 + 23*2048 + 58*32 + 29
EXT4_ATIME = (2100-1980)*512 + 3*32 + 1
EXT4_MTIME = ((2099-1980)*512 + 12*32 + 31) shl 16 + 3*2048 + 4*32 + 3
BOTH_TIMES = FILE_INFO_SET_ACCESSED or FILE_INFO_SET_MODIFIED

start:
        xor     ebx,ebx
        inc     ebx
        mov     edi,SYSTEM_VOLUME_SPACE
        mov     esi,3                  ; read-only EXT4 with a journal
        mov     eax,13
        syscall
        cmp     rax,64*4096
        jne     report
        cmp     rdx,24*4096
        jne     report
        set_times ext2_file,invalid,BOTH_TIMES,-1
        set_times ext2_file,ext4_info,BOTH_TIMES,-10
        get_times ext2_file,OLD_ATIME,OLD_MTIME
        set_times ext2_alias,ext2_info,BOTH_TIMES,0
        get_times ext2_file,EXT2_ATIME,EXT2_MTIME
        set_times ext2_immutable,ext2_info,BOTH_TIMES,-5
        set_times ext2_file,ext2_info,FILE_INFO_SET_CREATED,-6
        set_times ext4_alias,ext4_info,FILE_INFO_SET_MODIFIED,0
        get_times ext4_file,(2100-1980)*512 + 2*32 + 28,EXT4_MTIME
        set_times ext4_file,ext4_info,FILE_INFO_SET_ACCESSED,0
        get_times ext4_alias,EXT4_ATIME,EXT4_MTIME
        set_times journaled_file,ext4_info,BOTH_TIMES,-5
        xor     ebx,ebx
report:
        mov     [status],rbx
        mov     [status+8],rax
        mov     edi,MUTATE_WRITE_FILE
        lea     rsi,[marker]
        lea     rdx,[status]
        mov     r10d,16
        mov     eax,11
        syscall
        mov     edi,ebx
        xor     eax,eax
        syscall

ext2_info:
        dd      0,0
        dw      EXT2_ATIME,0
        dd      EXT2_MTIME
ext4_info:
        dd      0,0
        dw      EXT4_ATIME,0
        dd      EXT4_MTIME
invalid:
        dd      0,0
        fat_date 2036,2,29
        dw      0
        dd      ((2100-1980)*512 + 2*32 + 29) shl 16
ext2_file db '1:/sample/Direct-and-indirect.txt',0
ext2_alias db '1:/sample/alias.txt',0
ext2_immutable db '1:/sample/writable.bin',0
ext4_file db '2:/sample/Wide-extent.txt',0
ext4_alias db '2:/sample/alias.txt',0
journaled_file db '3:/sample/Wide-extent.txt',0
marker db '0:/EXTTIMES.OK',0
