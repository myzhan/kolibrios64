; EISA boards expose a compressed manufacturer and product ID per slot.
EISA_SLOT_STRIDE = 0x1000
EISA_LAST_SLOT   = 8
EISA_ID_OFFSET   = 0x0c80
EISA_CONF_OFFSET = 0x0c84
EISA_ENABLED     = 1

macro eisa_read_byte
        in      al,dx
end macro

; DX = slot base, including zero for the system board. Return the four
; ID bytes in EAX, low byte first, or zero for an empty or invalid slot.
eisa_slot_id:
        add     dx,EISA_ID_OFFSET
        eisa_read_byte
        test    al,0x80
        jnz     .absent
        movzx   eax,al
        ror     eax,8
        mov     ecx,3
.read:
        inc     dx
        eisa_read_byte
        ror     eax,8
        dec     ecx
        jnz     .read
        movzx   ecx,ax
        xchg    cl,ch
        mov     r8d,3
.vendor:
        mov     r9d,ecx
        and     r9d,31
        dec     r9d
        cmp     r9d,25
        ja      .absent
        shr     ecx,5
        dec     r8d
        jnz     .vendor
        ret
.absent:
        xor     eax,eax
        ret
