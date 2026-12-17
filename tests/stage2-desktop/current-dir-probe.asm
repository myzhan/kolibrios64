use64
include '../../user/common/file-path.inc'
include '../../user/common/file-write.inc'
include '../../user/common/process.inc'
include '../../user/common/console.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

virtual at 0x100600000
scratch rb 8192
stage rb 1
done rb 1
end virtual

macro change path,encoding,status
        lea     rsi,[path]
        mov     edx,encoding
        mov     edi,PROCESS_SET_CWD
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,status
        jne     report
end macro
macro verify path,encoding
        mov     edi,PROCESS_GET_CWD
        mov     r10d,encoding
        xor     esi,esi
        xor     edx,edx
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,path#.end-path
        jne     report
        mov     rdx,rax
        lea     rsi,[scratch+4093]
        mov     edi,PROCESS_GET_CWD
        mov     r10d,encoding
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,path#.end-path
        jne     report
        mov     ecx,eax
        lea     rsi,[scratch+4093]
        lea     rdi,[path]
        repe cmpsb
        jne     report
end macro
macro bounded path,encoding,capacity
        lea     rsi,[scratch+4093]
        mov     qword [rsi],-1
        mov     qword [rsi+8],-1
        mov     edi,PROCESS_GET_CWD_BOUNDED
        mov     r10d,encoding
        mov     rdx,capacity
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,path#.end-path
        jne     report
        mov     ecx,eax
        lea     rsi,[scratch+4093]
        lea     rdi,[path]
        repe cmpsb
        jne     report
        cmp     byte [rsi],0xff
        jne     report
end macro
macro write_file name
        lea     rsi,[name]
        lea     rdx,[payload]
        mov     edi,MUTATE_WRITE_FILE
        mov     r10d,4
        mov     eax,11
        syscall
        test    rax,rax
        jnz     report
end macro
start:
        cld
        cmp     byte [rdi],'x'
        je      child
        mov     byte [stage],'1'
        verify root,0
        change oem,FILE_PATH_CP866,0
        verify oem,FILE_PATH_CP866
        mov     byte [stage],'2'
        change wide_leaf,FILE_PATH_UTF16LE,0
        verify joined,FILE_PATH_UTF8
        verify wide,FILE_PATH_UTF16LE
        verify replaced,FILE_PATH_CP866
        mov     byte [stage],'3'
        mov     edi,PROCESS_GET_CWD
        lea     rsi,[scratch]
        mov     dword [rsi],1234
        mov     edx,2
        xor     r10d,r10d
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,-10
        jne     report
        cmp     dword [scratch],1234
        jne     report
        mov     byte [stage],'B'
        bounded replaced,0,0x100000001
        bounded oem,FILE_PATH_CP866,3
        bounded empty,FILE_PATH_CP866,1
        bounded root,FILE_PATH_UTF8,3
        bounded utf8_prefix,FILE_PATH_UTF8,11
        bounded joined,FILE_PATH_UTF8,12
        bounded wide_prefix,FILE_PATH_UTF16LE,13
        bounded wide,FILE_PATH_UTF16LE,14
        bounded empty_wide,FILE_PATH_UTF16LE,3
        bounded untouched,FILE_PATH_UTF16LE,1
        bounded untouched,FILE_PATH_UTF8,0
        mov     edi,PROCESS_GET_CWD_BOUNDED
        mov     rsi,0x100800000-1
        mov     byte [rsi],0xaa
        mov     edx,2
        mov     r10d,FILE_PATH_UTF16LE
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,-11
        jne     report
        cmp     byte [rsi],0xaa
        jne     report
        verify joined,0
        change absent,0,-3
        change program,0,-1
        change root,4,-1
        change escape,0,-1
        verify joined,0
        mov     byte [stage],'4'
        write_file main_name
        lea     rsi,[worker]
        xor     edx,edx
        mov     edi,PROCESS_THREAD_CREATE
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     report
.wait:
        mov     edi,PROC_SLEEP
        mov     esi,1
        mov     eax,SYS_PROCESS
        syscall
        cmp     byte [done],1
        jne     .wait
        mov     byte [stage],'6'
        verify joined,0
        lea     rsi,[program]
        lea     rdx,[arg]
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
        mov     byte [stage],'7'
        verify joined,0
        change num,0,0
        verify num,0
        change parent,0,-1
        mov     byte [stage],'0'
report:
        xor     edi,edi
        lea     rsi,[marker]
        lea     rdx,[stage]
        mov     r10d,1
        mov     eax,11
        syscall
        movzx   edi,byte [stage]
        xor     eax,eax
        syscall
        ud2
worker:
        mov     byte [stage],'5'
        verify joined,0
        change parent,0,0
        verify oem,FILE_PATH_CP866
        write_file worker_name
        mov     byte [done],1
        mov     edi,PROCESS_THREAD_EXIT
        mov     eax,SYS_PROCESS
        syscall
        ud2
child:
        mov     byte [stage],'8'
        verify joined,0
        lea     rdi,[main_name]
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      report
        mov     rdi,rax
        mov     eax,6
        syscall
        change root,0,0
        write_file child_name
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2
untouched:
.end:
empty db 0
.end:
empty_wide dw 0
.end:
utf8_prefix db '/Ё/文',0
.end:
wide_prefix dw '/',0x401,'/',0x6587,0
.end:
root db '/',0
.end:
num db '0:/',0
.end:
oem db '/',0xf0,0
.end:
wide_leaf dw 0x6587,0xd83d,0xde00,0
wide dw '/',0x401,'/',0x6587,0xd83d,0xde00,0
.end:
joined db '/Ё/文😀',0
.end:
replaced db '/',0xf0,'/','_','_',0
.end:
program db 'CHILD.BIN',0
parent db '..',0
escape db '../../..',0
absent db 'ABSENT',0
main_name db './MAIN.TXT',0
worker_name db 'WORKER.TXT',0
child_name db 'CHILD.TXT',0
arg db 'x',0
payload db 'DATA'
marker db '/RESULT.TXT',0
