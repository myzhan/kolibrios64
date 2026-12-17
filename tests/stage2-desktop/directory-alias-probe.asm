use64
include '../../user/common/console.inc'
include '../../user/common/system.inc'
include '../../user/common/file-write.inc'
include '../../user/common/process.inc'
include '../../user/common/dirent.inc'
include '../../user/common/file-path.inc'
include '../../user/common/volumes.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

virtual at 0x100600000
stage rb 1
record rb 64
generation rq 1
listing rb BDFE_HEADER_SIZE + 3*BDFE_UNICODE_SIZE + 1
end virtual

macro bind name,path,status
        lea     rsi,[name]
        lea     rdx,[path]
        mov     edi,SYSTEM_BIND_DIRECTORY
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,status
        jne     report
end macro
macro check_path path,status
        lea     rdi,[path]
        lea     rsi,[record]
        mov     eax,8
        syscall
        cmp     rax,status
        jne     report
end macro

macro root_list encoding,first,count,expected,copied,total
        mov     rdi,MUTATE_READ_DEVICE_ROOT or (1 shl MUTATE_CHECK_MEDIA_BIT) or MUTATE_PATH_UTF16LE
        lea     rsi,[root_wide]
        lea     rdx,[listing]
        mov     r8,[generation]
        mov     r9,first
        mov     r10,(encoding shl BDFE_ENCODING_SHIFT) or count
        mov     eax,11
        syscall
        cmp     rax,expected
        jne     report
        cmp     rdx,copied
        jne     report
        cmp     r9,total
        jne     report
        if expected >= 0
        cmp     dword [listing+BDFE_VERSION],1
        jne     report
        cmp     dword [listing+BDFE_COPIED],copied
        jne     report
        cmp     dword [listing+BDFE_TOTAL],total
        jne     report
        end if
end macro
start:
        cld
        mov     byte [stage],'A'
        call    snapshot
        root_list BDFE_UTF8,0,0,0,0,2
        root_list BDFE_UTF8,0,3,1,2,2
        lea     rsi,[listing+BDFE_HEADER_SIZE]
        cmp     dword [rsi+BDFE_ATTRIBUTES],16
        jne     report
        cmp     dword [rsi+BDFE_ENCODING],BDFE_UTF8
        jne     report
        mov     rax,'vblk0'
        cmp     [rsi+BDFE_NAME],rax
        jne     report
        mov     rax,'usbhd0'
        cmp     [rsi+BDFE_NAME+BDFE_UNICODE_SIZE],rax
        jne     report
        mov     byte [stage],'B'
        check_path via_virtio,0
        check_path via_usb,0
        root_list BDFE_CP866,1,1,0,1,2
        mov     rax,'usbhd0'
        cmp     qword [listing+BDFE_HEADER_SIZE+BDFE_NAME],rax
        jne     report
        root_list BDFE_UTF16LE,0,1,0,1,2
        lea     rsi,[listing+BDFE_HEADER_SIZE+BDFE_NAME]
        lea     rdi,[wide_name]
        mov     ecx,6
        repe cmpsw
        jne     report
        root_list BDFE_DEFAULT,2,1,1,0,2
        root_list 4,0,1,-1,0,0
        mov     edi,MUTATE_READ_DEVICE_ROOT
        lea     rsi,[target]
        lea     rdx,[listing]
        xor     r9d,r9d
        xor     r10d,r10d
        mov     eax,11
        syscall
        cmp     rax,-1
        jne     report
        mov     byte [stage],'1'
        bind invalid,target,-1
        bind overlong,target,-1
        bind empty,target,-1
        bind usb,target,-4
        bind tmp,target,-4
        bind stock,target,-4
        bind sys,target,-4
        bind existing,target,-4
        bind alias,missing,-3
        bind alias,regular,-1
        bind alias,relative,-1
        mov     byte [stage],'U'
        bind other,removable,0
        check_path attached,0
        mov     byte [stage],'R'
        call    write_status
        mov     byte [stage],'V'
        mov     ebx,150
.wait:
        mov     edi,PROC_SLEEP
        mov     esi,5
        mov     eax,SYS_PROCESS
        syscall
        lea     rdi,[attached]
        lea     rsi,[record]
        mov     eax,8
        syscall
        cmp     rax,-3
        je      .removed
        dec     ebx
        jnz     .wait
        jmp     report
.removed:
        mov     byte [stage],'C'
        root_list BDFE_UTF8,0,1,-9,0,0
        call    snapshot
        root_list BDFE_UTF8,0,2,1,1,1
        mov     byte [stage],'2'
        check_path file_path,-3
        lea     rsi,[searchap]
        lea     rdx,[args]
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     report
        mov     rsi,rax
        mov     edi,PROC_WAIT_BLOCK
        mov     eax,SYS_PROCESS
        syscall
        or      rax,rdx
        jnz     report
        mov     byte [stage],'3'
        check_path directory,0
        test    byte [record+8],16
        jz      report
        check_path file_path,0
        cmp     qword [record],5
        jne     report
        check_path physical,-3
        check_path longer,-3
        check_path original,0
        bind other,target,-12
        mov     byte [stage],'4'
        lea     rsi,[directory]
        xor     edx,edx
        mov     edi,PROCESS_SET_CWD
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jnz     report
        check_path local_path,0
        lea     rsi,[dest]
        lea     rdx,[ok]
        mov     r10d,2
        mov     edi,MUTATE_WRITE_FILE
        mov     eax,11
        syscall
        test    rax,rax
        jnz     report
        check_path published,0
        mov     byte [stage],'0'
report:
        call    write_status
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2
write_status:
        xor     edi,edi
        lea     rsi,[marker]
        lea     rdx,[stage]
        mov     r10d,1
        mov     eax,11
        syscall
        ret

snapshot:
        mov     edi,VOLUMES_SNAPSHOT
        mov     eax,SYS_VOLUMES
        syscall
        mov     [generation],r9
        ret
root_wide dw '/',0
wide_name dw 'v','b','l','k','0',0
via_virtio db '/VBLK0/1/PROGRAMS/SEARCHAP.BIN',0
via_usb db '/usbhd0/1/USB.TXT',0
removable db '/usbhd0/1',0
attached db '/OTHER/USB.TXT',0
invalid db 'a/b',0
overlong db 64 dup 'a',0
empty db 0
usb db 'USBhd5',0
tmp db 'tmp3',0
stock db 'KOLIBRIOS',0
sys db 'sys',0
existing db 'ROMS',0
alias db 'KTools',0
other db 'other',0
target db '/My Tools',0
regular db '/My Tools/FILE.TXT',0
missing db '/MISSING',0
relative db 'ROMS',0
searchap db '/PROGRAMS/SEARCHAP.BIN',0
args db '-a KTools /My Tools/',0
directory db '/kTools',0
file_path db '/KtOoLs/FILE.TXT',0
physical db '0:/KTools/FILE.TXT',0
longer db '/ktools2/FILE.TXT',0
original db '/k/STOCK.TXT',0
local_path db 'FILE.TXT',0
dest db 'NEW.TXT',0
published db '/KTOOLS/NEW.TXT',0
marker db '/RESULT.TXT',0
ok db 'OK'
