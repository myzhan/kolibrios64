; Native port of the KolibriOS Period utility by navanax and Johnny_B.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 608
WINDOW_CLIENT_HEIGHT = 432
TEXT_CYRILLIC_UTF8 = 1
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'

PAPER = 0xf0f0f0
INK = 0x151515
SELECTED = 0x254870
GRID_X = 50
GRID_Y = 35
SERIES_Y = 190
CELL_W = 26
CELL_H = 21
COLUMNS = 18
MAIN_ROWS = 7
ROWS = MAIN_ROWS+2
ELEMENT_COUNT = 118
PROPERTY_COUNT = 10
PROPERTY_Y = 246
LABEL_X = 125
VALUE_X = 320

virtual at 0x100600000
frame         rd CLIENT_W*CLIENT_H
element_index rq ELEMENT_COUNT+1
selected      rd 1
number        rb 4
end virtual

start:
        cld
        lea     rdi,[element_data]
        lea     rbx,[element_index+8]
        mov     edx,ELEMENT_COUNT
.index:
        mov     [rbx],rdi
        add     rbx,8
        mov     esi,PROPERTY_COUNT+1
.skip_field:
        xor     eax,eax
        mov     ecx,-1
        repne   scasb
        dec     esi
        jnz     .skip_field
        dec     edx
        jnz     .index
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,50 or (30 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .exit
        mov     dword [selected],1
.paint:
        call    paint
.wait:
        mov     edi,EVENT_MASK
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_KEY
        jz      .pointer
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,1
        je      .exit
.pointer:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      .wait
        call    hit_cell
        test    eax,eax
        jz      .wait
        cmp     eax,[selected]
        je      .wait
        mov     [selected],eax
        jmp     .paint
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

; EAX packed client coordinates. A gap or blank square returns zero.
hit_cell:
        mov     ecx,eax
        shr     ecx,16
        movzx   eax,ax
        sub     eax,GRID_X
        cmp     eax,COLUMNS*CELL_W
        jae     .miss
        xor     edx,edx
        mov     r8d,CELL_W
        div     r8d
        cmp     edx,CELL_W-1
        jae     .miss
        mov     r9d,eax
        mov     eax,ecx
        sub     eax,GRID_Y
        xor     r10d,r10d
        cmp     eax,MAIN_ROWS*CELL_H
        jb      .row
        mov     eax,ecx
        sub     eax,SERIES_Y
        cmp     eax,2*CELL_H
        jae     .miss
        mov     r10d,MAIN_ROWS
.row:
        xor     edx,edx
        mov     r8d,CELL_H
        div     r8d
        cmp     edx,CELL_H-1
        jae     .miss
        add     eax,r10d
        imul    eax,COLUMNS
        add     eax,r9d
        lea     rdx,[grid]
        movzx   eax,byte [rdx+rax]
        ret
.miss:
        xor     eax,eax
        ret

paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,PAPER
        xor     r12d,r12d
.period:
        lea     rcx,[roman_numbers]
        lea     rcx,[rcx+r12*4]
        imul    esi,r12d,CELL_H
        add     esi,GRID_Y+2
        mov     edi,19
        mov     edx,INK
        call    draw_text
        inc     r12d
        cmp     r12d,MAIN_ROWS
        jb      .period
        canvas_text 12,SERIES_Y+2,INK,lanthanides
        canvas_text 12,SERIES_Y+CELL_H+2,INK,actinides

        xor     r12d,r12d
.cell:
        lea     rax,[grid]
        movzx   r13d,byte [rax+r12]
        test    r13d,r13d
        jz      .next_cell
        mov     eax,r12d
        xor     edx,edx
        mov     ecx,COLUMNS
        div     ecx
        imul    r14d,edx,CELL_W
        add     r14d,GRID_X
        imul    r15d,eax,CELL_H
        add     r15d,GRID_Y
        mov     ecx,0xe19123
        cmp     edx,2
        jb      .selection
        mov     ecx,0x559beb
        cmp     edx,12
        jb      .series
        mov     ecx,0xf0c314
.series:
        cmp     eax,MAIN_ROWS
        jb      .selection
        add     r15d,SERIES_Y-GRID_Y-MAIN_ROWS*CELL_H
        mov     ecx,0x73beeb
.selection:
        xor     ebp,ebp
        mov     eax,SELECTED
        mov     ebx,0xffffff
        cmp     r13d,[selected]
        cmove   ecx,eax
        cmove   ebp,ebx
        mov     edi,r14d
        mov     esi,r15d
        mov     edx,CELL_W-1
        mov     r8d,CELL_H-1
        call    fill_box
        lea     rax,[element_index]
        mov     rsi,[rax+r13*8]
        add     r14d,9
        cmp     byte [rsi+1],0
        je      .position
        sub     r14d,3
.position:
        add     r15d,6
        imul    eax,r15d,STRIDE
        lea     r8,[frame]
        add     r8,rax
        lea     r8,[r8+r14*4]
        mov     ebx,ebp
        call    draw_text6
.next_cell:
        inc     r12d
        cmp     r12d,COLUMNS*ROWS
        jb      .cell

        canvas_text LABEL_X,PROPERTY_Y,INK,atomic_number
        mov     eax,[selected]
        lea     rdi,[number]
        call    format_decimal
        canvas_text VALUE_X,PROPERTY_Y,INK,number
        mov     eax,[selected]
        lea     r13,[element_index]
        mov     r13,[r13+rax*8]
        xor     r12d,r12d
.field:
        imul    r14d,r12d,16
        add     r14d,PROPERTY_Y+16
        mov     edi,LABEL_X
        mov     esi,r14d
        mov     edx,INK
        lea     rcx,[property_labels]
        mov     rcx,[rcx+r12*8]
        call    draw_text
.advance:
        inc     r13
        cmp     byte [r13-1],0
        jne     .advance
        mov     edi,VALUE_X
        mov     esi,r14d
        mov     edx,INK
        mov     rcx,r13
        call    draw_text
        inc     r12d
        cmp     r12d,PROPERTY_COUNT
        jb      .field
        jmp     present_canvas

grid:
        db 1, 16 dup 0, 2
        db 3,4, 10 dup 0, 5,6,7,8,9,10
        db 11,12, 10 dup 0, 13,14,15,16,17,18
        db 19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36
        db 37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54
        db 55,56,57,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86
        db 87,88,89,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118
        db 0,0,58,59,60,61,62,63,64,65,66,67,68,69,70,71,0,0
        db 0,0,90,91,92,93,94,95,96,97,98,99,100,101,102,103,0,0
assert $-grid = ROWS*COLUMNS
roman_numbers db '  I',0,' II',0,'III',0,' IV',0,'  V',0,' VI',0,'VII',0
caption db 'Mendeleev Periodic Table'
.end: db 0
lanthanides db 'Лантаноиды',0
actinides db 'Актиноиды',0
atomic_number db 'Порядковый номер',0
name db 'Название',0
english_name db 'Англ. название',0
mass db 'Атомная масса',0
density db 'Плотность',0
oxidation db 'Степень окисления',0
electronegativity db 'Электроотрицательность',0
melting db 'Температура пл.',0
boiling db 'Температура кип.',0
abundance db 'Распространение в коре',0
discoverer db 'Открытие',0
property_labels dq name,english_name,mass,density,oxidation,electronegativity,melting,boiling,abundance,discoverer

period_element_count = 0
macro period_element symbol, russian, english, mass, density, oxidation, electronegativity, melting, boiling, abundance, discoverer
        db symbol,0,russian,0,english,0,mass,0,density,0,oxidation,0,electronegativity,0,melting,0,boiling,0,abundance,0,discoverer,0
        period_element_count = period_element_count+1
end macro
element_data:
include 'period-data.inc'
assert period_element_count = ELEMENT_COUNT

include '../common/text6.inc'
font6 file '../charsets/fonts/cp866-6x9.raw'
include '../common/canvas.inc'
