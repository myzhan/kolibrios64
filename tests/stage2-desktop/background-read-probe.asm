use64
include '../../user/common/screen.inc'
include '../../user/common/system.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
stage = 0x100600000
destination = 0x100601ffd
strip = 0x100610000

macro request op,source,xy,extent,expected
        mov     edi,op
        mov     rsi,source
        mov     rdx,xy
        mov     r10,extent
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,expected
        jne     save
end macro

start:
        cld
        mov     byte [stage],'D'
        request SYSTEM_BACKGROUND_RECT,destination,1023 shl 16 or 767,1 shl 16 or 1,0
        request SYSTEM_BACKGROUND_PIXEL,1024*768*3,0,0,-1
        request SYSTEM_BACKGROUND_PIXEL,-1,0,0,-1
        request SYSTEM_BACKGROUND_WRITE,source_pixels,0,1,-1
        request SYSTEM_BACKGROUND_SET_PIXEL,0,0xffffff,0,-1
        request SYSTEM_BACKGROUND_MODE,BACKGROUND_TILE,0,0,0
        request SYSTEM_BACKGROUND_SET_PIXEL,1024*768*3-3,0x556677,0,0
        request SYSTEM_BACKGROUND_PIXEL,1024*768*3-3,0,0,0x556677
        request SYSTEM_BACKGROUND,source_pixels,3 or 5 shl 16,BACKGROUND_TILE,0
iterate <mode,tag>, BACKGROUND_TILE,'T', BACKGROUND_STRETCH,'S', BACKGROUND_TILE,'R'
        mov     byte [stage],tag
        request SYSTEM_BACKGROUND_MODE,mode,0,0,0
        request SYSTEM_BACKGROUND_MODE,BACKGROUND_GRADIENT,0,0,-1
        request SYSTEM_BACKGROUND_MODE,1 shl 32 or mode,0,0,-1
        mov     rbx,mode shl 32 or 5 shl 16 or 3
        request SYSTEM_BACKGROUND_ROW,0,-1,0,rbx
        request SYSTEM_BACKGROUND_PIXEL,0,0,0,0x112233
        request SYSTEM_BACKGROUND_PIXEL,1,0,0,0x661122
        request SYSTEM_BACKGROUND_PIXEL,2,0,0,0x556611
        request SYSTEM_BACKGROUND_PIXEL,8,0,0,0x0004ff
        request SYSTEM_BACKGROUND_PIXEL,42,0,0,15
        request SYSTEM_BACKGROUND_PIXEL,43,0,0,-1
        mov     byte [destination-1],0x51
        mov     byte [destination+32],0x98
        request SYSTEM_BACKGROUND_RECT,destination,1 shl 16 or 1,2 shl 16 or 4,0
        lea     rsi,[expected]
        lea     rdi,[destination]
        mov     ecx,8
        repe cmpsd
        jne     save
        cmp     byte [destination-1],0x51
        jne     save
        cmp     byte [destination+32],0x98
        jne     save
end iterate
        mov     byte [stage],'B'
        request SYSTEM_BACKGROUND_RECT,destination,1 shl 16 or 1,3 shl 16 or 4,-1
        request SYSTEM_BACKGROUND_RECT,destination,1 shl 16 or 1,2 shl 16 or 5,-1
        request SYSTEM_BACKGROUND_RECT,destination,0,1 shl 16,-1
        request SYSTEM_BACKGROUND_RECT,destination,0,1,-1
        request SYSTEM_BACKGROUND_RECT,destination,1 shl 32,1 shl 16 or 1,-1
        request SYSTEM_BACKGROUND_RECT,0x100800000,0,1 shl 16 or 1,-11
        cmp     dword [destination],5
        jne     save
        mov     byte [stage],'P'
        request SYSTEM_BACKGROUND,compact,2 or 2 shl 16,BACKGROUND_BGR24 or BACKGROUND_GRADIENT,-1
        request SYSTEM_BACKGROUND,compact,2 or 2 shl 16,BACKGROUND_BGR24,-1
        request SYSTEM_BACKGROUND,0x100800000,2 or 2 shl 16,BACKGROUND_BGR24 or BACKGROUND_TILE,-11
