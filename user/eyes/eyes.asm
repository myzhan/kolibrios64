; Native port of Nikita Lesnikov's Eyes, using the original gray eye bitmap.
WINDOW_CLIENT_WIDTH = 128
WINDOW_CLIENT_HEIGHT = 30
DEMO_X = (1024 - WINDOW_CLIENT_WIDTH) / 2
DEMO_Y = 32
include '../common/rgb-demo.inc'

virtual at RGB_DATA_END
mouse_x rd 1
mouse_y rd 1
end virtual

main:
        mov     dword [mouse_x], -65536
.track:
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_POINTER_CLIENT
        syscall
        test    rax, rax
        js      .wait
        movsx   r14d, ax
        sar     eax, 16
        imul    eax, CLIENT_W
        cdq
        movzx   ecx, r8w
        idiv    ecx
        mov     ebx, eax
        imul    eax, r14d, CLIENT_H
        cdq
        shr     r8d, 16
        idiv    r8d
        cmp     ebx, [mouse_x]
        jne     .draw
        cmp     eax, [mouse_y]
        je      .wait
.draw:
        mov     [mouse_x], ebx
        mov     [mouse_y], eax
        lea     rdi, [frame]
        mov     eax, COLOR_BACK
        mov     ecx, CLIENT_W * CLIENT_H
        rep stosd
        lea     rsi, [skin + 25]
        lea     rdi, [frame + (CLIENT_W - 60) / 2 * 4]
        mov     edx, 30
.row:
        mov     ecx, 30
.pixel:
        movzx   eax, byte [rsi]
        inc     rsi
        cmp     al, 255
        je      .outside
        imul    eax, 0x010101
        mov     [rdi], eax
        mov     [rdi + 30*4], eax
.outside:
        add     rdi, 4
        dec     ecx
        jnz     .pixel
        add     rdi, (CLIENT_W - 30) * 4
        dec     edx
        jnz     .row
        mov     ebp, (CLIENT_W - 60) / 2 + 15
        call    pupil
        add     ebp, 30
        call    pupil
        call    present_canvas
.wait:
        mov     edi, EVENT_MASK
        mov     esi, 3
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     ebx, eax
        test    eax, EVENT_KEY
        jz      .pointer
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      quit
.pointer:
        test    ebx, EVENT_POINTER
        jz      .track
        mov     eax, SYS_POLL
        mov     edi, POLL_CLIENT
        syscall
        test    edx, POLL_PRESS
        jz      .track
        movzx   ecx, ax
        sub     ecx, (CLIENT_W - 60) / 2
        cmp     ecx, 60
        jae     .track
        shr     eax, 16
        cmp     eax, CLIENT_H
        jae     .track
        imul    eax, 30
        cmp     ecx, 30
        jb      .hit
        sub     ecx, 30
.hit:
        add     eax, ecx
        lea     rsi, [skin + 25]
        cmp     byte [rsi + rax], 255
        je      .track
        jmp     quit

; Divide the signed displacement by max(1, floor(distance) / 7).
pupil:
        mov     r8d, [mouse_x]
        sub     r8d, ebp
        mov     r9d, [mouse_y]
        sub     r9d, 15
        mov     eax, r8d
        imul    eax, eax
        mov     ecx, r9d
        imul    ecx, ecx
        add     eax, ecx
        cvtsi2sd xmm0, eax
        sqrtsd  xmm0, xmm0
        cvttsd2si eax, xmm0
        xor     edx, edx
        mov     ecx, 7
        div     ecx
        mov     ecx, 1
        cmp     eax, ecx
        cmova   ecx, eax
        mov     eax, r8d
        cdq
        idiv    ecx
        lea     edi, [ebp + eax - 2]
        mov     eax, r9d
        cdq
        idiv    ecx
        lea     esi, [eax + 13]
        mov     edx, 4
        mov     r8d, 4
        xor     ecx, ecx
        jmp     fill_box
skin:
        file 'eyes.raw'
