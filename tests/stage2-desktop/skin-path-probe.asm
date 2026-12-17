; Record raw skin margins through original 48.7 after boot, successful
; installs and malformed requests. Keep all calls in a single process.
use64
include '../../user/common/process.inc'
include '../../user/common/screen.inc'
include '../../user/common/file-path.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
report = 0x100600000

macro install path, encoding
        mov     rsi,path
        mov     rdx,encoding
        mov     edi,SYSTEM_SET_SKIN_PATH
        mov     eax,13
        syscall
        call    capture
end macro

start:
        cld
        mov     rbx,report
        xor     eax,eax
        call    capture
        install default_wide,FILE_PATH_UTF16LE
        install missing,FILE_PATH_UTF8
        install packed,4
        install 0x100800000,0
        install packed,FILE_PATH_CP866
        install broken,0
        install oversized,0
        install invalid_skin,0
        ; Verify that the shared decoder still produces a private block
        ; for PROCESS_LOAD_FILE, including the complete filtered operand.
        mov     edi,PROCESS_LOAD_FILE
        lea     rsi,[packed]
        mov     eax,10
        syscall
        test    rax,rax
        js      .failure
        cmp     rdx,32
        jb      .failure
        cmp     rdx,SKIN_MAX_BYTES
        ja      .failure
        cmp     dword [rax],'SKIN'
        jne     .failure
        mov     ecx,[rax+rdx-4]
        add     ecx,edx
        cmp     ecx,10
        jne     .failure
        mov     rsi,rax
        mov     edi,PROCESS_BLOCK_FREE
        mov     eax,10
        syscall
        test    rax,rax
        jz      .save
.failure:
        mov     dword [report],-1
.save:
        xor     edi,edi
        lea     rsi,[path]
        mov     rdx,report
        mov     r10,rbx
        sub     r10,rdx
        mov     eax,11
        syscall
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2
capture:
        mov     [rbx],eax
        mov     edi,SYSTEM_SKIN_MARGINS
        mov     eax,13
        syscall
        mov     [rbx+4],eax
        mov     [rbx+8],edx
        add     rbx,12
        ret

default_wide du '/SYS/DEFAULT.SKN',0
missing db '/MISSING.SKN',0
packed db '/PACK.SKN',0
broken db '/SHORT.SKN',0
oversized db '/BIG.SKN',0
invalid_skin db '/INVALID.SKN',0
path db '/MARGINS.BIN',0
