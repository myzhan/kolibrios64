; Native port of randall / macgub's Buddhabrot renderer.
WINDOW_CLIENT_WIDTH = 600
WINDOW_CLIENT_HEIGHT = 600
DEMO_X = 50
DEMO_Y = 50
include '../common/rgb-demo.inc'

BATCH = 25000
PASSES = 100000000 / BATCH
virtual at RGB_DATA_END
orbit rq 50
rng rd 6
passes rd 1
preview rd CLIENT_W
end virtual

main:
        lea     rsi, [seeds]
        lea     rdi, [rng]
        mov     ecx, 6
        rep movsd
        lea     r14, [frame]
        lea     r15, [orbit]
.batch:
        mov     ebp, BATCH
.sample:
        call    random_coordinate
        movaps  xmm1, xmm0
        call    random_coordinate
        xorps   xmm4, xmm4
        xorps   xmm5, xmm5
        xor     ecx, ecx
.iterate:
        movaps  xmm2, xmm4
        movaps  xmm3, xmm5
        mulss   xmm2, xmm4
        mulss   xmm3, xmm5
        subss   xmm2, xmm3
        addss   xmm2, xmm0
        mulss   xmm4, xmm5
        addss   xmm4, xmm4
        addss   xmm4, xmm1
        movaps  xmm5, xmm4
        movaps  xmm4, xmm2
        movss   dword [r15 + rcx*8], xmm4
        movss   dword [r15 + rcx*8 + 4], xmm5
        mulss   xmm2, xmm2
        movaps  xmm3, xmm5
        mulss   xmm3, xmm3
        addss   xmm2, xmm3
        ucomiss xmm2, dword [escape_radius_squared]
        ja      .escaped
        inc     ecx
        cmp     ecx, 50
        jb      .iterate
        jmp     .next
.escaped:
        test    ecx, ecx
        jz      .next
.record:
        dec     ecx
        movss   xmm0, dword [r15 + rcx*8]
        movss   xmm1, dword [r15 + rcx*8 + 4]
        addss   xmm0, dword [half]
        mulss   xmm0, dword [magnification]
        mulss   xmm1, dword [magnification]
        addss   xmm0, dword [center]
        addss   xmm1, dword [center]
        cvtss2si eax, xmm0
        cvtss2si edx, xmm1
        cmp     eax, CLIENT_W
        jae     .outside
        cmp     edx, CLIENT_H
        jae     .outside
        imul    edx, CLIENT_W
        add     edx, eax
        inc     dword [r14 + rdx*4]
.outside:
        test    ecx, ecx
        jnz     .record
.next:
        dec     ebp
        jnz     .sample
        inc     dword [passes]
        cmp     dword [passes], PASSES
        je      .finish
        ; Show an early preview; the full histogram stays intact in frame.
        cmp     dword [passes], 1
        jne     .poll
        call    normalize_image
.poll:
        mov     edi, EVENT_KEY
        xor     esi, esi
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jz      .batch
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        jne     .batch
        jmp     quit
.finish:
        call    normalize_image
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_WINDOW_TITLE
        lea     rsi, [ready_title]
        mov     edx, ready_title_end - ready_title
        syscall
.wait:
        mov     edi, EVENT_KEY
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      quit
        cmp     edx, 0x42
        jne     .wait
        mov     edi, SYSTEM_BACKGROUND
        lea     rsi, [frame]
        mov     edx, CLIENT_W or (CLIENT_H shl 16)
        mov     r10d, BACKGROUND_STRETCH
        mov     eax, SYS_SYSTEM
        syscall
        jmp     .wait

; XORWOW, followed by signed integer-to-float scaling in the original order.
random_coordinate:
        mov     edx, [rng]
        mov     eax, edx
        shr     edx, 2
        xor     edx, eax
        mov     eax, [rng + 4]
        mov     [rng], eax
        mov     eax, [rng + 8]
        mov     [rng + 4], eax
        mov     eax, [rng + 12]
        mov     [rng + 8], eax
        mov     eax, [rng + 16]
        mov     [rng + 12], eax
        mov     edi, eax
        shl     eax, 4
        xor     eax, edi
        xor     eax, edx
        shl     edx, 1
        xor     eax, edx
        mov     [rng + 16], eax
        add     dword [rng + 20], 362437
        add     eax, [rng + 20]
        cvtsi2ss xmm0, eax
        mulss   xmm0, dword [rand_scale]
        mulss   xmm0, dword [range]
        ret

normalize_image:
        mov     ecx, CLIENT_W * CLIENT_H
        mov     rsi, r14
        xor     edx, edx
        mov     ebx, -1
.extrema:
        lodsd
        cmp     edx, eax
        cmovb   edx, eax
        cmp     ebx, eax
        cmova   ebx, eax
        dec     ecx
        jnz     .extrema
        sub     edx, ebx
        jz      .done
        cvtsi2ss xmm2, edx
        mov     rsi, r14
        xor     r13d, r13d
.row:
        lea     rdi, [preview]
        mov     ecx, CLIENT_W
.pixel:
        lodsd
        sub     eax, ebx
        cvtsi2ss xmm0, eax
        addss   xmm0, xmm0
        divss   xmm0, xmm2
        minss   xmm0, dword [one]
        mulss   xmm0, dword [brightness]
        cvtss2si eax, xmm0
        stosd
        dec     ecx
        jnz     .pixel
        cmp     dword [passes], PASSES
        je      .save
        push    rsi
        lea     rdi, [preview]
        mov     eax, SYS_BLIT
        mov     r10d, CLIENT_W
        mov     r8d, 1
        mov     esi, CLIENT_X
        lea     edx, [r13 + CLIENT_Y]
        syscall
        pop     rsi
        jmp     .next
.save:
        lea     rdi, [rsi - STRIDE]
        push    rsi
        lea     rsi, [preview]
        mov     ecx, CLIENT_W
        rep movsd
        pop     rsi
.next:
        inc     r13d
        cmp     r13d, CLIENT_H
        jb      .row
        cmp     dword [passes], PASSES
        je      present_canvas
.done:
        ret

seeds dd 123456789, 362436069, 521288629, 88675123, 5783321, 6615241
escape_radius_squared dd 10.0
half dd 0.5
magnification dd 240.0
center dd 300.0
range dd 4.2
rand_scale dd 2.3283064e-10
one dd 1.0
brightness dd 255.0
ready_title db 'Buddhabrot - Press F8 to set image as wallpaper'
ready_title_end:
