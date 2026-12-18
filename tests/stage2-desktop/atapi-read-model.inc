; Count production READ(10) packets without replacing the PIO or SATA transport.
; Read blocks 16..18 of each ISO both directly and through 512-byte slices.
atapi_read_probe:
        blk_enter
        cmp     qword [ata_cached_block],-1
        jne     .fail
        ; Retain the small-buffer path for both transports; the SATA
        ; fixture injects an allocation failure on the first mount.
        mov     byte [atapi_fixture_lowmem],1
        mov     dword [atapi_fixture_reads],0
        mov     ecx,64
        lea     rdx,[atapi_fixture_full]
        mov     r8d,12
        call    atapi_read
        test    eax,eax
        jnz     .fail
        cmp     dword [atapi_fixture_reads],2   ; two blocks + trailing block
        jne     .fail
        cmp     dword [atapi_fixture_full+1],'CD00'
        jne     .fail
        xor     ebx,ebx
.slice:
        lea     ecx,[rbx+64]
        mov     edx,ebx
        shl     edx,9
        lea     rdx,[atapi_fixture_sliced+rdx]
        mov     r8d,1
        call    atapi_read
        test    eax,eax
        jnz     .fail
        inc     ebx
        cmp     ebx,4
        jb      .slice
        cmp     dword [atapi_fixture_reads],3   ; four slices share one block
        jne     .fail
        lea     rsi,[atapi_fixture_full]
        lea     rdi,[atapi_fixture_sliced]
        mov     ecx,2048/8
        repe    cmpsq
        jne     .fail
        ; Cached unaligned prefix followed by a batched aligned command.
        mov     ecx,65
        lea     rdx,[atapi_fixture_sliced]
        mov     r8d,11
        call    atapi_read
        test    eax,eax
        jnz     .fail
        cmp     dword [atapi_fixture_reads],4
        jne     .fail
        lea     rsi,[atapi_fixture_full+512]
        lea     rdi,[atapi_fixture_sliced]
        mov     ecx,11*512/8
        repe    cmpsq
        jne     .fail
        ; No out-of-bounds READ(10), even if the prefix is valid.
        mov     rcx,[ata_capacity]
        dec     rcx
        lea     rdx,[atapi_fixture_sliced]
        mov     r8d,2
        call    atapi_read
        cmp     eax,BLK_EOVERFLOW
        jne     .fail
        cmp     dword [atapi_fixture_reads],4
        jne     .fail
        mov     byte [atapi_fixture_lowmem],0
        cmp     qword [ata_packet_exec],atapi_sata_packet
        jne     .events
        ; Compare a full 32-block disc read against independent 2 KiB
        ; packets. The 16-bit transfer limit splits it into 30 + 2.
        xor     ebx,ebx
.small:
        mov     ecx,ebx
        mov     edx,ebx
        shl     edx,9
        lea     rdx,[atapi_fixture_reference+rdx]
        mov     r8d,4
        call    atapi_read
        test    eax,eax
        jnz     .fail
        add     ebx,4
        cmp     ebx,128
        jb      .small
        mov     dword [atapi_fixture_reads],0
        xor     ecx,ecx
        lea     rdx,[atapi_fixture_sliced]
        mov     r8d,128
        call    atapi_read
        test    eax,eax
        jnz     .fail
        cmp     dword [atapi_fixture_reads],2
        jne     .fail
        lea     rsi,[atapi_fixture_reference]
        lea     rdi,[atapi_fixture_sliced]
        mov     ecx,65536/8
        repe    cmpsq
        jne     .fail
        lea     rsi,[.prdt_ok]
        call    com1_puts
        jmp     .events
.prdt_ok db 'K64-SATAPI-PRDT-OK',13,10,0
.events:
        call    atapi_event_probe
        test    eax,eax
        jnz     .fail
        call    atapi_short_probe
        test    eax,eax
        jnz     .fail
        call    atapi_retry_probe
        test    eax,eax
        jnz     .fail
        call    atapi_geometry_probe
        test    eax,eax
        jnz     .fail
        lea     rsi,[atapi_fixture_pio]
        cmp     qword [ata_packet_exec],atapi_pio_packet
        je      .report
        lea     rsi,[atapi_fixture_sata]
        cmp     qword [ata_packet_exec],atapi_sata_packet
        jne     .fail
        jmp     .report
.fail:
        mov     byte [atapi_fixture_lowmem],0
        lea     rsi,[atapi_fixture_error]
.report:
        call    com1_puts
        blk_leave
        ret
atapi_fixture_error db 'K64-ATAPI-READ-FAIL',13,10,0
atapi_fixture_pio   db 'K64-ATAPI-READ-PIO-OK',13,10,0
atapi_fixture_sata  db 'K64-ATAPI-READ-SATA-OK',13,10,0

; Inject CHECK CONDITION before delegating all successful requests to the
; actual optical drive. Exercise one 4096-byte request per case.
; key, ASC, failed commands, total READs, REQUEST SENSEs, stale, single-only
atapi_retry_cases:
        db 3,0x11,2,3,2,0,0           ; two medium errors then data
        db 4,0x44,1,2,1,0,0
        db 11,0x47,1,2,1,0,0
        db 3,0x11,12,10,10,1,0       ; exhaust read budget
        db 6,0x28,1,1,1,1,0          ; unit attention, no replay
        db 2,0x3a,1,1,1,1,0          ; no disc
        db 5,0x21,1,1,1,1,0          ; LBA outside medium
        db 0xff,0,1,1,0,1,0          ; controller offline
        db 0,0,1,1,1,1,0             ; REQUEST SENSE itself fails
        db 5,0x24,1,3,1,0,1          ; retry as two single-block commands
        db 5,0x24,2,2,2,1,1          ; even a single block rejected
atapi_retry_end:

atapi_retry_probe:
        blk_enter
        mov     rbp,[ata_disc_epoch]
        mov     rax,[ata_packet_exec]
        mov     [atapi_fixture_real],rax
        lea     rax,[atapi_retry_packet]
        mov     [ata_packet_exec],rax
        lea     r12,[atapi_retry_cases]
.case:
        mov     [atapi_fixture_case],r12
        mov     word [atapi_fixture_counts],0
        mov     [ata_disc_epoch],rbp
        mov     byte [ata_read_single],0
        mov     byte [ata_packet_failed],0
        mov     qword [ata_cached_block],16
        lea     rdi,[atapi_fixture_sliced]
        mov     ecx,4096/8
        xor     eax,eax
        rep     stosq
        mov     ecx,64
        lea     rdx,[atapi_fixture_sliced]
        mov     r8d,8
        call    atapi_read
        mov     dx,[r12+3]
        cmp     [atapi_fixture_counts],dx
        jne     .fail
        mov     dl,[r12+6]
        cmp     [ata_read_single],dl
        jne     .fail
        movzx   edx,byte [r12+5]
        cmp     [ata_packet_failed],dl
        jne     .fail
        add     rdx,rbp
        cmp     [ata_disc_epoch],rdx
        jne     .fail
        cmp     byte [r12+5],0
        jne     .stale
        test    eax,eax
        jnz     .fail
        lea     rdi,[atapi_fixture_full]
        lea     rsi,[atapi_fixture_sliced]
        mov     ecx,4096/8
        repe    cmpsq
        jne     .fail
        jmp     .next
.stale:
        cmp     eax,BLK_EIO
        jne     .fail
        cmp     qword [ata_cached_block],-1
        jne     .fail
.next:
        add     r12,7
        lea     rax,[atapi_retry_end]
        cmp     r12,rax
        jb      .case
        xor     eax,eax
        jmp     .out
.fail:
        mov     eax,BLK_EIO
.out:
        mov     rdx,[atapi_fixture_real]
        mov     [ata_packet_exec],rdx
        mov     [ata_disc_epoch],rbp
        mov     byte [ata_packet_failed],0
        mov     byte [ata_read_single],0
        mov     qword [ata_cached_block],-1
        blk_leave
        ret

atapi_retry_packet:
        mov     r10,[atapi_fixture_case]
        cmp     byte [rcx],ATAPI_MMC_REQUEST_SENSE
        je      .sense
        cmp     byte [rcx],ATAPI_MMC_READ10
        jne     .invalid
        inc     byte [atapi_fixture_counts]
        mov     al,[atapi_fixture_counts]
        cmp     al,[r10+2]
        ja      .pass
        cmp     byte [r10],0xff
        je      .offline
        mov     eax,BLK_EIO
        ret
