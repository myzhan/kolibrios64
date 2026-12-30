; RDsave 1.44, native floppy and FAT32 image export with the original button positions.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 400
WINDOW_CLIENT_HEIGHT = 112
include '../common/window.inc'
include '../common/system.inc'
include '../common/disk.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/volumes.inc'
INI_BYTES = 16384
SYS_MUTATE = 11
STREAM_BEGIN = 6
STREAM_APPEND = 7
STREAM_COMMIT = 8
STREAM_ABORT = 9
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
buffer rb RAMDISK_READ_MAX
path rb 128
status rq 1
size_bytes rq 1
generation rq 1
media_generation rq 1
offset rq 1
volumes rd 1
path_len rd 1
editing rb 1
replace_text rb 1
busy rb 1
hidden rb 1
ini rb INI_BYTES
end virtual

start:
        cld
        ; END/light passes a single h for noninteractive autosave. Do
        ; not treat arbitrary filenames starting with h as that switch.
        movzx   eax, word [rdi]
        or      al, 0x20
        cmp     eax, 'h'
        jne     .interactive
        mov     byte [hidden], 1
        mov     edi, SYSTEM_WINDOW_VISIBLE
        xor     esi, esi
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        jnz     .write_failed
        call    query
        jmp     .settings
.interactive:
        push    rdi
        set_native_caption caption
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 200 or (200 shl 16)
        xor     r10d, r10d
        syscall
        pop     rsi
        test    rax, rax
        jnz     quit
        push    rsi
        call    query
        pop     rsi
        cmp     byte [rsi], 0
        jne     .argument
.settings:
        ; Respect the original [RDSave] path, including subdirectories.
        ; A broken configuration must not silently choose a different
        ; output file for a hidden save.
        call    load_settings
        test    eax, eax
        jnz     .configured
        lea     rsi, [default_path]
        lea     rdi, [path]
        mov     ecx, 127
        call    copy_bounded_text
        mov     [path_len], eax
        mov     ecx, [volumes]
        test    ecx, ecx
        jz      .draw
        bsf     eax, ecx
        add     al, '0'
        mov     [path], al
.configured:
        cmp     byte [hidden], 0
        je      .draw
        cmp     byte [path], 0
        je      .invalid_path
        jmp     .save
.argument:
        lea     rdi, [path]
        mov     ecx, 127
        call    copy_bounded_text
        mov     [path_len], eax
        ; A truncated argument may refer to an unrelated existing file.
        cmp     byte [rsi+rax], 0
        je      .save
        mov     byte [path], 0
        mov     dword [path_len], 0
        lea     rbp, [bad_path]
        jmp     .message
.draw:
        cmp     byte [hidden], 0
        jne     .background
        call    paint
.wait:
        cmp     byte [hidden], 0
        jne     .copy
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        cmp     byte [busy], 0
        je      .sleep
        xor     esi, esi
.sleep:
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jnz     .pointer
.copy:
        cmp     byte [busy], 0
        je      .wait
        mov     r10, [size_bytes]
        sub     r10, [offset]
        jz      .commit
        mov     eax, RAMDISK_READ_MAX
        cmp     r10, rax
        cmova   r10, rax
        mov     r8, [generation]
        mov     rdx, [offset]
        lea     rsi, [buffer]
        mov     edi, SYSTEM_RAMDISK_READ
        mov     eax, SYS_SYSTEM
        syscall
        cmp     rax, -12
        je      .changed
        test    rax, rax
        jle     .failed
        mov     rbx, rax
        mov     rdx, rax
        lea     rsi, [buffer]
        mov     edi, STREAM_APPEND
        mov     eax, SYS_MUTATE
        syscall
        test    rax, rax
        jnz     .failed
        add     [offset], rbx
        test    dword [offset], 0xfffff
        jz      .draw
        jmp     .wait
.pointer:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .copy
        movzx   ebx, ax
        shr     eax, 16
        cmp     eax, 68
        jb      .path_row
        cmp     eax, 88
        ja      .copy
        cmp     ebx, 125
        jb      .copy
        cmp     ebx, 195
        jbe     .save
        cmp     ebx, 198
        jb      .copy
        cmp     ebx, 268
        jbe     quit
        jmp     .copy
.path_row:
        cmp     eax, 30
        jb      .copy
        cmp     eax, 52
        ja      .copy
        cmp     ebx, 12
        jb      .copy
        cmp     ebx, 375
        ja      .copy
