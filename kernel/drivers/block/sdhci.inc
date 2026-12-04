; PCI SD Host Controller. One native SD memory card, polled ADMA2 or PIO.
SDHCI_VA = 0xffffc00027000000
SDHCI_PRESENT = 0x24
SDHCI_STATUS = 0x30
SDHCI_RESPONSE = 0x10
SDHCI_CARD = 0x30000                 ; inserted and stable
SDHCI_WRITABLE = 1 shl 19
SDHCI_CARD_CHANGE = 0xc0
SDHCI_STATUS_ERROR = 0xffff8000
SDHCI_CAP_ADMA2 = 1 shl 19
SDHCI_CAP_HIGH_SPEED = 1 shl 21
SDHCI_CTRL_4BIT = 1 shl 1
SDHCI_CTRL_HIGH_SPEED = 1 shl 2
SDHCI_CSD_CLASS_SWITCH = 1 shl 22     ; class 10 in the third R2 word
SDHCI_ADMA32 = 2 shl 3
SDHCI_ADMA_TRANSFER = 0x23             ; valid, end, transfer
SDHCI_DMA_SECTORS = 64
SDHCI_TRNS_DMA_COUNT = 3               ; DMA and block count enable
SDHCI_TRNS_MULTI_STOP = 0x24           ; multiblock with Auto CMD12
SDHCI_TRNS_READ = 0x10
SDHCI_R1_ERROR = 0xfff9a000
SDHCI_TIMEOUT = 2000000
SD_R1 = 0x1a
SD_R1_BUSY = 0x1b
SD_R2 = 0x09
SD_R3 = 0x02

macro sd_command index, response, argument
        mov     ecx, (index shl 24) or (response shl 16)
        mov     edx, argument
        call    sdhci_command
end macro

sdhci_init:
        blk_enter
        cmp     qword [sdhci_host], 0
        jne     .absent
        xor     r12d, r12d
.scan:
        mov     ecx, r12d
        call    pci_next_function
        test    eax, eax
        jz      .absent
        lea     r12d, [rdx + 1]
        mov     ebx, r8d
        lea     ecx, [rbx + 8]
        call    pci_cfg_read
        shr     eax, 8
        cmp     eax, 0x080501           ; SD host, standard DMA register interface
        je      .slot
        cmp     eax, 0x080500           ; SD host, PIO-only interface
        jne     .scan
.slot:
        mov     [rsp + 32], al         ; PCI programming interface
        lea     ecx, [rbx + 0x40]
        call    pci_cfg_read
        and     eax, 7
        cmp     eax, 5
        ja      .scan
        lea     r14d, [rbx + rax*4 + 0x10]
        mov     ecx, r14d
        call    pci_cfg_read
        mov     r13d, eax
        and     r13d, -16
        and     eax, 7
        jz      .bar
        cmp     eax, 4
        jne     .scan
        cmp     r14b, 0x24              ; 64-bit BAR must have its high dword
        je      .scan
        lea     ecx, [r14 + 4]
        call    pci_cfg_read
        shl     rax, 32
        or      r13, rax
.bar:
        test    r13, r13
        jz      .scan
        mov     edi, r13d
        and     edi, 4095
        cmp     edi, 4096 - 256
        ja      .scan
        mov     rax, SDHCI_VA
        add     rdi, rax
        mov     rcx, rax
        mov     rdx, r13
        and     rdx, -4096
        call    vmm_map_mmio
        test    eax, eax
        jnz     .scan
        lea     ecx, [rbx + 4]
        call    pci_cfg_read
        movzx   r15d, ax
        mov     edx, r15d
        and     edx, -5                 ; PIO does not need bus mastering
        or      edx, 0x402              ; memory decode, disable INTx
        call    pci_cfg_write
        mov     [sdhci_host], rdi
        mov     [sdhci_pci], ebx
        mov     eax, [blk_active_medium]
        mov     [sdhci_medium], eax
        mov     al, [rsp + 32]
        mov     [sdhci_interface], al
        mov     [sdhci_pci_command], r15w
        or      dword [rdi + 0x34], SDHCI_CARD_CHANGE
        call    sdhci_connect
        jmp     .out
