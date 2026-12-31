; Boot-only fixture. The synthetic canvas replaces GOP state until halt.
wide_test:
        app_enter
        cld
        xor     r15d,r15d
        cmp     byte [video_avx2],1
        jne     wide_fail
        mov     dword [video_canvas_stride],96
        lea     rax,[wide_shadow]
        mov     [video_shadow_ptr],rax
; CASES
        k64_report wide_ok, wide_fail
        jmp     cpu_halt_forever

; RBP points to canvas, previous shadow, expected shadow, expected
; framebuffer (with padding and guard bytes) and 32 damage rows.
wide_case:
        sub     rsp,40
        inc     r15d
        mov     [rsp+32],edx
        mov     [rsp+36],eax
        mov     [video_canvas_ptr],rbp
        lea     rsi,[rbp+3072]
        lea     rdi,[wide_shadow]
        mov     ecx,3072/8
        rep     movsq
        lea     rdi,[wide_output]
        mov     rax,0x7777777777777777
        mov     ecx,4160/8
        rep     stosq
        lea     rsi,[rbp+9216+4160]
        lea     rdi,[video_damage_rows]
        mov     ecx,1024/8
        rep     movsq
        vmovdqu ymm9,[rbp]
        vmovdqu ymm10,[rbp+32]
        vmovdqu ymm11,[rbp+64]
        mov     dword [wide_count],0
        mov     dword [wide_bulk],0
        mov     byte [video_frame_avx2_used],0
        xor     r12d,r12d
        mov     r13d,32
        xor     r14d,r14d
        call    video_native_range
        sfence
        cmp     r14d,ebx
        jne     wide_fail
        ; Simulate a full ring. Place the opposite bit at the next
        ; slot and check both replacement and preservation of neighbors.
        mov     qword [video_frame_count],127
        mov     rax,0xa5a5a5a5a5a5a5a5
        cmp     dword [rsp+32],0
        je      @f
        btr     rax,63
@@:
        mov     [video_frame_avx2_mask],rax
        btc     rax,63
        mov     rbx,rax
        call    video_frame_record
        cmp     [video_frame_avx2_mask],rbx
        jne     wide_fail
        mov     edx,[rsp+32]
        mov     eax,[rsp+36]
        cmp     [wide_bulk],eax
        jne     wide_fail
        cmp     [wide_count],edx
        jne     wide_fail
        vmovdqu [wide_saved],ymm9
        vmovdqu [wide_saved+32],ymm10
        vmovdqu [wide_saved+64],ymm11
        lea     rdi,[wide_saved]
        mov     rsi,rbp
        mov     ecx,96/8
        repe cmpsq
        jne     wide_fail
        lea     rsi,[rbp+6144]
        lea     rdi,[wide_shadow]
        mov     ecx,3072/8
        repe cmpsq
        jne     wide_fail
        lea     rdi,[wide_output]
        mov     ecx,4160/8
        repe cmpsq
        jne     wide_fail
        add     rsp,40
        ret
wide_fail:
        mov     rcx,r15
        mov     edx,CPU_PUTHEX_DIGITS
        call    cpu_com1_puthex
        k64_report wide_bad, wide_fail
        jmp     cpu_halt_forever
wide_ok db 'WIDE-OK',13,10,0
wide_bad db ' WIDE-FAIL',13,10,0
