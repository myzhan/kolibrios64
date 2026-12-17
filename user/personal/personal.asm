; Color Table by Sergei Steshin, programs/other/personal (see LICENSE).
; Native 64-bit client using the original DTP order, text and grid.
WINDOW_CLIENT_WIDTH = 240
WINDOW_CLIENT_HEIGHT = 280
DEMO_X = 200
DEMO_Y = 200
include '../common/rgb-demo.inc'
include '../common/clipboard.inc'

virtual at RGB_DATA_END
colors rd SC_MAX_SIZE / 4
page rd 1
hex_text rb 10
copied rd 1
end virtual

main:
        set_native_caption caption
.refresh:
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_GET_COLORS
        lea     rsi, [colors]
        mov     edx, SC_MAX_SIZE
        syscall
        cmp     eax, SC_MAX_SIZE
        jne     quit
.paint:
        mov     dword [copied], -1
.draw:
        call    draw_window
        call    present_canvas
.wait:
        mov     edi, EVENT_KEY or EVENT_POINTER or EVENT_REDRAW
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, eax
        js      quit
        test    eax, EVENT_REDRAW
        jnz     .refresh
        test    eax, EVENT_POINTER
        jnz     .pointer
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      quit
        cmp     edx, 0x14b
        je      .back
        cmp     edx, 0x14d
        je      .next
        jmp     .wait
.pointer:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ecx, ax
        shr     eax, 16
        cmp     eax, 32
        jae     .row
        sub     eax, 8
        cmp     eax, 19
        jae     .wait
        sub     ecx, 7
        cmp     ecx, 26
        jb      .back
        sub     ecx, 29
        cmp     ecx, 26
        jae     .wait
.next:
        inc     dword [page]
        jmp     .wrap
.back:
        dec     dword [page]
.wrap:
        and     dword [page], 3
        jmp     .paint
.row:
        sub     ecx, 9
        cmp     ecx, 213
        jae     .wait
        sub     eax, 32
        cmp     eax, 240
        jae     .wait
        xor     edx, edx
        mov     ecx, 20
        div     ecx
        cmp     edx, 19
        je      .wait
        mov     ebx, eax
        call    describe_row
        mov     edi, SYSTEM_CLIP_PUSH
        lea     rsi, [hex_text]
        mov     edx, 9
        mov     r10d, CLIPBOARD_TEXT
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        js      .wait
        mov     [copied], ebx
        jmp     .draw

; EBX = row. Produce R12 = label, R13D = DTP value and #XXXXXXXX.
describe_row:
        imul    eax, [page], 12
        add     eax, ebx
        lea     eax, [rax + rax*2]
        lea     r12, [rows]
        movzx   edx, byte [r12 + rax]
        movzx   eax, word [r12 + rax + 1]
        add     r12, rax
        lea     rax, [colors]
        mov     r13d, [rax + rdx*4]
        mov     edx, r13d
        lea     rdi, [hex_text]
        mov     al, '#'
        stosb
        mov     ecx, 8
        lea     rsi, [digits]
.digit:
        rol     edx, 4
        mov     eax, edx
        and     eax, 15
        mov     al, [rsi + rax]
        stosb
        loop    .digit
        mov     byte [rdi], 0
        ret

draw_window:
        ; Short DTP skins define only the first ten colors. Use these
        ; for the controls and leave extended entries unmodified in the list.
        canvas_box 0, 0, CLIENT_W, CLIENT_H, [colors + SC_WORK]
        canvas_box 7, 8, 26, 19, [colors + SC_WORK_GRAPH]
        canvas_box 8, 9, 24, 17, [colors + SC_WORK_BUTTON]
        canvas_box 36, 8, 26, 19, [colors + SC_WORK_GRAPH]
        canvas_box 37, 9, 24, 17, [colors + SC_WORK_BUTTON]
        canvas_box 73, 8, 120, 19, [colors + SC_WORK_GRAPH]
        canvas_box 74, 9, 118, 17, [colors + SC_WORK_LIGHT]
        mov     r15d, [colors + SC_WORK_BUTTON_TEXT]
        lea     rsi, [arrowa]
        mov     edi, 17
        mov     edx, 13
        call    text6
        lea     rsi, [arrowb]
        mov     edi, 46
        mov     edx, 13
        call    text6
        mov     r15d, [colors + SC_WORK_TEXT]
        lea     rsi, [pages]
        imul    eax, [page], 9
        add     rsi, rax
        mov     edi, 115
        cmp     dword [page], 2
        jb      .header
        sub     edi, 3
.header:
        mov     edx, 13
        call    text6
        canvas_box 8, 31, 215, 241, [colors + SC_WORK_GRAPH]
        xor     ebx, ebx
.list:
        call    describe_row
        imul    r14d, ebx, 20
        add     r14d, 32
        canvas_box 9, r14d, 133, 19, [colors + SC_WORK]
        canvas_box 143, r14d, 79, 19, [colors + SC_WORK]
        lea     esi, [r14 + 3]
        canvas_box 146, esi, 13, 13, [colors + SC_WORK_GRAPH]
        lea     esi, [r14 + 4]
        canvas_box 147, esi, 11, 11, r13d
        mov     r15d, [colors + SC_WORK_TEXT]
        mov     rsi, r12
        mov     edi, 16
        lea     edx, [r14 + 6]
        call    text6
        cmp     ebx, [copied]
        jne     .hex
        canvas_box 161, r14d, 61, 19, [colors + SC_WORK_BUTTON]
        mov     r15d, [colors + SC_WORK_BUTTON_TEXT]
.hex:
        lea     rsi, [hex_text]
        mov     edi, 164
        lea     edx, [r14 + 6]
        call    text6
        inc     ebx
        cmp     ebx, 12
        jb      .list
        ret

; Original 6x9 system glyphs. EDI/EDX = x/y, RSI = text, R15D = ink.
text6:
        imul    edx, STRIDE
        lea     r8, [frame]
        add     r8, rdx
        lea     r8, [r8 + rdi*4]
        lea     r9, [font6]
.char:
        lodsb
        test    al, al
        jz      .done
        movzx   eax, al
        imul    eax, 9
        lea     r10, [r9 + rax]
        mov     rdi, r8
        mov     ecx, 9
.line:
        mov     al, [r10]
        inc     r10
        xor     edx, edx
.pixel:
        shr     al, 1
        jnc     .skip
        mov     [rdi + rdx*4], r15d
.skip:
        inc     edx
        cmp     edx, 5
        jb      .pixel
        add     rdi, STRIDE
        loop    .line
        add     r8, 24
        jmp     .char
.done:
        ret

arrowa db '<', 0
arrowb db '>', 0
digits db '0123456789ABCDEF'
include 'table.inc'
font6 file '../../kernel/desktop/assets/classic-font.raw'
file 'LICENSE'
