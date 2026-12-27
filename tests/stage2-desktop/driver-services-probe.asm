; Native service client. Each failure reports the stage, status and byte count.
use64
include '../../user/common/drivers.inc'
include '../../user/common/process.inc'
include '../../user/common/system.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

virtual at 0x100600000
        rb 4096-24
io      rq DRIVER_IO_SIZE/8         ; IOCTL crosses a page boundary
        align 4096
        rb 4096-4
source  rb DRIVER_IO_MAX
        align 4096
        rb 4096-2
result  rb DRIVER_IO_MAX
        align 8
records rb DRIVER_RECORD_LIMIT*DRIVER_RECORD_SIZE
info    rq DRIVER_INFO_SIZE/8
old     rq 1
stage   rd 1
status  rq 1
length  rq 1
end virtual

macro expect op,value
        mov     edi,op
        call    system
        cmp     rax,value
        jne     report
end macro

macro invalid_path name
        lea     rsi,[name]
        xor     edx,edx
        expect SYSTEM_DRIVER_LOAD_PATH,-1
end macro

start:
        cld
        mov     dword [stage],'AUTH'
        call    unauthorized
        mov     dword [stage],'CAP '
        xor     esi,esi
        lea     rdx,[info]
        mov     r10d,DRIVER_INFO_SIZE-1
        expect SYSTEM_DRIVER_INFO,-10
        xor     edx,edx
        inc     r10d
        expect SYSTEM_DRIVER_INFO,-11
        mov     dword [stage],'PATH'
        invalid_path outside
        invalid_path traversal
        invalid_path empty_dir
        invalid_path long_base
        invalid_path bad_ext
        invalid_path no_ext
        invalid_path empty_name
        lea     rsi,[too_long]
        expect SYSTEM_DRIVER_LOAD,-1
        lea     rsi,[asm_path]
        expect SYSTEM_DRIVER_LOAD,-1
        xor     esi,esi
        xor     edx,edx
        expect SYSTEM_DRIVER_LOAD_PATH,-11
        mov     dword [stage],'MISS'
        lea     rsi,[missing]
        expect SYSTEM_DRIVER_LOAD,-3
        xor     ebx,ebx
        call    inventory

        mov     dword [stage],'LOAD'
        lea     rsi,[asm_name]
        mov     edi,SYSTEM_DRIVER_LOAD
        call    system
        test    rax,rax
        jle     report
        mov     r13,rax
        mov     [old],rax
        mov     ebx,1
        call    inventory
        mov     dword [stage],'DUPE'
        lea     rsi,[asm_path]
        xor     edx,edx
        expect SYSTEM_DRIVER_LOAD_PATH,r13
        lea     rsi,[asm_name]
        expect SYSTEM_DRIVER_LOAD,r13
        call    unauthorized

        mov     dword [stage],'DLL '
        lea     rsi,[dll_path]
        xor     edx,edx
        mov     edi,SYSTEM_DRIVER_LOAD_PATH
        call    system
        test    rax,rax
        jle     report
        cmp     rax,r13
        je      report
        mov     r14,rax
        lea     rsi,[dll_alias]
        xor     edx,edx
        expect SYSTEM_DRIVER_LOAD_PATH,r14
        mov     ebx,3
        call    inventory
        mov     [io+DRIVER_IO_HANDLE],r13
        call    exercise
        mov     [io+DRIVER_IO_HANDLE],r14
        call    exercise

        mov     dword [stage],'UTIL'
        mov     edi,PROCESS_SPAWN_CHECKED
        lea     rsi,[utility]
        lea     rdx,[unload_arg]
        mov     eax,10
        syscall
        test    rax,rax
        jle     report
        mov     r15,rax
.wait:
        mov     rsi,r15
        mov     edi,5
        mov     eax,10
        syscall
        test    rax,rax
        jz      .done
        cmp     rax,-12
        jne     report
        mov     edi,4
        mov     esi,1
        mov     eax,10
        syscall
        jmp     .wait
