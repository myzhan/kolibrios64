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
SYS_READ_KEY = 2
SYS_POLL = 3
SYS_OPEN = 4
SYS_READ = 5
SYS_CLOSE = 6
SYS_SEEK = 7
SYS_STAT = 8
SYS_PROCESS = 10
SYS_MUTATE = 11
include '../common/volumes.inc'
include '../common/dirent.inc'
include '../common/file-info.inc'
include '../common/disk.inc'
include '../common/tmpdisk.inc'
include '../common/virtdisk.inc'
include '../common/pipe.inc'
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
POLL_CLIENT = 0x434C4E54
POLL_PRESS = 0x100
include '../common/pointer-config.inc'
DOUBLE_CLICK_SLOP = 4

CLIENT_X = 192
CLIENT_Y = 224
CLIENT_W = 640
CLIENT_H = 320
STRIDE = CLIENT_W * 4
PAGE_ROWS = 11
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

include '../common/file-association-state.inc'
virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
entries         rb (PAGE_ROWS + 1) * DIRENT_SIZE
directory       rb PATH_BYTES
target          rb PATH_BYTES
destination     rb PATH_BYTES
prompt_line     rb PATH_BYTES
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
media_generation rq 1
volume_labels   rb volume_label_template.end - volume_label_template
temporary_volumes rd 1
image_volumes rd 1
selected        rd 1
entry_count     rd 1
preview_count   rd 1
preview_offset  rd 1
preview_last    rd 1
more_pages      rb 1
show_preview    rb 1
delete_tree     rb 1
prompt_mode     rb 1
file_info_open  rb 1
file_info       rb FILE_INFO_SIZE
file_info_line  rb 24
prompt_length   rd 1
picker_pid      rq 1
folder_picker   db 1
picker_pipe     db 1
startup_chooser db 1
association_storage
assoc_choosing  db 1
assoc_remember  db 1
assoc_selected  rd 1
assoc_message   rq 1
end virtual

start:
        cld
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
        sub     ecx, '0'
        cmp     ecx, 9
        ja      .exit
        imul    rax, 10
        jo      .exit
        add     rax, rcx
        jo      .exit
        inc     rsi
        jmp     .pid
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
        cmp     byte [folder_picker], 0
        je      .set_title
        lea     rsi, [folder_title]
        mov     edx, folder_title.end-folder_title
.set_title:
        mov     eax, SYS_SYSTEM
        syscall
        jmp     .load_initial
.normal:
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
        mov     eax, SYS_STAT
        syscall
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
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, edx
        jz      .park
        test    edx, 0x80               ; release
        jnz     .key
        cmp     byte [prompt_mode], 0
        jne     .prompt_key
        cmp     byte [assoc_choosing], 0
        jne     .association_key
        cmp     byte [file_info_open], 0
        jne     .info_key
        mov     dword [last_click_row], -1
        cmp     edx, 0x01               ; Esc
        je      .exit
        cmp     edx, 0x0E               ; Backspace
        je      .back
        cmp     byte [show_preview], 0
        jne     .preview_key
        cmp     edx, 0x148
        je      .up
        cmp     edx, 0x150
        je      .down
        cmp     edx, 0x14B
        je      .previous
        cmp     edx, 0x14D
        je      .next
        cmp     byte [folder_picker], 0
        je      .file_commands
        cmp     edx, 0x3e               ; F4 chooses the displayed folder
        jne     .file_commands
        lea     rdx, [directory]
        mov     rsi, [picker_pid]
        call    send_picker_path
        jmp     .paint
.file_commands:
        cmp     edx, 0x3d               ; F3 forces byte preview, including associated models
        je      .preview_selection
        cmp     edx, 0x40               ; F6
        je      .volume
        cmp     edx, 0x1c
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
        mov     eax, SYS_POLL
        mov     edi, POLL_CLIENT
        syscall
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
        jne     .key
        cmp     byte [assoc_choosing], 0
        jne     .association_click
        cmp     byte [file_info_open], 0
        jne     .key
        cmp     byte [show_preview], 0
        jne     .key
        mov     ecx, eax                ; packed client position
        shr     eax, 16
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
        je      .key
        dec     dword [selected]
        jmp     .paint
.down:
        mov     eax, [selected]
        inc     eax
        cmp     eax, [entry_count]
        jae     .key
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
        mov     byte [rdi], 0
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
        mov     dword [last_click_row], -1
        mov     dword [page_number], 0
        jmp     .reload
.association_click:
        call    association_click
        jmp     .paint
.new_file:
        mov     ebx, EDIT_NAME
        jmp     .start_prompt
.new_folder:
        mov     ebx, EDIT_FOLDER
        jmp     .start_prompt
.selected_action:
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
        mov     dword [prompt_length], 0
        mov     byte [prompt_line], 0
        jmp     .paint
.prompt_key:
        cmp     edx, 0x01
        je      .cancel_prompt
        cmp     edx, 0x1c
        je      .submit
        lea     r8, [prompt_line]
        mov     ecx, [prompt_length]
        cmp     edx, 0x0e
        je      .erase_char
        cmp     byte [prompt_mode], EDIT_DELETE
        je      .key
        cmp     ecx, PATH_BYTES - 1
        jae     .key
        cmp     al, ' '
        jb      .key
        cmp     al, '~'
        ja      .key
        mov     byte [r8 + rcx], al
        inc     ecx
        jmp     .edited
.erase_char:
        test    ecx, ecx
        jz      .key
        dec     ecx
.edited:
        mov     byte [r8 + rcx], 0
        mov     [prompt_length], ecx
        jmp     .paint
