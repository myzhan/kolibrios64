; Native TinyCC 0.9.26, hosted by the KolibriOS64 console.
if defined XDPK_FRONTEND
        define tool_file 'XDPKC'
else if defined CMM_FRONTEND
        define tool_file 'CMM'
else if defined AS_FRONTEND
        define tool_file 'AS'
else if defined LD_FRONTEND
        define tool_file 'LD'
else
        define tool_file 'TCC'
end if
; Recursive parsers share a private demand-paged stack layout.
TOOL_MAIN_STACK = 16 shl 20
include '../common/coff-entry.inc'
include '../common/volumes.inc'
include '../common/clipboard.inc'

tool_main:
        mov r12,rdi
if defined CMM_FRONTEND
        sub rsp,8
        call sphinx_target
        add rsp,8
        test al,al
        jnz sphinx_main
end if
        lea rsi,[ktcc_initial]
        lea rdi,[ktcc_rw]
        mov ecx,ktcc_initial_end-ktcc_initial
        rep movsb
        mov rdi,r12
if defined XDPK_FRONTEND
        mov esi,2
else if defined CMM_FRONTEND
        mov esi,1
else if defined AS_FRONTEND
        mov esi,3
else if defined LD_FRONTEND
        mov esi,4
else
        xor esi,esi
end if
        jmp compiler_main

native_call:
        mov rax,rdi
        mov rdi,rsi
        mov rsi,rdx
        mov rdx,rcx
        mov r10,r8
        syscall
        ret
memcpy:
        mov rax,rdi
        mov rcx,rdx
        rep movsb
        ret
memset:
        mov r8,rdi
        mov rcx,rdx
        mov eax,esi
        rep stosb
        mov rax,r8
        ret
include 'fasm/setjmp.inc'
include 'core.inc'
if ktcc_rw+ktcc_initial_end-ktcc_initial > 0x1007ef000
        err 'TinyCC data overlaps the argument page'
end if

; The linker copies this position-independent startup into each program.
; Header offsets 24..39 hold the entry address and the data image layout.
startup_template:
        lea rax,[program]
        ret
include 'startup.inc'
