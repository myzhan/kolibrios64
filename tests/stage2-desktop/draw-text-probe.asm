use64
include '../../user/common/window.inc'
include '../../user/common/screen.inc'
include '../../user/common/events.inc'
include '../../user/common/setup.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

virtual at 0x100600000
stage rb 1
align 8
result rq 1
redirect = 0x100600ff4
raster = redirect+8
angles = 0x100610000
end virtual

macro draw tag,op,x,y,color,source,length,extra,status
        mov     byte [stage],tag
        mov     edi,op
        mov     esi,(((x) and 65535) shl 16) or ((y) and 65535)
        mov     edx,color
        mov     r10,source
        mov     r8d,length
        mov     r9,extra
        mov     eax,13
        syscall
        mov     [result],rax
        cmp     rax,status
        jne     report
end macro

macro smoothing mode
        mov     byte [stage],'S'
        mov     edi,SYSTEM_SETUP
        mov     esi,SETUP_APPLY
        mov     edx,mode shl 24
        mov     r10d,SETUP_FONT_SMOOTH
        mov     eax,13
        syscall
        mov     [result],rax
        shr     eax,24
        cmp     eax,mode
        jne     report
end macro

macro glyphs x,y,scale,flags,source
        draw 'L',SYSTEM_DRAW_TEXT,x,y,0x88e34b1c or flags or ((scale-1) shl 24),source,0,angles,0
end macro

