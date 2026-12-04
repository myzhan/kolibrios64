macro preserve_raster
        push rbp
        push rbx
        push r12
        push r13
        push r14
        push r15
end macro
macro return_raster
        pop r15
        pop r14
        pop r13
        pop r12
        pop rbx
        pop rbp
        ret
end macro
; EDI=fd, RSI=length, RDX=BGRX destination, ECX/R8D=bounded header dimensions.
decode_png:
        preserve_raster
        push    rdx
        push    rcx
        push    r8
        mov     edx,edi
        lea     rbp,[png_record]
        mov     rdi,rbp
        mov     ecx,IMAGE_RECORD_BYTES
        xor     eax,eax
        rep stosb
        mov     [rbp+image_fd],edx
        mov     [rbp+image_size],rsi
        mov     dword [rbp+image_png_matte],0xffffff
        call    png_reset
        pop     r8
        pop     rcx
        pop     rdi
        test    eax,eax
        jnz     .bad
        cmp     ecx,[rbp+image_width]
        jne     .bad
        cmp     r8d,[rbp+image_height]
        jne     .bad
        mov     esi,1
        call    png_decode_raster
        jmp     .out
.bad:   mov     eax,-1
.out:   return_raster
seek_image:
        mov     edi,[rbp+image_fd]
        xor     edx,edx
        mov     eax,SYS_SEEK
        syscall
        ret
; The C caller owns the staged output transaction.
encode_png:
        preserve_raster
        mov     [render_width],esi
        mov     [render_height],edx
        mov     r15,rdi
        call    export_png_header
        test    eax,eax
        jnz     .out
        xor     r13d,r13d
.row:
        mov     r12,r15
        call    export_png_row
        test    eax,eax
        jnz     .out
        mov     eax,[render_width]
        lea     r15,[r15+rax*4]
        inc     r13d
        cmp     r13d,[render_height]
        jb      .row
        lea     rsi,[save_png_end]
        mov     edx,12
        call    edit_append
.out:   return_raster
edit_append:
        mov     edi,7
        mov     eax,11
        syscall
        ret
include 'export-rgb-row.inc'
include '../kiv/export-png.inc'
include '../kiv/png.inc'
INFLATE_ZLIB = 1
include 'inflate.inc'
