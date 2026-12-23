; Native Appearance, based on cmm_apps/appearance.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 560
WINDOW_CLIENT_HEIGHT = 445
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/setup.inc'
include '../common/console.inc'
include '../common/process.inc'

virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
include '../common/dialog-storage.inc'
button_style rd 1
skin_buffer rb SKIN_MAX_BYTES
align 16
skin_file_workspace = $
end virtual
start:
        cld
        and     rsp,-16
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or CLIENT_H shl 16
        mov     edx,232 or 80 shl 16
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        mov     eax,SYS_SYSTEM
        syscall
        lea     rsi,[cmm_initial]
        lea     rdi,[cmm_rw]
        mov     ecx,cmm_initial_end-cmm_initial
        rep movsb
        call    cmm_entry
        xor     edi,edi
        xor     eax,eax
        syscall
caption db 'Appearance'
.end:

; SysV wrappers for INI spans and the shared KPack decoder.
include '../common/ini-c.inc'
install_skin:
        lea     rsi,[skin_buffer]
        call    load_skin_bytes
        test    rax,rax
        jle     .bad
        mov     rdx,rax
        lea     rsi,[skin_buffer]
        mov     edi,SYSTEM_SET_SKIN
        mov     eax,SYS_SYSTEM
        syscall
        ret
.bad:
        mov     eax,-1
        ret
wait_result:
        mov     rsi,rdi
        mov     edi,PROC_WAIT_BLOCK
        mov     eax,SYS_PROCESS
        syscall
        test    eax,eax
        cmovz   rax,rdx
        ret
pick_folder:
        push    rbx
        mov     rbx,rdi
        call    open_folder_dialog
        test    rax,rax
        js      .no
.loop:
        call    poll_file_dialog
        test    eax,eax
        jnz     .selected
        cmp     qword [dialog_pid],0
        je      .no
        mov     edi,EVENT_CHILD_EXIT
        mov     r10,[dialog_pid]
        mov     rsi,-1
        mov     eax,SYS_WAIT_EVENT
        syscall
        jmp     .loop
.selected:
        mov     rdi,rbx
        lea     rsi,[dialog_path]
        mov     ecx,PROCESS_PATH_BYTES
        rep     movsb
        mov     rdi,[dialog_pid]
        test    rdi,rdi
        jz      .ok
        call    wait_result
        mov     qword [dialog_pid],0
.ok:
        mov     eax,1
        pop     rbx
        ret
.no:
        xor     eax,eax
        pop     rbx
        ret

include '../common/native-calls.inc'
include '../common/fileio.inc'
include '../common/ini.inc'
include '../common/ini-edit.inc'
include '../common/decimal.inc'
include '../common/open-dialog.inc'
include '../common/text.inc'
include '../common/button.inc'
include '../common/skin-file.inc'
font = video_font
frame_w dd CLIENT_W
frame_h dd CLIENT_H
; Retain both the queued press and the live button state while dragging.
appearance_pointer:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        mov     eax,eax
        shl     rdx,32
        or      rax,rdx
        ret

cmm_call = native_call
cmm_call_at = native_call          ; sixth SysV argument remains in r9
CMM_DATA = kp_decode_end
include 'core.inc'
