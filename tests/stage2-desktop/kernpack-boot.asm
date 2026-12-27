; Load the KPACKL output from the following 64 sectors like a BIOS
; bootloader, then run the original 32-bit setup at physical 0x10000.
use16
org 0x7c00
        cli
        xor     ax,ax
        mov     ss,ax
        mov     sp,0x7c00
        mov     ds,ax
        sti
        mov     si,packet
        mov     ah,42h
        int     13h
        jc      error
        cli
        cld
        lgdt    [gdtr]
        mov     eax,cr0
        or      al,1
        mov     cr0,eax
        jmp     pword 8:0x10000
error:
        mov     al,1
        out     0xf4,al
        hlt
align 8
gdt:
        dq 0,0x00cf9a000000ffff,0x00cf92000000ffff
gdtr:   dw gdtr-gdt-1
        dd gdt
align 4
packet: db 16,0
        dw 64,0,0x1000
        dq 1
        rb 510-($-$$)
        dw 0xaa55
