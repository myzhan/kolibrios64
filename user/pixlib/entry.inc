use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
include 'imports.inc'
entry:
        cld
        and     rsp,-16
        mov     esi,case_id
        call    demo_main
        mov     edi,eax
        xor     eax,eax
        syscall
include '../inputbox/native.inc'
read_scan:
        mov     eax,2
        syscall
        mov     eax,edx
        ret
include 'demo.inc'