.absent:
        mov     eax, BLK_ENOENT
.out:
        blk_leave
        ret

; Called with this controller's block slot active. Keep the mapping and slot
; registered even without a usable card, so insertion can be polled later.
sdhci_connect:
        blk_enter
        mov     rdi, [sdhci_host]
        mov     eax, [rdi + SDHCI_PRESENT]
        and     eax, SDHCI_CARD
        cmp     eax, SDHCI_CARD
        jne     .absent
        mov     byte [sdhci_inserted], 1
        call    sdhci_init_card
        test    rax, rax
        jz      .power_off
        test    byte [rdi + SDHCI_STATUS], SDHCI_CARD_CHANGE
        jnz     .power_off
        mov     [blk_capacity], rax
        cmp     byte [sdhci_interface], 1
        jne     .publish
        mov     ebx, [sdhci_pci]
        movzx   r15d, word [sdhci_pci_command]
        call    sdhci_init_adma
.publish:
        xor     eax, eax
        test    dword [rdi + SDHCI_PRESENT], SDHCI_WRITABLE
        setz    al
        or      al, [sdhci_card_readonly]
        mov     [blk_readonly], al
        mov     qword [blk_backend], sdhci_read
        mov     qword [blk_write_backend], sdhci_write
        mov     qword [blk_ready], 1
        mov     byte [sdhci_dead], 0
        mov     byte [sdhci_online], 1
        xor     eax, eax
        jmp     .out
.power_off:
        mov     word [rdi + 0x2c], 0
        mov     byte [rdi + 0x29], 0
        or      dword [rdi + 0x34], SDHCI_CARD_CHANGE
.absent:
        mov     eax, BLK_ENOENT
.out:
        blk_leave
        ret

; Stop the old session before another card can use the same DMA workspace.
sdhci_disconnect:
        blk_enter
        mov     rdi, [sdhci_host]
        call    sdhci_stop_transfer
        mov     word [rdi + 0x2c], 0
        mov     byte [rdi + 0x29], 0
        or      dword [rdi + 0x34], SDHCI_CARD_CHANGE
        mov     byte [sdhci_online], 0
        mov     byte [sdhci_adma], 0
        mov     qword [blk_ready], 0
        mov     qword [blk_backend], 0
        mov     qword [blk_write_backend], 0
        mov     qword [blk_capacity], 0
        mov     byte [blk_readonly], 0
        blk_leave
        ret

; Check before exposing cached filesystem data. Only clobbers RAX.
sdhci_check_card:
        cmp     byte [sdhci_dead], 0
        jne     .absent
        mov     rax, [sdhci_host]
        test    byte [rax + SDHCI_STATUS], SDHCI_CARD_CHANGE
        jnz     .absent
        mov     eax, [rax + SDHCI_PRESENT]
        and     eax, SDHCI_CARD
        cmp     eax, SDHCI_CARD
        ret
.absent:
        stc
        ret

; Only enable 32-bit DMA when the pinned kernel workspace is addressable.
; The EFI loader allocates and maps the kernel image as contiguous pages.
sdhci_init_adma:
        test    dword [rdi + 0x40], SDHCI_CAP_ADMA2
        jz      .out
        sub     rsp, 104
        lea     rcx, [sdhci_adma_table]
        lea     rdx, [rsp + 32]
        call    mm_vmm_resolve
        mov     rdx, [rsp + 80]
        add     rsp, 104
        test    eax, eax
        jnz     .out
        lea     rax, [rdx + sdhci_adma_end - sdhci_adma_table - 1]
        shr     rax, 32
        jnz     .out
        lea     eax, [rdx + sdhci_adma_buf - sdhci_adma_table]
        mov     dword [sdhci_adma_table + 4], eax
        mov     [sdhci_adma_phys], edx
        lea     ecx, [rbx + 4]
        mov     edx, r15d
        or      edx, 0x406             ; memory decode, master, disable INTx
        sub     rsp, 40
        call    pci_cfg_write
        lea     ecx, [rbx + 4]
        call    pci_cfg_read
        add     rsp, 40
        test    al, 4
        jz      .out
        or      byte [rdi + 0x28], SDHCI_ADMA32
        mov     byte [sdhci_adma], 1
