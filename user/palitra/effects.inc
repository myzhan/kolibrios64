; Original save_eskin_ini records a command for ESkin. Older K64 volumes
; use the cached tile alone and must clear a previous KIV launch instead.
effect_codes db 'HBCS'
palette_path db '/sys/media/palitra',0
save_recipe:
        lea     rdi,[bg_original_ini]
        lea     rsi,[bg_ini]
        mov     edx,SETUP_INI_CAP
        call    load_bounded
        cmp     rax,-3
        je      .legacy
        test    rax,rax
        js      .done
        mov     ecx,eax
        lea     r8,[palette_path]
        lea     rdx,[bg_program]
        call    .store
        test    eax,eax
        js      .done
        mov     ebx,eax
        mov     byte [recipe+1],' '
        mov     eax,[colors]
        lea     rdi,[recipe+9]
        call    write_hex
        mov     byte [recipe+10],' '
        mov     eax,[colors+4]
        lea     rdi,[recipe+18]
        call    write_hex
        mov     byte [recipe+19],0
        mov     ecx,ebx
        lea     r8,[recipe]
        lea     rdx,[bg_param]
        call    .store
        test    eax,eax
        js      .done
        mov     r10d,eax
        lea     rsi,[bg_original_ini]
        lea     rdx,[bg_ini]
        mov     edi,MUTATE_WRITE_FILE
        mov     eax,11
        syscall
.done:
        ret
.store:
        lea     rdi,[bg_ini]
        lea     rsi,[bg_style]
        mov     r9d,SETUP_INI_CAP
        jmp     ini_store
.legacy:
        xor     r8d,r8d
        jmp     save_bg_settings

; Create the original Palitra tiles and publish one complete backdrop.
apply_effect:
        lea     rdi, [tile]
        cmp     eax, EFFECT_GRADIENT
        je      .gradient
        cmp     eax, EFFECT_CHECKERS
        je      .checkers
        cmp     eax, EFFECT_NOISY
        je      .noise
        call    make_silk
        jmp     .full_tile
.gradient:
        mov     eax, [colors]
        mov     edx, [colors + 4]
        mov     [rdi], eax
        mov     [rdi + 4], edx
        mov     [rdi + 8], edx
        mov     [rdi + 12], eax
        mov     edx, 2 or (2 shl 16)
        mov     r10d, BACKGROUND_GRADIENT
        jmp     .set
.checkers:
        mov     r8d, [colors]
        mov     r9d, [colors + 4]
        xor     esi, esi
.check_y:
        xor     ecx, ecx
.check_x:
        mov     eax, ecx
        xor     eax, esi
        test    eax, 8
        mov     eax, r8d
        cmovnz  eax, r9d
        stosd
        inc     ecx
        cmp     ecx, 16
        jb      .check_x
        inc     esi
        cmp     esi, 16
        jb      .check_y
        mov     edx, 16 or (16 shl 16)
        jmp     .tile
.noise:
        call    make_noise
.full_tile:
        mov     edx, 256 or (256 shl 16)
.tile:
        mov     r10d, BACKGROUND_TILE
.set:
        or      r10d, BACKGROUND_PERSIST
        lea     rsi, [tile]
        mov     edi, SYSTEM_BACKGROUND
        mov     eax, SYS_SYSTEM
        syscall
        ret

make_noise:
        rdtsc
        xor     eax, edx
        or      eax, 1
        mov     r8d, eax
        mov     ebx, [colors]
        mov     r11d, 256 * 256
.pixel:
        mov     eax, r8d
        shl     eax, 13
        xor     r8d, eax
        mov     eax, r8d
        shr     eax, 17
        xor     r8d, eax
        mov     eax, r8d
        shl     eax, 5
        xor     r8d, eax
        mov     eax, r8d
        and     eax, 15
        sub     eax, 7
        mov     ecx, eax
        mov     eax, ebx
        add     al, cl
        ror     eax, 8
        add     al, cl
        ror     eax, 8
        add     al, cl
        rol     eax, 16
        stosd
        dec     r11d
        jnz     .pixel
        ret

make_silk:
        xor     r13d, r13d
.row:
        xor     r12d, r12d
.pixel:
        lea     ecx, [r12 + r13]
        and     ecx, 255
        test    ecx, 128
        jz      .rising
        xor     ecx, 127
.rising:
        mov     edx, r12d
        sub     edx, r13d
        and     edx, 255
        test    edx, 128
        jz      .falling
        xor     edx, 127
.falling:
        add     ecx, edx
        mov     eax, [colors]
        mov     edx, [colors + 4]
        call    silk_bgr
        stosd
        inc     r12d
        cmp     r12d, 256
        jb      .pixel
        inc     r13d
        cmp     r13d, 256
        jb      .row
        ret

; EAX/EDX are the colors and ECX is the second color weight in 1/256 units.
silk_bgr:
        mov     r11d, 256
        sub     r11d, ecx
        mov     r8d, eax
        mov     r9d, edx
        and     eax, 0xff00ff
        and     edx, 0xff00ff
        imul    eax, r11d
        imul    edx, ecx
        add     eax, edx
        and     eax, 0xff00ff00
        and     r8d, 0xff00
        and     r9d, 0xff00
        imul    r8d, r11d
        imul    r9d, ecx
        add     r8d, r9d
        and     r8d, 0xff0000
        or      eax, r8d
        shr     eax, 8
        ret
