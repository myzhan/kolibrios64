        fld     dword [degree_x]
        fmul    dword [radians]
        fsincos
        fstp    dword [cos_x]
        fstp    dword [sin_x]
        fld     dword [degree_y]
        fmul    dword [radians]
        fsincos
        fstp    dword [cos_y]
        fstp    dword [sin_y]
        lea     rax, [mesh]
        mov     [mesh_ptr], rax
        mov     dword [wheel], 0
.gear:
        mov     eax, [wheel]
        lea     rdi, [centers]
        mov     rdx, [rdi + rax*8]
        mov     qword [offset_x], rdx
        lea     rdi, [palette]
        shl     eax, 10
        add     rdi, rax
        mov     [color_table], rdi
        fld     dword [rotation]
        cmp     dword [wheel], 0
        je      .angle
        fadd    st0, st0
        fchs
        cmp     dword [wheel], 1
        jne     .third
        fsub    dword [off_green]
        jmp     .angle
.third:
        fsub    dword [off_blue]
.angle:
        fmul    dword [radians]
        fsincos
        fstp    dword [cos_w]
        fstp    dword [sin_w]
        call    draw_gear
        inc     dword [wheel]
        cmp     dword [wheel], 3
        jb      .gear
