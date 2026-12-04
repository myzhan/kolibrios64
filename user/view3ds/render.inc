; Reject non-finite coordinates before fitting the object to the viewport.
normalize_mesh:
        lea     rsi, [vertices]
        movaps  xmm4, [rsi]
        movaps  xmm5, xmm4
        mov     ecx, [vertex_count]
.bounds:
        movaps  xmm0, [rsi]
        movaps  xmm1, xmm0
        andps   xmm1, dqword [absolute]
        cmpleps xmm1, dqword [max_coord]
        movmskps eax, xmm1
        cmp     eax, 15
        jne     .fail
        minps   xmm4, xmm0
        maxps   xmm5, xmm0
        add     rsi, 16
        loop    .bounds
        addps   xmm4, xmm5
        mulps   xmm4, dqword [halves]
        lea     rsi, [vertices]
        mov     ecx, [vertex_count]
        xorps   xmm6, xmm6
.center:
        movaps  xmm0, [rsi]
        subps   xmm0, xmm4
        movaps  [rsi], xmm0
        call    length2
        maxss   xmm6, xmm0
        add     rsi, 16
        loop    .center
        xorps   xmm0, xmm0
        comiss  xmm6, xmm0
        jbe     .fail
        sqrtss  xmm6, xmm6
        shufps  xmm6, xmm6, 0
        lea     rsi, [vertices]
        mov     ecx, [vertex_count]
.fit:
        movaps  xmm0, [rsi]
        divps   xmm0, xmm6
        movaps  [rsi], xmm0
        add     rsi, 16
        loop    .fit
        mov     eax, 1
        ret
.fail:
        xor     eax, eax
        ret

length2:
        mulps   xmm0, xmm0
        movaps  xmm1, xmm0
        shufps  xmm1, xmm1, 0x55
        addss   xmm1, xmm0
        shufps  xmm0, xmm0, 0xaa
        addss   xmm0, xmm1
        ret

unit:
        movaps  xmm3, xmm0
        call    length2
        xorps   xmm1, xmm1
        comiss  xmm0, xmm1
        jbe     .zero
        sqrtss  xmm0, xmm0
        shufps  xmm0, xmm0, 0
        divps   xmm3, xmm0
.zero:
        movaps  xmm0, xmm3
        ret

build_normals:
        lea     rdi, [vertex_normals]
        mov     ecx, [vertex_count]
        shl     ecx, 2
        xor     eax, eax
        rep stosd
        lea     rsi, [faces]
        lea     rdi, [face_normals]
        mov     ecx, [face_count]
.face:
        mov     r8d, [rsi]
        mov     r9d, [rsi+4]
        mov     r10d, [rsi+8]
        shl     r8d, 4
        shl     r9d, 4
        shl     r10d, 4
        lea     rax, [vertices]
        movaps  xmm0, [rax+r9]
        subps   xmm0, [rax+r8]
        movaps  xmm1, [rax+r10]
        subps   xmm1, [rax+r8]
        movaps  xmm2, xmm0
        shufps  xmm0, xmm0, 0xc9
        shufps  xmm2, xmm2, 0xd2
        movaps  xmm3, xmm1
        shufps  xmm1, xmm1, 0xd2
        shufps  xmm3, xmm3, 0xc9
        mulps   xmm0, xmm1
        mulps   xmm2, xmm3
        subps   xmm0, xmm2
        lea     rax, [vertex_normals]
        macro accumulate reg
                movaps  xmm2, [rax+reg]
                addps   xmm2, xmm0
                movaps  [rax+reg], xmm2
        end macro
        accumulate r8
        accumulate r9
        accumulate r10
        call    unit
        movaps  [rdi], xmm0
        add     rsi, 12
        add     rdi, 16
        dec     ecx
        jnz     .face
        lea     rdi, [vertex_normals]
        mov     ecx, [vertex_count]
.smooth:
        movaps  xmm0, [rdi]
        call    unit
        movaps  [rdi], xmm0
        add     rdi, 16
        loop    .smooth
        ret

; XMM0 = XYZ. Rotate around the model's X, Y and Z axes in sequence.
rotate:
        movaps  xmm1, xmm0
        shufps  xmm1, xmm1, 0x55
        movaps  xmm2, xmm0
        shufps  xmm2, xmm2, 0xaa
        macro pair a,b,c,s
                movaps  xmm3, a
                mulss   xmm3, [s]
                mulss   a, [c]
                movaps  xmm4, b
                mulss   xmm4, [s]
                subss   a, xmm4
                mulss   b, [c]
                addss   b, xmm3
        end macro
        pair xmm1,xmm2,cx_val,sx_val
        pair xmm2,xmm0,cy_val,sy_val
        pair xmm0,xmm1,cz_val,sz_val
        ret

intensity:
        call    rotate
        mulss   xmm0, [light_side]
        addss   xmm0, xmm1
        addss   xmm2, xmm2
        addss   xmm0, xmm2
        andps   xmm0, dqword [absolute]
        mulss   xmm0, [diffuse]
        addss   xmm0, [ambient]
        cvtsi2ss xmm1, dword [bright]
        addss   xmm0, xmm1
        minss   xmm0, [white]
        ret

