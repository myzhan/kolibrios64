; Standard XSAVE format for XCR0 = x87 | SSE | AVX. Neither supervisor
; states nor the optional AVX-512, PKRU and AMX areas are enabled.
APP_XSTATE_MASK = 7
APP_YMM_OFFSET = 576
APP_YMM_BYTES = 16*16
APP_TASK_FX_SIZE = APP_YMM_OFFSET + APP_YMM_BYTES
APP_TASK_FX_MXCSR = 24

; The same image may travel from a BSP time slice to a worker AP.
; The base register must not be RAX, RDX or RSP. Clobbers EAX and EDX.
macro app_xstate op*, legacy*, base*
        local fallback, done
        cmp     byte [app_use_xsave],0
        je      fallback
        mov     eax,APP_XSTATE_MASK
        xor     edx,edx
        op      [base]
        jmp     done
fallback:
        legacy  [base]
done:
end macro

; Called once on the BSP before INIT/SIPI and on each participating AP.
; Do not inherit arbitrary firmware XCR0 contents. Check both the feature
; bits and the actual component layout before programming this CPU.
; Returns EAX=1 on success, EDX=1 for AVX2. Otherwise keep only the FXSAVE context.
app_xstate_local:
        push    rbx
        xor     eax,eax
        cpuid
        cmp     eax,0x0d
        jb      .legacy
        mov     eax,1
        cpuid
        and     ecx,(1 shl 26) or (1 shl 28)
        cmp     ecx,(1 shl 26) or (1 shl 28)
        jne     .legacy
        mov     eax,0x0d
        xor     ecx,ecx
        cpuid
        and     eax,APP_XSTATE_MASK
        cmp     eax,APP_XSTATE_MASK
        jne     .legacy
        mov     eax,0x0d
        mov     ecx,2
        cpuid
        cmp     eax,APP_YMM_BYTES
        jne     .legacy
        cmp     ebx,APP_YMM_OFFSET
        jne     .legacy
        mov     rax,cr4
        or      rax,(1 shl 9) or (1 shl 10) or (1 shl 18)
        mov     cr4,rax
        xor     ecx,ecx
        xor     edx,edx
        mov     eax,APP_XSTATE_MASK
        xsetbv
        mov     eax,7
        cpuid
        xor     edx,edx
        bt      ebx,5
        setc    dl
        mov     eax,1
        pop     rbx
        ret
.legacy:
        mov     rax,cr4
        and     rax,not (1 shl 18)
        mov     cr4,rax
        xor     eax,eax
        xor     edx,edx
        pop     rbx
        ret
