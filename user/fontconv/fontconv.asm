; Convert the original textual glyph sheets into native Menuet font data.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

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
destination rb PROCESS_PATH_BYTES
source rb INPUT_MAX
mono_output rb MONO_BYTES
var_output rb VAR_BYTES
end virtual

start:
        cld
        test    rdi,rdi
        jz      both_sheets
        cmp     byte [rdi],0
        jne     single_sheet
both_sheets:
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

; contrib/other/font_conv/convert.c command line. Parse into private
; buffers so quoted names work even when the argument page is read-only.
single_sheet:
        mov     rsi,rdi
        lea     rdi,[path]
        call    filename
        jc      usage
        lea     rdi,[destination]
        call    filename
        jc      usage
        call    skip_spaces
        lodsb
        cmp     al,'-'
        jne     usage
        lodsb
        sub     al,'0'
        cmp     al,1
        ja      usage
        movzx   eax,al
        lea     r13d,[rax*2+5]
        call    skip_spaces
        cmp     byte [rsi],0
        jne     usage
        call    load_sheet
        cmp     rax,-10
        je      invalid_sheet
        test    rax,rax
        js      io_error
        lea     rdi,[var_output]
        call    convert
        jc      invalid_sheet
        lea     rdx,[var_output]
        mov     r10,rdi
        sub     r10,rdx
        lea     rsi,[destination]
        call    write_path
        test    rax,rax
        js      io_error
        xor     edi,edi
        jmp     exit

skip_spaces:
        cmp     byte [rsi],' '
        je      .next
        cmp     byte [rsi],9
        jne     .done
.next:  inc     rsi
        jmp     skip_spaces
.done:  ret

filename:
        call    skip_spaces
        xor     ecx,ecx
        xor     edx,edx
        cmp     byte [rsi],'"'
        jne     .next
        inc     rsi
        mov     dl,'"'
.next:  lodsb
        test    al,al
        jz      .bad
        cmp     al,dl
        je      .end
        test    dl,dl
        jnz     .copy
        cmp     al,' '
        je      .end
        cmp     al,9
        je      .end
.copy:  inc     ecx
        cmp     ecx,PROCESS_PATH_BYTES
        jae     .bad
        stosb
        jmp     .next
.end:   test    ecx,ecx
        jz      .bad
        mov     byte [rdi],0
        clc
        ret
.bad:   stc
        ret

usage:
        lea     rsi,[syntax]
        mov     edx,syntax_end-syntax
        xor     r10d,r10d
        mov     edi,CONSOLE_WRITE
        mov     eax,SYS_CONSOLE
        syscall
        jmp     failure
syntax db 'Usage: fontconv INPUT OUTPUT -0 (mono) or -1 (variable)',10
syntax_end:
io_error:
        mov     edi,2
        jmp     exit
invalid_sheet:
        mov     edi,3
        jmp     exit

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
write_path:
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
        mov     rcx,rsi
.printable:
        cmp     byte [rcx],32
        jb      .bad
        cmp     byte [rcx],126
        ja      .bad
        inc     rcx
        cmp     rcx,rax
        jb      .printable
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
