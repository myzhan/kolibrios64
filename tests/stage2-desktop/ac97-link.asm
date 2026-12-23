; Exercise the ICH4 MMIO path using ordinary RAM for the two register sets.
; No real PCI, AC-link, or timer accesses. QEMU debug-exit returns 67 on success.
format pe64 efi
entry start
section '.text' code readable executable
include '../../kernel/fasm2_compat.inc'
include '../../kernel/app/api.inc'
FS_EIO = -9
include '../../kernel/drivers/audio/ich-ac97.inc'
include '../../kernel/drivers/audio/sis-ac97.inc'
include '../../kernel/drivers/audio/ac97-link.inc'
include '../../kernel/drivers/audio/ac97-codec.inc'

include '../../user/common/system.inc'
PCM_AC97 = 1
PCM_SB16 = 2
PCM_FM801 = 6
PCM_VIA_AC97 = 7
PCM_EMU10K1X = 8
include '../../kernel/drivers/audio/cd-volume.inc'
pcm_prepare:
        xor     eax,eax
        ret
sb16_mixer_read:
fm801_codec_read:
fm801_codec_write:
via_codec_read:
via_codec_write:
emu_codec_read:
emu_codec_write:
pci_cfg_read:
vmm_map_mmio:
failed:
        mov     eax,34
        jmp     finish

start:
        cld
        sub     rsp,40
        lea     rax,[bus]
        mov     [ac97_bus],rax
        lea     rax,[mix]
        mov     [ac97_mix],rax
        lea     r12,[cases]
.next:
        mov     eax,[r12]
        mov     [bus+AC97_GLOB_STATUS],eax
        mov     eax,[r12+4]
        mov     [bus+AC97_GLOB_CONTROL],eax
        mov     eax,[r12+8]
        mov     [mode],eax
        mov     [bus+AC97_SEMAPHORE],al
        mov     word [bus+SIS_AC97_ANALOG],0xa020
        mov     dword [warm],0
        mov     dword [cold],0
        mov     dword [power],0
        mov     dword [semaphore],0
        mov     word [mix],0x1234
        mov     word [mix+0x26],0x7f00
        mov     word [mix+2],0x8000
        mov     word [mix+0x18],0x8000
        call    ac97_init_codec
        cmp     eax,[r12+12]
        jne     failed
        mov     eax,[warm]
        cmp     eax,[r12+16]
        jne     failed
        mov     eax,[cold]
        cmp     eax,[r12+20]
        jne     failed
        mov     eax,[power]
        cmp     eax,[r12+24]
        jne     failed
        mov     eax,[semaphore]
        cmp     eax,[r12+28]
        jne     failed
        cmp     word [bus+SIS_AC97_ANALOG],0xa020
        jne     failed
        mov     eax,0x8000
        cmp     dword [r12+12],0
        jne     .volumes
        cmp     dword [bus+AC97_GLOB_CONTROL],2
        jne     failed
        xor     eax,eax
.volumes:
        cmp     [mix+2],ax
        jne     failed
        cmp     [mix+0x18],ax
        jne     failed
        add     r12,32
        lea     rax,[cases_end]
        cmp     r12,rax
        jb      .next

        ; The reset register reports headphone capability once power is up.
        ; Other extended control bits must survive the rate change.
        lea     r12,[outputs]
.output:
        mov     dword [bus+AC97_GLOB_STATUS],AC97_PRIMARY_READY
        mov     byte [bus+AC97_SEMAPHORE],0
        mov     dword [power],0
        mov     dword [mode],10
        mov     word [mix+2],0x8000
        mov     word [mix+4],0x8000
        mov     word [mix+0x18],0x8000
        mov     ax,[r12+2]
        mov     [mix+0x28],ax
        mov     ax,[r12+4]
        mov     [mix+0x2a],ax
        mov     word [mix+0x2c],44100
        call    ac97_init_codec
        cmp     eax,[r12+12]
        jne     failed
        mov     ax,[r12+6]
        cmp     [mix+0x2a],ax
        jne     failed
        mov     ax,[r12+8]
        cmp     [mix+0x2c],ax
        jne     failed
        mov     ax,[r12+10]
        cmp     [mix+4],ax
        jne     failed
        xor     eax,eax
        cmp     dword [r12+12],0
        je      .mute
        mov     eax,0x8000
