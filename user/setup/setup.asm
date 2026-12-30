; Native System Settings using the stock configuration keys.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 506
WINDOW_CLIENT_HEIGHT = 334
include '../common/window.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/setup.inc'
include '../common/fileio.inc'
include '../common/file-write.inc'
include '../common/button.inc'

macro draw_switch y, label, field
        canvas_text 12, y, COLOR_TEXT, label
        movzx   eax,byte [settings+field]
        lea     rcx,[flag_names]
        mov     rcx,[rcx+rax*8]
        mov     edi,206
        mov     esi,y
        mov     edx,COLOR_TEXT
        call    draw_text
        canvas_button 304, y-4, 36, 26, COLOR_PANEL
        canvas_button 348, y-4, 36, 26, COLOR_PANEL
        canvas_button 392, y-4, 101, 26, COLOR_PANEL
        canvas_text 316, y, COLOR_TEXT, minus
        canvas_text 360, y, COLOR_TEXT, plus
        canvas_text 402, y, COLOR_TEXT, apply
end macro

virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
button_style rd 1
settings rq 1
saved_length rd 1
code rb 3
number rb 24
notice rq 1
style_path rq 1
ini rb STYLE_INI_CAP+1
end virtual

start:
        cld
        mov     esi,SETUP_GET
        test    rdi,rdi
        jz      .interactive
        mov     eax,[rdi]
        or      eax,0x20202020
        cmp     eax,'boot'
        jne     .interactive
        cmp     byte [rdi+4],0
        jne     .interactive
        mov     esi,SETUP_RELOAD
        call    system_setup
        jmp     quit
