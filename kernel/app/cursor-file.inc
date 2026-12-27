; 37.4, adapted from kernel/trunk/video/cursors.inc. Snapshot the input
; before inspecting offsets. Never publish a handle until decoding ends.
; RBX free cursor slot, R12 frame, R14 user pointer, R15 file/memory.
assert CURSOR_FILE_MAX+1 <= WINDOW_CURSOR_MAX*WINDOW_CURSOR_MAX*4
app_cursor_file:
        app_enter
        cld
        mov     r13,[r12+CPU_FRAME_R10]
        mov     rcx,r14
        test    r15,r15
        jz      .path
        cmp     r13,CURSOR_LENGTH_FROM_CUR
        jne     .memory
        ; 37.4 supplies no byte count. Read the header, then the bounded
        ; directory to determine the end of the selected 32x32 resource.
        ; Decode below revalidates the final snapshot independently.
        mov     r13d,6
        call    .fetch
        test    eax,eax
        jnz     .out
        cmp     dword [app_cursor_staging],00020000h
        jne     .invalid
        movzx   r13d,word [app_cursor_staging+4]
        test    r13d,r13d
        jz      .invalid
        shl     r13d,4
        add     r13d,6
        cmp     r13d,CURSOR_FILE_MAX
        ja      .invalid
        call    .fetch
        test    eax,eax
        jnz     .out
        lea     rsi,[app_cursor_staging+6]
        lea     rdi,[app_cursor_staging+r13]
.search:
        cmp     word [rsi],2020h
        je      .extent
        add     rsi,16
        cmp     rsi,rdi
        jb      .search
        jmp     .invalid
.extent:
        mov     eax,[rsi+12]
        cmp     rax,r13
        jb      .invalid
        mov     r13d,[rsi+8]
        add     r13,rax                ; no dword wrap of offset + length
.memory:
        cmp     r13,CURSOR_FILE_MAX
        ja      .invalid
        cmp     r13,22
        jb      .invalid
        call    .fetch
        test    eax,eax
        jnz     .out
        jmp     .decode
.fetch:
        sub     rsp,40
        mov     rcx,r14
        mov     rdx,r13
        xor     r8d,r8d
        call    app_check_range
        test    eax,eax
        jnz     .fetched
        mov     rcx,r14
        lea     rdx,[app_cursor_staging]
        mov     r8,r13
        call    app_copy_from_user
.fetched:
        add     rsp,40
        ret
.path:
        cmp     r13,FILE_PATH_UTF8
        ja      .invalid
        mov     rdx,r13
        call    fsys_expand_input
        test    eax,eax
        jnz     .out
        lea     rcx,[fsys_path_buf]
        xor     edx,edx
        call    fs_open
        test    eax,eax
        jnz     .out
        mov     r14d,edx
        mov     ecx,edx
        lea     rdx,[app_cursor_staging]
        mov     r8d,CURSOR_FILE_MAX+1
        call    fs_read
        mov     r13d,edx
        mov     r15d,eax
        mov     ecx,r14d
        call    fs_close
        test    r15d,r15d
        cmovnz  eax,r15d
        test    eax,eax
        jnz     .out
        cmp     r13d,CURSOR_FILE_MAX
        ja      .invalid
        cmp     r13d,22
        jb      .invalid
.decode:
        lea     rsi,[app_cursor_staging]
        cmp     dword [rsi],00020000h
        jne     .invalid
        movzx   ecx,word [rsi+4]
        test    ecx,ecx
        jz      .invalid
        mov     edx,ecx
        shl     edx,4
        add     edx,6                  ; first safe image offset
        cmp     edx,r13d
        ja      .invalid
        lea     rdi,[rsi+6]
.entry:
        cmp     word [rdi],2020h
        je      .found
        add     rdi,16
        dec     ecx
        jnz     .entry
        jmp     .invalid
.found:
        mov     eax,[rdi+4]            ; X and Y hotspots, two words
        test    eax,not 001f001fh
        jnz     .invalid
        shl     rax,32
        or      rax,00200020h
        mov     [rbx+8],rax
        mov     eax,[rdi+12]
        cmp     eax,edx
        jb      .invalid
        sub     r13,rax
        jc      .invalid
        mov     edx,[rdi+8]
        cmp     rdx,r13
        ja      .invalid
        cmp     edx,40
        jb      .invalid
        add     rsi,rax
        mov     eax,[rsi]
        cmp     eax,40
        jb      .invalid
        sub     edx,eax
        jc      .invalid
        cmp     dword [rsi+4],32
        jne     .invalid
        cmp     dword [rsi+8],64       ; bottom-up XOR and AND planes
        jne     .invalid
        cmp     word [rsi+12],1
        jne     .invalid
        cmp     dword [rsi+16],0       ; BI_RGB
        jne     .invalid
        lea     r8,[rsi+rax]           ; palette
        movzx   r11d,word [rsi+14]
        mov     r13d,[rsi+32]          ; biClrUsed, 0 means default
        cmp     r11d,24
        je      .planes
        cmp     r11d,32
        je      .planes
        cmp     r11d,1
        je      .indexed
        cmp     r11d,4
        je      .indexed
        cmp     r11d,8
        jne     .invalid
.indexed:
        mov     ecx,r11d
        mov     eax,1
        shl     eax,cl
        test    r13d,r13d
        cmovz   r13d,eax
        cmp     r13d,eax
        ja      .invalid
.planes:
        ; 32 pixels per row always yields DWORD-aligned XOR and AND.
        lea     rax,[r13*4]
        sub     rdx,rax
        jc      .invalid
        lea     r9,[r8+rax]
        imul    eax,r11d,128
        lea     ecx,[rax+128]
        cmp     rdx,rcx
        jb      .invalid
        lea     r10,[r9+rax]
        ; Old 32-bit DIBs leave the high byte at zero. In this case
        ; use the AND mask alone, as for traditional 24-bit cursors.
        xor     r15d,r15d
        cmp     r11d,32
        jne     .begin
        mov     ecx,1024
.alpha:
        or      r15b,[r9+rcx*4-1]
        loop    .alpha
.begin:
        lea     rdi,[rbx+16+31*128]
        xor     esi,esi
.pixel:
        mov     ecx,esi
        shr     ecx,3
        movzx   eax,byte [r10+rcx]
        mov     ecx,esi
        and     ecx,7
        xor     ecx,7
        bt      eax,ecx
        jc      .clear
        cmp     r11d,24
        ja      .bgra
        je      .bgr
        cmp     r11d,4
        ja      .byte
        je      .nibble
        mov     eax,esi
        shr     eax,3
        movzx   eax,byte [r9+rax]
        shr     eax,cl
        and     eax,1
        jmp     .color
.nibble:
        mov     eax,esi
        shr     eax,1
        movzx   eax,byte [r9+rax]
        test    esi,1
        jnz     .low
        shr     eax,4
.low:
        and     eax,15
        jmp     .color
.byte:
        movzx   eax,byte [r9+rsi]
.color:
        cmp     eax,r13d
        jae     .invalid
        mov     eax,[r8+rax*4]
        jmp     .opaque
.bgr:
        lea     rax,[rsi*3]
        mov     eax,[r9+rax]           ; next byte is in bounds (AND follows)
        jmp     .opaque
.bgra:
        mov     eax,[r9+rsi*4]
        test    r15b,r15b
        jnz     .store
.opaque:
        or      eax,0ff000000h
        jmp     .store
.clear:
        xor     eax,eax
.store:
        stosd
        inc     esi
        test    esi,31
        jnz     .pixel
        sub     rdi,256
        cmp     esi,1024
        jb      .pixel
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
.out:
        app_leave
        ret
