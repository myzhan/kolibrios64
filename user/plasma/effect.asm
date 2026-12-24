; Native port of programs/demos/PlasmaEffect/PlasmaEffect.asm (JWasm).
; The original Plasma demo uses a separate algorithm and window.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

include '../common/system.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/window.inc'

virtual at 0x100600000
upload rd 65536
upload_end:
palette rd 256
phase_i rb 1
phase_j rb 1
saver rb 1
saver_sequence rq 1
end virtual

start:
        cld
        cmp     dword [rdi],'@ss'
        sete    byte [saver]
        call    saver_arm
        call    acquire_stripes
        mov     byte [phase_i],50
        mov     byte [phase_j],90
        lea     rdi,[palette]
        xor     ecx,ecx
.palette:
        mov     eax,ecx
        and     eax,127
        cmp     ecx,128
        jae     .warm
        cmp     eax,63
        jbe     .cool
        xor     eax,127
.cool:
        imul    eax,0x010204
        jmp     .store
.warm:
        ; Keep the original 189/190 boundary and clamp red to 255.
        cmp     eax,61
        jbe     .scale
        xor     eax,127
.scale:
        imul    eax,0x040102
        cmp     eax,0xffffff
        jbe     .store
        and     eax,65535
        or      eax,0xff0000
.store:
        stosd
        inc     ecx
        cmp     ecx,256
        jb      .palette
        xor     r13d,r13d
.wait:
        mov     edi,EVENT_KEY
        mov     esi,r13d
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_KEY
        jz      .render
        mov     eax,SYS_READ_KEY
        syscall
        test    dl,128
        jz      quit
        xor     r13d,r13d
        jmp     .wait
.render:
        ; Deduct rendering time from a two-tick (50 FPS) frame budget.
        lea     r13,[rdx+2]
        call    saver_check
        dec     byte [phase_i]
        add     byte [phase_j],2
        call    present_stripes
        mov     edi,EVENT_KEY
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        sub     r13,rdx
        jns     .wait
        xor     r13d,r13d
        jmp     .wait

render_row:
        lea     rsi,[sine]
        lea     r9,[palette]
        movzx   eax,byte [phase_i]
        add     eax,ebp
        movzx   eax,al
        movzx   ecx,byte [rsi+rax]
        movzx   eax,byte [phase_j]
        movzx   eax,byte [rsi+rax]
        add     eax,ebp
        movzx   eax,al
        mov     dl,[rsi+rax]
        mov     r8,rdi
        mov     r10d,256
        cmp     r14d,r10d
        cmovb   r10d,r14d
.pixel:
        mov     al,[rsi+rcx]
        add     al,dl
        movzx   eax,al
        mov     eax,[r9+rax*4]
        stosd
        inc     cl
        dec     r10d
        jnz     .pixel
        ; Both sine lookups are modulo 256. Repeat the horizontal tile.
        mov     ecx,r14d
        sub     ecx,256
        jbe     .done
        mov     rsi,r8
        rep movsd
.done:
        ret
include '../common/fullscreen-stripes.inc'

; Exact SinTab values from the JWasm demo.
sine:
        db 128, 131, 134, 137, 141, 144, 147, 150, 153, 156, 159, 162, 165, 168, 171, 174
        db 177, 180, 183, 186, 189, 191, 194, 197, 199, 202, 205, 207, 209, 212, 214, 217
        db 219, 221, 223, 225, 227, 229, 231, 233, 235, 236, 238, 240, 241, 243, 244, 245
        db 246, 248, 249, 250, 251, 252, 252, 253, 254, 254, 255, 255, 255, 255, 255, 255
        db 255, 255, 255, 255, 255, 255, 254, 254, 253, 253, 252, 251, 250, 249, 248, 247
        db 246, 245, 243, 242, 240, 239, 237, 236, 234, 232, 230, 228, 226, 224, 222, 220
        db 218, 215, 213, 211, 208, 206, 203, 201, 198, 195, 193, 190, 187, 184, 181, 179
        db 176, 173, 170, 167, 164, 161, 158, 155, 152, 148, 145, 142, 139, 136, 133, 130
        db 126, 123, 120, 117, 114, 111, 108, 104, 101,  98,  95,  92,  89,  86,  83,  80
        db  77,  75,  72,  69,  66,  63,  61,  58,  55,  53,  50,  48,  45,  43,  41,  38
        db  36,  34,  32,  30,  28,  26,  24,  22,  20,  19,  17,  16,  14,  13,  11,  10
        db   9,   8,   7,   6,   5,   4,   3,   3,   2,   2,   1,   1,   0,   0,   0,   0
        db   0,   0,   0,   1,   1,   1,   2,   2,   3,   4,   4,   5,   6,   7,   8,  10
        db  11,  12,  13,  15,  16,  18,  20,  21,  23,  25,  27,  29,  31,  33,  35,  37
        db  39,  42,  44,  47,  49,  51,  54,  57,  59,  62,  65,  67,  70,  73,  76,  79
        db  82,  85,  88,  91,  94,  97, 100, 103, 106, 109, 112, 115, 119, 122, 125, 128
assert $-sine = 256