.out:
        ret

; Register base RDI. Return capacity in 512-byte sectors, or zero.
sdhci_init_card:
        blk_enter
        mov     byte [rsp + 32], 0      ; retry using the default bus if negotiation fails
.reset:
        mov     al, 1
        call    sdhci_reset
        jc      .fail
        mov     ebx, [rdi + 0x40]
        test    ebx, 1 shl 24          ; 3.3 V
        jz      .voltage_30
        mov     al, 0x0f
        mov     r13d, 0x00300000
        jmp     .power
.voltage_30:
        test    ebx, 1 shl 25
        jz      .fail
        mov     al, 0x0d
        mov     r13d, 0x00060000
.power:
        mov     byte [rdi + 0x28], 0    ; default speed, one-bit bus
        mov     [rdi + 0x29], al
        mov     byte [rdi + 0x2e], 0x0e ; maximum controller data timeout
        mov     dword [rdi + 0x38], 0    ; poll, with interrupt signals masked
        mov     dword [rdi + 0x34], 0x03ff80f3
        mov     dword [rdi + SDHCI_STATUS], -1
        mov     ecx, 400                ; kHz during identification
        call    sdhci_clock
        jc      .fail
        call    sdhci_init_delay         ; power and at least 74 clock cycles
        jc      .fail
        sd_command 0, 0, 0
        jc      .fail
        sd_command 8, SD_R1, 0x1aa
        jc      .legacy_card
        cmp     ax, 0x1aa
        jne     .fail
        or      r13d, 1 shl 30          ; host supports block addressing
        jmp     .op_cond
.legacy_card:
        test    r10d, 1 shl 16         ; only a command timeout means pre-CMD8
        jz      .fail
        mov     al, 2
        call    sdhci_reset
        jc      .fail
.op_cond:
        mov     r12d, 120               ; up to 1.2 seconds for power-up
.op_cond_poll:
        sd_command 55, SD_R1, 0
        jc      .fail
        test    eax, SDHCI_R1_ERROR
        jnz     .fail
        test    al, 0x20               ; APP_CMD
        jz      .fail
        sd_command 41, SD_R3, r13d
        jc      .fail
        test    eax, eax
        js      .identified
        call    sdhci_init_delay
        jc      .fail
        dec     r12d
        jnz     .op_cond_poll
        jmp     .fail
.identified:
        bt      eax, 30                ; CCS, set only for high-capacity cards
        setc    [sdhci_block_addressed]
        sd_command 2, SD_R2, 0
        jc      .fail
        sd_command 3, SD_R1, 0
        jc      .fail
        test    ax, 0xe000             ; R6 error status
        jnz     .fail
        and     eax, 0xffff0000
        jz      .fail
        mov     r14d, eax              ; RCA already in argument bits 31:16
        sd_command 9, SD_R2, r14d
        jc      .fail
        mov     ebp, [rdi + SDHCI_RESPONSE + 8]
        test    byte [rdi + SDHCI_RESPONSE], 0x30 ; CSD permanent or temporary write protect
        setnz   [sdhci_card_readonly]
        call    sdhci_csd_capacity
        test    rax, rax
        jz      .fail
        mov     r15, rax
        sd_command 7, SD_R1_BUSY, r14d
        jc      .fail
        test    eax, SDHCI_R1_ERROR
        jnz     .fail
        mov     edx, 2
        call    sdhci_wait_status
        jc      .fail
        cmp     byte [sdhci_block_addressed], 0
        jne     .data_clock
        sd_command 16, SD_R1, BLK_SECTOR_SIZE
        jc      .fail
        test    eax, SDHCI_R1_ERROR
        jnz     .fail
.data_clock:
        mov     ecx, 25000
        call    sdhci_clock
        jc      .fail
        cmp     byte [rsp + 32], 0
        jne     .ready
        call    sdhci_negotiate_bus
        jnc     .ready
        ; The card may already have switched. Power-cycle before using the
        ; one-bit default bus so the host and card start in the same mode.
        mov     word [rdi + 0x2c], 0
        mov     byte [rdi + 0x29], 0
        call    sdhci_init_delay
        jc      .fail
        mov     byte [rsp + 32], 1
        jmp     .reset
.ready:
        mov     [sdhci_rca], r14d
        mov     rax, r15
        jmp     .out
.fail:
        xor     eax, eax
.out:
        blk_leave
        ret

; EBX host capabilities, EBP CSD classes, R14D RCA. A transport failure
; needs a fresh card session. Unsupported optional modes keep default timing.
sdhci_negotiate_bus:
        sub     rsp, 40
        call    sdhci_app_prefix
        jc      .out
        mov     ecx, (51 shl 24) or ((SD_R1 or 0x20) shl 16) or SDHCI_TRNS_READ
        xor     edx, edx
        mov     r8d, 8                 ; SCR
        call    sdhci_read_register
        jc      .out
        test    byte [sdhci_buffer], 0xf0 ; SCR structure must be version 0
        jnz     .default
        movzx   eax, byte [sdhci_buffer]
        mov     [rsp + 32], al
        test    byte [sdhci_buffer + 1], 4
        jz      .check_speed
        call    sdhci_app_prefix
        jc      .out
        sd_command 6, SD_R1, 2          ; ACMD6 selects four-bit mode on the card
        jc      .out
        test    eax, SDHCI_R1_ERROR
        jnz     .retry
        or      byte [rdi + 0x28], SDHCI_CTRL_4BIT
.check_speed:
        cmp     byte [rsp + 32], 1     ; SD spec 1.10 or newer
        jb      .default
        test    ebx, SDHCI_CAP_HIGH_SPEED
        jz      .default
        test    ebp, SDHCI_CSD_CLASS_SWITCH
        jz      .default
        mov     edx, 0x00fffff1        ; check group 1, function 1
        call    sdhci_switch_function
        jc      .out
        test    byte [sdhci_buffer + 13], 2 ; function 1 supported
        jz      .default
        cmp     byte [sdhci_buffer + 17], 1 ; version 1 adds busy status
        jb      .switch_speed
        test    byte [sdhci_buffer + 29], 2 ; function 1 busy
        jnz     .default
.switch_speed:
        mov     edx, 0x80fffff1        ; set high speed, leave other groups alone
        call    sdhci_switch_function
        jc      .out
        mov     al, [sdhci_buffer + 16]
        and     al, 15
        cmp     al, 1                  ; confirm selected group 1 function
        jne     .default
        call    sdhci_init_delay        ; keep the old clock for at least eight cycles
        jc      .out
        or      byte [rdi + 0x28], SDHCI_CTRL_HIGH_SPEED
        mov     ecx, 50000
        call    sdhci_clock
        jmp     .out
.default:
        clc
        jmp     .out
.retry:
        stc
.out:
        lea     rsp, [rsp + 40]
        ret

sdhci_app_prefix:
        sub     rsp, 40
        sd_command 55, SD_R1, r14d
        jc      .out
        test    eax, SDHCI_R1_ERROR
        jnz     .invalid
        test    al, 0x20
        jnz     .out
.invalid:
        stc
.out:
        lea     rsp, [rsp + 40]
        ret

sdhci_switch_function:
        mov     ecx, (6 shl 24) or ((SD_R1 or 0x20) shl 16) or SDHCI_TRNS_READ
        mov     r8d, 64                ; switch status
; ECX command and transfer, EDX argument, R8D byte count (a multiple of 4).
sdhci_read_register:
        mov     eax, r8d
        or      eax, 1 shl 16
        mov     dword [rdi + 4], eax
        sub     rsp, 40
        call    sdhci_command
        jc      .out
        test    eax, SDHCI_R1_ERROR
        jnz     .invalid
        call    sdhci_read_fifo
        jmp     .out
.invalid:
        stc
.out:
        lea     rsp, [rsp + 40]
        ret

; CSD R2 registers omit its low CRC byte. Return the capacity in sectors.
sdhci_csd_capacity:
        mov     eax, [rdi + SDHCI_RESPONSE + 12]
        shr     eax, 22
        cmp     byte [sdhci_block_addressed], 0
        je      .standard
        cmp     eax, 1
        jne     .invalid
        mov     eax, [rdi + SDHCI_RESPONSE + 4]
        shr     eax, 8
        and     eax, 0x3fffff
        inc     eax
        shl     rax, 10
        ret
.standard:
        test    eax, eax
        jnz     .invalid
        mov     edx, [rdi + SDHCI_RESPONSE + 8]
        mov     ecx, edx
        shr     ecx, 8
        and     ecx, 15                ; READ_BL_LEN
        sub     ecx, 9
        cmp     ecx, 2
        ja      .invalid
        mov     eax, [rdi + SDHCI_RESPONSE + 4]
        mov     r8d, eax
        shr     r8d, 7
        and     r8d, 7                 ; C_SIZE_MULT
        lea     ecx, [rcx + r8 + 2]
        shr     eax, 22
        shl     edx, 10
        or      eax, edx
        and     eax, 0xfff             ; C_SIZE
        inc     eax
        shl     rax, cl
        ret
.invalid:
        xor     eax, eax
        ret

; ECX target kHz. SDHCI 3 allows any even divisor. Older hosts use powers of two.
sdhci_clock:
        mov     word [rdi + 0x2c], 0
        movzx   eax, byte [rdi + 0x41]
        xor     r8d, r8d
        cmp     byte [rdi + 0xfe], 2
        jae     .linear
        and     eax, 0x3f
        imul    eax, 1000
        test    eax, eax
        jz      .fail
        mov     r8d, 1
.divide:
        cmp     eax, ecx
        jbe     .select
        inc     eax
        shr     eax, 1
        shl     r8d, 1
        cmp     r8d, 256
        jbe     .divide
        jmp     .fail
.select:
        shr     r8d, 1
        jmp     .program
.linear:
        imul    eax, 1000
        test    eax, eax
        jz      .fail
        cmp     eax, ecx
        jbe     .program
        add     ecx, ecx
        lea     eax, [rax + rcx - 1]    ; ceil(base / (2 * target))
        xor     edx, edx
        div     ecx
        cmp     eax, 1023
        ja      .fail
        mov     r8d, eax
.program:
        mov     eax, r8d
        and     eax, 0xff
        shl     eax, 8
        and     r8d, 0x300
        shr     r8d, 2
        or      eax, r8d
        or      eax, 1
        mov     [rdi + 0x2c], ax        ; enable the internal clock
        mov     ecx, SDHCI_TIMEOUT
.stable:
        test    byte [rdi + 0x2c], 2
        jnz     .output
        pause
        loop    .stable
.fail:
        stc
        ret
.output:
        or      byte [rdi + 0x2c], 4
        clc
        ret

; Wait about 10 ms using PIT channel 2 during boot-time card enumeration.
sdhci_init_delay:
        in      al, 0x61
        mov     ah, al
        and     al, 0xfc               ; stop the timer and disconnect the speaker
        out     0x61, al
        mov     al, 0xb0               ; channel 2, lo/hi, one shot
        out     0x43, al
        mov     al, 11932 and 255
        out     0x42, al
        mov     al, 11932 shr 8
        out     0x42, al
        mov     al, ah
        and     al, 0xfd
        or      al, 1
        out     0x61, al
        mov     ecx, SDHCI_TIMEOUT
.wait:
        in      al, 0x61
        test    al, 0x20
        jnz     .restore
        pause
        loop    .wait
.restore:
        mov     al, ah
        out     0x61, al
        cmp     ecx, 1
        ret

; AL = host reset mask. CF reports timeout.
sdhci_reset:
        mov     [rdi + 0x2f], al
        mov     ecx, SDHCI_TIMEOUT
.wait:
        test    [rdi + 0x2f], al
        jz      .ready
        pause
        loop    .wait
        stc
        ret