.pass:
        jmp     qword [atapi_fixture_real]
.sense:
        inc     byte [atapi_fixture_counts+1]
        cmp     r8d,18
        jne     .invalid
        mov     al,[r10]
        test    al,al
        jz      .offline
        mov     byte [rdx],0x70
        mov     [rdx+2],al
        mov     byte [rdx+7],10
        movzx   eax,byte [r10+1]
        mov     [rdx+12],ax
        xor     eax,eax
        ret
.invalid:
        mov     word [atapi_fixture_counts],-1
.offline:
        mov     eax,BLK_ENOTREADY
        ret

; Model READ CAPACITY and READ(10) at every accepted sector size. Each
; 512-byte sector contains its own sector number, independent of the CDB.
atapi_geometry_probe:
        blk_enter
        mov     r12,[ata_capacity]
        mov     r13,[ata_packet_exec]
        mov     r14,[ata_disc_epoch]
        lea     rax,[atapi_geometry_packet]
        mov     [ata_packet_exec],rax
        mov     dword [atapi_payload],0x1f000000 ; 32 blocks
        lea     rsi,[.invalid_sizes]
        mov     ebx,4
.reject:
        lodsd
        bswap   eax
        mov     [atapi_payload+4],eax
        call    atapi_decode_capacity
        test    rax,rax
        jnz     .fail
        dec     ebx
        jnz     .reject
        mov     ebx,512
.size:
        mov     eax,ebx
        bswap   eax
        mov     [atapi_payload+4],eax
        call    atapi_decode_capacity
        mov     edx,ebx
        shr     edx,4                  ; 32 * block size / 512
        cmp     rax,rdx
        jne     .fail
        mov     [ata_capacity],rax
        mov     dword [atapi_fixture_case],ebx
        mov     qword [ata_cached_block],-1
        mov     dword [atapi_fixture_reads],0
        mov     ecx,5
        lea     rdx,[atapi_fixture_sliced]
        mov     r8d,12
        call    atapi_read
        test    eax,eax
        jnz     .fail
        lea     rdi,[atapi_fixture_sliced]
        mov     al,5
.check:
        mov     ecx,512
        repe    scasb
        jne     .fail
        inc     al
        cmp     al,17
        jb      .check
        cmp     ebx,512
        je      .next
        ; The final partial block must already be cached.
        mov     ebp,[atapi_fixture_reads]
        mov     ecx,17
        lea     rdx,[atapi_fixture_sliced]
        mov     r8d,1
        call    atapi_read
        test    eax,eax
        jnz     .fail
        cmp     [atapi_fixture_reads],ebp
        jne     .fail
        cmp     byte [atapi_fixture_sliced],17
        jne     .fail
.next:
        add     ebx,ebx
        cmp     ebx,4096
        jbe     .size
        xor     eax,eax
        jmp     .out
.fail:
        mov     eax,BLK_EIO
.out:
        mov     [ata_capacity],r12
        mov     [ata_packet_exec],r13
        mov     [ata_disc_epoch],r14
        mov     byte [ata_packet_failed],0
        mov     byte [ata_block_ratio],4
        mov     byte [ata_block_shift],2
        mov     qword [ata_cached_block],-1
        blk_leave
        ret
.invalid_sizes dd 0,256,1536,8192

atapi_geometry_packet:
        cmp     byte [rcx],ATAPI_MMC_READ10
        jne     .bad
        movzx   eax,word [rcx+7]
        xchg    al,ah
        test    eax,eax
        jz      .bad
        imul    eax,dword [atapi_fixture_case]
        cmp     eax,r8d
        jne     .bad
        cmp     eax,4096
        ja      .bad
        mov     eax,[rcx+2]
        bswap   eax
        cmp     eax,32
        jae     .bad
        imul    eax,dword [atapi_fixture_case]
        shr     eax,9
        push    rdi
        mov     rdi,rdx
.fill:
        mov     ecx,512
        rep     stosb
        inc     eax
        sub     r8d,512
        jnz     .fill
        pop     rdi
        xor     eax,eax
        ret
.bad:
        mov     eax,BLK_ENOTREADY
        ret
