; Exercise the native path limit and both UTF-8 directory record formats.
use64
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0

include '../../user/common/dirent.inc'
include '../../user/common/process.inc'
FILE_DIALOG_LONG = 1

SYS_EXIT = 0
SYS_OPEN = 4
SYS_READ = 5
SYS_CLOSE = 6
SYS_PROCESS = 10
SYS_MUTATE = 11
SYS_SYSTEM = 13
MUT_MKDIR = 1
MUT_MOVE = 3
MUT_CREATE = 5

virtual at 0x100600000
        rb 4096-64
path    rb 4097
renamed rb 4096
record  rb UTF8_DIRENT_LONG_SIZE
alias   rb 11
result  rb 1
dialog_pid rq 1
dialog_reader rq 1
dialog_arg rb 32
dialog_path rb PROCESS_PIPE_BYTES
end virtual

start:
        cld
        cmp     byte [rdi],'p'
        je      test_file_dialog
        mov     r15b,'1'
        lea     rdi,[path]
        xor     r12d,r12d
        mov     r13d,16
.directory:
        mov     al,'/'
        stosb
        mov     ecx,254
        mov     al,'A'
        stosb
        dec     ecx
        mov     al,'a'
        rep     stosb
        mov     byte [rdi],0
        lea     rsi,[path]
        mov     edi,MUT_MKDIR
        mov     eax,SYS_MUTATE
        syscall
        test    eax,eax
        jnz     failed
        add     r12d,255
        lea     rdi,[path]
        add     rdi,r12
        dec     r13d
        jnz     .directory
        mov     r15b,'2'
        lea     rsi,[suffix]
        mov     ecx,suffix.end-suffix
        rep     movsb
        lea     rsi,[path]
        lea     rdx,[payload]
        mov     r10d,payload.end-payload
        mov     edi,MUT_CREATE
        mov     eax,SYS_MUTATE
        syscall
        test    eax,eax
        jnz     failed

        mov     r15b,'3'
        mov     byte [path+4095],'X'
        mov     byte [path+4096],0
        lea     rdi,[path]
        xor     esi,esi
        mov     eax,SYS_OPEN
        syscall
        cmp     rax,-1
        jne     failed
        mov     byte [path+4095],0

        mov     r15b,'4'
        lea     rsi,[path]
        lea     rdi,[renamed]
        mov     ecx,4096/8
        rep     movsq
        mov     byte [renamed+4081],'Q'
        mov     edi,MUT_MOVE
        lea     rsi,[path]
        lea     rdx,[renamed]
        mov     eax,SYS_MUTATE
        syscall
        test    eax,eax
        jnz     failed
        lea     rdi,[renamed]
        xor     esi,esi
        mov     eax,SYS_OPEN
        syscall
        test    rax,rax
        js      failed
        mov     r14d,eax
        mov     edi,r14d
        lea     rsi,[record]
        mov     edx,payload.end-payload
        mov     eax,SYS_READ
        syscall
        cmp     eax,payload.end-payload
        jne     failed
        lea     rsi,[payload]
        lea     rdi,[record]
        mov     ecx,payload.end-payload
        repe    cmpsb
        jne     failed
        mov     edi,r14d
        mov     eax,SYS_CLOSE
        syscall

        mov     r15b,'5'
        mov     edi,MUT_CREATE
        lea     rsi,[wide_name]
        lea     rdx,[payload]
        mov     r10d,payload.end-payload
        mov     eax,SYS_MUTATE
        syscall
        test    eax,eax
        jnz     failed
        lea     rdi,[root]
        xor     esi,esi
        mov     eax,SYS_OPEN
        syscall
        test    rax,rax
        js      failed
        mov     r14d,eax