iterate mode, BACKGROUND_TILE, BACKGROUND_STRETCH
        request SYSTEM_BACKGROUND,compact,2 or 2 shl 16,BACKGROUND_BGR24 or mode,0
        request SYSTEM_BACKGROUND_PIXEL,0,0,0,0x030201
        request SYSTEM_BACKGROUND_PIXEL,9,0,0,0x0c0b0a
        request SYSTEM_BACKGROUND_SET_PIXEL,-1,0,0,-1
        request SYSTEM_BACKGROUND_SET_PIXEL,10,0,0,-1
        request SYSTEM_BACKGROUND_SET_PIXEL,5,0xabffbbcc,0,0
        request SYSTEM_BACKGROUND_PIXEL,3,0,0,0xcc0504
        request SYSTEM_BACKGROUND_PIXEL,6,0,0,0x09ffbb
        request SYSTEM_BACKGROUND_SET_PIXEL,9,0x112233,0,0
        request SYSTEM_BACKGROUND_PIXEL,9,0,0,0x112233
        request SYSTEM_BACKGROUND_SET_PIXEL,9,0x0c0b0a,0,0
        request SYSTEM_BACKGROUND_WRITE,compact,-1,1,-1
        request SYSTEM_BACKGROUND_WRITE,compact,12,1,-1
        request SYSTEM_BACKGROUND_WRITE,compact,11,2,-1
        request SYSTEM_BACKGROUND_WRITE,compact,0,-1,-1
        request SYSTEM_BACKGROUND_WRITE,compact,0,0,-1
        request SYSTEM_BACKGROUND_WRITE,0x100800000,1,1,-11
        request SYSTEM_BACKGROUND_PIXEL,0,0,0,0x030201
        request SYSTEM_BACKGROUND_WRITE,compact,5,3,0
        request SYSTEM_BACKGROUND_PIXEL,3,0,0,0x010504
        request SYSTEM_BACKGROUND_PIXEL,6,0,0,0x090302
        request SYSTEM_BACKGROUND_WRITE,compact,11,1,0
        request SYSTEM_BACKGROUND_PIXEL,9,0,0,0x010b0a
end iterate
        mov     byte [stage],'W'
        lea     rdi,[strip]
        mov     eax,0
.fill:
        stosd
        inc     eax
        cmp     eax,4096*16
        jb      .fill
        request SYSTEM_BACKGROUND,strip,4096 or 16 shl 16,BACKGROUND_STRETCH,0
        request SYSTEM_BACKGROUND_MODE,BACKGROUND_TILE,0,0,0
        request SYSTEM_BACKGROUND_PIXEL,3*(4096*16-1),0,0,65535
        request SYSTEM_BACKGROUND_RECT,destination,15,4096 shl 16 or 1,0
        lea     rsi,[strip+15*4096*4]
        lea     rdi,[destination]
        mov     ecx,4096
        repe cmpsd
        jne     save
        request SYSTEM_BACKGROUND_SET_PIXEL,4096*16*3-3,0x112233,0,0
        request SYSTEM_BACKGROUND_PIXEL,3*(4096*16-1),0,0,0x112233
        request SYSTEM_BACKGROUND_WRITE,compact,4096*16*3-3,3,0
        request SYSTEM_BACKGROUND_PIXEL,3*(4096*16-1),0,0,0x030201
        request SYSTEM_BACKGROUND_PIXEL,3*(4096*16-2),0,0,65534
        mov     byte [stage],'0'
save:
        xor     edi,edi
        lea     rsi,[path]
        mov     rdx,stage
        mov     r10d,1
        mov     eax,11
        syscall
        xor     eax,eax
        xor     edi,edi
        syscall
        ud2
source_pixels dd 0xfe112233,0xab445566,0xff0000,4,5,6,7,8,9,10,11,12,13,14,0xcd00000f
expected dd 5,6,8,9,11,12,14,15
path db '/RESULT.TXT',0
compact db 1,2,3,4,5,6,7,8,9,10,11,12
