use64
define tool_file 'UNICODE'
include '../common/coff-entry.inc'
virtual at tool_bss
handle rq 1
cp_ptr rq 1
gr_ptr rq 1
end virtual
tool_main:
        mov edi,PROCESS_LIBRARY_OPEN
        lea rsi,[library_path]
        call process_call
        mov [handle],rax
        test rax,rax
        js .exit
        mov edi,PROCESS_LIBRARY_RESOLVE_NAME
        mov rsi,rax
        lea rdx,[cp_name]
        call process_call
        mov [cp_ptr],rax
        mov edi,PROCESS_LIBRARY_RESOLVE_NAME
        mov rsi,[handle]
        lea rdx,[gr_name]
        call process_call
        mov [gr_ptr],rax
        lea rdi,[sample]
        call .line
        lea rdi,[unitxt]
        call .line
        lea rdi,[tech]
        call .line
        mov edi,PROCESS_LIBRARY_CLOSE
        mov rsi,[handle]
        call process_call
.exit:  xor eax,eax
        ret
.line:
        push rdi
        mov rsi,rdi
        call qword [cp_ptr]
        mov r8,rax
        pop rdi
        push r8
        call qword [gr_ptr]
        pop r8
        lea rdi,[msg]
        mov esi,msg_end-msg
        call console_out
        mov rax,r8
        lea rdi,[number]
        call format_decimal
        lea rdi,[cp_label]
        mov esi,cp_label_end-cp_label
        call console_out
        lea rdi,[number]
        mov esi,16
        call console_out
        ret
library_path db '/LIB/UNICODE.K64',0
cp_name db 'utf8.count_codepoints',0
gr_name db 'utf8.count_graphemes',0
msg db 'UTF-8 sample',10
msg_end:
cp_label db ' codepoints ',0
cp_label_end:
number rb 32
sample db 'A',0xd0,0x9f,0xf0,0x9f,0x91,0xa9,0xe2,0x80,0x8d,0xf0,0x9f,0x92,0xbb,'e',0xcc,0x81,0
unitxt db 'A',0xd0,0x9f,0xf0,0x9f,0x91,0xa8,0xe2,0x80,0x8d,0xf0,0x9f,0x91,0xa9,'q',0
tech db 'cafe',0xcc,0x81,0
include '../common/decimal.inc'
