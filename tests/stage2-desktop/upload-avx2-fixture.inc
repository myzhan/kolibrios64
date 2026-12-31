; Each row starts 1, 2 or 3 bytes before a page break. Alias the
; high page first, then the low page. Neither alias is contiguous.
wide_upload:
        app_enter
        mov     dword [app_upload_width],1100
        mov     dword [app_upload_pitch],1112
        mov     qword [app_upload_source],2*8193+4093
        mov     qword [app_upload_step],-8193
        lea     rax,[wide_upload_dst+4]
        mov     [app_upload_target],rax
        lea     rax,[wide_upload_clean-window_dirty]
        mov     [app_window_running],rax
        lea     rax,[app_upload_pages]
        mov     [app_upload_stripes],rax
        lea     rcx,[wide_upload_pages]
        lea     rdx,[rcx+4096]
        repeat 3,n:0
                mov     [rax+n*16],rdx
                mov     [rax+n*16+8],rcx
        end repeat
.again:
        lea     rsi,[wide_upload_initial]
        lea     rdi,[wide_upload_dst]
        mov     ecx,3344/8
        rep     movsq
        repeat 6,n:0
                vmovdqu ymm#n,[wide_cases+n*32]
        end repeat
        xor     r12d,r12d
        mov     r13d,3
        xor     r14d,r14d
        call    app_upload_range
        repeat 6,n:0
                vmovdqu [wide_saved+n*32],ymm#n
        end repeat
        lea     rsi,[wide_saved]
        lea     rdi,[wide_cases]
        mov     ecx,192/8
        repe    cmpsq
        jne     wide_fail
        cmp     r14d,3*1100
        jne     wide_fail
        lea     rsi,[wide_upload_dst]
        lea     rdi,[wide_upload_expected]
        mov     ecx,3344/8
        repe    cmpsq
        jne     wide_fail
        lea     rsi,[app_upload_bands]
        mov     ecx,48/8
        repe    cmpsq
        jne     wide_fail
        cmp     dword [wide_upload_groups],3*16
        jne     wide_fail
        cmp     byte [video_avx2],0
        je      .done
        mov     byte [video_avx2],0
        jmp     .again
.done:
        mov     byte [video_avx2],1
        app_leave
        ret
