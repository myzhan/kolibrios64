; Native File Speed benchmark. The original block sizes and sampling
; intervals are retained by the benchmark frontend.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/file-write.inc'
include '../common/volumes.inc'

FILE_DIALOG_LONG = 1
virtual at 0x100600000
frame rd 420*316
dialog_pid rq 1
dialog_reader rq 1
dialog_arg rb 32
dialog_path rb PROCESS_PIPE_BYTES
align 16
fspeed_bss = $
end virtual

start:
        cld
        and     rsp,-16
        mov     r12,rdi
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,420 or (316 shl 16)
        mov     edx,100 or (100 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .exit
        set_native_caption caption
        mov     rdi,r12
        call    file_speed
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

pick_result:
        call    poll_file_dialog
        test    eax,eax
        jz      .empty
        lea     rax,[dialog_path]
.empty: ret

pick_pending:
        xor     eax,eax
        cmp     qword [dialog_pid],0
        setne   al
        ret

; The media snapshot prevents a removable volume replacement from
; redirecting an active benchmark to another file.
media_generation:
        mov     eax,SYS_VOLUMES
        mov     edi,VOLUMES_SNAPSHOT
        syscall
        mov     rax,r9
        ret

; SysV: path, buffer, bytes, offset, media generation. Return bytes or errno.
benchmark_write:
        mov     r9,rcx
        mov     r10,rdx
        mov     rdx,rsi
        mov     rsi,rdi
        mov     rdi,(1 shl MUTATE_CHECK_MEDIA_BIT) or MUTATE_WRITE_AT
        mov     eax,11
        syscall
        test    rax,rax
        cmovz   rax,rdx
        ret

memset:
        mov     r8,rdi
        mov     eax,esi
        mov     rcx,rdx
        rep stosb
        mov     rax,r8
        ret

include '../common/native-calls.inc'
include '../common/open-dialog.inc'
include '../common/decimal.inc'
include 'core.inc'
caption db 'File Speed'
.end:
font file '../charsets/fonts/cp866-6x9.raw'
