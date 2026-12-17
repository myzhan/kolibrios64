; Native Clipboard Viewer, based on the KolibriOS utility.
use64
TEXT_UNICODE_UTF8 = 1
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/clipboard.inc'
include '../common/editor-limits.inc'
include '../common/console.inc'
include '../common/screen.inc'

ROW_Y = 54
ROW_H = 20
VISIBLE_ROWS = 10
DETAIL_ROWS = 12
BUTTON_X = 24
BUTTON_Y = 269
BUTTON_STEP = 144
BUTTON_W = 136
BUTTON_H = 28
DETAIL_TEXT = 1
DETAIL_HEX = 2
DETAIL_IMAGE = 3
DETAIL_FOOTER = 295
IMAGE_X = 24
IMAGE_Y = 57
IMAGE_W = 592
IMAGE_H = 230
IMAGE_HEADER_BYTES = 28

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
data            rb DETAIL_ROWS * 64 + 8
text            rb 64 * 3 + 1
converted       rb 64 * 3
preview_codec   db 1
open_cedit      db 1
decimal         rb 21
revision        rq 1
item_count      rd 1
page_first      rd 1
selection       rd 1
detail_offset   rd 1
detail_size     rd 1
detail_mode     db 1
detail_type     db 1
detail_message  rq 1
editor_args     rb 56
image_ptr       rq 1
image_source_w  rd 1
image_source_h  rd 1
image_width     rd 1
image_height    rd 1
image_left      rd 1
image_top       rd 1
end virtual

start:
        cld
        set_native_caption caption
        mov     qword [revision], -1
.refresh:
        mov     edi, SYSTEM_CLIP_COUNT
        mov     eax, SYS_SYSTEM
        syscall
        cmp     rdx, [revision]
        je      .wait
        mov     [revision], rdx
        mov     [item_count], eax
        call    clamp_page
        cmp     eax, [selection]
        jbe     .close_removed
        cmp     byte [detail_mode], 0
        je      .paint
        call    detail_metadata
        jc      .close_removed
        ; Keep the current text/hex presentation when an item is appended.
        jmp     .paint
.close_removed:
        mov     byte [detail_mode], 0
.paint:
        call    paint_viewer
.wait:
        mov     edi, EVENT_MASK or EVENT_CLIPBOARD
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_CLIPBOARD
        jnz     .refresh
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jz      .refresh
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .refresh
        movzx   ebx, ax
        shr     eax, 16
        cmp     byte [detail_mode], 0
        je      .list_click
        cmp     eax, DETAIL_FOOTER
        jb      .wait
        cmp     ebx, 440
        jb      .wait
        cmp     ebx, 616
        jae     .wait
        jmp     .edit_text
.list_click:
        sub     eax, ROW_Y
        cmp     eax, VISIBLE_ROWS * ROW_H
        jb      .open_item
        sub     eax, BUTTON_Y - ROW_Y
        cmp     eax, BUTTON_H
        jae     .wait
        lea     eax, [rbx - BUTTON_X]
        cmp     eax, BUTTON_STEP * 4
        jae     .wait
        xor     edx, edx
        mov     ecx, BUTTON_STEP
        div     ecx
        cmp     edx, BUTTON_W
        jae     .wait
        cmp     eax, 0
        je      .pop
        cmp     eax, 1
        je      .clear
        cmp     eax, 2
        je      .previous
        jmp     .next
.open_item:
        cmp     ebx, 24
        jb      .wait
        cmp     ebx, 616
        jae     .wait
        xor     edx, edx
        mov     ecx, ROW_H
        div     ecx
        add     eax, [page_first]
        cmp     eax, [item_count]
        jae     .wait
        mov     [selection], eax
        mov     dword [detail_offset], 0
        mov     qword [detail_message], 0
        call    detail_metadata
        jc      .refresh
        mov     al, DETAIL_TEXT
        cmp     byte [detail_type], CLIPBOARD_IMAGE
        jne     .show_item
        mov     al, DETAIL_IMAGE
.show_item:
        mov     [detail_mode], al
        jmp     .paint
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        cmp     byte [detail_mode], 0
        jne     .detail_key
        cmp     edx, 1
        je      .exit
        cmp     edx, 0x153
        je      .pop
        cmp     edx, 0x149
        je      .previous
        cmp     edx, 0x151
        je      .next
        jmp     .wait
.detail_key:
        cmp     edx, 1
        je      .close_detail
        cmp     edx, 0x0f
        je      .toggle_detail
        cmp     edx, 0x3e
        je      .edit_text
        cmp     edx, 0x3f
        je      .edit_text
        cmp     byte [detail_mode], DETAIL_IMAGE
        je      .wait
        cmp     edx, 0x149
        je      .detail_previous
        cmp     edx, 0x151
        jne     .wait
        call    detail_span
        add     eax, [detail_offset]
        cmp     eax, [detail_size]
        jae     .wait
        jmp     .detail_page