render:
        lea     rdi, [frame]
        mov     ecx, CLIENT_W*CLIENT_H
        xor     eax, eax
        rep stosd
        call    panel
        cmp     dword [model_ok], 0
        jne     .scene
        canvas_text 32, 100, 0xddeeff, invalid_file
        jmp     present_canvas
.scene:
        lea     rdi, [depth_buffer]
        mov     ecx, VIEW_W*VIEW_H
        xor     eax, eax
        rep stosd
        macro sincos phase,cosine,sine
                and     dword [phase], 255
                fild    dword [phase]
                fmul    dword [angle_step]
                fsincos
                fstp    dword [cosine]
                fstp    dword [sine]
        end macro
        sincos angle_x,cx_val,sx_val
        sincos angle_y,cy_val,sy_val
        sincos angle_z,cz_val,sz_val
        lea     rax, [palette]
        mov     [color_table], rax
        lea     rsi, [vertices]
        lea     rdi, [projected]
        lea     rdx, [vertex_normals]
        mov     ecx, [vertex_count]
.vertex:
        movaps  xmm0, [rsi]
        call    rotate
        movss   xmm3, [camera_dist]
        subss   xmm3, xmm2
        movss   xmm4, [one]
        divss   xmm4, xmm3
        movss   [rdi+8], xmm4
        mulss   xmm4, [camera_dist]
        mulss   xmm4, [zoom]
        mulss   xmm0, xmm4
        mulss   xmm1, xmm4
        cvtss2si eax, xmm0
        add     eax, VIEW_W/2
        add     eax, [dx_view]
        mov     [rdi], eax
        cvtss2si eax, xmm1
        neg     eax
        add     eax, VIEW_H/2
        add     eax, [dy_view]
        mov     [rdi+4], eax
        movaps  xmm0, [rdx]
        call    intensity
        movss   [rdi+12], xmm0
        cmp     dword [shade], 2
        jne     .next
        mov     eax, [rdi]
        mov     ebx, [rdi+4]
        call    dot
.next:
        add     rsi, 16
        add     rdi, 16
        add     rdx, 16
        dec     ecx
        jnz     .vertex
        cmp     dword [shade], 2
        je      finish_scene
        mov     dword [face_cursor], 0
.face:
        mov     eax, [face_cursor]
        cmp     eax, [face_count]
        jae     finish_scene
        inc     dword [face_cursor]
        mov     edx, eax
        shl     edx, 4
        lea     r8, [face_normals]
        movaps  xmm0, [r8+rdx]
        call    intensity
        imul    eax, 12
        lea     rsi, [faces]
        add     rsi, rax
        lea     rdi, [tri]
        lea     rdx, [projected]
        mov     ecx, 3
.corner:
        lodsd
        shl     eax, 4
        movaps  xmm1, [rdx+rax]
        movups  [rdi], xmm1
        cmp     dword [shade], 0
        jne     .keep
        movss   [rdi+12], xmm0
.keep:
        add     rdi, 16
        loop    .corner
        lea     r8, [tri]
        lea     r9, [tri+16]
        lea     r10, [tri+32]
        mov     eax, [r10]
        sub     eax, [r8]
        mov     edx, [r9+4]
        sub     edx, [r8+4]
        imul    eax, edx
        mov     edx, [r9]
        sub     edx, [r8]
        mov     ecx, [r10+4]
        sub     ecx, [r8+4]
        imul    edx, ecx
        cmp     eax, edx
        je      .face
        jg      .front
        cmp     dword [cull], 0
        jne     .face
        xchg    r9, r10
.front:
        cmp     dword [shade], 3
        je      .edges
        call    triangle
        jmp     .face
.edges:
        call    line
        xchg    r8, r10
        call    line
        xchg    r9, r10
        call    line
        jmp     .face

; EAX, EBX = viewport-local point. Preserve the enclosing vertex traversal.
dot:
        cmp     eax, VIEW_W
        jae     .done
        cmp     ebx, VIEW_H
        jae     .done
        imul    ebp, ebx, CLIENT_W
        add     ebp, eax
        lea     r11, [frame+VIEW_Y*STRIDE+4*VIEW_X]
        mov     dword [r11+rbp*4], 0xafceff
.done:
        ret

; Walk the longest screen-space dimension including both endpoints.
line:
        mov     eax, [r9]
        sub     eax, [r8]
        mov     edx, [r9+4]
        sub     edx, [r8+4]
        cvtsi2ss xmm2, eax
        cvtsi2ss xmm3, edx
        neg     eax
        mov     ecx, eax
        neg     ecx
        cmovs   ecx, eax
        mov     eax, edx
        neg     eax
        cmovs   eax, edx
        cmp     ecx, eax
        cmovl   ecx, eax
        test    ecx, ecx
        jz      .done
        cvtsi2ss xmm0, ecx
        divss   xmm2, xmm0
        divss   xmm3, xmm0
        cvtsi2ss xmm0, dword [r8]
        cvtsi2ss xmm1, dword [r8+4]
        inc     ecx
