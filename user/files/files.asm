; FAT32 file manager for the KolibriOS64 native application ABI.
; The kernel supplies an RX image at 0x100400000 and zeroed RW data.

use64
APP_CODE_BASE = 0x100400000
org APP_CODE_BASE

        db 'K64APP01'
        dd 24, start - APP_CODE_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS ; Open with prefix plus a full path

SYS_EXIT = 0
SYS_BLIT = 1
SYS_POLL = 3
SYS_OPEN = 4
SYS_READ = 5
SYS_CLOSE = 6
SYS_SEEK = 7
SYS_PROCESS = 10
SYS_MUTATE = 11
include '../common/volumes.inc'
include '../common/dirent.inc'
include '../common/file-info.inc'
include '../common/file-path.inc'
include '../common/disk.inc'
include '../common/tmpdisk.inc'
include '../common/virtdisk.inc'
SYS_SYSTEM = 13
MUT_MKDIR = 1
MUT_DELETE = 2
MUT_DELETE_TREE = 10
MUT_MOVE = 3
MUT_COPY = 4
MUT_CREATE = 5
EDIT_NAME = 1
EDIT_FOLDER = 2
EDIT_MOVE = 3
EDIT_COPY = 4
EDIT_DELETE = 5
EDIT_RUN = 6
EDIT_CONTENTS = 7
EDIT_ASSOC_PATH = 8
EDIT_SAVE_NAME = 9
EDIT_SAVE_REPLACE = 10
EDIT_PASTE = 11
FILE_NOT_FOUND = -3
POLL_CLIENT = 0x434C4E54
POLL_PRESS = 0x100
include '../common/pointer-config.inc'
include '../common/screen.inc'
DOUBLE_CLICK_SLOP = 4

CLIENT_X = 192
CLIENT_Y = 224
CLIENT_W = 640
CLIENT_H = 320
STRIDE = CLIENT_W * 4
PAGE_ROWS = 11
LAST_DIRECTORY_PAGE = -1
DIRENT_SIZE = UTF8_DIRENT_LONG_SIZE
DIR_ATTR = 0x10
SEEK_SET = 0
SEEK_END = 2
PATH_BYTES = 4096
PICKER_MESSAGE_BYTES = 128
PREVIEW_BYTES = 160
VOLUME_TOP = 24
VOLUME_X = 76
VOLUME_PITCH = 40
LIST_TOP = 40
ROW_PITCH = 20
ROW_H = 18

COLOR_BACK = 0x182532
COLOR_SELECT = 0x304B65
COLOR_TEXT = 0xE9EDF2
COLOR_MUTED = 0xACBCCD
COLOR_TITLE = 0xADE8F4

INI_ENUM_SECTIONS = 1
ASSOC_NAMED_MAX = 256
ASSOC_NAME_BYTES = 128
ASSOC_NAMED_BYTES = ASSOC_NAME_BYTES + 4
include '../common/file-association-state.inc'
include '../common/cjk16.inc'
virtual at 0x100600000
cjk16_storage
frame           rd CLIENT_W * CLIENT_H
entries         rb (PAGE_ROWS + 1) * DIRENT_SIZE
directory       rb PATH_BYTES
target          rb PATH_BYTES
destination     rb PATH_BYTES
entry_name      rb 13
initial_stat    rb 64
preview         rb PREVIEW_BYTES
preview_line    rb 67
preview_position rb (text_offset_end - text_offset) + 8 + 1
        align 8
message         rq 1
last_click_tick rq 1
last_click_row  rd 1
last_click_xy   rd 1
page_number     rd 1
physical_volumes rd 1
volume_labels   rb volume_label_template.end - volume_label_template
current_volume_label rb VOLUME_LABEL_BYTES
temporary_volumes rd 1
image_volumes rd 1
selected        rd 1
browse_ctrl     rd 1
browse_shift    rd 1
entry_count     rd 1
preview_count   rd 1
preview_offset  rd 1
preview_last    rd 1
more_pages      rb 1
show_preview    rb 1
delete_tree     rb 1
prompt_mode     rb 1
file_info_open  rb 1
file_info       rb BDFE_INFO_SIZE
file_info_line  rb 24
prompt_length   rd 1
picker_pid      rq 1
folder_picker   db 1
save_picker     db 1
picker_pipe     db 1
picker_filter   rb PICKER_FILTER_MAX+1
picker_suggest  rb PATH_BYTES
focus_save_name db 1
startup_chooser db 1
association_storage
include '../common/dialog-storage.inc'
assoc_choosing  db 1
assoc_remember  db 1
assoc_selected  rd 1
assoc_first     rd 1
assoc_named     rd 1
assoc_order     rq ASSOC_NAMED_MAX
assoc_records   rb ASSOC_NAMED_MAX * ASSOC_NAMED_BYTES
assoc_message   rq 1
browse_alt      rd 1
batch_mode      rb 1
align 8
text_aa_state rq 2
align 16
demo_bss = $
end virtual

include '../common/events.inc'
include '../common/file-write.inc'
include 'dialog-bridge.inc'
include '../sortdir/bind.inc'
include '../common/file-batch.inc'
include '../common/file-transfer.inc'
include 'core.inc'
prompt_line = prompt
include '../common/clipboard-text.inc'
include '../common/utf8.inc'
include '../common/text-input.inc'

start:
        cld
        call    bind_sort_utf8
        mov     [od_compare],rax
        mov     r14, rdi
        mov     byte [directory], '/'
        mov     eax, SYS_VOLUMES
        xor     edi, edi
        syscall
        call    query_physical_volumes
        mov     [physical_volumes], r8d
        mov     [media_generation], r9
        cmp     r8d, 1
        jbe     .initial_dir
        mov     dword [directory], '0:/'
.initial_dir:
        cmp     dword [r14], '@dir'
        jne     .pipe_picker
        cmp     word [r14+4], 'p:'
        jne     .normal
        mov     byte [folder_picker], 1
        jmp     .read_pipe
.pipe_picker:
        cmp     dword [r14], '@sav'
        jne     .open_pipe
        cmp     word [r14+4], 'e:'
        jne     .normal
        mov     byte [save_picker], 1
        jmp     .read_pipe
.open_pipe:
        cmp     dword [r14], '@pip'
        jne     .legacy_picker
        cmp     word [r14+4], 'e:'
        jne     .normal
.read_pipe:
        mov     byte [picker_pipe], 1
        jmp     .read_pid
.legacy_picker:
        cmp     dword [r14], '@fol'
        jne     .file_picker
        cmp     word [r14+4], 'd:'
        jne     .normal
        mov     byte [folder_picker], 1
        jmp     .read_pid
.file_picker:
        cmp     dword [r14], '@pic'
        jne     .normal
        cmp     word [r14+4], 'k:'
        jne     .normal
.read_pid:
        lea     rsi, [r14+6]
        xor     eax, eax
.pid:
        movzx   ecx, byte [rsi]
        test    ecx, ecx
        jz      .picker
        cmp     cl,9
        je      .picker_options
        cmp     cl,' '
        je      .parse_filter
        sub     ecx, '0'
        cmp     ecx, 9
        ja      .exit
        imul    rax, 10
        jo      .exit
        add     rax, rcx
        jo      .exit
        inc     rsi
        jmp     .pid
; PROC_LIB optional suffix: TAB directory TAB default name TAB extensions.
; Keeping this separate preserves the original pipe and message protocols.
.picker_options:
        mov     cl,[save_picker]
        mov     [focus_save_name],cl
        cmp     byte [picker_pipe],0
        je      .exit
        mov     r12,rax
        inc     rsi
        cmp     byte [rsi],9
        je      .no_directory
        cmp     byte [rsi],'/'
        je      .directory_option
        cmp     byte [rsi],0
        je      .exit
        cmp     byte [rsi+1],0
        je      .exit
        cmp     word [rsi+1],':/'
        jne     .exit
.directory_option:
        lea     rdi,[directory]
        mov     ecx,PATH_BYTES
        call    picker_option
        jc      .exit
        jmp     .default_name
.no_directory:
        inc     rsi
.default_name:
        lea     rdi,[picker_suggest]
        mov     ecx,1024
        call    picker_option
        jc      .exit
        cmp     byte [rsi],0
        jne     .validate_filter
        mov     rax,r12
        jmp     .picker
.parse_filter:
        cmp     byte [picker_pipe],0
        je      .exit
        cmp     byte [folder_picker],0
        jne     .exit
        cmp     byte [save_picker],0
        jne     .exit
        mov     r12,rax
        inc     rsi
.validate_filter:
        call    picker_filter_length
        test    eax,eax
        js      .exit
        lea     ecx,[eax+1]
        lea     rdi,[picker_filter]
        rep     movsb
        mov     rax,r12
.picker:
        test    rax, rax
        jz      .exit
        cmp     byte [picker_pipe], 0
        jne     .save_picker
        cmp     rax, 0x7fffffff
        ja      .exit
