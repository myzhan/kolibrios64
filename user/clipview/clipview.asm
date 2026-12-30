; python3 tools/cmm64.py user/clipview/clipview.cmm --emit asm -o user/clipview/core.inc
use64
TEXT_UNICODE_UTF8 = 1
TEXT_DYNAMIC_STRIDE = 1
TEXT_FRAME_POINTER = 1
FRAME_POINTER = 1
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/clipboard.inc'
include '../common/editor-limits.inc'
include '../common/console.inc'
include '../common/process.inc'
include '../common/tmpdisk.inc'
include '../common/volumes.inc'
include '../common/screen.inc'
include '../common/keyboard-layout.inc'

virtual at 0x100600000
frame rq 1
frame_w rd 1
frame_h rd 1
align 16
CMM_DATA = $
end virtual

start:
        cld
        and     rsp,-16
        lea     rsi,[cmm_initial]
        lea     rdi,[cmm_rw]
        mov     ecx,cmm_initial_end-cmm_initial
        rep movsb
        set_native_caption caption
        call    cmm_entry
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

caption db 'Clipboard Viewer'
.end:
tiny_limit dd TINYPAD_CAPACITY
cedit_limit dd CEDIT_CAPACITY
image_limit dd CLIPBOARD_MAX_IMAGE_BYTES

clip_count:
        push    rdi
        mov     edi,SYSTEM_CLIP_COUNT
        mov     eax,SYS_SYSTEM
        syscall
        pop     rdi
        mov     [rdi],rdx
        ret

; SysV (index, destination, capacity, revision, offset, type_and_encoding)
clip_read:
        push    r9
        mov     r9,r8
        mov     r8,rcx
        mov     r10d,edx
        mov     rdx,rsi
        mov     esi,edi
        mov     edi,SYSTEM_CLIP_TYPED_SNAPSHOT
        mov     eax,SYS_SYSTEM
        syscall
        pop     rdi
        mov     [rdi],edx
        mov     [rdi+4],r9d
        ret

clip_pop:
        mov     rsi,rdi
        mov     edi,SYSTEM_CLIP_POP_AT
        jmp     system_call
clip_clear:
        mov     edi,SYSTEM_CLIP_CLEAR
        jmp     system_call
resize_heap:
        mov     esi,edi
        mov     edi,SYSTEM_HEAP_RESIZE
system_call:
        mov     eax,SYS_SYSTEM
        syscall
        ret

; Reuse temporary volume zero, or create a sparse FAT32 volume on demand.
temporary_disk:
        mov     esi,edi
        xor     edx,edx
        mov     r10d,64
        mov     edi,SYSTEM_TMPDISK
        jmp     system_call
media_generation:
        mov     eax,SYS_VOLUMES
        mov     edi,VOLUMES_SNAPSHOT
        syscall
        mov     rax,r9
        ret
; SysV (operation, path, data, size, generation). Keep all file operations
; on the original medium, including cleanup when the editor cannot start.
mutate:
        mov     r10d,ecx
        bts     rdi,MUTATE_CHECK_MEDIA_BIT
        mov     eax,11                  ; SYS_MUTATE
        syscall
        ret
current_pid:
        mov     edi,PROCESS_SELF
        mov     eax,SYS_PROCESS
        syscall
        ret
spawn_editor:
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        ret

read_scan:
        mov     edi,SYSTEM_READ_KEY_EVENT
        mov     eax,SYS_SYSTEM
        syscall
        mov     eax,edx
        test    r9b,INPUT_ACTIVITY_CTRL
        jz      .out
        or      eax,0x200
.out:
        ret
poll_press:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jnz     .done
        mov     eax,-1
.done:
        ret

append_number:
        mov     rax,rsi
        call    format_decimal
        lea     rax,[rdi-1]
        ret
to_utf8:
        xchg    rsi,rdi
        mov     eax,edx
        mov     r9d,ecx
        mov     r10d,r8d
        xor     r8d,r8d
        call    clipboard_convert
        jnc     .done
        xor     eax,eax
.done:
        ret

include '../common/clipboard-text.inc'
include '../common/decimal.inc'
include '../common/native-calls.inc'
include '../common/text.inc'
font = video_font
cmm_call = native_call
cmm_ticks = clock_ticks
include 'core.inc'
