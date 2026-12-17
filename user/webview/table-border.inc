; Four handlers per side, starting with the all-sides declarations.
; R10 points into this dispatch table, with an eight-byte entry per key.
border_properties:
        dd key_border-border_properties,css_table_border-border_properties
        dd key_border_width-border_properties,css_table_border-border_properties
        dd key_border_color-border_properties,css_table_border-border_properties
        dd key_border_style-border_properties,css_table_border-border_properties
        dd key_border_top-border_properties,css_table_border-border_properties
        dd key_border_top_width-border_properties,css_table_border-border_properties
        dd key_border_top_color-border_properties,css_table_border-border_properties
        dd key_border_top_style-border_properties,css_table_border-border_properties
        dd key_border_right-border_properties,css_table_border-border_properties
        dd key_border_right_width-border_properties,css_table_border-border_properties
        dd key_border_right_color-border_properties,css_table_border-border_properties
        dd key_border_right_style-border_properties,css_table_border-border_properties
        dd key_border_bottom-border_properties,css_table_border-border_properties
        dd key_border_bottom_width-border_properties,css_table_border-border_properties
        dd key_border_bottom_color-border_properties,css_table_border-border_properties
        dd key_border_bottom_style-border_properties,css_table_border-border_properties
        dd key_border_left-border_properties,css_table_border-border_properties
        dd key_border_left_width-border_properties,css_table_border-border_properties
        dd key_border_left_color-border_properties,css_table_border-border_properties
        dd key_border_left_style-border_properties,css_table_border-border_properties
        dd 0
key_border db 'border',0
key_border_width db 'border-width',0
key_border_color db 'border-color',0
key_border_style db 'border-style',0
key_border_top db 'border-top',0
key_border_top_width db 'border-top-width',0
key_border_top_color db 'border-top-color',0
key_border_top_style db 'border-top-style',0
key_border_right db 'border-right',0
key_border_right_width db 'border-right-width',0
key_border_right_color db 'border-right-color',0
key_border_right_style db 'border-right-style',0
key_border_bottom db 'border-bottom',0
key_border_bottom_width db 'border-bottom-width',0
key_border_bottom_color db 'border-bottom-color',0
key_border_bottom_style db 'border-bottom-style',0
key_border_left db 'border-left',0
key_border_left_width db 'border-left-width',0
key_border_left_color db 'border-left-color',0
key_border_left_style db 'border-left-style',0

; EAX default thickness, EDX default colour. Keep the border cascade
; independent of text style and resolve it before laying out the content.
table_read_edges:
        imul    eax,0x01010101
        mov     [table_edges],eax
        lea     rdi,[table_inks]
        mov     eax,edx
        mov     ecx,4
        rep     stosd
        lea     rax,[border_properties]
        jmp     apply_style_properties

; EAX left, EDX right. Trim horizontal borders to leave a readable cell.
; RDI optional paint record. Return the inner horizontal bounds.
table_inset_edges:
        mov     ecx,edx
        sub     ecx,eax
        sub     ecx,TABLE_MIN_CELL
        jnc     .left
        xor     ecx,ecx
.left:
        movzx   esi,byte [table_edges+3]
        cmp     esi,ecx
        cmova   esi,ecx
        mov     byte [table_edges+3],sil
        add     eax,esi
        sub     ecx,esi
        movzx   esi,byte [table_edges+1]
        cmp     esi,ecx
        cmova   esi,ecx
        mov     byte [table_edges+1],sil
        sub     edx,esi
        test    rdi,rdi
        jz      .done
        mov     ecx,[table_edges]
        mov     [rdi+tb_border],ecx
        mov     rcx,qword [table_inks]
        mov     qword [rdi+tb_ink],rcx
        mov     rcx,qword [table_inks+8]
        mov     qword [rdi+tb_ink+8],rcx
.done:
        ret

css_table_border:
        push    r12
        push    r13
        push    r14
        push    r15
        sub     rsp,32
        mov     r14,r10
        sub     r14,rbx
        shr     r14d,3
        mov     r12,rsi
        lea     r13,[rsi+rcx]
        xor     r15d,r15d
        mov     qword [rsp+16],-1       ; shorthand width, colour
        mov     dword [rsp+24],0        ; 1 styled, 2 suppressed
.token:
        cmp     r12,r13
        jae     .commit
        cmp     byte [r12],32
        ja      .word
        inc     r12
        jmp     .token
