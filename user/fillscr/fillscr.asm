; Native FillScr. Set a stretched, session-local desktop background.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

include '../common/system.inc'
include '../common/screen.inc'

SYS_EXIT = 0
; Even the stock 6x6 grid exceeds 127 bytes. One argument page also
; accommodates 16x16 full-width decimal RGB triples with spaces.
TILE_LIMIT = 16
RANDOM_SIDE = 6
COLOR_LIMIT = TILE_LIMIT * TILE_LIMIT

virtual at 0x100600000
pixels rd COLOR_LIMIT
end virtual

start:
        cld
        mov     rsi,rdi
        lea     rdi,[pixels]
        call    skip_spaces
        cmp     byte [rsi],'r'
        jne     .parse
        cmp     word [rsi+1],'nd'
        jne     .invalid
        add     rsi,3
        call    skip_spaces
        cmp     byte [rsi],0
        jne     .invalid
        rdtsc
        xor     eax,edx
        mov     ecx,RANDOM_SIDE * RANDOM_SIDE
.random:
        imul    eax,eax,1664525
        add     eax,1013904223
        mov     edx,eax
        shr     edx,8
        mov     [rdi],edx
        add     rdi,4
        loop    .random
        mov     ebx,RANDOM_SIDE
        jmp     .apply
.parse:
        xor     r12d,r12d
.color:
        xor     r13d,r13d
        mov     r14d,3
.component:
        call    skip_spaces
        xor     eax,eax
        xor     ecx,ecx
.digit:
        movzx   edx,byte [rsi]
        sub     edx,'0'
        cmp     edx,9
        ja      .delimiter
        imul    eax,eax,10
        add     eax,edx
        cmp     eax,255
        ja      .invalid
        inc     rsi
        inc     ecx
        cmp     ecx,3
        jbe     .digit
        jmp     .invalid
.delimiter:
        test    ecx,ecx
        jz      .invalid
        shl     r13d,8
        or      r13d,eax
        call    skip_spaces
        dec     r14d
        jz      .complete
        cmp     byte [rsi],','
        jne     .invalid
        inc     rsi
        jmp     .component
.complete:
        mov     eax,r13d
        stosd
        inc     r12d
        cmp     byte [rsi],0
        je      .size
        cmp     byte [rsi],','
        jne     .invalid
        inc     rsi
        call    skip_spaces
        cmp     byte [rsi],0
        je      .size                  ; accept a trailing comma
        cmp     r12d,COLOR_LIMIT
        jb      .color
        jmp     .invalid
.size:
        mov     ebx,TILE_LIMIT
.fit:
        mov     eax,ebx
        imul    eax,ebx
        cmp     eax,r12d
        jbe     .apply
        dec     ebx
        jmp     .fit
.apply:
        mov     edx,ebx
        shl     edx,16
        or      edx,ebx
        lea     rsi,[pixels]
        mov     edi,SYSTEM_BACKGROUND
        mov     r10d,BACKGROUND_STRETCH
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,eax
        jmp     .exit
.invalid:
        mov     edi,1
.exit:
        mov     eax,SYS_EXIT
        syscall
        ud2

skip_spaces:
        cmp     byte [rsi],' '
        je      .next
        cmp     byte [rsi],9
        jne     .end
.next:
        inc     rsi
        jmp     skip_spaces
.end:
        ret
