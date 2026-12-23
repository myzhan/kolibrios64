; DGen 1.33, native AMD64 entry. See COPYING.txt for component licenses.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 1
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'

start:
        cld
        mov r12,rdi
        mov rsp,0x1007ef000
        mov rsi,[core+8]
        mov rdi,0x100600000
        mov rcx,[core+16]
        rep movsb
        mov rdi,r12
        call qword [core]
        xor edi,edi
        mov eax,SYS_EXIT
        syscall

; Fixed SysV trampoline slots match the native linker script.
macro slot offset,fun
        assert $ <= APP_BASE+offset
        rb APP_BASE+offset-$
        jmp fun
end macro
slot 0x100,kcall
slot 0x110,read_key
slot 0x120,ticks
slot 0x130,load_bounded
slot 0x140,dg_sin
slot 0x150,dg_log
slot 0x160,dg_floor
slot 0x170,dg_power
slot 0x180,mem_copy
slot 0x190,mem_set
slot 0x1a0,mem_compare
slot 0x1b0,str_length
slot 0x1c0,get_font
get_font:
        lea rax,[font]
        ret
kcall:
        mov rax,rdi
        mov rdi,rsi
        mov rsi,rdx
        mov rdx,rcx
        mov r10,r8
        mov r8,r9
        syscall
        ret
read_key:
        mov eax,SYS_READ_KEY
        syscall
        movzx eax,al
        shl edx,8
        or eax,edx
        ret
ticks:
        xor edi,edi
        xor esi,esi
        mov eax,SYS_WAIT_EVENT
        syscall
        mov rax,rdx
        ret

; The FM tables use positive floor, natural logs and pow(2, fraction).
dg_floor:
        cvttsd2si eax,xmm0
        cvtsi2sd xmm0,eax
        ret
dg_power:
        movsd [rsp-8],xmm1
        fld qword [rsp-8]
        f2xm1
        fld1
        faddp st1,st0
        jmp result
dg_log:
        movsd [rsp-8],xmm0
        fldln2
        fld qword [rsp-8]
        fyl2x
        jmp result
dg_sin:
        movsd [rsp-8],xmm0
        fld qword [rsp-8]
        fsin
result:
        fstp qword [rsp-8]
        movsd xmm0,[rsp-8]
        ret

mem_copy:
        mov rax,rdi
        mov rcx,rdx
        rep movsb
        ret
mem_set:
        mov r8,rdi
        mov eax,esi
        mov rcx,rdx
        rep stosb
        mov rax,r8
        ret
mem_compare:
        xor eax,eax
        mov rcx,rdx
        repe cmpsb
        je .done
        movzx eax,byte [rdi-1]
        movzx ecx,byte [rsi-1]
        sub eax,ecx
.done:
        ret
str_length:
        mov rcx,-1
        xor eax,eax
        repne scasb
        not rcx
        lea rax,[rcx-1]
        ret
include '../common/fileio.inc'
font file '../charsets/fonts/cp866-6x9.raw'
assert $ <= APP_BASE+0x1000
rb APP_BASE+0x1000-$
core:
        file 'core.dat'
assert $ < 0x100600000
