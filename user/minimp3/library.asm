; Preserve the names and ordinals of the original minimp3.obj exports.
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,5,image_end-base,image_end-base+16384,0,code_start-base
        dd success-base,start_name-base
        dd success-base,major_name-base
        dd minor-base,minor_name-base
        dd mp3dec_init-base,init_name-base
        dd decode_locked-base,decode_name-base
start_name db 'START',0
major_name db 'version',0
minor_name db 'version_min',0
init_name db 'init',0
decode_name db 'decode',0
code_start:
success:
        mov     eax,1
        ret
minor:
        xor     eax,eax
        ret

; The shared scratch buffer is per loaded module. Serialize calls made
; by different threads in one process, preserving all five arguments.
decode_locked:
        mov     eax,1
        xchg    eax,[decode_busy]
        test    eax,eax
        jz      .locked
        pause
        jmp     decode_locked
.locked:
        sub     rsp,8
        call    mp3dec_decode_frame
        add     rsp,8
        mov     dword [decode_busy],0
        ret

memmove:
        ; L3_save_reservoir transfers from scratch to a distinct decoder.
memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep movsb
        ret
memset:
        mov     r8,rdi
        mov     eax,esi
        mov     rcx,rdx
        rep stosb
        mov     rax,r8
        ret
include 'library.inc'
times ((-($-base)) and 4095) db 0
image_end:
decode_busy = image_end+16380
assert image_end-base+16384 <= LIBRARY_MAX_BYTES
