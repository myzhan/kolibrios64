; RSI/ECX is a media list from an HTML attribute or @media. CF clear
; when at least one query applies to the document viewport.
sheet_media_query:
        test    ecx,ecx
        jz      .all
        cmp     ecx,255
        ja      .reject
        push    rbx
        push    r12
        push    r13
        lea     rdi,[media_text]
.copy:
        lodsb
        cmp     al,32
        jbe     .space
        cmp     al,'A'
        jb      .put
        cmp     al,'Z'
        ja      .put
        or      al,32
        jmp     .put
.space:
        mov     al,32
.put:
        stosb
        loop    .copy
        xor     eax,eax
        stosq
        lea     r12,[media_text]
.list:
        mov     rsi,r12
.split:
        mov     al,[r12]
        test    al,al
        jz      .last
        inc     r12
        cmp     al,','
        jne     .split
        mov     byte [r12-1],0
        jmp     .one
.last:
        xor     r12d,r12d
.one:
        call    .spaces
        xor     r13d,r13d
        cmp     dword [rsi],'not '
        jne     .only
        add     rsi,4
        inc     r13d
        call    .spaces
.only:
        cmp     dword [rsi],'only'
        jne     .type
        cmp     byte [rsi+4],32
        jne     .type
        add     rsi,5
        call    .spaces
.type:
        cmp     byte [rsi],'('
        je      .feature
        cmp     dword [rsi],'scre'
        jne     .any
        cmp     word [rsi+4],'en'
        jne     .false
        add     rsi,6
        jmp     .and
.any:
        mov     eax,[rsi]
        and     eax,0xffffff
        cmp     eax,'all'
        jne     .false
        add     rsi,3
.and:
        call    .spaces
        cmp     byte [rsi],0
        je      .true
        mov     eax,[rsi]
        and     eax,0xffffff
        cmp     eax,'and'
        jne     .false
        add     rsi,3
        call    .spaces
.feature:
        cmp     byte [rsi],'('
        jne     .false
        inc     rsi
        call    .spaces
        mov     rbx,rsi
.name:
        mov     al,[rsi]
        cmp     al,'-'
        je      .advance
        cmp     al,'a'
        jb      .key
        cmp     al,'z'
        ja      .key
.advance:
        inc     rsi
        jmp     .name
.key:
        mov     rcx,rsi
        sub     rcx,rbx
        mov     rsi,rbx
        lea     rdi,[media_scheme]
        call    style_word_equals
        jne     .dimension
        add     rsi,rcx
        call    .spaces
        cmp     byte [rsi],':'
        jne     .false
        inc     rsi
        call    .spaces
        cmp     dword [rsi],'ligh'
        jne     .false
        cmp     byte [rsi+4],'t'
        jne     .false
        add     rsi,5
        jmp     .close
.dimension:
        ; Acceptable viewport comparisons are a bit mask: < 1, = 2, > 4.
        xor     r11d,r11d
        cmp     dword [rsi],'min-'
        jne     .max
        mov     r11d,6
        jmp     .prefix
.max:
        cmp     dword [rsi],'max-'
        jne     .axis
        mov     r11d,3
.prefix:
        add     rsi,4
        sub     ecx,4
.axis:
        mov     r10d,RIGHT_X
        lea     rdi,[attr_width]
        call    style_word_equals
        je      .operator
        mov     r10d,VIEW_HEIGHT
        lea     rdi,[attr_height]
        call    style_word_equals
        jne     .false
.operator:
        add     rsi,rcx
        call    .spaces
        lodsb
        cmp     al,':'
        je      .colon
        test    r11d,r11d
        jnz     .false
        cmp     al,'='
        je      .equal
        mov     r11d,1
        cmp     al,'<'
        je      .inclusive
        cmp     al,'>'
        jne     .false
        mov     r11d,4
.inclusive:
        cmp     byte [rsi],'='
        jne     .value
        inc     rsi
        or      r11d,2
        jmp     .value
.colon:
        test    r11d,r11d
        jnz     .value
.equal:
        mov     r11d,2
.value:
        call    .spaces
        mov     rbx,rsi
        xor     edx,edx
.digits:
        movzx   eax,byte [rsi]
        sub     eax,'0'
        cmp     eax,9
        ja      .units
        imul    edx,10
        add     edx,eax
        cmp     edx,65535
        ja      .false
        inc     rsi
        jmp     .digits
.units:
        cmp     rsi,rbx
        je      .false
        ; The C-- browser uses the integer part, with 16 pixels per em.
        cmp     byte [rsi],'.'
        jne     .suffix
.fraction:
        inc     rsi
        movzx   eax,byte [rsi]
        sub     eax,'0'
        cmp     eax,9
        jbe     .fraction
.suffix:
        cmp     word [rsi],'px'
        je      .px
        cmp     byte [rsi],'r'
        jne     .em
        inc     rsi
        cmp     word [rsi],'em'
        jne     .false
.em:
        cmp     word [rsi],'em'
        jne     .compare
        shl     edx,4
.px:
        add     rsi,2
.compare:
        mov     eax,1
        cmp     r10d,edx
        jb      .test
        mov     eax,2
        je      .test
        mov     eax,4
.test:
        test    eax,r11d
        jz      .false
.close:
        call    .spaces
        cmp     byte [rsi],')'
        jne     .false
        inc     rsi
        jmp     .and
.false:
        test    r13d,r13d
        jnz     .yes
        jmp     .next
.true:
        test    r13d,r13d
        jz      .yes
.next:
        test    r12,r12
        jnz     .list
        stc
        jmp     .done
.yes:
        clc
.done:
        pop     r13
        pop     r12
        pop     rbx
        ret
.spaces:
        cmp     byte [rsi],32
        jne     .return
        inc     rsi
        jmp     .spaces
.return:
        ret
.all:
        clc
        ret
.reject:
        stc
        ret
media_scheme db 'prefers-color-scheme',0
