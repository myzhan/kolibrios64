; Native port of Maciej Guba's View3DS. Read the model from the guest disk.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 732
WINDOW_CLIENT_HEIGHT = 516
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
VIEW_W = 512
VIEW_H = 512
VIEW_X = 2
VIEW_Y = 2
MAX_VERTICES = 8192
MAX_FACES = 16384
FILE_BYTES = 512*1024
virtual at 0x100410000
depth_buffer rd VIEW_W*VIEW_H
; Source bytes and normals have disjoint lifetimes.
scratch = $
model_file rb FILE_BYTES
workspace_bytes = $ - 0x100410000
end virtual
virtual at scratch
vertex_normals rb MAX_VERTICES*16
face_normals rb MAX_FACES*16
end virtual
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
align 16
vertices rb MAX_VERTICES*16
faces rd MAX_FACES*3
projected rb MAX_VERTICES*16
tri rb 3*16
vertex_count rd 1
face_count rd 1
span_x rd 1
span_y rd 1
x_end rd 1
y_end rd 1
edge_row rd 3
edge_dx rd 3
edge_dy rd 3
color_table rq 1
zoom rd 1
axis rd 1
shade rd 1
fast rd 1
cull rd 1
dx_view rd 1
dy_view rd 1
angle_x rd 1
angle_y rd 1
angle_z rd 1
cx_val rd 1
sx_val rd 1
cy_val rd 1
sy_val rd 1
cz_val rd 1
sz_val rd 1
light_side rd 1
bright rd 1
face_cursor rd 1
mirrored rd 3
exchange_mode rd 1
blur_level rd 1
model_ok rd 1
value_text rb 16
path_text rb 128
if $ > 0x1007fc000
        err 'View3DS data overlaps stack'
end if
end virtual

start:
        cld
        fninit
        mov     rsi, rdi
        cmp     byte [rsi], 0
        jne     .path
        lea     rsi, [house]
.path:
        lea     rdi, [path_text]
        mov     ecx, 127
        call    copy_bounded_text
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 20 or (32 shl 16)
        xor     r10d, r10d
        syscall
        test    rax, rax
        jnz     quit
        set_native_caption own_caption
        mov     edi, SYSTEM_WORKSPACE
        mov     esi, workspace_bytes
        mov     eax, SYS_SYSTEM
        syscall
        lea     rcx, [depth_buffer]
        cmp     rax, rcx
        jne     quit
        lea     rdi, [path_text]
        lea     rsi, [model_file]
        mov     edx, FILE_BYTES
        call    load_bounded
        test    rax, rax
        jle     .paint
        mov     ecx, eax
        lea     rsi, [model_file]
        call    read_model
        test    eax, eax
        jz      .paint
        call    normalize_mesh
        test    eax, eax
        jz      .paint
        call    build_normals
        mov     dword [model_ok], 1
        mov     dword [zoom], 192.0
        mov     dword [axis], 1
        mov     dword [light_side], 1.0
.paint:
        call    render
.wait:
        mov     eax, SYS_WAIT_EVENT
        mov     edi, EVENT_MASK
        mov     esi, 10
        cmp     dword [fast], 0
        je      .timer
        mov     esi, 1
.timer:
        cmp     dword [axis], 3
        je      .block
        cmp     dword [model_ok], 0
        jne     .event
.block:
        mov     rsi, EVENT_FOREVER
.event:
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jnz     .pointer
        mov     eax, [axis]
        cmp     eax, 1
        je      .advance_y
        inc     dword [angle_x]
        test    eax, eax
        jz      .paint
.advance_y:
        inc     dword [angle_y]
        jmp     .paint
.pointer:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ecx, ax
        sub     ecx, BUTTON_X
        cmp     ecx, 62
        jae     .wait
        shr     eax, 16
        sub     eax, VIEW_Y
        jb      .wait
        xor     edx, edx
        mov     ecx, 15
        div     ecx
        cmp     edx, 13
        jae     .wait
        cmp     eax, CONTROL_ROWS
        jae     .wait
        lea     rdi, [controls]
        shl     eax, 5
        mov     rax, [rdi+rax+8]
        test    rax, rax
        jz      .wait
        jmp     rax
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        and     edx, 0x7f
        cmp     edx, 1
        je      quit
        lea     rsi, [keys]
.lookup:
        lodsb
        test    al, al
        jz      .wait
        cmp     al, dl
        je      .action
        add     rsi, 8
        jmp     .lookup