.save_picker:
        mov     [picker_pid], rax
        mov     edi, 35                 ; SYSTEM_WINDOW_TITLE
        lea     rsi, [picker_title]
        mov     edx, picker_title.end-picker_title
        cmp     byte [save_picker], 0
        je      .check_folder
        lea     rsi, [save_title]
        mov     edx, save_title.end-save_title
        jmp     .set_title
.check_folder:
        cmp     byte [folder_picker], 0
        je      .set_title
        lea     rsi, [folder_title]
        mov     edx, folder_title.end-folder_title
.set_title:
        mov     eax, SYS_SYSTEM
        syscall
        jmp     .load_initial
.normal:
        ; The standalone OpenDialog has no caller to receive a selection.
        mov     edi,PROCESS_EXEC_PATH
        lea     rsi,[target]
        mov     edx,PATH_BYTES
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,opendial_path_len
        jl      .files_arguments
        lea     rsi,[target]
        lea     rsi,[rsi+rax-opendial_path_len]
        lea     rdi,[opendial_path]
        mov     ecx,opendial_path_len
.dialog_match:
        lodsb
        or      al,0x20
        scasb
        jne     .files_arguments
        loop    .dialog_match
        mov     dword [directory],'/sys'
        mov     byte [directory+4],0
        mov     rax,-1
        jmp     .save_picker
.files_arguments:
        cmp     byte [r14],'~'
        jne     .absolute
        inc     r14
        mov     byte [startup_chooser],1
.absolute:
        cmp     byte [r14], '/'
        je      .argument_directory
        cmp     byte [r14], 0
        je      .load_initial
        cmp     word [r14 + 1], ':/'
        jne     .load_initial
.argument_directory:
        mov     rsi, r14
        lea     rdi, [directory]
        mov     ecx, PATH_BYTES-1
        call    copy_bounded_text
        cmp     byte [r14+rax],0
        je      .volume_argument
        mov     dword [directory],'/'
        jmp     .load_initial
.volume_argument:
        lea     rsi, [directory]
        call    temporary_volume_id
        test    eax, eax
        js      .stat_argument
        mov     dword [directory], '/tmp'
.stat_argument:
        lea     rdi, [directory]
        lea     rsi, [initial_stat]
        call    od_stat
        test    eax, eax
        jnz     .load_initial
        test    byte [initial_stat + 8], DIR_ATTR
        jnz     .load_initial
        mov     rsi, r14
        lea     rdi, [target]
        mov     ecx, PATH_BYTES-1
        call    copy_bounded_text
        lea     rsi, [directory]
        mov     r12, rsi
.parent_slash:
        lodsb
        test    al, al
        jz      .trim_path
        cmp     al, '/'
        jne     .parent_slash
        lea     r12, [rsi - 1]
        jmp     .parent_slash
.trim_path:
        lea     rsi, [directory]
        call    volume_root_offset
        add     rax, rsi
        cmp     r12, rax
        jne     .truncate
        inc     r12                     ; preserve the slash in the volume root
.truncate:
        mov     byte [r12], 0
        mov     byte [show_preview], 1
.load_initial:
        mov     dword [last_click_row], -1
        call    load_directory
        cmp     byte [focus_save_name],0
        jne     .edit_save_name
        cmp     byte [show_preview], 0
        je      .paint
        cmp     byte [startup_chooser],0
        je      .initial_preview
        mov     byte [show_preview],0
        call    begin_association
        jmp     .paint
.initial_preview:
        xor     eax, eax
        call    load_preview
.paint:
        call    paint
.key:
        call    refresh_physical_volumes
        test    eax, eax
        jnz     .paint
        cmp     qword [dialog_pid],0
        je      .input
        call    poll_file_dialog
        test    eax,eax
        jz      .input
        cmp     byte [assoc_choosing],0
        je      .input                   ; media change invalidated the target
        lea     rsi,[dialog_path]
        call    association_offer
        test    eax,eax
        js      .bad_picker_path
        call    association_select
        call    association_launch
        jmp     .paint
.bad_picker_path:
        call    association_bad_path
        jmp     .paint
.input:
        mov     edi,SYSTEM_READ_KEY_EVENT
        mov     eax,SYS_SYSTEM
        syscall
        test    edx,edx
        jz      .park
        ; Use the modifier snapshot queued with this event, including both sides.
        mov     ecx,r9d
        and     ecx,3
        mov     [browse_shift],ecx
        mov     ecx,r9d
        and     ecx,4
        mov     [browse_ctrl],ecx
        and     r9d,8
        mov     [browse_alt],r9d
        test    edx, 0x80               ; release
        jnz     .key
        cmp     dword [od_running],0
        jne     .job_key
        cmp     byte [prompt_mode], 0
        jne     .prompt_key
        cmp     byte [assoc_choosing], 0
        jne     .association_key
        cmp     byte [file_info_open], 0
        jne     .info_key
        mov     dword [last_click_row], -1
        cmp     byte [show_preview],0
        jne     .normal_key
        cmp     dword [browse_alt],0
        je      .menu_key
        lea     edi,[edx-0x3a]
        cmp     edi,1
        jb      .menu_key
        cmp     edi,3
        ja      .menu_key
.open_menu:
        mov     dword [last_click_row],-1
        push    rdi
        call    query_virtual_volumes
        pop     rdi
        mov     esi,[physical_volumes]
        mov     edx,[temporary_volumes]
        mov     ecx,[image_volumes]
        movzx   r8d,byte [folder_picker]
        dialog_call od_open
        jmp     .paint
.menu_key:
        cmp     dword [od_menu],0
        je      .normal_key
        mov     edi,edx
        xor     esi,esi
.menu_input:
        lea     rdx,[directory]
        dialog_call od_input
        test    eax,eax
        jnz     .switch_directory
        jmp     .paint
.normal_key:
        cmp     edx, 0x01               ; Esc
        je      .exit
        cmp     edx, 0x0E               ; Backspace
        je      .back
        cmp     byte [show_preview], 0
        jne     .preview_key
        cmp     edx,0x152
        je      .toggle_mark
        cmp     edx,0x52
        je      .toggle_mark
        cmp     dword [browse_ctrl],0
        je      .navigation
        cmp     qword [picker_pid],0
        jne     .mark_keys
        cmp     edx,0x2e
        je      .copy_list
        cmp     edx,0x2d
        je      .cut_list
        cmp     edx,0x2f
        je      .paste_list
.mark_keys:
        cmp     edx,0x1e
        je      .mark_all
        cmp     edx,0x4e
        je      .mark_all
        cmp     edx,0x4a
        je      .mark_none
        cmp     edx,0x137
        je      .mark_invert
        cmp     edx,0x37
        je      .mark_invert
        cmp     edx, 0x13               ; Ctrl+R reloads the directory
        jne     .navigation
        call    reset_marks
        jmp     .refresh_directory
.copy_list:
        mov     edi,MUT_COPY
        jmp     .publish_list
.cut_list:
        mov     edi,MUT_MOVE
.publish_list:
        lea     rsi,[directory]
        lea     rdx,[entries]
        mov     ecx,[entry_count]
        mov     r8d,[selected]
        mov     r9,[media_generation]
        dialog_call od_publish_files
        jmp     .batch_message
.paste_list:
        lea     rdi,[directory]
        dialog_call od_prepare_paste
        test    rax,rax
        jnz     .batch_message
        jmp     .paint
.job_key:
        cmp     edx,1
        jne     .job_tick
.job_cancel:
        mov     edi,1
        jmp     .job_step
.job_tick:
        xor     edi,edi
.job_step:
        dialog_call od_step
        test    eax,eax
        jz      .key
        cmp     eax,1
        je      .paint
        cmp     eax,2
        jne     .batch_result
        mov     ebx,EDIT_PASTE
        jmp     .start_prompt
.toggle_mark:
        xor     ebx,ebx
        jmp     .change_mark
.mark_none:
        call    reset_marks
        mov     qword [message],0
        jmp     .paint
.mark_all:
        mov     ebx,1
        jmp     .change_mark
.mark_invert:
        mov     ebx,2
.change_mark:
        mov     edi,ebx
        lea     rsi,[directory]
        lea     rdx,[entries]
        mov     ecx,[page_number]
        mov     r8d,[entry_count]
        mov     r9d,[selected]
        dialog_call od_mark
        mov     [message],rax
        test    rax,rax
        jnz     .paint
        test    ebx,ebx
        jnz     .paint
        mov     eax,[selected]
        inc     eax
        cmp     eax,[entry_count]
        jb      .down
        cmp     byte [more_pages],0
        jne     .next
        jmp     .paint
.navigation:
        cmp     edx, 0x47               ; numeric keypad navigation
        jb      .arrows
        cmp     edx, 0x51
        ja      .arrows
        or      edx, 0x100