.detail_previous:
        call    detail_span
        neg     eax
        add     eax, [detail_offset]
        jnc     .wait
.detail_page:
        mov     [detail_offset], eax
        jmp     .paint
.toggle_detail:
        mov     al, DETAIL_HEX
        cmp     byte [detail_mode], DETAIL_HEX
        jne     .toggled
        mov     al, DETAIL_TEXT
        cmp     byte [detail_type], CLIPBOARD_IMAGE
        jne     .toggled
        mov     al, DETAIL_IMAGE
.toggled:
        mov     [detail_mode], al
        mov     dword [detail_offset], 0
        jmp     .paint
.edit_text:
        cmp     edx, 0x3f
        sete    byte [open_cedit]
        cmp     byte [detail_type], CLIPBOARD_TEXT
        jne     .wait
        cmp     dword [detail_size], CEDIT_CAPACITY
        ja      .wait
        lea     rsi, [editor_prefix]
        lea     rdi, [editor_args]
        mov     ecx, editor_prefix.end - editor_prefix
        rep     movsb
        mov     eax, [selection]
        call    format_decimal
        dec     rdi                     ; replace the first NUL with a separator
        mov     al, ' '
        stosb
        mov     rax, [revision]
        call    format_decimal
        xor     edi, edi                ; PROC_SPAWN
        lea     rsi, [editor_path]
        cmp     byte [open_cedit], 0
        jne     .cedit
        cmp     dword [detail_size], TINYPAD_CAPACITY
        jbe     .spawn
.cedit:
        lea     rsi, [cedit_path]
.spawn:
        lea     rdx, [editor_args]
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        jns     .wait
        lea     rax, [editor_error]
        mov     [detail_message], rax
        jmp     .paint
.close_detail:
        mov     byte [detail_mode], 0
        jmp     .paint
.previous:
        cmp     dword [page_first], VISIBLE_ROWS
        jb      .wait
        sub     dword [page_first], VISIBLE_ROWS
        jmp     .paint
.next:
        mov     eax, [page_first]
        add     eax, VISIBLE_ROWS
        cmp     eax, [item_count]
        jae     .wait
        mov     [page_first], eax
        jmp     .paint
.clear:
        mov     edi, SYSTEM_CLIP_CLEAR
        jmp     .change
.pop:
        mov     rsi, [revision]
        mov     edi, SYSTEM_CLIP_POP_AT
.change:
        mov     eax, SYS_SYSTEM
        syscall
        jmp     .refresh
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

; EAX is the current item count. Return it unchanged.
clamp_page:
        test    eax, eax
        jz      .empty
        cmp     [page_first], eax
        jb      .out
        sub     dword [page_first], VISIBLE_ROWS
        jmp     clamp_page
.empty:
        mov     [page_first], eax
.out:
        ret

detail_metadata:
        mov     esi, [selection]
        xor     edx, edx
        xor     r10d, r10d
        mov     r8, [revision]
        call    clipboard_read_snapshot
        test    rax, rax
        js      .gone
        mov     [detail_size], eax
        mov     [detail_type], dl
        cmp     [detail_offset], eax
        jb      .ok
        mov     dword [detail_offset], 0
.ok:
        clc
        ret
.gone:
        stc
        ret

; Fetch only the visible bytes. Return the total item length and type.
; ESI is the index, R8 is the byte offset and R10 is the preview capacity.
read_item:
        push    r10
        xor     edx,edx
        xor     r10d,r10d
        push    r8
        mov     r8, [revision]
        call    clipboard_read_snapshot
        pop     r9
        pop     r10
        test    rax,rax
        js      .out
        push    rax
        lea     rdi,[data]
        mov     ecx,DETAIL_ROWS*64/8+1
        xor     eax,eax
        rep stosq
        lea     rdx,[data]
        mov     r8, [revision]
        add     r10d, 3                 ; finish a UTF-8 scalar crossing the row/page
        call    clipboard_read_snapshot_slice
        mov     byte [preview_codec], -1
        cmp     edx, CLIPBOARD_TEXT
        jne     .binary
        mov     [preview_codec], r9b
.binary:
        pop     rcx
        test    rax,rax
        cmovns  rax,rcx
.out:
        ret

; KLF1 header followed by a UTF-8 directory. The list preview reads
; 48 bytes and the buffer beyond that is zeroed by read_item.
file_list_summary:
        cmp     r14d, 24
        jbe     .invalid
        cmp     dword [data], 'KLF1'
        jne     .invalid
        mov     eax, dword [data+4]
        mov     edx, 'Copy'
        cmp     eax, 4
        je      .count
        cmp     eax, 3
        jne     .invalid
        mov     edx, 'Move'
.count:
        mov     eax, dword [data+16]
        test    eax, eax
        jz      .invalid
        lea     rdi, [text]
        mov     [rdi], edx
        mov     byte [rdi+4], ' '
        add     rdi, 5
        call    format_decimal
        dec     rdi
        mov     dword [rdi], ' fro'
        mov     word [rdi+4], 'm '
        add     rdi, 6
        lea     rsi, [data+24]
        mov     ecx, 24
.next:
        lodsb
        cmp     al, 32
        jb      .done
        stosb
        loop    .next
.done:
        mov     byte [rdi], 0
        clc
        ret
.invalid:
        stc
        ret

paint_viewer:
        cmp     byte [detail_mode], 0
        jne     paint_detail
        call    clear_canvas
        canvas_text 24, 14, COLOR_TITLE, heading
        canvas_text 24, 34, COLOR_MUTED, columns
        mov     r12d, [page_first]
        mov     r13d, ROW_Y
.row:
        cmp     r12d, [item_count]
        jae     .buttons
        mov     esi, r12d
        xor     r8d,r8d
        mov     r10d,45
        call    read_item
        test    eax, eax
        js      .buttons
        mov     r14d, eax
        mov     r15d, edx
        lea     rdi, [decimal]
        mov     eax, r12d
        call    format_decimal
        canvas_text 24, r13d, COLOR_TEXT, decimal
        lea     rdi, [decimal]
        mov     eax, r14d
        call    format_decimal
        canvas_text 88, r13d, COLOR_TEXT, decimal
        mov     edi, 152
        mov     esi, r13d
        mov     edx, COLOR_TEXT
        lea     rax, [type_names]
        mov     rcx, [rax + r15 * 8]
        test    r15d, r15d
        jnz     .draw_type
        movzx   eax, byte [preview_codec]
        lea     rcx, [encodings]
        mov     rcx, [rcx + rax * 8]
.draw_type:
        call    draw_text
        cmp     r15d, CLIPBOARD_FILES
        jne     .ordinary
        call    file_list_summary
        jnc     .preview
.ordinary:
        mov     ecx, 45
        cmp     r14d, ecx
        cmovb   ecx, r14d
        lea     rsi, [data]
        lea     rdi, [text]
        call    text_bytes
.preview:
        canvas_text 232, r13d, COLOR_TEXT, text
        inc     r12d
        add     r13d, ROW_H
        cmp     r13d, ROW_Y + ROW_H * VISIBLE_ROWS
        jb      .row
.buttons:
        xor     ebx, ebx
.button:
        imul    r12d, ebx, BUTTON_STEP
        add     r12d, BUTTON_X
        canvas_box r12d, BUTTON_Y, BUTTON_W, BUTTON_H, COLOR_SELECTED
        lea     rax, [button_labels]
        mov     rcx, [rax + rbx * 8]
        lea     edi, [r12 + 8]
        mov     esi, BUTTON_Y + 6
        mov     edx, COLOR_TEXT
        call    draw_text
        inc     ebx
        cmp     ebx, 4
        jb      .button
        jmp     present_canvas

paint_detail:
        cmp     byte [detail_mode], DETAIL_IMAGE
        je      paint_image
        call    detail_span
        mov     r10d,eax
        mov     r8d,[detail_offset]
        mov     esi, [selection]
        call    read_item
        test    eax, eax
        js      .out
        mov     [detail_size], eax
        call    clear_canvas
        canvas_text 24, 14, COLOR_TITLE, heading
        cmp     byte [detail_type], CLIPBOARD_IMAGE
        je      .image_hint
        canvas_text 24, 37, COLOR_MUTED, detail_hint
        jmp     .data
.image_hint:
        canvas_text 24, 37, COLOR_MUTED, image_hint
.data:
        mov     r12d, [detail_offset]
        mov     r13d, 67
.row:
        mov     ecx, [detail_size]
        sub     ecx, r12d
        jbe     .show
        mov     r14d, 64
        cmp     byte [detail_mode], DETAIL_TEXT
        jne     .hex
        cmp     ecx, r14d
        cmova   ecx, r14d
        lea     rsi, [data]
        add     rsi, r12
        mov     eax,[detail_offset]
        sub     rsi,rax
        lea     rdi, [text]
        call    text_bytes
        jmp     .draw
.hex:
        mov     r14d, 16
        cmp     ecx, r14d
        cmova   ecx, r14d
        lea     rsi, [data]
        add     rsi, r12
        mov     eax,[detail_offset]
        sub     rsi,rax
        lea     rdi, [text]
        call    hex_bytes
.draw:
        canvas_text 24, r13d, COLOR_TEXT, text
        add     r12d, r14d
        add     r13d, 18
        cmp     r13d, 67 + 18 * DETAIL_ROWS
        jb      .row
