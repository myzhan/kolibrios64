; Combine the classic END button rectangles with system/end/light's
; autosave checkbox, Ctrl+S and Home/Enter/End keyboard commands.
WINDOW_CLIENT_WIDTH = 254
WINDOW_CLIENT_HEIGHT = 198
ART_HEIGHT = 155
INI_BYTES = 16384
DEMO_X = (1024-1)/2-157
DEMO_Y = (768-1)/2-100
include '../common/rgb-demo.inc'
include '../common/fileio.inc'
include '../common/console.inc'
include '../common/bgr-sprite.inc'
include '../common/keyboard-layout.inc'
include '../common/process.inc'
include '../common/ini.inc'
include '../common/ini-edit.inc'
virtual at RGB_DATA_END
art rb CLIENT_W*ART_HEIGHT*3
ini rb INI_BYTES
action rd 1
autosave db ?
stored db ?
value rb 2
end virtual

main:
        set_native_caption caption
        call    load_autosave
        call    clear_canvas
        lea     rdi, [art_path]
        lea     rsi, [art]
        mov     edx, CLIENT_W*ART_HEIGHT*3
        call    load_bounded
        cmp     rax, CLIENT_W*ART_HEIGHT*3
        jne     .asset_error
        lea     rsi, [art]
        xor     edi, edi
        xor     ebx, ebx
        mov     ecx, CLIENT_W
        mov     edx, ART_HEIGHT
        call    bgr_sprite
.show:
        lea     rbp, [keys]
.message:
        canvas_box 0, ART_HEIGHT, CLIENT_W, CLIENT_H-ART_HEIGHT, COLOR_BACK
        canvas_text 7, 159, COLOR_TITLE, save_label
        cmp     byte [autosave], 0
        je      .status
        canvas_text 15, 159, COLOR_TITLE, tick
.status:
        mov     edi, 7
        mov     esi, 178
        mov     edx, COLOR_TEXT
        mov     rcx, rbp
        call    draw_text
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
        cmp     eax, ART_HEIGHT
        jb      .classic
        cmp     eax, 177
        jae     .wait
        cmp     edi, CLIENT_W
        jae     .wait
        jmp     .toggle
.classic:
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
        mov     edi, SYSTEM_READ_KEY_EVENT
        mov     eax, SYS_SYSTEM
        syscall
        test    edx, 0x80
        jnz     .wait
        cmp     edx, 1
        je      quit
        cmp     dl, 0x1c
        je      .restart
        cmp     edx, 0x147              ; Home
        je      .kernel
        cmp     edx, 0x14b              ; classic Left
        je      .kernel
        cmp     edx, 0x14f              ; End
        je      .off
        cmp     edx, 0x14d              ; classic Right
        je      .off
        cmp     edx, 0x1f
        jne     .wait
        test    r9b, INPUT_ACTIVITY_CTRL
        jz      .wait
.toggle:
        xor     byte [autosave], 1
        jmp     .show
.off:
        mov     esi, POWER_OFF
        jmp     .power
.restart:
        mov     esi, POWER_RESTART
.power:
        mov     [action], esi
        call    save_autosave
        test    rax, rax
        jnz     .settings_error
        cmp     byte [autosave], 0
        je      .proceed
        canvas_box 0, 176, CLIENT_W, 22, COLOR_BACK
        canvas_text 7, 178, COLOR_TEXT, saving
        call    present_canvas
        lea     rdx, [hidden]
        call    launch_rdsave
        test    rax, rax
        js      .launch_failed
        mov     rsi, rax
        mov     edi, PROC_WAIT_BLOCK
        mov     eax, SYS_PROCESS
        syscall
        ; Never report a successful snapshot or continue to power down
        ; after a failed child, a missing image, or a lost exit record.
        test    rax, rax
        jnz     .launch_failed
        test    rdx, rdx
        jz      .proceed
        lea     rbp, [snapshot_error]
        cmp     rdx, 5
        ja      .message
        lea     rcx, [save_errors]
        mov     rbp, [rcx+rdx*8-8]
        jmp     .message
.settings_error:
        lea     rbp, [ini_error]
        jmp     .message
.proceed:
        mov     esi, [action]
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
        xor     edx, edx
        call    launch_rdsave
        test    rax, rax
        jns     .wait
.launch_failed:
        lea     rbp, [save_error]
        jmp     .message
