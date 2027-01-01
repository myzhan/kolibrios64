; Generated from Blocks.ob07 by generate-blocks.py with Akron Oberon-07.
; SPDX-License-Identifier: GPL-3.0-or-later
cedit_edit_block:
        pop r11
        sub rsp,0x30
        push r11
        push rbp
        mov rbp,rsp
        mov [rbp+0x10],rdi
        mov [rbp+0x18],rsi
        mov [rbp+0x20],rdx
        mov [rbp+0x28],rcx
        mov [rbp+0x30],r8
        mov [rbp+0x38],r9
        mov rcx,0xe
.L002b:
        push qword 0x0
        loop .L002b
        mov rax,[rbp+0x38]
        lea rcx,[rbp-0x8]
        mov rax,[rax]
        mov [rcx],rax
        mov rax,[rbp+0x38]
        add rax,0x8
        lea rcx,[rbp-0x10]
        mov rax,[rax]
        mov [rcx],rax
        mov qword [rbp-0x18],0xffffffffffffffff
        mov rax,[rbp-0x8]
        mov rcx,[rbp-0x10]
        cmp rax,rcx
        jng .L0067
        mov rax,rcx
.L0067:
        mov [rbp-0x20],rax
        mov rax,[rbp-0x8]
        mov rcx,[rbp-0x10]
        cmp rax,rcx
        jnl .L007b
        mov rax,rcx
.L007b:
        mov [rbp-0x28],rax
        lea rax,[rbp-0x30]
        mov byte [rax],0x0
.L0086:
        mov rax,[rbp-0x20]
        test rax,rax
        jng .L00c1
        movzx rax,byte [rbp-0x30]
        cmp rax,0xa
        jz .L00c1
        mov rax,[rbp+0x10]
        mov rcx,[rbp-0x20]
        add rax,rcx
        dec rax
        lea rcx,[rbp-0x30]
        mov al,[rax]
        mov [rcx],al
        movzx rax,byte [rbp-0x30]
        cmp rax,0xa
        jz .L00bf
        dec qword [rbp-0x20]
.L00bf:
        jmp .L0086
.L00c1:
        lea rax,[rbp-0x30]
        mov byte [rax],0x0
.L00c8:
        mov rax,[rbp-0x28]
        mov rcx,[rbp+0x20]
        cmp rax,rcx
        jnl .L0104
        movzx rax,byte [rbp-0x30]
        cmp rax,0xa
        jz .L0104
        mov rax,[rbp+0x10]
        mov rcx,[rbp-0x28]
        add rax,rcx
        lea rcx,[rbp-0x30]
        mov al,[rax]
        mov [rcx],al
        movzx rax,byte [rbp-0x30]
        cmp rax,0xa
        jz .L0102
        inc qword [rbp-0x28]
.L0102:
        jmp .L00c8
.L0104:
        mov qword [rbp-0x38],0xffffffffffffffff
        mov rax,[rbp+0x30]
        cmp rax,0x1
        jz .L0124
        mov rax,[rbp+0x30]
        cmp rax,0x2
        jnz .L0302
.L0124:
        mov qword [rbp-0x38],0x0
        mov rax,[rbp+0x28]
        mov rcx,[rbp+0x20]
        sub rax,rcx
        mov rcx,[rbp-0x28]
        add rax,rcx
        mov rcx,[rbp-0x20]
        sub rax,rcx
        mov [rbp-0x40],rax
        mov rax,[rbp-0x20]
        mov [rbp-0x48],rax
        lea rax,[rbp-0x50]
        mov byte [rax],0x1
.L0158:
        mov rax,[rbp-0x48]
        mov rcx,[rbp-0x28]
        cmp rax,rcx
        jl .L016f
        movzx rax,byte [rbp-0x50]
        test rax,rax
        jz .L0178
.L016f:
        mov rax,0x1
        jmp .L017b
.L0178:
        xor rax,rax
.L017b:
        test rax,rax
        jz .L02c1
        mov rax,[rbp-0x38]
        test rax,rax
        jl .L02c1
        movzx rax,byte [rbp-0x50]
        test rax,rax
        jz .L0248
        mov rax,[rbp-0x48]
        mov [rbp-0x58],rax
        mov rax,[rbp+0x30]
        cmp rax,0x1
        jnz .L01e2
        mov rax,[rbp-0x38]
        mov rcx,[rbp-0x40]
        cmp rax,rcx
        jnl .L01d8
        mov rax,0x9
        mov rcx,[rbp+0x18]
        mov rdx,[rbp-0x38]
        add rcx,rdx
        mov [rcx],al
        inc qword [rbp-0x38]
        jmp .L01e0
.L01d8:
        mov qword [rbp-0x38],0xfffffffffffffffe
.L01e0:
        jmp .L0241
.L01e2:
        lea rax,[rbp-0x30]
        mov byte [rax],0x20
.L01e9:
        mov rax,[rbp-0x48]
        mov rcx,[rbp-0x28]
        cmp rax,rcx
        jnl .L0241
        mov rax,[rbp-0x48]
        mov rcx,[rbp-0x58]
        sub rax,rcx
        cmp rax,0x4
        jnl .L0241
        movzx rax,byte [rbp-0x30]
        cmp rax,0x20
        jnz .L0241
        mov rax,[rbp+0x10]
        mov rcx,[rbp-0x48]
        add rax,rcx
        lea rcx,[rbp-0x30]
        mov al,[rax]
        mov [rcx],al
        movzx rax,byte [rbp-0x30]
        cmp rax,0x20
        jz .L023b
        movzx rax,byte [rbp-0x30]
        cmp rax,0x9
        jnz .L023f
.L023b:
        inc qword [rbp-0x48]
.L023f:
        jmp .L01e9
.L0241:
        lea rax,[rbp-0x50]
        mov byte [rax],0x0
.L0248:
        mov rax,[rbp-0x48]
        mov rcx,[rbp-0x28]
        cmp rax,rcx
        jnl .L02bc
        mov rax,[rbp-0x38]
        test rax,rax
        jl .L02bc
        mov rax,[rbp-0x38]
        mov rcx,[rbp-0x40]
        cmp rax,rcx
        jnl .L02b4
        mov rax,[rbp+0x10]
        mov rcx,[rbp-0x48]
        add rax,rcx
        lea rcx,[rbp-0x30]
        mov al,[rax]
        mov [rcx],al
        movzx rax,byte [rbp-0x30]
        mov rcx,[rbp+0x18]
        mov rdx,[rbp-0x38]
        add rcx,rdx
        mov [rcx],al
        inc qword [rbp-0x48]
        inc qword [rbp-0x38]
        movzx rax,byte [rbp-0x30]
        cmp rax,0xa
        setz al
        and rax,0x1
        lea rcx,[rbp-0x50]
        test rax,rax
        setnz byte [rcx]
        jmp .L02bc
.L02b4:
        mov qword [rbp-0x38],0xfffffffffffffffe
.L02bc:
        jmp .L0158
.L02c1:
        mov rax,[rbp-0x38]
        test rax,rax
        jl .L02fd
        mov rax,[rbp-0x20]
        mov [rbp-0x10],rax
        mov rax,[rbp-0x20]
        mov rcx,[rbp-0x38]
        add rax,rcx
        mov [rbp-0x8],rax
        mov rax,[rbp-0x38]
        mov rcx,[rbp-0x28]
        mov rdx,[rbp-0x20]
        sub rcx,rdx
        cmp rax,rcx
        jnz .L02fd
        mov qword [rbp-0x38],0xfffffffffffffffd
.L02fd:
        jmp .L05bd
.L0302:
        mov rax,[rbp+0x30]
        cmp rax,0x3
        jnz .L0315
        mov rax,[rbp-0x20]
        test rax,rax
        jg .L031a
.L0315:
        xor rax,rax
        jmp .L0321
.L031a:
        mov rax,0x1
.L0321:
        test rax,rax
        jnz .L0352
        mov rax,[rbp+0x30]
        cmp rax,0x4
        jnz .L033d
        mov rax,[rbp-0x28]
        mov rcx,[rbp+0x20]
        cmp rax,rcx
        jl .L0342
.L033d:
        xor rax,rax
        jmp .L0349
.L0342:
        mov rax,0x1
.L0349:
        test rax,rax
        jz .L05bd
.L0352:
        lea rax,[rbp-0x60]
        mov byte [rax],0x0
        mov rax,[rbp-0x8]
        mov rcx,[rbp-0x10]
        cmp rax,rcx
        jng .L0369
        mov rax,rcx
.L0369:
        mov [rbp-0x48],rax
.L036d:
        mov rax,[rbp-0x48]
        mov rcx,[rbp-0x8]
        mov rdx,[rbp-0x10]
        cmp rcx,rdx
        jnl .L0381
        mov rcx,rdx
.L0381:
        cmp rax,rcx
        jnl .L03c3
        movzx rax,byte [rbp-0x60]
        test rax,rax
        jnz .L03c3
        mov rax,[rbp+0x10]
        mov rcx,[rbp-0x48]
        add rax,rcx
        lea rcx,[rbp-0x30]
        mov al,[rax]
        mov [rcx],al
        movzx rax,byte [rbp-0x30]
        cmp rax,0xa
        setz al
        and rax,0x1
        lea rcx,[rbp-0x60]
        test rax,rax
        setnz byte [rcx]
        inc qword [rbp-0x48]
        jmp .L036d
.L03c3:
        mov rax,[rbp-0x20]
        mov [rbp-0x10],rax
        mov rax,[rbp-0x28]
        mov [rbp-0x58],rax
        lea rax,[rbp-0x30]
        mov byte [rax],0x0
        mov rax,[rbp+0x30]
        cmp rax,0x3
        jnz .L0446
        mov rax,[rbp-0x20]
        dec rax
        mov [rbp-0x18],rax
        mov rax,[rbp-0x18]
        mov [rbp-0x20],rax
.L03f7:
        mov rax,[rbp-0x20]
        test rax,rax
        jng .L0432
        movzx rax,byte [rbp-0x30]
        cmp rax,0xa
        jz .L0432
        mov rax,[rbp+0x10]
        mov rcx,[rbp-0x20]
        add rax,rcx
        dec rax
        lea rcx,[rbp-0x30]
        mov al,[rax]
        mov [rcx],al
        movzx rax,byte [rbp-0x30]
        cmp rax,0xa
        jz .L0430
        dec qword [rbp-0x20]
.L0430:
        jmp .L03f7
.L0432:
        mov rax,[rbp-0x20]
        mov rcx,[rbp-0x18]
        sub rax,rcx
        dec rax
        mov [rbp-0x68],rax
        jmp .L049d
.L0446:
        mov rax,[rbp-0x28]
        mov [rbp-0x18],rax
        inc qword [rbp-0x28]
.L0452:
        mov rax,[rbp-0x28]
        mov rcx,[rbp+0x20]
        cmp rax,rcx
        jnl .L048e
        movzx rax,byte [rbp-0x30]
        cmp rax,0xa
        jz .L048e
        mov rax,[rbp+0x10]
        mov rcx,[rbp-0x28]
        add rax,rcx
        lea rcx,[rbp-0x30]
        mov al,[rax]
        mov [rcx],al
        movzx rax,byte [rbp-0x30]
        cmp rax,0xa
        jz .L048c
        inc qword [rbp-0x28]
.L048c:
        jmp .L0452
.L048e:
        mov rax,[rbp-0x28]
        mov rcx,[rbp-0x18]
        sub rax,rcx
        mov [rbp-0x68],rax
.L049d:
        mov qword [rbp-0x38],0x0
        mov rax,[rbp-0x18]
        inc rax
        mov [rbp-0x48],rax
.L04b0:
        mov rax,[rbp-0x48]
        mov rcx,[rbp-0x28]
        dec rcx
        cmp rax,rcx
        jg .L04ef
        mov rax,[rbp+0x10]
        mov rcx,[rbp-0x48]
        add rax,rcx
        lea rcx,[rbp-0x30]
        mov al,[rax]
        mov [rcx],al
        movzx rax,byte [rbp-0x30]
        mov rcx,[rbp+0x18]
        mov rdx,[rbp-0x38]
        add rcx,rdx
        mov [rcx],al
        inc qword [rbp-0x38]
        inc qword [rbp-0x48]
        jmp .L04b0
.L04ef:
        mov rax,0xa
        mov rcx,[rbp+0x18]
        mov rdx,[rbp-0x38]
        add rcx,rdx
        mov [rcx],al
        inc qword [rbp-0x38]
        mov rax,[rbp-0x20]
        mov [rbp-0x70],rax
.L050f:
        mov rax,[rbp-0x70]
        mov rcx,[rbp-0x18]
        dec rcx
        cmp rax,rcx
        jg .L054e
        mov rax,[rbp+0x10]
        mov rcx,[rbp-0x70]
        add rax,rcx
        lea rcx,[rbp-0x30]
        mov al,[rax]
        mov [rcx],al
        movzx rax,byte [rbp-0x30]
        mov rcx,[rbp+0x18]
        mov rdx,[rbp-0x38]
        add rcx,rdx
        mov [rcx],al
        inc qword [rbp-0x38]
        inc qword [rbp-0x70]
        jmp .L050f
.L054e:
        movzx rax,byte [rbp-0x60]
        test rax,rax
        jz .L059b
        mov rax,[rbp+0x30]
        cmp rax,0x3
        jnz .L0582
        mov rax,[rbp-0x10]
        mov rcx,[rbp-0x68]
        add rax,rcx
        mov [rbp-0x8],rax
        mov rax,[rbp-0x58]
        mov rcx,[rbp-0x68]
        add rax,rcx
        mov [rbp-0x10],rax
        jmp .L0599
.L0582:
        mov rax,[rbp-0x68]
        add [rbp-0x10],rax
        mov rax,[rbp-0x58]
        mov rcx,[rbp-0x68]
        add rax,rcx
        mov [rbp-0x8],rax
.L0599:
        jmp .L05bd
.L059b:
        mov rax,[rbp-0x68]
        add [rbp-0x8],rax
        mov rax,[rbp+0x38]
        add rax,0x8
        lea rcx,[rbp-0x10]
        mov rax,[rax]
        mov [rcx],rax
        mov rax,[rbp-0x68]
        add [rbp-0x10],rax
.L05bd:
        mov rax,[rbp-0x8]
        mov rcx,[rbp+0x38]
        mov [rcx],rax
        mov rax,[rbp-0x10]
        mov rcx,[rbp+0x38]
        add rcx,0x8
        mov [rcx],rax
        mov rax,[rbp-0x18]
        mov rcx,[rbp+0x38]
        add rcx,0x10
        mov [rcx],rax
        mov rax,[rbp-0x20]
        mov rcx,[rbp+0x38]
        add rcx,0x18
        mov [rcx],rax
        mov rax,[rbp-0x28]
        mov rcx,[rbp+0x38]
        add rcx,0x20
        mov [rcx],rax
        mov rax,[rbp+0x30]
        mov rcx,[rbp+0x38]
        add rcx,0x28
        mov [rcx],rax
        mov rax,[rbp-0x38]
        mov rsp,rbp
        pop rbp
        ret 0x30
