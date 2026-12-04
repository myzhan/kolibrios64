; Native KPack. Original LZMA v4.32 encoder and 7-Zip SDK decoder.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../common/window.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/system.inc'
virtual at 0x100600000
frame rd 490*350
dialog_pid rq 1
dialog_arg rb 32
dialog_path rb 128
align 16
kp_bss = $
end virtual
macro copy_initial prefix
        lea     rdi,[prefix#_rw]
        lea     rsi,[prefix#_initial]
        mov     ecx,prefix#_initial_end-prefix#_initial
        rep movsb
end macro
start:
        cld
        and     rsp,-16
        mov     r12,rdi
        copy_initial kp_encode
        copy_initial kp_decode
        copy_initial kp_client
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,490 or (350 shl 16)
        mov     edx,250 or (100 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        mov     rdi,r12
        call    kpack_main
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
include '../common/native-calls.inc'
include '../common/decimal.inc'
include '../common/open-dialog.inc'
pick_pending:
        xor     eax,eax
        cmp     qword [dialog_pid],0
        setne   al
        ret
pick_result:
        call    poll_file_dialog
        test    eax,eax
        jz      .out
        lea     rax,[dialog_path]
.out:   ret
memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep movsb
        ret
memset:
        mov     r8,rdi
        mov     eax,esi
        mov     rcx,rdx
        rep stosb
        mov     rax,r8
        ret
include 'encode.inc'
kp_decode_bss = kp_encode_end
include 'decode.inc'
include 'client.inc'
caption db 'KPack - Kolibri Packer'
.end:
font file '../charsets/fonts/cp866-6x9.raw'
