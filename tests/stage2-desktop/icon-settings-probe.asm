; Exercise transactional icon settings, then boot again to reset the disk.
use64
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
include '../../user/common/desktop-icons.inc'
include '../../user/common/system.inc'

virtual at 0x100600000
stage   rb 1
status  rq 1
        rb 4096-13
record  rb ICONS_BYTES
saved   rb ICONS_BYTES
wide    rb ICONS_ITEMS+ICONS_MAX*(ICON_PATH+8192)
end virtual

macro request tag,operation,address,expected
        mov     byte [stage],tag
        mov     esi,operation
        mov     rdx,address
        mov     edi,SYSTEM_DESKTOP_ICONS
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,expected
        jne     report
end macro

macro reject tag,offset,value
        mov     eax,dword [record+offset]
        mov     dword [record+offset],value
        mov     r14d,eax
        request tag,1,record,-1
        mov     dword [record+offset],r14d
end macro

macro verify address
        lea     rsi,[address]
        lea     rdi,[record]
        mov     ecx,ICONS_BYTES/8
        repe cmpsq
        jne     report
end macro

start:
        cld
        request 'A',0,record,0
        cmp     dword [record],ICONS_MAGIC
        jne     report
        cmp     dword [record+ICONS_ITEMS+ICON_X],-128
        je      reset
        cmp     dword [record+ICONS_COUNT],ICONS_MAX
        ja      report
        lea     rsi,[record]
        lea     rdi,[saved]
        mov     ecx,ICONS_BYTES/8
        rep movsq
        lea     rsi,[default_name]
        lea     rdx,[saved]
        mov     r10d,ICONS_BYTES
        call    write_file
        test    rax,rax
        jnz     report
        request 'B',3,0,-1
        request 'C',0,0x100800000-ICONS_BYTES+1,-11
        request 'D',1,0,-11
        lea     rsi,[layout]
        lea     rdi,[record]
        mov     ecx,ICONS_BYTES/8
        rep movsq
        reject 'E',0,0
        reject 'F',ICONS_COUNT,ICONS_MAX+1
        reject 'G',ICONS_ITEMS+ICON_X,-129
        reject 'H',ICONS_ITEMS+ICON_Y,128
        reject 'I',ICONS_ITEMS+ICON_IMAGE,ICON_COUNT
        reject 'J',ICONS_ITEMS+ICON_RESERVED,1
        reject 'd',ICONS_ITEMS+ICON_RESERVED,0x58500023
        reject 'e',ICONS_ITEMS+ICON_RESERVED,0x5850dd00
        reject 'K',ICONS_ITEMS+ICON_LABEL,0
        reject 'L',ICONS_ITEMS+ICON_LABEL,31
        reject 'M',ICONS_ITEMS+ICON_LABEL+11,'A'
        reject 'N',ICONS_ITEMS+ICON_PATH,'FILE'
        reject 'O',ICONS_ITEMS+ICON_PATH,'/../'
        reject 'P',ICONS_ITEMS+ICON_PATH,'//ab'
        reject 'Q',ICONS_ITEMS+ICON_PATH,0x4180c02f
        reject 'R',ICONS_ITEMS+ICON_PATH,'/ab:'
        reject 'S',ICONS_ITEMS+ICON_BYTES+ICON_X,-128
        reject 'T',ICONS_ITEMS+ICON_ARGUMENT+124,'ABCD'
        request 'U',0,record,0
        verify saved
        request 'a',ICONS_SNAPSHOT,record,0
        mov     r15,r8
        ; A wide save cannot be read through KIC1 if a live field overflows.
        ; Failed legacy snapshots must not modify the caller's buffer.
        request 'f',ICONS_WIDE_SNAPSHOT,wide,0
        cmp     dword [wide],ICONS_WIDE_MAGIC
        jne     report
        lea     rdi,[wide+ICONS_ITEMS+ICON_PATH+4096]
        mov     ecx,4095
        mov     al,'x'
        rep stosb
        mov     byte [rdi],0
        mov     r10,r8
        request 'g',ICONS_WIDE_SAVE_CHECKED,wide,0
        request 'h',ICONS_SNAPSHOT,record,-10
        verify saved
        mov     r10,r15
        request 'i',ICONS_WIDE_SAVE_CHECKED,wide,-12
        mov     r10,r15
        request 'j',ICONS_WIDE_RESET_CHECKED,0,-12
        request 'k',ICONS_WIDE_SNAPSHOT,wide,0
        mov     r10,r8
        request 'l',ICONS_WIDE_RESET_CHECKED,0,0
        request 'V',1,layout,0
        mov     r10,r15
        request 'b',ICONS_SAVE_CHECKED,saved,-12
        mov     r10,r15
        request 'c',ICONS_RESET_CHECKED,0,-12
        request 'W',0,record,0
        verify layout
        mov     byte [stage],'1'
        jmp     report
reset:
        verify layout
        request 'X',2,0,0
        request 'Y',0,record,0
        lea     rsi,[reset_name]
        lea     rdx,[record]
        mov     r10d,ICONS_BYTES
        call    write_file
        test    rax,rax
        jnz     report
        mov     byte [stage],'2'
report:
        mov     [status],rax
        lea     rsi,[marker]
        lea     rdx,[stage]
        mov     r10d,9
        call    write_file
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2
write_file:
        xor     edi,edi
        mov     eax,11
        syscall
        ret
default_name db '/DEFAULT.BIN',0
reset_name db '/RESET.BIN',0
marker db '/STAGE.BIN',0
layout:
        dd ICONS_MAGIC,2
        dd -128,127,ICON_COUNT-1,0
        db 'ABCDEFGHIJK',5 dup 0
        db '/PROGRAMS/RUN.BIN',0
        db ICONS_ITEMS+ICON_ARGUMENT-($-layout) dup 0
        db 127 dup 'A',0
        dd -127,127,0,0
        db 'Run',13 dup 0
        db '0:/PROGRAMS/RUN.BIN',0
        db ICONS_BYTES-($-layout) dup 0
