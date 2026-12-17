use64
include '../../user/common/file-info.inc'
include '../../user/common/file-path.inc'
include '../../user/common/volumes.inc'
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0

stage = 0x100600000
buffer = 0x100600ffe

macro readlink label,path,capacity,status,count,flags=0,output=buffer
        mov     byte [stage],label
        mov     rdi,MUTATE_READ_SYMLINK or flags
        lea     rsi,[path]
        mov     rdx,output
        mov     r10,capacity
        mov     r8,-1
        mov     eax,11
        syscall
        cmp     rax,status
        jne     report
        cmp     rdx,count
        jne     report
end macro

start:
        cld
        mov     rbx,buffer
        mov     qword [rbx],-1
        readlink '1',short_path,0,0,0,0,0
        cmp     qword [rbx],-1
        jne     report
        readlink '2',short_path,1,0,1
        cmp     word [rbx],0xff00
        jne     report
        readlink '3',short_path,4,0,4
        cmp     dword [rbx],'sam'
        jne     report
        cmp     byte [rbx+4],0xff
        jne     report
        readlink '4',dangling,8,0,8,MUTATE_PATH_UTF16LE
        mov     rax,'missing'
        cmp     [rbx],rax
        jne     report
        readlink '5',loop_path,0x100000000,0,5
        cmp     dword [rbx],'loop'
        jne     report
        cmp     byte [rbx+4],0
        jne     report
        readlink '6',long_path,256,0,target_end-target
        mov     ecx,edx
        mov     rsi,rbx
        lea     rdi,[target]
        repe cmpsb
        jne     report
        mov     r15,0x100800000-1
        mov     byte [r15],0x55
        readlink '7',short_path,5,-11,0,0,r15
        cmp     byte [r15],0x55
        jne     report
        readlink '8',not_link,64,-1,0
        readlink '9',absent,64,-3,0
        readlink 'A',short_path,4,-9,0,1 shl MUTATE_CHECK_MEDIA_BIT
        readlink 'B',fat_path,4,-6,0
        mov     byte [stage],'C'
        mov     edi,MUTATE_READ_LINK
        lea     rsi,[short_path]
        mov     rdx,rbx
        mov     r10d,4
        mov     eax,11
        syscall
        cmp     rax,3
        jne     report
        cmp     dword [rbx],'sam'
        jne     report
        mov     byte [stage],'0'
report:
        xor     edi,edi
        lea     rsi,[marker]
        mov     rdx,stage
        mov     r10d,1
        mov     eax,11
        syscall
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2

marker db '/RESULT.TXT',0
short_path db '1:/short',0
dangling dw '1',':','/','b','r','o','k','e','n',0
loop_path db '2:/loop',0
not_link db '1:/sample',0
absent db '2:/absent',0
fat_path db '0:/PROGRAMS/RUN.BIN',0
long_path db '2:/longlink',0
target db '/sample/'
        times 35 db './'
        db 'Wide-extent.txt',0
target_end:
