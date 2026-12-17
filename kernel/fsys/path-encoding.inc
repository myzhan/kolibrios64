; Original 70/80 encoding values, native pointers and UTF-8 filesystem core.
include '../../user/common/file-path.inc'

; R12 is the validated SYS_MUTATE frame. The selector lives in the
; original RDI, separate from the media guard and from the BDFE output.
fsys_copy_mutation_path:
        mov     rdx,[r12+CPU_FRAME_RDI]
        shr     rdx,MUTATE_PATH_SHIFT
        jmp     fsys_expand_input
fsys_copy_path:
        xor     edx,edx
fsys_expand_input:
        sub     rsp,40
        call    fsys_copy_input
        test    eax,eax
        jnz     .decoded
        cmp     byte [fsys_path_buf],'/'
        je      .decoded
        cmp     byte [fsys_path_buf],0
        je      .decoded
        cmp     byte [fsys_path_buf+1],':'
        je      .decoded
        cmp     qword [app_thread_running],0
        je      .decoded
        call    fsys_join_cwd
.decoded:
        add     rsp,40
        test    eax,eax
        jnz     .done
        jmp     fsys_expand_system_dir
.done:
        ret

; Literal strings (e.g. a library symbol or stored symlink payload) must
; not lose a leading byte that happens to look like an encoding tag.
fsys_copy_mutation_literal:
        mov     rdx,[r12+CPU_FRAME_RDI]
        shr     rdx,MUTATE_PATH_SHIFT
        jnz     fsys_copy_input
fsys_copy_string:
        mov     edx,FILE_PATH_UTF8
        jmp     fsys_copy_input
fsys_copy_path_input:
        xor     edx,edx
fsys_copy_input:
        fsys_enter
        mov     r12,rcx
        lea     rdi,[fsys_path_buf]
        lea     r13,[rdi+FS_PATH_MAX-1]
        xor     ebx,ebx                 ; bytes left in current user frame
        xor     ebp,ebp                 ; pending slash before a marker
        xor     r15d,r15d               ; pending high surrogate
        cmp     edx,FILE_PATH_UTF16LE
        je      .wide
        cmp     edx,FILE_PATH_CP866
        je      .oem
        cmp     edx,FILE_PATH_UTF8
        je      .raw
        call    .byte
        jc      .fault
        cmp     al,'/'
        jne     .marker
        mov     ebp,1
        call    .byte
        jc      .fault
.marker:
        cmp     al,FILE_PATH_UTF16LE
        je      .wide
        cmp     al,FILE_PATH_CP866
        je      .oem
        cmp     al,FILE_PATH_UTF8
        je      .raw
        ; An untagged path keeps every byte, including repeated slashes.
        test    ebp,ebp
        jz      .raw_byte
        mov     byte [rdi],'/'
        inc     rdi
        xor     ebp,ebp
        jmp     .raw_byte
.raw:
        call    .byte
        jc      .fault
.raw_byte:
        call    .slash
        test    al,al
        jz      .finish
        cmp     rdi,r13
        jae     .invalid
        stosb
        jmp     .raw
.oem:
        call    .byte
        jc      .fault
        cmp     eax,128
        jb      .oem_emit
        lea     rcx,[fs_label_cp866]
        movzx   eax,word [rcx+rax*2-256]
.oem_emit:
        call    .slash
        test    eax,eax
        jz      .finish
        call    fs_utf8_emit
        jc      .invalid
        jmp     .oem
.wide:
        call    .byte
        jc      .fault
        mov     r14d,eax
        call    .byte
        jc      .fault
        shl     eax,8
        or      eax,r14d
        test    r15d,r15d
        jnz     .low
        lea     edx,[rax-0xd800]
        cmp     edx,0x800
        jae     .wide_emit
        cmp     edx,0x400
        jae     .invalid
        shl     edx,10
        lea     r15d,[rdx+0x10000]
        jmp     .wide
.low:
        sub     eax,0xdc00
        cmp     eax,0x400
        jae     .invalid
        add     eax,r15d
        xor     r15d,r15d
.wide_emit:
        call    .slash
        test    eax,eax
        jz      .finish
        call    fs_utf8_emit
        jc      .invalid
        jmp     .wide
.finish:
        mov     byte [rdi],0
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FSYS_EINVAL
        jmp     .out
.fault:
        mov     eax,FSYS_EFAULT
.out:
        fsys_leave
        ret

; "/<tag>name" and "/<tag>/name" both describe "/name". Compare
; the full scalar: a UTF-16 unit ending in 2F is not necessarily '/'.
.slash:
        test    ebp,ebp
        jz      .return
        xor     ebp,ebp
        cmp     eax,'/'
        je      .return
        mov     byte [rdi],'/'
        inc     rdi
.return:
        ret

; Read through the identity map only as far as this validated 4 KiB leaf.
; A UTF-16 code unit, surrogate pair or terminator can straddle two pages.
.byte:
        test    ebx,ebx
        jnz     .mapped
        mov     rcx,r12
        lea     rdx,[fsys_resolve_rec]
        sub     rsp,40
        call    app_block_resolve
        add     rsp,40
        test    eax,eax
        jnz     .unmapped
        cmp     qword [fsys_resolve_rec+8],4096
        jne     .unmapped
        cmp     qword [fsys_resolve_rec+24],1
        jne     .unmapped
        mov     rsi,[fsys_resolve_rec+48]
        mov     ebx,r12d
        and     ebx,4095
        neg     ebx
        add     ebx,4096
.mapped:
        movzx   eax,byte [rsi]
        inc     rsi
        inc     r12
        dec     ebx
        clc
        ret
.unmapped:
        stc
        ret
