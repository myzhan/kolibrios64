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
include '../common/fileio.inc'
FRAME_POINTER = 1
frame = pixels
include '../common/native-calls.inc'
INFLATE_ZLIB = 1
include '../common/inflate.inc'

virtual at 0x100600000
        inflate_storage
source_ptr rq 1
source_end rq 1
bitmaps rb asset_size
align 16
cm_bss = $
end virtual
assert cm_bss < 0x1007f0000

inflate_source_byte:
        mov     rax,[source_ptr]
        cmp     rax,[source_end]
        jae     .bad
        inc     qword [source_ptr]
        movzx   eax,byte [rax]
        ret
.bad:
        mov     eax,-1
        ret

pointer_state:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        shl     rdx,32
        mov     eax,eax
        or      rax,rdx
        ret

entry:
        cld
        and     rsp,-16
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,width_px or (height_px shl 16)
        mov     edx,((1024-width_px)/2) or (((768-height_px)/2-24) shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .exit
        ; Reuse the frame buffer for compressed input until first draw.
        mov     edi,57
        mov     esi,width_px*height_px*4
        xor     edx,edx
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .exit
        mov     [pixels],rax
        mov     [source_ptr],rax
        mov     rsi,rax
        lea     rdi,[asset_path]
        mov     edx,width_px*height_px*4
        call    load_bounded
        test    rax,rax
        jle     .exit
        add     rax,[pixels]
        mov     [source_end],rax
        call    inflate_start
        test    eax,eax
        jnz     .exit
        lea     rbp,[bitmaps]
        xor     r12d,r12d
.unpack:
        call    inflate_next
        test    eax,eax
        js      .exit
        mov     [rbp+r12],al
        inc     r12d
        cmp     r12d,asset_size
        jb      .unpack
        call    inflate_next
        cmp     eax,-2
        jne     .exit
        lea     rdi,[bitmaps]
        call    run_game
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
font = caption
