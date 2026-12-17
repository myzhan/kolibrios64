; Native check.inc and optionbox.inc examples share the same square marker.
WINDOW_CLIENT_WIDTH = 180
DEMO_X = 50
DEMO_Y = 30
include 'rgb-demo.inc'

virtual at RGB_DATA_END
colors rd SC_BASE_SIZE / 4
end virtual
LABEL_LEN = 12 + GROUPED
ROWS = 3 + GROUPED * 3
main:
        set_native_caption title
        mov     r12d, 1 + GROUPED * 8
.refresh:
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_GET_COLORS
        lea     rsi, [colors]
        mov     edx, SC_BASE_SIZE
        syscall
        cmp     eax, SC_BASE_SIZE
        jne     quit
.redraw:
        mov     r15d, [colors+SC_WORK_TEXT]
        canvas_box 0, 0, CLIENT_W, CLIENT_H, [colors+SC_WORK]
        xor     r13d, r13d
.row:
        lea     rax, [tops]
        movzx   r14d, byte [rax+r13]
        canvas_box 10, r14d, 11, 11, [colors+SC_WORK_GRAPH]
        lea     esi, [r14+1]
        canvas_box 11, esi, 9, 9, [colors+SC_WORK]
        bt      r12d, r13d
        jnc     .label
        lea     esi, [r14+3]
        canvas_box 13, esi, 5, 5, [colors+SC_WORK_GRAPH]
.label:
        mov     eax, r13d
        cmp     eax, 3
        jb      .index
        sub     eax, 3
.index:
        imul    eax, LABEL_LEN
        lea     rbx, [labels]
        add     rbx, rax
        imul    eax, r14d, STRIDE
        lea     rdi, [frame + 3*STRIDE + 25*4]
        add     rdi, rax
        mov     ebp, LABEL_LEN
.glyph:
        movzx   eax, byte [rbx]
        imul    eax, 9
        lea     rsi, [font6]
        add     rsi, rax
        mov     rdx, rdi
        mov     ecx, 9
.line:
        lodsb
        xor     r8d, r8d
.pixel:
        shr     al, 1
        jnc     .skip
        mov     [rdx+r8*4], r15d
.skip:
        inc     r8d
        cmp     r8d, 5
        jb      .pixel
        add     rdx, STRIDE
        loop    .line
        add     rdi, 24
        inc     rbx
        dec     ebp
        jnz     .glyph
        inc     r13d
        cmp     r13d, ROWS
        jb      .row
        call    present_canvas
.wait:
        mov     eax, SYS_WAIT_EVENT
        mov     edi, EVENT_KEY or EVENT_POINTER or EVENT_AUX_POINTER or EVENT_REDRAW
        mov     rsi, EVENT_FOREVER
        syscall
        test    eax, eax
        js      quit
        test    eax, EVENT_REDRAW
        jnz     .refresh
        test    al, EVENT_POINTER or EVENT_AUX_POINTER
        jnz     .pointer
        mov     eax, SYS_READ_KEY
        syscall
        jmp     .wait
.pointer:
        mov     eax, SYS_POLL
        mov     edi, POLL_CLIENT
        syscall
        test    edx, POLL_PRESS or POLL_RIGHT_PRESS or POLL_MIDDLE_PRESS
        jz      .wait
        movzx   edx, ax
        sub     edx, 10
        cmp     edx, 11 + 4 + LABEL_LEN*6
        ja      .wait
        shr     eax, 16
        lea     rdx, [tops]
        xor     ecx, ecx
.hit:
        movzx   esi, byte [rdx+rcx]
        sub     esi, eax
        neg     esi
        cmp     esi, 11
        jbe     .select
        inc     ecx
        cmp     ecx, ROWS
        jb      .hit
        jmp     .wait
.select:
if GROUPED
        mov     eax, 7
        mov     edx, 7 shl 3
        cmp     ecx, 3
        cmovb   eax, edx
        and     r12d, eax
        bts     r12d, ecx
else
        btc     r12d, ecx
end if
        jmp     .redraw

tops db 15,30,45,80,95,110
font6 file '../../kernel/desktop/assets/classic-font.raw'
