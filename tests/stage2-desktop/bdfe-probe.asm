; Export the returned bytes for independent verification against the FAT image.
use64
include '../../user/common/dirent.inc'
include '../../user/common/file-path.inc'
include '../../user/common/file-info.inc'
include '../../user/common/volumes.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

virtual at 0x100600000
        rb 4096-13
buffer  rb 8192                   ; the header itself spans two pages
stage   rb 1
status  rq 1
counted rq 1
end virtual

macro read_page tag,path,encoding,first,want,placed,total,output,op=MUTATE_READ_BDFE_AT
        mov     byte [stage],tag
        lea     rdi,[buffer]
        mov     ecx,8192
        mov     al,0xa5
        rep stosb
        lea     rsi,[path]
        lea     rdx,[buffer]
        mov     r9,first
        mov     r10,(encoding shl BDFE_ENCODING_SHIFT) or want
        mov     rdi,op
        call    mutate
        if placed < want
                cmp     rax,1
        else
                cmp     rax,0
        end if
        jne     report
        cmp     rdx,placed
        jne     report
        cmp     r9,total
        jne     report
        cmp     dword [buffer+BDFE_VERSION],1
        jne     report
        cmp     dword [buffer+BDFE_COPIED],placed
        jne     report
        cmp     dword [buffer+BDFE_TOTAL],total
        jne     report
        if encoding <= BDFE_CP866
                mov     r10d,BDFE_HEADER_SIZE+placed*BDFE_OEM_SIZE
        else
                mov     r10d,BDFE_HEADER_SIZE+placed*BDFE_UNICODE_SIZE
        end if
        lea     rdx,[buffer]
        cmp     byte [rdx+r10],0xa5
        jne     report
        lea     rsi,[output]
        xor     edi,edi
        call    mutate
        test    rax,rax
        jnz     report
end macro

macro reject tag,path,destination,encoding,count,reason
        mov     byte [stage],tag
        lea     rsi,[path]
        mov     rdx,destination
        mov     r9d,0
        mov     r10,(encoding shl BDFE_ENCODING_SHIFT) or count
        mov     edi,MUTATE_READ_BDFE_AT
        call    mutate
        cmp     rax,reason
        jne     report
        or      rdx,r9
        jnz     report
end macro

macro info tag,path,encoding,size
        mov     byte [stage],tag
        mov     edi,MUTATE_GET_BDFE
        lea     rsi,[path]
        mov     rdx,r13
        mov     r9d,encoding
        mov     r10d,size
        call    mutate
        test    rax,rax
        jnz     report
        cmp     rdx,size
        jne     report
        add     r13,rdx
        cmp     byte [r13],0xa5
        jne     report
end macro

macro reject_info tag,path,encoding,size,destination,reason
        mov     byte [stage],tag
        mov     edi,MUTATE_GET_BDFE
        lea     rsi,[path]
        mov     rdx,destination
        mov     r9d,encoding
        mov     r10d,size
        call    mutate
        cmp     rax,reason
        jne     report
        test    rdx,rdx
        jnz     report
        cmp     byte [buffer],0xa5
        jne     report
end macro

macro set_meta tag,path,pointer,capacity,mask,expected
        mov     byte [stage],tag
        mov     edi,MUTATE_SET_BDFE
        lea     rsi,[path]
        mov     rdx,pointer
        mov     r10d,capacity
        mov     r9d,mask
        call    mutate
        cmp     rax,expected
        jne     report
end macro

start:
        cld
        ; The original namespace is opt-in. A single operation walks
        ; devices, partitions, volume roots and ordinary subdirectories.
        read_page 'q',root,BDFE_UTF8,0,3,2,2,dev_out,MUTATE_READ_FOLDER
        read_page 'r',device,BDFE_CP866,0,2,1,1,part_out,MUTATE_READ_FOLDER
        read_page 's',partition,BDFE_UTF8,0,3,2,2,root_out,MUTATE_READ_FOLDER
        read_page 't',list,BDFE_UTF8,0,9,8,8,dots_out,MUTATE_READ_FOLDER
        read_page 'u',wide,BDFE_UTF16LE,1,2,2,8,parent_out,MUTATE_READ_FOLDER
        read_page 'v',folder,BDFE_DEFAULT,0,0,0,3,count_out,MUTATE_READ_FOLDER
        read_page 'w',local_dir,BDFE_CP866,2,1,1,8,first_out,MUTATE_READ_FOLDER
        read_page '1',list,BDFE_UTF8,0,7,6,6,utf8
        read_page '2',wide,BDFE_CP866,0,6,6,6,oem
        read_page '3',list,BDFE_UTF16LE,0,6,6,6,utf16
        read_page '4',list,BDFE_DEFAULT,2,3,3,6,middle
        read_page '5',list,BDFE_UTF8,4,0,0,6,query
        read_page '6',list,BDFE_UTF16LE,9,1,0,6,past
        read_page '7',longdir,BDFE_UTF16LE,0,1,1,1,large
        reject '8',longdir,buffer,BDFE_UTF8,1,-10
        reject '9',list,buffer,4,1,-1
        reject 'A',list,0,BDFE_DEFAULT,0,-11
        reject 'B',list,0x100800000-BDFE_HEADER_SIZE-BDFE_UNICODE_SIZE+1,BDFE_UTF8,1,-11
        reject 'C',list,buffer,BDFE_CP866,0xffffffff,-11
        mov     byte [stage],'D'
        lea     rsi,[list]
        lea     rdx,[buffer]
        mov     r8,-1
        mov     r9d,2
        mov     r10d,1
        mov     rdi,MUTATE_READ_BDFE_AT or (1 shl MUTATE_CHECK_MEDIA_BIT)
        call    mutate
        cmp     rax,-9
        jne     report
        or      rdx,r9
        jnz     report
        ; A failed conversion must not disturb the native wide-name path.
        mov     byte [stage],'E'
        lea     rsi,[longdir]
        lea     rdx,[buffer]
        xor     r9d,r9d
        mov     r10d,1
        mov     edi,MUTATE_READ_DIR_AT
        call    mutate
        test    rax,rax
        jnz     report
        cmp     rdx,1
        jne     report
        cmp     r9,1
        jne     report
        cmp     byte [buffer+UTF8_DIRENT_NAME+765],0
        jne     report
        cmp     byte [buffer+UTF8_DIRENT_NAME+764],0xaa
        jne     report
        lea     rdi,[buffer]
        mov     ecx,8192
        mov     al,0xa5
        rep stosb
        reject_info 'F',sample_path,0,39,buffer,-10
        reject_info 'G',sample_path,0,40,0x100800000-39,-11
        reject_info 'H',sample_path,4,40,buffer,-1
        reject_info 'I',missing,0,40,buffer,-3
        reject_info 'J',partition,BDFE_UTF8,48,buffer,-10
        lea     r13,[buffer]
        info 'K',sample_path,BDFE_UTF8,40
        info 'L',folder,0,40
        info 'M',device,0,40
        info 'N',partition,0,40
        info 'O',partition,BDFE_CP866,45
        info 'P',partition,BDFE_UTF16LE,50
        info 'Q',partition,BDFE_UTF8,49
        info 'R',device,0,40
        lea     rdx,[buffer]
        mov     r10,r13
        sub     r10,rdx
        lea     rsi,[info_out]
        xor     edi,edi
        call    mutate
        test    rax,rax
        jnz     report
        lea     rsi,[dates]
        lea     rdi,[buffer]
        mov     ecx,BDFE_SET_BYTES
        rep movsb
        set_meta 'S',sample_path,buffer,31,0,-10
        set_meta 'T',sample_path,0x100800000-31,32,0,-11
        set_meta 'U',sample_path,buffer,32,16,-1
        set_meta 'V',partition,buffer,32,0,-5
        mov     byte [stage],'W'
        lea     rdi,[sample_path]
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      report
        mov     r15,rax
        set_meta 'X',sample_path,buffer,32,0,-12
        mov     rdi,r15
        mov     eax,6
        syscall
        set_meta 'Y',sample_path,buffer,32,0,0
        lea     r13,[buffer+64]
        mov     byte [r13+BDFE_INFO_SIZE],0xa5
        info 'Z',sample_path,0,BDFE_INFO_SIZE
        cmp     dword [buffer+64+BDFE_ATTRIBUTES],FILE_INFO_EDITABLE
        jne     report
        cmp     byte [buffer+64+BDFE_CREATED],59
        jne     report
        cmp     dword [buffer+64+BDFE_ACCESSED],0
        jne     report
        cmp     byte [buffer+64+BDFE_MODIFIED],16
        jne     report
        cmp     qword [buffer+64+BDFE_SIZE],1004
        jne     report
        ; Invalid dates must not change any fields, even attributes.
        mov     dword [buffer],FILE_INFO_ARCHIVE or BDFE_VOLUME
        mov     word [buffer+BDFE_CREATED+6],2100
        set_meta 'a',sample_path,buffer,32,0,-1
        mov     word [buffer+BDFE_CREATED+6],2024
        mov     byte [buffer+BDFE_MODIFIED],60
        set_meta 'b',sample_path,buffer,32,0,-1
        set_meta 'c',folder,buffer,32,FILE_INFO_SET_ATTRIBUTES,0
        mov     byte [stage],'0'
report:
        mov     [status],rax
        mov     [counted],rdx
        xor     edi,edi
        lea     rsi,[marker]
        lea     rdx,[stage]
        mov     r10d,17
        call    mutate
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2
mutate:
        mov     eax,11
        syscall
        ret
root db '/',0
local_dir db '0:/LIST/',0
dev_out db '/DEVICES.BIN',0
part_out db '/PARTS.BIN',0
root_out db '/VOLROOT.BIN',0
dots_out db '/DOTS.BIN',0
parent_out db '/PARENT.BIN',0
count_out db '/COUNT.BIN',0
first_out db '/FIRST.BIN',0
sample_path db '/LIST/A.TXT',0
folder db '/LIST/FOLDER',0
missing db '/LIST/MISSING',0
device db '/hd1',0
partition db '/hd1/1',0
info_out db '/INFO.BIN',0
list db '/LIST',0
wide db FILE_PATH_UTF16LE
        dw '/','L','I','S','T',0
longdir db '/LONG',0
utf8 db '/UTF8.BIN',0
utf16 db '/UTF16.BIN',0
oem db '/OEM.BIN',0
middle db '/MIDDLE.BIN',0
query db '/QUERY.BIN',0
past db '/PAST.BIN',0
large db '/LARGE.BIN',0
marker db '/RESULT.TXT',0
dates:
        dd 0xff,0x12345678
        db 59,58,23,0,29,2
        dw 2024
        db 255,255,255,0,1,3
        dw 2024
        db 17,15,12,0,2,3
        dw 2024
