; Coffee Lake display engine, external DisplayPort SST. Adopt the running
; Gen9 pipe only when its linear primary plane is the EFI framebuffer.
; BAR0 is the register window, BAR2 the CPU aperture into the GGTT.
; Retain firmware timing, DPLL, power requests, translation tables. Optional F12 scanout uses empty GGTT entries.
CFL_MMIO = 0xffffc0002c000000
assert VIDEO_GOP_LIMIT <= CFL_MMIO
assert CFL_MMIO + 0xc5000 <= GPU_PIXELS_VA
CFL_IGD = 0x80001000                    ; 00:02.0
CFL_PW = 0x45404                        ; HSW_PWR_WELL_CTL2 state bits
CFL_DPLL1 = 0x6c058
CFL_DPLL2 = 0x6c05c
CFL_DPLL_STATUS = 0x6c060
CFL_DDI_BUF = 0x64000
CFL_AUX = CFL_DDI_BUF + 0x10
CFL_WELLS = (1 shl 28) or (1 shl 30)     ; PW1 and PW2

; Only pages containing the hardware state consumed below.
cfl_pages db 0x43,0x45,0x60,0x61,0x62,0x64,0x65,0x6c,0x70,0x71,0x72,0xc4
CFL_PAGE_COUNT = $ - cfl_pages
; Coffee Lake S/H/U, including desktop GT2 on the 9100T.
cfl_ids dw 0x3e90,0x3e91,0x3e92,0x3e93,0x3e94,0x3e96,0x3e98,0x3e99
        dw 0x3e9a,0x3e9b,0x3e9c,0x3ea5,0x3ea6,0x3ea7,0x3ea8,0x3ea9
CFL_IDS = ($ - cfl_ids) / 2
cfl_clock_khz dd 540000,270000,162000,324000,216000,432000
cfl_bpc db 8,10,6,12

; Only the desktop owns discovery. A late pipe must pass the same PCI,
; aperture, mapping, plane and clock checks as at boot. Never remap a
; live display, and leave no mappings behind between failed attempts.
cfl_init:
        mov     byte [cfl_boot_attempt],0
cfl_discover:
        video_enter
        cmp     qword [cfl_regs],0
        jne     .out
        movzx   ebp,byte [cfl_boot_attempt]
        mov     byte [cfl_boot_attempt],0
        cmp     byte [video_gpu_online], 0
        jne     .out
        cmp     dword [video_gop_width], 0
        je      .out
        call    cfl_pci
        jc      .out
        mov     ecx, CFL_IGD + 0x10
        call    cfl_bar
        jc      .out
        mov     r12, rax
        mov     ecx, CFL_IGD + 0x18
        call    cfl_bar
        jc      .out
        mov     rdx, [video_gop_pa]
        sub     rdx, rax
        jc      .out
        cmp     rdx, 0x10000000        ; low 256 MiB of the graphics aperture
        jae     .out
        mov     [cfl_surface], edx
        mov     eax, [video_gop_pitch]
        mov     ecx, [video_gop_height]
        imul    rax, rcx
        lea     rax, [rdx + rax*4]
        cmp     rax, 0x10000000
        ja      .out
        mov     r14, CFL_MMIO
        lea     rsi, [cfl_pages]
        xor     ebx, ebx
.map:
        movzx   eax, byte [rsi + rbx]
        shl     eax, 12
        lea     rcx, [r14 + rax]
        lea     rdx, [r12 + rax]
        call    vmm_map_mmio
        test    eax, eax
        jnz     .unmap
        inc     ebx
        cmp     ebx, CFL_PAGE_COUNT
        jb      .map
        call    cfl_match_pipe
        test    eax, eax
        jnz     .adopt
        ; The GOP can precede an active DDI, powered well or locked
        ; PLL. Only a completely mapped Coffee Lake aperture qualifies.
        ; Stop on a rejected device, invalid BAR or incomplete map. Do not
        ; keep waking a non-DP desktop after the boot window.
        cmp     ebp,CFL_BOOT_TRIES
        jae     .unmap
        movzx   eax,word [.delay+rbp*2]
        add     rax,[irq_tick_count]
        mov     [cfl_next_poll],rax
        inc     ebp
        mov     [cfl_boot_attempt],bpl
        jmp     .unmap
