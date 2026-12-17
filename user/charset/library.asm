; Native port of develop/libraries/charset/charset.asm, Alexander Bogomaz
; (Albom). Use a per-call table address so simultaneous conversions cannot
; interfere. RDI = source C string, RSI = destination (may equal source).
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,4,image_end-base,image_end-base,0,code_start-base
        dd version-base,szVersion-base
        dd dos2win-base,szDos2win-base
        dd win2dos-base,szWin2dos-base
        dd koi2dos-base,szKoi2dos-base
szVersion db 'version',0
szDos2win db 'dos2win',0
szWin2dos db 'win2dos',0
szKoi2dos db 'koi2dos',0
code_start:
version:
        mov     eax,1
        ret
dos2win:
        lea     rdx,[d2w]
        jmp     translate8
win2dos:
        lea     rdx,[w2d]
        jmp     translate8
koi2dos:
        lea     rdx,[k2d]
translate8:
        mov     al,[rdi]
        test    al,al
        jz      .end
        cmp     al,127                  ; original table also maps DEL
        jb      .copy
        and     eax,127
        mov     al,[rdx+rax]
.copy:
        mov     [rsi],al
        inc     rsi
        inc     rdi
        jmp     translate8
.end:
        mov     byte [rsi],0
        ret

include 'tables.inc'
assert w2d-d2w = 128
assert k2d-w2d = 128
assert $-k2d = 128
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES
