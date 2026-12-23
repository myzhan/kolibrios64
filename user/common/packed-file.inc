; RDI = path, RSI = caller output buffer of PACKED_FILE_CAPACITY bytes.
; Return RAX = size or negative error and EDX = 1 for KPCK, 0 for raw.
; Both input and expansion are bounded. Requires fileio.inc and a private
; packed_file_workspace for the input buffer and LZMA decoder.
virtual at packed_file_workspace
packed_file_input rb PACKED_FILE_CAPACITY
kp_decode_bss = $
end virtual

load_packed_file:
        push    rbp
        mov     rbp,rsp
        push    r12
        push    r13
        push    r14
        and     rsp,-16
        mov     r12,rsi
        lea     rsi,[packed_file_input]
        mov     edx,PACKED_FILE_CAPACITY
        call    load_bounded
        cmp     rax,4
if PACKED_FILE_ALLOW_SHORT
        jge     .check
        test    rax,rax
        jle     .bad
        lea     rsi,[packed_file_input]
        jmp     .raw
.check:
else
        jl      .bad
end if
        mov     r13d,eax
        lea     rsi,[packed_file_input]
        cmp     dword [rsi],'KPCK'
        je      .packed
.raw:
        mov     rdi,r12
        mov     ecx,eax
        rep     movsb
        xor     edx,edx
        jmp     .done
.packed:
        cmp     eax,16
        jb      .bad
        mov     r14d,[rsi+4]
        cmp     r14d,PACKED_FILE_MIN_DECODED
        jb      .bad
        cmp     r14d,PACKED_FILE_CAPACITY
        ja      .bad
        mov     eax,[rsi+8]
        mov     ecx,r13d
        cmp     eax,1
        je      .decode
        cmp     eax,65
        je      .footer
        cmp     eax,129
        jne     .bad
.footer:
        sub     ecx,5
        cmp     ecx,16
        jb      .bad
.decode:
        mov     eax,[rsi+12]
        bswap   eax
        mov     [rsi+12],eax
        lea     rdx,[rsi+11]
        sub     ecx,11
        mov     esi,r14d
        mov     rdi,r12
        call    decode_kp
        test    eax,eax
        jz      .bad
        lea     rsi,[packed_file_input]
        mov     r8d,[rsi+8]
        cmp     r8d,1
        je      .ok
        ; Invert KPack's optional relative-operand transform. Method 129
        ; additionally encodes near conditional jumps after 0F.
        mov     ecx,[rsi+r13-5]
        mov     dl,[rsi+r13-1]
        xor     edi,edi
.next:
        test    ecx,ecx
        jz      .ok
        cmp     edi,r14d
        jae     .bad
        mov     al,[r12+rdi]
        inc     edi
        cmp     r8d,129
        jne     .opcode
.prefix:
        cmp     al,15
        jne     .opcode
        cmp     edi,r14d
        jae     .bad
        mov     al,[r12+rdi]
        inc     edi
        mov     ah,al
        and     ah,0xf0
        cmp     ah,0x80
        je      .operand
        jmp     .prefix
.opcode:
        sub     al,0xe8
        cmp     al,1
        ja      .next
.operand:
        lea     eax,[rdi+4]
        cmp     eax,r14d
        ja      .bad
        mov     eax,[r12+rdi]
        cmp     al,dl
        jne     .next
        bswap   eax
        and     eax,0xffffff
        cmp     eax,r14d
        jae     .bad
        add     edi,4
        sub     eax,edi
        mov     [r12+rdi-4],eax
        dec     ecx
        jmp     .next
.ok:
        mov     eax,r14d
        mov     edx,1
        jmp     .done
.bad:
        mov     rax,-1
.done:
        lea     rsp,[rbp-24]
        pop     r14
        pop     r13
        pop     r12
        pop     rbp
        ret
memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep     movsb
        ret
include '../kpack/decode.inc'
assert kp_decode_initial_end = kp_decode_initial
