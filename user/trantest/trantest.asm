; Native version of Pavlushin Evgeni's Triangle Speed Test 3.
WINDOW_CLIENT_WIDTH = 320
WINDOW_CLIENT_HEIGHT = 200
DEMO_X = 100
DEMO_Y = 100
include '../common/rgb-demo.inc'

virtual at RGB_DATA_END
vertices rd 6                   ; three (x,y) pairs
ink rd 1
long_step rd 1
upper_step rd 1
lower_step rd 1
rng_lo rw 1
rng_hi rw 1
last_tick rq 1
triangles rd 1
rate_text rb 16
end virtual

main:
        mov     word [rng_lo], 0x4321
        mov     word [rng_hi], 0x1234
.batch:
        mov     r15d, 100
.triangle:
        lea     rdi, [vertices]
        mov     r14d, 3
.vertex:
        mov     ecx, CLIENT_W
        call    random
        stosd
        mov     ecx, CLIENT_H
        call    random
        stosd
        dec     r14d
        jnz     .vertex
        lea     rdi, [ink]
        mov     r14d, 3
.color:
        mov     ecx, 255
        call    random
        stosb
        dec     r14d
        jnz     .color
        call    fill_triangle
        dec     r15d
        jnz     .triangle
        add     dword [triangles], 100
        canvas_box 250, 0, 64, 16, 0
        canvas_text 250, 0, 0xffffff, rate_text
        call    present_canvas
        mov     eax, SYS_WAIT_EVENT
        mov     edi, EVENT_KEY
        xor     esi, esi
        syscall
        mov     rbx, rdx
        test    eax, EVENT_KEY
        jz      .rate
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      quit
.rate:
        mov     rax, rbx
        sub     rax, [last_tick]
        cmp     rax, EVENT_TICKS_PER_SECOND
        jb      .batch
        mov     [last_tick], rbx
        mov     rcx, rax
        imul    eax, [triangles], EVENT_TICKS_PER_SECOND
        xor     edx, edx
        div     rcx
        mov     dword [triangles], 0
        lea     rdi, [rate_text]
        call    format_decimal
        jmp     .batch

; ASCL's two-word random generator; ECX is the exclusive upper bound.
random:
        movzx   eax, word [rng_lo]
        movzx   ebx, word [rng_hi]
        mov     esi, eax
        mov     r8d, ebx
        mov     dl, ah
        mov     ah, al
        mov     al, bh
        mov     bh, bl
        xor     bl, bl
        rcr     dl, 1
        rcr     ax, 1
        rcr     bx, 1
        add     bx, r8w
        adc     ax, si
        add     bx, 0x62e9
        adc     ax, 0x3619
        mov     [rng_lo], bx
        mov     [rng_hi], ax
        movzx   eax, ax
        xor     edx, edx
        div     ecx
        mov     eax, edx
        ret

FRACTION_BITS = 12
include '../common/demo-triangle.inc'
