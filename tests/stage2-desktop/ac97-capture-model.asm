; Exercise the input BDL against in-memory ICH and SiS register layouts.
format pe64 efi
entry start
section '.text' code readable executable
include '../../kernel/fasm2_compat.inc'
include '../../kernel/app/api.inc'
include '../../user/common/system.inc'
FS_EIO = -9
FS_EBUSY = -12
PCM_AC97 = 1
AC97_SLOTS = 32

macro ac97_in reg
        mov     reg,[rdx]
end macro
macro ac97_out reg
        local done
        mov     [rdx],reg
        cmp     rdx,bus+0x0b
        jne     done
        cmp     al,2
        jne     done
        cmp     byte [wedged],0
        jne     done
        mov     byte [rdx],0
        mov     byte [bus+4],0
done:
end macro
include '../../kernel/drivers/audio/ac97-capture.inc'

pcm_prepare:
fsys_check_range:
        xor     eax,eax
        ret
fsys_copy_to_user:
        mov     rdi,rcx
        mov     rsi,rdx
        mov     rcx,r8
        rep movsb
        xor     eax,eax
        ret
pmm_alloc_pci_dma16k:
        lea     rdx,[dma]
        xor     eax,eax
        ret
ac97_link_read:
        movzx   eax,word [codec+rax]
        clc
        ret
ac97_link_write:
        mov     edx,eax
        shr     edx,16
        mov     [codec+rdx],ax
        clc
        ret

start:
        cld
        sub     rsp,40
        lea     rax,[bus]
        mov     [ac97_bus],rax
        lea     rax,[bdl]
        mov     [ac97_pages],rax
        mov     word [codec+0x1a],0x0303
        mov     word [codec+0x1c],0x8202
        mov     byte [bus+0x1b],1     ; unrelated PCM output stays running
        mov     byte [bus+6],1
        mov     byte [bus+8],1
.test:
        call    begin_capture
        test    eax,eax
        jnz     failed
        cmp     word [codec+0x1a],0x0404
        jne     failed
        cmp     word [codec+0x1c],0
        jne     failed
        cmp     byte [bus+0x0b],1
        jne     failed
        cmp     byte [bus+5],3
        jne     failed
        lea     rbx,[bdl+0x200]
        cmp     [bus],ebx
        jne     failed
        movzx   eax,[ac97_sis]
        inc     eax
        shl     eax,11
        xor     ecx,ecx
.list:
        cmp     [rbx+rcx*8+4],eax
        jne     failed
        mov     edx,ecx
        and     edx,3
        shl     edx,12
        lea     rdx,[dma+rdx]
        cmp     [rbx+rcx*8],edx
        jne     failed
        inc     ecx
        cmp     ecx,32
        jb      .list
        mov     dword [dma],0x1234abcd
        mov     dword [dma+4092],0xfedc9876
        call    read_capture
        test    eax,eax
        jnz     failed
        mov     byte [bus+4],1
        call    read_capture
        cmp     eax,4096
        jne     failed
        cmp     dword [outbuf],0x1234abcd
        jne     failed
        cmp     dword [outbuf+4092],0xfedc9876
        jne     failed
        cmp     byte [bus+5],4
        jne     failed
        ; Trigger FIFO error using the device-specific status offset.
        movzx   eax,[ac97_sis]
        mov     byte [bus+rax*2+6],0x11
        call    read_capture
        cmp     eax,FS_EIO
        jne     failed
        cmp     qword [ac97_capture_owner],0
        jne     failed
        cmp     byte [bus+0x0b],0
        jne     failed
        cmp     byte [bus+0x1b],1
        jne     failed
        cmp     word [codec+0x1a],0x0303
        jne     failed
        cmp     word [codec+0x1c],0x8202
        jne     failed
        lea     rdi,[dma]
        xor     eax,eax
        mov     ecx,16384/8
        repe scasq
        jne     failed
        cmp     byte [ac97_sis],0
        jne     .timeout
        mov     byte [ac97_sis],1
        jmp     .test
.timeout:
        mov     byte [wedged],1
        call    begin_capture
        cmp     eax,FS_EIO
        jne     failed
        mov     byte [wedged],0
        call    begin_capture
        cmp     eax,FS_EIO
        jne     failed
        mov     eax,33
        jmp     finish
begin_capture:
        mov     ecx,1
        mov     edx,PCM_CAPTURE_START
        mov     r8d,PCM_CAPTURE_LINE
        jmp     ac97_capture_control
read_capture:
        mov     ecx,1
        mov     edx,PCM_CAPTURE_READ
        lea     r8,[outbuf]
        mov     r9d,4096
        jmp     ac97_capture_control
failed:
        mov     eax,34
finish:
        out     0xf4,eax
        hlt
section '.data' data readable writeable
ac97_capture_owner dq 0
ac97_capture_pages dq 0
ac97_capture_next dd 0
ac97_capture_source dw 0
ac97_capture_gain dw 0
ac97_capture_dead db 0
pcm_backend db PCM_AC97
ac97_sis db 0
wedged db 0
ac97_bus dq 0
ac97_pages dq 0
bus: rb 64
codec: rb 128
bdl: rb 4096
dma: rb 16384
outbuf: rb 4096
