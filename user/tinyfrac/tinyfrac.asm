; Native port of Ed Beroset's Tinyfrac and its KolibriOS input controls.
WINDOW_CLIENT_WIDTH = 512
WINDOW_CLIENT_HEIGHT = 256
DEMO_X = 50
DEMO_Y = 50
include '../common/rgb-demo.inc'

virtual at RGB_DATA_END
packed_pixels rb CLIENT_W * CLIENT_H * 3 + 1
origin_x rd 1
origin_y rd 1
zoom rd 1
channel rd 1
cycle_delta rd 1
cycle_left rd 1
end virtual

main:
        mov     dword [origin_x], 200
        mov     dword [origin_y], 120
        mov     dword [zoom], 5
.redraw:
        call    calculate
.present:
        lea     rsi, [packed_pixels]
        lea     rdi, [frame]
        mov     ecx, CLIENT_W * CLIENT_H
.convert:
        mov     eax, [rsi]
        and     eax, 0xffffff
        stosd
        add     rsi, 3
        dec     ecx
        jnz     .convert
        call    present_canvas
.wait:
        mov     rsi, EVENT_FOREVER
        cmp     dword [cycle_left], 0
        je      .event
        mov     esi, 1
.event:
        mov     eax, SYS_WAIT_EVENT
        mov     edi, EVENT_KEY
        syscall
        test    eax, EVENT_KEY
        jz      .cycle_tick
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        and     edx, 0x7f
        cmp     edx, 1
        je      quit
        cmp     dword [cycle_left], 0
        jne     .wait
        cmp     edx, 0x48
        je      .up
        cmp     edx, 0x50
        je      .down
        cmp     edx, 0x4b
        je      .left
        cmp     edx, 0x4d
        je      .right
        cmp     edx, 13
        je      .zoom_in
        cmp     edx, 12
        je      .zoom_out
        cmp     edx, 19
        je      .red
        cmp     edx, 34
        je      .green
        cmp     edx, 48
        je      .blue
        cmp     edx, 23
        je      .inward
        cmp     edx, 24
        je      .outward
        cmp     edx, 17
        jne     .wait
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_BACKGROUND
        lea     rsi, [frame]
        mov     edx, CLIENT_W or (CLIENT_H shl 16)
        mov     r10d, BACKGROUND_TILE
        syscall
        jmp     .wait
.up:
        sub     dword [origin_y], 100
        jmp     .redraw
.down:
        add     dword [origin_y], 100
        jmp     .redraw
.left:
        sub     dword [origin_x], 100
        jmp     .redraw
.right:
        add     dword [origin_x], 100
        jmp     .redraw
.zoom_in:
        inc     dword [zoom]
        mov     eax, [origin_x]
        lea     eax, [eax*2 - 200]
        mov     [origin_x], eax
        mov     eax, [origin_y]
        lea     eax, [eax*2 - 120]
        mov     [origin_y], eax
        jmp     .redraw
.zoom_out:
        dec     dword [zoom]
        add     dword [origin_x], 200
        shr     dword [origin_x], 1
        add     dword [origin_y], 120
        shr     dword [origin_y], 1
        jmp     .redraw
.red:
        mov     dword [channel], 16
        jmp     .redraw
.green:
        mov     dword [channel], 8
        jmp     .redraw
.blue:
        mov     dword [channel], 0
        jmp     .redraw
.inward:
        mov     dword [cycle_delta], -0x08080808
        mov     dword [cycle_left], 159
        jmp     .cycle_step
.outward:
        mov     dword [cycle_delta], 0x08080808
        mov     dword [cycle_left], 160
.cycle_step:
        lea     rdi, [packed_pixels]
        mov     eax, [cycle_delta]
        mov     ecx, CLIENT_W * CLIENT_H * 3 / 4
.add:
        add     [rdi], eax
        add     rdi, 4
        dec     ecx
        jnz     .add
        jmp     .present
.cycle_tick:
        dec     dword [cycle_left]
        jnz     .cycle_step
        jmp     .redraw

; Preserve 16-bit wrap before each signed multiply and the signed high-byte
; escape test of the original fixed-point Mandelbrot routine.
calculate:
        lea     rdi, [packed_pixels]
        mov     r12d, [origin_y]
        sub     r12d, CLIENT_H
        mov     r14d, CLIENT_H
.row:
        mov     r13d, [origin_x]
        sub     r13d, CLIENT_W
        mov     r15d, CLIENT_W
.pixel:
        xor     ebx, ebx
        xor     edx, edx
        xor     esi, esi
.iteration:
        mov     eax, ebx
        sub     eax, edx
        movsx   eax, ax
        lea     r8d, [ebx + edx]
        movsx   r8d, r8w
        imul    eax, r8d
        mov     ecx, [zoom]
        inc     ecx
        shr     eax, cl
        add     eax, r13d
        cmp     ah, 7
        jg      .color
        movsx   r8d, bx
        movsx   edx, dx
        imul    edx, r8d
        dec     ecx
        shr     edx, cl
        add     edx, r12d
        mov     ebx, eax
        inc     sil
        jnz     .iteration
.color:
        lea     eax, [esi * 8]
        movzx   eax, al
        mov     ecx, [channel]
        shl     eax, cl
        mov     [rdi], eax
        add     rdi, 3
        inc     r13d
        dec     r15d
        jnz     .pixel
        inc     r12d
        dec     r14d
        jnz     .row
        ret