.arrows:
        cmp     edx, 0x148
        je      .up
        cmp     edx, 0x150
        je      .down
        cmp     edx, 0x14B
        je      .previous
        cmp     edx, 0x14D
        je      .next
        cmp     edx, 0x149
        je      .page_up
        cmp     edx, 0x151
        je      .page_down
        cmp     edx, 0x147
        je      .home
        cmp     edx, 0x14F
        je      .end
        cmp     byte [folder_picker], 0
        je      .file_commands
        cmp     edx, 0x3e               ; F4 chooses the displayed folder
        jne     .file_commands
        lea     rdx, [directory]
        mov     rsi, [picker_pid]
        call    send_picker_path
        jmp     .paint
.file_commands:
        cmp     byte [save_picker], 0
        je      .browse_commands
        cmp     edx, 0x0f              ; Tab toggles focus between name and list
        je      .edit_save_name
        cmp     edx, 0x3e
        jne     .browse_commands
.edit_save_name:
        mov     ebx, EDIT_SAVE_NAME
        jmp     .start_prompt
.browse_commands:
        cmp     edx, 0x3d               ; F3 forces byte preview, including associated models
        je      .preview_selection
        cmp     edx, 0x40               ; F6
        je      .volume
        cmp     edx, 0x1c
        je      .open
        cmp     edx, 0x11c
        je      .open
        cmp     qword [picker_pid], 0
        jne     .key
        cmp     edx, 0x44               ; F10
        je      .file_info
        cmp     edx, 0x42              ; F8
        je      .choose_handler
        cmp     edx, 0x3e               ; F4
        je      .new_file
        cmp     edx, 0x41               ; F7
        je      .new_folder
        mov     ebx, EDIT_MOVE
        cmp     edx, 0x3c               ; F2
        je      .selected_action
        mov     ebx, EDIT_COPY
        cmp     edx, 0x3f               ; F5
        je      .selected_action
        mov     ebx, EDIT_DELETE
        cmp     edx, 0x153              ; Delete
        je      .selected_action
        mov     ebx, EDIT_RUN
        cmp     edx, 0x43               ; F9
        je      .selected_action
        jmp     .key
.choose_handler:
        call    selected_path
        test    rax, rax
        jz      .paint
        test    byte [rax], DIR_ATTR
        jnz     .paint
        call    begin_association
        jmp     .paint
.association_key:
        cmp     qword [dialog_pid],0
        jne     .key
        call    association_key
        jmp     .paint
.file_info:
        call    selected_path
        test    rax,rax
        jz      .paint
        call    begin_file_info
        jmp     .paint
.info_key:
        call    file_info_key
        jmp     .paint
.open:
        call    open_selection
        jmp     .paint
.preview_selection:
        call    selected_path
        test    rax, rax
        jz      .paint
        test    byte [rax], DIR_ATTR
        jnz     .paint
        call    preview_target
        jmp     .paint
.park:
        cmp     byte [assoc_choosing],0
        je      .poll
        cmp     byte [prompt_mode],0
        jne     .poll
        cmp     qword [dialog_pid],0
        jne     .poll
        mov     edi,SYSTEM_POINTER_SCROLL
        mov     eax,SYS_SYSTEM
        syscall
        test    eax,eax
        jz      .poll
        add     eax,[assoc_selected]
        call    association_select
        jmp     .paint
.poll:
        mov     eax, SYS_POLL
        mov     edi, POLL_CLIENT
        syscall
        cmp     dword [od_running],0
        je      .idle_click
        test    edx,POLL_PRESS
        jz      .job_tick
        movzx   ecx,ax
        sub     ecx,12
        cmp     ecx,100
        ja      .job_tick
        shr     eax,16
        sub     eax,272
        cmp     eax,24
        jbe     .job_cancel
        jmp     .job_tick
.idle_click:
        test    edx, POLL_PRESS
        jz      .key
        push    rax
        push    rdx
        push    r8
        call    refresh_physical_volumes
        test    eax, eax
        pop     r8
        pop     rdx
        pop     rax
        jnz     .paint
        cmp     byte [prompt_mode], 0
        je      .browse_click
        cmp     byte [prompt_mode],EDIT_SAVE_REPLACE
        jae     .key
        cmp     byte [prompt_mode],EDIT_DELETE
        je      .key
        mov     edi,eax
        dialog_call od_edit_click
        jmp     .paint
.browse_click:
        cmp     byte [assoc_choosing], 0
        jne     .association_click
        cmp     byte [file_info_open], 0
        jne     .key
        cmp     byte [show_preview], 0
        jne     .key
        cmp     dword [od_menu],0
        je      .normal_click
        xor     edi,edi
        mov     esi,eax
        test    esi,esi
        jnz     .menu_input
        inc     esi
        jmp     .menu_input
.normal_click:
        mov     ecx, eax                ; packed client position
        shr     eax, 16
        cmp     eax,263
        jb      .volume_line
        cmp     eax,279
        jae     .clear_click
        cmp     qword [message],0
        jne     .clear_click
        movzx   eax,cx
        sub     eax,12
        cmp     eax,3*144
        jae     .clear_click
        xor     edx,edx
        mov     ecx,144
        div     ecx
        lea     edi,[eax+1]
        jmp     .open_menu
.volume_line:
        cmp     dword [physical_volumes], 1
        jbe     .list_click
        cmp     eax, VOLUME_TOP
        jb      .clear_click
        cmp     eax, LIST_TOP
        jb      .volume_click
.list_click:
        sub     eax, LIST_TOP
        cmp     eax, PAGE_ROWS * ROW_PITCH
        jae     .clear_click
        xor     edx, edx
        mov     esi, ROW_PITCH
        div     esi
        cmp     edx, ROW_H
        jae     .clear_click
        cmp     eax, [entry_count]
        jae     .clear_click
        cmp     eax, [last_click_row]
        jne     .select
        mov     r9, r8
        sub     r9, [last_click_tick]
        push    rax
        push    rcx
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_POINTER_CONFIG
        mov     esi,POINTER_DOUBLE_CLICK
        mov     rdx,-1
        syscall
        cmp     r9,rax
        pop     rcx
        pop     rax
        ja      .select
        mov     r9d, [last_click_xy]
        movzx   esi, cx
        movzx   edi, r9w
        sub     esi, edi
        add     esi, DOUBLE_CLICK_SLOP
        cmp     esi, DOUBLE_CLICK_SLOP * 2
        ja      .select
        mov     esi, ecx
        shr     esi, 16
        shr     r9d, 16
        sub     esi, r9d
        add     esi, DOUBLE_CLICK_SLOP
        cmp     esi, DOUBLE_CLICK_SLOP * 2
        ja      .select
        mov     dword [last_click_row], -1
        call    open_selection
        jmp     .paint
.select:
        mov     [last_click_row], eax
        mov     [last_click_xy], ecx
        mov     [last_click_tick], r8
        cmp     eax, [selected]
        je      .key
        mov     [selected], eax
        jmp     .paint
.volume_click:
        movzx   eax, cx
        sub     eax, VOLUME_X
        jb      .clear_click
        xor     edx, edx
        mov     esi, VOLUME_PITCH
        div     esi
        cmp     eax, DISK_MAX_VOLUMES
        jae     .clear_click
        bt      [physical_volumes], eax
        jc      .select_volume
.clear_click:
        mov     dword [last_click_row], -1
        jmp     .key
.up:
        cmp     dword [selected], 0
        je      .up_cross_page
        dec     dword [selected]
        jmp     .paint
.up_cross_page:
        cmp     dword [page_number], 0
        je      .key
        dec     dword [page_number]
        jmp     .select_last_on_page
.down:
        mov     eax, [selected]
        inc     eax
        cmp     eax, [entry_count]
        jae     .next
        mov     [selected], eax
        jmp     .paint
.previous:
        cmp     dword [page_number], 0
        je      .key
        dec     dword [page_number]
        jmp     .reload
.next:
        cmp     byte [more_pages], 0
        je      .key
        inc     dword [page_number]
        jmp     .reload
.page_up:
        cmp     dword [page_number], 0
        je      .key
        dec     dword [page_number]
        jmp     .refresh_directory
.page_down:
        cmp     byte [more_pages], 0
        je      .key
        inc     dword [page_number]
.refresh_directory:
        mov     r14d, [selected]
        jmp     .reload_and_select
.home:
        mov     dword [page_number], 0
        jmp     .reload
.end:
        mov     dword [page_number], LAST_DIRECTORY_PAGE
.select_last_on_page:
        mov     r14d, PAGE_ROWS - 1
.reload_and_select:
        call    load_directory
        xor     edx, edx
        mov     eax, [entry_count]
        dec     eax
        cmovs   eax, edx
        cmp     eax, r14d
        cmova   eax, r14d
        mov     [selected], eax
        jmp     .paint
.preview_key:
        cmp     edx, 0x14B              ; Left
        je      .preview_previous
        cmp     edx, 0x149              ; Page Up
        je      .preview_previous
        cmp     edx, 0x14D              ; Right
        je      .preview_next
        cmp     edx, 0x151              ; Page Down
        je      .preview_next
        cmp     edx, 0x147              ; Home
        je      .preview_first
        cmp     edx, 0x14F              ; End
        jne     .key
        mov     eax, -1                 ; clamp to the current last page
        jmp     .preview_load
