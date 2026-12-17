; One zlib stream across IDAT chunks, with an uncompressed block per batch.
prepare_header:
        mov     eax, [shot_width]
        bswap   eax
        mov     dword [header_copy+16], eax
        mov     eax, [shot_height]
        bswap   eax
        mov     dword [header_copy+20], eax
        lea     rsi, [header_copy+12]
        mov     ecx, 17
        call    png_crc
        bswap   eax
        mov     dword [header_copy+29], eax
        ret

save_pixels:
        mov     dword [file_row], 0
        mov     dword [adler_a], 1
        mov     dword [adler_b], 0
.batch:
        mov     edi, [file_row]
        mov     ecx, [batch_rows]
        call    read_rows
        jne     .error
        lea     rdi, [encoded + 8]
        cmp     dword [file_row], 0
        jne     .block
        mov     ax, 0x0178
        stosw
.block:
        mov     ebx, [batch_count]
        mov     eax, [shot_width]
        lea     eax, [rax+rax*2+1]
        imul    eax, ebx
        mov     [batch_bytes], eax
        add     [file_row], ebx
        mov     eax, [shot_height]
        cmp     [file_row], eax
        sete    al
        stosb
        mov     eax, [batch_bytes]
        stosw
        not     ax
        stosw
        mov     r12, rdi
        lea     rsi, [pixels]
.row:
        xor     eax, eax
        stosb                           ; unfiltered row
        call    pack_row
        dec     ebx
        jnz     .row
        mov     rsi, r12
        mov     ecx, [batch_bytes]
        call    update_adler
        mov     eax, [shot_height]
        cmp     [file_row], eax
        jne     .chunk
        mov     eax, [adler_b]
        shl     eax, 16
        or      eax, [adler_a]
        bswap   eax
        stosd
.chunk:
        lea     rsi, [encoded]
        mov     rdx, rdi
        sub     rdx, rsi
        sub     edx, 8
        mov     eax, edx
        bswap   eax
        mov     [rsi], eax
        mov     dword [rsi + 4], 'IDAT'
        lea     rsi, [rsi + 4]
        lea     ecx, [rdx + 4]
        call    png_crc
        bswap   eax
        stosd
        lea     rsi, [encoded]
        add     edx, 12
        call    append
        test    eax, eax
        jnz     .out
        mov     eax, [shot_height]
        cmp     [file_row], eax
        jb      .batch
        lea     rsi, [image_end]
        mov     edx, 12
        jmp     append
.out:
        ret
.error:
        mov     eax, -9
        ret

update_adler:
        mov     r8d, [adler_a]
        mov     r9d, [adler_b]
.next:
        lodsb
        movzx   eax, al
        add     r8d, eax
        cmp     r8d, 65521
        jb      .b
        sub     r8d, 65521
.b:
        add     r9d, r8d
        cmp     r9d, 65521
        jb      .next_byte
        sub     r9d, 65521
.next_byte:
        dec     ecx
        jnz     .next
        mov     [adler_a], r8d
        mov     [adler_b], r9d
        ret

png_crc:
        mov     eax, -1
        lea     r8, [crc_table]
.next:
        movzx   r9d, byte [rsi]
        inc     rsi
        xor     r9b, al
        shr     eax, 8
        xor     eax, [r8 + r9 * 4]
        dec     ecx
        jnz     .next
        not     eax
        ret

image_header:
        db 137, 'PNG', 13, 10, 26, 10
        db 0, 0, 0, 13, 'IHDR'
        db 0, 0, 4, 0, 0, 0, 3, 0, 8, 2, 0, 0, 0
        db 0x35, 0xd8, 0x82, 0x5a
image_header_end:
image_end: db 0, 0, 0, 0, 'IEND', 0xae, 0x42, 0x60, 0x82

align 4
crc_table:
repeat 256
        crc = % - 1
        repeat 8
                if crc and 1
                        crc = (crc shr 1) xor 0xedb88320
                else
                        crc = crc shr 1
                end if
        end repeat
        dd crc
end repeat