.asset_error:
        ; The light version can also be installed without the older
        ; bitmap. Keep the same actions and hit regions in that case.
        canvas_text 23, 18, COLOR_TITLE, caption
        canvas_box 58,59,33,35,0x4e91c5
        canvas_box 110,54,33,33,0x41c166
        canvas_box 161,59,33,35,0xc75c54
        canvas_text 58,68,COLOR_TEXT,home
        canvas_text 114,62,COLOR_TEXT,restart
        canvas_text 166,68,COLOR_TEXT,off
        canvas_text 46,99,COLOR_TEXT,actions
        canvas_box 144,125,44,17,COLOR_PANEL
        canvas_box 193,125,44,17,COLOR_PANEL
        canvas_text 150,126,COLOR_TEXT,save_btn
        canvas_text 198,126,COLOR_TEXT,exit_btn
        jmp     .show

launch_rdsave:
        push    rdx
        mov     edi, PROCESS_SPAWN_CHECKED
        lea     rsi, [rdsave_path]
        mov     eax, SYS_PROCESS
        syscall
        pop     rdx
        cmp     rax, -3
        jne     .done
        mov     edi, PROCESS_SPAWN_CHECKED
        lea     rsi, [legacy_path]
        mov     eax, SYS_PROCESS
        syscall
.done:
        ret

read_ini:
        lea     rdi, [ini_path]
        lea     rsi, [ini]
        mov     edx, INI_BYTES
        jmp     load_bounded
load_autosave:
        call    read_ini
        test    rax, rax
        jle     .done
        mov     ecx, eax
        lea     rdi, [ini]
        lea     rsi, [settings]
        lea     rdx, [autosave_key]
        call    ini_value
        jc      .done
        cmp     ecx, 1
        jne     .done
        cmp     byte [rsi], '1'
        sete    [autosave]
        sete    [stored]
.done:
        ret

save_autosave:
        ; Preserve other INI keys and avoid dirtying the RAM disk just
        ; by opening/cancelling END or keeping its previous choice.
        xor     eax, eax
        mov     dl, [autosave]
        cmp     dl, [stored]
        je      .done
        add     dl, '0'
        mov     [value], dl
        call    read_ini
        cmp     rax, -3
        jne     .loaded
        xor     eax, eax
.loaded:
        test    rax, rax
        js      .done
        mov     ecx, eax
        lea     rdi, [ini]
        lea     rsi, [settings]
        lea     rdx, [autosave_key]
        lea     r8, [value]
        mov     r9d, INI_BYTES
        call    ini_store
        test    eax, eax
        js      .done
        mov     r10d, eax
        lea     rsi, [ini_path]
        lea     rdx, [ini]
        xor     edi, edi
        mov     eax, 11
        syscall
        test    rax, rax
        jnz     .done
        mov     dl, [autosave]
        mov     [stored], dl
.done:
        ret

caption db 'Shut down'
.end: db 0
art_path db '/SYSTEM/END.RAW',0
busy_error db 'File write in progress. Retry.',0
power_error db 'Power control unavailable',0
kernel_error db 'Kernel reload unavailable',0
rdsave_path db '/SYS/RDSAVE',0
legacy_path db '/PROGRAMS/RDSAVE.BIN',0
ini_path db '/SYS/SETTINGS/RDSAVE.INI',0
settings db 'settings',0
autosave_key db 'autosave',0
save_label db '[ ] Autosave RAM disk  Ctrl+S',0
tick db 'X',0
keys db 'Home Core Enter Reset End Off',0
hidden db 'h',0
saving db 'Saving RAM drive...',0
ini_error db 'Cannot update RDSAVE.INI',0
save_errors dq no_image,no_disk,bad_path,snapshot_error,changed
no_image db 'No firmware RAM disk loaded',0
no_disk db 'No writable external FAT32',0
bad_path db 'Check the RDsave target path',0
snapshot_error db 'RAM disk save failed. Retry.',0
changed db 'RAM disk changed. Retry.',0
home db 'Home',0
restart db 'Ret',0
off db 'End',0
actions db 'Kernel Reboot Power off',0
save_btn db 'Save',0
exit_btn db 'Exit',0
save_error db 'Cannot launch RDsave',0
buttons:
        db 58,90,59,93,1
        db 110,142,54,86,2
        db 161,193,59,93,3
        db 193,236,125,141,4
        db 144,187,125,141,5
.end:
