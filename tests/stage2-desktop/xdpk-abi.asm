; SysV AMD64 probes for the native XD Pascal compiler. All data references
; are relative to RIP so the loader can choose any module address.
use64
include '../../user/common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,6,image_end-base,image_end-base,0,code_start-base
irp fn,abi_ping,abi_address,abi_mixed,abi_single,abi_store,abi_callback
        dd fn-base,fn#_name-base
end irp
irp fn,abi_ping,abi_address,abi_mixed,abi_single,abi_store,abi_callback
        fn#_name db `fn,0
end irp

; A call pushes the return address after the caller aligns RSP to 16.
macro check_stack
        mov     eax,esp
        and     eax,15
        cmp     eax,8
        jne     failed
end macro

code_start:
failed:
        xor     eax,eax
        pxor    xmm0,xmm0
        ret

abi_ping:
        check_stack
        mov     eax,-101
        ret

; GPRs 1..6, two overflow arguments. Return the original pointer in RAX
; and also write it through a pointer-to-pointer passed in a stack slot.
abi_address:
        check_stack
        cmp     esi,2
        jne     failed
        cmp     edx,-3
        jne     failed
        cmp     ecx,4
        jne     failed
        cmp     r8d,5
        jne     failed
        cmp     r9d,6
        jne     failed
        cmp     dword [rsp+8],-7
        jne     failed
        mov     rcx,[rsp+16]
        mov     [rcx],rdi
        mov     rax,rdi
        ret

; Nine integer-class arguments, ten SSE-class arguments. The seventh
; integer overflows while XMM6 and XMM7 are still free. The resulting
; stack slots hold Integer, Double, var Double, Single and Pointer.
abi_mixed:
        check_stack
        cmp     edi,-101
        jne     failed
        cmp     rsi,rdx
        jne     failed
        cmp     ecx,4004
        jne     failed
        cmp     r8d,5005
        jne     failed
        cmp     r9d,-6006
        jne     failed
        cmp     dword [rsp+8],7007
        jne     failed
        mov     rcx,[rsp+24]
        cmp     rcx,[rsp+40]
        jne     failed
        movd    eax,xmm0
        cmp     eax,[s0]
        jne     failed
        movq    rax,xmm1
        cmp     rax,[d1]
        jne     failed
        movd    eax,xmm2
        cmp     eax,[s2]
        jne     failed
        movq    rax,xmm3
        cmp     rax,[d3]
        jne     failed
        movd    eax,xmm4
        cmp     eax,[s4]
        jne     failed
        movq    rax,xmm5
        cmp     rax,[d5]
        jne     failed
        movd    eax,xmm6
        cmp     eax,[s6]
        jne     failed
        movq    rax,xmm7
        cmp     rax,[d7]
        jne     failed
        mov     rax,[rsp+16]
        cmp     rax,[d8]
        jne     failed
        mov     eax,[rsp+32]
        cmp     eax,[s9]
        jne     failed
        add     dword [rdx],9
        movsd   xmm0,[rsp+16]
        addsd   xmm0,xmm1
        movsd   [rcx],xmm0
        addsd   xmm0,xmm3
        ; Dynamic callers cannot keep a stack restore pointer in scratch GPRs.
        xor     r10d,r10d
        xor     r11d,r11d
        ret

; Nine Singles followed by one integer. This also exercises SSE overflow
; with a GP register still available, and a Single return in XMM0.
abi_single:
        check_stack
        cmp     edi,12345
        jne     failed
        addss   xmm0,xmm1
        subss   xmm0,xmm2
        addss   xmm0,xmm3
        subss   xmm0,xmm4
        addss   xmm0,xmm5
        subss   xmm0,xmm6
        addss   xmm0,xmm7
        subss   xmm0,[rsp+8]
        ret

; procedure(var Destination: Integer; Value: Integer; Factor: Single;
;           Offset: Double) cdecl
abi_store:
        check_stack
        cvtsi2sd xmm2,esi
        cvtss2sd xmm0,xmm0
        mulsd   xmm0,xmm2
        addsd   xmm0,xmm1
        cvttsd2si eax,xmm0
        mov     [rdi],eax
        ret

; A foreign caller can keep its own live values in all four registers
; while calling back into Pascal. RSI already points to Value.
abi_callback:
        check_stack
        mov     rax,rdi
        mov     edi,-7
        movss   xmm0,[s0]
        movsd   xmm1,[d3]
        push    r12
        push    r13
        push    r14
        push    r15
        mov     r12d,12
        mov     r13d,13
        mov     r14d,14
        mov     r15d,15
        sub     rsp,8
        call    rax
        add     rsp,8
        xor     r12,12
        xor     r13,13
        xor     r14,14
        xor     r15,15
        or      r12,r13
        or      r12,r14
        or      r12,r15
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        jnz     failed
        addsd   xmm0,[d1]
        ret

align 8
d1 dq -2.25
d3 dq 0.125
d5 dq 6.625
d7 dq -8.875
d8 dq 16777217.5
s0 dd 1.5
s2 dd -3.75
s4 dd 5.25
s6 dd 7.5
s9 dd -10.25
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES
