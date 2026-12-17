; One stream containing both types of operands. Build temporary files
; with different method/size/footer fields, checking cleanup after each.
check_kpck:
        mov     r14b,'K'
        lea     r15,[kpck_cases]
.next:
        mov     edi,5
        lea     rsi,[kpck_path]
        mov     rdx,[r15]
        mov     r10d,[r15+8]
        call    mutate_ok
        mov     edi,PROCESS_LOAD_FILE
        lea     rsi,[kpck_path]
        mov     eax,0x34789
        movd    xmm0,eax
        call    process
        movd    ecx,xmm0
        cmp     ecx,0x34789
        jne     failure
        test    rax,rax
        js      .error
        cmp     dword [r15+12],0
        jl      failure
        cmp     rdx,8203
        jne     failure
        cmp     byte [rax+8202],'A'
        jne     failure
        mov     ecx,[r15+12]
        cmp     [rax+1],ecx
        jne     failure
        mov     ecx,[r15+16]
        cmp     [rax+7],ecx
        jne     failure
        mov     rsi,rax
        mov     edi,PROCESS_BLOCK_FREE
        call    process
        test    rax,rax
        jnz     failure
        jmp     .cleanup
.error:
        cmp     eax,[r15+12]
        jne     failure
        test    rdx,rdx
        jnz     failure
.cleanup:
        mov     edi,2
        lea     rsi,[kpck_path]
        call    mutate_ok
        call    own_private_kib
        cmp     rax,r13
        jne     failure
        add     r15,20
        lea     rax,[kpck_cases_end]
        cmp     r15,rax
        jb      .next
        ret

kpck_path db '/PROGRAMS/KPTEST.BIN',0
; Raw LZMA1 (lc=3, lp=0, pb=2), initial range word in KPCK order.
; Input = E8 FE 00 00 19 0F 85 FE 00 00 00 followed by 8192 'A's.
macro kpck_stream method, size, count
        db 'KPCK'
        dd size,method
        db 0x17,0x7c,0x3f,0x74,0x58,0x3f,0x29,0x2e,0x5c,0xe7,0xcd,0x74
        db 0xba,0x8f,0x95,0xae,0x33,0xe6,0x57,0xdc,0x8c,0xb7,0x04,0x5a
        db 0xa9,0xb9,0x0d,0x96,0xe7,0x98,0x0d,0x64,0x8f,0x00,0x78,0x89
        db 0x34,0xad,0xd7,0xcc,0xf0,0x96,0xf6,0x03,0xcd,0xe9,0xe0,0xe7
        db 0x2e,0xbf,0xff,0x57,0x76,0x00,0x00
        if method <> 1
                dd count
                db 0xfe
        end if
end macro
kpck_plain:    kpck_stream 1,8203,0
kpck_call:     kpck_stream 65,8203,1
kpck_branch:   kpck_stream 129,8203,2
kpck_bad_tag:  kpck_stream 129,8203,3
kpck_unknown:  kpck_stream 3,8203,1
kpck_huge:     kpck_stream 1,0xffffffff,0
kpck_cases:
        dq kpck_plain
        dd kpck_call-kpck_plain,0x190000fe,0xfe
        dq kpck_call
        dd kpck_branch-kpck_call,20,0xfe
        dq kpck_branch
        dd kpck_bad_tag-kpck_branch,20,-11
        dq kpck_bad_tag
        dd kpck_unknown-kpck_bad_tag,-9,0
        dq kpck_unknown
        dd kpck_huge-kpck_unknown,-6,0
        dq kpck_huge
        dd kpck_cases-kpck_huge,-2,0
        dq kpck_plain
        dd 16,-9,0
        dq kpck_plain
        dd 4,-9,0
kpck_cases_end:
