use64
include '../../user/common/file-info.inc'
include '../../user/common/file-write.inc'
include '../../user/common/dirent.inc'
include '../../user/common/disk.inc'

org 0x100400000
        db 'K64APP01'
        dd 24, start - 0x100400000
        dq 0

virtual at 0x100600000
result rb 64
dir_entry rb UTF8_DIRENT_LONG_SIZE
end virtual

start:
if defined EXT_UNWRITTEN_PROBE
        jmp     probe_unwritten
end if
if defined EXT_GROWTH_PROBE
        jmp     probe_growth
end if
        mov     dword [result+4],0x5a5a5a5a
        lea     rdx,[result]
        mov     r10d,4
        call    short_link
        cmp     rax,3
        jne     .failed
        cmp     dword [result],'sam'
        jne     .failed
        cmp     dword [result+4],0x5a5a5a5a
        jne     .failed

        xor     edx,edx
        xor     r10d,r10d
        call    short_link
        test    rax,rax
        jnz     .failed

        mov     edx,1
        mov     r10d,64
        call    short_link
        cmp     rax,-11
        jne     .failed

        mov     edi,MUTATE_READ_LINK
        lea     rsi,[ext2_file]
        lea     rdx,[result]
        mov     r10d,64
        mov     eax,11
        syscall
        cmp     rax,-1
        jne     .failed

        mov     edi,MUTATE_GET_FILE_INFO
        lea     rsi,[ext4_file]
        lea     rdx,[result]
        mov     eax,11
        syscall
        test    rax,rax
        jnz     .failed
        cmp     dword [result+FILE_INFO_CREATED],((2020-1980)*512+2*32+29)*65536+23*2048+59*32+29
        jne     .failed
        cmp     byte [result+FILE_INFO_CREATE_FRACTION],175
        jne     .failed
        cmp     dword [result+FILE_INFO_MODIFIED],((2100-1980)*512+3*32+1)*65536+2048+2*32+1
        jne     .failed
        cmp     word [result+FILE_INFO_ACCESSED],(2100-1980)*512+2*32+28
        jne     .failed

        ; The first directory record is the same ext4 inode as GET_FILE_INFO.
        lea     rdi,[ext4_parent]
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      .failed
        mov     ebx,eax
        mov     esi,eax
        mov     edi,SYSTEM_READDIR_UTF8_LONG
        lea     rdx,[dir_entry]
        mov     r10d,UTF8_DIRENT_LONG_SIZE
        mov     eax,13
        syscall
        cmp     rax,UTF8_DIRENT_LONG_SIZE
        jne     .failed
        cmp     dword [dir_entry+UTF8_DIRENT_NAME],'Wide'
        jne     .failed
        mov     eax,dword [result+FILE_INFO_CREATED]
        cmp     dword [dir_entry+UTF8_DIRENT_CREATED],eax
        jne     .failed
        mov     eax,dword [result+FILE_INFO_ACCESSED]
        cmp     dword [dir_entry+UTF8_DIRENT_ACCESSED],eax
        jne     .failed
        mov     edi,ebx
        mov     eax,6
        syscall
        test    rax,rax
        jnz     .failed

        lea     rdi,[ext2_file]
        lea     rsi,[result]
        mov     eax,8
        syscall
        test    rax,rax
        jnz     .failed
        cmp     dword [result+FILE_STAT_MODIFIED],((2024-1980)*512+2*32+29)*65536+12*2048+34*32+28
        jne     .failed

        lea     rsi,[ext2_alloc_file]
        mov     r9d,(12+256+256*256)*1024 ; triple-indirect needs four free blocks
        call    overwrite
        cmp     rax,-2
        jne     .failed
        test    rdx,rdx
        jnz     .failed

        lea     rdi,[ext4_file]
        mov     r8d,8192               ; preallocated blocks initially read as zero
        call    read_zeros
        test    eax,eax
        jnz     .failed

        lea     rsi,[journaled_file]
        mov     r9d,12
        call    overwrite
        cmp     rax,-5
        jne     .failed
        test    rdx,rdx
        jnz     .failed

        lea     rsi,[ext2_write_file]
        mov     r9d,1020
        call    overwrite
        test    rax,rax
        jnz     .failed
        cmp     rdx,payload_bytes
        jne     .failed

        lea     rsi,[ext4_write_file]
        mov     r9d,4092
        call    overwrite
        test    rax,rax
        jnz     .failed
        cmp     rdx,payload_bytes
        jne     .failed

        ; Grow EXT2 across indirect regions and read zeros after the old EOF.
        lea     rsi,[ext2_write_file]
        mov     edx,1048600
        call    resize
        test    rax,rax
        jnz     .failed
        lea     rdi,[ext2_write_file]
        mov     r8d,1048584
        call    read_zeros
        test    eax,eax
        jnz     .failed
        lea     rsi,[ext2_write_file]
        mov     edx,2028
        call    resize
        test    rax,rax
        jnz     .failed

        ; Extend within an existing physical block, leaving a zero-filled gap.
        lea     rsi,[ext4_write_file]
        mov     r9d,8176
        call    overwrite
        test    rax,rax
        jnz     .failed
        cmp     rdx,payload_bytes
        jne     .failed

        ; Both length and seek are 64-bit, including on already open handles.
        lea     rdi,[ext4_write_file]
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      .failed
        mov     ebx,eax
        lea     rsi,[ext4_write_file]
        mov     rdx,0x100020003
        call    resize
        test    rax,rax
        jnz     .failed
        lea     rdi,[ext4_write_file]
        lea     rsi,[result]
        mov     eax,8
        syscall
        test    rax,rax
        jnz     .failed
        mov     rax,0x100020003
        cmp     qword [result],rax
        jne     .failed
        mov     r13d,ebx
        mov     r14,0x10001fff3
        call    check_fd_zeros
        test    eax,eax
        jnz     .failed
        lea     rsi,[ext4_write_file]
        mov     edx,8191
        call    resize
        test    rax,rax
        jnz     .failed
        mov     edi,ebx
        lea     rsi,[result]
        mov     edx,16
        mov     eax,5
        syscall
        test    rax,rax
        jnz     .failed
        mov     edi,ebx
        mov     eax,6
        syscall

        ; Initialized preallocation beyond the old EOF must be cleared.
        lea     rsi,[gap_file]
        mov     edx,24576
        call    resize
        test    rax,rax
        jnz     .failed
        lea     rdi,[gap_file]
        mov     r8d,16384
        call    read_zeros
        test    eax,eax
        jnz     .failed
        lea     rsi,[ext2_alloc_file]
        mov     r9d,1020
        call    overwrite
        test    rax,rax
        jnz     .failed
        cmp     rdx,payload_bytes
        jne     .failed

        lea     rsi,[ext2_alloc_file]
        mov     r9d,2048               ; allocated the last free block
        call    overwrite
        cmp     rax,-2
        jne     .failed
        test    rdx,rdx
        jnz     .failed
        mov     edi,SYSTEM_VOLUME_SPACE
        mov     esi,1
        mov     eax,13
        syscall
        cmp     rax,64*1024
        jne     .failed
        test    rdx,rdx
        jnz     .failed

        lea     rsi,[ext4_alloc_file]
        mov     r9d,4092
        call    overwrite
        test    rax,rax
        jnz     .failed
        cmp     rdx,payload_bytes
        jne     .failed

        ; Reuse both reclaimed blocks as a single indirect table and data.
        lea     rsi,[ext2_alloc_file]
        xor     edx,edx
        call    resize
        test    rax,rax
        jnz     .failed
        mov     edi,SYSTEM_VOLUME_SPACE
        mov     esi,1
        mov     eax,13
        syscall
        cmp     rax,64*1024
        jne     .failed
        cmp     rdx,2*1024
        jne     .failed
        lea     rsi,[ext2_alloc_file]
        mov     r9d,13*1024+20
        call    overwrite
        test    rax,rax
        jnz     .failed
        cmp     rdx,payload_bytes
        jne     .failed
        lea     rdi,[ext2_alloc_file]
        mov     r8d,13*1024
        call    read_zeros
        test    eax,eax
        jnz     .failed

        lea     rdi,[ext2_alloc_file]
        mov     r8d,13*1024+20
        call    read_payload
        test    eax,eax
        jnz     .failed

        lea     rsi,[ext2_alloc_file]
        mov     edx,12*1024
        call    resize
        test    rax,rax
        jnz     .failed

        ; With one free block left, requesting both table and data fails
        ; without reserving either. The following direct write uses it.
        lea     rsi,[ext2_alloc_file]
        lea     rdx,[payload]
        mov     r9d,1020
        mov     r10d,4
        mov     edi,MUTATE_WRITE_AT
        mov     eax,11
        syscall
        test    rax,rax
        jnz     .failed
        cmp     rdx,4
        jne     .failed
        lea     rsi,[ext2_alloc_file]
        mov     r9d,13*1024
        call    overwrite
        cmp     rax,-2
        jne     .failed
        test    rdx,rdx
        jnz     .failed
        lea     rsi,[ext2_alloc_file]
        xor     edx,edx
        call    resize
        test    rax,rax
        jnz     .failed
        lea     rsi,[ext2_alloc_file]
        mov     r9d,1020
        call    overwrite
        test    rax,rax
        jnz     .failed
        cmp     rdx,payload_bytes
        jne     .failed

        ; Remove the tail block of a merged inline extent and allocate again.
        lea     rsi,[ext4_alloc_file]
        mov     edx,4096
        call    resize
        test    rax,rax
        jnz     .failed
        lea     rsi,[ext4_alloc_file]
        mov     r9d,4092
        call    overwrite
        test    rax,rax
        jnz     .failed
        cmp     rdx,payload_bytes
        jne     .failed

        ; Convert an inline unwritten extent and verify its initialized data.
        lea     rsi,[gap_file]
        mov     r9d,5*4096+16
        call    overwrite
        test    rax,rax
        jnz     .failed
        cmp     rdx,payload_bytes
        jne     .failed
        lea     rdi,[gap_file]
        mov     r8d,5*4096
        call    read_zeros
        test    eax,eax
        jnz     .failed
        lea     rdi,[gap_file]
        mov     r8d,5*4096+16
        call    read_payload
        test    eax,eax
        jnz     .failed

        ; Drop blocks from the preallocated extents.
        lea     rsi,[gap_file]
        mov     edx,100
        call    resize
        test    rax,rax
        jnz     .failed

        lea     rsi,[bad_extent]
        xor     edx,edx
        call    resize
        cmp     rax,-9                  ; invalid leaf checksum
        jne     .failed

        ; Write above 4 GiB through three pointer tables, then populate
        ; a second slot in the same leaf. Partial truncation retains the
        ; first slot. A full truncation releases the complete branch.
        lea     rsi,[legacy_map]
        mov     r9,legacy_triple+20
        call    overwrite
        test    rax,rax
        jnz     .failed
        cmp     rdx,payload_bytes
        jne     .failed
        lea     rsi,[legacy_map]
        mov     r9,legacy_triple+4096+20
        call    overwrite
        test    rax,rax
        jnz     .failed
        cmp     rdx,payload_bytes
        jne     .failed
        lea     rdi,[legacy_map]
        mov     r8,legacy_triple+4096+20
        call    read_payload
        test    eax,eax
        jnz     .failed
        lea     rsi,[legacy_map]
        mov     rdx,legacy_triple+4096
        call    resize
        test    rax,rax
        jnz     .failed
        lea     rdi,[legacy_map]
        mov     r8,legacy_triple+20
        call    read_payload
        test    eax,eax
        jnz     .failed
        lea     rsi,[legacy_map]
        xor     edx,edx
        call    resize
        test    rax,rax
        jnz     .failed

        ; Reuse the reclaimed blocks through a double-indirect mapping.
        lea     rsi,[legacy_map]
        mov     r9d,legacy_double+20
        call    overwrite
        test    rax,rax
        jnz     .failed
        cmp     rdx,payload_bytes
        jne     .failed
        lea     rdi,[legacy_map]
        mov     r8d,legacy_double+20
        call    read_payload
        test    eax,eax
        jnz     .failed
        lea     rsi,[legacy_map]
        xor     edx,edx
        call    resize
        test    rax,rax
        jnz     .failed

        ; A busy child prevents a recursive delete before any unlink.
        lea     rsi,[guard_tree]
        mov     edi,1
        mov     eax,11
        syscall
        test    rax,rax
        jnz     .failed
        lea     rsi,[guard_file]
        lea     rdx,[payload]
        mov     edi,MUTATE_WRITE_FILE
        mov     r10d,payload_bytes
        mov     eax,11
        syscall
        test    rax,rax
        jnz     .failed
        lea     rdi,[guard_file]
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      .failed
        mov     ebx,eax
        call    remove_guard_tree
        cmp     rax,-12
        jne     .failed
        lea     rdi,[guard_file]
        xor     r8d,r8d
        call    read_payload
        test    eax,eax
        jnz     .failed
        mov     edi,ebx
        mov     eax,6
        syscall
        call    remove_guard_tree
        test    rax,rax
        jnz     .failed

        ; A final link is pinned by a live descriptor. Release the
        ; descriptor and confirm that data and inode can both be removed.
        lea     rsi,[disposable_file]
        lea     rdx,[payload]
        mov     r10d,payload_bytes
        mov     edi,MUTATE_WRITE_FILE
        mov     eax,11
        syscall
        test    rax,rax
        jnz     .failed
        lea     rdi,[disposable_file]
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      .failed
        mov     ebx,eax
        call    remove_disposable
        cmp     rax,-12
        jne     .failed
        mov     edi,ebx
        mov     eax,6
        syscall
        call    remove_disposable
        test    rax,rax
        jnz     .failed

        lea     rsi,[marker]
        lea     rdx,[one]
        mov     edi,MUTATE_WRITE_FILE
        mov     r10d,1
        mov     eax,11
        syscall
        test    rax,rax
        jnz     .failed
        xor     edi,edi
        jmp     .exit
.failed:
        mov     edi,1
.exit:
        xor     eax,eax
        syscall
        ud2

probe_unwritten:
        ; Convert the middle of an external unwritten extent. Keep the
        ; untouched blocks logically zero even though the disk holds data.
        lea     rsi,[external_map]
        mov     r9d,9*4096+32
        call    overwrite
        test    rax,rax
        jnz     start.failed
        cmp     rdx,payload_bytes
        jne     start.failed
        lea     rsi,[external_map]
        mov     edx,11*4096
        call    resize
        test    rax,rax
        jnz     start.failed
        lea     rdi,[external_map]
        mov     r8d,8*4096
        call    read_zeros
        test    eax,eax
        jnz     start.failed
        lea     rdi,[external_map]
        mov     r8d,10*4096
        call    read_zeros
        test    eax,eax
        jnz     start.failed
        lea     rdi,[external_map]
        mov     r8d,9*4096+32
        call    read_payload
        test    eax,eax
        jnz     start.failed
        lea     rsi,[external_map]
        mov     r9d,10*4096+16
        call    overwrite
        test    rax,rax
        jnz     start.failed
        cmp     rdx,payload_bytes
        jne     start.failed
        lea     rdi,[external_map]
        mov     r8d,10*4096+16
        call    read_payload
        test    eax,eax
        jnz     start.failed
        lea     rsi,[external_map]
        lea     rdx,[conversion_result]
        mov     edi,4
        mov     eax,11
        syscall
        test    rax,rax
        jnz     start.failed
        lea     rsi,[external_map]
        mov     edx,3*4096
        call    resize
        test    rax,rax
        jnz     start.failed
        ; Insert before both surviving index keys after the right leaf
        ; has been removed. The released low blocks are allocatable again.
        lea     rsi,[external_map]
        mov     r9d,16
        call    overwrite
        test    rax,rax
        jnz     start.failed
        cmp     rdx,payload_bytes
        jne     start.failed
        lea     rdi,[external_map]
        mov     r8d,16
        call    read_payload
        test    eax,eax
        jnz     start.failed
        lea     rsi,[conversion_marker]
        lea     rdx,[one]
        mov     edi,MUTATE_WRITE_FILE
        mov     r10d,1
        mov     eax,11
        syscall
        test    rax,rax
        jnz     start.failed
        xor     edi,edi
        jmp     start.exit