.done:
        test    rdx,rdx
        jnz     report
        mov     ebx,2
        call    inventory
        mov     dword [stage],'LIVE'
        call    sum
        mov     dword [stage],'DEAD'
        call    stale

        mov     dword [stage],'LOAD'
        lea     rsi,[asm_path]
        xor     edx,edx
        mov     edi,SYSTEM_DRIVER_LOAD_PATH
        call    system
        test    rax,rax
        jle     report
        cmp     rax,[old]
        je      report
        cmp     rax,r14
        je      report
        mov     r13,rax
        mov     ebx,3
        call    inventory
        mov     dword [stage],'REID'
        call    stale
        mov     [io+DRIVER_IO_HANDLE],r13
        call    sum
        mov     dword [stage],'STOP'
        mov     rsi,r13
        expect SYSTEM_DRIVER_UNLOAD,0
        mov     rsi,r14
        expect SYSTEM_DRIVER_UNLOAD,0
        xor     ebx,ebx
        call    inventory
        mov     dword [stage],'OB07'
        lea     rsi,[oberon_name]
        mov     edi,SYSTEM_DRIVER_LOAD
        call    system
        test    rax,rax
        jle     report
        mov     [io+DRIVER_IO_HANDLE],rax
        mov     dword [source],-1
        mov     dword [source+4],1
        call    sum
        mov     rsi,[io+DRIVER_IO_HANDLE]
        expect SYSTEM_DRIVER_UNLOAD,0
        mov     dword [stage],'ARG!'
        lea     rsi,[oneshot]
        mov     edx,1
        expect SYSTEM_DRIVER_LOAD_PATH,-11
        lea     rdx,[short_cmd]
        expect SYSTEM_DRIVER_LOAD_PATH,-3
        lea     rdx,[long_cmd]
        mov     edi,SYSTEM_DRIVER_LOAD_PATH
        call    system
        test    rax,rax
        jle     report
        mov     [io+DRIVER_IO_HANDLE],rax
        mov     dword [stage],'EXIT'
        mov     ebp,-3
        call    reject
        mov     rsi,[io+DRIVER_IO_HANDLE]
        expect SYSTEM_DRIVER_UNLOAD,-3
        xor     esi,esi
        lea     rdx,[info]
        mov     r10d,DRIVER_INFO_SIZE
        expect SYSTEM_DRIVER_INFO,0
        mov     rax,[info+DRIVER_INFO_NEXT]
        or      rax,[info+DRIVER_INFO_PREV]
        jnz     report
        call    exercise_sound
        mov     dword [stage],'PASS'
report:
        mov     [status],rax
        mov     [length],rdx
        xor     edi,edi
        lea     rsi,[marker]
        lea     rdx,[stage]
        mov     r10d,20
        mov     eax,11
        syscall
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2

exercise_sound:
        mov     dword [stage],'SND '
        lea     rsi,[sound_name]
        mov     edi,SYSTEM_DRIVER_LOAD
        call    system
        test    rax,rax
        jle     report
        mov     [io+DRIVER_IO_HANDLE],rax
        lea     rax,[source]
        mov     [io+DRIVER_IO_INPUT],rax
        lea     rax,[result]
        mov     [io+DRIVER_IO_OUTPUT],rax
        mov     qword [io+DRIVER_IO_CODE],0
        mov     ebx,0x01000100
        call    .get
        mov     ebp,-1
        mov     qword [io+DRIVER_IO_CODE],6
        call    reject
        mov     dword [stage],'GAIN'
        mov     dword [source],0x80000000
        mov     ebx,-4790
        call    .set_get
        mov     dword [source],100
        xor     ebx,ebx
        call    .set_get
        mov     dword [source],-1500
        mov     ebx,-1437
        call    .set_get
        mov     esi,PCM_VOLUME_GET
        expect SYSTEM_PCM_VOLUME,7
        mov     rsi,[io+DRIVER_IO_HANDLE]
        expect SYSTEM_DRIVER_UNLOAD,0
        ret
.set_get:
        mov     qword [io+DRIVER_IO_CODE],6
        mov     qword [io+DRIVER_IO_INPUT_BYTES],4
        mov     qword [io+DRIVER_IO_OUTPUT_BYTES],0
        call    control
        test    rax,rax
        jnz     report
        test    rdx,rdx
        jnz     report
        mov     qword [io+DRIVER_IO_CODE],7
.get:
        mov     qword [io+DRIVER_IO_INPUT_BYTES],0
        mov     qword [io+DRIVER_IO_OUTPUT_BYTES],4
        call    control
        test    rax,rax
        jnz     report
        cmp     rdx,4
        jne     report
        cmp     dword [result],ebx
        jne     report
        ret
