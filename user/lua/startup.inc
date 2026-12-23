use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 1
tool_bss = 0x100600000
start:
        cld
        ; The Lua parser and GC require more than a single thread stack.
        ; This program is single-threaded and leaves the argument page intact.
        mov rsp,0x1007ef000
        mov r12,rdi
        lea rsi,[lua64_initial]
        lea rdi,[lua64_rw]
        mov ecx,lua64_initial_end-lua64_initial
        rep movsb
        mov rdi,r12
        mov esi,compile_mode
        call lua_tool
        mov edi,eax
        xor eax,eax
        syscall
        ud2
k64_result:
k64_call:
        xor r9d,r9d
        mov r10,r8
        xor r8d,r8d
        jmp invoke
k64_call6:
        mov r10,r8
        mov r8,r9
        mov r9,[rsp+8]
invoke:
        mov rax,rdi
        mov rdi,rsi
        mov rsi,rdx
        mov rdx,rcx
        syscall
        ret
k64_generation:
        mov eax,12
        mov edi,0x324c4f56
        syscall
        mov rax,r9
        ret
sample_input:
        mov eax,edi
        mov edi,0x434c4e54
        syscall
        ret
blit:
        mov eax,1
        mov r8d,edx
        mov r10d,esi
        mov esi,192
        mov edx,224
        syscall
        ret
lua_ticks:
        mov eax,13
        mov edi,164
        syscall
        mov rax,rdx
        ret
lua_font:
        file '../charsets/fonts/Unicode-8x16.raw':0,128*16
        include '../common/font866.inc'
lua_small_font:
        file '../../kernel/desktop/assets/classic-font.raw'
include 'math.inc'
include 'core.inc'
assert lua64_rw + lua64_initial_end-lua64_initial <= 0x100690000
file 'LICENSE.txt'
