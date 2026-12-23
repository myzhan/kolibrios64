; Native port of programs/other/outdated/mixer/mixer.asm.
; Keep the six banks, five presets and both Sound Blaster scales.
WINDOW_CLIENT_WIDTH = 195
WINDOW_CLIENT_HEIGHT = 140-24
DEMO_X = 100
DEMO_Y = 100
include '../common/rgb-demo.inc'
include '../common/text6.inc'

BUTTON = 0x5577c8
SELECTED = 0x92c4ff
DISABLED = 0x333947
FIRST_X = 10
FIRST_Y = 35-24
MODE_Y = 120-24

virtual at RGB_DATA_END
levels rd 3
profile rd 1
digits rb 3
end virtual

main:
        set_native_caption caption
refresh:
        mov     esi,PCM_VOLUME_GET
        call    volume
        mov     rdx,rax
        shr     rdx,32
        test    edx,edx
        jz      .master
        xor     eax,eax                ; muted
.master:
        mov     [levels],eax
        mov     esi,PCM_CD_GET
        call    volume
        mov     [levels+4],eax
        mov     esi,PCM_MIXER_GET
        xor     edx,edx
        call    volume
        test    rax,rax
        js      .wave
        mov     rdx,rax
        shr     rdx,32
        add     eax,edx                ; show the mean of independent channels
        shr     eax,1
.wave:
        mov     [levels+8],eax
        call    draw
wait_input:
        mov     edi,EVENT_MASK or EVENT_PCM_VOLUME
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,eax
        jle     quit
        test    eax,EVENT_KEY
        jnz     key
        test    eax,EVENT_POINTER
        jz      refresh
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      wait_input
        movzx   ebx,ax
        shr     eax,16
        cmp     eax,MODE_Y
        jb      .preset
        cmp     eax,MODE_Y+14
        jae     wait_input
        sub     ebx,5
        cmp     ebx,185
        jae     wait_input
        xor     dword [profile],1
        jmp     refresh
.preset:
        sub     eax,FIRST_Y
        cmp     eax,48
        jae     wait_input
        xor     edx,edx
        mov     ecx,10
        div     ecx
        cmp     edx,8
        jae     wait_input
        mov     ebp,eax
        mov     eax,ebx
        sub     eax,FIRST_X
        cmp     eax,90                 ; MPU4/AUX1/AUX2 had no handlers upstream
        jae     wait_input
        xor     edx,edx
        mov     ecx,30
        div     ecx
        cmp     edx,22
        jae     wait_input
        mov     r12d,eax
        lea     rdi,[levels]
        cmp     dword [rdi+r12*4],0
        jl      wait_input
        call    presets
        movzx   edx,byte [rsi+rbp]
        test    r12d,r12d
        jnz     .device
        xor     r10d,r10d
        test    edx,edx
        setz    r10b                   ; level 0 alone is still audible
        mov     esi,PCM_VOLUME_SET
        jmp     .set
.device:
        mov     esi,PCM_CD_SET
        cmp     r12d,1
        je      .set
        ; The session mixer exposes relative steps. Read both channels after
        ; each change because AC97 links them, while HDA keeps them separate.
        mov     ebp,edx
        mov     ebx,2*PCM_MIXER_MAX
        xor     edx,edx
        mov     esi,PCM_MIXER_GET
.step:
        call    volume
        test    rax,rax
        js      refresh
        xor     edx,edx
        cmp     eax,ebp
        jne     .adjust
        shr     rax,32
        inc     edx
        cmp     eax,ebp
        je      refresh
.adjust:
        mov     esi,PCM_MIXER_DOWN
        ja      .next
        mov     esi,PCM_MIXER_UP
.next:
        dec     ebx                     ; bound retries if another client adjusts too
        jns     .step
        jmp     refresh
.set:
        call    volume
        jmp     refresh

key:
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,1
        je      quit
        jmp     wait_input

volume:
        mov     edi,SYSTEM_PCM_VOLUME
        mov     eax,SYS_SYSTEM
        syscall
        ret

; R12D = bank. Select the five descending levels for the current scale.
presets:
        lea     rsi,[master]
        test    r12d,r12d
        jz      .mode
        lea     rsi,[channel]
.mode:
        imul    eax,[profile],5
        add     rsi,rax
        ret

draw:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0
        xor     r12d,r12d
        mov     r13d,FIRST_X
.bank:
        mov     r14d,-1
        cmp     r12d,3
        jae     .column
        lea     rax,[levels]
        mov     r14d,[rax+r12*4]
.column:
        call    presets
        mov     r15,rsi
        xor     ebp,ebp
.row:
        mov     ebx,DISABLED
        test    r14d,r14d
        js      .box
        mov     ebx,BUTTON
        movzx   eax,byte [r15+rbp]
        cmp     eax,r14d
        jne     .box
        mov     ebx,SELECTED
.box:
        imul    eax,ebp,10
        add     eax,FIRST_Y
        canvas_box r13d,eax,22,8,ebx
        inc     ebp
        cmp     ebp,5
        jb      .row
        lea     rsi,[unavailable]
        mov     ebx,0x808080
        test    r14d,r14d
        js      .value
        mov     eax,r14d
        lea     rdi,[digits]
        call    format_decimal
        lea     rsi,[digits]
        mov     ebx,0xffffff
.value:
        lea     r8,[frame+65*STRIDE+5*4]
        lea     r8,[r8+r13*4]
        call    draw_text6
        add     r13d,30
        inc     r12d
        cmp     r12d,6
        jb      .bank
        lea     rsi,[names]
        lea     r8,[frame+(104-24)*STRIDE+10*4]
        mov     ebx,0xffffff
        call    draw_text6
        canvas_box 5,MODE_Y,185,14,BUTTON
        lea     rsi,[card1]
        cmp     dword [profile],0
        je      .label
        lea     rsi,[card2]
.label:
        lea     r8,[frame+(123-24)*STRIDE+14*4]
        call    draw_text6
        jmp     present_canvas

; Original presets 15/11/7/3/0 and 255/200/150/50/0,
; rescaled to the native 0..10 and 0..31 ranges with nearest rounding.
master db 10,7,5,2,0, 10,8,6,2,0
channel db 31,23,14,6,0, 31,24,18,6,0
caption db 'MIXER'
.end:
names db 'MAIN  CD  WAVE MPU4 AUX1 AUX2',0
card1 db 'SOUND BLASTER 16 - MIXER I',0
card2 db 'SOUND BLASTER 16 - MIXER II',0
unavailable db '--',0
font6 file '../../kernel/desktop/assets/classic-font.raw'
