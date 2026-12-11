; Byte order as read from the EISA ID ports: TCM, then the product number.
EISA_TCM5920 = 0x20596d50
EISA_TCM5970 = 0x70596d50

vortex_eisa_probe:
        app_enter
        xor     edx,edx
        call    eisa_slot_id           ; slot zero identifies the EISA system board
        test    eax,eax
        jz      .missing
        mov     r12d,EISA_SLOT_STRIDE
.next:
        mov     edx,r12d
        call    eisa_slot_id
        cmp     eax,EISA_TCM5920
        je      .enabled
        cmp     eax,EISA_TCM5970
        jne     .advance
.enabled:
        lea     edx,[r12+EISA_CONF_OFFSET]
        eisa_read_byte
        cmp     al,0xff                ; floating bus
        je      .advance
        test    al,EISA_ENABLED
        jz      .advance
        mov     [net_iobase],r12w
        mov     word [xl_flags],XL_VORTEX or XL_EISA
        xor     ebx,ebx
        call    xl_init
        test    eax,eax
        jnz     .out
.advance:
        add     r12d,EISA_SLOT_STRIDE
        cmp     r12d,EISA_LAST_SLOT*EISA_SLOT_STRIDE
        jbe     .next
        mov     word [net_iobase],0
        mov     word [xl_flags],0
.missing:
        xor     eax,eax
.out:
        app_leave
        ret