.cancel_prompt:
        mov     byte [prompt_mode], 0
        jmp     .paint
.submit:
        movzx   ebx, byte [prompt_mode]
        mov     byte [prompt_mode], 0
        cmp     ebx, EDIT_DELETE
        je      .delete
        cmp     ebx, EDIT_RUN
        je      .run
        cmp     ebx, EDIT_CONTENTS
        je      .create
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
        lea     rsi, [target]
        lea     rdx, [destination]
        mov     edi, ebx               ; EDIT_MOVE/COPY are MUT_MOVE/COPY
        jmp     .mutate
.contents:
        mov     ebx, EDIT_CONTENTS
        jmp     .start_prompt
.delete:
        mov     edi, MUT_DELETE
        mov     eax, MUT_DELETE_TREE
        cmp     byte [delete_tree], 0
        cmovne  edi, eax
        lea     rsi, [target]
        jmp     .mutate
.create:
        mov     edi, MUT_CREATE
        lea     rsi, [destination]
        lea     rdx, [prompt_line]
        mov     r10d, [prompt_length]
.mutate:
        mov     eax, SYS_MUTATE
        bts     rdi, MUTATE_CHECK_MEDIA_BIT
        mov     r8, [media_generation]
        syscall
        test    rax, rax
        jnz     .operation_failed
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

; Pull one bounded page, with one extra entry to detect a subsequent page.
load_directory:
        push    r12
        push    r13
        call    query_virtual_volumes
        mov     qword [message], 0
        mov     dword [selected], 0
        mov     dword [entry_count], 0
        mov     byte [more_pages], 0
        lea     rdi, [directory]
        xor     esi, esi
        mov     eax, SYS_OPEN
        syscall
        test    rax, rax
        js      .failed
        mov     r12d, eax
        mov     r13d, [page_number]
.skip:
        mov     r10d, PAGE_ROWS * DIRENT_SIZE
        test    r13d, r13d
        jz      .read
        call    read_entries
        cmp     rax, PAGE_ROWS * DIRENT_SIZE
        jne     .close_with_error
        dec     r13d
        jmp     .skip
.read:
        add     r10d, DIRENT_SIZE
        call    read_entries
        test    rax, rax
        js      .close_with_error
        shr     eax, 10
        cmp     eax, PAGE_ROWS
        jbe     .count
        mov     byte [more_pages], 1
        mov     eax, PAGE_ROWS
.count:
        mov     [entry_count], eax
.close:
        mov     edi, r12d
        mov     eax, SYS_CLOSE
        syscall
        pop     r13
        pop     r12
        ret
.close_with_error:
        lea     rax, [text_read_error]
        mov     [message], rax
        jmp     .close
.failed:
        lea     rax, [text_read_error]
        mov     [message], rax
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
        mov     edi, SYSTEM_READDIR_UTF8_LONG
        mov     esi, r12d
        lea     rdx, [entries]
        mov     eax, SYS_SYSTEM
        syscall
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
        mov     dword [page_number], 0
        jmp     load_directory
.file:
        mov     rsi, [picker_pid]
        test    rsi, rsi
        jz      .associate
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
        xor     esi, esi
        mov     eax, SYS_OPEN
        syscall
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
        cmp     byte [prompt_mode], 0
        jne     .prompt
        cmp     byte [show_preview], 0
        jne     .preview
        cmp     dword [physical_volumes], 1
        jbe     .list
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
        mov     edx, COLOR_TEXT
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
        cmp     byte [folder_picker], 0
        lea     rax, [text_folder_keys]
        cmovne  rcx, rax
        call    draw_text
        lea     rcx, [text_browse_keys]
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
        jz      .blit
        mov     edi, 12
        mov     esi, 263
        mov     edx, COLOR_TITLE
        call    draw_text
        jmp     .blit
.prompt:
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
        lea     rcx, [prompt_line]
        mov     eax, [prompt_length]
        sub     eax, 74
        jbe     .prompt_value
        add     rcx, rax
.prompt_value:
        mov     edi, 12
        mov     esi, 68
        mov     edx, COLOR_TEXT
        call    draw_text
        mov     edi, 12
        mov     esi, 298
        mov     edx, COLOR_MUTED
        lea     rcx, [text_prompt_keys]
        call    draw_text
.blit:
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
include '../common/ini-edit.inc'
include 'association-dialog.inc'
include 'file-info-dialog.inc'
folder_title db 'Choose folder'
.end:
text_folder_keys db 'ENTER Open folder    F4 Choose this folder    F6 Change volume    ESC Cancel',0
picker_title      db 'Open file'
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
text_browse_keys  db 'UP/DOWN Select   LEFT/RIGHT Page   ENTER Open   BACKSPACE Parent   F10 Info', 0
text_preview_keys db 'LEFT/RIGHT or PGUP/PGDN Page   HOME/END   BACKSPACE Folder   ESC Exit', 0
text_offset       db 'Offset 0x'
text_offset_end:
text_file_keys    db 'F2 Rename  F3 Preview  F4 New  F5 Copy  F7 Folder  F8 Open With  F9 Run  DEL', 0
volume_label_template db 'Volumes 0:   1:   2:   3:', 0
.end:
text_volume_keys  db 'F2 Move  F3 View  F4 New  F5 Copy  F6 Vol  F7 Dir  F8 Open With  F9 Run  DEL', 0
text_prompt_keys  db 'ENTER Confirm   ESC Cancel', 0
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
hex_digits        db '0123456789ABCDEF'

TEXT_CYRILLIC_UTF8 = 1
include '../common/text.inc'