.show:
        cmp     byte [detail_type], CLIPBOARD_TEXT
        jne     .present
        cmp     dword [detail_size], CEDIT_CAPACITY
        ja      .too_large
        cmp     dword [detail_size], TINYPAD_CAPACITY
        ja      .large
        canvas_text 448, DETAIL_FOOTER, COLOR_TITLE, editor_hint
        jmp     .message
.large:
        canvas_text 448, DETAIL_FOOTER, COLOR_TITLE, cedit_hint
        jmp     .message
.too_large:
        canvas_text 24, DETAIL_FOOTER, COLOR_MUTED, preview_only
        jmp     .present
.message:
        mov     rcx, [detail_message]
        test    rcx, rcx
        jz      .present
        mov     edi, 24
        mov     esi, DETAIL_FOOTER
        mov     edx, COLOR_MUTED
        call    draw_text
.present:
        jmp     present_canvas
.out:
        ret

detail_span:
        mov     eax, 64 * DETAIL_ROWS
        cmp     byte [detail_mode], DETAIL_TEXT
        je      .out
        mov     eax, 16 * DETAIL_ROWS
.out:
        ret

; RSI source, RDI output, ECX byte count.
text_bytes:
        movzx   r9d, byte [preview_codec]
        cmp     r9d, CLIP_UTF8
        jne     .copy
        ; A continuation at the start of a row was shown on the previous row.
.skip:
        test    ecx, ecx
        jz      .out
        mov     al, [rsi]
        and     al, 0xc0
        cmp     al, 0x80
        jne     .extend
        inc     rsi
        dec     ecx
        jmp     .skip
.extend:
        mov     edx, 3
.more:
        mov     al, [rsi+rcx]
        and     al, 0xc0
        cmp     al, 0x80
        jne     .copy
        inc     ecx
        dec     edx
        jnz     .more
.copy:
        mov     r8d, ecx
.next:
        lodsb
        cmp     al, 32
        jb      .dot
        cmp     al, 127
        jb      .put
        je      .dot
        cmp     r9d, CLIP_ENCODING_MAX
        jbe     .put
.dot:
        mov     al, '.'
.put:
        stosb
        loop    .next
        test    r9d, r9d
        jz      .out
        cmp     r9d, CLIP_ENCODING_MAX
        ja      .out
        mov     eax, r8d
        xor     r8d, r8d
        lea     rsi, [text]
        lea     rdi, [converted]
        mov     r10d, 64*3
        call    clipboard_convert
        lea     rdi, [text]
        jc      .out
        add     rdi, rax
.out:
        mov     byte [rdi], 0
        ret

hex_bytes:
        lea     r8, [digits]
.next:
        movzx   eax, byte [rsi]
        inc     rsi
        mov     edx, eax
        shr     eax, 4
        and     edx, 15
        mov     al, [r8 + rax]
        stosb
        mov     al, [r8 + rdx]
        stosb
        mov     al, ' '
        stosb
        loop    .next
        mov     byte [rdi], 0
        ret

caption     db 'Clipboard Viewer'
.end:
heading     db 'Clipboard Viewer', 0
image_hint   db 'Tab: Image / Hex   Esc: Back', 0
image_error  db 'Image preview unavailable.', 0
editor_hint  db 'F4 Tinypad  F5 CEdit', 0
cedit_hint   db 'F4: Open in CEdit', 0
cedit_path   db '/PROGRAMS/CEDIT.BIN', 0
preview_only db 'Preview only. Text exceeds the 320 KiB editor limit.', 0
editor_error db 'Could not start editor.', 0
editor_path  db '/PROGRAMS/TINYPAD.BIN', 0
editor_prefix db '--clipboard '
.end:
columns     db '#       Size    Type      Contents', 0
detail_hint db 'Tab: Text / Hex   Page Up / Down: Scroll   Esc: Back', 0
delete_last db 'Delete last', 0
delete_all  db 'Delete all', 0
prev_page   db 'Previous page', 0
next_page   db 'Next page', 0
type_text   db 'UTF-8', 0
type_866    db 'CP866', 0
type_1251   db 'CP1251', 0
type_koi8r  db 'KOI8-R', 0
type_image  db 'Image', 0
type_raw    db 'Raw', 0
digits      db '0123456789ABCDEF'
align 8
encodings     dq type_text, type_866, type_1251, type_koi8r
assert $ - encodings = (CLIP_ENCODING_MAX+1)*8
type_names    dq type_text, type_image, type_raw, type_files
assert $ - type_names = (CLIPBOARD_FILES+1)*8
type_files db 'Files', 0
button_labels dq delete_last, delete_all, prev_page, next_page
include '../common/clipboard-text.inc'
include 'image.inc'
include '../common/clipboard-snapshot.inc'
include '../common/canvas.inc'