.preview_previous:
        mov     eax, [preview_offset]
        sub     eax, PREVIEW_BYTES
        jb      .key
        jmp     .preview_load
.preview_next:
        mov     eax, [preview_offset]
        cmp     eax, [preview_last]
        jae     .key
        add     eax, PREVIEW_BYTES
        jmp     .preview_load
.preview_first:
        xor     eax, eax
.preview_load:
        call    load_preview
        jmp     .paint
.back:
        cmp     byte [show_preview], 0
        je      .parent
        mov     byte [show_preview], 0
        mov     qword [message], 0
        jmp     .paint
.parent:
        lea     rsi, [directory]
        call    volume_root_offset
        lea     rsi, [rsi+rax+1]
        cmp     byte [rsi], 0
        je      .key
        mov     rdi, rsi
.scan_parent:
        lodsb
        cmp     al, '/'
        jne     .parent_end
        lea     rdi, [rsi - 1]
.parent_end:
        test    al, al
        jnz     .scan_parent
        ; Keep the UTF-8 leaf, excluding the separator except at volume root
        ; where RDI already points to the first character.
        mov     rcx, rsi
        mov     rsi, rdi
        cmp     byte [rsi], '/'
        jne     .copy_leaf
        inc     rsi
.copy_leaf:
        sub     rcx, rsi
        push    rdi
        lea     rdi, [od_focus]
        rep     movsb
        pop     rdi
        mov     byte [rdi], 0
        call    reset_marks
        mov     dword [page_number], 0
.reload:
        call    load_directory
        jmp     .paint
.volume:
        mov     eax,SYS_VOLUMES
        xor     edi, edi
        syscall
        call    refresh_physical_volumes
        call    query_virtual_volumes
        lea     rsi, [directory]
        call    image_volume_index
        test    eax, eax
        jns     .next_image
        call    temporary_volume_id
        test    eax, eax
        js      .physical_volume
        lea     ecx, [eax+1]
        mov     eax, -1
        shl     eax, cl
        and     eax, [temporary_volumes]
        jnz     .pick_temporary
        jmp     .first_image
.physical_volume:
        cmp     dword [physical_volumes], 1
        ja      .cycle_physical
        cmp     dword [temporary_volumes], 0
        jne     .cycle_physical
        cmp     dword [image_volumes], 0
        je      .key
.cycle_physical:
        xor     eax, eax
        cmp     byte [directory+1], ':'
        jne     .next_physical
        movzx   eax, byte [directory]
        sub     eax, '0'
.next_physical:
        inc     eax
        mov     ecx, eax
        mov     eax, -1
        shl     eax, cl
        and     eax, [physical_volumes]
        bsf     eax, eax
        jnz     .select_volume
        mov     eax, [temporary_volumes]
        test    eax, eax
        jz      .first_image
.pick_temporary:
        bsf     eax, eax
        add     eax, '0' or ('/' shl 8)
        mov     dword [directory], '/tmp'
        mov     dword [directory+4], eax
        jmp     .switch_directory
.next_image:
        lea     ecx, [eax+1]
        mov     eax, -1
        shl     eax, cl
        and     eax, [image_volumes]
        jmp     .pick_image
.first_image:
        mov     eax, [image_volumes]
.pick_image:
        test    eax, eax
        jz      .first_volume
        bsf     eax, eax
        mov     edx, eax
        shr     edx, 2
        and     eax, 3
        add     al, '1'
        add     dl, '0'
        mov     dword [directory], '/vd0'
        mov     [directory+3], dl
        mov     byte [directory+4], '/'
        mov     [directory+5], al
        mov     word [directory+6], '/'
        jmp     .switch_directory
.first_volume:
        mov     eax, [physical_volumes]
        cmp     eax, 1
        jbe     .default_root
        bsf     eax, eax
        jmp     .select_volume
.default_root:
        mov     dword [directory], '/'
        jmp     .switch_directory
.select_volume:
        call    set_physical_root
.switch_directory:
        call    reset_marks
        mov     dword [last_click_row], -1
        mov     dword [page_number], 0
        jmp     .reload
.association_click:
        cmp     qword [dialog_pid],0
        jne     .key
        call    association_click
        jmp     .paint
.new_file:
        mov     ebx, EDIT_NAME
        jmp     .start_prompt
.new_folder:
        mov     ebx, EDIT_FOLDER
        jmp     .start_prompt
.selected_action:
        cmp     ebx,EDIT_RUN
        je      .single_action
        cmp     dword [od_marked],0
        je      .single_action
        mov     byte [batch_mode],1
        jmp     .start_prompt
.single_action:
        call    selected_path
        test    rax, rax
        jz      .paint
        test    byte [rax], DIR_ATTR
        setnz   byte [delete_tree]
        cmp     ebx, EDIT_RUN
        jne     .start_prompt
        test    byte [rax], DIR_ATTR
        jnz     .operation_failed
.start_prompt:
        mov     [prompt_mode], bl
        xor     edi,edi
        xor     esi,esi
        cmp     ebx,EDIT_SAVE_NAME
        sete    sil                     ; save picker accepts one component
        jne     .without_suggestion
        lea     rdi,[picker_suggest]
        jmp     .edit_begin
.without_suggestion:
        cmp     byte [batch_mode],0
        jne     .edit_begin
        cmp     ebx,EDIT_MOVE
        je      .edit_source
        cmp     ebx,EDIT_COPY
        jne     .edit_begin
.edit_source:
        lea     rdi,[target]
.edit_begin:
        dialog_call od_edit_begin
        mov     [prompt_length],eax
        jmp     .paint
.prompt_key:
        cmp     byte [prompt_mode],EDIT_SAVE_NAME
        jne     .edit_key
        cmp     edx,0x0f
        jne     .edit_key
        lea     rsi,[prompt_line]
        lea     rdi,[picker_suggest]
        mov     ecx,[prompt_length]
        inc     ecx                     ; include the terminator
        rep     movsb
        jmp     .cancel_prompt
.edit_key:
        cmp     edx, 0x01
        je      .cancel_prompt
        cmp     edx, 0x1c
        je      .submit
        cmp     edx, 0x11c
        je      .submit
        cmp     byte [prompt_mode], EDIT_SAVE_REPLACE
        jae     .key
        cmp     byte [prompt_mode], EDIT_DELETE
        je      .key
        mov     edi,edx
        mov     esi,eax
        xor     edx,edx
        cmp     dword [browse_ctrl],0
        setne   dl
        cmp     dword [browse_shift],0
        je      .send_edit
        or      edx,2
.send_edit:
        dialog_call od_edit_key
        mov     [prompt_length],eax
        jmp     .paint
.cancel_prompt:
        mov     byte [batch_mode],0
        mov     byte [prompt_mode], 0
        jmp     .paint
.submit:
        movzx   ebx, byte [prompt_mode]
        mov     byte [prompt_mode], 0
        cmp     ebx,EDIT_PASTE
        jne     .not_paste
        dialog_call od_execute_paste
        jmp     .paint
.not_paste:
        cmp     byte [batch_mode],0
        je      .single_submit
        mov     byte [batch_mode],0
        cmp     ebx,EDIT_DELETE
        je      .batch
        call    prompt_path
        jc      .operation_failed
.batch:
        mov     edi,ebx
        lea     rsi,[directory]
        lea     rdx,[destination]
        dialog_call od_batch
        test    rax,rax
        jnz     .batch_message
        jmp     .paint
.batch_result:
        dialog_call od_result
        cmp     dword [od_completed],0
        je      .batch_message
        push    rax
        call    reset_marks
        call    load_directory
        pop     rax
.batch_message:
        mov     [message],rax
        jmp     .paint
.single_submit:
        cmp     ebx, EDIT_DELETE
        je      .single_job
        cmp     ebx, EDIT_RUN
        je      .run
        cmp     ebx, EDIT_CONTENTS
        je      .create
        cmp     ebx, EDIT_SAVE_NAME
        je      .save_name
        cmp     ebx, EDIT_SAVE_REPLACE
        je      .return_save_path
        cmp     ebx, EDIT_ASSOC_PATH
        jne     .path_operation
        call    association_add_path
        jmp     .paint
.path_operation:
        call    prompt_path
        jc      .operation_failed
        cmp     ebx, EDIT_NAME
        je      .contents
        mov     edi, MUT_MKDIR
        lea     rsi, [destination]
        cmp     ebx, EDIT_FOLDER
        je      .mutate
.single_job:
        mov     edi,ebx
        mov     esi,[selected]
        imul    esi,DIRENT_SIZE
        lea     rax,[entries]
        add     rsi,rax
        lea     rdx,[target]
        lea     rcx,[destination]
        dialog_call od_single
        jmp     .paint
.contents:
        mov     ebx, EDIT_CONTENTS
        jmp     .start_prompt
