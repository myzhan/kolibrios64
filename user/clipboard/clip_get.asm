; Read the data from the clipboard. Port of develop/examples/clipboard/clip_get.asm.
; Copyright (c) 2013, Marat Zakiyanov aka Mario79, aka Mario. See LICENSE.TXT.
WINDOW_CLIENT_WIDTH = 600
WINDOW_CLIENT_HEIGHT = 400-24
include 'window.inc'
include '../common/text6.inc'

ROW_Y = 70-24
ROW_STEP = 15
ROWS = (CLIENT_H-ROW_Y-9)/ROW_STEP+1
COLS = (CLIENT_W-10)/6
virtual at example_data
slots_number rd 1
first_row rd 1
slot_text rq CLIPBOARD_MAX_ITEMS
preview rb CLIPBOARD_MAX_ITEMS*(COLS+1)
end virtual

key:
        mov     eax,[first_row]
        cmp     dl,0x47
        je      .home
        cmp     dl,0x4f
        je      .end
        cmp     dl,0x48
        je      .up
        cmp     dl,0x50
        je      .down
        cmp     dl,0x49
        je      .previous
        cmp     dl,0x51
        jne     still
        add     eax,ROWS
        jmp     .clamp
.previous:
        sub     eax,ROWS
        jmp     .clamp
.up:
        dec     eax
        jmp     .clamp
.down:
        inc     eax
        jmp     .clamp
.home:
        xor     eax,eax
        jmp     .clamp
.end:
        mov     eax,[slots_number]
.clamp:
        mov     ecx,[slots_number]
        sub     ecx,ROWS
        cmp     eax,ecx
        cmovg   eax,ecx
        xor     ecx,ecx
        test    eax,eax
        cmovs   eax,ecx
        mov     [first_row],eax
        jmp     red

button:
        sub     ecx,20
        cmp     ecx,163
        jae     still
        mov     dword [first_row],0
        mov     r15d,3
read_clipboard:
        ; A click takes one revision-consistent snapshot. Copy only the
        ; visible prefix of each entry, including for multi-megabyte images.
        mov     edi,SYSTEM_CLIP_COUNT
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,CLIPBOARD_MAX_ITEMS
        ja      .changed
        mov     [slots_number],eax
        mov     r14,rdx
        xor     r12d,r12d
        lea     r13,[preview]
.next:
        cmp     r12d,[slots_number]
        jae     red
        mov     edi,SYSTEM_CLIP_SNAPSHOT
        mov     esi,r12d
        mov     rdx,r13
        mov     r10d,COLS
        mov     r8,r14
        xor     r9d,r9d
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,-12
        je      .changed
        lea     rcx,[no_relevant_data_text]
        test    rax,rax
        js      .store
        lea     rcx,[no_relevant_data_text_1]
        cmp     edx,CLIPBOARD_TEXT
        jne     .store
        lea     rcx,[no_relevant_data_text_2]
        cmp     r9d,CLIP_CP866
        jne     .store
        mov     byte [r13+rax],0
        mov     rcx,r13
.store:
        lea     rdx,[slot_text]
        mov     [rdx+r12*8],rcx
        add     r13,COLS+1
        inc     r12d
        jmp     .next
.changed:
        dec     r15d
        jnz     read_clipboard
        lea     rax,[no_relevant_data_text]
        mov     [slot_text],rax
        mov     dword [slots_number],1
        jmp     red

draw_window:
        canvas_button 20,BUTTON_Y,163,21,0xcccccc
        canvas_text 25,BUTTON_Y+3,0,read_button_text
draw_clipboard:
        xor     ebx,ebx
        mov     r12d,[first_row]
        lea     r13,[frame+10*4+ROW_Y*STRIDE]
        mov     r14d,ROWS
.next:
        cmp     r12d,[slots_number]
        jae     .exit
        lea     rsi,[slot_text]
        mov     rsi,[rsi+r12*8]
        mov     r8,r13
        call    draw_text6
        add     r13,ROW_STEP*STRIDE
        inc     r12d
        dec     r14d
        jnz     .next
.exit:
        ret

title db 'Read the data from the clipboard'
.end:
read_button_text db 'Read from clipboard',0
no_relevant_data_text db '<NO RELEVANT DATA>',0
no_relevant_data_text_1 db '<NO TEXT>',0
no_relevant_data_text_2 db '<NO 866>',0
font6 file '../../kernel/desktop/assets/classic-font.raw'