.edit:
        cmp     byte [busy], 0
        jne     .copy
        mov     byte [editing], 1
        mov     byte [replace_text], 1
        jmp     .draw
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .copy
        cmp     dl, 1
        je      quit
        cmp     byte [busy], 0
        jne     .copy
        cmp     al, 13
        je      .save
        cmp     al, 9
        je      .edit
        cmp     byte [editing], 0
        je      .wait
        cmp     al, 8
        je      .back
        cmp     al, 32
        jb      .wait
        cmp     al, 126
        ja      .wait
        mov     ecx, [path_len]
        cmp     byte [replace_text], 0
        je      .insert
        xor     ecx, ecx
.insert:
        cmp     ecx, 127
        jae     .wait
        lea     rdx, [path]
        mov     [rdx+rcx], al
        inc     ecx
        jmp     .length
.back:
        mov     ecx, [path_len]
        test    ecx, ecx
        jz      .wait
        dec     ecx
        cmp     byte [replace_text], 0
        je      .length
        xor     ecx, ecx
.length:
        mov     byte [replace_text], 0
        mov     [path_len], ecx
        lea     rdx, [path]
        mov     byte [rdx+rcx], 0
        jmp     .draw
.save:
        cmp     byte [busy], 0
        jne     .copy
        mov     byte [editing], 0
        call    query
        ; Only exact /fd/1 and /fd/2 paths select destructive raw output.
        mov     eax, dword [path]
        or      eax, 0x00202000
        cmp     eax, '/fd/'
        jne     .file
        lea     rbp, [bad_path]
        cmp     byte [hidden], 0
        jne     .message                ; never implicitly overwrite a floppy
        cmp     dword [path_len], 5
        jne     .message
        movzx   esi, byte [path+4]
        sub     esi, '1'
        cmp     esi, 1
        ja      .message
        inc     esi
        mov     edi, SYSTEM_RAMDISK_FLOPPY
        mov     eax, SYS_SYSTEM
        syscall
        lea     rbp, [saved]
        test    rax, rax
        jz      .message
        lea     rbp, [floppy_error]
        jmp     .message
.file:
        cmp     dword [volumes], 0
        je      .draw
        lea     rbp, [bad_path]
        cmp     byte [path], '/'
        je      .resolve
        cmp     word [path+1], ':/'
        jne     .message
        cmp     byte [path+3], 0
        je      .message
.resolve:
        lea     rsi, [path]
        mov     edi, VOLUMES_PATH
        mov     eax, SYS_VOLUMES
        syscall
        cmp     eax, DISK_MAX_VOLUMES
        jae     .message
        bt      [volumes], eax
        jnc     .message
        lea     rsi, [path]
        xor     edx, edx
        mov     edi, STREAM_BEGIN
        bts     rdi, MUTATE_CHECK_MEDIA_BIT
        mov     r8, [media_generation]
        mov     eax, SYS_MUTATE
        syscall
        test    rax, rax
        jnz     .failed
        mov     byte [busy], 1
        mov     qword [offset], 0
        lea     rbp, [saving]
        jmp     .message
.commit:
        mov     edi, STREAM_COMMIT
        mov     eax, SYS_MUTATE
        syscall
        test    rax, rax
        jnz     .failed
        mov     byte [busy], 0
        lea     rbp, [saved]
        jmp     .message
.changed:
        lea     rbp, [modified]
        jmp     .abort
.failed:
        lea     rbp, [write_error]
.abort:
        cmp     byte [busy], 0
        je      .message
        mov     edi, STREAM_ABORT
        mov     eax, SYS_MUTATE
        syscall
        mov     byte [busy], 0
.message:
        mov     [status], rbp
        jmp     .draw
.background:
        cmp     byte [busy], 0
        jne     .copy
        mov     rax, [status]
        lea     rcx, [saved]
        xor     edi, edi
        cmp     rax, rcx
        je      .return
        lea     rcx, [no_image]
        inc     edi
        cmp     rax, rcx
        je      .return
        lea     rcx, [no_target]
        inc     edi
        cmp     rax, rcx
        je      .return
        lea     rcx, [bad_path]
        cmp     rax, rcx
        je      .invalid_path
        lea     rcx, [modified]
        cmp     rax, rcx
        jne     .write_failed
        mov     edi, 5
        jmp     .return
.invalid_path:
        mov     edi, 3
        jmp     .return
.write_failed:
        mov     edi, 4
