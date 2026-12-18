; Register-level fixture for low-power states not emulated by QEMU ICH9.
format pe64 efi
entry start
section '.text' code readable executable
include '../../kernel/fasm2_compat.inc'
AHCI_CMD = 0x18
AHCI_SSTS = 0x28
AHCI_SACT = 0x34
AHCI_CI = 0x38
include '../../kernel/drivers/block/ahci-power.inc'

start:
        sub     rsp,40
        lea     r11,[port]
        mov     dword [r11+AHCI_CMD],0x16
        mov     dword [r11+AHCI_SSTS],0x133
        call    skip
        mov     dword [r11+AHCI_SSTS],0
        call    skip
        mov     dword [r11+AHCI_SSTS],0x800
        call    skip                     ; DevSleep needs separate recovery
        mov     dword [r11+AHCI_SSTS],0x233
        mov     dword [r11+AHCI_CI],1
        call    skip
        mov     dword [r11+AHCI_CI],0
        mov     dword [r11+AHCI_SACT],2
        call    skip
        mov     dword [r11+AHCI_SACT],0
        mov     dword [r11+AHCI_CMD],0x20000016
        call    skip
        mov     dword [r11+AHCI_CMD],0x8016
        call    skip
        mov     dword [r11+AHCI_CMD],0x17
        call    skip
        mov     dword [r11+AHCI_CMD],6
        call    skip
        mov     dword [r11+AHCI_CMD],0x16
        call    ahci_wake_link
        cmp     byte [ticks],1
        jne     failed
        cmp     dword [r11+AHCI_CMD],0x16
        jne     failed
        cmp     dword [r11+AHCI_SSTS],0x133
        jne     failed
        mov     byte [ticks],0
        mov     dword [r11+AHCI_SSTS],0x600 ; Slumber can hide DET
        call    ahci_wake_link
        cmp     byte [ticks],1
        jne     failed
        cmp     dword [r11+AHCI_SSTS],0x133
        jne     failed
        mov     byte [mode],1
        mov     byte [ticks],0
        mov     dword [r11+AHCI_SSTS],0x633
        call    ahci_wake_link
        cmp     byte [ticks],2
        jne     failed
        mov     byte [mode],2
        mov     byte [ticks],0
        mov     dword [r11+AHCI_CMD],0x16
        call    ahci_wake_link
        cmp     byte [ticks],1
        jne     failed
        mov     eax,33
        jmp     finish
failed:
        mov     eax,34
finish:
        out     0xf4,eax
        hlt
skip:
        mov     ebx,[r11+AHCI_CMD]
        sub     rsp,40
        call    ahci_wake_link
        add     rsp,40
        cmp     [r11+AHCI_CMD],ebx
        jne     failed
        cmp     byte [ticks],0
        jne     failed
        ret
ata_wait_10ms:
        cmp     dword [r11+AHCI_CMD],0x10000016
        jne     failed
        inc     byte [ticks]
        cmp     byte [ticks],2
        ja      failed
        cmp     byte [mode],2
        je      .error
        cmp     byte [mode],1
        je      .stuck
        mov     dword [r11+AHCI_CMD],0x16
        mov     dword [r11+AHCI_SSTS],0x133
.stuck:
        clc
        ret
.error:
        stc
        ret

section '.data' data readable writeable
port rb 128
mode db 0
ticks db 0