.pixel:
        cvtss2si eax, xmm0
        cvtss2si ebx, xmm1
        call    dot
        addss   xmm0, xmm2
        addss   xmm1, xmm3
        loop    .pixel
.done:
        ret

finish_scene:
        mov     r12d, [blur_level]
        test    r12d, r12d
        jz      present_canvas
        ; Stock SSE2 four-neighbour byte average, in scanline order.
.pass:
        lea     rdi, [frame+(VIEW_Y+1)*STRIDE+VIEW_X*4]
        mov     ebp, VIEW_H-2
.row:
        mov     ecx, VIEW_W/4
.blur:
        movups  xmm0, [rdi-STRIDE]
        movups  xmm1, [rdi+STRIDE]
        movups  xmm2, [rdi-4]
        movups  xmm3, [rdi+4]
        pavgb   xmm0, xmm1
        pavgb   xmm2, xmm3
        pavgb   xmm0, xmm2
        movups  [rdi], xmm0
        add     rdi, 16
        dec     ecx
        jnz     .blur
        add     rdi, (CLIENT_W-VIEW_W)*4
        dec     ebp
        jnz     .row
        dec     r12d
        jnz     .pass
        jmp     present_canvas

BUTTON_X = VIEW_X + VIEW_W + 5
panel:
        lea     r14, [controls]
        mov     ebp, VIEW_Y
        mov     r15d, CONTROL_ROWS
.row:
        cmp     qword [r14], 0
        je      .next
        canvas_box BUTTON_X, ebp, 62, 13, 0x6688dd
        lea     esi, [rbp+3]
        imul    esi, STRIDE
        lea     r8, [frame+(BUTTON_X+2)*4]
        add     r8, rsi
        mov     rsi, [r14]
        mov     ebx, 0xddeeff
        call    draw_text6
        mov     rdx, [r14+16]
        test    rdx, rdx
        jz      .next
        mov     eax, [rdx]
        mov     rdx, [r14+24]
        mov     rsi, [rdx+rax*8]
        lea     eax, [rbp+3]
        imul    eax, STRIDE
        lea     r8, [frame+(BUTTON_X+72)*4]
        add     r8, rax
        call    draw_text6
.next:
        add     r14, 32
        add     ebp, 15
        dec     r15d
        jnz     .row
        macro small_info txt,y
                lea     rsi, [txt]
                lea     r8, [frame+y*STRIDE+(VIEW_W+115)*4]
                mov     ebx, 0xddeeff
                call    draw_text6
        end macro
        small_info vertex_label,7
        small_info face_label,39
        macro count_text count,y
                mov     eax, [count]
                lea     rdi, [value_text]
                call    format_decimal
                small_info value_text,y
        end macro
        count_text vertex_count,22
        count_text face_count,54
        canvas_text 520, 480, 0xddeeff, path_text
        ret

include '../common/text6.inc'
font6 file '../charsets/fonts/cp866-6x9.raw'

align 16
absolute dd 4 dup 0x7fffffff
max_coord dd 4 dup 1.0e15
halves dd 4 dup 0.5
camera_dist dd 5.2
diffuse dd 76.0
ambient dd 42.0
white dd 255.0
angle_step dd 0.02454369260617
palette:
        repeat 256
                dd ((%-1)*3/4 shl 16) or ((%-1)*7/8 shl 8) or (%-1)
        end repeat
macro strings name,values&
        local item
        iterate val,values
                item.% db val,0
        end iterate
        name:
        iterate val,values
                dq item.%
        end iterate
end macro
strings axes,'x','y','x+y','keys'
strings shades,'flat','grd','dots','grdl'
strings speeds,'idle','full'
strings toggles,'off','on'
strings levels,'0','1','2','3','4','5'
strings pairs,'off','xy','zx','yz'
macro control label,handler,variable=0,names=0
        local text
        ; Keep inline strings outside the fixed-size click/paint table.
        postpone
                text db label,0
        end postpone
        dq text, handler, variable, names
end macro
controls:
        control 'rotary',start.axis,axis,axes
        control 'shd. model',start.shade,shade,shades
        control 'speed',start.fast,fast,speeds
        control 'zoom out',start.smaller
        control 'zoom in',start.larger
        dq 4 dup 0
        control 'culling',start.cull,cull,toggles
        control 'rand.light',start.light
        control 'blur',start.blur,blur_level,levels
        control 'mirror x',start.mirror_x,mirrored,toggles
        control 'mirror y',start.mirror_y,mirrored+4,toggles
        control 'mirror z',start.mirror_z,mirrored+8,toggles
        control 'xchg',start.exchange,exchange_mode,pairs
        dq 7*4 dup 0
        control 'bright +',start.bright
        control 'bright -',start.dim
CONTROL_ROWS = ($-controls)/32
vertex_label db 'Vertices',0
face_label db 'Faces',0
invalid_file db 'Cannot read model',0