.action:
        jmp     qword [rsi]
.axis:
        inc     dword [axis]
        and     dword [axis], 3
        jmp     .paint
.shade:
        inc     dword [shade]
        and     dword [shade], 3
        jmp     .paint
.fast:
        xor     dword [fast], 1
        jmp     .paint
.smaller:
        movss   xmm0, [zoom]
        mulss   xmm0, [shrink]
        maxss   xmm0, [min_zoom]
        jmp     .zoom
.larger:
        movss   xmm0, [zoom]
        mulss   xmm0, [grow]
        minss   xmm0, [max_zoom]
.zoom:
        movss   [zoom], xmm0
        jmp     .paint
.cull:
        xor     dword [cull], 1
        jmp     .paint
.light:
        xor     dword [light_side], 0x80000000
        jmp     .paint
.bright:
        cmp     dword [bright], 60
        jge     .wait
        add     dword [bright], 15
        jmp     .paint
.dim:
        cmp     dword [bright], -30
        jle     .wait
        sub     dword [bright], 15
        jmp     .paint
.blur:
        inc     dword [blur_level]
        cmp     dword [blur_level], 6
        jb      .paint
        mov     dword [blur_level], 0
        jmp     .paint
.mirror_x:
        xor     edx, edx
        jmp     .mirror
.mirror_y:
        mov     edx, 4
        jmp     .mirror
.mirror_z:
        mov     edx, 8
.mirror:
        cmp     dword [model_ok], 0
        je      .wait
        lea     rsi, [mirrored]
        xor     dword [rsi+rdx], 1
        lea     rsi, [vertices]
        add     rsi, rdx
        mov     ecx, [vertex_count]
.negate:
        xor     dword [rsi], 0x80000000
        add     rsi, 16
        loop    .negate
        call    build_normals
        jmp     .paint
.exchange:
        cmp     dword [model_ok], 0
        je      .wait
        mov     eax, [exchange_mode]
        inc     eax
        and     eax, 3
        mov     [exchange_mode], eax
        test    eax, eax
        jz      .paint
        lea     rsi, [vertices]
        lea     rdi, [vertices+4]
        cmp     eax, 1
        je      .swap
        add     rdi, 4
        cmp     eax, 2
        je      .swap
        add     rsi, 4
.swap:
        mov     ecx, [vertex_count]
.exchange_pair:
        mov     eax, [rsi]
        mov     edx, [rdi]
        mov     [rsi], edx
        mov     [rdi], eax
        add     rsi, 16
        add     rdi, 16
        loop    .exchange_pair
        call    build_normals
        jmp     .paint
.left:
        cmp     dword [dx_view], -500
        jle     .wait
        sub     dword [dx_view], 5
        jmp     .paint
.right:
        cmp     dword [dx_view], 500
        jge     .wait
        add     dword [dx_view], 5
        jmp     .paint
.up:
        cmp     dword [dy_view], -500
        jle     .wait
        sub     dword [dy_view], 5
        jmp     .paint
.down:
        cmp     dword [dy_view], 500
        jge     .wait
        add     dword [dy_view], 5
        jmp     .paint
.rxminus:
        dec     dword [angle_x]
        jmp     .paint
.rxplus:
        inc     dword [angle_x]
        jmp     .paint
.ryplus:
        inc     dword [angle_y]
        jmp     .paint
.ryminus:
        dec     dword [angle_y]
        jmp     .paint
.rzplus:
        inc     dword [angle_z]
        jmp     .paint
quit:
        xor     eax, eax
        syscall

keys:
        db 13
        dq start.larger
        db 12
        dq start.smaller
        db 75
        dq start.left
        db 77
        dq start.right
        db 72
        dq start.up
        db 80
        dq start.down
        db 73
        dq start.ryplus
        db 81
        dq start.ryminus
        db 51
        dq start.rxminus
        db 52
        dq start.rxplus
        db 57
        dq start.rzplus
        db 0


include '../common/fileio.inc'
include '../common/canvas.inc'
include 'model.inc'
include 'asc.inc'
include 'render.inc'
include '../common/mesh-raster.inc'
house db '/3D/HOUSE.3DS',0
one dd 1.0
ten dd 10.0
tenth dd 0.1
grow dd 1.3
shrink dd 0.7
min_zoom dd 12.0
max_zoom dd 768.0

own_caption db 'View3DS 0.077'
.end:
