; Dieter Marfurt's FREE3D 0.4, native port of the fisheye raycaster.
WINDOW_CLIENT_WIDTH = 640
WINDOW_CLIENT_HEIGHT = 480
DEMO_X = 50
DEMO_Y = 50
include '../common/rgb-demo.inc'

virtual at RGB_DATA_END
sines rd 3600
player_x rd 1
player_y rd 1
heading rd 1
step_x rd 1
step_y rd 1
stride_steps rd 1
ray_x rd 1
ray_y rd 1
wall_height rd 1
last_floor rd 1
wall_index rd 1
end virtual

main:
        fninit
        fldz
        lea     rdi, [sines]
        mov     ecx, 3600
.sine:
        fld     st0
        fsin
        fmul    dword [sine_scale]
        fistp   dword [rdi]
        add     rdi, 4
        fadd    dword [angle_step]
        loop    .sine
        fstp    st0
        mov     dword [player_x], 0x1ffff
        mov     dword [player_y], 0x1ffff
.paint:
        call    draw_maze
        call    present_canvas
.wait:
        mov     edi, EVENT_KEY
        mov     esi, 2
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jz      .mouse
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        and     edx, 0x7f
        cmp     edx, 1
        je      quit
        cmp     edx, 0x48
        je      .forward
        cmp     edx, 0x50
        je      .back
        mov     eax, 50
        cmp     edx, 0x4b
        je      .turn_key
        neg     eax
        cmp     edx, 0x4d
        jne     .wait
.turn_key:
        call    turn
        jmp     .paint
.mouse:
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_WINDOW_GEOMETRY
        syscall
        test    rax, rax
        js      .wait
        mov     r12d, eax
        mov     r13d, edx
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_SCREEN_POINTER
        syscall
        mov     ebx, eax
        movzx   eax, ax
        movzx   ecx, r12w
        sub     eax, ecx
        imul    eax, CLIENT_W
        cdq
        movzx   ecx, r13w
        idiv    ecx
        cmp     eax, CLIENT_W
        jae     .wait
        mov     edi, eax
        mov     eax, ebx
        shr     eax, 16
        shr     r12d, 16
        sub     eax, r12d
        imul    eax, CLIENT_H
        cdq
        shr     r13d, 16
        idiv    r13d
        cmp     eax, CLIENT_H
        jae     .wait
        mov     ebx, eax
        ; Convert client pixels to the original skin-relative input thresholds.
        add     edi, 5
        add     ebx, 22
        xor     esi, esi
        mov     eax, 315
        sub     eax, edi
        jns     .left
        mov     eax, edi
        sub     eax, 325
        jle     .vertical
        sar     eax, 2
        neg     eax
        jmp     .rotate
.left:
        sar     eax, 2
.rotate:
        mov     esi, eax
        call    turn
.vertical:
        cmp     ebx, 220
        jb      .forward
        cmp     ebx, 260
        ja      .back
        test    esi, esi
        jnz     .paint
        jmp     .wait
.back:
        mov     ebp, -1
        jmp     .walk
.forward:
        mov     ebp, 1
.walk:
        mov     eax, [heading]
        call    direction
        imul    eax, ebp
        imul    edx, ebp
        add     eax, [player_x]
        add     edx, [player_y]
        mov     ecx, eax
        shr     ecx, 16
        mov     ebx, edx
        shr     ebx, 16
        shl     ebx, 5
        add     ebx, ecx
        lea     rdi, [grid]
        cmp     byte [rdi + rbx], 0
        jne     .paint
        mov     [player_x], eax
        mov     [player_y], edx
        jmp     .paint

turn:
        add     eax, [heading]
        call    wrap
        mov     [heading], eax
        ret
direction:
        call    wrap
        lea     rdi, [sines]
        mov     ecx, [rdi + rax*4]
        add     eax, 900
        call    wrap
        mov     edx, [rdi + rax*4]
        mov     eax, ecx
        ret
wrap:
        test    eax, eax
        jns     .high
        add     eax, 3600
.high:
        cmp     eax, 3600
        jb      .done
        sub     eax, 3600
.done:
        ret

include 'cast.inc'
include 'maze.inc'
sine_scale dd 6553.5
angle_step dd 0.0017453292519943295769236907684886
align 4
palette:
        file 'textures.idx'
textures = palette + 1024