.save_name:
        call    save_name_valid
        jc      .save_name_failed
        call    prompt_path
        jc      .save_name_failed
        call    choose_save_path
        jmp     .paint
.save_name_failed:
        lea     rax, [text_save_invalid]
        mov     [message], rax
        jmp     .paint
.return_save_path:
        lea     rdx, [destination]
        mov     rsi, [picker_pid]
        call    send_picker_path
        jmp     .paint
.create:
        mov     edi, MUT_CREATE
        lea     rsi, [destination]
        lea     rdx, [prompt_line]
        mov     r10d, [prompt_length]
.mutate:
        mov     rax,MUTATE_PATH_UTF8
        or      rdi,rax
        mov     eax, SYS_MUTATE
        bts     rdi, MUTATE_CHECK_MEDIA_BIT
        mov     r8, [media_generation]
        syscall
        test    rax, rax
        jnz     .operation_failed
        call    reset_marks
        mov     dword [page_number], 0
        jmp     .reload
.run:
        mov     eax, SYS_PROCESS
        mov     edi, PROCESS_SPAWN_CHECKED
        lea     rsi, [target]
        lea     rdx, [prompt_line]
        syscall
        test    rax, rax
        js      .operation_failed
        jmp     .paint
.operation_failed:
        lea     rax, [text_operation_error]
        mov     [message], rax
        jmp     .paint
.exit:
        mov     eax, SYS_EXIT
        xor     edi, edi
        syscall

query_physical_volumes:
        mov     edi, VOLUMES_SNAPSHOT
        mov     eax, SYS_VOLUMES
        syscall
        ret

; Discard screen state tied to removed media before accepting more input.
; A replacement can retain the same volume number even across one poll.
refresh_physical_volumes:
        call    query_physical_volumes
        cmp     r9, [media_generation]
        jne     .media_changed
        xor     eax, eax
        cmp     r8d, [physical_volumes]
        setne   al
        mov     [physical_volumes], r8d
        ret
.media_changed:
        push    rdx
        push    r8
        push    r9
        dialog_call od_abort_job
        call    reset_marks
        cmp     qword [dialog_reader],0
        je      .media_reset
        call    close_dialog_reader     ; discard replies for the previous medium
.media_reset:
        pop     r9
        pop     r8
        pop     rdx
        mov     dword [od_menu],0
        mov     [media_generation], r9
        mov     [physical_volumes], r8d
        mov     byte [prompt_mode], 0
        mov     byte [assoc_choosing], 0
        mov     byte [file_info_open], 0
        mov     dword [last_click_row], -1
        lea     rsi, [directory]
        call    temporary_volume_id
        test    eax, eax
        jns     .check_temporary
        call    image_volume_index
        test    eax, eax
        jns     .check_image
        xor     eax, eax
        cmp     byte [directory+1], ':'
        jne     .physical
        movzx   eax, byte [directory]
        sub     eax, '0'
.physical:
        cmp     eax, DISK_MAX_VOLUMES
        jae     .redraw
        bt      edx, eax
        jnc     .redraw
        bt      [physical_volumes], eax
        jc      .reload
        jmp     .first_available
.check_temporary:
        push    rax
        call    query_virtual_volumes
        pop     rax
        bt      [temporary_volumes], eax
        jc      .reload_directory
        jmp     .first_available
.check_image:
        push    rax
        call    query_virtual_volumes
        pop     rax
        bt      [image_volumes], eax
        jc      .reload_directory
.first_available:
        xor     eax, eax
        bsf     edx, [physical_volumes]
        cmovnz  eax, edx
.reload:
        call    set_physical_root
.reload_directory:
        mov     byte [show_preview], 0
        mov     dword [page_number], 0
        call    load_directory
.redraw:
        mov     eax, 1
        ret

set_physical_root:
        add     eax, '0'
        or      eax, ':/' shl 8
        mov     dword [directory], eax
        ret

; Stream to the requested page with one lookahead entry. If the directory
; shrank or the caller requested End, keep the last nonempty page.
load_directory:
        push    r12
        push    r13
        call    query_virtual_volumes
        mov     qword [message], 0
        mov     dword [selected], 0
        mov     dword [od_focus_row], 0
        mov     dword [entry_count], 0
        mov     byte [more_pages], 0
        mov     byte [current_volume_label], 0
        lea     rdi, [directory]
        call    od_open_dir
        test    rax, rax
        js      .failed
        mov     r12d, eax
        cmp     dword [od_marked],0
        jne     .catalog
        cmp     dword [od_order],0
        je      .stream
.catalog:
        mov     edi,r12d
        lea     rsi,[entries]
        lea     rdx,[page_number]
        dialog_call od_sorted
        mov     r13d,[page_number]
        test    eax,eax
        js      .close_with_error
        cmp     eax,PAGE_ROWS
        ja      .full_page
        jmp     .count
.stream:
        xor     r13d, r13d
        lea     rdx, [entries]
        mov     r10d, (PAGE_ROWS + 1) * DIRENT_SIZE
        call    read_entries
.page:
        test    rax, rax
        js      .close_with_error
        shr     eax, 10
        cmp     byte [od_focus], 0
        je      .by_number
        ; Search each page once without allocating a directory snapshot.
        ; The lookahead record belongs to the next page.
        push    rax
        mov     esi, PAGE_ROWS
        cmp     eax, esi
        cmovb   esi, eax
        lea     rdi, [entries]
        dialog_call od_find_page
        test    eax, eax
        pop     rax
        jnz     .found
        cmp     eax, PAGE_ROWS
        ja      .advance
        ; The child disappeared. Reopen at the first row.
        mov     edi, r12d
        mov     eax, SYS_CLOSE
        syscall
        pop     r13
        pop     r12
        mov     byte [od_focus], 0
        jmp     load_directory
.found:
        mov     [page_number], r13d
.by_number:
        cmp     eax, PAGE_ROWS
        jbe     .count
        cmp     r13d, [page_number]
        je      .full_page
.advance:
        inc     r13d
        lea     rsi, [entries + PAGE_ROWS * DIRENT_SIZE]
        lea     rdi, [entries]
        mov     ecx, DIRENT_SIZE / 8
        rep     movsq
        mov     rdx, rdi
        mov     r10d, PAGE_ROWS * DIRENT_SIZE
        call    read_entries
        test    rax, rax
        js      .close_with_error
        add     rax, DIRENT_SIZE        ; include the entry carried from lookahead
        jmp     .page
.full_page:
        mov     byte [more_pages], 1
        mov     eax, PAGE_ROWS
.count:
        mov     [page_number], r13d
        mov     [entry_count], eax
        mov     eax, [od_focus_row]
        mov     [selected], eax
        mov     edi,SYSTEM_VOLUME_LABEL
        lea     rsi,[directory]
        lea     rdx,[current_volume_label]
        mov     r10d,VOLUME_LABEL_BYTES
        mov     eax,SYS_SYSTEM
        syscall
.close:
        mov     edi, r12d
        mov     eax, SYS_CLOSE
        syscall
        mov     byte [od_focus], 0
        pop     r13
        pop     r12
        ret
.close_with_error:
        mov     dword [page_number], 0
        lea     rax, [text_read_error]
        mov     [message], rax
        jmp     .close
.failed:
        mov     dword [page_number], 0
        lea     rax, [text_read_error]
        mov     [message], rax
        mov     byte [od_focus], 0
        pop     r13
        pop     r12
        ret

query_virtual_volumes:
        mov     edi, SYSTEM_TMPDISK
        xor     esi, esi
        mov     eax, SYS_SYSTEM
        syscall
        mov     [temporary_volumes], eax
        mov     edi, SYSTEM_VIRTDISK
        mov     esi, VIRTDISK_VOLUMES
        mov     eax, SYS_SYSTEM
        syscall
        mov     [image_volumes], eax
        ret

; RSI = path. Return the digit of a /tmpN/ prefix, or -1.
temporary_volume_id:
        mov     eax, dword [rsi]
        or      eax, 20202000h
        cmp     eax, '/tmp'
        jne     .missing
        movzx   eax, byte [rsi+4]
        sub     eax, '0'
        cmp     eax, 9
        ja      .missing
        cmp     byte [rsi+5], '/'
        jne     .missing
        ret
.missing:
        mov     eax, -1
        ret

; RSI = path. Return flattened disk/partition index, or -1 if not an image.
image_volume_index:
        mov     eax, dword [rsi]
        or      eax, 00202000h
        and     eax, 00ffffffh
        cmp     eax, '/vd'
        jne     .missing
        movzx   eax, byte [rsi+3]
        sub     eax, '0'
        cmp     eax, 3
        ja      .missing
        cmp     byte [rsi+4], '/'
        jne     .missing
        shl     eax, 2
        cmp     byte [rsi+6], '/'
        jne     .found
        movzx   ecx, byte [rsi+5]
        sub     ecx, '1'
        cmp     ecx, 3
        ja      .found
        add     eax, ecx
.found:
        ret
.missing:
        mov     eax, -1
        ret

