; Original ac97.asm uses PCI BAR0/1 I/O on early Intel and nForce,
; and BAR2/3 MMIO for the ICH4 and later AC'97 controllers.
; The mixer and native audio bus-master bases retain their full width.
macro ac97_in reg
        local mapped, done
        cmp     rdx, 0xffff
        ja      mapped
        in      reg, dx
        jmp     done
mapped: mov     reg, [rdx]
done:
end macro

macro ac97_out reg
        local mapped, done
        cmp     rdx, 0xffff
        ja      mapped
        out     dx, reg
        jmp     done
mapped: mov     [rdx], reg
done:
end macro

ac97_io_ids:
        dd 0x24158086, 0x24258086, 0x24358086, 0x24458086, 0x24858086
        dd 0x01b110de, 0x006a10de, 0x00da10de, 0x003a10de, 0x005910de
        dd 0x008a10de, 0x00ea10de, 0x026b10de
.end:
ac97_mmio_ids:
        dd 0x24c58086, 0x24d58086, 0x266e8086, 0x27de8086
.end:

AC97_MIX_VA = 0xffffc00025000000
AC97_BUS_VA = AC97_MIX_VA + 4096
; ECX config address, R14 virtual mapping page. RAX register base or zero.
ac97_map_bar:
        sub     rsp, 40
        call    pci_cfg_read
        test    al, 7                   ; Intel's two 32-bit, memory-space BARs
        jnz     .bad
        and     eax, -16
        jz      .bad
        mov     edx, eax
        and     edx, -4096
        and     eax, 4095
        cmp     eax, 0xfc0              ; all accessed registers fit in one page
        ja      .bad
        mov     [rsp + 32], eax
        mov     rcx, r14
        call    vmm_map_mmio
        test    eax, eax
        jnz     .bad
        mov     eax, [rsp + 32]
        add     rax, r14
        jmp     .out
.bad:
        xor     eax, eax
.out:
        add     rsp, 40
        ret
