optical:
        mov     edx,[drive]
        mov     edi,SYSTEM_OPTICAL_TRAY
        mov     eax,SYS_SYSTEM
        syscall
        ret

; Select the first drive with an audio track. Retain data entries in
; the table: the following data track still bounds the previous audio.
read_cd:
        lea     rax,[define_cdrom]
        call    invalidate
        mov     esi,OPTICAL_TRAY_LIST
        call    optical
        test    eax,eax
        jle     .done
        mov     ebp,eax
        lea     rax,[no_cda]
        mov     [message],rax
.next:
        bsf     edx,ebp
        jz      .done
        btr     ebp,edx
        mov     [drive],edx
        mov     esi,OPTICAL_AUDIO_TOC
        lea     r10,[toc]
        call    optical
        test    rax,rax
        jle     .next
        cmp     eax,99
        ja      .next
        lea     rdi,[toc]
        cmp     byte [rdi+rax*OPTICAL_TRACK_BYTES+OPTICAL_TRACK_NUMBER],0xaa
        jne     .next
        xor     edx,edx
        xor     ecx,ecx
.validate:
        mov     esi,[rdi+OPTICAL_TRACK_FRAME]
        cmp     esi,[rdi+OPTICAL_TRACK_BYTES+OPTICAL_TRACK_FRAME]
        jae     .next
        movzx   esi,byte [rdi+OPTICAL_TRACK_NUMBER]
        dec     esi
        cmp     esi,99
        jae     .next
        test    byte [rdi+OPTICAL_TRACK_CONTROL],OPTICAL_TRACK_DATA
        jnz     .data
        inc     edx
.data:
        add     rdi,OPTICAL_TRACK_BYTES
        inc     ecx
        cmp     ecx,eax
        jb      .validate
        test    edx,edx
        jz      .next
        mov     [count],eax
        mov     qword [message],0
.done:
        ret

invalidate:
        mov     [message],rax
        mov     dword [count],0
        mov     dword [selected],-1
        mov     dword [first_visible],0
        mov     dword [state],STOPPED
        mov     dword [position],0
        mov     dword [track_frames],0
        mov     dword [shuffle_left],0
        ret

playback_error:
        cmp     rax,-6
        je      .unsupported
        cmp     rax,-7
        je      .media
        cmp     rax,-3
        je      .media
        lea     rax,[play_failed]
        jmp     invalidate
.media:
        lea     rax,[no_cda]
        jmp     invalidate
.unsupported:
        lea     rax,[unsupported]
        jmp     invalidate

; EAX = zero-based TOC index. Subtract before converting frames to
; seconds so the 150-frame lead-in and fractional boundaries cancel.
select_track:
        mov     [selected],eax
        lea     rdx,[toc]
        lea     rdx,[rdx+rax*OPTICAL_TRACK_BYTES]
        mov     ecx,[rdx+OPTICAL_TRACK_BYTES+OPTICAL_TRACK_FRAME]
        sub     ecx,[rdx+OPTICAL_TRACK_FRAME]
        mov     [track_frames],ecx
        mov     dword [position],0
        xor     edx,edx
        mov     ecx,PAGE_TRACKS
        div     ecx
        imul    eax,PAGE_TRACKS
        mov     [first_visible],eax
        ret

play_acd:
        cmp     dword [state],PLAYING
        je      .pause
        cmp     dword [state],PAUSED
        je      .resume
        cmp     dword [count],0
        jne     .available
        call    read_cd
        cmp     dword [count],0
        je      .done
.available:
        cmp     dword [selected],-1
        jne     .start
        lea     rdi,[toc]
        xor     eax,eax
.first:
        test    byte [rdi+rax*OPTICAL_TRACK_BYTES+OPTICAL_TRACK_CONTROL],OPTICAL_TRACK_DATA
        jz      .select
        inc     eax
        cmp     eax,[count]
        jb      .first
        ret
.select:
        call    select_track
.start:
        call    renew_shuftab
        xor     r8d,r8d
        jmp     play_from
.pause:
        mov     esi,OPTICAL_AUDIO_PAUSE
        call    optical
        test    rax,rax
        js      playback_error
        mov     dword [state],PAUSED
