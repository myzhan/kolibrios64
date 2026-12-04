; Sort whole vertex pairs by y; x edges advance with FRACTION_BITS fractional bits.
macro order_vertices a,b
        mov     eax, [vertices + a*8 + 4]
        cmp     eax, [vertices + b*8 + 4]
        jle     @f
        mov     rax, qword [vertices + a*8]
        mov     rdx, qword [vertices + b*8]
        mov     qword [vertices + a*8], rdx
        mov     qword [vertices + b*8], rax
@@:
end macro

macro slope a,b,target
        mov     ecx, [vertices + b*8 + 4]
        sub     ecx, [vertices + a*8 + 4]
        xor     eax, eax
        test    ecx, ecx
        jz      @f
        mov     eax, [vertices + b*8]
        sub     eax, [vertices + a*8]
        shl     eax, FRACTION_BITS
        cdq
        idiv    ecx
@@:
        mov     [target], eax
end macro

fill_triangle:
        order_vertices 0,2
        order_vertices 1,2
        order_vertices 0,1
        slope   0,2,long_step
        slope   0,1,upper_step
        slope   1,2,lower_step
        lea     rsi, [frame]
        imul    eax, [vertices + 4], STRIDE
        add     rsi, rax
        mov     r8d, [vertices]
        shl     r8d, FRACTION_BITS
        mov     r9d, r8d
        mov     r10d, [upper_step]
        mov     r11d, [vertices + 12]
        sub     r11d, [vertices + 4]
        call    spans
        mov     r9d, [vertices + 8]
        shl     r9d, FRACTION_BITS
        mov     r10d, [lower_step]
        mov     r11d, [vertices + 20]
        sub     r11d, [vertices + 12]
spans:
        test    r11d, r11d
        jz      .done
.row:
        mov     eax, r8d
        mov     edx, r9d
        sar     eax, FRACTION_BITS
        sar     edx, FRACTION_BITS
        cmp     eax, edx
        jle     .ordered
        xchg    eax, edx
.ordered:
if defined CUBE_EDGES
        ; The cube's horizontal_line overlaps the previous column to prevent
        ; white pinholes between faces. Its backward spans extend one more pixel.
        cmp     r8d, r9d
        jle     .forward
        dec     eax
        dec     edx
.forward:
        dec     eax
        inc     edx
end if
        lea     rdi, [rsi + rax*4]
        mov     ecx, edx
        sub     ecx, eax
        mov     eax, [ink]
        rep stosd
        add     rsi, STRIDE
        add     r8d, [long_step]
        add     r9d, r10d
        dec     r11d
        jnz     .row
.done:
        ret