.ready:
        clc
        ret

; ECX = SDHCI transfer mode and command, EDX = argument.
; Return response0 in EAX on success, raw interrupt status in R10D on error.
sdhci_command:
        xor     r10d, r10d
        mov     r9d, SDHCI_TIMEOUT
.idle:
        test    byte [rdi + SDHCI_PRESENT], 3
        jz      .issue
        pause
        dec     r9d
        jnz     .idle
        stc
        ret
.issue:
        mov     dword [rdi + SDHCI_STATUS], 0xffff8033 ; keep insertion/removal events
        mov     [rdi + 8], edx
        mov     [rdi + 0x0c], ecx
        mov     edx, 1
        sub     rsp, 40
        call    sdhci_wait_status
        lea     rsp, [rsp + 40]
        mov     eax, [rdi + SDHCI_RESPONSE]
        ret

; EDX = completion flag to consume. Preserve simultaneous data events.
sdhci_wait_status:
        mov     r9d, SDHCI_TIMEOUT
.poll:
        mov     r10d, [rdi + SDHCI_STATUS]
        test    r10d, SDHCI_STATUS_ERROR or SDHCI_CARD_CHANGE
        jnz     .error
        test    r10d, edx
        jnz     .done
        pause
        dec     r9d
        jnz     .poll
.error:
        stc
        ret
.done:
        mov     [rdi + SDHCI_STATUS], edx
        clc
        ret

; R8D byte count. Return staged data in RSI only when the transfer completes.
sdhci_read_fifo:
        sub     rsp, 40
        mov     edx, 0x20
        call    sdhci_wait_status
        jc      .out
        lea     rsi, [sdhci_buffer]
        xor     ecx, ecx
.read:
        mov     eax, [rdi + 0x20]
        mov     [rsi + rcx], eax
        add     ecx, 4
        cmp     ecx, r8d
        jb      .read
        mov     edx, 2
        call    sdhci_wait_status
.out:
        lea     rsp, [rsp + 40]
        ret

sdhci_read:
        xor     r9d, r9d
        jmp     sdhci_transfer
sdhci_write:
        mov     r9d, 1
sdhci_transfer:
        blk_enter
        mov     r14, rcx               ; LBA
        mov     r13, rdx               ; caller buffer
        mov     r15, r8                ; sectors
        mov     ebp, r9d
        mov     eax, BLK_ENOTREADY
        cmp     byte [sdhci_dead], 0
        jne     .out
        mov     rdi, [sdhci_host]
        test    rdi, rdi
        jz      .out
        mov     eax, BLK_EINVAL
        test    r15, r15
        jz      .out
        mov     rax, r14
        add     rax, r15
        jc      .range
        cmp     rax, [blk_capacity]
        ja      .range
.sector:
        test    byte [rdi + SDHCI_STATUS], SDHCI_CARD_CHANGE
        jnz     .fatal
        test    dword [rdi + SDHCI_PRESENT], 1 shl 16
        jz      .fatal
        mov     r8d, r14d
        cmp     byte [sdhci_block_addressed], 0
        jne     .address
        shl     r8d, 9
.address:
        test    ebp, ebp
        jz      .transport
        mov     eax, BLK_EPERM
        cmp     byte [blk_readonly], 0
        jne     .out
        test    dword [rdi + SDHCI_PRESENT], SDHCI_WRITABLE
        jz      .out
.transport:
        cmp     byte [sdhci_adma], 0
        jne     .dma
        mov     r12d, 1
        mov     dword [rdi + 4], (1 shl 16) or BLK_SECTOR_SIZE
        test    ebp, ebp
        jnz     .write
        mov     ecx, (17 shl 24) or ((SD_R1 or 0x20) shl 16) or 0x10
        mov     edx, r8d
        call    sdhci_command
        jc      .fatal
        test    eax, SDHCI_R1_ERROR
        jnz     .fatal
        mov     r8d, BLK_SECTOR_SIZE
        call    sdhci_read_fifo
        jc      .fatal
.copy_read:
        mov     rdx, rdi
        mov     rdi, r13
        imul    ecx, r12d, BLK_SECTOR_SIZE / 8
        cld
        rep     movsq
        mov     rdi, rdx
        jmp     .advance
.write:
        sd_command 24, SD_R1 or 0x20, r8d
        jc      .fatal
        test    eax, SDHCI_R1_ERROR
        jnz     .fatal
        mov     edx, 0x10
        call    sdhci_wait_status
        jc      .fatal
        xor     ecx, ecx
.write_fifo:
        mov     eax, [r13 + rcx]
        mov     [rdi + 0x20], eax
        add     ecx, 4
        cmp     ecx, BLK_SECTOR_SIZE
        jb      .write_fifo
        mov     edx, 2
        call    sdhci_wait_status
        jc      .fatal
.wait_program:
        mov     ebx, 1024
.program_status:
        sd_command 13, SD_R1, [sdhci_rca]
        jc      .fatal
        test    eax, SDHCI_R1_ERROR
        jnz     .fatal
        and     eax, 0x1f00
        cmp     eax, 0x900             ; ready for data in transfer state
        je      .advance
        dec     ebx
        jnz     .program_status
        jmp     .fatal
.dma:
        mov     r12d, SDHCI_DMA_SECTORS
        cmp     r12, r15
        cmova   r12, r15
        imul    eax, r12d, BLK_SECTOR_SIZE
        mov     word [sdhci_adma_table + 2], ax
        mov     word [sdhci_adma_table], SDHCI_ADMA_TRANSFER
        mov     eax, [sdhci_adma_phys]
        mov     [rdi + 0x58], eax
        mov     eax, r12d
        shl     eax, 16
        or      eax, BLK_SECTOR_SIZE
        mov     [rdi + 4], eax
        test    ebp, ebp
        jz      .dma_read
        mov     rdx, rdi
        lea     rdi, [sdhci_adma_buf]
        mov     rsi, r13
        imul    ecx, r12d, BLK_SECTOR_SIZE / 8
        cld
        rep     movsq
        mov     rdi, rdx
        mov     ecx, (24 shl 24) or ((SD_R1 or 0x20) shl 16) or SDHCI_TRNS_DMA_COUNT
        jmp     .dma_command
.dma_read:
        mov     ecx, (17 shl 24) or ((SD_R1 or 0x20) shl 16) or SDHCI_TRNS_DMA_COUNT or SDHCI_TRNS_READ
.dma_command:
        cmp     r12d, 1
        je      .dma_issue
        add     ecx, (1 shl 24) or SDHCI_TRNS_MULTI_STOP ; CMD18 or CMD25
.dma_issue:
        mov     edx, r8d
        call    sdhci_command
        jc      .fatal
        test    eax, SDHCI_R1_ERROR
        jnz     .fatal
        mov     edx, 2
        call    sdhci_wait_status
        jc      .fatal
        test    ebp, ebp
        jnz     .wait_program
        lea     rsi, [sdhci_adma_buf]
        jmp     .copy_read
.advance:
        imul    eax, r12d, BLK_SECTOR_SIZE
        add     r13, rax
        add     r14, r12
        sub     r15, r12
        jnz     .sector
        xor     eax, eax
        jmp     .out
.range:
        mov     eax, BLK_EOVERFLOW
        jmp     .out
.fatal:
        ; A timed-out transfer or removal leaves the old card state unknown.
        call    sdhci_stop_transfer
        mov     eax, BLK_EIO
.out:
        blk_leave
        ret

sdhci_stop_transfer:
        sub     rsp, 40
        mov     byte [sdhci_dead], 1
        mov     al, 6
        call    sdhci_reset
        cmp     byte [sdhci_adma], 0
        je      .out
        ; Keep the DMA workspace pinned and revoke mastering even if reset timed out.
        mov     ecx, [sdhci_pci]
        add     ecx, 4
        call    pci_cfg_read
        movzx   edx, ax
        and     edx, -5
        call    pci_cfg_write
.out:
        add     rsp, 40
        ret
