; EAX = Unicode scalar, EDX = Set 1 code, RDI = field, R9D = byte limit.
; Keep the original navigation and ASCII handling, and use the same atomic
; replacement path as paste for multi-byte input.
webview_edit_key:
        cmp     eax,128
        jb      line_edit_key
        cmp     eax,0x10ffff
        ja      .done
        lea     ecx,[rax-0xd800]
        cmp     ecx,0x800
        jb      .done
        mov     ecx,2
        mov     edx,0xc0
        cmp     eax,0x800
        jb      .encode
        mov     ecx,3
        mov     edx,0xe0
        cmp     eax,0x10000
        jb      .encode
        inc     ecx
        mov     edx,0xf0
.encode:
        mov     r10d,ecx
        lea     rsi,[paste_buffer]
.more:
        mov     r8d,eax
        and     r8d,63
        or      r8d,128
        dec     ecx
        mov     [rsi+rcx],r8b
        shr     eax,6
        cmp     ecx,1
        ja      .more
        or      eax,edx
        mov     [rsi],al
        mov     ecx,r10d
        jmp     line_insert_bytes
.done:
        ret

; RDI + ECX points at a UTF-8 scalar. R8D requests one mask per scalar.
; E3 80 80 through E9 BF BF cover exactly the CJK16 font range.
field_width:
        mov     eax,1
        test    r8d,r8d
        jnz     .out
        cmp     byte [rdi+rcx],0xe3
        jb      .out
        cmp     byte [rdi+rcx],0xe9
        ja      .out
        mov     al,[rdi+rcx+1]
        and     al,0xc0
        cmp     al,0x80
        jne     .single
        mov     al,[rdi+rcx+2]
        and     al,0xc0
        cmp     al,0x80
        jne     .single
        mov     eax,2
        ret
.single:
        mov     eax,1
.out:
        ret

; Walk from byte cursor ECX towards the start, within EDX cells.
; Return first visible byte ECX and caret column EDX.
field_window:
        mov     r9d,edx
        xor     edx,edx
.next:
        test    ecx,ecx
        jz      .done
        mov     r10d,ecx
        call    line_previous
        call    field_width
        sub     r9d,eax
        jb      .overflow
        add     edx,eax
        jmp     .next
.overflow:
        mov     ecx,r10d
.done:
        ret

; RDI = string, ECX = visible byte offset, EDX = pixel from the left edge.
; Choose the closer boundary, including within the second half of a wide cell.
field_seek:
        cmp     byte [rdi+rcx],0
        je      .done
        call    field_width
        shl     eax,2
        cmp     edx,eax
        jl      .done
        sub     edx,eax
        sub     edx,eax
        call    line_next
        test    edx,edx
        jg      field_seek
.done:
        ret

; RSI = source, ECX = cell limit. Keep complete UTF-8 scalars only.
copy_address_cells:
        xor     r8d,r8d
copy_field_cells:
        mov     rdi,rsi
        lea     rsi,[address_view]
        mov     r9d,ecx
        xor     ecx,ecx
.next:
        test    r9d,r9d
        jz      .done
        cmp     byte [rdi+rcx],0
        je      .done
        call    field_width
        cmp     r9d,eax
        jb      .done
        sub     r9d,eax
        mov     edx,ecx
        call    line_next
        test    r8d,r8d
        jnz     .mask
        mov     eax,ecx
        sub     eax,edx
        cmp     eax,4
        ja      .done
.copy:
        mov     al,[rdi+rdx]
        mov     [rsi],al
        inc     rsi
        inc     edx
        cmp     edx,ecx
        jb      .copy
        jmp     .next
.mask:
        mov     byte [rsi],'*'
        inc     rsi
        jmp     .next
.done:
        mov     byte [rsi],0
        ret
