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
        mov rcx,0x10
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
        mov rax,[rbp+0x38]
        add rax,0x10
        lea rcx,[rbp-0x18]
        mov rax,[rax]
        mov [rcx],rax
        mov rax,[rbp-0x18]
        mov [rbp-0x20],rax
        mov rax,[rbp-0x8]
        mov rcx,[rbp-0x10]
        cmp rax,rcx
        jng .L0079
        mov rax,rcx
.L0079:
        mov [rbp-0x28],rax
        mov rax,[rbp-0x8]
        mov rcx,[rbp-0x10]
        cmp rax,rcx
        jnl .L008d
        mov rax,rcx
.L008d:
        mov [rbp-0x30],rax
        lea rax,[rbp-0x38]
        mov byte [rax],0x0
.L0098:
        mov rax,[rbp-0x28]
        test rax,rax
        jng .L00d3
        movzx rax,byte [rbp-0x38]
        cmp rax,0xa
        jz .L00d3
        mov rax,[rbp+0x10]
        mov rcx,[rbp-0x28]
        add rax,rcx
        dec rax
        lea rcx,[rbp-0x38]
        mov al,[rax]
        mov [rcx],al
        movzx rax,byte [rbp-0x38]
        cmp rax,0xa
        jz .L00d1
        dec qword [rbp-0x28]
.L00d1:
        jmp .L0098
.L00d3:
        lea rax,[rbp-0x38]
        mov byte [rax],0x0
.L00da:
        mov rax,[rbp-0x30]
        mov rcx,[rbp+0x20]
        cmp rax,rcx
        jnl .L0116
        movzx rax,byte [rbp-0x38]
        cmp rax,0xa
        jz .L0116
        mov rax,[rbp+0x10]
        mov rcx,[rbp-0x30]
        add rax,rcx
        lea rcx,[rbp-0x38]
        mov al,[rax]
        mov [rcx],al
        movzx rax,byte [rbp-0x38]
        cmp rax,0xa
        jz .L0114
        inc qword [rbp-0x30]
.L0114:
        jmp .L00da
.L0116:
        mov qword [rbp-0x40],0xffffffffffffffff
        mov rax,[rbp+0x30]
        cmp rax,0x1
        jz .L0136
        mov rax,[rbp+0x30]
        cmp rax,0x2
        jnz .L03ad
.L0136:
        mov qword [rbp-0x40],0x0
        mov rax,[rbp+0x28]
        mov rcx,[rbp+0x20]
        sub rax,rcx
        mov rcx,[rbp-0x30]
        add rax,rcx
        mov rcx,[rbp-0x28]
        sub rax,rcx
        mov [rbp-0x48],rax
        mov rax,[rbp-0x28]
        mov [rbp-0x50],rax
        lea rax,[rbp-0x58]
        mov byte [rax],0x1
.L016a:
        mov rax,[rbp-0x50]
        mov rcx,[rbp-0x30]
        cmp rax,rcx
        jl .L0181
        movzx rax,byte [rbp-0x58]
        test rax,rax
        jz .L018a
.L0181:
        mov rax,0x1
        jmp .L018d
.L018a:
        xor rax,rax
.L018d:
        test rax,rax
        jz .L032d
        mov rax,[rbp-0x40]
        test rax,rax
        jl .L032d
        movzx rax,byte [rbp-0x58]
        test rax,rax
        jz .L0283
        mov rax,[rbp-0x50]
        mov [rbp-0x60],rax
        mov rax,[rbp+0x30]
        cmp rax,0x1
        jnz .L01f4
        mov rax,[rbp-0x40]
        mov rcx,[rbp-0x48]
        cmp rax,rcx
        jnl .L01ea
        mov rax,0x9
        mov rcx,[rbp+0x18]
        mov rdx,[rbp-0x40]
        add rcx,rdx
        mov [rcx],al
        inc qword [rbp-0x40]
        jmp .L01f2
.L01ea:
        mov qword [rbp-0x40],0xfffffffffffffffe
.L01f2:
        jmp .L0253
.L01f4:
        lea rax,[rbp-0x38]
        mov byte [rax],0x20
.L01fb:
        mov rax,[rbp-0x50]
        mov rcx,[rbp-0x30]
        cmp rax,rcx
        jnl .L0253
        mov rax,[rbp-0x50]
        mov rcx,[rbp-0x60]
        sub rax,rcx
        cmp rax,0x4
        jnl .L0253
        movzx rax,byte [rbp-0x38]
        cmp rax,0x20
        jnz .L0253
        mov rax,[rbp+0x10]
        mov rcx,[rbp-0x50]
        add rax,rcx
        lea rcx,[rbp-0x38]
        mov al,[rax]
        mov [rcx],al
        movzx rax,byte [rbp-0x38]
        cmp rax,0x20
        jz .L024d
        movzx rax,byte [rbp-0x38]
        cmp rax,0x9
        jnz .L0251
.L024d:
        inc qword [rbp-0x50]
.L0251:
        jmp .L01fb
.L0253:
        mov rax,[rbp-0x20]
        mov rcx,[rbp-0x60]
        cmp rax,rcx
        jl .L027c
        mov rax,[rbp-0x20]
        mov rcx,[rbp-0x50]
        cmp rax,rcx
        jg .L027c
        mov rax,[rbp-0x28]
        mov rcx,[rbp-0x40]
        add rax,rcx
        mov [rbp-0x18],rax
.L027c:
        lea rax,[rbp-0x58]
        mov byte [rax],0x0
.L0283:
        mov rax,[rbp-0x50]
        mov rcx,[rbp-0x30]
        cmp rax,rcx
        jnl .L0328
        mov rax,[rbp-0x40]
        test rax,rax
        jl .L0328
        mov rax,[rbp-0x40]
        mov rcx,[rbp-0x48]
        cmp rax,rcx
        jnl .L0320
        mov rax,[rbp-0x50]
        mov rcx,[rbp-0x60]
        cmp rax,rcx
        jng .L02d7
        mov rax,[rbp-0x20]
        mov rcx,[rbp-0x50]
        cmp rax,rcx
        jnz .L02d7
        mov rax,[rbp-0x28]
        mov rcx,[rbp-0x40]
        add rax,rcx
        mov [rbp-0x18],rax
.L02d7:
        mov rax,[rbp+0x10]
        mov rcx,[rbp-0x50]
        add rax,rcx
        lea rcx,[rbp-0x38]
        mov al,[rax]
        mov [rcx],al
        movzx rax,byte [rbp-0x38]
        mov rcx,[rbp+0x18]
        mov rdx,[rbp-0x40]
        add rcx,rdx
        mov [rcx],al
        inc qword [rbp-0x50]
        inc qword [rbp-0x40]
        movzx rax,byte [rbp-0x38]
        cmp rax,0xa
        setz al
        and rax,0x1
        lea rcx,[rbp-0x58]
        test rax,rax
        setnz byte [rcx]
        jmp .L0328
.L0320:
        mov qword [rbp-0x40],0xfffffffffffffffe
.L0328:
        jmp .L016a
.L032d:
        mov rax,[rbp-0x40]
        test rax,rax
        jl .L03a8
        mov rax,[rbp-0x20]
        mov rcx,[rbp-0x30]
        cmp rax,rcx
        jng .L0359
        mov rax,[rbp-0x40]
        mov rcx,[rbp-0x30]
        mov rdx,[rbp-0x28]
        sub rcx,rdx
        sub rax,rcx
        add [rbp-0x18],rax
.L0359:
        mov rax,[rbp-0x20]
        mov rcx,[rbp-0x30]
        cmp rax,rcx
        jnz .L0375
        mov rax,[rbp-0x28]
        mov rcx,[rbp-0x40]
        add rax,rcx
        mov [rbp-0x18],rax
.L0375:
        mov rax,[rbp-0x28]
        mov [rbp-0x10],rax
        mov rax,[rbp-0x28]
        mov rcx,[rbp-0x40]
        add rax,rcx
        mov [rbp-0x8],rax
        mov rax,[rbp-0x40]
        mov rcx,[rbp-0x30]
        mov rdx,[rbp-0x28]
        sub rcx,rdx
        cmp rax,rcx
        jnz .L03a8
        mov qword [rbp-0x40],0xfffffffffffffffd
