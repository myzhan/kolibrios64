; python3 user/dicty/generate.py (tools/cmm64.py with shared headers)
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,entry-APP_BASE
        dq 0
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/keyboard-layout.inc'
include '../common/clipboard.inc'
virtual at 0x100600000
FRAME_POINTER = 1
align 16
frame_w rd 1
frame_h rd 1
align 16
CMM_DATA = $
end virtual
entry:
        cld
        and     rsp,-16
        mov     r12,rdi
        lea     rsi,[cmm_initial]
        lea     rdi,[cmm_rw]
        mov     ecx,cmm_initial_end-cmm_initial
        rep movsb
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,500 or (326 shl 16)
        mov     edx,215 or (120 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        mov     rdi,r12
        call    cmm_entry
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
; Return text and the modifier snapshot of the same queued event.
dicty_key:
        mov     edi,SYSTEM_READ_KEY_EVENT
        mov     eax,SYS_SYSTEM
        syscall
        movzx   r9d,r9b
        shl     r9,48
        movzx   edx,dx
        shl     rdx,32
        or      rdx,r9
        mov     eax,eax
        or      rax,rdx
        ret
; Low dword = client coordinates (-1 outside), high dword = button state.
dicty_pointer:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        mov     eax,eax
        shl     rdx,32
        or      rax,rdx
        ret
; Only text at the revision inspected by COUNT may replace a query.
; SysV (destination, capacity, encoding out). Read just a prefix even for
; clipboard entries larger than the edit box.
dicty_clipboard:
        push    rdi
        push    rsi
        push    rdx
        mov     edi,SYSTEM_CLIP_COUNT
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     .empty
        mov     r8,rdx
        lea     rsi,[rax-1]
        mov     rdx,[rsp+16]
        mov     r10d,[rsp+8]
        xor     r9d,r9d
        call    clipboard_read_snapshot_slice
        test    rax,rax
        jle     .empty
        cmp     edx,CLIPBOARD_TEXT
        jne     .empty
        mov     rcx,[rsp]
        mov     [rcx],r9d
        jmp     .done
.empty:
        xor     eax,eax
.done:
        add     rsp,24
        ret

; SysV (text, scratch, size, source encoding, target encoding, capacity).
dicty_convert:
        xchg    rdi,rsi
        mov     eax,edx
        mov     r10d,r9d
        mov     r9d,ecx
        call    clipboard_convert
        jnc     .done
        xor     eax,eax
.done:
        ret

include '../common/clipboard-snapshot.inc'
include '../common/clipboard-text.inc'
include '../common/native-calls.inc'
include '../common/fileio.inc'
include 'core.inc'
font file '../charsets/fonts/cp866-8x16.raw'