.delay  dw 10,25,50,100,200,400,800,1600,3200
CFL_BOOT_TRIES = ($-.delay)/2
assert IRQ_TICK_HZ = 100
.adopt:
        mov     [cfl_refresh], eax
        mov     [cfl_regs], r14
        mov     [cfl_bar_pa],r12
        mov     ecx, CFL_IGD + 0xfc
        call    pci_cfg_read
        mov     r15, [mm_boot_state + MM_BOOT_STATE.bootinfo_phys]
        call    cfl_vbt_init
        call    cfl_monitor_start
        call    cfl_cursor_init
        jmp     .out
.unmap:
        test    ebx, ebx
        jz      .out
        dec     ebx
        movzx   eax, byte [rsi + rbx]
        shl     eax, 12
        lea     rcx, [r14 + rax]
        call    vmm_unmap_page
        jmp     .unmap
.out:
        video_leave
        ret

; Shared by early framebuffer mapping and the later pipe probe.
cfl_pci:
        push    rdi
        sub     rsp,32
        mov     ecx, CFL_IGD
        call    pci_cfg_read
        cmp     ax, 0x8086
        jne     .bad
        shr     eax, 16
        lea     rdi, [cfl_ids]
        mov     ecx, CFL_IDS
        cld
        repne scasw
        jne     .bad
        mov     ecx, CFL_IGD + 8
        call    pci_cfg_read
        shr     eax, 16
        cmp     eax, 0x0300
        jne     .bad
        mov     ecx, CFL_IGD + 4
        call    pci_cfg_read
        test    al, 2                  ; firmware must already have memory decode on
        jz      .bad
        clc
        jmp     .out
.bad:
        stc
.out:
        lea     rsp,[rsp+32]
        pop     rdi
        ret

; Only accept aligned 64-bit memory BARs. Never size a live display BAR
; by disabling decode or writing the configuration registers.
cfl_bar:
        sub     rsp, 40
        call    pci_cfg_read
        mov     r8d, eax
        and     eax, 7
        cmp     eax, 4
        jne     .bad
        and     r8d, -16
        test    r8d, 0xffffff
        jnz     .bad
        add     ecx, 4
        call    pci_cfg_read
        cmp     eax, 0x100000
        jae     .bad
        shl     rax, 32
        or      rax, r8
        jz      .bad
        clc
        jmp     .out
.bad:
        stc
.out:
        lea     rsp, [rsp + 40]
        ret

; R14 points at display MMIO. Check the live plane, transcoder and DDI
; together before selecting a pipe. Return nominal refresh in millihertz.
cfl_match_pipe:
        video_enter
        mov     r15d, [r14 + CFL_PW]
        cmp     r15d, -1
        je      .missing
        mov     eax, r15d
        and     eax, CFL_WELLS
        cmp     eax, CFL_WELLS
        jne     .missing
        xor     ebx, ebx
.pipe:
        lea     rsi, [r14 + rbx + 0x70000]
        mov     eax, [rsi + 8]
        and     eax, 0xc0e00000        ; enabled, running, progressive
        cmp     eax, 0xc0000000
        jne     .next
        mov     eax, [rsi + 0x180]
        and     eax, 0x8f009d03        ; linear XRGB8888, no rotation/reflection/CCS
        cmp     eax, 0x84000000
        jne     .next
        mov     eax, [rsi + 0x180]
        shr     eax, 20
        and     eax, 1
        xor     eax, 1                 ; RGBX in memory when ORDER_RGBX set
        cmp     eax, [video_gop_format]
        jne     .next
        mov     eax, [rsi + 0x188]
        and     eax, 0xfff
        shl     eax, 4                 ; 64-byte linear stride, four bytes/pixel
        cmp     eax, [video_gop_pitch]
        jne     .next
        mov     eax, [rsi + 0x19c]
        test    eax, 4                 ; protected content
        jnz     .next
        and     eax, -4096
        mov     ecx, [rsi + 0x1a4]
        movzx   edx, cx
        shr     ecx, 16
        imul    ecx, [video_gop_pitch]
        add     ecx, edx
        lea     eax, [rax + rcx*4]
        cmp     eax, [cfl_surface]
        je      .geometry
        cmp     byte [cfl_flip_owned],0
        je      .next
        cmp     rsi,[cfl_flip_pipe]
        jne     .next
        cmp     eax,CFL_BACK_SURF
        je      .geometry
        cmp     byte [cfl_pair_ready],0
        je      .next
        cmp     eax,CFL_PAIR_SURF
        jne     .next
.geometry:
        mov     eax, [rsi + 0x190]
        movzx   ecx, ax
        inc     ecx
        cmp     ecx, [video_gop_width]
        jne     .next
        shr     eax, 16
        inc     eax
        cmp     eax, [video_gop_height]
        jne     .next
        lea     rdi, [r14 + rbx + 0x60000]
        mov     eax, [rdi + 0x400]
        mov     ebp, eax
        and     eax, 0x87000000
        cmp     eax, 0x82000000        ; DP SST
        jne     .next
        mov     r12d, ebp
        shr     r12d, 28
        and     r12d, 7
        lea     eax, [r12 - 1]
        cmp     eax, 2                 ; external B, C or D
        ja      .next
        lea     ecx, [r12*2 + 2]
        bt      r15d, ecx              ; DDI I/O power well
        jnc     .next
        mov     ecx, r12d
        shl     ecx, 8
        mov     eax, [r14 + rcx + CFL_DDI_BUF]
        test    eax, eax
        jns     .next
        test    al, 0x80               ; idle
        jnz     .next
        xor     eax, ebp
        test    eax, 14                ; both ends must agree on lane count
        jnz     .next
        mov     r13d, ebp
        shr     r13d, 1
        and     r13d, 7
        inc     r13d
        cmp     r13d, 4
        ja      .next
        cmp     r13d, 3
        je      .next
        shr     ebp, 20
        and     ebp, 7
        cmp     ebp, 3
        ja      .next
        lea     rax, [cfl_bpc]
        movzx   ebp, byte [rax + rbp]
        mov     eax, [r14 + CFL_DPLL2]
        lea     ecx, [r12 + 15]
        bt      eax, ecx
        jc      .next
        lea     ecx, [r12 + r12*2 + 1]
        shr     eax, cl
        and     eax, 3
        lea     ecx, [rax*8]
        bt      dword [r14 + CFL_DPLL_STATUS], ecx
        jnc     .next
        imul    ecx, eax, 6
        mov     eax, [r14 + CFL_DPLL1]
        shr     eax, cl
        test    eax, 0x20              ; HDMI PLL
        jnz     .next
        shr     eax, 1
        and     eax, 7
        cmp     eax, 5
        ja      .next
        lea     rcx, [cfl_clock_khz]
        mov     r8d, [rcx + rax*4]
        mov     eax, [rdi]
        movzx   ecx, ax
        inc     ecx
        cmp     ecx, [video_gop_width]
        jne     .next
        shr     eax, 16
        inc     eax
        cmp     eax, ecx
        jbe     .next
        mov     r9d, eax
        mov     eax, [rdi + 12]
        movzx   ecx, ax
        inc     ecx
        cmp     ecx, [video_gop_height]
        jne     .next
        shr     eax, 16
        inc     eax
        cmp     eax, ecx
        jbe     .next
        imul    r9, rax
        mov     ecx, [rdi + 0x44]      ; LINK_N
        and     ecx, 0xffffff
        jz      .next
        imul    r9, rcx
        mov     eax, [rdi + 0x40]      ; LINK_M
        and     eax, 0xffffff
        imul    rax, r8
        imul    rax, rax, 1000000
        mov     rcx, r9
        shr     rcx, 1
        add     rax, rcx
        xor     edx, edx
        div     r9
        cmp     rax, 20000
        jb      .next
        cmp     rax, 240000
        ja      .next
        mov     [cfl_clock], r8d
        mov     [cfl_port], r12b
        mov     [cfl_lanes], r13b
        mov     [cfl_depth], bpl
        shr     ebx, 12
        mov     [cfl_pipe], bl
        mov     [cfl_pipe_base], rsi
        mov     ecx, [rsi + 0x40]
        mov     [cfl_last_frame], ecx
        jmp     .out
.next:
        add     ebx, 4096
        cmp     ebx, 3*4096
        jb      .pipe
.missing:
        xor     eax, eax
.out:
        video_leave
        ret

; Only after cfl_match_pipe has verified the linear primary and SST timing.
; PIPESRC encodes width-1 above height-1. PLANE_POS is the destination
; within the pipe, distinct from PLANE_OFFSET in the backing store.
; Return zero if the entire plane fits or the measurements are implausible.
cfl_visible_height:
        mov     rdx,[cfl_pipe_base]
        test    rdx,rdx
        jz      .full
        mov     eax,[rdx-0x10000+0x1c]
        mov     ecx,eax
        shr     ecx,16
        inc     ecx
        cmp     ecx,[video_gop_width]
        jne     .full
        movzx   eax,ax
        inc     eax
        mov     ecx,[video_gop_height]
        cmp     eax,ecx
        ja      .full
        mov     edx,[rdx+0x18c]
        test    dx,dx
        jnz     .full
        shr     edx,16
        sub     eax,edx
        jbe     .full
        cmp     eax,ecx
        jae     .full
        cmp     eax,DISPLAY_LOGICAL_MIN_HEIGHT
        jb      .full
        mov     edx,ecx
        shr     edx,2
        sub     ecx,edx
        cmp     eax,ecx
        jae     .out
.full:
        xor     eax,eax
.out:
        ret


; Native DPCD and EDID transactions. EAX is the wire header, MSB first.
; DPCD reads require the full 1..3 bytes. I2C reads accept 1..requested
; bytes (up to 16). EDX returns the payload length, EAX the first three
; bytes. Fetch any remaining bytes from DATA2..5 before the next request.
; Writes take 1..5 bytes (EDX then R8B in little endian order).
; Return zero on write ACK or -1 on error. Never overwrite busy AUX.
CFL_AUX_ACK = 0x52000000                ; DONE, TIME_OUT_ERROR, RECEIVE_ERROR (W1C)
CFL_AUX_READ = 0x80000000 or CFL_AUX_ACK or (3 shl 26) or (4 shl 20) or (17 shl 5) or 31
CFL_AUX_ADDRESS = CFL_AUX_READ - (1 shl 20)
; EAX = address-only I2C START or STOP, opcode in the high nibble.
; A three-byte request has neither a length byte nor a data register.
cfl_aux_address:
        video_enter
        mov     ebx,eax
        mov     r13d,CFL_AUX_ADDRESS
        jmp     cfl_aux_write.start

; R8D returns the number of retries on I2C ACK.
; On error ECX carries the DISPLAY_DP_LINK fault. Only completed
; transactions with TIME_OUT_ERROR or RECEIVE_ERROR may be retried.
cfl_aux_read:
        xor     edx, edx
cfl_aux_write:
        video_enter
        mov     ebx, eax
        mov     r13d, CFL_AUX_READ
        mov     r12d, edx
        bswap   r12d
        mov     r15d, r8d
        shl     r15d, 24
        test    ebx, 0x10000000
        jnz     .start
        movzx   ecx, bl
        inc     ecx
        shl     ecx, 20
        add     r13d, ecx
.start:
        mov     edi, 4
        test    ebx, ebx
        js      .retry
        mov     edi, 8                 ; initial request plus seven I2C retries
.retry:
        test    dword [rsi], 0x80000000
        jnz     .busy
        mov     [rsi + 4], ebx
        cmp     r13d, CFL_AUX_ADDRESS
        je      .issue
        test    ebx, 0x10000000
        jnz     .issue
        mov     [rsi + 8], r12d
        cmp     bl, 4
        jb      .issue
        mov     [rsi + 12], r15d
.issue:
        mov     [rsi], r13d
        mov     ebp, 24
.wait:
        mov     edx, [rsi]
        test    edx, edx
        jns     .ready
        mov     ecx, 100
        call    platform_delay_us
        jc      .stuck
        dec     ebp
        jnz     .wait
        jmp     .stuck
.ready:
        mov     eax, [rsi + 4]
        mov     dword [rsi], CFL_AUX_ACK
        mov     ecx, edx
        and     ecx, CFL_AUX_ACK
        cmp     ecx, 0x40000000
        jne     .hardware
        shr     edx, 20
        and     edx, 31
        jz      .bad
        bswap   eax
        cmp     al, 0x20               ; AUX_DEFER
        je      .defer
        cmp     al, 0x80               ; I2C_DEFER
        je      .i2c_wait
        test    al, al                 ; AUX_ACK
        jnz     .rejected
        mov     r8d, 8
        sub     r8d, edi
        cmp     r13d, CFL_AUX_ADDRESS
        je      .address
        test    ebx, 0x10000000
        jnz     .data
        cmp     edx, 1
        je      .ack
        ; A bridge may report the write count M after the ACK. EDID
        ; segment and offset writes are exactly one byte. Never accept
        ; this extension for native writes or a count beyond the request.
        test    ebx, ebx
        js      .bad
        cmp     edx, 2
        jne     .bad
        test    bl, bl
        jnz     .bad
        test    ah, ah
        jz      .i2c_wait
        cmp     ah, 1
        jne     .bad
        jmp     .ack
