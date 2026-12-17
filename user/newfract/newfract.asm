; Newton fractal by 0CorErr, translated to FASM by dunkaist.
; Native drawing and input with the original Newton iteration and palette.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/events.inc'

WINDOW_WIDTH = 952
WINDOW_HEIGHT = 696
MAX_ITERATIONS = 101

virtual at 0x100600000
upload         rd 65536
upload_end:
frame          rq 1
saver_sequence rq 1
saver          rb 1
end virtual

start:
        cld
        cmp     dword [rdi], '@ss'
        sete    byte [saver]
        mov     r14d, WINDOW_WIDTH
        mov     r15d, WINDOW_HEIGHT
        je      .fullscreen_size
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, WINDOW_WIDTH or (WINDOW_HEIGHT shl 16)
        mov     edx, 36 or (20 shl 16)
        xor     r10d, r10d
        syscall
        test    eax, eax
        jnz     quit
        set_native_caption title
        mov     esi, WINDOW_WIDTH * WINDOW_HEIGHT * 4
        call    allocate
        js      quit
        jmp     .draw
.fullscreen_size:
        call    acquire_stripes
        call    allocate_indices
        jns     .draw
        mov     esi, FULLSCREEN_RELEASE
        call    fullscreen
        call    acquire_legacy_stripes
        call    allocate_indices
        js      quit
.draw:
        mov     [frame], rax
        call    render_fractal
        cmp     byte [saver], 0
        jne     .present_fullscreen
        mov     rdi, [frame]
        mov     esi, CLIENT_X
        mov     edx, CLIENT_Y
        mov     r10d, WINDOW_WIDTH
        mov     r8d, WINDOW_HEIGHT
        mov     eax, SYS_BLIT
        syscall
        jmp     .wait
.present_fullscreen:
        call    saver_arm
        call    present_stripes
.wait:
        mov     edi, EVENT_KEY
        mov     rsi, EVENT_FOREVER
        cmp     byte [saver], 0
        je      .poll
        mov     esi, 10
.poll:
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, eax
        js      quit
        test    eax, EVENT_KEY
        jz      .idle
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jz      quit
        ; Run may still be releasing the key that launched the saver.
        cmp     dl, 0x9c                ; Enter break
        jne     .idle
        call    saver_arm
.idle:
        call    saver_check
        jmp     .wait

; Only the upper half of the index image is needed for the saver.
allocate_indices:
        lea     esi, [r15 + 1]
        shr     esi, 1
        imul    esi, r14d
allocate:
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_HEAP_RESIZE
        syscall
        test    rax, rax
        ret

render_row:
        mov     eax, r15d
        dec     eax
        sub     eax, ebp
        cmp     eax, ebp
        cmova   eax, ebp
        imul    eax, r14d
        add     rax, [frame]
        mov     rsi, rax
        lea     rdx, [palette]
        mov     ecx, r14d
.pixel:
        movzx   eax, byte [rsi]
        inc     rsi
        mov     eax, [rdx + rax*4]
        stosd
        dec     ecx
        jnz     .pixel
        ret

; The Newton map for z^3 - 1 is symmetric around the real axis.
; Compute one row at a time and write the same colors to its reflection.
; R14D/R15D hold the image dimensions.
render_fractal:
        mov     r12, [frame]
        mov     eax, r15d
        dec     eax
        imul    eax, r14d
        lea     r13, [r12 + rax*4]
        lea     ebp, [r15 + 1]
        shr     ebp, 1
.row:
        mov     eax, ebp
        neg     eax
        test    r15b, 1
        jz      .even
        inc     eax
        jmp     .row_coordinate
.even:
        cmp     ebp, 1
        jne     .row_coordinate
        xor     eax, eax               ; sample y=0 across the central pair
.row_coordinate:
        cvtsi2ss xmm7, eax
        divss   xmm7, [scale]
        mov     ebx, r14d
        shr     ebx, 1
        neg     ebx
        xor     esi, esi
.pixel:
        cvtsi2ss xmm0, ebx
        divss   xmm0, [scale]
        movaps  xmm1, xmm7
        movaps  xmm4, xmm0
        movaps  xmm5, xmm1
        xor     ecx, ecx
.iterate:
        movaps  xmm2, xmm0
        movaps  xmm3, xmm1
        mulss   xmm2, xmm2
        mulss   xmm3, xmm3
        movaps  xmm6, xmm2
        addss   xmm6, xmm3
        ucomiss xmm6, [escape_squared]
        jae     .color
        mulss   xmm4, xmm4
        mulss   xmm5, xmm5
        addss   xmm4, xmm5
        ucomiss xmm4, [tolerance_squared]
        jb      .color

        ; P = (x² + y²)². Next x = (x² - y²)/(3P) + 2x/3.
        ; Next y = (P - x)/P * 2y/3.
        mulss   xmm6, xmm6
        subss   xmm2, xmm3
        movaps  xmm3, xmm6
        mulss   xmm3, [three]
        divss   xmm2, xmm3
        movaps  xmm3, xmm0
        addss   xmm3, xmm3
        divss   xmm3, [three]
        addss   xmm2, xmm3
        movaps  xmm3, xmm6
        subss   xmm3, xmm0
        divss   xmm3, xmm6
        mulss   xmm3, xmm1
        addss   xmm3, xmm3
        divss   xmm3, [three]
        movaps  xmm4, xmm0
        subss   xmm4, xmm2
        movaps  xmm5, xmm1
        subss   xmm5, xmm3
        movaps  xmm0, xmm2
        movaps  xmm1, xmm3
        inc     ecx
        cmp     ecx, MAX_ITERATIONS
        jb      .iterate
.color:
        mov     eax, ecx
        xor     edx, edx
        mov     ecx, PALETTE_COUNT
        div     ecx
        cmp     byte [saver], 0
        je      .bgrx
        mov     [r12 + rsi], dl
        jmp     .next
.bgrx:
        lea     rax, [palette]
        mov     eax, [rax + rdx*4]
        mov     [r12 + rsi*4], eax
        mov     [r13 + rsi*4], eax
.next:
        inc     ebx
        inc     esi
        cmp     esi, r14d
        jb      .pixel
        cmp     byte [saver], 0
        je      .window_row
        add     r12, r14
        jmp     .advance
.window_row:
        lea     r12, [r12 + r14*4]
        mov     eax, r14d
        shl     eax, 2
        sub     r13, rax
.advance:
        dec     ebp
        jnz     .row
        ret

title db 'Newton fractal'
.end:
scale             dd 250.0
three             dd 3.0
escape_squared    dd 10000000.0
tolerance_squared dd 0.0000001
palette:
        dd 0xc5037d, 0x6d398b, 0x454e99, 0x2a71af, 0x0696bb, 0x008f5a
        dd 0x8dbb25, 0xf3e500, 0xfcc609, 0xf28e1c, 0xe96220, 0xe32322
PALETTE_COUNT = ($ - palette) / 4

include '../common/fullscreen-stripes.inc'
