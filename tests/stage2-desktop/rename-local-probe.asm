use64
include '../../user/common/file-write.inc'
include '../../user/common/file-path.inc'
include '../../user/common/volumes.inc'

APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

virtual at 0x100600000
stage rb 1
result rq 1
end virtual

macro rename_local tag,source,dest,status
        mov     byte [stage],tag
        mov     edi,MUTATE_RENAME_LOCAL
        lea     rsi,[source]
        lea     rdx,[dest]
        mov     eax,11
        syscall
        cmp     rax,status
        jne     report
end macro

start:
        rename_local 'A',old,bad_drive,-1
        rename_local 'B',old,above_root,-1
        rename_local 'C',old,oversize,-1
        rename_local 'D',old,existing,-4
        rename_local 'E',old,trailing,-1
        rename_local 'F',old,dot_leaf,-1
        rename_local 'G',old,no_parent,-3
        rename_local 'H',locked,leaf,-5
        rename_local 'I',folder,cycle,-1

        mov     byte [stage],'J'
        mov     edi,MUTATE_RENAME_LOCAL
        lea     rsi,[old]
        mov     rdx,0x100800000
        mov     eax,11
        syscall
        cmp     rax,-11
        jne     report
        mov     byte [stage],'K'
        mov     rdi,(1 shl MUTATE_CHECK_MEDIA_BIT) or MUTATE_RENAME_LOCAL
        mov     r8,-1
        lea     rsi,[old]
        lea     rdx,[leaf]
        mov     eax,11
        syscall
        cmp     rax,-9
        jne     report

        rename_local 'L',old,leaf,0
        rename_local 'M',unicode,relative,0
        rename_local 'N',other,absolute,0
        rename_local 'O',folder,moved,0
        mov     byte [stage],'0'
report:
        mov     [result],rax
        mov     edi,MUTATE_WRITE_FILE
        lea     rsi,[output]
        lea     rdx,[stage]
        mov     r10d,9
        mov     eax,11
        syscall
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2

output      db '0:/RESULT.TXT',0
old         db '1:/A/B/OLD.TXT',0
locked      db '1:/A/B/LOCK.TXT',0
other       db '1:/A/B/OTHER.TXT',0
folder      db '1:/A/FOLDER',0
bad_drive   db '0:/CROSS.TXT',0
above_root  db '../../../NO.TXT',0
oversize    db 4095 dup 'X'
            db 0
existing    db 'OTHER.TXT',0
trailing    db 'bad/',0
dot_leaf    db '../.',0
no_parent   db 'MISSING/NO.TXT',0
cycle       db 'FOLDER/SUB/NEW',0
leaf        db FILE_PATH_UTF16LE
            dw 0x6587,0xd83d,0xde00,'.','t','x','t',0
unicode     db FILE_PATH_UTF8,'1:/A/B/文😀.txt',0
relative    db '..//C/./Long target.txt',0
absolute    db '/',FILE_PATH_UTF8,'k/ROOT.TXT',0
moved       db '/A/C/Renamed folder',0
