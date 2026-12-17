use64
include '../../user/common/disk.inc'
include '../../user/common/file-write.inc'

org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0

virtual at 0x100600000
label_buffer rb VOLUME_LABEL_BYTES
result dq 2
end virtual

macro expect_label path,expected
        inc     ebx
        lea     rsi,[path]
        lea     rdx,[label_buffer]
        mov     r10d,VOLUME_LABEL_BYTES
        call    label_query
        cmp     rax,expected.end - expected - 1
        jne     report
        lea     rsi,[expected]
        lea     rdi,[label_buffer]
        lea     ecx,[rax+1]
        repe cmpsb
        jne     report
end macro

start:
        xor     ebx,ebx
        expect_label root,fat_label
if defined REPLACEMENT_LABEL
        expect_label optical,replacement_label
else if defined OPTICAL_LABELS
        expect_label first,xfs_label
        expect_label optical,iso_label
else
        expect_label first,ext_label
        expect_label second,exfat_label
        expect_label third,ntfs_label
        expect_label first,ext_label
end if
        inc     ebx
        lea     rsi,[root]
        lea     rdx,[label_buffer]
        mov     byte [label_buffer],0x7e
        mov     r10d,1
        call    label_query
        cmp     rax,-10
        jne     report
        cmp     byte [label_buffer],0x7e
        jne     report
        inc     ebx
        lea     rsi,[root]
        mov     edx,1
        mov     r10d,VOLUME_LABEL_BYTES
        call    label_query
        cmp     rax,-11
        jne     report
        xor     ebx,ebx
report:
        mov     [result],rbx
        mov     [result+8],rax
        mov     edi,MUTATE_WRITE_FILE
        lea     rsi,[marker]
        lea     rdx,[result]
        mov     r10d,16
        mov     eax,11
        syscall
        mov     edi,ebx
        xor     eax,eax
        syscall

label_query:
        mov     edi,SYSTEM_VOLUME_LABEL
        mov     eax,13
        syscall
        ret

root db '/',0
first db '1:/sample',0
second db '2:/',0
third db '3:/',0
optical db '/cd0/1/',0
if defined REPLACEMENT_LABEL
marker db '0:/VOLNEW.OK',0
else
marker db '0:/VOLNAMES.OK',0
end if

fat_label db 'ДИСК',0
fat_label.end = $
ext_label db 'Archive EXT4',0
ext_label.end = $
exfat_label db 'Données 🚀',0
exfat_label.end = $
ntfs_label db 'NTFS: café',0
ntfs_label.end = $
xfs_label db 'XFS Volume',0
xfs_label.end = $
iso_label db 'Media é',0
iso_label.end = $
replacement_label db 'Replacement CD',0
replacement_label.end = $