sound_name db 'SOUND',0

unauthorized:
        lea     rsi,[asm_name]
        expect SYSTEM_DRIVER_REGISTER,-5
        lea     rsi,[source]
        mov     edx,DRIVER_REQUEST_SIZE
        expect SYSTEM_DRIVER_RECEIVE,-5
        expect SYSTEM_DRIVER_POLL,-5
        mov     esi,1
        xor     edx,edx
        xor     r8d,r8d
        expect SYSTEM_DRIVER_REPLY,-5
        ret

; EBX expected membership: bit 0 asm_drv, bit 1 c_drv. Ignore unrelated
; hardware whose registration can change between the two snapshots.
inventory:
        mov     dword [stage],'ENUM'
        mov     edi,SYSTEM_DRIVER_SNAPSHOT
        xor     esi,esi
        xor     edx,edx
        call    system
        test    rax,rax
        jle     report
        cmp     rax,DRIVER_RECORD_LIMIT
        ja      report
        lea     rsi,[records]
        mov     edx,DRIVER_RECORD_LIMIT*DRIVER_RECORD_SIZE
        call    system
        test    rax,rax
        jle     report
        cmp     rax,DRIVER_RECORD_LIMIT
        ja      report
        mov     ecx,eax
        xor     r8d,r8d
.next:
        mov     rax,[rsi+DRIVER_RECORD_NAME]
        mov     rdx,'asm_drv'
        cmp     rax,rdx
        je      .assembly
        mov     rdx,'c_drv'
        cmp     rax,rdx
        jne     .advance
        bts     r8d,1
        jmp     .found
.assembly:
        bts     r8d,0
.found:
        jc      report
        cmp     dword [rsi+DRIVER_RECORD_CLASS],DRIVER_CLASS_PLATFORM
        jne     report
        cmp     dword [rsi+DRIVER_RECORD_COUNT],1
        jne     report
.advance:
        add     rsi,DRIVER_RECORD_SIZE
        loop    .next
        cmp     r8d,ebx
        jne     report

        ; Traverse the service-only list independently of snapshot order.
        ; Every link must be a live handle, with the previous item as back link.
        mov     dword [stage],'LINK'
        xor     esi,esi
        call    query
        cmp     byte [info+DRIVER_INFO_NAME],0
        jne     report
        mov     r15,[info+DRIVER_INFO_PREV]
        xor     r9d,r9d
        xor     r8d,r8d
.walk:
        mov     rsi,[info+DRIVER_INFO_NEXT]
        test    rsi,rsi
        jz      .tail
        call    query
        cmp     [info+DRIVER_INFO_PREV],r9
        jne     report
        mov     r9,rsi
        mov     rax,'asm_drv'
        cmp     [info+DRIVER_INFO_NAME],rax
        jne     .dll
        cmp     rsi,r13
        jne     report
        bts     r8d,0
        jc      report
        jmp     .walk
.dll:
        mov     rax,'c_drv'
        cmp     [info+DRIVER_INFO_NAME],rax
        jne     report
        cmp     rsi,r14
        jne     report
        bts     r8d,1
        jc      report
        jmp     .walk
.tail:
        cmp     r9,r15
        jne     report
        cmp     r8d,ebx
        jne     report
        ret
query:
        lea     rdx,[info]
        mov     r10d,DRIVER_INFO_SIZE
        expect SYSTEM_DRIVER_INFO,0
        cmp     [info+DRIVER_INFO_HANDLE],rsi
        jne     report
        ret

stale:
        mov     rsi,[old]
        lea     rdx,[info]
        mov     r10d,DRIVER_INFO_SIZE
        expect SYSTEM_DRIVER_INFO,-3
        expect SYSTEM_DRIVER_UNLOAD,-3
        mov     [io+DRIVER_IO_HANDLE],rsi
        mov     ebp,-3
        jmp     reject