.wide_record:
        mov     edi,SYSTEM_READDIR_UTF8_LONG
        mov     esi,r14d
        lea     rdx,[record]
        mov     r10d,UTF8_DIRENT_LONG_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        cmp     eax,UTF8_DIRENT_LONG_SIZE
        jne     failed
        lea     rsi,[wide_name+1]
        lea     rdi,[record+UTF8_DIRENT_NAME]
        mov     ecx,wide_name.end-wide_name-1
        repe    cmpsb
        jne     .wide_record

        lea     rsi,[record+16]
        lea     rdi,[alias]
        mov     ecx,11
        rep     movsb
        mov     r15b,'6'
        mov     edi,r14d
        mov     eax,SYS_CLOSE
        syscall
        lea     rdi,[root]
        xor     esi,esi
        mov     eax,SYS_OPEN
        syscall
        test    rax,rax
        js      failed
        mov     r14d,eax
.legacy_record:
        mov     edi,SYSTEM_READDIR_UTF8
        mov     esi,r14d
        lea     rdx,[record]
        mov     r10d,UTF8_DIRENT_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        cmp     eax,UTF8_DIRENT_SIZE
        jne     failed
        lea     rsi,[record+16]
        lea     rdi,[alias]
        mov     ecx,11
        repe    cmpsb
        jne     .legacy_record
        cmp     byte [record+UTF8_DIRENT_NAME],0
        jne     failed
        mov     edi,r14d
        mov     eax,SYS_CLOSE
        syscall
        mov     r15b,'7'
        mov     dword [renamed+4092],'BIN'
        lea     rsi,[renamed]
        lea     rdx,[target_image]
        mov     r10d,target_image.end-target_image
        mov     edi,MUT_CREATE
        mov     eax,SYS_MUTATE
        syscall
        test    eax,eax
        jnz     failed

        mov     r15b,'8'
        mov     edi,PROCESS_SPAWN_CHECKED
        lea     rsi,[run]
        lea     rdx,[renamed]
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      failed
        lea     rsi,[ok]
        mov     r15b,'Y'
        jmp     report
failed:
        lea     rsi,[error]
report:
        mov     [result],r15b
        mov     edi,MUT_CREATE
        lea     rdx,[result]
        mov     r10d,1
        mov     eax,SYS_MUTATE
        syscall
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

test_file_dialog:
        mov     r15b,'9'
        call    open_file_dialog
        test    eax,eax
        js      failed
.poll:
        call    poll_file_dialog
        test    eax,eax
        jnz     .chosen
        cmp     qword [dialog_pid],0
        je      failed
        mov     edi,4                  ; PROC_SLEEP
        mov     esi,2
        mov     eax,SYS_PROCESS
        syscall
        jmp     .poll
.chosen:
        mov     r15b,'A'
        lea     rsi,[wide_name]
        lea     rdi,[dialog_path]
        mov     ecx,wide_name.end-wide_name
        repe    cmpsb
        jne     failed
        lea     rsi,[picker_ok]
        mov     r15b,'Y'
        jmp     report

include '../../user/common/decimal.inc'
include '../../user/common/open-dialog.inc'

root db '/',0
suffix db '/PAYLOAD123.TXT',0
.end:
assert 16*255+suffix.end-suffix = 4096
wide_name db '/Z'
repeat 250
        db 0xe9,0x9b,0xaa
end repeat
        db '.TXT',0
.end:
payload db 'Long UTF-8 payload'
.end:
ok db '/PATHLONG.OK',0
error db '/PATHLONG.ERR',0
run db '/PROGRAMS/RUN.BIN',0
picker_ok db '/PICKLONG.OK',0

; Keep this embedded target position independent so Run can load the copy.
target_image:
        db 'K64APP01'
        dd 24,.entry-target_image
        dq 0
.entry:
        lea     rsi,[.marker]
        lea     rax,[.shell_marker]
        cmp     byte [rdi],'S'
        cmove   rsi,rax
        mov     edi,MUT_CREATE
        lea     rdx,[.success]
        mov     r10d,1
        mov     eax,SYS_MUTATE
        syscall
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2
.marker db '/RANLONG.OK',0
.shell_marker db '/SHRUN.OK',0
.success db 'Y'
.end:
