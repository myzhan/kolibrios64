.advance:
        mov     rax, [clock_tick]
        sub     rax, [last_tick]
        cmp     rax, 100
        jb      .step
        mov     ecx, eax
        imul    eax, [frames], 100
        xor     edx, edx
        div     ecx
        lea     rdi, [fps_text]
        call    format_decimal
        mov     rax, [clock_tick]
        mov     [last_tick], rax
        mov     dword [frames], 0
.step:
        ; Original FPS helper returns elapsed centiseconds since the last frame.
        mov     rax, [clock_tick]
        mov     rdx, [previous_frame]
        mov     [previous_frame], rax
        test    rdx, rdx
        cmovz   rdx, rax
        sub     rax, rdx
        cvtsi2ss xmm0, rax
        mulss   xmm0, [step_angle]
        addss   xmm0, [step_base]
        addss   xmm0, [rotation]
        comiss  xmm0, [turn]
        jb      .store
        subss   xmm0, [turn]
.store:
        movss   [rotation], xmm0
        jmp     .paint