.word:
        cmp     r15d,4
        jae     .out
        mov     rsi,r12
        xor     edx,edx
.scan:
        cmp     byte [r12],'('
        jne     .close
        inc     edx
.close:
        cmp     byte [r12],')'
        jne     .step
        dec     edx
.step:
        inc     r12
        cmp     r12,r13
        jae     .parse
        test    edx,edx
        jnz     .scan
        cmp     byte [r12],32
        ja      .scan
.parse:
        mov     rcx,r12
        sub     rcx,rsi
        mov     eax,r14d
        and     eax,3
        jz      .short
        cmp     eax,1
        je      .width
        cmp     eax,2
        je      .color
        call    border_style_token
        jc      .out
        jmp     .store
.width:
        call    border_width_token
        jc      .out
        jmp     .store
.color:
        call    read_color
        jc      .out
.store:
        mov     [rsp+r15*4],eax
        inc     r15d
        jmp     .token
.short:
        inc     r15d
        call    border_style_token
        jc      .length
        or      dword [rsp+24],1
        test    eax,eax
        jnz     .token
        or      dword [rsp+24],2
        jmp     .token
.length:
        call    border_width_token
        jc      .ink
        mov     [rsp+16],eax
        jmp     .token
.ink:
        call    read_color
        jc      .out
        mov     [rsp+20],eax
        jmp     .token
.commit:
        test    r15d,r15d
        jz      .out
        mov     eax,r14d
        and     eax,3
        jnz     .expand
        test    byte [rsp+24],2
        jz      .styled
        mov     dword [rsp+16],0
.styled:
        cmp     dword [rsp+16],-1
        jne     .sides
        test    byte [rsp+24],1
        jz      .sides
        mov     dword [rsp+16],1
        jmp     .sides
.expand:
        cmp     r14d,4
        jb      .all
        cmp     r15d,1
        jne     .out
.all:
        cmp     r15d,4
        je      .sides
        mov     eax,[rsp]
        cmp     r15d,1
        jne     .vertical
        mov     [rsp+4],eax
.vertical:
        cmp     r15d,3
        je      .horizontal
        mov     [rsp+8],eax
.horizontal:
        mov     eax,[rsp+4]
        mov     [rsp+12],eax
.sides:
        mov     edx,r14d
        shr     edx,2
        and     r14d,3
        lea     rdi,[table_edges]
        lea     rsi,[table_inks]
        xor     ecx,ecx
.side:
        test    edx,edx
        jz      .apply
        lea     eax,[rcx+1]
        cmp     eax,edx
        jne     .next
.apply:
        mov     eax,[rsp+rcx*4]
        cmp     r14d,2
        je      .set_color
        cmp     r14d,1
        je      .set_width
        cmp     r14d,3
        jne     .pair
        ; A reset such as border-width:0; border-style:solid stays off.
        test    eax,eax
        jnz     .next
.set_width:
        mov     [rdi+rcx],al
        jmp     .next
.pair:
        mov     eax,[rsp+16]
        cmp     eax,-1
        je      .check_color
        mov     [rdi+rcx],al
.check_color:
        mov     eax,[rsp+20]
        cmp     eax,-1
        je      .next
.set_color:
        mov     [rsi+rcx*4],eax
.next:
        inc     ecx
        cmp     ecx,4
        jb      .side
.out:
        add     rsp,32
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        ret

border_width_token:
        push    rsi
        push    rcx
        cmp     ecx,2
        jb      .number
        mov     ax,[rsi+rcx-2]
        or      ax,0x2020
        cmp     ax,'px'
        jne     .number
        sub     ecx,2
.number:
        call    decimal_attr
        pop     rcx
        pop     rsi
        test    eax,eax
        js      .bad
        mov     edx,8
        cmp     eax,edx
        cmova   eax,edx
        clc
        ret
.bad:
        stc
        ret

border_style_token:
        lea     rdi,[border_styles]
.next:
        call    style_word_equals
        je      .found
.skip:
        cmp     byte [rdi],0
        lea     rdi,[rdi+1]
        jne     .skip
        cmp     byte [rdi],0
        jne     .next
        stc
        ret
.found:
        lea     rax,[border_visible_styles]
        cmp     rdi,rax
        setae   al
        movzx   eax,al
        clc
        ret
border_styles db 'none',0,'hidden',0
border_visible_styles db 'solid',0,'dashed',0,'dotted',0,'double',0,'groove',0,'ridge',0,'inset',0,'outset',0,0
