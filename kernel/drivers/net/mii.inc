; RCX = driver MDIO reader (AL register, EAX unsigned word or -1).
; Return 0 for link down, 1 for half duplex or 2 for full duplex.
net_mii_media:
        xor     edx,edx
; EDX nonzero enables 1000BASE-T negotiation. Also returns speed in EDX.
net_mii_media_caps:
        app_enter
        mov     r12,rcx
        mov     r13d,edx
        mov     r14d,10
        mov     al,1
        call    r12                   ; latch-low link status is cleared by the first read
        mov     al,1
        call    r12
        cmp     eax,0xffff
        jae     .down
        test    al,4
        jz      .down
        mov     ebx,eax
        xor     eax,eax
        call    r12
        cmp     eax,0xffff
        jae     .down
        test    ax,0x1000
        jz      .forced
        test    bl,0x20
        jz      .down
        test    r13d,r13d
        jz      .base_abilities
        test    bh,1                  ; extended status indicates gigabit registers
        jz      .base_abilities
        mov     al,9
        call    r12
        cmp     eax,0xffff
        jae     .base_abilities
        lea     ebx,[rax*4]
        mov     al,10
        call    r12
        cmp     eax,0xffff
        jae     .base_abilities
        and     eax,ebx
        test    eax,0x0c00
        jz      .base_abilities
        mov     r14d,1000
        test    eax,0x0800
        jnz     .full
        jmp     .half
.base_abilities:
        mov     al,4
        call    r12
        cmp     eax,0xffff
        jae     .down
        mov     ebx,eax
        mov     al,5
        call    r12
        cmp     eax,0xffff
        jae     .down
        and     eax,ebx
        test    eax,0x380
        jz      .base_duplex
        mov     r14d,100
.base_duplex:
        test    eax,0x100              ; 100BASE-TX full duplex
        jnz     .full
        test    eax,0x280              ; 100BASE-T4 or 100BASE-TX half precede 10 full
        jnz     .half
        test    al,0x40
        jnz     .full
        jmp     .half
.forced:
        test    ax,0x2000
        jz      .forced_gigabit
        mov     r14d,100
.forced_gigabit:
        test    r13d,r13d
        jz      .forced_duplex
        test    al,0x40
        jz      .forced_duplex
        mov     r14d,1000
.forced_duplex:
        test    ax,0x100
        jz      .half
.full:
        mov     eax,2
        jmp     .out
.half:
        mov     eax,1
        jmp     .out
.down:
        xor     eax,eax
        xor     r14d,r14d
.out:
        mov     edx,r14d
        app_leave
        ret
