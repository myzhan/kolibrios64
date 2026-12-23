; SDL 1.2 callback worker. CREATE_IDENTIFIED enters with no return address.
sdl_audio_entry:
        cld
        and     rsp,-16
        call    sdl_audio_worker
        mov     edi,3  ; PROCESS_THREAD_EXIT
        mov     eax,10
        syscall
        ud2
