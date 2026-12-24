; Native x86-64 port of IgorA’s CNC editor.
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
include '../common/clipboard.inc'
FILE_DIALOG_LONG = 1
FILE_DIALOG_FILTERED = 1
include '../common/image-record.inc'
MAX_DIMENSION = 4096
SYS_READ = 5
SYS_SEEK = 7
virtual at 0x100600000
FRAME_POINTER = 1
dialog_pid rq 1
dialog_reader rq 1
dialog_path rb 4096
dialog_arg rb 288
png_record rb IMAGE_RECORD_BYTES
png_storage
inflate_storage
scanline rb MAX_DIMENSION*8+1
cache_y rd 1
save_png_a rd 1
save_png_b rd 1
file_header rb 64
save_png_data rb MAX_DIMENSION*3+48
render_width rd 1
render_height rd 1
view_width = render_width
view_height = render_height
align 16
demo_bss = $
end virtual
entry:
        cld
        fninit
        and     rsp,-16
        mov     rbx,rdi
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,598 or (386 shl 16)
        mov     edx,45 or (55 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      quit
        set_native_caption caption
        lea     rsi,[demo_initial]
        lea     rdi,[demo_rw]
        mov     ecx,demo_initial_end-demo_initial
        rep movsb
        mov     rdi,rbx
        call    cnc_main
quit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
block_pointer:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        mov     eax,eax
        shl     rdx,32
        or      rax,rdx
        ret
scroll_sample:
        mov     edi,SYSTEM_POINTER_SCROLL
        mov     eax,SYS_SYSTEM
        syscall
        mov     eax,eax
        shl     rdx,32
        or      rax,rdx
        ret

; Walk one clipboard revision backwards, skipping images and file lists.
; Read one extra byte so a truncated text slot can never be pasted.
latest_text:
        push    rbx
        push    r12
        push    r13
        mov     rbx,rdi
        mov     edi,SYSTEM_CLIP_COUNT
        mov     eax,SYS_SYSTEM
        syscall
        mov     r12,rax
        mov     r13,rdx
.next:
        dec     r12
        js      .empty
        mov     edi,SYSTEM_CLIP_SNAPSHOT
        mov     rsi,r12
        mov     rdx,rbx
        mov     r10d,4097
        mov     r8,r13
        xor     r9d,r9d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .out
        cmp     edx,CLIPBOARD_TEXT
        jne     .next
        jmp     .out
.empty:
        xor     eax,eax
.out:
        pop     r13
        pop     r12
        pop     rbx
        ret
choose_model:
        push    rbx
        xor     ebx,ebx
        test    edi,edi
        jnz     .save
        call    open_file_dialog
        jmp     .started
.save:
        call    open_save_dialog
.started:
        test    rax,rax
        js      .done
.poll:
        call    poll_file_dialog
        test    eax,eax
        jz      .wait
        lea     rbx,[dialog_path]
.wait:
        cmp     qword [dialog_pid],0
        je      .done
        xor     edi,edi
        mov     esi,2
        mov     eax,SYS_WAIT_EVENT
        syscall
        jmp     .poll
.done:
        mov     rax,rbx
        pop     rbx
        ret
include '../common/native-calls.inc'
include '../common/decimal.inc'
include '../common/open-dialog.inc'
include '../common/fileio.inc'
include '../common/raster-png.inc'
include 'core.inc'

modifiers:
        mov     edi,SYSTEM_INPUT_ACTIVITY
        mov     eax,SYS_SYSTEM
        syscall
        mov     eax,edx
        ret
sine:
        push    rax
        movsd   [rsp],xmm0
        fld     qword [rsp]
        fsin
        fstp    qword [rsp]
        movsd   xmm0,[rsp]
        pop     rax
        ret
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
toolbar_pixels:
        lea     rax,[icons]
        ret
caption db 'CNC editor 07.05.25'
.end:
dialog_filter db 'nc',0
font file '../charsets/fonts/cp866-6x9.raw'
align 4
icons file 'toolbar.raw'