; RSI = path. Return the offset of the final slash of its volume prefix.
volume_root_offset:
        call    temporary_volume_id
        test    eax, eax
        js      .image
        mov     eax, 5
        ret
.image:
        call    image_volume_index
        test    eax, eax
        jns     .partitioned
        mov     eax, [rsi]
        or      eax, 00202000h
        and     eax, 00ffffffh
        cmp     eax, '/cd'
        je      .optical
        cmp     eax, '/sr'
        jne     .physical
.optical:
        movzx   eax, byte [rsi+3]
        sub     eax, '0'
        cmp     eax, DISK_MAX_VOLUMES
        jae     .physical
        cmp     byte [rsi+4], '/'
        jne     .physical
.partitioned:
        mov     eax, 4
        cmp     byte [rsi+6], '/'
        jne     .out
        movzx   ecx, byte [rsi+5]
        sub     ecx, '1'
        cmp     ecx, 3
        ja      .out
        mov     eax, 6
.out:
        ret
.physical:
        xor     eax, eax
        cmp     byte [rsi+1], ':'
        sete    al
        add     eax, eax
        ret

read_entries:
        cmp     byte [folder_picker],0
        jne     read_filtered_entries
        cmp     dword [od_show_all],0
        jne     .read
        cmp     byte [picker_filter],0
        jne     read_filtered_entries
.read:
        mov     edi,SYSTEM_READDIR_UTF8_LONG
        mov     esi,r12d
        mov     eax,SYS_SYSTEM
        syscall
        ret

; Read into the unused tail of the page. Compact each batch in place
; and fetch more rows until the page is full or the directory ends.
read_filtered_entries:
        push    rbx
        push    rbp
        push    r13
        push    r14
        push    r15
        mov     r13,r10
        mov     r14,rdx
        mov     rbx,rdx
.batch:
        mov     rdx,r14
        mov     r10,r13
        call    read_entries.read
        test    rax,rax
        js      .out
        jz      .done
        mov     r15,r14
        lea     rbp,[r15+rax]
.entry:
        test    byte [r15],DIR_ATTR
        jnz     .keep
        cmp     byte [folder_picker],0
        jne     .advance
        lea     rsi,[r15+UTF8_DIRENT_NAME]
        cmp     byte [rsi],0
        jne     .match
        lea     rsi,[r15+16]
        call    format_name
        lea     rsi,[entry_name]
.match:
        call    picker_matches_name
        test    eax,eax
        jz      .advance
.keep:
        cmp     r14,r15
        je      .kept
        mov     rdi,r14
        mov     rsi,r15
        mov     ecx,DIRENT_SIZE/8
        rep     movsq
.kept:
        add     r14,DIRENT_SIZE
        sub     r13,DIRENT_SIZE
.advance:
        add     r15,DIRENT_SIZE
        cmp     r15,rbp
        jb      .entry
        test    r13,r13
        jnz     .batch
.done:
        mov     rax,r14
        sub     rax,rbx
.out:
        pop     r15
        pop     r14
        pop     r13
        pop     rbp
        pop     rbx
        ret

; Match the suffix after the last dot, case-insensitively for ASCII.
picker_matches_name:
        xor     edx,edx
.scan:
        lodsb
        test    al,al
        jz      .suffix
        cmp     al,'.'
        cmove   rdx,rsi
        jmp     .scan
.suffix:
        test    rdx,rdx
        jz      .no
        lea     rdi,[picker_filter]
.token:
        mov     rsi,rdx
.compare:
        mov     al,[rsi]
        mov     cl,[rdi]
        test    al,al
        jz      .suffix_end
        test    cl,cl
        jz      .no
        cmp     cl,','
        je      .next_token
        cmp     al,cl
        je      .same
        xor     al,cl
        cmp     al,0x20
        jne     .skip
        or      cl,0x20
        sub     cl,'a'
        cmp     cl,25
        ja      .skip
.same:
        inc     rsi
        inc     rdi
        jmp     .compare
.suffix_end:
        cmp     cl,','
        je      .yes
        test    cl,cl
        jz      .yes
.skip:
        mov     al,[rdi]
        test    al,al
        jz      .no
        cmp     al,','
        je      .next_token
        inc     rdi
        jmp     .skip
.next_token:
        inc     rdi
        jmp     .token
.yes:
        mov     eax,1
        ret
.no:
        xor     eax,eax
        ret

; rsi points to the raw 11-byte FAT name. Return a terminated short name.
format_name:
        lea     rdi, [entry_name]
        mov     ecx, 8
.base:
        lodsb
        cmp     al, ' '
        je      .next_base
        stosb
.next_base:
        loop    .base
        cmp     byte [rsi], ' '
        je      .done
        mov     al, '.'
        stosb
        mov     ecx, 3
.extension:
        lodsb
        cmp     al, ' '
        je      .done
        stosb
        loop    .extension
.done:
        mov     byte [rdi], 0
        ret

open_selection:
        call    selected_path
        test    rax, rax
        jz      .done
        test    byte [rax], DIR_ATTR
        jz      .file
        lea     rsi, [target]
        lea     rdi, [directory]
        mov     ecx, PATH_BYTES
        rep     movsb
        call    reset_marks
        mov     dword [page_number], 0
        jmp     load_directory
.file:
        mov     rsi, [picker_pid]
        test    rsi, rsi
        jz      .associate
        js      preview_target
        cmp     byte [save_picker], 0
        jne     choose_existing_save_path
        lea     rdx, [target]
        cmp     byte [folder_picker], 0
        jne     .done
        jmp     send_picker_path
.associate:
        lea     rsi, [target]
        call    association_open
        test    rax, rax
        js      preview_target
.done:
        ret

; All save results pass through the same stat and overwrite confirmation.
choose_existing_save_path:
        lea     rsi, [target]
        lea     rdi, [destination]
        mov     ecx, PATH_BYTES / 8
        rep     movsq
choose_save_path:
        lea     rdi, [destination]
        lea     rsi, [initial_stat]
        call    od_stat
        cmp     eax, FILE_NOT_FOUND
        je      .return_path
        test    eax, eax
        jnz     .refuse
        test    byte [initial_stat + 8], DIR_ATTR or FILE_INFO_READ_ONLY
        jnz     .refuse
        xor     eax, eax
        lea     rdi, [destination]
        mov     ecx, PATH_BYTES
        repne   scasb
        mov     eax, PATH_BYTES - 1
        sub     eax, ecx
        mov     [prompt_length], eax
        lea     rsi, [destination]
        lea     rdi, [prompt_line]
        lea     ecx, [eax + 1]
        rep     movsb
        mov     byte [prompt_mode], EDIT_SAVE_REPLACE
        ret
.return_path:
        lea     rdx, [destination]
        mov     rsi, [picker_pid]
        jmp     send_picker_path
.refuse:
        lea     rax, [text_save_unavailable]
        mov     [message], rax
        ret

save_name_valid:
        lea     rsi, [prompt_line]
        mov     ecx, [prompt_length]
        test    ecx, ecx
        jz      .invalid
        cmp     byte [rsi], ' '
        je      .invalid
        mov     al, [rsi + rcx - 1]
        cmp     al, ' '
        je      .invalid
        cmp     al, '.'
        je      .invalid
.character:
        lodsb
        lea     rdi, [save_forbidden_chars]
        push    rcx
        mov     ecx, save_forbidden_chars.end - save_forbidden_chars
        repne   scasb
        pop     rcx
        je      .invalid
        loop    .character
        clc
        ret
.invalid:
        stc
        ret

send_picker_path:
        mov     rdi, rdx
        mov     ecx, PICKER_MESSAGE_BYTES
        cmp     byte [picker_pipe], 0
        je      .measure
        mov     ecx, PATH_BYTES
.measure:
        xor     eax, eax
        repne scasb
        jne     .long_path
        mov     r10, rdi
        sub     r10, rdx
        cmp     byte [picker_pipe], 0
        jne     .pipe
        mov     edi, 6                  ; PROC_SEND includes sender PID in the reply
        mov     eax, SYS_PROCESS
        syscall
        cmp     rax, -12                ; caller's single-message inbox is busy
        jne     start.exit
.busy:
        lea     rax, [text_picker_busy]
        mov     [message], rax
        ret
.pipe:
        mov     edi, PROCESS_PIPE_WRITE
        mov     r8d, PROCESS_PIPE_NONBLOCK
        mov     eax, SYS_PROCESS
        syscall
        cmp     rax, r10
        je      start.exit
        cmp     rax, PROCESS_PIPE_BROKEN
        je      start.exit
        jmp     .busy
.long_path:
        lea     rax, [text_picker_long]
        mov     [message], rax
        ret

preview_target:
        mov     byte [show_preview], 1
        xor     eax, eax
        jmp     load_preview

; Build the selected path in target. RAX returns the dirent or zero.
selected_path:
        push    r12
        push    r13
        mov     eax, [selected]
        cmp     eax, [entry_count]
        jae     .done
        imul    eax, DIRENT_SIZE
        lea     r12, [entries]
        add     r12, rax
        lea     r13, [r12 + UTF8_DIRENT_NAME]
        cmp     byte [r13], 0
        jne     .build
