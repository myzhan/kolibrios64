; EAX = Unicode scalar, EDX = Set 1 code, RDI = field, R9D = byte limit.
; Keep the original navigation and ASCII handling, and use the same atomic
; replacement path as paste for multi-byte input.
line_unicode_key:
        cmp     eax,128
        jb      line_edit_key
        lea     rsi,[paste_buffer]
        call    encode_scalar
        test    ecx,ecx
        jnz     line_insert_bytes
        ret

include 'encode-scalar.inc'