probe_growth:
        lea     rsi,[split_map]
        mov     r9,((339*1024)+680)*4096+16
        call    overwrite
        test    rax,rax
        jnz     start.failed
        cmp     rdx,payload_bytes
        jne     start.failed
        lea     rdi,[split_map]
        mov     r8,((339*1024)+680)*4096+16
        call    read_payload
        test    eax,eax
        jnz     start.failed

        xor     ebx,ebx
.promote:
        lea     rsi,[promote_map]
        mov     r9d,ebx
        shl     r9d,13
        add     r9d,16
        call    overwrite
        test    rax,rax
        jnz     start.failed
        cmp     rdx,payload_bytes
        jne     start.failed
        inc     ebx
        cmp     ebx,5
        jb      .promote
        lea     rdi,[promote_map]
        mov     r8d,8*4096+16
        call    read_payload
        test    eax,eax
        jnz     start.failed
        lea     rsi,[growth_marker]
        lea     rdx,[one]
        mov     edi,MUTATE_WRITE_FILE
        mov     r10d,1
        mov     eax,11
        syscall
        test    rax,rax
        jnz     start.failed
        xor     edi,edi
        jmp     start.exit

short_link:
        mov     edi,MUTATE_READ_LINK
        lea     rsi,[short_path]
        mov     eax,11
        syscall
        ret

