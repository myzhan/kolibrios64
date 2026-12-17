; MHC 0.09 method zero. R8 points at 65536 native context pointers,
; R13 at the plain buffer and R14 initially at the archive buffer.
; The original hash table is initialized with the input base for every
; two-byte context. The first three bytes are always stored verbatim.
init_dictionary:
        mov     r8,[dictionary]
        mov     rdi,r8
        mov     rax,r13
        mov     ecx,65536
        rep stosq
        mov     byte [controlb],0
        ret

; EAX = input size. All encode paths fit ARCHIVE_MAX: a pair of
; literals costs 17 bits, a single match costs at most 3 bits for the
; first byte or 8 bits for a run of at least 5. The extended count
; bytes only begin after 12 matched bytes.
lzp_compress:
        mov     rdi,r14
        mov     byte [rdi],0
        inc     rdi
        stosd
        lea     r15,[r13+rax]
        call    init_dictionary
        mov     rsi,r13
        lea     rdi,[r14+5]
        movsw
        movsb
        mov     r12,rdi
        inc     rdi
        mov     byte [controld],0
        jmp     c_loop

flush_tag:
        mov     al,[controld]
        mov     [r12],al
        sub     rdi,r14
        mov     rax,rdi
        ret

; Emit tag bits low-first. Reserve another tag byte immediately after
; bit seven, even when it is the very last bit of the stream.
putbit:
        mov     dl,al
        mov     cl,[controlb]
        shl     dl,cl
        or      [controld],dl
        inc     cl
        cmp     cl,8
        jb      .save
        mov     dl,[controld]
        mov     [r12],dl
        mov     r12,rdi
        inc     rdi
        xor     ecx,ecx
        mov     byte [controld],0
.save:
        mov     [controlb],cl
        ret

chash:
        movzx   eax,word [rsi-2]
        xchg    al,ah
        mov     rbx,[r8+rax*8]
        mov     [r8+rax*8],rsi
        ret
compare:
        mov     dl,[rbx]
        cmp     dl,[rsi]
        ret
incpos:
        inc     rbx
        inc     rsi
        ret

; EAX = archive size. Return plain length or -1. R14 becomes the
; compressed input limit. RBP is the unwind point for all nested reads.
lzp_decompress:
        mov     rbp,rsp
        cmp     eax,9
        jb      bad_stream
        mov     rsi,r14
        add     r14,rax
        cmp     byte [rsi],0
        jne     bad_stream
        inc     rsi
        lodsd
        cmp     eax,PLAIN_MAX
        ja      bad_stream
        lea     r15,[r13+rax]
        call    init_dictionary
        mov     rdi,r13
        movsw
        movsb
        lodsb
        mov     [controld],al
        jmp     d_loop

check_tail:
        cmp     rsi,r14
        jne     bad_stream
        mov     rax,r15
        sub     rax,r13
        ret
bad_stream:
        mov     rsp,rbp
        mov     rax,-1
        ret

getbit:
        mov     al,[controld]
        mov     cl,[controlb]
        shr     al,cl
        and     al,1
        inc     cl
        cmp     cl,8
        jb      .save
        cmp     rsi,r14
        jae     bad_stream
        mov     dl,[rsi]
        inc     rsi
        mov     [controld],dl
        xor     ecx,ecx
.save:
        mov     [controlb],cl
        ret

dhash:
        movzx   eax,word [rdi-2]
        xchg    al,ah
        mov     rbx,[r8+rax*8]
        mov     [r8+rax*8],rdi
        ret
copymatch:
        ; The stock writer can encode a final short run up to 12 bytes
        ; into its fixed padding. The FAT output stops at the declared
        ; size. Longer extension counts must not cross the allocation.
        lea     rdx,[rdi+rcx]
        lea     r9,[r15+12]
        cmp     rdx,r9
        ja      bad_stream
        xchg    rsi,rbx
        rep movsb
        xchg    rsi,rbx
        ret

include 'loops.inc'
