; Shared hardware viewer, keyboard navigation and transactional report export.
ROW_Y = 74
ROW_H = 17
ROWS = 13
LINE_CAP = 96
REPORT_ROWS = 32
INK = 0x172737
CLIENT_WHITE = 0xFFFFFF
STRIPE = 0xE4E9EE
BUTTON = 0xCFD8DF
SYS_MUTATE = 11
STREAM_BEGIN = 6
STREAM_APPEND = 7
STREAM_COMMIT = 8
STREAM_CANCEL = 9

virtual at 0x100600000
frame       rd CLIENT_W * CLIENT_H
devices     rb HW_RECORD_LIMIT * HW_RECORD_SIZE
report      rb LINE_CAP * REPORT_ROWS
line        rb LINE_CAP
number      rb 24
count       rd 1
top         rd 1
status      rq 1
if defined HW_ALT_SIZE
stride_bytes rd 1
alternate rb 1
end if
end virtual

macro report_address dst, item
        lea     dst,[item]
if defined HW_ALT_SIZE
        cmp     byte [alternate],0
        je      @f
        lea     dst,[alt_#item]
@@:
end if
end macro

macro report_offset
        mov     eax,r12d
if defined HW_ALT_SIZE
        imul    eax,[stride_bytes]
else
        imul    eax,HW_RECORD_SIZE
end if
        lea     rsi,[devices]
        add     rsi,rax
end macro

start:
if defined HW_ALT_SIZE
        mov     byte [alternate],0
        mov     dword [stride_bytes],HW_RECORD_SIZE
end if
        cld
.rescan:
        mov     dword [top], 0
        mov     dword [count], 0
        lea     rax, [controls]
        mov     [status], rax
        call    scan_devices
.paint:
        call    paint
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ebx, ax
        shr     eax, 16
        sub     eax, 9
        cmp     eax, 29
        jae     .wait
if defined HW_ALT_SIZE
        lea     eax,[rbx-278]
        cmp     eax,138
        jb      .toggle
end if
        sub     ebx, 428
        cmp     ebx, 84
        jb      .save
        sub     ebx, 98
        cmp     ebx, 98
        jb      .rescan
        jmp     .wait
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        cmp     edx, 1
        je      .exit
if defined HW_ALT_SIZE
        cmp     edx,0x3d
        jne     .normal
.toggle:
        xor     byte [alternate],1
        mov     eax,HW_RECORD_SIZE
        mov     ecx,HW_ALT_SIZE
        cmovnz  eax,ecx
        mov     [stride_bytes],eax
        jmp     .rescan
.normal:
end if
        cmp     edx, 0x3c
        je      .save
        cmp     edx, 0x3f
        je      .rescan
        mov     eax, [top]
        mov     ebx, [count]
        xor     ecx, ecx
        sub     ebx, ROWS
        cmovs   ebx, ecx
        cmp     edx, 0x148
        je      .up
        cmp     edx, 0x150
        je      .down
        cmp     edx, 0x149
        je      .page_up
        cmp     edx, 0x151
        je      .page_down
        cmp     edx, 0x147
        je      .home
        cmp     edx, 0x14f
        je      .end
        jmp     .wait
.up:
        dec     eax
        jmp     .clamp
.down:
        inc     eax
        jmp     .clamp
.page_up:
        sub     eax, ROWS
        jmp     .clamp
.page_down:
        add     eax, ROWS
        jmp     .clamp
.home:
        xor     eax, eax
        jmp     .clamp
.end:
        mov     eax, ebx
.clamp:
        test    eax, eax
        cmovs   eax, ecx
        cmp     eax, ebx
        cmova   eax, ebx
        mov     [top], eax
        jmp     .paint
.save:
        call    save_report
        mov     ebx,eax
        report_address rax,saved
        report_address rdx,save_failed
        test    ebx,ebx
        cmovnz  rax, rdx
        mov     [status], rax
        jmp     .paint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

paint:
        canvas_box 0, 0, CLIENT_W, CLIENT_H, CLIENT_WHITE
        canvas_text 16, 12, INK, heading
if defined HW_ALT_SIZE
        canvas_box 278,9,138,29,BUTTON
        report_address rcx,toggle_label
        mov     edi,286
        mov     esi,15
        mov     edx,INK
        call    draw_text
end if
        report_address rcx,counter_label
        mov     edi,16
        mov     esi,32
        mov     edx,INK
        call    draw_text
        mov     eax, [count]
        lea     rdi, [number]
        call    format_decimal
        canvas_text 104, 32, INK, number
        canvas_box 428, 9, 84, 29, BUTTON
        canvas_box 526, 9, 98, 29, BUTTON
        canvas_text 438, 15, INK, save_label
        canvas_text 532, 15, INK, rescan_label
        canvas_box 12, 54, 616, 19, BUTTON
        report_address rcx,columns
        mov     edi,16
        mov     esi,55
        mov     edx,INK
        call    draw_text

        mov     r12d, [top]
        lea     r13d, [r12 + ROWS]
        cmp     r13d, [count]
        cmova   r13d, [count]
        mov     r14d, ROW_Y
.row:
        cmp     r12d, r13d
        jae     .status
        test    r12b, 1
        jz      .text
        canvas_box 12, r14d, 616, ROW_H, STRIPE
.text:
        report_offset
        lea     rdi, [line]
        call    format_record
        canvas_text 16, r14d, INK, line
        add     r14d, ROW_H
        inc     r12d
        jmp     .row
.status:
        mov     edi, 16
        mov     esi, 300
        mov     edx, INK
        mov     rcx, [status]
        call    draw_text
        jmp     present_canvas

include 'hardware-format.inc'

save_report:
        mov     edi, STREAM_BEGIN
        report_address rsi,report_path
        xor     edx, edx
        call    mutate
        test    eax, eax
        jnz     .out
        mov     edi, STREAM_APPEND
        report_address rsi,report_heading
        report_address rdx,report_heading_end
        sub     rdx,rsi
        call    mutate
        test    eax, eax
        jnz     .cancel
        xor     r12d, r12d
.batch:
        lea     rdi, [report]
        lea     r13d, [r12 + REPORT_ROWS]
        cmp     r13d, [count]
        cmova   r13d, [count]
.row:
        cmp     r12d, r13d
        jae     .flush
        report_offset
        call    format_record
        mov     ax, 0x0a0d
        stosw
        inc     r12d
        jmp     .row
.flush:
        lea     rsi, [report]
        sub     rdi, rsi
        test    edi, edi
        jz      .commit
        mov     edx, edi
        mov     edi, STREAM_APPEND
        call    mutate
        test    eax, eax
        jnz     .cancel
        cmp     r12d, [count]
        jb      .batch
.commit:
        mov     edi, STREAM_COMMIT
        call    mutate
        test    eax, eax
        jz      .out
.cancel:
        mov     ebx, eax
        mov     edi, STREAM_CANCEL
        call    mutate
        mov     eax, ebx
.out:
        ret
mutate:
        mov     eax, SYS_MUTATE
        syscall
        ret

save_label  db 'Save F2', 0
rescan_label db 'Rescan F5', 0
controls    db 'Up/Down  Page Up/Down  Home/End', 0
columns:
        report_columns
        db 0
report_heading:
        report_title
        db 13,10
        report_columns
        db 13, 10
report_heading_end:

include 'canvas.inc'
