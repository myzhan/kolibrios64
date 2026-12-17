; Native port of Art J's CPU latency histogram.
WINDOW_CLIENT_WIDTH = 320
WINDOW_CLIENT_HEIGHT = 568
DEMO_X = 0
DEMO_Y = 0
include '../common/rgb-demo.inc'

PAPER = 0xbaa6a0
INK = 0x703030
ROWS = 512
PLOT_LEFT = 17
PLOT_TOP = 12
PLOT_WIDTH = CLIENT_W - PLOT_LEFT
SAMPLES_PER_BATCH = 32768
BATCHES_PER_FRAME = 8

virtual at RGB_DATA_END
counts rq ROWS
deadline rq 1
maximum rq 1
samples rq 1
delta rq 1
pixel rd 1
number rb 24
end virtual

main:
        set_native_caption title
        lea     rdi,[counts]
        mov     ecx,ROWS
        mov     eax,1
        rep stosq
        canvas_box 0, 0, CLIENT_W, CLIENT_H, PAPER
        canvas_box 16, PLOT_TOP, 1, ROWS, 0
        mov     ebx,PLOT_TOP
        mov     r12d,2
.axis:
        canvas_box 14, ebx, 2, 1, 0
        mov     eax,r12d
        lea     rdi,[number]
        call    format_decimal
        canvas_text 4, ebx, 0, number
        inc     r12d
        add     ebx,80
        cmp     ebx,PLOT_TOP+ROWS-16
        jbe     .axis
        canvas_text 22, 0, 0, axes
        call    present_canvas
        call    ticks
        add     rdx,10
        mov     [deadline],rdx
.batch:
        mov     ebp,BATCHES_PER_FRAME
.sample:
        call    measure
        dec     ebp
        jnz     .sample
        mov     eax,SYS_WAIT_EVENT
        mov     edi,EVENT_KEY
        xor     esi,esi
        syscall
        test    eax,eax
        js      quit
        cmp     rdx,[deadline]
        jb      .input
        add     rdx,10
        mov     [deadline],rdx
        push    rax
        call    present_stats
        pop     rax
.input:
        test    eax,EVENT_KEY
        jz      .batch
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,1
        jne     .batch
        jmp     quit

ticks:
        mov     eax,SYS_WAIT_EVENT
        xor     edi,edi
        xor     esi,esi
        syscall
        ret

; Keep sampling separate from the painting and event loop so those
; operations do not appear in the distribution between timestamp reads.
measure:
        mov     ecx,SAMPLES_PER_BATCH
        lea     r8,[counts]
        lea     r10,[frame]
        rdtsc
        shl     rdx,32
        or      rax,rdx
        mov     r9,rax
.next:
        rdtsc
        shl     rdx,32
        or      rax,rdx
        mov     rdx,rax
        sub     rdx,r9
        mov     r9,rax
        jbe     .skip
        cmp     rdx,[maximum]
        jbe     .range
        mov     [maximum],rdx
.range:
        cmp     rdx,100
        jb      .skip
        mov     [delta],rdx
        fldlg2
        fild    qword [delta]
        fyl2x
        fimul   dword [y_scale]
        fistp   dword [pixel]
        mov     eax,[pixel]
        sub     eax,160
        cmp     eax,ROWS
        jae     .skip
        add     qword [r8+rax*8],1
        fld     qword [x_scale]
        fild    qword [r8+rax*8]
        fyl2x
        fistp   dword [pixel]
        mov     edx,[pixel]
        cmp     edx,PLOT_WIDTH
        jae     .skip
        add     eax,PLOT_TOP
        imul    eax,CLIENT_W
        lea     eax,[rax+rdx+PLOT_LEFT]
        mov     dword [r10+rax*4],INK
.skip:
        dec     ecx
        jnz     .next
        add     qword [samples],SAMPLES_PER_BATCH
        ret

present_stats:
        canvas_box 0, 536, CLIENT_W, 32, PAPER
        canvas_text 8, 536, 0, sample_label
        mov     rax,[samples]
        lea     rdi,[number]
        call    format_decimal
        canvas_text 80, 536, 0, number
        canvas_text 8, 552, 0, max_label
        mov     rax,[maximum]
        lea     rdi,[number]
        call    format_decimal
        canvas_text 120, 552, 0, number
        jmp     present_canvas

title db 'Latency test'
.end:
axes db 'log10(cycles) / log2(count)',0
sample_label db 'Samples:',0
max_label db 'Max. cycles:',0
y_scale dd 80
x_scale dq 7.2
