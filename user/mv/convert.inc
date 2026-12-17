; MeView v0.65, programs/other/outdated/mv/mv.asm, convert_1..putpixel.
; R8 = source, R9 = one past EOF. Convert to native BGRX instead of BGR.
; Validate the DIB, all palette references and RLE packets. On error leave
; the currently displayed image and its metadata unchanged.
convert:
        cmp     word [r8],'BM'
        jne     .invalid
        mov     eax,[r8+14]
        cmp     eax,40
        jb      .invalid
        lea     rbx,[r8+rax+14]
        mov     eax,[r8+10]
        lea     rsi,[r8+rax]
        cmp     rsi,rbx
        jb      .invalid
        cmp     rsi,r9
        ja      .invalid
        cmp     word [r8+26],1
        jne     .invalid
        mov     r12d,[r8+18]
        mov     r13d,[r8+22]
        test    r13d,r13d
        jns     .positive
        neg     r13d
.positive:
        lea     eax,[r12-1]
        cmp     eax,16383
        ja      .invalid
        lea     eax,[r13-1]
        cmp     eax,16383
        ja      .invalid
        mov     eax,r12d
        imul    eax,r13d
        cmp     eax,4096*4096
        ja      .invalid
        movzx   ecx,word [r8+28]
        xor     r14d,r14d
        cmp     ecx,24
        je      .rgb
        cmp     ecx,8
        je      .palette
        cmp     ecx,4
        je      .palette
        cmp     ecx,1
        jne     .invalid
.palette:
        mov     r14d,1
        shl     r14d,cl
        mov     edx,[r8+46]
        cmp     edx,r14d
        ja      .invalid
        test    edx,edx
        cmovnz  r14d,edx
        lea     rdx,[rbx+r14*4]
        cmp     rdx,rsi
        ja      .invalid
.rgb:
        cmp     dword [r8+30],0
        je      .stride
        cmp     dword [r8+30],1
        jne     .invalid
        cmp     ecx,8
        jne     .invalid
        cmp     dword [r8+22],0
        jl      .invalid
        jmp     .allocate
.stride:
        imul    ecx,r12d
        add     ecx,31
        shr     ecx,5
        shl     ecx,2
        mov     [row_bytes],ecx
        imul    ecx,r13d
        add     rcx,rsi
        cmp     rcx,r9
        ja      .invalid
.allocate:
        push    rsi
        mov     esi,eax
        shl     esi,2
        mov     eax,SYS_PROCESS
        mov     edi,PROCESS_BLOCK_ALLOC
        syscall
        pop     rsi
        test    rax,rax
        js      .invalid
        mov     r15,rax
        mov     rdi,rax
        lea     ebp,[r12*4]
        mov     edx,r13d
        cmp     dword [r8+22],0
        jl      .top_down
        lea     ecx,[rdx-1]
        imul    ecx,ebp
        add     rdi,rcx
        neg     rbp
.top_down:
        cmp     dword [r8+30],1
        je      convert8.compressed
.row:
        mov     [row_start],rsi
        mov     [row_dst],rdi
        mov     ecx,r12d
        movzx   eax,word [r8+28]
        cmp     eax,24
        je      convert24
        cmp     eax,8
        je      convert8
        cmp     eax,4
        je      convert4
        jmp     convert1
.next:
        mov     esi,[row_bytes]
        add     rsi,[row_start]
        mov     rdi,[row_dst]
        add     rdi,rbp
        dec     edx
        jnz     .row
.commit:
        mov     rsi,[pixels]
        mov     [pixels],r15
        mov     [width],r12d
        mov     [height],r13d
        movzx   eax,word [r8+28]
        mov     [depth],eax
        sub     r9,r8
        mov     [file_size],r9d
        mov     dword [left_col],0
        mov     dword [top_row],0
        call    free_block
        xor     eax,eax
        ret
.abort:
        mov     rsi,r15
        call    free_block
.invalid:
        lea     rax,[bad_file]
        ret

convert24:
        movzx   eax,word [rsi]
        movzx   r10d,byte [rsi+2]
        shl     r10d,16
        or      eax,r10d
        add     rsi,3
        stosd
        loop    convert24
        jmp     convert.next

macro putpixel
        cmp     eax,r14d
        jae     convert.abort
        mov     eax,[rbx+rax*4]
        and     eax,0xffffff
        stosd
end macro

convert8:
        xor     eax,eax
        lodsb
        putpixel
        loop    convert8
        jmp     convert.next
.compressed:
        ; BI_RLE8 skipped pixels, including deltas, use palette entry 0.
        mov     eax,[rbx]
        and     eax,0xffffff
        mov     ecx,r12d
        imul    ecx,r13d
        mov     r10,rdi
        mov     rdi,r15
        rep stosd
        xor     r11d,r11d
.packet:
        lea     rax,[rsi+2]
        cmp     rax,r9
        ja      convert.abort
        movzx   ecx,byte [rsi]
        movzx   eax,byte [rsi+1]
        add     rsi,2
        test    ecx,ecx
        jnz     .repeat
        cmp     eax,1
        je      convert.commit
        test    edx,edx
        jz      convert.abort
        test    eax,eax
        jz      .eol
        cmp     eax,2
        je      .delta
        mov     ecx,eax
        inc     eax
        and     eax,-2
        add     rax,rsi
        cmp     rax,r9
        ja      convert.abort
        lea     rdi,[r10+r11*4]
        add     r11d,ecx
        cmp     r11d,r12d
        ja      convert.abort
        mov     [row_start],rax
.literal:
        xor     eax,eax
        lodsb
        putpixel
        loop    .literal
        mov     rsi,[row_start]
        jmp     .packet
.repeat:
        test    edx,edx
        jz      convert.abort
        lea     rdi,[r10+r11*4]
        add     r11d,ecx
        cmp     r11d,r12d
        ja      convert.abort
        cmp     eax,r14d
        jae     convert.abort
        mov     eax,[rbx+rax*4]
        and     eax,0xffffff
        rep stosd
        jmp     .packet
.eol:
        xor     r11d,r11d
        add     r10,rbp
        dec     edx
        jmp     .packet
.delta:
        lea     rax,[rsi+2]
        cmp     rax,r9
        ja      convert.abort
        movzx   eax,byte [rsi]
        add     r11d,eax
        cmp     r11d,r12d
        ja      convert.abort
        movzx   eax,byte [rsi+1]
        sub     edx,eax
        jbe     convert.abort
        imul    rax,rbp
        add     r10,rax
        add     rsi,2
        jmp     .packet

convert4:
        movzx   eax,byte [rsi]
        inc     rsi
        shr     eax,4
        putpixel
        dec     ecx
        jz      convert.next
        movzx   eax,byte [rsi-1]
        and     eax,15
        putpixel
        loop    convert4
        jmp     convert.next

convert1:
        lodsb
        mov     r10b,al
        mov     r11d,8
.bit:
        xor     eax,eax
        add     r10b,r10b
        setc    al
        putpixel
        dec     ecx
        jz      convert.next
        dec     r11d
        jnz     .bit
        jmp     convert1
