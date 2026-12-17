; MMC CD-DA commands. Only kernel-constructed packets reach the selected
; IDE/AHCI transport. No filesystem or READ CAPACITY is needed for CD-DA.
ATAPI_CD_TRACKS = 99
ATAPI_CD_TABLE_BYTES = (ATAPI_CD_TRACKS+1)*8
ATAPI_CD_FPS = 75
assert ATAPI_CD_TABLE_BYTES+4 <= ATAPI_BLOCK_BYTES

; RCX = packet, RDX = response or zero, R8D = allocation length. An
; unsupported player command must not invalidate a mounted data disc.
atapi_audio_packet:
        sub     rsp,40
        call    qword [ata_packet_exec]
        test    eax,eax
        jz      .out
        call    atapi_request_sense
        cmp     eax,5                   ; illegal request
        je      .unsupported
        cmp     eax,2                   ; drive not ready / no medium
        je      .empty
        cmp     eax,6                   ; unit attention
        je      .changed
        mov     eax,BLK_EIO
        jmp     .out
.empty:
        call    atapi_media_failed
        mov     eax,BLK_ENOENT
        jmp     .out
.changed:
        call    atapi_media_failed
        mov     eax,BLK_ENOTREADY
        jmp     .out
.unsupported:
        mov     eax,BLK_ENOTSUP
.out:
        add     rsp,40
        ret

; Read format 0 with MSF addresses. Request the header first because
; both transports require an exact transfer count. Check it again after
; the full read and compact the validated descriptors in the same buffer.
; EAX = number of tracks (not counting lead-out), or negative status.
atapi_audio_toc:
        blk_enter
        sub     rsp,16
        mov     qword [rsp+32],0
        mov     qword [rsp+40],0
        mov     word [rsp+32],ATAPI_MMC_READ_TOC or (2 shl 8)
        mov     byte [rsp+40],4
        lea     rbx,[atapi_payload]
        lea     rcx,[rsp+32]
        mov     rdx,rbx
        mov     r8d,4
        call    atapi_audio_packet
        test    eax,eax
        jnz     .out
        mov     r12d,[rbx]
        movzx   r13d,byte [rbx+2]
        movzx   r14d,byte [rbx+3]
        test    r13d,r13d
        jz      .bad
        cmp     r14d,ATAPI_CD_TRACKS
        ja      .bad
        sub     r14d,r13d
        jb      .bad
        inc     r14d
        lea     r8d,[r14*8+12]
        movzx   eax,word [rbx]
        xchg    al,ah
        add     eax,2
        cmp     eax,r8d
        jne     .bad
        xchg    al,ah
        mov     [rsp+39],ax
        lea     rcx,[rsp+32]
        mov     rdx,rbx
        call    atapi_audio_packet
        test    eax,eax
        jnz     .out
        cmp     [rbx],r12d
        jne     .bad
        mov     rdi,rbx
        lea     rsi,[rbx+4]
        xor     ebp,ebp
.next:
        movzx   edx,byte [rsi+1]
        and     edx,0xf0
        cmp     edx,0x10                ; ADR 1 describes a track position
        jne     .bad
        movzx   edx,byte [rsi+1]
        and     edx,15                  ; only CONTROL, not ADR
        mov     ecx,0xaa
        cmp     ebp,r14d
        je      .number
        lea     ecx,[r13+rbp]
.number:
        cmp     cl,[rsi+2]
        jne     .bad
        movzx   eax,byte [rsi+5]
        imul    eax,60
        movzx   r8d,byte [rsi+6]
        cmp     r8d,60
        jae     .bad
        add     eax,r8d
        imul    eax,ATAPI_CD_FPS
        movzx   r8d,byte [rsi+7]
        cmp     r8d,ATAPI_CD_FPS
        jae     .bad
        add     eax,r8d
        test    ebp,ebp
        jz      .store
        cmp     eax,[rdi-8]
        jbe     .bad
.store:
        mov     [rdi],eax
        shl     edx,8
        or      edx,ecx
        mov     [rdi+4],edx
        add     rsi,8
        add     rdi,8
        inc     ebp
        cmp     ebp,r14d
        jbe     .next
        mov     ecx,ATAPI_CD_TRACKS
        sub     ecx,r14d
        xor     eax,eax
        rep stosq
        mov     eax,r14d
        jmp     .out
.bad:
        mov     eax,BLK_EIO
.out:
        add     rsp,16
        blk_leave
        ret

; RCX = actual track number, RDX = relative start in frames. Always
; re-read the TOC to avoid trusting user-supplied addresses or lengths.
atapi_audio_play:
        blk_enter
        sub     rsp,16
        mov     r12,rcx
        mov     r13,rdx
        dec     rcx
        cmp     rcx,ATAPI_CD_TRACKS
        jae     .invalid
        call    atapi_audio_toc
        test    eax,eax
        js      .out
        lea     rbx,[atapi_payload]
        movzx   ecx,byte [rbx+4]
        sub     r12,rcx
        cmp     r12,rax
        jae     .invalid
        lea     rbx,[rbx+r12*8]
        test    byte [rbx+5],4
        jnz     .invalid
        mov     eax,[rbx+8]
        sub     eax,[rbx]
        cmp     r13,rax
        jae     .invalid
        mov     qword [rsp+32],0x47     ; PLAY AUDIO MSF
        mov     qword [rsp+40],0
        lea     rdi,[rsp+35]
        mov     eax,[rbx]
        add     eax,r13d
        call    .msf
        mov     eax,[rbx+8]
        call    .msf
        lea     rcx,[rsp+32]
        xor     edx,edx
        xor     r8d,r8d
        call    atapi_audio_packet
        jmp     .out
.invalid:
        mov     eax,BLK_EINVAL
.out:
        add     rsp,16
        blk_leave
        ret
.msf:
        xor     edx,edx
        mov     ecx,ATAPI_CD_FPS
        div     ecx
        mov     [rdi+2],dl
        xor     edx,edx
        mov     ecx,60
        div     ecx
        mov     [rdi],al
        mov     [rdi+1],dl
        add     rdi,3
        ret

; ECX = 0 stop, 1 pause, 2 resume.
atapi_audio_control:
        cmp     ecx,2
        ja      .invalid
        shl     ecx,4
        lea     rcx,[atapi_audio_commands+rcx]
        xor     edx,edx
        xor     r8d,r8d
        jmp     atapi_audio_packet
.invalid:
        mov     eax,BLK_EINVAL
        ret
atapi_audio_commands:
        db 0x4e,15 dup 0                ; STOP PLAY/SCAN
        db 0x4b,15 dup 0                ; PAUSE/RESUME
        db 0x4b,7 dup 0,1,7 dup 0