.done:
        ret
.resume:
        mov     esi,OPTICAL_AUDIO_RESUME
        call    optical
        test    rax,rax
        js      playback_error
        mov     r8d,[position]
        jmp     start_clock

play_from:
        mov     eax,[selected]
        lea     rdi,[toc]
        movzx   r10d,byte [rdi+rax*OPTICAL_TRACK_BYTES+OPTICAL_TRACK_NUMBER]
        mov     esi,OPTICAL_AUDIO_PLAY
        push    r8
        call    optical
        pop     r8
        test    rax,rax
        js      playback_error
start_clock:
        mov     [start_frame],r8d
        mov     [position],r8d
        mov     dword [state],PLAYING
        call    uptime
        mov     [start_tick],rdx
        ret

stop_playing:
        cmp     dword [state],STOPPED
        je      .reset
        mov     esi,OPTICAL_AUDIO_STOP
        call    optical
        test    rax,rax
        js      playback_error
.reset:
        mov     dword [state],STOPPED
        mov     dword [position],0
        jmp     renew_shuftab

; RDX = tick count from the event wait. Convert the entire interval
; from one anchor, including after a seek or pause, without per-tick drift.
current_trk_time:
        sub     rdx,[start_tick]
        imul    rax,rdx,OPTICAL_FRAMES_PER_SECOND
        xor     edx,edx
        mov     ecx,EVENT_TICKS_PER_SECOND
        div     rcx
        mov     ecx,[start_frame]
        add     rax,rcx
        mov     ecx,[track_frames]
        cmp     rax,rcx
        jae     .end
        mov     [position],eax
        xor     edx,edx
        mov     ecx,OPTICAL_FRAMES_PER_SECOND
        div     ecx
        ret
.end:
        mov     edi,1
        call    advance
        jnc     .changed
        call    stop_playing
.changed:
        mov     eax,-1
        ret

; EDI = direction. Carry means natural end of playlist. Next/Back
; honour repeat mode, and Back is inactive during a shuffle round.
advance:
        cmp     dword [mode],SHUFFLE_DISK
        je      .shuffle
        mov     eax,[selected]
        cmp     dword [mode],REPEAT_TRACK
        je      .select
        lea     rsi,[toc]
.next:
        add     eax,edi
        cmp     eax,[count]
        jb      .check
        cmp     dword [mode],REPEAT_DISK
        jne     .end
        xor     eax,eax
        test    edi,edi
        jns     .check
        mov     eax,[count]
        dec     eax
.check:
        test    byte [rsi+rax*OPTICAL_TRACK_BYTES+OPTICAL_TRACK_CONTROL],OPTICAL_TRACK_DATA
        jnz     .next
        jmp     .select
.shuffle:
        test    edi,edi
        js      .end
        cmp     dword [shuffle_left],0
        je      .end
        call    uptime
        mov     eax,edx
        ror     eax,16
        xor     edx,edx
        div     dword [shuffle_left]
        lea     rdi,[shuftab]
        movzx   eax,byte [rdi+rdx]
        dec     dword [shuffle_left]
        mov     ecx,[shuffle_left]
        mov     cl,[rdi+rcx]
        mov     [rdi+rdx],cl
.select:
        call    select_track
        cmp     dword [state],STOPPED
        je      .done
        xor     r8d,r8d
        call    play_from
.done:
        clc
        ret
.end:
        stc
        ret

renew_shuftab:
        lea     rsi,[toc]
        lea     rdi,[shuftab]
        xor     eax,eax
        xor     ecx,ecx
.next:
        cmp     eax,[count]
        jae     .done
        cmp     eax,[selected]
        je      .skip
        test    byte [rsi+rax*OPTICAL_TRACK_BYTES+OPTICAL_TRACK_CONTROL],OPTICAL_TRACK_DATA
        jnz     .skip
        mov     [rdi+rcx],al
        inc     ecx
.skip:
        inc     eax
        jmp     .next
.done:
        mov     [shuffle_left],ecx
        ret

uptime:
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        ret
