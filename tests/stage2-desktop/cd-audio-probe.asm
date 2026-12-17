; Read real QEMU data media, then exercise the scripted MMC audio device.
use64
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
include '../../user/common/disk.inc'
include '../../user/common/system.inc'
virtual at 0x100600000
stage   rb 1
status  rq 1
        rb 4096-16
tracks  rb OPTICAL_TOC_BYTES
end virtual

macro check tag,op,arg,offset,expected
        mov     byte [stage],tag
        mov     esi,op
        mov     r10,arg
        mov     r8,offset
        call    optical
        cmp     rax,expected
        jne     report
end macro

start:
        xor     ebx,ebx
        check '1',OPTICAL_AUDIO_TOC,tracks,0,-3
        check '2',OPTICAL_AUDIO_RESUME+1,0,0,-1
        mov     esi,OPTICAL_TRAY_LIST
        call    optical
        mov     r14,rax
        mov     r15d,2
.next:
        bsf     rbx,r14
        jz      report
        btr     r14,rbx
        check '3',OPTICAL_AUDIO_TOC,0x100800000-799,0,-11
        check '4',OPTICAL_AUDIO_TOC,tracks,0,1
        cmp     dword [tracks],150
        jne     report
        cmp     byte [tracks+OPTICAL_TRACK_NUMBER],1
        jne     report
        test    byte [tracks+OPTICAL_TRACK_CONTROL],OPTICAL_TRACK_DATA
        jz      report
        cmp     dword [tracks+8],182
        jne     report
        cmp     byte [tracks+8+OPTICAL_TRACK_NUMBER],0xaa
        jne     report
        dec     r15d
        jnz     .next
        check '5',OPTICAL_AUDIO_TOC,tracks,0,2
        cmp     dword [tracks],4499
        jne     report
        cmp     dword [tracks+4],3
        jne     report
        cmp     dword [tracks+8],9000
        jne     report
        cmp     dword [tracks+12],0x404
        jne     report
        cmp     dword [tracks+16],13500
        jne     report
        cmp     dword [tracks+20],0xaa
        jne     report
        lea     rdi,[tracks+24]
        mov     ecx,(OPTICAL_TOC_BYTES-24)/8
        xor     eax,eax
        repe scasq
        jne     report
        check '6',OPTICAL_AUDIO_PLAY,0,0,-1
        check '7',OPTICAL_AUDIO_PLAY,0x100000003,0,-1
        check '8',OPTICAL_AUDIO_PLAY,2,0,-1
        check '9',OPTICAL_AUDIO_PLAY,4,0,-1
        check 'A',OPTICAL_AUDIO_PLAY,3,4501,-1
        check 'B',OPTICAL_AUDIO_PLAY,3,0x100000000,-1
        check 'C',OPTICAL_AUDIO_PLAY,3,76,0
        check 'D',OPTICAL_AUDIO_PAUSE,0,0,0
        check 'E',OPTICAL_AUDIO_RESUME,0,0,0
        check 'F',OPTICAL_AUDIO_STOP,0,0,0
        mov     dword [tracks],0x12345678
        mov     r15d,9
.malformed:
        check 'G',OPTICAL_AUDIO_TOC,tracks,0,-9
        cmp     dword [tracks],0x12345678
        jne     report
        dec     r15d
        jnz     .malformed
        check 'H',OPTICAL_AUDIO_TOC,tracks,0,99
        cmp     dword [tracks+99*8],100*4500
        jne     report
        cmp     byte [tracks+99*8+OPTICAL_TRACK_NUMBER],0xaa
        jne     report
        mov     byte [stage],'P'
report:
        mov     [status],rax
        lea     rsi,[marker]
        lea     rdx,[stage]
        mov     r10d,9
        xor     edi,edi
        mov     eax,11
        syscall
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2
optical:
        mov     rdx,rbx
        mov     edi,SYSTEM_OPTICAL_TRAY
        mov     eax,SYS_SYSTEM
        syscall
        ret
marker db '/STATUS.BIN',0
