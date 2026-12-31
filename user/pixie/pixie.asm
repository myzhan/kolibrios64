; Native Pixie folder player.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

WINDOW_CLIENT_WIDTH = 322
WINDOW_CLIENT_HEIGHT = 425
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/decimal.inc'
include '../common/dirent.inc'

FILE_DIALOG_LONG = 1
FILE_DIALOG_FILTERED = 1
dialog_filter db 'mp3,wav,xm',0
virtual at 0x100600000
frame       rd CLIENT_W * CLIENT_H
dialog_pid  rq 1
dialog_reader rq 1
dialog_arg  rb 32 + 256
dialog_path rb PROCESS_PATH_BYTES
align 16
folder_entry rb UTF8_DIRENT_LONG_SIZE
entry_name = folder_entry + UTF8_DIRENT_NAME
assert UTF8_DIRENT_LONG_NAME_BYTES = 984
CMM_DATA = $
end virtual

start:
        cld
        and     rsp,-16
        mov     r8,rdi
        lea     rsi,[cmm_initial]
        lea     rdi,[cmm_rw]
        mov     ecx,cmm_initial_end-cmm_initial
        rep     movsb
        mov     rdi,r8
        call    cmm_entry
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

; Pack the work area's inclusive X and Y ranges into two dwords.
work_area:
        mov     edi,SYSTEM_SCREEN_WORKAREA
        mov     eax,SYS_SYSTEM
        syscall
        jmp     pack_xy

; SYS_POLL consumes the queued event. Sample live cursor coordinates
; separately while the pointer is held, even outside this client.
pointer_event:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        jmp     pack_xy
drag_pointer:
        mov     edi,SYSTEM_POINTER_CLIENT
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .unavailable
        mov     eax,r9d
pack_xy:
        shl     rdx,32
        or      rax,rdx
        ret
drag_pointer.unavailable:
        xor     eax,eax
        ret

ReadFolderEntry:
        mov     rsi,rdi
        mov     edi,SYSTEM_READDIR_UTF8_LONG
        lea     rdx,[folder_entry]
        mov     r10d,UTF8_DIRENT_LONG_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        ret

picked_file:
        sub     rsp,8
        call    poll_file_dialog
        add     rsp,8
        test    eax,eax
        jz      .out
        lea     rax,[dialog_path]
.out:
        ret

picker_process:
        mov     rax,[dialog_pid]
        ret

child_status:
        mov     rsi,rdi
        mov     edi,5                   ; PROC_WAIT
        mov     eax,10
        syscall
        test    rax,rax
        cmovz   rax,rdx
        ret

include '../common/volumes.inc'
media_generation:
        mov     edi,VOLUMES_SNAPSHOT
        mov     eax,SYS_VOLUMES
        syscall
        mov     rax,r9
        ret

delete_file:
        mov     r8,rsi
        mov     rsi,rdi
        mov     rdi,(1 shl MUTATE_CHECK_MEDIA_BIT) or 2
        mov     eax,11
        syscall
        ret

modifiers:
        mov     edi,SYSTEM_INPUT_ACTIVITY
        mov     eax,SYS_SYSTEM
        syscall
        mov     eax,edx
        ret

; Return the client origin only when the rendered frame has the expected size.
window_origin:
        mov     r8,rdi
        mov     edi,SYSTEM_WINDOW_GEOMETRY
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rdx,r8
        mov     rdx,-1
        cmovne  rax,rdx
        ret

; Return an INI value's byte count and copy it into the bounded output buffer.
; RDI = source, ESI = length, RDX = key, RCX = output, R8D = capacity.
pixie_setting:
        push    rbx
        push    r12
        sub     rsp,8
        mov     rbx,rcx
        mov     r12d,r8d
        mov     ecx,esi
        lea     rsi,[pixie_section]
        call    ini_value
        jc      .missing
        cmp     ecx,r12d
        jae     .missing
        mov     eax,ecx
        mov     rdi,rbx
        rep     movsb
        mov     byte [rdi],0
        jmp     .out
.missing:
        mov     eax,-1
.out:
        add     rsp,8
        pop     r12
        pop     rbx
        ret

memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep movsb
        ret

memmove:
        mov     rax,rdi
        cmp     rdi,rsi
        jbe     memcpy
        test    rdx,rdx
        jz      .done
.backward:
        dec     rdx
        mov     cl,[rsi+rdx]
        mov     [rdi+rdx],cl
        jnz     .backward
.done:
        ret

include '../common/open-dialog.inc'
include '../common/native-calls.inc'
cmm_call = native_call
cmm_ticks = clock_ticks
include '../common/ini.inc'
INI_LONG_VALUES = PROCESS_PATH_BYTES
include '../common/ini-edit.inc'
include '../common/fileio.inc'
TEXT_CYRILLIC_UTF8 = 1
include '../common/text.inc'
font = video_font
pixie_section db 'Pixie',0
align 4
pixie_skin: file 'skin.bin'
include 'core.inc'
