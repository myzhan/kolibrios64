; Read a short record from disk, exercise both native selectors, then
; persist a maximum-length argument. A second boot verifies and shrinks it.
use64
include '../../user/common/system.inc'
include '../../user/common/dock.inc'
include '../../user/common/hot-angles.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
stage = 0x100600000
short_record = 0x100601000
wide_record = 0x100610000

macro request op,selector,buffer,result
        mov     edi,op
        mov     esi,selector
        mov     rdx,buffer
        mov     eax,SYS_SYSTEM
        syscall
        mov     [stage+2],eax
        inc     byte [stage+1]
        cmp     rax,result
        jne     save
end macro

macro check_config op,wide,magic,old_magic,old_offset,new_offset
        local verify_wide,done
        inc     byte [stage]
        request op,wide,wide_record,0
        cmp     dword [wide_record],magic
        jne     save
        cmp     byte [wide_record+new_offset],'x'
        je      verify_wide
        cmp     dword [wide_record+new_offset],'old'
        jne     save
        request op,0,short_record,0
        cmp     dword [short_record],old_magic
        jne     save
        cmp     dword [short_record+old_offset],'old'
        jne     save
        inc     byte [stage]
        mov     rdi,short_record+old_offset
        mov     ecx,128
        mov     al,'s'
        rep     stosb
        request op,1,short_record,-1
        mov     byte [short_record+old_offset+127],0
        request op,1,short_record,0
        request op,wide,wide_record,0
        cmp     word [wide_record+new_offset+126],'s'
        jne     save
        inc     byte [stage]
        mov     rdi,wide_record+new_offset
        mov     ecx,4096
        mov     al,'x'
        rep     stosb
        request op,wide+1,wide_record,-1
        request op,0,short_record,0
        cmp     word [short_record+old_offset+126],'s'
        jne     save
        mov     byte [wide_record+new_offset+4095],0
        request op,wide+1,wide_record,0
        jmp     done
verify_wide:
        add     byte [stage],3
        cmp     word [wide_record+new_offset+4094],'x'
        jne     save
        mov     dword [short_record],'keep'
        request op,0,short_record,-10
        cmp     dword [short_record],'keep'
        jne     save
        mov     dword [wide_record+new_offset],'new'
        request op,wide+1,wide_record,0
        request op,0,short_record,0
        cmp     dword [short_record+old_offset],'new'
        jne     save
done:
end macro
start:
        cld
        mov     byte [stage],'A'
        check_config SYSTEM_HOT_ANGLES,HOT_ANGLES_READ_WIDE,HOT_ANGLES_WIDE_MAGIC,HOT_ANGLES_MAGIC,HOT_ANGLES_ACTIONS+HOT_ANGLES_TEXT,HOT_ANGLES_ACTIONS+HOT_ANGLES_WIDE_TEXT
        mov     byte [stage],'K'
        check_config SYSTEM_DOCK,DOCK_READ_WIDE,DOCK_WIDE_MAGIC,DOCK_MAGIC,DOCK_PINS+DOCK_PIN_ARG,DOCK_PINS+DOCK_WIDE_PIN_ARG
        mov     byte [stage],'0'
save:
        xor     edi,edi
        lea     rsi,[path]
        mov     rdx,stage
        mov     r10d,6
        mov     eax,11
        syscall
        xor     eax,eax
        xor     edi,edi
        syscall
        ud2
path db '/RESULT.TXT',0