.alias:
        lea     rsi, [r12 + 16]
        call    format_name
        lea     r13, [entry_name]
.build:
        lea     rsi, [directory]
        lea     rdi, [target]
.copy_directory:
        lodsb
        test    al, al
        jz      .append
        stosb
        jmp     .copy_directory
.append:
        mov     rsi, r13
        xor     eax, eax
.name_length:
        cmp     byte [rsi + rax], 0
        je      .check_length
        inc     eax
        jmp     .name_length
.check_length:
        cmp     byte [rdi - 1], '/'
        setne   dl
        movzx   edx, dl
        add     rax, rdx
        lea     rax, [rdi + rax + 1]    ; include the terminator
        lea     rdx, [target + PATH_BYTES]
        cmp     rax, rdx
        ja      .too_long
        cmp     byte [rdi - 1], '/'
        je      .copy_name
        mov     al, '/'
        stosb
.copy_name:
        lodsb
        stosb
        test    al, al
        jnz     .copy_name
        mov     rax, r12
        pop     r13
        pop     r12
        ret
.too_long:
        lea     rax, [entry_name]
        cmp     r13, rax
        jne     .alias
        lea     rax, [text_long_path]
        mov     [message], rax
.done:
        xor     eax, eax
        pop     r13
        pop     r12
        ret

; A prompt accepts an absolute path or a name relative to this folder.
prompt_path:
        lea     rdi, [destination]
        lea     rsi, [directory]
        cmp     dword [prompt_length], 2
        jb      .unqualified
        cmp     byte [prompt_line + 1], ':'
        je      .input
.unqualified:
        cmp     byte [prompt_line], '/'
        jne     .parent
        lea     rsi, [prompt_line]
        call    volume_root_offset
        lea     rsi, [directory]
        cmp     eax, 4
        jae     .input
        cmp     byte [rsi + 1], ':'
        jne     .input
        movsw
        jmp     .input
.parent:
        lodsb
        test    al, al
        jz      .separator
        stosb
        jmp     .parent
.separator:
        cmp     byte [rdi - 1], '/'
        je      .input
        mov     al, '/'
        stosb
.input:
        mov     ecx, [prompt_length]
        test    ecx, ecx
        jz      .invalid
        lea     rax, [rdi + rcx]
        lea     rsi, [destination + PATH_BYTES]
        cmp     rax, rsi
        jae     .invalid
        lea     rsi, [prompt_line]
        inc     ecx
        rep     movsb
        clc
        ret
.invalid:
        stc
        ret

; EAX = requested byte offset. Reopen on page visits and keep the
; descriptor open across both seeks and the read.
load_preview:
        push    r12
        push    r13
        mov     r13d, eax
        mov     dword [preview_count], 0
        mov     dword [preview_last], 0
        lea     rax, [text_read_error]
        mov     [message], rax
        lea     rdi, [target]
        call    open_utf8
        test    rax, rax
        js      .done
        mov     r12d, eax
        mov     edi, r12d
        xor     esi, esi
        mov     edx, SEEK_END
        mov     eax, SYS_SEEK
        syscall
        test    rax, rax
        js      .close
        jz      .empty
        dec     eax
        xor     edx, edx
        mov     ecx, PREVIEW_BYTES
        div     ecx
        imul    eax, PREVIEW_BYTES
        mov     [preview_last], eax
        cmp     r13d, eax
        cmova   r13d, eax
        mov     [preview_offset], r13d
        mov     esi, r13d
        mov     edi, r12d
        mov     edx, SEEK_SET
        mov     eax, SYS_SEEK
        syscall
        test    rax, rax
        js      .close
        mov     edi, r12d
        lea     rsi, [preview]
        mov     edx, PREVIEW_BYTES
        mov     eax, SYS_READ
        syscall
        test    rax, rax
        js      .close
        mov     [preview_count], eax
        mov     qword [message], 0
        jmp     .close
.empty:
        mov     dword [preview_offset], 0
        mov     qword [message], 0
.close:
        mov     eax, SYS_CLOSE
        mov     edi, r12d
        syscall
.done:
        pop     r13
        pop     r12
        ret

; Paint the complete private client buffer, then submit it via SYS_BLIT.
paint:
        push    r12
        push    r13
        lea     rdi, [frame]
        mov     eax, COLOR_BACK
        mov     ecx, CLIENT_W * CLIENT_H
        rep     stosd
        cmp     byte [file_info_open], 0
        je      .check_association
        call    paint_file_info
        jmp     .blit
.check_association:
        cmp     byte [prompt_mode], 0
        jne     .main_view
        cmp     byte [assoc_choosing], 0
        je      .main_view
        call    paint_association
        jmp     .blit
.main_view:
        mov     edi, 12
        mov     esi, 8
        mov     edx, COLOR_TITLE
        lea     rcx, [directory]
        cmp     byte [show_preview], 0
        je      .heading
        lea     rcx, [target]
.heading:
        call    draw_text
        cmp     dword [od_running],0
        je      .check_prompt
        dialog_call od_paint_job
        jmp     .blit
.check_prompt:
        cmp     byte [prompt_mode], 0
        jne     .prompt
        cmp     byte [show_preview], 0
        jne     .preview
        cmp     dword [physical_volumes], 1
        jbe     .current_label
        lea     rsi, [volume_label_template]
        lea     rdi, [volume_labels]
        mov     ecx, volume_label_template.end - volume_label_template
        rep     movsb
        lea     r9, [volume_labels]
        xor     eax, eax
.volume_labels:
        bt      [physical_volumes], eax
        jc      .label_next
        lea     ecx, [rax + rax*4]
        mov     word [r9 + rcx + 8], '  '
.label_next:
        inc     eax
        cmp     eax, DISK_MAX_VOLUMES
        jb      .volume_labels
        lea     rcx, [volume_labels]
        mov     edi, 12
        mov     esi, VOLUME_TOP
        mov     edx, COLOR_MUTED
        call    draw_text
.current_label:
        cmp     byte [current_volume_label],0
        je      .list
        mov     edi,260
        test    dword [physical_volumes],0x30
        jz      .label_position
        mov     edi,316
.label_position:
        mov     esi,VOLUME_TOP
        mov     edx,COLOR_MUTED
        lea     rcx,[current_volume_label]
        call    draw_text
.list:
        xor     r12d, r12d
.row:
        cmp     r12d, [entry_count]
        jae     .directory_footer
        imul    r13d, r12d, ROW_PITCH
        add     r13d, LIST_TOP
        cmp     r12d, [selected]
        jne     .label
        mov     eax, r13d
        imul    eax, STRIDE
        lea     rdi, [frame]
        add     rdi, rax
        mov     eax, COLOR_SELECT
        mov     ecx, CLIENT_W * ROW_H
        rep     stosd
.label:
        mov     eax, r12d
        imul    eax, DIRENT_SIZE
        lea     rsi, [entries]
        add     rsi, rax
        lea     rcx, [text_file]
        test    byte [rsi], DIR_ATTR
        jz      .type
        lea     rcx, [text_dir]
.type:
        push    rcx
        lea     rax, [rsi + UTF8_DIRENT_NAME]
        cmp     byte [rax], 0
        jne     .name_ready
        add     rsi, 16
        call    format_name
        lea     rax, [entry_name]
.name_ready:
        pop     rcx
        push    rax
        mov     edi, 12
        lea     esi, [r13d + 1]
        mov     edx, COLOR_MUTED
        call    draw_text
        mov     edi, 76
        lea     esi, [r13d + 1]
        imul    ecx,[page_number],PAGE_ROWS
        add     ecx,r12d
        cmp     dword [od_marked],0
        je      .mark_color
        lea     rax,[od_marks]
        cmp     byte [rax+rcx],0
.mark_color:
        mov     edx,COLOR_TEXT
        mov     eax,0xff6060
        cmovne  edx,eax
        pop     rcx
        call    draw_text
        inc     r12d
        jmp     .row
.directory_footer:
        mov     edi, 12
        mov     esi, 281
        mov     edx, COLOR_MUTED
        lea     rcx, [text_file_keys]
        cmp     dword [temporary_volumes], 0
        jne     .with_volume_keys
        cmp     dword [image_volumes], 0
        jne     .with_volume_keys
        cmp     dword [physical_volumes], 1
        jbe     .file_keys
.with_volume_keys:
        lea     rcx, [text_volume_keys]
.file_keys:
        cmp     qword [picker_pid], 0
        lea     rax, [text_picker_keys]
        cmovne  rcx, rax
        lea     rax, [text_standalone_keys]
        cmovs   rcx, rax
        cmp     byte [folder_picker], 0
        lea     rax, [text_folder_keys]
        cmovne  rcx, rax
        cmp     byte [save_picker], 0
        lea     rax, [text_save_keys]
        cmovne  rcx, rax
        call    draw_text
        lea     rcx, [text_browse_keys]
        cmp     qword [picker_pid],0
        lea     rax,[text_dialog_browse_keys]
        cmovne  rcx,rax
        cmp     dword [entry_count], 0
        jne     .footer
        cmp     qword [message], 0
        jne     .footer
        lea     rax, [text_empty_dir]
        mov     [message], rax
        jmp     .footer
