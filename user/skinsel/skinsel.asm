; SkinSel, adapted from programs/other/outdated/skinsel/skinsel.asm.
; Count nonempty paths, select by the original clock mixer and install
; one SKIN v1 for this desktop session. Do not change the boot skin.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

include '../common/system.inc'
include '../common/window.inc'
include '../common/screen.inc'
include '../common/notify.inc'
include '../common/fileio.inc'

MAX_FILE_SIZE = 4096
virtual at 0x100600000
filebuf rb MAX_FILE_SIZE+1
skin rb SKIN_MAX_BYTES
skin_file_workspace = $
end virtual

start:
        cld
        mov     rbx,rdi
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
        mov     rdi,rbx
        cmp     byte [rdi],0
        jne     .read
        lea     rdi,[settings]
        call    read_list
        cmp     rax,-3
        jne     .loaded
        lea     rdi,[stock]
.read:
        call    read_list
.loaded:
        test    rax,rax
        jle     fail
        lea     rsi,[filebuf]
        mov     byte [rsi+rax],0
        lea     r15,[rsi+rax]
        xor     ecx,ecx
scan1l1:
        xor     edi,edi
scan1:
        lodsb
        test    al,al
        jz      scan1done
        cmp     al,13
        je      newline
        cmp     al,10
        je      newline
        inc     edi
        jmp     scan1
newline:
        mov     byte [rsi-1],0
        test    edi,edi
        jz      scan1l1
        inc     ecx
        jmp     scan1l1
scan1done:
        ; Reject embedded NULs instead of accepting a partial pathname.
        cmp     rsi,r15
        jbe     fail
        test    edi,edi
        jz      .counted
        inc     ecx
.counted:
        test    ecx,ecx
        jz      fail
        mov     ebp,ecx
        mov     edi,SYSTEM_TIME
        mov     eax,SYS_SYSTEM
        syscall
        ; Original function 3 returned packed BCD 00SSMMHH.
        mov     ecx,3
        xor     ebx,ebx
.bcd:
        movzx   edx,al
        imul    edx,205
        shr     edx,11
        imul    edx,6
        add     dl,al
        shl     ebx,8
        mov     bl,dl
        shr     eax,8
        loop    .bcd
        mov     eax,ebx
        ror     eax,16
        mov     edx,1024
.mix:
        sub     eax,0x43ab45b5
        ror     eax,1
        xor     eax,0x32c4324f
        ror     eax,1
        dec     edx
        jnz     .mix
        div     ebp
        lea     rsi,[filebuf]
scan2l1:
        cmp     rsi,r15
        jb      .scan
        lea     rsi,[filebuf]
.scan:
        cmp     byte [rsi],0
        jne     .found
        inc     rsi
        jmp     scan2l1
.found:
        mov     rdi,rsi
scan2:
        lodsb
        test    al,al
        jnz     scan2
        test    edx,edx
        jz      install
        dec     edx
        jmp     scan2l1

install:
        mov     rbx,rsi
        lea     rsi,[skin]
        call    load_skin_bytes
        test    rax,rax
        js      .next
        mov     edx,eax
        lea     rsi,[skin]
        mov     edi,SYSTEM_SET_SKIN
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jz      done
.next:
        ; A stale path or damaged skin should not disable the entire list.
        ; Try each entry at most once, wrapping at EOF.
        mov     rsi,rbx
        xor     edx,edx
        dec     ebp
        jnz     scan2l1
fail:
        lea     rsi,[notice]
        mov     edi,SYSTEM_NOTICE_POST
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,1
        jmp     exit
done:
        xor     edi,edi
exit:
        mov     eax,SYS_EXIT
        syscall
        ud2

read_list:
        lea     rsi,[filebuf]
        mov     edx,MAX_FILE_SIZE
        jmp     load_bounded

stock db '/SYS/SKINSEL.DAT',0
settings db '/SETTINGS/SKINSEL.DAT',0
notice:
        dd .end-.text,6,0,0,100
.text:  db 'No usable skin'
.end:
include '../common/skin-file.inc'
