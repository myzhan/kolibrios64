head_label: db "3D TEXTURED CUBE THE LITTLE SCREEN SAVER FOR MENUETOS. USE "
            db "800x600 SCREEN MODE FROM VIEW. PRESS ANY KEY FOR EXIT"
           db 0
move_text: db "                                            "
           db "                                            "
           db "                                            "
           db "***** 3D TEXTURED CUBE THE LITTLE SCREEN SAVER FOR "
           db "MENUET OS. SET 800x600 SCREEN MODE FROM VIEW THIS SCREEN "
           db "SAVER *****                                        "
           db "SITE OF THE RUSSIAN DEVELOPERS TO MENUETOS: "
           db "www.menuet.narod.ru                         "
           db "RUSSIAN MENUET APLICATION ARCHIVE PAGE ON: "
           db "www.meosfiles.narod.ru                      "
           db "AUTOR OF THIS SCREEN SAVER Pavlushin Evgeni "
           db "MY SITE: www.deck4.narod.ru (Slow update)   "
           db "AND MAIL BOX: waptap@mail.ru                "
           db "THANK YOU FOR USE!                          "
           db "                                            "
           db "                                            "
           db "                                            "
mt_end:


perspective dd 256.0
correct_x dd 400.0
correct_y dd 300.0

file_texture:
file 'texture.raw'

cube	dw -50,-50,50, 50,-50,50, 50,50,50, -50,50,50
        dw -50,-50,-50, 50,-50,-50, 50,50,-50, -50,50,-50

link db 0,1,2,3, 5,4,7,6, 1,5,6,2, 4,0,3,7, 4,5,1,0, 3,2,6,7


; Adapted from graphlib.asm, Mikolaj Felix 9/12/2000.
; Each face references four projected vertices. Reject negative normals
; before splitting the quad along its first-to-third vertex diagonal.

draw_textured_faces:
        lea     rsi,[link]
        lea     r11,[coord2d]
        mov     ecx,MAX_FACES

dtf_loop:
        push    rcx
        xor     ebx,ebx
        mov     bl,byte [rsi]
        shl     bx,2
        mov     eax,dword [r11+rbx]
        mov     dword [cube_rx1],eax
        xor     ebx,ebx
        mov     bl,byte [rsi+1]
        shl     bx,2
        mov     eax,dword [r11+rbx]
        mov     dword [cube_rx2],eax
        xor     ebx,ebx
        mov     bl,byte [rsi+2]
        shl     bx,2
        mov     eax,dword [r11+rbx]
        mov     dword [cube_rx3],eax
        xor     ebx,ebx
        mov     bl,byte [rsi+3]
        shl     bx,2
        mov     eax,dword [r11+rbx]
        mov     dword [cube_rx4],eax
        mov     ax,[cube_ry1]
        sub     ax,[cube_ry3]
        mov     bx,[cube_rx2]
        sub     bx,[cube_rx1]
        imul    bx
        shl     edx,16
        mov     dx,ax
        push    rdx
        mov     ax,[cube_rx1]
        sub     ax,[cube_rx3]
        mov     bx,[cube_ry2]
        sub     bx,[cube_ry1]
        imul    bx
        shl     edx,16
        mov     dx,ax
        pop     rbx
        sub     ebx,edx
        or      ebx,ebx
        jl      dtf_next_face
        mov     dword [cube_tex_x3],127*65536+127
        mov     dword [cube_tex_x2],0*65536+127
        mov     dword [cube_tex_x1],0*65536+0
        mov     eax,dword [cube_rx3]
        mov     dword [cube_x3],eax
        mov     eax,dword [cube_rx2]
        mov     dword [cube_x2],eax
        mov     eax,dword [cube_rx1]
        mov     dword [cube_x1],eax
        call    textured_triangle
        mov     dword [cube_tex_x3],127*65536+0
        mov     dword [cube_tex_x2],127*65536+127
        mov     dword [cube_tex_x1],0*65536+0
        mov     eax,dword [cube_rx4]
        mov     dword [cube_x3],eax
        mov     eax,dword [cube_rx3]
        mov     dword [cube_x2],eax
        mov     eax,dword [cube_rx1]
        mov     dword [cube_x1],eax
        call    textured_triangle

dtf_next_face:
        add     rsi,4
        pop     rcx
        dec     ecx
        jnz     dtf_loop
        ret

;include tex3.asm Mikolaj Felix 15/5/2001 mfelix@polbox.com

textured_triangle:
        mov     ax,[cube_y1]
        cmp     ax,[cube_y3]
        jb      tt_check1
        xchg    ax,[cube_y3]
        mov     [cube_y1],ax
        mov     ax,[cube_x1]
        xchg    ax,[cube_x3]
        mov     [cube_x1],ax
        mov     ax,[cube_tex_y1]
        xchg    ax,[cube_tex_y3]
        mov     [cube_tex_y1],ax
        mov     ax,[cube_tex_x1]
        xchg    ax,[cube_tex_x3]
        mov     [cube_tex_x1],ax

tt_check1:
        mov     ax,[cube_y2]
        cmp     ax,[cube_y3]
        jb      tt_check2
        xchg    ax,[cube_y3]
        mov     [cube_y2],ax
        mov     ax,[cube_x2]
        xchg    ax,[cube_x3]
        mov     [cube_x2],ax
        mov     ax,[cube_tex_y2]
        xchg    ax,[cube_tex_y3]
        mov     [cube_tex_y2],ax
        mov     ax,[cube_tex_x2]
        xchg    ax,[cube_tex_x3]
        mov     [cube_tex_x2],ax

tt_check2:
        mov     ax,[cube_y1]
        cmp     ax,[cube_y2]
        jb      tt_check3
        xchg    ax,[cube_y2]
        mov     [cube_y1],ax
        mov     ax,[cube_x1]
        xchg    ax,[cube_x2]
        mov     [cube_x1],ax
        mov     ax,[cube_tex_y1]
        xchg    ax,[cube_tex_y2]
        mov     [cube_tex_y1],ax
        mov     ax,[cube_tex_x1]
        xchg    ax,[cube_tex_x2]
        mov     [cube_tex_x1],ax

tt_check3:
        mov     bx,[cube_y2]
        sub     bx,[cube_y1]
        jnz     tt_dx12_make
        mov     word [cube_dx12],0
        mov     word [cube_tex_dx12],0
        mov     word [cube_tex_dy12],0
        jmp     tt_dx12_done

tt_dx12_make:
        mov     ax,[cube_x2]
        sub     ax,[cube_x1]
        shl     ax,7
        cwd
        idiv    bx
        mov     [cube_dx12],ax
        mov     ax,[cube_tex_x2]
        sub     ax,[cube_tex_x1]
        shl     ax,7
        cwd
        idiv    bx
        mov     [cube_tex_dx12],ax
        mov     ax,[cube_tex_y2]
        sub     ax,[cube_tex_y1]
        shl     ax,7
        cwd
        idiv    bx
        mov     [cube_tex_dy12],ax

tt_dx12_done:
        mov     bx,[cube_y3]
        sub     bx,[cube_y1]
        jnz     tt_dx13_make
        mov     word [cube_dx13],0
        mov     word [cube_tex_dx13],0
        mov     word [cube_tex_dy13],0
        jmp     tt_dx13_done

tt_dx13_make:
        mov     ax,[cube_x3]
        sub     ax,[cube_x1]
        shl     ax,7
        cwd
        idiv    bx
        mov     [cube_dx13],ax
        mov     ax,[cube_tex_x3]
        sub     ax,[cube_tex_x1]
        shl     ax,7
        cwd
        idiv    bx
        mov     [cube_tex_dx13],ax
        mov     ax,[cube_tex_y3]
        sub     ax,[cube_tex_y1]
        shl     ax,7
        cwd
        idiv    bx
        mov     [cube_tex_dy13],ax

tt_dx13_done:
        mov     bx,[cube_y3]
        sub     bx,[cube_y2]
        jnz     tt_dx23_make
        mov     word [cube_dx23],0
        mov     word [cube_tex_dx23],0
        mov     word [cube_tex_dy23],0
        jmp     tt_dx23_done

tt_dx23_make:
        mov     ax,[cube_x3]
        sub     ax,[cube_x2]
        shl     ax,7
        cwd
        idiv    bx
        mov     [cube_dx23],ax
        mov     ax,[cube_tex_x3]
        sub     ax,[cube_tex_x2]
        shl     ax,7
        cwd
        idiv    bx
        mov     [cube_tex_dx23],ax
        mov     ax,[cube_tex_y3]
        sub     ax,[cube_tex_y2]
        shl     ax,7
        cwd
        idiv    bx
        mov     [cube_tex_dy23],ax

tt_dx23_done:
        mov     ax,[cube_x1]
        shl     ax,7
        mov     bx,ax
        mov     cx,[cube_y1]
        mov     dx,[cube_tex_x1]
        shl     dx,7
        mov     [cube_scan_x1],dx
        mov     [cube_scan_x2],dx
        mov     dx,[cube_tex_y1]
        shl     dx,7
        mov     [cube_scan_y1],dx
        mov     [cube_scan_y2],dx
        ; A flat top must not advance the long edge by a phantom row.
        cmp     cx,[cube_y2]
        jae     tt_second

tt_loop1:
        call    tt_scanline
        mov     dx,[cube_tex_dx13]
        add     [cube_scan_x1],dx
        mov     dx,[cube_tex_dx12]
        add     [cube_scan_x2],dx
        mov     dx,[cube_tex_dy13]
        add     [cube_scan_y1],dx
        mov     dx,[cube_tex_dy12]
        add     [cube_scan_y2],dx
        add     ax,[cube_dx13]
        add     bx,[cube_dx12]
        inc     cx
        cmp     cx,[cube_y2]
        jb      tt_loop1

tt_second:
        mov     bx,[cube_x2]
        shl     bx,7
        mov     cx,[cube_y2]
        mov     dx,[cube_tex_x2]
        shl     dx,7
        mov     [cube_scan_x2],dx
        mov     dx,[cube_tex_y2]
        shl     dx,7
        mov     [cube_scan_y2],dx
        cmp     cx,[cube_y3]
        jae     tt_done

tt_loop2:
        call    tt_scanline
        mov     dx,[cube_tex_dx13]
        add     [cube_scan_x1],dx
        mov     dx,[cube_tex_dx23]
        add     [cube_scan_x2],dx
        mov     dx,[cube_tex_dy13]
        add     [cube_scan_y1],dx
        mov     dx,[cube_tex_dy23]
        add     [cube_scan_y2],dx
        add     ax,[cube_dx13]
        add     bx,[cube_dx23]
        inc     cx
        cmp     cx,[cube_y3]
        jb      tt_loop2

tt_done:
        ret

; The two triangle halves share the same 7-bit fractional scanline format.
tt_scanline:
        push    rax
        push    rbx
        push    rcx
        mov     dx,[cube_scan_y2]
        shr     dx,7
        mov     [cube_tex_ly2],dx
        mov     dx,[cube_scan_x2]
        shr     dx,7
        mov     [cube_tex_lx2],dx
        mov     dx,[cube_scan_y1]
        shr     dx,7
        mov     [cube_tex_ly1],dx
        mov     dx,[cube_scan_x1]
        shr     dx,7
        mov     [cube_tex_lx1],dx
        mov     [cube_ly],cx
        mov     dx,bx
        shr     dx,7
        mov     [cube_lx2],dx
        mov     dx,ax
        shr     dx,7
        mov     [cube_lx1],dx
        call    textured_horizontal_line
        pop     rcx
        pop     rbx
        pop     rax
        ret

textured_horizontal_line:
        mov     ax,[cube_lx1]
        cmp     ax,[cube_lx2]
        je      thl_quit
        jb      thl_ok
        xchg    ax,[cube_lx2]
        mov     [cube_lx1],ax
        mov     ax,[cube_tex_lx1]
        xchg    ax,[cube_tex_lx2]
        mov     [cube_tex_lx1],ax
        mov     ax,[cube_tex_ly1]
        xchg    ax,[cube_tex_ly2]
        mov     [cube_tex_ly1],ax

thl_ok:
        movzx   edi, [cube_ly]
        imul    edi, STRIDE
        lea     r10, [frame + 40*STRIDE]
        add     rdi, r10
        movzx   eax, [cube_lx1]
        lea     rdi, [rdi+rax*4]
        lea     r10, [texture]
        mov     cx,[cube_lx2]
        sub     cx,[cube_lx1]
        mov     ax,[cube_tex_lx2]
        sub     ax,[cube_tex_lx1]
        shl     ax,7
        cwd
        idiv    cx
        mov     [cube_tex_ldx],ax
        mov     ax,[cube_tex_ly2]
        sub     ax,[cube_tex_ly1]
        shl     ax,7
        cwd
        idiv    cx
        mov     [cube_tex_ldy],ax
        cld
        inc     cx
        mov     ax,[cube_tex_lx1]
        shl     ax,7
        mov     bx,[cube_tex_ly1]
        shl     bx,7

thl_loop:
        mov     dx,ax
        mov     r9w,bx
        and     bx,0ff80h
        shr     ax,7
        add     bx,ax
        movzx   r8d, bx
        cmp     r8d, 128*128
        jae     thl_skip
        lea     r8, [r8+r8*2]
        movzx   eax, word [r10+r8]
        xchg    al, ah
        shl     eax, 8
        mov     al, [r10+r8+2]
        mov     [rdi], eax

thl_skip:
        add     rdi, 4
        mov     bx,r9w
        mov     ax,dx
        add     ax,[cube_tex_ldx]
        add     bx,[cube_tex_ldy]
        dec     cx
        jnz     thl_loop

thl_quit:
        ret

; Adapted from math3d_2.asm, Mikolaj Felix 20/06/2001.

cube_x equ dword [rdi]

cube_y equ dword [rdi+4]

cube_z equ dword [rdi+8]

rotate_points:
        push    rdi
        lea     rdi,[cube_sin_x]
        lea     r8,[sintab]
        lea     r9,[costab]
        mov     edx,3

rp_sin_cos:
        movzx   ebx,word [rsi]
        and     bx,MAX_DEGS-1
        shl     bx,2
        mov     eax,dword [r8+rbx]
        mov     dword [rdi],eax
        mov     eax,dword [r9+rbx]
        mov     dword [rdi+4],eax
        add     rdi,8
        add     rsi,2
        dec     edx
        jnz     rp_sin_cos
        pop     rdi

rp_rotate:
        fld     cube_y
        fmul    [cube_cos_x]
        fld     cube_z
        fmul    [cube_sin_x]
        fsubp   st1,st0
        fld     cube_y
        fxch    st1
        fstp    cube_y
        fmul    [cube_sin_x]
        fld     cube_z
        fmul    [cube_cos_x]
        faddp   st1,st0
        fstp    cube_z
        fld     cube_x
        fmul    [cube_cos_y]
        fld     cube_z
        fmul    [cube_sin_y]
        fsubp   st1,st0
        fld     cube_x
        fxch    st1
        fstp    cube_x
        fmul    [cube_sin_y]
        fld     cube_z
        fmul    [cube_cos_y]
        faddp   st1,st0
        fstp    cube_z
        fld     cube_x
        fmul    [cube_cos_z]
        fld     cube_y
        fmul    [cube_sin_z]
        fsubp   st1,st0
        fld     cube_x
        fxch    st1
        fstp    cube_x
        fmul    [cube_sin_z]
        fld     cube_y
        fmul    [cube_cos_z]
        faddp   st1,st0
        fstp    cube_y
        add     rdi,12
        dec     ecx
        jnz     rp_rotate
        ret

translate_points:
        fld     dword [rsi+8]
        fadd    [perspective]
        fld     dword [rsi]
        fmul    [perspective]
        fdiv    st0,st1
        fadd    [correct_x]
        fistp   word [rdi]
        fld     dword [rsi+4]
        fmul    [perspective]
        fdivrp  st1,st0
        fadd    [correct_y]
        fistp   word [rdi+2]
        add     rsi,12
        add     rdi,4
        dec     ecx
        jnz     translate_points
        ret

init_sincos:
        mov     [cube_temp1],0
        fldpi
        mov     [cube_temp2],MAX_DEGS/2
        fidiv   [cube_temp2]
        fstp    [cube_temp2]
        xor     rdi,rdi
        mov     ecx,MAX_DEGS
        lea     r8,[sintab]
        lea     r9,[costab]

isc_loop:
        fld     [cube_temp1]
        fld     st0
        fld     st0
        fsin
        fstp    dword [r8+rdi]
        fcos
        fstp    dword [r9+rdi]
        fadd    [cube_temp2]
        fstp    [cube_temp1]
        add     rdi,4
        dec     ecx
        jnz     isc_loop
        ret

virtual at RGB_DATA_END
angle_x dw 0
angle_y dw 0
angle_z dw 0
x_step db 0
x_num db 0
step dd 0
n_step dd 0
ticker rb 132
cube_rx1 dw 0
cube_ry1 dw 0
cube_rx2 dw 0
cube_ry2 dw 0
cube_rx3 dw 0
cube_ry3 dw 0
cube_rx4 dw 0
cube_ry4 dw 0
cube_x1 dw 0
cube_y1 dw 0
cube_x2 dw 0
cube_y2 dw 0
cube_x3 dw 0
cube_y3 dw 0
cube_tex_x1 dw 0
cube_tex_y1 dw 0
cube_tex_x2 dw 0
cube_tex_y2 dw 0
cube_tex_x3 dw 0
cube_tex_y3 dw 0
cube_dx12 dw 0
cube_dx13 dw 0
cube_dx23 dw 0
cube_tex_dx12 dw 0
cube_tex_dy12 dw 0
cube_tex_dx13 dw 0
cube_tex_dy13 dw 0
cube_tex_dx23 dw 0
cube_tex_dy23 dw 0
cube_scan_x1 dw 0
cube_scan_y1 dw 0
cube_scan_x2 dw 0
cube_scan_y2 dw 0
cube_lx1 dw 0
cube_lx2 dw 0
cube_ly dw 0
cube_tex_lx1 dw 0
cube_tex_ly1 dw 0
cube_tex_lx2 dw 0
cube_tex_ly2 dw 0
cube_tex_ldx dw 0
cube_tex_ldy dw 0
align 4
cube_sin_x dd 0
cube_cos_x dd 0
cube_sin_y dd 0
cube_cos_y dd 0
cube_sin_z dd 0
cube_cos_z dd 0
cube_temp1 dd 0
cube_temp2 dd 0
sintab:
rd MAX_DEGS
costab:
rd MAX_DEGS

cube_rotated:
rd MAX_POINTS*3
coord2d:
rw MAX_POINTS*2
texture:
rb 128*128*3
align 4
scratch_end = $
end virtual
