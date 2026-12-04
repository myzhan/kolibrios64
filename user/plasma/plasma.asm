; Native port of the KolibriOS Plasma demo by Jarek Pelczar.
WINDOW_CLIENT_WIDTH = 640
WINDOW_CLIENT_HEIGHT = 400
DEMO_X = 110
DEMO_Y = 110
DEMO_PERIOD = 1
include '../common/indexed-demo.inc'

virtual at DEMO_DATA_END
x_sine rq CLIENT_W
end virtual

initialize:
        fninit
        xor     ebx, ebx
.palette:
        mov     eax, ebx
        inc     eax
        cmp     ebx, 64
        jb      .color
        mov     eax, ebx
        sub     eax, 64
        shl     eax, 8
        or      eax, 63
        cmp     ebx, 128
        jb      .color
        mov     eax, ebx
        sub     eax, 128
        shl     eax, 16
        or      eax, 0x3f3f
        cmp     ebx, 192
        jb      .color
        mov     eax, 0x3f3f3f
.color:
        lea     rdi, [palette]
        mov     [rdi + rbx*4], eax
        inc     ebx
        cmp     ebx, 256
        jb      .palette
        ; The original stores pi/180 as a single and the vertical
        ; contribution as a single before rounding the final sum.
        sub     rsp, 16
        fldpi
        fidiv   dword [degrees]
        fstp    dword [rsp]
        xor     ebx, ebx
        lea     rdi, [x_sine]
.column:
        mov     [rsp + 4], ebx
        fld     dword [rsp]
        fimul   dword [three]
        fimul   dword [rsp + 4]
        fsin
        fmul    dword [amplitude]
        fstp    qword [rdi + rbx*8]
        inc     ebx
        cmp     ebx, CLIENT_W
        jb      .column
        lea     rsi, [indices]
        xor     ebx, ebx
.row:
        mov     [rsp + 4], ebx
        fld     dword [rsp]
        fimul   dword [five]
        fimul   dword [rsp + 4]
        fsin
        fmul    dword [amplitude]
        fstp    dword [rsp + 8]
        xor     ecx, ecx
.pixel:
        fld     qword [rdi + rcx*8]
        fadd    dword [rsp + 8]
        fiadd   dword [bias]
        fistp   dword [rsp + 12]
        mov     eax, [rsp + 12]
        inc     eax
        mov     [rsi], al
        inc     rsi
        inc     ecx
        cmp     ecx, CLIENT_W
        jb      .pixel
        inc     ebx
        cmp     ebx, CLIENT_H
        jb      .row
        add     rsp, 16
        ret

advance:
        lea     rdi, [palette + 4]
        lea     rsi, [rdi + 4]
        mov     edx, [rdi]
        mov     ecx, 254
        rep movsd
        mov     [rdi], edx
        ret

degrees dd 180
three dd 3
five dd 5
amplitude dd 63.5
bias dd 127
