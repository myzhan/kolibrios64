; KolibriOS END dialog, using its original artwork and button rectangles.
WINDOW_CLIENT_WIDTH = 254
WINDOW_CLIENT_HEIGHT = 155
DEMO_X = (1024-1)/2-157
DEMO_Y = (768-1)/2-100
include '../common/rgb-demo.inc'
include '../common/fileio.inc'
include '../common/console.inc'
include '../common/bgr-sprite.inc'
virtual at RGB_DATA_END
art rb CLIENT_W*CLIENT_H*3
end virtual

main:
        set_native_caption caption
        lea     rdi, [art_path]
        lea     rsi, [art]
        mov     edx, CLIENT_W*CLIENT_H*3
        call    load_bounded
        cmp     rax, CLIENT_W*CLIENT_H*3
        jne     .asset_error
        lea     rsi, [art]
        xor     edi, edi
        xor     ebx, ebx
        mov     ecx, CLIENT_W
        mov     edx, CLIENT_H
        call    bgr_sprite
.show:
        call    present_canvas
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    al, EVENT_KEY
        jnz     .key
        test    al, EVENT_POINTER
        jz      .wait
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   edi, ax
        shr     eax, 16
        lea     rsi, [buttons]
        lea     rcx, [buttons.end]
.button:
        cmp     rsi, rcx
        jae     .wait
        cmp     dil, [rsi]
        jb      .next
        cmp     edi, CLIENT_W
        jae     .next
        cmp     dil, [rsi+1]
        ja      .next
        cmp     eax, CLIENT_H
        jae     .next
        cmp     al, [rsi+2]
        jb      .next
        cmp     al, [rsi+3]
        jbe     .activate
.next:
        add     rsi, 5
        jmp     .button
.activate:
        movzx   esi, byte [rsi+4]
        cmp     esi, 1
        je      .kernel
        cmp     esi, 4
        je      quit
        cmp     esi, 5
        je      .save
        jmp     .power
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        cmp     al, 27
        je      quit
        cmp     al, 13
        je      .restart
        cmp     dl, 0x4b
        je      .kernel
        cmp     dl, 0x4d
        jne     .wait
        mov     esi, POWER_OFF
        jmp     .power
.restart:
        mov     esi, POWER_RESTART
.power:
        mov     edi, SYSTEM_POWER
        mov     eax, SYS_SYSTEM
        syscall
        lea     rbp, [power_error]
        lea     rdx, [busy_error]
        cmp     rax, -12
        cmove   rbp, rdx
        jmp     .message
.kernel:
        lea     rbp, [kernel_error]
        jmp     .message
.save:
        mov     edi, PROC_SPAWN
        lea     rsi, [rdsave_path]
        xor     edx, edx
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        jns     .wait
        lea     rbp, [save_error]
        jmp     .message
.asset_error:
        call    clear_canvas
        lea     rbp, [missing_art]
.message:
        canvas_box 0, 97, CLIENT_W, 20, COLOR_BACK
        mov     edi, 4
        mov     esi, 99
        mov     edx, COLOR_TEXT
        mov     rcx, rbp
        call    draw_text
        jmp     .show

caption db 'Shut down'
.end:
art_path db '/SYSTEM/END.RAW',0
busy_error db 'File write in progress. Retry.',0
power_error db 'Power control unavailable',0
kernel_error db 'Kernel reload unavailable',0
rdsave_path db '/PROGRAMS/RDSAVE.BIN',0
save_error db 'Cannot launch RDsave',0
missing_art db 'Cannot read /SYSTEM/END.RAW',0
buttons:
        db 58,90,59,93,1
        db 110,142,54,86,2
        db 161,193,59,93,3
        db 193,236,125,141,4
        db 144,187,125,141,5
.end:
