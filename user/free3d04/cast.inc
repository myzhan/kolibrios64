; Cast one fixed-point ray per screen column. R12 points to its first pixel,
; R13D is the column, R14 and R15 point into the original indexed textures.
if defined FREE3D06
        TEX_BITS = 7
else
        TEX_BITS = 6
end if
TEX_SIDE = 1 shl TEX_BITS

; Free3D 0.6 rounds projections to nearest, with ties rounded down.
macro project divisor
        div     divisor
        if defined FREE3D06
                add     edx, edx
                cmp     divisor, edx
                adc     eax, 0
        end if
end macro

draw_maze:
        lea     r12, [frame]
        xor     r13d, r13d
        lea     r14, [textures]
        lea     r15, [palette]
.column:
        mov     eax, [heading]
        add     eax, 320
        sub     eax, r13d
        call    direction
        sar     eax, 4
        sar     edx, 4
        mov     [step_x], eax
        mov     [step_y], edx
        mov     eax, [player_x]
        mov     edx, [player_y]
        mov     [ray_x], eax
        mov     [ray_y], edx
if ~ defined FREE3D06
        mov     dword [stride_steps], 1
end if
        mov     dword [last_floor], CLIENT_H
        xor     ebp, ebp
.march:
if defined FREE3D06
        inc     ebp                    ; v0.6 disables stride doubling to avoid shimmer
else
        add     ebp, [stride_steps]
        cmp     ebp, 32
        je      .double
        cmp     ebp, 512
        je      .double
        cmp     ebp, 1024
        jne     .floor
.double:
        shl     dword [stride_steps], 1
        shl     dword [step_x], 1
        shl     dword [step_y], 1
.floor:
end if
        mov     eax, 32000
        xor     edx, edx
        project ebp
        mov     [wall_height], eax
        lea     ebx, [eax + 240]
        cmp     ebx, CLIENT_H
        jae     .advance
        cmp     ebx, [last_floor]
        jae     .advance
        call    tex_coords
        shl     edx, TEX_BITS
        ; The original keeps six-bit fractions and doubles X on 128px tiles.
        lea     ecx, [rdx + rax*(TEX_SIDE/64) + TEX_SIDE*TEX_SIDE]
        movzx   ecx, byte [r14 + rcx]
        mov     edx, [r15 + rcx*4]
        mov     eax, 81
        sub     eax, [wall_height]
        add     eax, eax
        call    darken
        mov     ecx, ebx
        imul    edi, ecx, STRIDE
.fill_floor:
        mov     [r12 + rdi], edx
        add     edi, STRIDE
        inc     ecx
        cmp     ecx, [last_floor]
        jb      .fill_floor
        mov     [last_floor], ebx
.advance:
        mov     eax, [step_x]
        add     [ray_x], eax
        mov     eax, [step_y]
        add     [ray_y], eax
        mov     eax, [ray_y]
        sar     eax, 16
        shl     eax, 5
        mov     edx, [ray_x]
        sar     edx, 16
        add     eax, edx
        lea     rdi, [grid]
        movzx   ecx, byte [rdi + rax]
        test    ecx, ecx
        jz      .march
        dec     ecx
        shl     ecx, 2*TEX_BITS
        mov     [wall_index], ecx

        ; The original averages the previous five columns on the near floor.
        mov     ebx, 361
.blur_row:
        imul    eax, ebx, STRIDE
        lea     rdi, [r12 + rax]
        mov     edx, [rdi - 20]
        mov     rsi, -16
.blur:
        and     edx, 0x00fefefe
        shr     edx, 1
        mov     eax, [rdi + rsi]
        and     eax, 0x00fefefe
        shr     eax, 1
        add     edx, eax
        add     rsi, 4
        cmp     esi, 0
        jle     .blur
        mov     [rdi], edx
        inc     ebx
        cmp     ebx, 479
        jb      .blur_row
        lea     rsi, [r12 + 241*STRIDE]
        lea     rdi, [r12 + 239*STRIDE]
        mov     ecx, 239
.reflect:
        mov     eax, [rsi]
        mov     [rdi], eax
        sub     rdi, STRIDE
        add     rsi, STRIDE
        loop    .reflect
        mov     eax, [rsi - STRIDE]
        mov     [rdi], eax

        call    tex_coords
        add     eax, edx
if defined FREE3D06
        ; The wall lookup also doubles X, carrying into the next row.
        add     eax, eax
else
        and     eax, 63
end if
        add     eax, [wall_index]
        mov     r8d, eax               ; texture column and bank
        mov     r9d, [wall_height]
        add     r9d, r9d               ; projected height of the wall
        mov     ebx, 239
        add     ebx, [wall_height]     ; bottom scanline
        mov     ecx, 238
        sub     ecx, [wall_height]     ; top scanline
        xor     eax, eax
        test    ecx, ecx
        cmovs   ecx, eax
        mov     r10d, TEX_SIDE
        cmp     ebx, CLIENT_H
        jb      .wall
        lea     eax, [ebx - CLIENT_H + 1]
        shl     eax, TEX_BITS
        add     r10d, eax
        mov     ebx, CLIENT_H - 1
.wall:
        mov     eax, r10d
        xor     edx, edx
        project r9d
        and     eax, TEX_SIDE-1
        shl     eax, TEX_BITS
        add     eax, r8d
if defined FREE3D06
        and     eax, 8*TEX_SIDE*TEX_SIDE-1  ; wrap carry at the end of the atlas
end if
        movzx   edx, byte [r14 + rax]
        mov     edx, [r15 + rdx*4]
        mov     eax, 51
        sub     eax, [wall_height]
        shl     eax, 2
        call    darken
        imul    edi, ebx, STRIDE
        mov     [r12 + rdi], edx
        add     r10d, TEX_SIDE
        dec     ebx
        cmp     ebx, ecx
        jge     .wall
        add     r12, 4
        inc     r13d
        cmp     r13d, CLIENT_W
        jb      .column
        ret

tex_coords:
        movzx   eax, word [ray_x]
        shr     eax, 10
        movzx   edx, word [ray_y]
        shr     edx, 10
        ret

; EDX = BGRX, EAX = brightness reduction.
darken:
        test    eax, eax
        jle     .done
        imul    eax, 0x010101
        movd    xmm0, edx
        movd    xmm1, eax
        psubusb xmm0, xmm1
        movd    edx, xmm0
.done:
        ret