.return:
        mov     eax, SYS_EXIT
        syscall
        ud2

load_settings:
        lea     rdi, [app_ini]
        call    .read
        cmp     rax, -3
        jne     .loaded
        lea     rdi, [legacy_ini]
        call    .read
        cmp     rax, -3
        je      .default
.loaded:
        test    rax, rax
        js      .bad
        mov     ecx, eax
        lea     rdi, [ini]
        lea     rsi, [rd_section]
        lea     rdx, [path_key]
        call    ini_value
        jc      .default
        test    ecx, ecx
        jz      .default
        cmp     ecx, 127
        ja      .bad
        mov     rdi, rsi
        mov     edx, ecx
        xor     eax, eax
        repne scasb
        je      .bad
        mov     [path_len], edx
        mov     ecx, edx
        lea     rdi, [path]
        rep movsb
        mov     byte [rdi], 0
        mov     eax, 1
        ret
.bad:
        lea     rax, [bad_path]
        mov     [status], rax
        mov     eax, -1
        ret
.default:
        xor     eax, eax
        ret
.read:
        lea     rsi, [ini]
        mov     edx, INI_BYTES
        jmp     load_bounded

query:
        mov     edi, VOLUMES_SNAPSHOT
        mov     eax, SYS_VOLUMES
        syscall
        mov     [media_generation], r9
        mov     dword [volumes], 0
        xor     esi, esi
        mov     edi, SYSTEM_RAMDISK_READ
        mov     eax, SYS_SYSTEM
        syscall
        lea     rcx, [no_image]
        test    rax, rax
        js      .message
        mov     [size_bytes], rax
        mov     [generation], rdx
        mov     [volumes], r8d
        lea     rcx, [no_target]
        test    r8d, r8d
        jz      .message
        xor     ecx, ecx
.message:
        mov     [status], rcx
        ret

paint:
        canvas_box 0, 0, CLIENT_W, CLIENT_H, 0xd4d0c8
        canvas_text 12, 4, 0x222222, label_path
        canvas_box 12, 30, 280, 20, 0xffffff
        canvas_box 300, 30, 75, 20, 0xbfbfbf
        canvas_text 314, 33, 0x141414, select_label
        canvas_box 125, 68, 70, 20, 0xbfbfbf
        canvas_box 198, 68, 70, 20, 0xbfbfbf
        canvas_text 142, 71, 0x141414, save_label
        canvas_text 211, 71, 0x141414, cancel_label
        xor     eax, eax
        mov     ecx, [path_len]
        sub     ecx, 33
        cmovs   ecx, eax
        lea     rax, [path]
        add     rcx, rax
        mov     edi, 17
        mov     esi, 32
        mov     edx, 0x141414
        call    draw_text
        mov     rcx, [status]
        test    rcx, rcx
        jz      .present
        mov     edi, 12
        mov     esi, 93
        mov     edx, 0x141414
        call    draw_text
        cmp     byte [busy], 0
        je      .present
        mov     rax, [offset]
        imul    rax, CLIENT_W-24
        xor     edx, edx
        div     qword [size_bytes]
        test    eax, eax
        jz      .present
        mov     edx, eax
        mov     edi, 12
        mov     esi, 58
        mov     ecx, 0x406b94
        mov     r8d, 4
        call    fill_box
.present:
        jmp     present_canvas

quit:
        cmp     byte [busy], 0
        je      .exit
        mov     edi, STREAM_ABORT
        mov     eax, SYS_MUTATE
        syscall
.exit:
        mov     eax, SYS_EXIT
        syscall

include '../common/canvas.inc'
include '../common/fileio.inc'
include '../common/ini.inc'
app_ini db '/SYS/SETTINGS/APP.INI',0
legacy_ini db '/SETTINGS/APP.INI',0
rd_section db 'RDSave',0
path_key db 'path',0
caption db 'RDsave 1.44'
.end:
label_path db 'RAM-drive will be saved as',0
default_path db '1:/KOLIBRI.IMG',0
save_label db 'Save',0
cancel_label db 'Cancel',0
select_label db 'Select',0
saving db 'Saving in progress...',0
floppy_error db 'Check 1440 KiB image and floppy drive',0
saved db 'RAM-drive saved successfully',0
no_image db 'No firmware RAM disk loaded',0
no_target db 'No writable external FAT32 volume',0
bad_path db 'Choose an external volume and file',0
write_error db 'Unable to write image to this path',0
modified db 'RAM disk changed during save. Retry.',0
