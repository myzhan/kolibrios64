; A single BSP syscall samples the high pool. The same test runs with
; no high pool at all, where every operation must use low memory.
macro expect_pages count, step
        mov     qword [status],step
        mov     edi,SYSTEM_HIGH_MEMORY
        call    system
        mov     rax,[before]
        sub     rax,rdx
if defined HIGH_RAM
        cmp     rax,(count)*4096
else
        test    rax,rax
end if
        jne     finish
end macro

macro process_op operation
        mov     edi,operation
        mov     eax,10
        syscall
        test    rax,rax
        js      finish
end macro

        mov     qword [status],10
        mov     esi,3*4096
        process_op PROCESS_RING_ALLOC
        mov     [ring],rax
        mov     dword [rax+3*4096-2],'roll'
        cmp     word [rax],'ll'
        jne     finish
        expect_pages 3,11
        mov     esi,0x604030
        mov     edx,PROCESS_SHARED_CREATE
        process_op PROCESS_SHARED_OPEN
        mov     [shared_page],rax
        mov     qword [rax],123
        expect_pages 4,12
        mov     esi,0x604031
        mov     edx,PROCESS_REGION_CREATE or PROCESS_REGION_WRITE
        mov     r10d,1024*1024           ; compact 256-page view
        process_op PROCESS_REGION_OPEN
        mov     [region],rax
        mov     rdi,rax
        mov     rax,'K64-POOL'
        mov     ecx,1024*1024/8
        rep stosq
        expect_pages 261,13
        lea     rsi,[status]
        process_op PROCESS_FUTEX_CREATE
        jz      finish
        mov     [futex],rax
        expect_pages 262,14
        process_op PROCESS_PIPE_CREATE
        mov     [pipe_in],rax
        mov     [pipe_out],rdx
        expect_pages 264,15
        process_op PROCESS_SOCKET_PAIR
        mov     [socket_in],rax
        mov     [socket_out],rdx
        expect_pages 265,16
        mov     rsi,[socket_out]
        mov     rdx,[region]
        mov     r10d,8193
        xor     r8d,r8d
        process_op PROCESS_PIPE_WRITE
        cmp     eax,8193
        jne     finish
        expect_pages 268,17
        mov     edi,SYSTEM_CLIP_PUSH
        mov     rsi,[region]
        mov     edx,8192
        mov     r10d,CLIPBOARD_RAW
        call    system
        test    rax,rax
        jnz     finish
        expect_pages 271,18
        mov     edi,SYSTEM_CLIP_READ
        xor     esi,esi
        mov     rdx,[ring]
        mov     r10d,8192
        call    system
        cmp     eax,8192
        jne     finish
        mov     rdi,[ring]
        mov     rax,'K64-POOL'
        mov     ecx,8192/8
        repe scasq
        jne     finish
        include 'highmem-tmpdisk.inc'
        mov     edi,SYSTEM_CLIP_POP
        call    system
        test    rax,rax
        jnz     finish
        mov     rsi,[socket_in]
        process_op PROCESS_PIPE_CLOSE
        mov     rsi,[socket_out]
        process_op PROCESS_PIPE_CLOSE
        mov     rsi,[pipe_out]
        process_op PROCESS_PIPE_CLOSE
        mov     rsi,[pipe_in]
        process_op PROCESS_PIPE_CLOSE
        mov     rsi,[futex]
        process_op PROCESS_FUTEX_DESTROY
        mov     rsi,[region]
        process_op PROCESS_REGION_CLOSE
        mov     rsi,[shared_page]
        cmp     qword [rsi],123
        jne     finish
        process_op PROCESS_SHARED_CLOSE
        mov     rsi,[ring]
        process_op PROCESS_RING_FREE
        expect_pages 0,19

        ; One page beyond the directory boundary. Verify both the
        ; 512-entry leaf and its single-entry successor, then reuse.
        mov     esi,0x604031
        mov     edx,PROCESS_REGION_CREATE or PROCESS_REGION_WRITE
        mov     r10d,513*4096
        process_op PROCESS_REGION_OPEN
        mov     [region],rax
        mov     rdi,rax
        xor     eax,eax
        mov     ecx,513*4096/8
        repe scasq
        jne     finish
        mov     rdi,[region]
        mov     rax,'K64-EDGE'
        mov     [rdi+512*4096-4],rax
        cmp     [rdi+512*4096-4],rax
        jne     finish
        expect_pages 515,23
        mov     rsi,[region]
        process_op PROCESS_REGION_CLOSE
        expect_pages 0,24