.mute:
        cmp     [mix+2],ax
        jne     failed
        cmp     [mix+0x18],ax
        jne     failed
        add     r12,16
        lea     rax,[outputs_end]
        cmp     r12,rax
        jb      .output
        ; AD1819A uses serial slot requests and SR0, even if the
        ; extended audio registers appear to advertise standard VRA.
        lea     r12,[outputs]
        mov     word [mix+0x7c],0x4144
        mov     word [mix+0x7e],0x5303
        mov     word [mix+0x74],0x4081
        mov     word [mix+0x78],32000
        mov     word [mix+0x28],1
        mov     word [mix+0x2a],0x3212
        mov     word [mix+0x2c],44100
        call    .init
        test    eax,eax
        jnz     failed
        cmp     word [mix+0x74],0x4089
        jne     failed
        cmp     word [mix+0x78],48000
        jne     failed
        cmp     word [mix+0x2a],0x3212
        jne     failed
        cmp     word [mix+0x2c],44100
        jne     failed
        ; Failed vendor register reads must not unmute or change SR0.
        mov     word [mix+0x74],0xffff
        mov     word [mix+0x78],32000
        call    .init
        cmp     eax,FS_EIO
        jne     failed
        cmp     word [mix+2],0x8000
        jne     failed
        cmp     word [mix+0x18],0x8000
        jne     failed
        cmp     word [mix+0x78],32000
        jne     failed
        ; A different Analog Devices codec must use standard VRA.
        mov     word [mix+0x7e],0x5361
        call    .init
        test    eax,eax
        jnz     failed
        cmp     word [mix+0x78],32000
        jne     failed
        cmp     word [mix+0x2a],0x3211
        jne     failed
        cmp     word [mix+0x2c],48000
        jne     failed
        ; Six linked steps equal -9 dB. Master and auxiliary mute bits
        ; remain independent. The stream's PCM gain is never rewritten.
        mov     word [mix],0x10
        mov     word [mix+2],0x803f
        mov     word [mix+4],0x0b0b
        mov     word [mix+0x18],0x0808
        mov     eax,6
        call    ac97_set_attenuation
        test    eax,eax
        jnz     failed
        cmp     word [mix+2],0x8606
        jne     failed
        cmp     word [mix+4],0x0606
        jne     failed
        mov     word [mix],0
        mov     eax,31
        call    ac97_set_attenuation
        test    eax,eax
        jnz     failed
        cmp     word [mix+2],0x9f1f
        jne     failed
        cmp     word [mix+4],0x0606
        jne     failed
        mov     eax,64
        call    ac97_set_attenuation
        cmp     eax,FS_EIO
        jne     failed
        mov     word [mix],0x10
        mov     word [mix+4],0xffff
        xor     eax,eax
        call    ac97_set_attenuation
        cmp     eax,FS_EIO
        jne     failed
        cmp     word [mix+2],0x9f1f
        jne     failed
        cmp     word [mix+0x18],0x0808
        jne     failed
        ; Exercise a writable AC97 CD input. Preserve reserved bits and
        ; keep master and digital PCM independent of input attenuation.
        mov     word [mix+0x12],0xa028
        mov     ecx,PCM_CD_GET
        call    pcm_cd_control
        test    rax,rax
        jnz     failed
        mov     ecx,PCM_CD_SET
        mov     edx,24
        call    pcm_cd_control
        cmp     rax,24
        jne     failed
        cmp     word [mix+0x12],0x2727
        jne     failed
        mov     ecx,PCM_CD_SET
        mov     edx,32
        call    pcm_cd_control
        cmp     rax,APP_EINVAL
        jne     failed
        mov     ecx,PCM_CD_GET
        call    pcm_cd_control
        cmp     rax,24
        jne     failed
        mov     ecx,PCM_CD_SET
        xor     edx,edx
        call    pcm_cd_control
        test    rax,rax
        jnz     failed
        cmp     word [mix+0x12],0xbf3f
        jne     failed
        cmp     qword [pcm_volume_sequence],2
        jne     failed
        cmp     word [mix+2],0x9f1f
        jne     failed
        cmp     word [mix+0x18],0x0808
        jne     failed
        mov     eax,33
        jmp     finish
