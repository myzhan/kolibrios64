; Native port of Pavlushin Evgeni's 3D Cube Sample, based on Mikolaj Felix's cube.
WINDOW_CLIENT_WIDTH = 320
WINDOW_CLIENT_HEIGHT = 200
DEMO_X = 100
DEMO_Y = 100
include '../common/rgb-demo.inc'

virtual at RGB_DATA_END
vertices rd 6
ink rd 1
long_step rd 1
upper_step rd 1
lower_step rd 1
angles rd 3
sine rd 512
cosine rd 512
projected rd 16
depth_offset rd 1
frame_count rd 1
last_tick rq 1
fps_text rb 16
end virtual

macro rotate_pair a,b,axis
        mov     ecx, [angles + 4*axis]
        and     ecx, 511
        lea     rdx, [sine]
        mov     r11d, [rdx + rcx*4]
        lea     rdx, [cosine]
        mov     ebx, [rdx + rcx*4]
        mov     eax, a
        imul    eax, ebx
        mov     edx, b
        imul    edx, r11d
        sub     eax, edx
        imul    a, r11d
        imul    b, ebx
        add     b, a
        sar     b, 14
        sar     eax, 14
        mov     a, eax
end macro

main:
        fninit
        fldz
        lea     rdi, [cosine]
        lea     rsi, [sine]
        mov     ecx, 512
.table:
        fld     st0
        fsincos
        fmul    dword [fixed_scale]
        fistp   dword [rdi]
        fmul    dword [fixed_scale]
        fistp   dword [rsi]
        fadd    dword [angle_step]
        add     rdi, 4
        add     rsi, 4
        dec     ecx
        jnz     .table
        fstp    st0
.paint:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        xor     edx, edx
        cmp     eax, -1
        je      .depth
        shr     eax, 16
        lea     edx, [eax*8]
.depth:
        add     edx, 256
        mov     [depth_offset], edx
        lea     rsi, [corners]
        lea     rdi, [projected]
        mov     r13d, 8
.project:
        movsx   r8d, byte [rsi]
        movsx   r9d, byte [rsi + 1]
        movsx   r10d, byte [rsi + 2]
        add     rsi, 3
        rotate_pair r9d,r10d,0
        rotate_pair r8d,r10d,1
        rotate_pair r8d,r9d,2
        add     r10d, [depth_offset]
        mov     eax, r8d
        shl     eax, 8
        cdq
        idiv    r10d
        add     eax, CLIENT_W / 2
        stosd
        mov     eax, r9d
        shl     eax, 8
        cdq
        idiv    r10d
        add     eax, CLIENT_H / 2
        stosd
        dec     r13d
        jnz     .project
        lea     rdi, [frame]
        mov     eax, 0xffffff
        mov     ecx, CLIENT_W * CLIENT_H
        rep stosd
        lea     r14, [faces]
        lea     r13, [projected]
        mov     r15d, 12
.face:
        lea     rdi, [vertices]
        mov     ecx, 3
.vertex:
        movzx   eax, byte [r14]
        inc     r14
        mov     rax, [r13 + rax*8]
        stosq
        dec     ecx
        jnz     .vertex
        mov     eax, [vertices + 4]
        sub     eax, [vertices + 20]
        mov     ecx, [vertices + 8]
        sub     ecx, [vertices]
        imul    eax, ecx
        mov     edx, [vertices]
        sub     edx, [vertices + 16]
        mov     ecx, [vertices + 12]
        sub     ecx, [vertices + 4]
        imul    edx, ecx
        cmp     eax, edx
        jge     .skip
        mov     eax, [r14]
        mov     [ink], eax
        call    fill_triangle
.skip:
        add     r14, 4
        dec     r15d
        jnz     .face
        canvas_box 220, 0, 56, 16, 0
        canvas_text 220, 0, 0xffffff, fps_text
        call    present_canvas
        add     dword [angles], 2
        add     dword [angles + 4], 3
        inc     dword [angles + 8]
        inc     dword [frame_count]
        mov     eax, SYS_WAIT_EVENT
        mov     edi, EVENT_KEY
        xor     esi, esi
        syscall
        mov     rbx, rdx
        test    eax, EVENT_KEY
        jz      .fps
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      quit
.fps:
        mov     rax, rbx
        sub     rax, [last_tick]
        cmp     rax, EVENT_TICKS_PER_SECOND
        jb      .paint
        mov     [last_tick], rbx
        mov     rcx, rax
        imul    eax, [frame_count], EVENT_TICKS_PER_SECOND
        xor     edx, edx
        div     rcx
        mov     dword [frame_count], 0
        lea     rdi, [fps_text]
        call    format_decimal
        jmp     .paint

FRACTION_BITS = 7
CUBE_EDGES = 1
include '../common/demo-triangle.inc'

fixed_scale dd 16384.0
angle_step dd 0.01227184630309
corners db -50,-50,-50, 50,-50,-50, 50,50,-50, -50,50,-50
        db -50,-50,50, 50,-50,50, 50,50,50, -50,50,50

macro face a,b,c,code
        db a,b,c
        ; Convert the original bbbggrrx color into BGRX.
        dd (((code and 6) shl 5) shl 16) or (((code and 24) shl 3) shl 8) or (code and 224) or ((code and 1)*0x3f3f1f)
end macro
faces:
        face 0,1,2,0x83
        face 0,2,3,0x83
        face 5,4,7,0x07
        face 5,7,6,0x07
        face 1,5,6,0x18
        face 1,6,2,0x18
        face 4,0,3,0xe1
        face 4,3,7,0xe1
        face 4,5,1,0x1f
        face 1,0,4,0x1f
        face 3,2,6,0
        face 3,6,7,0