.preview:
        xor     r12d, r12d
        mov     r13d, 36
.preview_row:
        cmp     r12d, [preview_count]
        jae     .preview_footer
        mov     edi, r12d
        call    format_preview_line
        mov     edi, 12
        mov     esi, r13d
        mov     edx, COLOR_TEXT
        lea     rcx, [preview_line]
        call    draw_text
        add     r12d, 16
        add     r13d, 21
        jmp     .preview_row
.preview_footer:
        lea     rcx, [text_preview_keys]
        cmp     dword [preview_count], 0
        je      .preview_empty
        call    format_preview_position
        lea     rcx, [preview_position]
        mov     [message], rcx
        lea     rcx, [text_preview_keys]
        jmp     .footer
.preview_empty:
        cmp     qword [message], 0
        jne     .footer
        lea     rax, [text_empty_file]
        mov     [message], rax
.footer:
        mov     edi, 12
        mov     esi, 298
        mov     edx, COLOR_MUTED
        call    draw_text
        mov     rcx, [message]
        test    rcx, rcx
        jnz     .status_line
        cmp     byte [show_preview],0
        jne     .blit
        lea     rcx,[text_menu_keys]
.status_line:
        mov     edi, 12
        mov     esi, 263
        mov     edx, COLOR_TITLE
        call    draw_text
        jmp     .blit
.prompt:
        cmp     byte [prompt_mode],EDIT_PASTE
        jne     .edit_prompt
        dialog_call od_paint_paste
        jmp     .blit
.edit_prompt:
        cmp     byte [batch_mode],0
        je      .single_title
        dialog_call od_preview
        movzx   edi,byte [prompt_mode]
        dialog_call od_prompt
        mov     rcx,rax
        jmp     .prompt_title
.single_title:
        movzx   eax, byte [prompt_mode]
        lea     rcx, [text_prompts]
        mov     rcx, [rcx + rax*8 - 8]
        cmp     eax, EDIT_DELETE
        jne     .prompt_title
        lea     rax, [text_delete_tree]
        cmp     byte [delete_tree], 0
        cmovne  rcx, rax
.prompt_title:
        mov     edi, 12
        mov     esi, 44
        mov     edx, COLOR_TITLE
        call    draw_text
        lea     rdi,[frame]
        xor     esi,esi
        cmp     byte [prompt_mode],EDIT_SAVE_REPLACE
        sete    sil
        cmp     byte [prompt_mode],EDIT_DELETE
        jne     .draw_editor
        mov     esi,1
.draw_editor:
        dialog_call od_paint_edit
.blit:
        cmp     dword [od_menu],0
        je      .present
        lea     rdi,[frame]
        dialog_call od_paint
.present:
        mov     eax, SYS_BLIT
        lea     rdi, [frame]
        mov     esi, CLIENT_X
        mov     edx, CLIENT_Y
        mov     r10d, CLIENT_W
        mov     r8d, CLIENT_H
        syscall
        pop     r13
        pop     r12
        ret

format_preview_position:
        lea     rsi, [text_offset]
        lea     rdi, [preview_position]
        mov     ecx, text_offset_end - text_offset
        rep     movsb
        lea     rsi, [hex_digits]
        mov     edx, [preview_offset]
        mov     ecx, 8
.digit:
        rol     edx, 4
        mov     eax, edx
        and     eax, 0x0F
        mov     al, [rsi + rax]
        stosb
        loop    .digit
        mov     byte [rdi], 0
        ret

; Format up to 16 bytes as hex pairs and printable ASCII. edi = offset.
format_preview_line:
        mov     r8d, edi
        lea     rdi, [preview_line]
        mov     al, ' '
        mov     ecx, 66
        rep     stosb
        mov     byte [rdi], 0
        lea     rdi, [preview_line]
        lea     rsi, [preview]
        add     rsi, r8
        lea     r10, [hex_digits]
        lea     r9, [preview_line + 50]
        mov     ecx, 16
.byte:
        cmp     r8d, [preview_count]
        jae     .done
        movzx   eax, byte [rsi]
        inc     rsi
        mov     edx, eax
        shr     eax, 4
        mov     al, [r10 + rax]
        stosb
        mov     eax, edx
        and     eax, 0x0F
        mov     al, [r10 + rax]
        stosb
        inc     rdi
        cmp     edx, 0x20
        jb      .dot
        cmp     edx, 0x7E
        jbe     .ascii
.dot:
        mov     dl, '.'
.ascii:
        mov     [r9], dl
        inc     r9
        inc     r8d
        loop    .byte
.done:
        ret

include '../common/file-association.inc'
include '../common/file-association-config.inc'
include '../common/fileio.inc'
; Copy one bounded, tab-terminated field; do not read past argument NUL.
picker_option:
        lodsb
        cmp     al,9
        je      .done
        cmp     al,32
        jb      .invalid
        dec     ecx
        jz      .invalid
        stosb
        jmp     picker_option
.done:
        mov     byte [rdi],0
        clc
        ret
.invalid:
        stc
        ret

include '../common/picker-filter.inc'
INI_LONG_VALUES = ASSOC_PATH_BYTES
include '../common/ini-edit.inc'
include '../common/decimal.inc'
include '../common/open-dialog.inc'
include 'association-catalog.inc'
include 'association-dialog.inc'
include 'file-info-dialog.inc'
folder_title db 'Choose folder'
.end:
text_folder_keys db 'ENTER Open folder    F4 Choose this folder    F6 Change volume    ESC Cancel',0
opendial_path db '/sys/file managers/opendial'
opendial_path_len = $-opendial_path
text_standalone_keys db 'ENTER Open folder or preview file    F6 Change volume    ESC Close',0
picker_title      db 'Open file'
.end:
save_title        db 'Save file'
.end:
text_save_keys    db 'Tab/F4 Name  ENTER Open folder or choose file  F6 Volume  ESC Cancel', 0
text_save_invalid db 'Enter a valid filename in the current folder.', 0
text_save_unavailable db 'This path cannot be used for saving.', 0
text_save_name    db 'Save as a new file in this folder    Tab Browse', 0
text_save_replace db 'Replace the existing file?', 0
save_forbidden_chars db '/', 92, ':*?"<>|'
.end:
text_picker_keys  db 'F3 Preview    F6 Change volume    ENTER Choose file    ESC Cancel', 0
text_picker_busy  db 'The application is busy. Press Enter to retry.', 0
text_picker_long  db 'This file picker accepts paths up to 127 bytes.', 0
text_dir          db '[DIR]', 0
text_file         db '[FILE]', 0
text_read_error   db 'Could not read this path.', 0
text_long_path    db 'Path is too long.', 0
text_empty_dir    db 'Empty folder.', 0
text_empty_file   db 'Empty file.', 0
text_menu_keys    db 'Alt+F1 Disks      Alt+F2 Sort       Alt+F3 Filter     Ins Mark   Ctrl+A All',0
text_dialog_browse_keys db 'Ctrl+R Refresh   Backspace Parent   Home/End First/Last   PgUp/PgDn Page',0
text_browse_keys  db 'Ctrl+C Copy   Ctrl+X Cut   Ctrl+V Paste   Ctrl+R Refresh   BS Parent', 0
text_preview_keys db 'LEFT/RIGHT or PGUP/PGDN Page   HOME/END   BACKSPACE Folder   ESC Exit', 0
text_offset       db 'Offset 0x'
text_offset_end:
text_file_keys    db 'F2 Rename  F3 Preview  F4 New  F5 Copy  F7 Folder  F8 Open With  F9 Run  DEL', 0
volume_label_template db 'Volumes 0:   1:   2:   3:   4:   5:', 0
.end:
text_volume_keys  db 'F2 Move  F3 View  F4 New  F5 Copy  F6 Vol  F7 Dir  F8 Open With  F9 Run  DEL', 0
text_operation_error db 'Operation failed. Check the path, permissions, or disk space.', 0
text_new_name     db 'New file path', 0
text_new_folder   db 'New folder path', 0
text_move_to      db 'Move or rename to', 0
text_copy_to      db 'Copy to', 0
text_delete       db 'Delete the selected file?', 0
text_delete_tree  db 'Delete the selected folder and all its contents?', 0
text_run_args     db 'Program arguments (optional)', 0
text_contents     db 'File contents (one line)', 0
text_prompts:
        dq text_new_name, text_new_folder, text_move_to, text_copy_to
        dq text_delete, text_run_args, text_contents, text_program_path
        dq text_save_name, text_save_replace
hex_digits        db '0123456789ABCDEF'

TEXT_UNICODE_UTF8 = 1
include '../common/text.inc'