.address:
        cmp     edx, 1
        jne     .bad
.ack:
        xor     eax, eax
        jmp     .out
.data:
        movzx   ecx, bl
        inc     ecx
        dec     edx                    ; exclude the ACK
        jz      .bad                   ; no forward progress
        cmp     edx, ecx
        ja      .bad
        je      .payload
        test    ebx, ebx               ; native AUX cannot be short
        js      .bad
.payload:
        shr     eax, 8
        jmp     .out
.i2c_wait:
        test    ebx, ebx
        js      .rejected
        test    ebx, 0x10000000
        jnz     .defer
        ; Preserve MOT, address, size and the original write data.
        ; Query completion rather than issuing the I2C write twice.
        or      ebx, 0x20000000        ; DP_AUX_I2C_WRITE_STATUS_UPDATE
.defer:
        dec     edi
        jz      .exhausted
        mov     ecx, 400
        call    platform_delay_us
        jnc     .retry
.stuck:
        mov     ecx, 8
        jmp     .fail
.busy:
        mov     ecx, 2
        jmp     .fail
.hardware:
        test    ecx, 0x10000000
        jnz     .timeout
        test    ecx, 0x02000000
        jz      .bad
        mov     ecx, 4
        jmp     .fail
.timeout:
        mov     ecx, 3
        jmp     .fail
.exhausted:
        mov     ecx, 5
        jmp     .fail
.rejected:
        mov     ecx, 6
        jmp     .fail
.bad:
        mov     ecx, 7
.fail:
        mov     eax, -1
.out:
        video_leave
        ret

; One additional hardware attempt shared by the entire sample.
; Do not replay I2C pointer operations, training reads or writes.
cfl_probe_read:
        video_enter
        mov     ebp, eax
        call    cfl_aux_read
        cmp     eax, -1
        jne     .out
        cmp     byte [cfl_probe_retry], 0
        jne     .fault
        cmp     ecx, 3
        je      .retry
        cmp     ecx, 4
        jne     .fault
        mov     ecx, 400
        call    platform_delay_us
        jnc     .retry
        mov     ecx, 4
        jmp     .fault
.retry:
        inc     byte [cfl_probe_retry]
        mov     eax, ebp
        call    cfl_aux_read
        cmp     eax, -1
        jne     .out
.fault:
        mov     [cfl_probe_fault], cl
        mov     eax, -1
.out:
        video_leave
        ret

; DX = DPCD LINK_BW_SET and LANE_COUNT_SET. Use the actual DDI,
; which VBT may route to a differently numbered AUX channel.
; A zero TP register is allowed only for read-only firmware scanout.
cfl_framing:
        movzx   ecx, byte [cfl_port]
        shl     ecx, 8
        mov     eax, [r14 + rcx + CFL_DDI_BUF + CFL_TP]
        test    eax, eax
        jnz     .active
        cmp     word [cfl_link_config], 0
        jne     .bad
        ret
.active:
        mov     ecx, eax
        and     ecx, 0xc8000780        ; enabled, normal SST, no FEC
        cmp     ecx, 0x80000300
        jne     .bad
        shr     eax, 3                 ; TP bit 18 -> LANE_COUNT_SET bit 7
        xor     eax, edx
        test    eax, 0x8000
        jnz     .bad
        ret
.bad:
        stc
        ret

CFL_FRAMING_CHANGED = 1
CFL_FRAMING_CONFLICT = 2

cfl_probe_sink:
        video_enter
        mov     qword [cfl_audio_hold_until],0
        mov     dword [cfl_sink], 0
        mov     word [cfl_sink_config], 0
        mov     byte [cfl_probe_reframe], 0
        mov     dword [cfl_probe_aux], 0x01000100
        movzx   esi, byte [cfl_port]
        call    cfl_aux_select
        jc      .out
        mov     [cfl_probe_aux], al
        mov     byte [cfl_probe_fault], 0
        ; Some receivers return stale data on the first access after
        ; low power. Discard a one-byte DPCD_REV before reading caps.
        mov     eax, 0x90000000
        call    cfl_probe_read
        cmp     eax, -1
        je      .out
        mov     eax, 0x90000002        ; DPCD_REV, MAX_LINK_RATE, MAX_LANE_COUNT
        call    cfl_probe_read
        cmp     eax, -1
        je      .out
        cmp     al, 0x10
        jb      .malformed
        cmp     al, 0xff
        je      .malformed
        mov     ecx, eax
        shr     ecx, 16
        mov     [cfl_caps], cl
        and     eax, 0x1fffff
        shl     eax, 8
        or      al, 1
        mov     [cfl_sink], eax
        mov     eax, 0x90010001        ; LINK_BW_SET, LANE_COUNT_SET
        call    cfl_probe_read
        cmp     eax, -1
        je      .out
        mov     ebx, eax
        and     ah, 31
        cmp     ah, [cfl_lanes]
        jne     .out
        movzx   eax, al
        imul    eax, eax, 27000
        cmp     eax, [cfl_clock]
        jne     .out
        mov     dx, bx
        call    cfl_framing
        jc      .status
        mov     cx, [cfl_link_config]
        test    cx, cx
        jz      .initial
        xor     cx, bx
        jz      .initial
        cmp     cx, 0x8000             ; only enhanced framing changed
        jne     .out
        mov     byte [cfl_probe_reframe], CFL_FRAMING_CHANGED
        jmp     .out
.initial:
        or      byte [cfl_sink], 2
.status:
        mov     eax, 0x90020202        ; LANE0_1_STATUS through LANE_ALIGN_STATUS_UPDATED
        call    cfl_probe_read
        cmp     eax, -1
        je      .out
        call    cfl_lane_status
        cmp     eax, 2
        jne     .out
        ; Never overwrite the receiver's new framing while it still
        ; reports locked lanes. A genuine loss of lock above continues
        ; through the existing training and source validation path.
        test    byte [cfl_sink], 2
        jnz     .publish
        mov     byte [cfl_probe_reframe], CFL_FRAMING_CONFLICT
        jmp     .out
.publish:
        ; Firmware scanout may be locked even when cfl_arm cannot
        ; safely take over link training. Publish the read-only result
        ; only after rate, lane count, lane status and alignment match.
        mov     [cfl_sink_config], bx
        or      byte [cfl_sink], 4
        jmp     .out
.malformed:
        mov     byte [cfl_probe_fault], 7
.out:
        video_leave
        ret

; EAX = valid, EDX = wrapping frame counter. Stop using the hardware
; snapshot when firmware gates the well or disables this pipe or port.
CFL_FRAME_PATH = 1
CFL_FRAME_POWER = 2
CFL_FRAME_MMIO = 3
cfl_frame:
        xor     eax, eax
        cmp     byte [cfl_active], 0
        je      .out
        mov     r8, [cfl_regs]
        mov     edx, [r8 + CFL_PW]
        cmp     edx, -1
        je      .mmio
        movzx   ecx, byte [cfl_port]
        lea     ecx, [rcx*2 + 2]
        bt      edx, ecx
        jnc     .power
        and     edx, CFL_WELLS
        cmp     edx, CFL_WELLS
        jne     .power
        movzx   ecx, byte [cfl_port]
        shl     ecx, 8
        mov     edx, [r8 + rcx + CFL_DDI_BUF]
        and     edx, 0x80000080
        cmp     edx, 0x80000000
        jne     .lost
        mov     rcx, [cfl_pipe_base]
        mov     edx, [rcx + 8]
        and     edx, 0xc0e00000
        cmp     edx, 0xc0000000
        jne     .lost
        mov     edx, [rcx + 0x40]
        inc     eax
.out:
        ret
.mmio:
        mov     byte [cfl_frame_fault], CFL_FRAME_MMIO
        jmp     .drop
.power:
        mov     byte [cfl_frame_fault], CFL_FRAME_POWER
        jmp     .drop
.lost:
        mov     byte [cfl_frame_fault], CFL_FRAME_PATH
.drop:
        mov     qword [cfl_audio_hold_until],0
        mov     byte [cfl_active], 0
        ret

include 'intel-cfl-vbt.inc'
include 'intel-cfl-link.inc'
include 'intel-cfl-cursor.inc'
include 'intel-cfl-wc.inc'
include 'intel-cfl-ggtt.inc'
include 'intel-cfl-flip.inc'
include 'intel-cfl-blt.inc'
