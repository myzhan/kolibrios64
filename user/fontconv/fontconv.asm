; Convert the original textual glyph sheets into native Menuet font data.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

include '../common/window.inc'
include '../common/console.inc'
include '../common/file-write.inc'
include '../common/fileio.inc'

GLYPHS = 256
GLYPH_ROWS = 9
INPUT_MAX = GLYPHS*(GLYPH_ROWS+1)*10
MONO_BYTES = GLYPHS*GLYPH_ROWS
VAR_BYTES = GLYPHS*(GLYPH_ROWS+1)

virtual at 0x100600000
path rb PROCESS_PATH_BYTES
source rb INPUT_MAX
mono_output rb MONO_BYTES
var_output rb VAR_BYTES
end virtual

start:
        cld
        mov     edi,PROCESS_EXEC_PATH
        lea     rsi,[path]
        mov     edx,PROCESS_PATH_BYTES
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      failure
        lea     rsi,[path]
        mov     r12,rsi
.find_directory:
        lodsb
        cmp     al,'/'
        cmove   r12,rsi
        test    al,al
        jnz     .find_directory
        lea     rax,[path+PROCESS_PATH_BYTES-10]
        cmp     r12,rax
        ja      failure

        lea     rsi,[mono_name]
        call    suffix
        call    load_sheet
        test    rax,rax
        js      failure
        lea     rdi,[mono_output]
        mov     r13d,5
        call    convert
        jc      failure
        lea     rsi,[var_name]
        call    suffix
        call    load_sheet
        test    rax,rax
        js      failure
        lea     rdi,[var_output]
        mov     r13d,7
        call    convert
        jc      failure

        lea     rsi,[mono_target]
        call    suffix
        lea     rdx,[mono_output]
        mov     r10d,MONO_BYTES
        call    write_sheet
        test    rax,rax
        js      failure
        lea     rsi,[var_target]
        call    suffix
        lea     rdx,[var_output]
        mov     r10d,VAR_BYTES
        call    write_sheet
        test    rax,rax
        js      failure
        xor     edi,edi
        jmp     exit
failure:
        mov     edi,1
exit:
        mov     eax,SYS_EXIT
        syscall

suffix:
        mov     rdi,r12
        mov     ecx,10
        rep movsb
        ret
load_sheet:
        lea     rdi,[path]
        lea     rsi,[source]
        mov     edx,INPUT_MAX
        jmp     load_bounded
write_sheet:
        lea     rsi,[path]
        mov     edi,MUTATE_WRITE_FILE
        mov     eax,11
        syscall
        ret

; RAX source byte count, RDI output buffer, R13D glyph bitmap width.
convert:
        lea     rsi,[source]
        lea     r14,[rsi+rax]
        mov     r15d,GLYPHS
.glyph:
        call    check_line
        jc      .bad
        cmp     r13d,7
        jne     .header
        mov     al,[rsi+6]
        cmp     al,' '
        jne     .width_digit
        mov     al,8
        jmp     .width
.width_digit:
        sub     al,'0'-1
        cmp     al,1
        jb      .bad
        cmp     al,8
        ja      .bad
.width:
        stosb
.header:
        call    next_line
        jc      .bad
        mov     ebx,GLYPH_ROWS
.row:
        call    check_line
        jc      .bad
        xor     edx,edx
        xor     ecx,ecx
.pixel:
        xor     eax,eax
        cmp     byte [rsi+rcx],' '
        setne   al
        shl     eax,cl
        or      edx,eax
        inc     ecx
        cmp     ecx,r13d
        jb      .pixel
        mov     eax,edx
        stosb
        call    next_line
        jc      .bad
        dec     ebx
        jnz     .row
        dec     r15d
        jnz     .glyph
        cmp     rsi,r14
        jne     .bad
        clc
        ret
.bad:
        stc
        ret

check_line:
        lea     rax,[rsi+r13]
        cmp     rax,r14
        jae     .bad
        cmp     byte [rax],'I'
        jne     .bad
        clc
        ret
.bad:
        stc
        ret

next_line:
        lea     rsi,[rsi+r13+1]
        cmp     rsi,r14
        je      .ok
        cmp     byte [rsi],13
        jne     .lf
        inc     rsi
        cmp     rsi,r14
        jae     .bad
.lf:
        cmp     byte [rsi],10
        jne     .bad
        inc     rsi
.ok:
        clc
        ret
.bad:
        stc
        ret

mono_name   db 'char.txt',0,0
var_name    db 'char2.txt',0
mono_target db 'char.mt',0,0,0
var_target  db 'char2.mt',0,0
