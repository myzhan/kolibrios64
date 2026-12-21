; Named handlers follow the quick choices. Keep only "$section" and
; the icon in each record. Resolve exec from the same snapshot at launch.
association_catalog:
        push    rbx
        push    r12
        push    r13
        push    r14
        push    r15
        mov     dword [assoc_named],0
        cmp     byte [assoc_ext],0
        jne     .loaded
        call    association_load        ; extensionless files skipped lookup
.loaded:
        movsxd  r13,[assoc_ini_size]
        test    r13,r13
        jle     .out
        lea     r12,[assoc_ini]
        add     r13,r12
        lea     r14,[assoc_records]
        lea     r15,[assoc_order]
.next:
        cmp     dword [assoc_named],ASSOC_NAMED_MAX
        jae     .out
        mov     rdi,r12
        mov     rcx,r13
        sub     rcx,r12
        call    ini_next_section
        jc      .out
        mov     r12,rdx
        cmp     ecx,ASSOC_NAME_BYTES-2
        ja      .next
        mov     byte [r14],'$'
        lea     rdi,[r14+1]
.copy:
        lodsb
        cmp     al,32
        jb      .next
        stosb
        loop    .copy
        mov     byte [rdi],0
        lea     rsi,[r14+1]
        lea     rdi,[assoc_root]
        call    association_equal
        je      .next
        mov     rsi,r14
        call    association_named_program
        test    rax,rax
        jz      .next
        mov     rdi,rax
        lea     rsi,[initial_stat]
        mov     eax,8                   ; SYS_STAT
        syscall
        test    eax,eax
        jnz     .next
        test    byte [initial_stat+8],DIR_ATTR
        jnz     .next
        lea     rsi,[r14+1]
        lea     rdx,[assoc_icon_key]
        call    association_value
        jc      .default
        lea     rsi,[assoc_ref]
        xor     edx,edx
.digit:
        lodsb
        test    al,al
        jz      .icon
        sub     al,'0'
        cmp     al,9
        ja      .default
        movzx   eax,al
        imul    edx,edx,10
        add     edx,eax
        cmp     edx,131
        jb      .digit
.default:
        xor     edx,edx
.icon:
        mov     [r14+ASSOC_NAME_BYTES],edx
        xor     ebx,ebx
.find:
        cmp     ebx,[assoc_named]
        jae     .insert
        mov     rdi,[r15+rbx*8]
        mov     rsi,r14
.compare:
        lodsb
        mov     dl,[rdi]
        inc     rdi
        cmp     al,'A'
        jb      .right
        cmp     al,'Z'
        ja      .right
        or      al,32
.right:
        cmp     dl,'A'
        jb      .order
        cmp     dl,'Z'
        ja      .order
        or      dl,32
.order:
        cmp     al,dl
        jb      .insert
        ja      .advance
        test    al,al
        jnz     .compare
        jmp     .next                   ; duplicate section name
.advance:
        inc     ebx
        jmp     .find
.insert:
        mov     ecx,[assoc_named]
.shift:
        cmp     ecx,ebx
        jbe     .store
        mov     rax,[r15+rcx*8-8]
        mov     [r15+rcx*8],rax
        dec     ecx
        jmp     .shift
.store:
        mov     [r15+rbx*8],r14
        inc     dword [assoc_named]
        add     r14,ASSOC_NAMED_BYTES
        jmp     .next
.out:
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        ret

association_named_program:
        inc     rsi
        lea     rdx,[assoc_exec]
        call    association_value
        jc      .missing
        lea     rsi,[assoc_ref]
        jmp     association_program
.missing:
        xor     eax,eax
        ret

; EAX = absolute row. Return the path or "$section" in RAX.
association_row:
        cmp     eax,[assoc_count]
        jae     .named
        imul    eax,eax,ASSOC_PATH_BYTES
        lea     rdx,[assoc_entries]
        add     rax,rdx
        ret
.named:
        sub     eax,[assoc_count]
        lea     rdx,[assoc_order]
        mov     rax,[rdx+rax*8]
        ret

assoc_icon_key db 'icon',0

; Downsample the original icon strip at assembly time. Retain the
; alpha byte for drawing on either the selected or normal background.
virtual at 0
assoc_source:: file '../../kernel/desktop/assets/dock-icons.bgra'
        assert $ = 131*4096
end virtual
assoc_icons:
        repeat 131*16*16
                load pixel:dword from assoc_source:((%-1) shr 4)*256+((%-1) and 15)*8
                dd pixel
        end repeat

; RSI = client Y, RCX = named record. Preserve both inputs.
association_draw_icon:
        push    rsi
        mov     eax,[rcx+ASSOC_NAME_BYTES]
        shl     eax,10
        lea     r8,[assoc_icons]
        add     r8,rax
        imul    esi,STRIDE
        lea     rdi,[frame+24*4]
        add     rdi,rsi
        mov     edx,16
.row:
        mov     r9d,16
.pixel:
        mov     eax,[r8]
        cmp     eax,0x80000000
        jb      .transparent
        and     eax,0xffffff
        mov     [rdi],eax
.transparent:
        add     r8,4
        add     rdi,4
        dec     r9d
        jnz     .pixel
        add     rdi,STRIDE-64
        dec     edx
        jnz     .row
        pop     rsi
        ret
