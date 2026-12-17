; Preserve MiniUnz's method, encrypted marker, compressed/original
; ratio, DOS timestamp and CRC columns. Large numbers may widen a column.
list_archive:
        lea     rsi,[columns]
        call    print
        xor     r12d,r12d
.next:
        cmp     r12d,[entry_count]
        jae     success
        mov     eax,r12d
        call    member_at
        lea     rdi,[list_line]
        mov     eax,[rbp+member_size]
        mov     ecx,7
        call    padded_decimal
        mov     ax,'  '
        stosw
        lea     rsi,[stored]
        cmp     word [rbp+member_method],0
        je      .method
        lea     rsi,[unsupported]
        cmp     word [rbp+member_method],8
        jne     .method
        lea     rsi,[deflate]
        movzx   eax,word [rbp+member_flags]
        and     eax,6
        imul    eax,3
        add     rsi,rax
.method:
        mov     ecx,6
        rep     movsb
        mov     al,' '
        test    byte [rbp+member_flags],1
        jz      .plain
        mov     al,'*'
.plain:
        stosb
        mov     eax,[rbp+member_packed]
        mov     ecx,7
        call    padded_decimal
        mov     al,' '
        stosb
        xor     eax,eax
        mov     ecx,[rbp+member_size]
        test    ecx,ecx
        jz      .ratio
        mov     eax,[rbp+member_packed]
        imul    rax,rax,100
        xor     edx,edx
        div     rcx
.ratio:
        mov     ecx,3
        call    padded_decimal
        mov     ax,'% '
        stosw
        mov     ebx,[rbp+member_dos]
        mov     eax,ebx
        shr     eax,21
        and     eax,15
        call    two_digits
        mov     al,'-'
        stosb
        mov     eax,ebx
        shr     eax,16
        and     eax,31
        call    two_digits
        mov     al,'-'
        stosb
        mov     eax,ebx
        shr     eax,25
        add     eax,1980
        xor     edx,edx
        mov     ecx,100
        div     ecx
        mov     eax,edx
        call    two_digits
        mov     ax,'  '
        stosw
        movzx   eax,bx
        shr     eax,11
        call    two_digits
        mov     al,':'
        stosb
        mov     eax,ebx
        shr     eax,5
        and     eax,63
        call    two_digits
        mov     ax,'  '
        stosw
        mov     ebx,[rbp+member_crc]
        lea     rsi,[hex]
        mov     ecx,8
.crc:
        rol     ebx,4
        mov     eax,ebx
        and     eax,15
        mov     al,[rsi+rax]
        stosb
        loop    .crc
        mov     eax,'   '
        stosd
        lea     rsi,[list_line]
        call    print
        lea     rsi,[rbp+member_path]
        call    print_path
        lea     rsi,[newline]
        call    print
        inc     r12d
        jmp     .next

two_digits:
        xor     edx,edx
        mov     ecx,10
        div     ecx
        add     al,'0'
        stosb
        lea     eax,[rdx+'0']
        stosb
        ret

padded_decimal:
        push    rdi
        push    rcx
        lea     rdi,[size_text]
        call    format_decimal
        lea     rsi,[size_text]
        sub     rdi,rsi
        lea     rdx,[rdi-1]
        pop     rcx
        pop     rdi
        sub     ecx,edx
        jbe     .copy
        mov     al,' '
        rep     stosb
.copy:
        mov     ecx,edx
        rep     movsb
        ret

columns db ' Length  Method   Size  Ratio   Date    Time   CRC-32     Name',10,0
stored db 'Stored'
unsupported db 'Unkn. '
deflate db 'Defl:N','Defl:X','Defl:F','Defl:F'
hex db '0123456789abcdef'
