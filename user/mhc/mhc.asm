; MHC 0.09, native 64-bit port of Nikita Lesnikov's MenuetOS archiver.
; Keep the original root filenames, controls and single-file LZP format.
WINDOW_CLIENT_WIDTH = 240
WINDOW_CLIENT_HEIGHT = 130-24
DEMO_X = 100
DEMO_Y = 100
include '../common/rgb-demo.inc'
include '../common/text6.inc'
include '../common/button.inc'
include '../common/fileio.inc'

SYS_STAT = 8
SYS_MUTATE = 11
PLAIN_MAX = 1000000
ARCHIVE_MAX = PLAIN_MAX*5/4+32
PLAIN_BYTES = PLAIN_MAX+16
HASH_BYTES = 65536*8
COMPRESS = 2
DECOMPRESS = 3
DELETE_IO = 6
DELETE_ARCHIVE = 7

virtual at RGB_DATA_END
button_style rd 1
dictionary rq 1
cmfile rb 13
iofile rb 13
editstate db ?
editpos db ?
pending db ?
operation db ?
msg rq 1
controlb db ?
controld db ?
literal db ?
source rb 14
target rb 14
statbuf rb 64
end virtual

main:
        set_native_caption title
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     esi,HASH_BYTES+PLAIN_BYTES+ARCHIVE_MAX
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      quit
        mov     [dictionary],rax
        lea     rsi,[defaults]
        lea     rdi,[cmfile]
        mov     ecx,26
        rep movsb
redraw:
        call    draw_window
still:
        mov     eax,SYS_WAIT_EVENT
        mov     edi,EVENT_KEY or EVENT_POINTER or EVENT_REDRAW
        mov     rsi,EVENT_FOREVER
        syscall
        test    eax,EVENT_REDRAW
        jnz     redraw
        test    eax,EVENT_KEY
        jnz     key
        mov     eax,SYS_POLL
        mov     edi,POLL_CLIENT
        syscall
        test    edx,POLL_PRESS
        jz      still
        movzx   ecx,ax
        shr     eax,16
        mov     byte [editstate],0
        cmp     eax,70-24
        jae     .action
        sub     ecx,127
        cmp     ecx,98
        jae     cancel
        sub     eax,33-24
        mov     dl,1
        lea     rdi,[cmfile]
        cmp     eax,13
        jb      .begin
        sub     eax,18
        cmp     eax,13
        jae     cancel
        inc     dl
        lea     rdi,[iofile]
.begin:
        mov     [editstate],dl
        mov     byte [editpos],0
        xor     eax,eax
        mov     ecx,13
        rep stosb
        jmp     cancel
.action:
        mov     dl,COMPRESS
        sub     eax,70-24
        cmp     eax,13
        jb      .column
        sub     eax,16
        cmp     eax,13
        jae     cancel
        mov     dl,DELETE_IO
.column:
        sub     ecx,15
        cmp     ecx,100
        jb      .invoke
        sub     ecx,110
        cmp     ecx,100
        jae     cancel
        inc     dl
.invoke:
        mov     [operation],dl
        call    operate
        mov     [msg],rax
        jmp     redraw
key:
        mov     eax,SYS_READ_KEY
        syscall
        test    dl,80h
        jnz     still
        cmp     dl,1
        je      quit
        cmp     byte [editstate],0
        je      still
        cmp     al,13
        je      .end
        lea     rdi,[cmfile]
        lea     rsi,[iofile]
        cmp     byte [editstate],2
        cmove   rdi,rsi
        movzx   ecx,byte [editpos]
        cmp     al,8
        jne     .character
        test    ecx,ecx
        jz      still
        dec     ecx
        mov     byte [rdi+rcx],0
        jmp     .save
.character:
        cmp     al,32
        jb      still
        cmp     al,127
        jae     still
        cmp     al,'/'
        je      still
        cmp     al,92
        je      still
        cmp     al,':'
        je      still
        cmp     al,'a'
        jb      .store
        cmp     al,'z'
        ja      .store
        sub     al,32
.store:
        mov     [rdi+rcx],al
        inc     ecx
        cmp     ecx,12
        je      .end
.save:
        mov     [editpos],cl
        jmp     redraw
.end:
        mov     byte [editstate],0
cancel:
        mov     byte [pending],0
        mov     qword [msg],0
        jmp     redraw

draw_window:
        call    read_button_style
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xaaaaaa
        canvas_button 15,70-24,100,13,0x777777
        canvas_button 125,70-24,100,13,0x777777
        canvas_button 214,33-24,11,11,0x777777
        canvas_button 214,51-24,11,11,0x777777
        canvas_button 15,86-24,100,13,0x777777
        canvas_button 125,86-24,100,13,0x777777
        mov     ebx,0xffffff
        lea     rsi,[keylab]
        lea     r8,[frame+(73-24)*STRIDE+18*4]
        call    draw_text6
        lea     r8,[frame+(89-24)*STRIDE+18*4]
        call    draw_text6
        xor     ebx,ebx
        lea     r8,[frame+(36-24)*STRIDE+18*4]
        call    draw_text6
        lea     r8,[frame+(54-24)*STRIDE+18*4]
        call    draw_text6
        lea     rsi,[cmfile]
        lea     r8,[frame+(36-24)*STRIDE+134*4]
        cmp     byte [editstate],1
        jne     .archive
        mov     ebx,0x112299
.archive:
        call    draw_text6
        xor     ebx,ebx
        lea     rsi,[iofile]
        lea     r8,[frame+(54-24)*STRIDE+134*4]
        cmp     byte [editstate],2
        jne     .input
        mov     ebx,0x112299
.input:
        call    draw_text6
        mov     rsi,[msg]
        test    rsi,rsi
        jz      .done
        xor     ebx,ebx
        lea     r8,[frame+(110-24)*STRIDE+16*4]
        call    draw_text6
.done:
        jmp     present_canvas

include 'files.inc'
include 'lzp.inc'

title db 'MHC 0.09'
.end:
defaults db 'FILENAME.MHC',0,'FILENAME.XYZ',0
keylab db '    COMPRESS         DECOMPRESS',0
dellab db '   DELETE I/O       DELETE *.MHC',0
arclab db 'COMPRESSED FILE:',0
unplab db 'INPUT/OUTPUT FILE:',0
compressing db 'COMPRESSING...',0
decompressing db 'DECOMPRESSING...',0
missing_io db 'I/O NOT FOUND!',0
missing_mhc db '*.MHC NOT FOUND!',0
invalid_method db 'INVALID METHOD!',0
invalid_archive db 'INVALID MHC DATA!',0
bad_names db 'CHECK FILENAMES!',0
too_big db 'FILE TOO LARGE!',0
confirm_write db 'CLICK AGAIN TO REPLACE FILE',0
confirm_delete db 'CLICK AGAIN TO DELETE FILE',0
write_error db 'CANNOT WRITE FILE!',0
delete_error db 'CANNOT DELETE FILE!',0
written db 'FILE SAVED',0
deleted db 'FILE DELETED',0
font6 file '../../kernel/desktop/assets/classic-font.raw'
