; Native 37.4 file and memory sources. Advance one cursor with N.
use64
include '../../user/common/events.inc'
include '../../user/common/screen.inc'
include '../../user/common/system.inc'
include '../../user/common/window.inc'
include '../../user/common/file-path.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
pixels = 0x100600000
scratch = 0x100640ffa

macro load_cursor src,mode,arg
        lea     rsi,[src]
        mov     edx,mode
        mov     r10d,arg
        mov     edi,SYSTEM_CURSOR_LOAD
        mov     eax,SYS_SYSTEM
        syscall
end macro

start:
        cld
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,256 or 200 shl 16
        mov     edx,300 or 200 shl 16
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     fail
        load_cursor scratch,CURSOR_LOAD_MEMORY,CURSOR_FILE_MAX+1
        cmp     rax,-1
        jne     fail
        load_cursor scratch,CURSOR_LOAD_MEMORY,21
        cmp     rax,-1
        jne     fail
        load_cursor missing,CURSOR_LOAD_FILE,0
        cmp     rax,-3
        jne     fail
        load_cursor oversized,CURSOR_LOAD_FILE,0
        cmp     rax,-1
        jne     fail
        load_cursor wide_path,CURSOR_LOAD_FILE,4
        cmp     rax,-1
        jne     fail
        lea     rsi,[arrow]
        mov     rdi,scratch
        mov     ecx,arrow.end-arrow
        rep     movsb
        mov     rbx,scratch
        load_cursor rbx,CURSOR_LOAD_MEMORY,arrow.end-arrow-1
        cmp     rax,-1
        jne     fail
iterate <field,bad>, 18,-1, 14,-1, 10,32, 22,39, 26,33, 30,63, 38,1, 54,17
        mov     r13d,[rbx+field]
        mov     dword [rbx+field],bad
        load_cursor rbx,CURSOR_LOAD_MEMORY,arrow.end-arrow
        mov     [rbx+field],r13d
        cmp     rax,-1
        jne     fail
end iterate
        load_cursor rbx,CURSOR_LOAD_MEMORY,arrow.end-arrow
        mov     r15,rax
        ; The decoded object must not refer back to the input buffer.
        mov     rdi,scratch
        mov     ecx,arrow.end-arrow
        xor     eax,eax
        rep     stosb
        mov     rdi,pixels
        mov     eax,0x223344
        mov     ecx,256*200
        rep     stosd
        mov     rdi,pixels
        mov     esi,CLIENT_X
        mov     edx,CLIENT_Y
        mov     r10d,256
        mov     r8d,200
        mov     eax,SYS_BLIT
        syscall
        mov     rax,r15
        call    show
        load_cursor wide_path,CURSOR_LOAD_FILE,FILE_PATH_UTF16LE
        call    show
        lea     rbx,[paths]
.next:
        load_cursor rbx,CURSOR_LOAD_FILE,0
        call    show
.scan:
        inc     rbx
        cmp     byte [rbx-1],0
        jne     .scan
        cmp     byte [rbx],0
        jne     .next
        xor     edi,edi
        jmp     exit
show:
        test    rax,rax
        jle     fail
        mov     r15,rax
        mov     rsi,rax
        mov     edi,SYSTEM_CURSOR_SELECT
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     fail
.wait:
        mov     edi,EVENT_KEY
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     eax,SYS_READ_KEY
        syscall
        cmp     al,'n'
        jne     .wait
        mov     rsi,r15
        mov     edi,SYSTEM_CURSOR_DELETE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     fail
        ret
fail:
        mov     edi,1
exit:
        mov     eax,SYS_EXIT
        syscall
        ud2
missing db '/MISSING.CUR',0
oversized db '/TOOBIG.CUR',0
wide_path dw '/','D','1','.','C','U','R',0
paths db '/D4.CUR',0,'/D8.CUR',0,'/D24.CUR',0,'/D32.CUR',0,'/ZERO.CUR',0,0
arrow file '../../kernel/desktop/assets/arrow.cur'
.end:
