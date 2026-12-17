; Check the complete station/hash write sequence, preserving the driver's
; register inputs. The QEMU DEC model itself has no direct address filter.
tulip_fixture_filter_write:
        push    rcx
        push    rdx
        movzx   ecx,byte [fixture_filter_step]
        cmp     ecx,(fixture_filter_writes.end-fixture_filter_writes)/8
        jae     .bad
        sub     dx,[net_iobase]
        cmp     dx,[fixture_filter_writes+rcx*8]
        jne     .bad
        cmp     eax,[fixture_filter_writes+rcx*8+4]
        jne     .bad
        inc     byte [fixture_filter_step]
        jmp     .out
.bad:
        mov     byte [fixture_filter_step],0xff
.out:
        pop     rdx
        pop     rcx
        ret

fixture_filter_writes:
if TULIP_FIXTURE_ASIX
        dd 0x68,0, 0x70,0x12005452, 0x68,1, 0x70,0x5634
        dd 0x68,2, 0x70,0, 0x68,3, 0x70,0
else
        dd 0xa4,0x12005452, 0xa8,0x5634, 0xd8,0, 0xe0,0, 0x88,0x11
end if
.end:

tulip_fixture_direct_ready:
        cmp     byte [fixture_filter_step],(fixture_filter_writes.end-fixture_filter_writes)/8
        jne     .bad
        cmp     dword [net_tx_ring],0
        jne     .bad
        cmp     dword [net_tx_ring+4],0
        jne     .bad
        cmp     dword [net_tx_ring+3*16+4],1 shl 25
        jne     .bad
if TULIP_FIXTURE_ASIX
        cmp     byte [fixture_gpio_step],5
        jne     .bad
        cmp     byte [tulip_phy],5
        jne     .bad
        cmp     word [fixture_bmcr],0x1200
        jne     .bad
        cmp     word [fixture_advert],0x0141
        jne     .bad
        cmp     r15d,0x00040100
else
        cmp     byte [tulip_phy],30
        jne     .bad
        cmp     word [fixture_an985_phy],0x1200
        jne     .bad
        cmp     word [fixture_an985_phy+8],0x01e1
        jne     .bad
        cmp     r15d,0x00040000
end if
        jne     .bad
        clc
        ret
.bad:
        stc
        ret

if ~ TULIP_FIXTURE_ASIX
tulip_fixture_an985_phy_read:
        movzx   eax,dx
        sub     ax,[net_iobase]
        sub     eax,0xb4
        cmp     eax,24
        ja      .missing
        test    al,3
        jnz     .missing
        shr     eax,1
        movzx   eax,word [fixture_an985_phy+rax]
        ret
.missing:
        mov     eax,-1
        ret

tulip_fixture_an985_phy_write:
        sub     dx,[net_iobase]
        cmp     dx,0xb4
        je      .control
        cmp     dx,0xc4
        jne     .out
        mov     [fixture_an985_phy+8],cx
        ret
.control:
        mov     [fixture_an985_phy],cx
.out:
        ret
end if