exercise:
        mov     dword [stage],'SUM '
        lea     rax,[source]
        mov     [io+DRIVER_IO_INPUT],rax
        mov     qword [io+DRIVER_IO_INPUT_BYTES],8
        lea     rax,[result]
        mov     [io+DRIVER_IO_OUTPUT],rax
        mov     qword [io+DRIVER_IO_OUTPUT_BYTES],4
        mov     dword [source],41
        mov     dword [source+4],1
        call    sum
        mov     dword [stage],'WRAP'
        mov     dword [source],-3
        mov     dword [source+4],7
        mov     qword [io+DRIVER_IO_INPUT_BYTES],DRIVER_IO_MAX
        mov     qword [io+DRIVER_IO_OUTPUT_BYTES],DRIVER_IO_MAX
        call    sum
        mov     qword [io+DRIVER_IO_INPUT_BYTES],8
        mov     qword [io+DRIVER_IO_OUTPUT_BYTES],4
        mov     dword [stage],'CODE'
        mov     ebp,-1
        mov     qword [io+DRIVER_IO_CODE],1
        call    reject
        mov     qword [io+DRIVER_IO_CODE],0
        mov     dword [stage],'IN  '
        mov     qword [io+DRIVER_IO_INPUT_BYTES],7
        call    reject
        mov     qword [io+DRIVER_IO_INPUT_BYTES],8
        mov     dword [stage],'OUT '
        mov     qword [io+DRIVER_IO_OUTPUT_BYTES],3
        call    reject
        mov     qword [io+DRIVER_IO_OUTPUT_BYTES],4

        mov     dword [stage],'SIZE'
        mov     ebp,-10
        mov     qword [io+DRIVER_IO_INPUT_BYTES],DRIVER_IO_MAX+1
        call    reject
        mov     qword [io+DRIVER_IO_INPUT_BYTES],8
        mov     qword [io+DRIVER_IO_OUTPUT_BYTES],-1
        call    reject
        mov     qword [io+DRIVER_IO_OUTPUT_BYTES],4
        mov     dword [stage],'DESC'
        xor     esi,esi
        mov     edx,123
        expect SYSTEM_DRIVER_CONTROL,-11
        test    rdx,rdx
        jnz     report
        mov     ebp,-11
        mov     dword [stage],'READ'
        mov     qword [io+DRIVER_IO_INPUT],0
        call    reject
        lea     rax,[source]
        mov     [io+DRIVER_IO_INPUT],rax
        mov     dword [stage],'WRIT'
        lea     rax,[start]              ; read-only code
        mov     [io+DRIVER_IO_OUTPUT],rax
        call    reject
        lea     rax,[result]
        mov     [io+DRIVER_IO_OUTPUT],rax
        mov     dword [stage],'REC '
        jmp     sum

reject:
        call    control
        movsxd  rcx,ebp
        cmp     rax,rcx
        jne     report
        test    rdx,rdx
        jnz     report
        cmp     qword [result],-1
        jne     report
        ret
sum:
        call    control
        test    rax,rax
        jnz     report
        cmp     rdx,4
        jne     report
        mov     ecx,dword [source]
        add     ecx,dword [source+4]
        cmp     dword [result],ecx
        jne     report
        cmp     dword [result+4],-1
        jne     report
        ret
control:
        mov     qword [result],-1
        lea     rsi,[io]
        mov     edx,123
        mov     edi,SYSTEM_DRIVER_CONTROL
system:
        mov     eax,SYS_SYSTEM
        syscall
        ret

asm_name db 'asm_drv',0
asm_path db '/SYS/DRIVERS/asm_drv.sys',0
dll_path db '/SYS/DRIVERS/c_drv.dll',0
dll_alias db '/sys/drivers/c_drv.DLL',0
outside db '/PROGRAMS/RUN.BIN',0
traversal db '/SYS/DRIVERS/sub/../a.sys',0
empty_dir db '/kolibrios/drivers//a.sys',0
long_base db '/SYS/DRIVERS/sub/1234567890123456.sys',0
bad_ext db '/SYS/DRIVERS/asm_drv.bin',0
no_ext db '/SYS/DRIVERS/asm_drv',0
empty_name db '/SYS/DRIVERS/.sys',0
too_long db '1234567890123456',0
missing db 'absent',0
utility db '/PROGRAMS/LOADDRV.BIN',0
unload_arg db '-u asm_drv',0
marker db '/DRVTEST.BIN',0
oberon_name db 'test_drv',0
oneshot db '/sys/drivers/oneshot.sys',0
long_cmd db 256 dup 'Q'
short_cmd db 'end',0
