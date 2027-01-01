; BIOS-only test harness. NTLDR would put MTLDR at physical D000h and
; jump to its fixed entry. No host or guest installation code is used.
use16
org 7C00h
        cli
        xor     ax,ax
        mov     ds,ax
        mov     ss,ax
        mov     sp,7C00h
        sti
        mov     si,packet
        mov     ah,42h
        int     13h
        jc      failed
        push    0D00h
        pop     es
        push    07C0h
        pop     ds
        xor     esi,esi
        xor     edi,edi
        xor     ebp,ebp
        jmp     0D00h:0256h
failed:
        mov     al,2
        out     0F4h,al
        jmp     $
align 4
packet  dw 10h, 16, 0, 0D00h
        dq 1
        times 446-($-7C00h) db 0
        db 80h,0,2,0,0Ch,0FEh,0FFh,0FFh
        dd 2048,34*2048
        times 510-($-7C00h) db 0
        dw 0AA55h

; A two-cluster FAT12 KERNEL.MNT, entered with AX='KL' and DS:SI
; pointing at the v1 loader block. The second cluster is discontiguous.
org 0
        cmp     ax,'KL'
        jne     .bad
        cmp     byte [si],1
        jne     .bad
        test    word [si+1],1
        jz      .bad
        cmp     dword [cs:512],'TEST'
        jne     .bad
        mov     al,16
        out     0F4h,al
        jmp     $
.bad:
        mov     al,3
        out     0F4h,al
        jmp     $
        times 512-$ db 0
        db 'TEST'
