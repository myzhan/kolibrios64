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
last_center rd 1
released rb 1
end virtual

main:
if defined FREE3D06
        set_native_caption version_title
end if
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
        call    pointer_skin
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
        cmp     edx, 0x39             ; Space releases or captures the pointer
        jne     .direction
        xor     byte [released],1
        call    pointer_skin
        jmp     .wait
.direction:
if defined FREE3D06
        cmp     edx, 0x11              ; W/S walk along the current heading
        je      .forward
        cmp     edx, 0x1f
        je      .back
        mov     ebp, 1
        cmp     edx, 0x1e              ; A/D strafe using (cos, -sin)
        je      .strafe
        neg     ebp
        cmp     edx, 0x20
        jne     .arrows
.strafe:
        mov     eax, [heading]
        call    direction
        xchg    eax, edx
        neg     edx
        jmp     .move
.arrows:
end if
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
        cmp     byte [released],0
        jne     .wait
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_CENTER_POINTER
        syscall
        test    rax,rax
        jnz     .suspend
        mov     eax,[last_center]
        mov     [last_center],r8d
        cmp     eax,r8d                ; initial sample, focus or resolution change
        jne     .wait
        cmp     edx,r8d
        je      .wait
        ; Original free3d.asm: tenths of a degree per horizontal pixel.
        movzx   eax,r8w
        movzx   ecx,dx
        sub     eax,ecx
        shr     r8d,16
        shr     edx,16
        mov     ebp,r8d
        sub     ebp,edx
        call    turn
        ; prepare_2 doubles the walking step at 16, 32 and 48 pixels.
        mov     ecx,ebp
        test    ecx,ecx
        jns     .stride
        neg     ecx
.stride:
        shr     ecx,4
        jz      .paint
        mov     eax,3
        cmp     ecx,eax
        cmova   ecx,eax
        sar     ebp,31
        or      ebp,1
        shl     ebp,cl
        jmp     .walk
.suspend:
        mov     dword [last_center],0
        jmp     .wait
.back:
        mov     ebp, -1
        jmp     .walk
.forward:
        mov     ebp, 1
.walk:
        mov     eax, [heading]
        call    direction
.move:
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

; Transparent client cursor, as in the original set_new_cursor_skin.
pointer_skin:
        mov     dword [last_center],0
        xor     esi,esi
        cmp     byte [released],0
        jne     .set
        lea     rsi,[transparent]
.set:
        mov     edx,1 or (1 shl 16)
        xor     r10d,r10d
        mov     edi,SYSTEM_WINDOW_CURSOR
        mov     eax,SYS_SYSTEM
        syscall
        ret
transparent dd 0

turn:
        ; A wide desktop can contribute more than one full rotation.
        add     eax, [heading]
        cdq
        mov     ecx,3600
        idiv    ecx
        mov     eax,edx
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
if ~ defined FREE3D06
align 4
palette:
        file 'textures.idx'
textures = palette + 1024
end if