overwrite:
        lea     rdx,[payload]
        mov     r10d,payload_bytes
        mov     edi,MUTATE_WRITE_AT
        mov     eax,11
        syscall
        ret

resize:
        mov     edi,MUTATE_RESIZE_FILE
        mov     eax,11
        syscall
        ret

; RDI path, R8 absolute offset. Return zero for sixteen zero-filled bytes.
read_zeros:
        mov     r14,r8
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      .open_failed
        mov     r13d,eax
        call    check_fd_zeros
        push    rax
        mov     edi,r13d
        mov     eax,6
        syscall
        pop     rax
        ret
.open_failed:
        mov     eax,1
        ret

check_fd_zeros:
        mov     edi,r13d
        mov     rsi,r14
        xor     edx,edx
        mov     eax,7
        syscall
        cmp     rax,r14
        jne     .bad
        mov     edi,r13d
        lea     rsi,[result]
        mov     edx,16
        mov     eax,5
        syscall
        cmp     rax,16
        jne     .bad
        cmp     qword [result],0
        jne     .bad
        cmp     qword [result+8],0
        jne     .bad
        xor     eax,eax
        ret
.bad:
        mov     eax,1
        ret

; RDI path, R8 offset. Read and compare the payload, then close.
read_payload:
        mov     r14,r8
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      .bad_open
        mov     r13d,eax
        mov     edi,r13d
        mov     rsi,r14
        xor     edx,edx
        mov     eax,7
        syscall
        cmp     rax,r14
        jne     .bad
        mov     edi,r13d
        lea     rsi,[result]
        mov     edx,payload_bytes
        mov     eax,5
        syscall
        cmp     rax,payload_bytes
        jne     .bad
        lea     rsi,[result]
        lea     rdi,[payload]
        mov     ecx,payload_bytes
        repe    cmpsb
        jne     .bad
        xor     eax,eax
        jmp     .close
.bad:
        mov     eax,1
.close:
        push    rax
        mov     edi,r13d
        mov     eax,6
        syscall
        pop     rax
        ret
.bad_open:
        mov     eax,1
        ret

remove_guard_tree:
        lea     rsi,[guard_tree]
        mov     edi,10
        mov     eax,11
        syscall
        ret

remove_disposable:
        lea     rsi,[disposable_file]
        mov     edi,2
        mov     eax,11
        syscall
        ret

short_path db '1:/short',0
ext2_file db '1:/sample/Direct-and-indirect.txt',0
ext4_parent db '2:/sample',0
ext4_file db '2:/sample/Wide-extent.txt',0
ext2_write_file db '1:/sample/writable.bin',0
ext4_write_file db '2:/sample/writable.bin',0
journaled_file db '3:/sample/writable.bin',0
gap_file db '2:/gap.bin',0
legacy_map db '2:/sample/legacy-map.bin',0
external_map db '2:/sample/external-map.bin',0
bad_extent db '2:/badextent.txt',0
conversion_result db '0:/EXTCONV.BIN',0
legacy_double = (12+1024+11)*4096
legacy_triple = (12+1024+1024*1024+17)*4096
ext2_alloc_file db '1:/sample/alloc.bin',0
ext4_alloc_file db '2:/sample/alloc.bin',0
guard_tree db '2:/sample/delete-guard',0
guard_file db '2:/sample/delete-guard/busy.bin',0
disposable_file db '2:/sample/discard-this-file.bin',0
payload db 'overwrite-data!'
payload_bytes = $-payload
marker db '0:/EXTMETA.OK',0
conversion_marker db '0:/EXTCONV.OK',0
one db '1'

split_map db '1:/sample/writable.bin',0
promote_map db '1:/sample/alloc.bin',0
growth_marker db '0:/EXTGROW.OK',0