start:
        cld
        mov     byte [stage],'P'
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,320 or (200 shl 16)
        mov     edx,110 or (110 shl 16)
        xor     r10d,r10d
        mov     eax,13
        syscall
        test    rax,rax
        jnz     report
        mov     edi,SYSTEM_DRAW_RECT
        mov     esi,320
        mov     edx,200
        mov     r10d,0x294689
        mov     eax,13
        syscall
        mov     dword [redirect],96
        mov     dword [redirect+4],28
        lea     rdi,[raster]
        mov     eax,0x37268943
        mov     ecx,96*28
        rep stosd

        draw '1',SYSTEM_DRAW_TEXT,2,2,0xabcdef,small,4,0,0
        draw '2',SYSTEM_DRAW_TEXT,8,16,0x50123456,tall,3,0xddeeff,0
        draw '3',SYSTEM_DRAW_TEXT,12,33,0xb0ac34ef,utf8,0,0,0
        draw '4',SYSTEM_DRAW_TEXT,-3,52,0x61786f43,wide,3,0x052311,0
        draw '5',SYSTEM_DRAW_TEXT,300,178,0x87675522,small,0,0,0
        draw '6',SYSTEM_DRAW_NUMBER,90,3,0xfce578,12345678,5 shl 16,0,0
        draw '7',SYSTEM_DRAW_NUMBER,90,18,0x10785634,value64,(20 shl 16) or DRAW_NUMBER_POINTER or DRAW_NUMBER_QWORD,0,0
        draw '8',SYSTEM_DRAW_NUMBER,90,38,0x40874534,value32,(12 shl 16) or DRAW_NUMBER_HEX or DRAW_NUMBER_POINTER or DRAW_NUMBER_TRIM,0x487623,0
        draw '9',SYSTEM_DRAW_NUMBER,90,54,0x10aabbcc,19,(9 shl 16) or DRAW_NUMBER_BINARY,0,0
        draw 'A',SYSTEM_DRAW_NUMBER,90,79,0x234567,0,(10 shl 16) or DRAW_NUMBER_TRIM,0,0
        draw 'B',SYSTEM_DRAW_TEXT,0,-2,0x38aabbcc,utf8,3,redirect,0
        draw 'C',SYSTEM_DRAW_NUMBER,43,15,0x0876aadb,123,(6 shl 16),redirect,0
        draw 'D',SYSTEM_DRAW_TEXT,0,0,0x480000ff,small,2,redirect,-1
        draw 'E',SYSTEM_DRAW_NUMBER,0,0,0xffffff,1,61 shl 16,0,-1
        draw 'F',SYSTEM_DRAW_NUMBER,0,0,0xffffff,1,(4 shl 16) or DRAW_NUMBER_QWORD,0,-1
        draw 'G',SYSTEM_DRAW_NUMBER,0,0,0xffffff,0x100800000-7,(16 shl 16) or DRAW_NUMBER_QWORD or DRAW_NUMBER_POINTER,0,-11
        draw 'H',SYSTEM_DRAW_TEXT,0,0,0x08ffffff,small,2,bad_buffer,-11
        draw 'I',SYSTEM_DRAW_TEXT,0,0,0x30ffffff,bad_utf8,3,0,-1
        draw 'J',SYSTEM_DRAW_TEXT,0,0,0x20ffffff,0x100800000-1,1,0,-11
        ; The terminating word can cross a page boundary.
        mov     rdi,0x100605ffb
        mov     dword [rdi],0x4160041
        mov     word [rdi+4],0
        draw 'K',SYSTEM_DRAW_TEXT,3,98,0xa0dd55cc,0x100605ffb,0,0,0
        mov     byte [stage],'W'
        xor     edi,edi
        lea     rsi,[output]
        lea     rdx,[redirect]
        mov     r10d,8+96*28*4
        mov     eax,11
        syscall
        test    rax,rax
        jnz     report
        ; The matching 32-bit drawChar fixture covers both smoothing
        ; modes and every scale, including upper/lower diagonal tails.
        mov     dword [angles],384
        mov     dword [angles+4],384
        lea     rdi,[angles+8]
        mov     eax,0x37268943
        mov     ecx,384*384
        rep stosd
        smoothing 1
        glyphs 0,0,1,0,small_edges
        glyphs 0,24,1,DRAW_TEXT_UTF8,tall_edges
        smoothing 2
        glyphs 0,12,1,0,small_edges
        glyphs 0,40,1,DRAW_TEXT_UTF8,tall_edges
        smoothing 0
        glyphs 0,60,2,0,small_scale
        glyphs 0,78,3,0,small_scale
        glyphs 0,105,4,0,small_scale
        glyphs 0,141,5,0,small_scale
        glyphs 0,186,6,0,small_scale
        glyphs 0,240,7,0,small_scale
        glyphs 0,303,8,0,small_scale
        glyphs 248,60,2,DRAW_TEXT_UTF16,wide
        glyphs 248,100,3,DRAW_TEXT_UTF16,wide
        glyphs 248,160,4,DRAW_TEXT_UTF16,wide
        glyphs 248,236,8,DRAW_TEXT_UTF8,tall_scale
        mov     byte [stage],'Y'
        xor     edi,edi
        lea     rsi,[edge_output]
        lea     rdx,[angles+8]
        mov     r10d,384*384*4
        mov     eax,11
        syscall
        test    rax,rax
        jnz     report
        mov     byte [stage],'0'
report:
        xor     edi,edi
        lea     rsi,[marker]
        lea     rdx,[stage]
        mov     r10d,16
        mov     eax,11
        syscall
.wait:
        mov     edi,EVENT_KEY
        mov     esi,100
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_KEY
        jz      .wait
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2
marker db '/RESULT.TXT',0
output db '/MEM.BIN',0
small db 'Hi',0x86,'!',0
tall db 0x86,0x91,0xf1,0
utf8 db 'AéЖ😀',0
wide dw 0x416,0x44f,'5',0
value64 dq 0xffffffffffffffff
value32 dd 0x1a7b
bad_utf8 db 'X',0xc0,0x82,0
bad_buffer dd 8,12

edge_output db '/EDGES.BIN',0
small_edges db 'AWXKzM/7e+823q',0
tall_edges db 'ЖЯÉΩAXNY6',0
small_scale db 'AWQXK',0
tall_scale db 'Жя',0