.interactive:
        call    system_setup
        mov     [settings],rax
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,192 or (168 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     quit
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        mov     eax,SYS_SYSTEM
        syscall
draw:
        call    read_button_style
        call    clear_canvas
        canvas_text 12, 18, COLOR_TEXT, language_label
        movzx   eax,byte [settings]
        lea     rcx,[languages]
        mov     rcx,[rcx+rax*8]
        mov     edi,206
        mov     esi,18
        mov     edx,COLOR_TEXT
        call    draw_text
        draw_switch 58, mute_label, 1
        canvas_text 12, 98, COLOR_TEXT, smooth_label
        movzx   eax,byte [settings+3]
        lea     rcx,[smooth_names]
        mov     rcx,[rcx+rax*8]
        mov     edi,206
        mov     esi,98
        mov     edx,COLOR_TEXT
        call    draw_text
        canvas_text 12, 138, COLOR_TEXT, height_label
        movzx   eax,byte [settings+2]
        lea     rdi,[number]
        call    format_decimal
        canvas_text 206, 138, COLOR_TEXT, number
        draw_switch 178, lba_label, 4
        draw_switch 218, pci_label, 5
        canvas_button 304, 94, 36, 26, COLOR_PANEL
        canvas_button 348, 94, 36, 26, COLOR_PANEL
        canvas_button 392, 94, 101, 26, COLOR_PANEL
        canvas_button 304, 134, 36, 26, COLOR_PANEL
        canvas_button 348, 134, 36, 26, COLOR_PANEL
        canvas_button 392, 134, 101, 26, COLOR_PANEL
        canvas_text 316, 98, COLOR_TEXT, minus
        canvas_text 360, 98, COLOR_TEXT, plus
        canvas_text 402, 98, COLOR_TEXT, apply
        canvas_text 316, 138, COLOR_TEXT, minus
        canvas_text 360, 138, COLOR_TEXT, plus
        canvas_text 402, 138, COLOR_TEXT, apply
        canvas_button 304, 14, 36, 26, COLOR_PANEL
        canvas_button 348, 14, 36, 26, COLOR_PANEL
        canvas_button 392, 14, 101, 26, COLOR_PANEL
        canvas_button 274, 260, 104, 26, COLOR_PANEL
        canvas_button 388, 260, 105, 26, COLOR_PANEL
        canvas_text 316, 18, COLOR_TEXT, previous
        canvas_text 360, 18, COLOR_TEXT, next
        canvas_text 402, 18, COLOR_TEXT, apply
        canvas_text 284, 264, COLOR_TEXT, apply_all
        canvas_text 400, 264, COLOR_TEXT, save_all
        mov     rcx,[notice]
        test    rcx,rcx
        jz      .present
        mov     edi,12
        mov     esi,306
        mov     edx,COLOR_MUTED
        call    draw_text
.present:
        call    present_canvas
wait_event:
        mov     edi,EVENT_KEY or EVENT_POINTER or EVENT_WINDOW_CLOSE or EVENT_REDRAW
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_WINDOW_CLOSE
        jnz     quit
        test    eax,EVENT_REDRAW
        jnz     draw
        test    eax,EVENT_POINTER
        jnz     click
        test    eax,EVENT_KEY
        jz      wait_event
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,1
        je      quit
        cmp     edx,0x1c
        je      apply_all_settings
        cmp     edx,0x3c
        je      save
        jmp     wait_event
click:
        mov     eax,SYS_POLL
        mov     edi,POLL_CLIENT
        syscall
        test    edx,POLL_PRESS
        jz      wait_event
        movzx   edx,ax
        shr     eax,16
        cmp     edx,493
        jae     wait_event
        cmp     eax,14
        jb      wait_event
        cmp     eax,40
        jb      .language
        cmp     eax,54
        jb      wait_event
        cmp     eax,80
        jb      .speaker
        cmp     eax,94
        jb      wait_event
        cmp     eax,120
        jb      .smooth
        cmp     eax,134
        jb      wait_event
        cmp     eax,160
        jb      .height
        cmp     eax,174
        jb      wait_event
        cmp     eax,200
        jb      .lba
        cmp     eax,214
        jb      wait_event
        cmp     eax,240
        jb      .pci
        cmp     eax,260
        jb      wait_event
        cmp     eax,286
        jae     wait_event
        cmp     edx,274
        jb      wait_event
        cmp     edx,378
        jb      apply_all_settings
        cmp     edx,388
        jae     save
        jmp     wait_event
.language:
        cmp     edx,392
        jae     apply_language
        cmp     edx,348
        jb      .before
        cmp     edx,384
        jae     wait_event
        inc     byte [settings]
        and     byte [settings],SETUP_LANGUAGE_COUNT-1
        jmp     edited
.before:
        cmp     edx,304
        jb      wait_event
        cmp     edx,340
        jae     wait_event
        dec     byte [settings]
        and     byte [settings],SETUP_LANGUAGE_COUNT-1
        jmp     edited
.smooth:
        cmp     edx,392
        jae     apply_smooth
        cmp     edx,348
        jb      .smooth_down
        cmp     edx,384
        jae     wait_event
        cmp     byte [settings+3],2
        jae     wait_event
        inc     byte [settings+3]
        jmp     edited
.smooth_down:
        cmp     edx,304
        jb      wait_event
        cmp     edx,340
        jae     wait_event
        cmp     byte [settings+3],0
        je      wait_event
        dec     byte [settings+3]
        jmp     edited
.height:
        cmp     edx,392
        jae     apply_height
        cmp     edx,348
        jb      .height_down
        cmp     edx,384
        jae     wait_event
        cmp     byte [settings+2],SETUP_FONT_MAX
        jae     wait_event
        inc     byte [settings+2]
        jmp     edited
.height_down:
        cmp     edx,304
        jb      wait_event
        cmp     edx,340
        jae     wait_event
        cmp     byte [settings+2],SETUP_FONT_MIN
        jbe     wait_event
        dec     byte [settings+2]
        jmp     edited
.speaker:
        mov     ecx,1
        mov     r10d,SETUP_SPEAKER
        jmp     .switch
.lba:
        mov     ecx,4
        mov     r10d,SETUP_LBA
        jmp     .switch
.pci:
        mov     ecx,5
        mov     r10d,SETUP_PCI
.switch:
        lea     r8,[settings]
        cmp     edx,392
        jae     apply_settings
        cmp     edx,348
        jb      .switch_off
        cmp     edx,384
        jae     wait_event
        mov     byte [r8+rcx],1
        jmp     edited
.switch_off:
        cmp     edx,304
        jb      wait_event
        cmp     edx,340
        jae     wait_event
        mov     byte [r8+rcx],0
edited:
        mov     qword [notice],0
        jmp     draw
apply_language:
        mov     r10d,SETUP_LANGUAGE
        jmp     apply_settings
apply_smooth:
        mov     r10d,SETUP_FONT_SMOOTH
        jmp     apply_settings
apply_height:
        mov     r10d,SETUP_FONT_HEIGHT
        jmp     apply_settings
apply_all_settings:
        mov     r10d,SETUP_ALL
apply_settings:
        mov     esi,SETUP_APPLY
        mov     rdx,[settings]
        call    system_setup
        lea     rax,[applied]
        jmp     report
save:
        ; Refresh before editing so concurrent skin / screen saver changes
        ; survive. Save to the same path that supplied the settings.
        call    read_style_ini
        cmp     rax,-3                   ; new configuration file
        jne     .check
        xor     eax,eax
.check:
        test    rax,rax
        js      save_failed
        mov     [saved_length],eax
        movzx   eax,byte [settings]
        lea     rdx,[setup_language_codes]
        mov     ax,[rdx+rax*2]
        mov     word [code],ax
        lea     rdx,[language_key]
        lea     r8,[code]
        call    edit_value
        test    eax,eax
        js      save_failed
        lea     rdx,[speaker_key]
        lea     r8,[off_ini]
        cmp     byte [settings+1],0
        je      .store_speaker
        lea     r8,[on_ini]
.store_speaker:
        call    edit_value
        test    eax,eax
        js      save_failed
        movzx   eax,byte [settings+2]
        lea     rdi,[number]
        call    format_decimal
        lea     rdx,[height_key]
        lea     r8,[number]
        call    edit_value
        test    eax,eax
        js      save_failed
        movzx   eax,byte [settings+3]
        lea     r8,[smooth_values]
        mov     r8,[r8+rax*8]
        lea     rdx,[smooth_key]
        call    edit_value
        test    eax,eax
        js      save_failed
        lea     rdx,[lba_key]
        movzx   eax,byte [settings+4]
        call    edit_low_level
        test    eax,eax
        js      save_failed
        lea     rdx,[pci_key]
        movzx   eax,byte [settings+5]
        call    edit_low_level
        test    eax,eax
        js      save_failed
        mov     r10d,eax
        mov     rsi,[style_path]
        lea     rdx,[ini]
        mov     edi,MUTATE_WRITE_FILE
        mov     eax,11
        syscall
        test    rax,rax
        js      save_failed
        lea     rax,[saved]
        jmp     report
edit_value:
        lea     rsi,[ini_section]
        jmp     store_value
edit_low_level:
        lea     rsi,[low_level_section]
        lea     r8,[flag_values]
        mov     r8,[r8+rax*8]
store_value:
        lea     rdi,[ini]
        mov     ecx,[saved_length]
        mov     r9d,STYLE_INI_CAP
        call    ini_store
        mov     [saved_length],eax
        ret
save_failed:
        lea     rax,[save_error]
report:
        mov     [notice],rax
        jmp     draw

system_setup:
        mov     edi,SYSTEM_SETUP
        mov     eax,SYS_SYSTEM
        syscall
        ret
quit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall

caption db 'System settings',0
.end:
language_label db 'System language',0
mute_label db 'Disable speaker',0
smooth_label db 'Font smoothing',0
height_label db 'Font height',0
lba_label db 'LBA (legacy setting)',0
pci_label db 'PCI access',0
flag_names dq off,on
flag_values dq off_ini,on_ini
smooth_names dq off,grayscale,subpixel
smooth_values dq off_ini,on_ini,sbp_ini
grayscale db 'Grayscale',0
subpixel db 'Subpixel',0
sbp_ini db 'sbp',0
previous db '<',0
next db '>',0
minus db '-',0
plus db '+',0
apply db 'Apply',0
apply_all db 'Apply all',0
save_all db 'Save all',0
off db 'Off',0
on db 'On',0
off_ini db 'off',0
on_ini db 'on',0
applied db 'Applied for this session.',0
saved db 'Settings saved for next boot.',0
save_error db 'Could not save the settings.',0
include '../eskin/style-ini.inc'
ini_section db 'system',0
language_key db 'language',0
speaker_key db 'speaker mute',0
smooth_key db 'font smoothing',0
height_key db 'font height',0
low_level_section db 'low-level',0
lba_key db 'LBA',0
pci_key db 'PCI',0
languages dq .en,.fi,.de,.ru,.fr,.et,.es,.it
.en db 'English',0
.fi db 'Finnish',0
.de db 'German',0
.ru db 'Russian',0
.fr db 'French',0
.et db 'Estonian',0
.es db 'Spanish',0
.it db 'Italian',0

include '../common/setup-languages.inc'
include '../common/ini.inc'
include '../common/ini-edit.inc'
include '../common/canvas.inc'