.L03a8:
        jmp .L06b2
.L03ad:
        mov rax,[rbp+0x30]
        cmp rax,0x3
        jnz .L03c0
        mov rax,[rbp-0x28]
        test rax,rax
        jg .L03c5
.L03c0:
        xor rax,rax
        jmp .L03cc
.L03c5:
        mov rax,0x1
.L03cc:
        test rax,rax
        jnz .L03fd
        mov rax,[rbp+0x30]
        cmp rax,0x4
        jnz .L03e8
        mov rax,[rbp-0x30]
        mov rcx,[rbp+0x20]
        cmp rax,rcx
        jl .L03ed
.L03e8:
        xor rax,rax
        jmp .L03f4
.L03ed:
        mov rax,0x1
.L03f4:
        test rax,rax
        jz .L06b2
.L03fd:
        lea rax,[rbp-0x68]
        mov byte [rax],0x0
        mov rax,[rbp-0x8]
        mov rcx,[rbp-0x10]
        cmp rax,rcx
        jng .L0414
        mov rax,rcx
.L0414:
        mov [rbp-0x50],rax
.L0418:
        mov rax,[rbp-0x50]
        mov rcx,[rbp-0x8]
        mov rdx,[rbp-0x10]
        cmp rcx,rdx
        jnl .L042c
        mov rcx,rdx
.L042c:
        cmp rax,rcx
        jnl .L046e
        movzx rax,byte [rbp-0x68]
        test rax,rax
        jnz .L046e
        mov rax,[rbp+0x10]
        mov rcx,[rbp-0x50]
        add rax,rcx
        lea rcx,[rbp-0x38]
        mov al,[rax]
        mov [rcx],al
        movzx rax,byte [rbp-0x38]
        cmp rax,0xa
        setz al
        and rax,0x1
        lea rcx,[rbp-0x68]
        test rax,rax
        setnz byte [rcx]
        inc qword [rbp-0x50]
        jmp .L0418
.L046e:
        mov rax,[rbp-0x28]
        mov [rbp-0x10],rax
        mov rax,[rbp-0x30]
        mov [rbp-0x60],rax
        lea rax,[rbp-0x38]
        mov byte [rax],0x0
        mov rax,[rbp+0x30]
        cmp rax,0x3
        jnz .L04f1
        mov rax,[rbp-0x28]
        dec rax
        mov [rbp-0x70],rax
        mov rax,[rbp-0x70]
        mov [rbp-0x28],rax
.L04a2:
        mov rax,[rbp-0x28]
        test rax,rax
        jng .L04dd
        movzx rax,byte [rbp-0x38]
        cmp rax,0xa
        jz .L04dd
        mov rax,[rbp+0x10]
        mov rcx,[rbp-0x28]
        add rax,rcx
        dec rax
        lea rcx,[rbp-0x38]
        mov al,[rax]
        mov [rcx],al
        movzx rax,byte [rbp-0x38]
        cmp rax,0xa
        jz .L04db
        dec qword [rbp-0x28]
.L04db:
        jmp .L04a2
.L04dd:
        mov rax,[rbp-0x28]
        mov rcx,[rbp-0x70]
        sub rax,rcx
        dec rax
        mov [rbp-0x78],rax
        jmp .L0548
.L04f1:
        mov rax,[rbp-0x30]
        mov [rbp-0x70],rax
        inc qword [rbp-0x30]
.L04fd:
        mov rax,[rbp-0x30]
        mov rcx,[rbp+0x20]
        cmp rax,rcx
        jnl .L0539
        movzx rax,byte [rbp-0x38]
        cmp rax,0xa
        jz .L0539
        mov rax,[rbp+0x10]
        mov rcx,[rbp-0x30]
        add rax,rcx
        lea rcx,[rbp-0x38]
        mov al,[rax]
        mov [rcx],al
        movzx rax,byte [rbp-0x38]
        cmp rax,0xa
        jz .L0537
        inc qword [rbp-0x30]
.L0537:
        jmp .L04fd
.L0539:
        mov rax,[rbp-0x30]
        mov rcx,[rbp-0x70]
        sub rax,rcx
        mov [rbp-0x78],rax
.L0548:
        mov qword [rbp-0x40],0x0
        mov rax,[rbp-0x70]
        inc rax
        mov [rbp-0x50],rax
.L055b:
        mov rax,[rbp-0x50]
        mov rcx,[rbp-0x30]
        dec rcx
        cmp rax,rcx
        jg .L059a
        mov rax,[rbp+0x10]
        mov rcx,[rbp-0x50]
        add rax,rcx
        lea rcx,[rbp-0x38]
        mov al,[rax]
        mov [rcx],al
        movzx rax,byte [rbp-0x38]
        mov rcx,[rbp+0x18]
        mov rdx,[rbp-0x40]
        add rcx,rdx
        mov [rcx],al
        inc qword [rbp-0x40]
        inc qword [rbp-0x50]
        jmp .L055b
.L059a:
        mov rax,0xa
        mov rcx,[rbp+0x18]
        mov rdx,[rbp-0x40]
        add rcx,rdx
        mov [rcx],al
        inc qword [rbp-0x40]
        mov rax,[rbp-0x28]
        mov [rbp-0x80],rax
.L05ba:
        mov rax,[rbp-0x80]
        mov rcx,[rbp-0x70]
        dec rcx
        cmp rax,rcx
        jg .L05f9
        mov rax,[rbp+0x10]
        mov rcx,[rbp-0x80]
        add rax,rcx
        lea rcx,[rbp-0x38]
        mov al,[rax]
        mov [rcx],al
        movzx rax,byte [rbp-0x38]
        mov rcx,[rbp+0x18]
        mov rdx,[rbp-0x40]
        add rcx,rdx
        mov [rcx],al
        inc qword [rbp-0x40]
        inc qword [rbp-0x80]
        jmp .L05ba
.L05f9:
        mov rax,[rbp-0x18]
        mov rcx,[rbp-0x28]
        cmp rax,rcx
        jl .L0643
        mov rax,[rbp-0x18]
        mov rcx,[rbp-0x30]
        cmp rax,rcx
        jg .L0643
        mov rax,[rbp-0x18]
        mov rcx,[rbp-0x70]
        cmp rax,rcx
        jg .L0631
        mov rax,[rbp-0x30]
        mov rcx,[rbp-0x70]
        sub rax,rcx
        add [rbp-0x18],rax
        jmp .L0643
.L0631:
        mov rax,[rbp-0x70]
        inc rax
        mov rcx,[rbp-0x28]
        sub rax,rcx
        sub [rbp-0x18],rax
.L0643:
        movzx rax,byte [rbp-0x68]
        test rax,rax
        jz .L0690
        mov rax,[rbp+0x30]
        cmp rax,0x3
        jnz .L0677
        mov rax,[rbp-0x10]
        mov rcx,[rbp-0x78]
        add rax,rcx
        mov [rbp-0x8],rax
        mov rax,[rbp-0x60]
        mov rcx,[rbp-0x78]
        add rax,rcx
        mov [rbp-0x10],rax
        jmp .L068e
.L0677:
        mov rax,[rbp-0x78]
        add [rbp-0x10],rax
        mov rax,[rbp-0x60]
        mov rcx,[rbp-0x78]
        add rax,rcx
        mov [rbp-0x8],rax
.L068e:
        jmp .L06b2
.L0690:
        mov rax,[rbp-0x78]
        add [rbp-0x8],rax
        mov rax,[rbp+0x38]
        add rax,0x8
        lea rcx,[rbp-0x10]
        mov rax,[rax]
        mov [rcx],rax
        mov rax,[rbp-0x78]
        add [rbp-0x10],rax
.L06b2:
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
        mov rax,[rbp-0x28]
        mov rcx,[rbp+0x38]
        add rcx,0x18
        mov [rcx],rax
        mov rax,[rbp-0x30]
        mov rcx,[rbp+0x38]
        add rcx,0x20
        mov [rcx],rax
        mov rax,[rbp-0x40]
        mov rsp,rbp
        pop rbp
        ret 0x30
