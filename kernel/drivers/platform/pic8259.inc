; Mask the legacy PIC before the CPU installs the IDT.
macro pic8259_mask_early
        mov     al, 0xFF
        out     0x21, al
        out     0xA1, al
end macro

; Check that both interrupt masks still block every line.
macro pic8259_check_masked failure
        mov     dx, IRQ_PIC1_DATA
        in      al, dx
        cmp     al, IRQ_PIC_OCW1_MASK
        jne     failure
        mov     dx, IRQ_PIC2_DATA
        in      al, dx
        cmp     al, IRQ_PIC_OCW1_MASK
        jne     failure
end macro

; Disable the legacy PIC after mapping the APIC.
macro pic8259_mask_all failure
        ; ICW1: edge triggered, cascade, ICW4 needed
        mov     dx, IRQ_PIC1_CMD
        mov     al, IRQ_PIC_ICW1
        out     dx, al
        out     IRQ_PIC_IO_DELAY, al
        mov     dx, IRQ_PIC2_CMD
        mov     al, IRQ_PIC_ICW1
        out     dx, al
        out     IRQ_PIC_IO_DELAY, al
        ; ICW2: the vector bases
        mov     dx, IRQ_PIC1_DATA
        mov     al, IRQ_PIC_ICW2_MASTER
        out     dx, al
        out     IRQ_PIC_IO_DELAY, al
        mov     dx, IRQ_PIC2_DATA
        mov     al, IRQ_PIC_ICW2_SLAVE
        out     dx, al
        out     IRQ_PIC_IO_DELAY, al
        ; ICW3: the cascade wiring
        mov     dx, IRQ_PIC1_DATA
        mov     al, IRQ_PIC_ICW3_MASTER
        out     dx, al
        out     IRQ_PIC_IO_DELAY, al
        mov     dx, IRQ_PIC2_DATA
        mov     al, IRQ_PIC_ICW3_SLAVE
        out     dx, al
        out     IRQ_PIC_IO_DELAY, al
        ; ICW4: 8086 mode
        mov     dx, IRQ_PIC1_DATA
        mov     al, IRQ_PIC_ICW4
        out     dx, al
        out     IRQ_PIC_IO_DELAY, al
        mov     dx, IRQ_PIC2_DATA
        mov     al, IRQ_PIC_ICW4
        out     dx, al
        out     IRQ_PIC_IO_DELAY, al
        ; OCW1: mask every line, then prove it by read back
        mov     dx, IRQ_PIC1_DATA
        mov     al, IRQ_PIC_OCW1_MASK
        out     dx, al
        out     IRQ_PIC_IO_DELAY, al
        mov     dx, IRQ_PIC2_DATA
        mov     al, IRQ_PIC_OCW1_MASK
        out     dx, al
        out     IRQ_PIC_IO_DELAY, al
        pic8259_check_masked failure
end macro