.init:
        mov     word [mix+2],0x8000
        mov     word [mix+0x18],0x8000
        mov     dword [power],0
        jmp     ac97_init_codec
finish:
        out     0xf4,eax
        hlt

; Respond to the driver's timed polls, including delayed power and link
; readiness. Verify the master and PCM channels stay muted while waiting.
pcm_io_delay:
        cmp     word [mix+2],0x8000
        jne     failed
        cmp     word [mix+0x18],0x8000
        jne     failed
        cmp     eax,10
        je      .busy
        cmp     eax,100
        je      .cold
        cmp     eax,1000
        je      .link
        cmp     eax,5000
        jne     failed
        cmp     word [mix],0
        jne     failed
        cmp     word [mix+0x26],0
        jne     failed
        inc     dword [power]
        cmp     dword [mode],4
        je      .done
        cmp     dword [mode],6
        je      .bad_power
        cmp     dword [mode],8
        je      .timer_error
        cmp     dword [power],2
        jb      .done
        mov     word [mix+0x26],15
        cmp     dword [mode],10
        jne     .done
        mov     ax,[r12]
        mov     [mix],ax
        jmp     .done
.bad_power:
        mov     word [mix+0x26],-1
        jmp     .done
.busy:
        inc     dword [semaphore]
        cmp     dword [mode],3
        je      .done
        mov     byte [bus+AC97_SEMAPHORE],0
        jmp     .done
.cold:
        cmp     dword [bus+AC97_GLOB_CONTROL],0
        jne     failed
        inc     dword [cold]
        jmp     .done
.link:
        cmp     dword [bus+AC97_GLOB_CONTROL],6
        jne     .after_cold
        inc     dword [warm]
        cmp     dword [mode],2
        je      .done
        jmp     .ready
.after_cold:
        cmp     dword [bus+AC97_GLOB_CONTROL],2
        jne     failed
.ready:
        mov     dword [bus+AC97_GLOB_STATUS],AC97_PRIMARY_READY
.done:
        clc
        ret
.timer_error:
        stc
        ret

; Status, control, mode, result, warm polls, cold resets, power polls, CAS polls.
cases:
        dd 0x100,2,0,0,0,0,2,0
        dd 0,2,1,0,1,0,2,1
        dd 0,2,2,0,1000,1,2,0
        dd 0,0,0,0,0,1,2,0
        dd 0x100,2,3,FS_EIO,0,0,0,100
        dd 0x100,2,4,FS_EIO,0,0,200,0
        dd 0x100,2,6,FS_EIO,0,0,1,0
        dd 0x100,2,8,FS_EIO,0,0,1,0
        dd -1,0,0,FS_EIO,0,0,0,0
        dd 0,-1,0,FS_EIO,0,0,0,0
cases_end:

; Capabilities, extended ID, old control, new control, rate, headphone, result.
outputs:
        dw 0x10,3,0xa526,0xa525,48000,0
        dd 0
        dw 0,1,0x1141,0x1141,48000,0x8000
        dd 0
        dw 0x10,0,0x8822,0x8822,44100,0
        dd 0
        dw 0,0xffff,0x3310,0x3310,44100,0x8000
        dd 0
        dw 0x10,1,0xffff,0xffff,44100,0x8000
        dd FS_EIO
        dw 0xffff,0,0x1180,0x1180,44100,0x8000
        dd FS_EIO
outputs_end:
section '.data' data readable writeable
pcm_volume_sequence dq 0
pcm_backend db PCM_AC97
ac97_qemu_ich db 0
sb16_base dw 0
align 8
ac97_bus dq 0
ac97_mix dq 0
ac97_sis db 0
align 4
mode dd 0
warm dd 0
cold dd 0
power dd 0
semaphore dd 0
bus: rb 0x50
mix: rb 0x80
