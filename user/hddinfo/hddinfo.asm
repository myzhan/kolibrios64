; Native HDD Info. Offline dumps use the original application's word order.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/disk.inc'

BACK = 0xffffff
INK = 0x142537
MUTED = 0x445566
PANEL = 0xe6ebef
ACTIVE = 0xbacee4
IDENTIFY_BYTES = 512
SMART_BYTES = 1024
SMART_SLOTS = 30
SMART_ROW = 12
SMART_VISIBLE = 10
TAB_COUNT = 6
SYS_MUTATE = 11
STREAM_BEGIN = 6
STREAM_APPEND = 7
STREAM_COMMIT = 8
STREAM_CANCEL = 9
PATH_MAX = 4095
FIELD_CELLS = 66
LINE_EDIT_UTF8 = 1
HTTP_UNICODE_KEYS = 1
TEXT_UNICODE_UTF8 = 1
include '../common/clipboard.inc'

virtual at 0x100600000
frame       rd CLIENT_W * CLIENT_H
disk        rb DISK_INFO_SIZE
identify    rb IDENTIFY_BYTES
smart       rb SMART_BYTES
normalized  rb SMART_BYTES
candidate   rb SMART_BYTES
serial      rb DISK_SERIAL_BYTES + 1
number      rb 24
line        rb 72
path        rb PATH_MAX + 1
id_path     rb PATH_MAX + 1
smart_path  rb PATH_MAX + 1
prompt      rq 1
status      rq 1
page        rd 1
info_page   rd 1
edit_action rd 1
edit_size   rd 1
input_len   rd 1
cursor      rd 1
first_col   rd 1
field_column rd 1
control_down rb 1
select_all  rb 1
auto_pick   rb 1
picked      rb 1
message     rq 1
name_view   rb FIELD_CELLS * 4 + 1
paste_buffer rb COMMAND_PASTE_BYTES
paste_scratch rb COMMAND_PASTE_BYTES
include '../common/dialog-storage.inc'
smart_top   rd 1
smart_count rd 1
smart_slots rb SMART_SLOTS
disk_index  rd 1
disk_ok     rb 1
have_id     rb 1
have_smart  rb 1
live_id     rb 1
live_smart  rb 1
smart_action rd 1
health      rd 1
nvme_ok     rb 1
nvme_log    rb NVME_HEALTH_BYTES
assert $ <= 0x1007ef000
end virtual

start:
        cld
        set_native_caption caption
.refresh:
        call    read_disk
        jmp     .load_page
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
        cmp     dword [smart_action],0
        jne     .wait
        movzx   ebx, ax
        shr     eax, 16
        cmp     dword [edit_action], 0
        je      .tabs
        sub     eax,292
        cmp     eax,24
        jae     .wait
        cmp     ebx,558
        jb      .position
        cmp     ebx,626
        jb      .picker
        jmp     .wait
.position:
        lea     ecx,[rbx-16]
        cmp     ecx,FIELD_CELLS*8
        ja      .wait
        shr     ecx,3
        lea     rdi,[path]
        call    http_field_position
        mov     [cursor],ecx
        mov     byte [select_all],0
        jmp     .paint
.tabs:
        cmp     eax,30
        jb      .arrows
        cmp     eax,56
        jae     .control
        lea     eax,[rbx-16]
        cmp     eax,TAB_COUNT*102
        jae     .wait
        jmp     .select_tab
.arrows:
        sub     eax,4
        cmp     eax,22
        jae     .wait
        lea     eax,[rbx-526]
        cmp     eax,100
        jae     .wait
        mov     edx,0x149
        cmp     eax,50
        jb      .scroll
        mov     edx,0x151
        jmp     .scroll
.control:
        cmp     dword [page],5
        jne     .wait
        sub     eax,72
        cmp     eax,26
        jae     .files
        sub     ebx,128
        cmp     ebx,100
        jb      .next_disk
        sub     ebx,112
        cmp     ebx,144
        jb      .toggle_smart
        jmp     .wait
.files:
        sub     eax,56
        cmp     eax,26
        jb      .id_file
        sub     eax,36
        cmp     eax,26
        jae     .wait
        mov     edx,SMART_BYTES
        jmp     .file
.id_file:
        mov     edx,IDENTIFY_BYTES
.file:
        mov     byte [auto_pick],1
        sub     ebx,80
        cmp     ebx,52
        jb      .control_save
        sub     ebx,60
        cmp     ebx,52
        jae     .wait
        cmp     edx,SMART_BYTES
        je      .open_smart
        jmp     .open_id
.control_save:
        mov     eax,2
        lea     rcx,[save_label]
        cmp     edx,SMART_BYTES
        je      .save_smart
        jmp     .save_id
.select_tab:
        xor     edx, edx
        mov     ecx, 102
        div     ecx
        jmp     .tab
.key:
        mov     byte [auto_pick],0
        call    http_read_key
        test    edx, 0x80
        jnz     .wait
        cmp     dword [smart_action],0
        jne     .confirm_smart
        cmp     dword [edit_action], 0
        jne     .edit_key
        cmp     edx, 1
        je      .exit
        cmp     edx, 0x40
        je      .next_disk
        cmp     edx, 0x3f
        je      .refresh
        cmp     edx, 0x3d
        je      .open_id
        cmp     edx, 0x3e
        je      .open_smart
        cmp     edx, 0x3c
        je      .save
        cmp     edx, 0x41
        je      .toggle_smart
        cmp     edx, 0x0f
        je      .next_tab
        cmp     edx, 2
        jb      .scroll
        cmp     edx, TAB_COUNT+1
        ja      .scroll
        lea     eax, [rdx - 2]
.tab:
        mov     dword [info_page],0
        mov     [page], eax
        mov     qword [status], 0
.load_page:
        cmp     dword [page],5
        je      .need_smart
        cmp     dword [page],2
        jne     .paint
.need_smart:
        cmp     byte [have_smart],0
        jne     .paint
        call    read_smart
        jmp     .paint
.next_disk:
        mov     byte [have_id],0
        mov     byte [have_smart],0
        inc     dword [disk_index]
        cmp     dword [disk_index], DISK_MAX_MEDIA
        jae     .first_disk
        call    read_disk
        cmp     byte [disk_ok], 0
        je      .first_disk
        jmp     .load_page
.first_disk:
        mov     dword [disk_index], 0
        jmp     .refresh
.next_tab:
        mov     eax, [page]
        inc     eax
        xor     ecx, ecx
        cmp     eax, TAB_COUNT
        cmovae  eax, ecx
        jmp     .tab
.scroll:
        cmp     dword [page],5
        je      .wait
        cmp     dword [page],2
        jb      .wait
        lea     rdi,[smart_top]
        mov     esi,SMART_VISIBLE
        mov     r8d,[smart_count]
        sub     r8d,SMART_VISIBLE
        jns     .positive
        xor     r8d,r8d
.positive:
        cmp     dword [page],2
        je      .navigate
        cmp     byte [have_id],0
        je      .wait
        lea     rdi,[info_page]
        mov     esi,1
        mov     r8d,DETAIL_PAGES-1
        cmp     dword [page],3
        je      .navigate
        mov     r8d,COMMAND_PAGES-1
.navigate:
        mov     eax,[rdi]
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
        cmp     dl,0x4b
        je      .previous
        cmp     dl,0x4d
        je      .forward
        cmp     dl,0x51
        jne     .wait
.forward:
        add     eax,esi
        jmp     .clamp
.previous:
        sub     eax,esi
        jmp     .clamp
.home:
        xor     eax,eax
        jmp     .clamp
.end:
        mov     eax,r8d
        jmp     .clamp
.up:
        dec     eax
        jmp     .clamp
.down:
        inc     eax
.clamp:
        xor     ecx,ecx
        test    eax,eax
        cmovs   eax,ecx
        cmp     eax,r8d
        cmova   eax,r8d
        mov     [rdi],eax
        jmp     .paint
.toggle_smart:
        cmp     dword [page],5
        je      .live_check
        cmp     dword [page],2
        jne     .wait
.live_check:
        cmp     byte [live_id],0
        je      .wait
        cmp     dword [health],ATA_HEALTH_DISABLED
        ja      .wait
        mov     eax,ATA_DIAG_SMART_DISABLE
        lea     rcx,[confirm_disable]
        cmp     dword [health],ATA_HEALTH_DISABLED
        jne     .confirm_prompt
        mov     eax,ATA_DIAG_SMART_ENABLE
        lea     rcx,[confirm_enable]
.confirm_prompt:
        mov     [smart_action],eax
        mov     [status],rcx
        jmp     .paint
.confirm_smart:
        cmp     edx,1
        je      .stop_confirmation
        cmp     edx,0x1c
        jne     .wait
        mov     esi,[smart_action]
        mov     dword [smart_action],0
        call    ata_diag
        test    rax,rax
        jnz     .control_failed
        mov     qword [status],0
        jmp     .refresh
.control_failed:
        lea     rax,[smart_control_failed]
        mov     [status],rax
        jmp     .paint
.stop_confirmation:
        mov     dword [smart_action],0
        mov     qword [status],0
        jmp     .paint
.open_id:
        mov     eax, 1
        mov     edx, IDENTIFY_BYTES
        lea     rcx, [open_id_label]
        jmp     .edit
.open_smart:
        mov     eax, 1
        mov     edx, SMART_BYTES
        lea     rcx, [open_smart_label]
        jmp     .edit
.save:
        mov     eax, 2
        mov     edx, IDENTIFY_BYTES
        lea     rcx, [save_label]
        cmp     dword [page], 1
        je      .save_id
        cmp     dword [page], 3
        jae     .save_id
        cmp     dword [page], 2
        jne     .wait
.save_smart:
        cmp     byte [have_smart], 0
        je      .wait
        mov     edx, SMART_BYTES
        jmp     .edit
.save_id:
        cmp     byte [have_id], 0
        je      .wait
.edit:
        mov     [edit_action], eax
        mov     [edit_size], edx
        mov     [prompt], rcx
        lea     rsi,[id_path]
        lea     rax,[smart_path]
        cmp     edx,SMART_BYTES
        cmove   rsi,rax
        call    set_path
        cmp     byte [auto_pick],0
        je      .paint
.picker:
        cmp     dword [edit_action],1
        jne     .pick_save
        call    open_file_dialog
        jmp     .pick_result
.pick_save:
        call    open_save_dialog
.pick_result:
        ; Minimal installations can still enter the name by hand.
        cmp     qword [dialog_pid],0
        je      .paint
        mov     byte [picked],0
.poll:
        call    poll_file_dialog
        test    eax,eax
        jz      .reap
        mov     byte [picked],1
        jmp     .poll
.reap:
        mov     r10,[dialog_pid]
        test    r10,r10
        jz      .finished
        mov     edi,EVENT_CHILD_EXIT
        mov     rdx,[dialog_reader]
        test    rdx,rdx
        jz      .wait_child
        or      edi,EVENT_PIPE_READ
.wait_child:
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        jmp     .poll
.finished:
        cmp     byte [picked],0
        je      .cancel
        lea     rsi,[dialog_path]
        call    set_path
        jmp     .submit
.edit_key:
        cmp     edx,1
        je      .cancel
        cmp     dl,0x1c
        je      .submit
        cmp     edx,0x42
        je      .picker
        lea     rdi,[path]
        mov     r9d,PATH_MAX
        call    http_field_key
        jmp     .paint
.submit:
        cmp     byte [path], 0
        je      .wait
        cmp     dword [edit_action], 1
        jne     .write
        call    load_dump
        jmp     .result
.write:
        call    save_dump
.result:
        mov     [status],rax
        lea     rcx,[loaded]
        cmp     rax,rcx
        je      .remember
        lea     rcx,[saved]
        cmp     rax,rcx
        jne     .cancel
.remember:
        lea     rsi,[path]
        lea     rdi,[id_path]
        lea     rdx,[smart_path]
        cmp     dword [edit_size],SMART_BYTES
        cmove   rdi,rdx
        mov     ecx,[input_len]
        inc     ecx
        rep     movsb
.cancel:
        mov     dword [edit_action], 0
        jmp     .paint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

; Preserve the full path for I/O, independent of the visible cell count.
set_path:
        lea     rdi,[path]
        mov     ecx,PATH_MAX
        call    copy_bounded_text
        lea     rsi,[path]
        jmp     field_from_string

read_disk:
        mov     byte [nvme_ok],0
        mov     dword [health],-1
        cmp     byte [live_id],0
        je      .smart_state
        mov     byte [have_id],0
        mov     byte [live_id],0
.smart_state:
        cmp     byte [live_smart],0
        je      .read
        mov     byte [have_smart],0
        mov     byte [live_smart],0
.read:
        mov     edi, SYSTEM_DISK_INFO
        lea     rsi, [disk]
        mov     edx, [disk_index]
        mov     eax, SYS_SYSTEM
        syscall
        test    eax, eax
        sete    [disk_ok]
        mov     byte [serial], 0
        jne     .out
        lea     rsi, [disk + DISK_SERIAL]
        lea     rdi, [serial]
        mov     ecx, DISK_SERIAL_BYTES
        call    copy_bounded_text
        cmp     dword [disk+DISK_TRANSPORT],DISK_TRANSPORT_NVME
        jne     .ata
        mov     edi,SYSTEM_NVME_HEALTH
        lea     rsi,[nvme_log]
        mov     edx,[disk_index]
        mov     eax,SYS_SYSTEM
        syscall
        test    eax,eax
        sete    [nvme_ok]
        ret
.ata:
        mov     esi,ATA_DIAG_IDENTIFY
        lea     r10,[identify]
        call    ata_diag
        test    rax,rax
        jnz     .out
        lea     rsi,[identify]
        mov     ecx,IDENTIFY_BYTES/2
        call    swap_words
        mov     byte [have_id],1
        mov     byte [live_id],1
.out:
        ret

ata_diag:
        mov     edi,SYSTEM_ATA_DIAG
        mov     edx,[disk_index]
        mov     eax,SYS_SYSTEM
        syscall
        ret

read_smart:
        cmp     byte [live_id],0
        je      .out
        mov     esi,ATA_DIAG_SMART_STATUS
        call    ata_diag
        mov     [health],eax
        cmp     eax,ATA_HEALTH_FAILED
        ja      .out
        mov     esi,ATA_DIAG_SMART_DATA
        lea     r10,[candidate]
        call    ata_diag
        test    rax,rax
        jnz     .out
        lea     rsi,[candidate]
        mov     ecx,SMART_BYTES/2
        call    swap_words
        lea     rsi,[candidate]
        call    import_smart
        jc      .out
        mov     byte [live_smart],1
.out:
        ret

swap_words:
        rol     word [rsi],8
        add     rsi,2
        loop    swap_words
        ret

load_dump:
        lea     rdi, [path]
        lea     rsi, [candidate]
        mov     edx, [edit_size]
        call    load_bounded
        cmp     eax, [edit_size]
        jne     .bad
        lea     rsi, [candidate]
        cmp     eax, SMART_BYTES
        je      .smart
        mov     ax, [rsi]
        test    ax, ax
        jz      .bad
        cmp     ax, 0xffff
        je      .bad
        cmp     byte [rsi + 511], 0xa5
        jne     .copy_id
        call    sector_checksum
        test    al, al
        jnz     .bad
.copy_id:
        lea     rdi, [identify]
        mov     ecx, IDENTIFY_BYTES / 8
        rep     movsq
        mov     byte [have_id], 1
        mov     byte [live_id], 0
        mov     dword [page], 1
        jmp     .loaded
.smart:
        call    import_smart
        jc      .bad
        mov     byte [live_smart],0
        mov     dword [health],-1
        mov     dword [page],2
.loaded:
        lea     rax, [loaded]
        ret
.bad:
        lea     rax, [bad_dump]
        ret

; Both on-disk and live captures are imported in the original word order.
import_smart:
        mov     ax, [rsi]
        test    ax, ax
        jz      .bad
        cmp     ax, 0xffff
        je      .bad
        call    sector_checksum
        test    al, al
        jnz     .bad
        add     rsi, 512
        call    sector_checksum
        test    al, al
        jnz     .bad
        lea     rsi, [candidate]
        lea     rdi, [smart]
        mov     ecx, SMART_BYTES / 8
        rep     movsq
        lea     rsi, [smart]
        lea     rdi, [normalized]
        mov     ecx, SMART_BYTES / 2
.swap:
        lodsw
        rol     ax, 8
        stosw
        loop    .swap
        xor     ecx, ecx
        xor     edx, edx
        lea     rsi, [normalized + 2]
        lea     rdi, [smart_slots]
.index:
        cmp     byte [rsi], 0
        je      .next
        mov     [rdi + rdx], cl
        inc     edx
.next:
        add     rsi, SMART_ROW
        inc     ecx
        cmp     ecx, SMART_SLOTS
        jb      .index
        mov     [smart_count], edx
        mov     dword [smart_top], 0
        mov     byte [have_smart], 1
        clc
        ret
.bad:
        stc
        ret

; Sum a 512-byte sector without changing its pointer.
sector_checksum:
        xor     eax, eax
        mov     ecx, 512
.sum:
        add     al, [rsi + rcx - 1]
        loop    .sum
        ret

save_dump:
        mov     edi, STREAM_BEGIN
        lea     rsi, [path]
        xor     edx, edx
        call    mutate
        test    eax, eax
        jnz     .failed
        mov     edi, STREAM_APPEND
        lea     rsi, [identify]
        lea     rax, [smart]
        mov     edx, [edit_size]
        cmp     edx, SMART_BYTES
        cmove   rsi, rax
        call    mutate
        test    eax, eax
        jnz     .abort
        mov     edi, STREAM_COMMIT
        call    mutate
        test    eax, eax
        jnz     .abort
        lea     rax, [saved]
        ret
.abort:
        mov     edi, STREAM_CANCEL
        call    mutate
.failed:
        lea     rax, [save_failed]
        ret
mutate:
        mov     eax, SYS_MUTATE
        syscall
        ret

paint:
        canvas_box 0, 0, CLIENT_W, CLIENT_H, BACK
        canvas_text 16, 8, INK, heading
        lea     r12, [tabs]
        mov     ebx, 16
        xor     r13d, r13d
.tab:
        mov     ecx, PANEL
        mov     eax, ACTIVE
        cmp     r13d, [page]
        cmove   ecx, eax
        canvas_box ebx, 30, 100, 26, ecx
        lea     edi, [rbx + 8]
        mov     esi, 34
        mov     edx, INK
        mov     rcx, [r12 + r13 * 8]
        call    draw_text
        add     ebx, 102
        inc     r13d
        cmp     r13d,TAB_COUNT
        jb      .tab
        cmp     dword [page],2
        jb      .body
        cmp     dword [page],5
        je      .control
        canvas_box 526,4,48,22,PANEL
        canvas_box 577,4,49,22,PANEL
        canvas_text 546,7,INK,previous_label
        canvas_text 597,7,INK,next_label
        jmp     .body
.control:
        call    draw_control
        jmp     .status
.body:
        mov     eax, [page]
        test    eax, eax
        jnz     .offline
        call    draw_live
        jmp     .status
.offline:
        cmp     eax, 1
        jne     .smart
        call    draw_identify
        jmp     .status
.smart:
        cmp     eax,2
        je      .attributes
        call    draw_info_pages
        jmp     .status
.attributes:
        call    draw_smart
.status:
        cmp     dword [edit_action], 0
        jne     .path
        mov     rcx, [status]
        test    rcx, rcx
        jz      .keys
        mov     edi, 16
        mov     esi, 279
        mov     edx, INK
        call    draw_text
.keys:
        canvas_text 16, 300, MUTED, keys_label
        jmp     present_canvas
.path:
        canvas_box 8, 270, 624, 50, PANEL
        mov     edi, 16
        mov     esi, 273
        mov     edx, INK
        xor     ecx,ecx
        xchg    rcx,[message]
        test    rcx,rcx
        cmovz   rcx,[prompt]
        call    draw_text
        canvas_box 558,292,68,24,ACTIVE
        canvas_text 562,296,INK,browse_button
        lea     rdi,[path]
        mov     edx,FIELD_CELLS
        call    http_field_view
        mov     edx,[field_column]
        shl     edx,3
        jz      .caret
        cmp     byte [select_all],0
        je      .caret
        canvas_box 16,296,edx,16,0x266dd3
        canvas_text 16,296,0xffffff,name_view
        jmp     present_canvas
.caret:
        lea     edi,[rdx+16]
        canvas_box edi,296,1,16,INK
        canvas_text 16,296,INK,name_view
        jmp     present_canvas

draw_live:
        cmp     byte [disk_ok], 0
        jne     .ready
        canvas_text 16, 74, MUTED, no_disk
        ret
.ready:
        canvas_text 16, 70, MUTED, transport_label
        lea     rcx, [transport_value]
        lea     rax, [transport_virtio_mmio]
        test    byte [disk + DISK_FLAGS], DISK_FLAG_VIRTIO_MODERN
        cmovnz  rcx, rax
        lea     rax, [transport_ramdisk]
        cmp     dword [disk + DISK_TRANSPORT], DISK_TRANSPORT_RAMDISK
        cmove   rcx, rax
        lea     rax, [transport_ahci]
        lea     rdx, [transport_sata_optical]
        test    byte [disk + DISK_FLAGS], DISK_FLAG_OPTICAL
        cmovnz  rax, rdx
        cmp     dword [disk + DISK_TRANSPORT], DISK_TRANSPORT_AHCI
        cmove   rcx, rax
        lea     rax, [transport_ata]
        lea     rdx, [transport_ata_dma]
        test    byte [disk + DISK_FLAGS], DISK_FLAG_ATA_DMA
        cmovnz  rax, rdx
        lea     rdx, [transport_ide_optical]
        test    byte [disk + DISK_FLAGS], DISK_FLAG_OPTICAL
        cmovnz  rax, rdx
        cmp     dword [disk + DISK_TRANSPORT], DISK_TRANSPORT_ATA
        cmove   rcx, rax
        lea     rax, [transport_usb]
        cmp     dword [disk + DISK_TRANSPORT], DISK_TRANSPORT_USB
        cmove   rcx, rax
        lea     rax, [transport_sd]
        lea     rdx, [transport_sd_adma]
        test    byte [disk + DISK_FLAGS], DISK_FLAG_SDHCI_ADMA
        cmovnz  rax, rdx
        cmp     dword [disk + DISK_TRANSPORT], DISK_TRANSPORT_SDHCI
        cmove   rcx, rax
        lea     rax,[transport_nvme]
        cmp     dword [disk + DISK_TRANSPORT],DISK_TRANSPORT_NVME
        cmove   rcx,rax
        mov     edi, 232
        mov     esi, 70
        mov     edx, INK
        call    draw_text
        canvas_text 16, 90, MUTED, serial_label
        lea     rcx, [serial]
        lea     rax, [unknown]
        cmp     byte [rcx], 0
        cmove   rcx, rax
        mov     edi, 232
        mov     esi, 90
        mov     edx, INK
        call    draw_text
        canvas_text 16, 110, MUTED, sectors_label
        mov     rax, qword [disk + DISK_SECTORS]
        mov     r14d, 110
        call    decimal_at
        canvas_text 16, 130, MUTED, sector_bytes_label
        mov     eax, dword [disk + DISK_SECTOR_BYTES]
        mov     r14d, 130
        call    decimal_at
        canvas_text 16, 150, MUTED, queue_label
        mov     eax, dword [disk + DISK_QUEUE]
        mov     r14d, 150
        call    decimal_at
        canvas_text 16, 170, MUTED, access_label
        lea     rcx, [read_write]
        lea     rax, [readonly]
        test    byte [disk + DISK_FLAGS], DISK_FLAG_READONLY
        cmovnz  rcx, rax
        mov     edi, 232
        mov     esi, 170
        mov     edx, INK
        call    draw_text
        canvas_text 16, 194, MUTED, volumes_label
        xor     ebx, ebx
        mov     r14d, 213
.volume:
        cmp     ebx, dword [disk + DISK_VOLUME_COUNT]
        jae     .out
        imul    eax, ebx, DISK_VOLUME_SIZE
        lea     r12, [disk + DISK_VOLUMES]
        add     r12, rax
        mov     eax, ebx
        add     al, '0'
        mov     [line], al
        mov     word [line + 1], ':'
        canvas_text 16, r14d, INK, line
        mov     rax, [r12 + DISK_VOLUME_LBA]
        lea     rdi, [number]
        call    format_decimal
        canvas_text 80, r14d, INK, number
        mov     rax, [r12 + DISK_VOLUME_SECTORS]
        lea     rdi, [number]
        call    format_decimal
        canvas_text 240, r14d, INK, number
        mov     eax, [r12 + DISK_VOLUME_SPC]
        lea     rdi, [number]
        call    format_decimal
        canvas_text 432, r14d, INK, number
        add     r14d, 16
        inc     ebx
        jmp     .volume
.out:
        ret

draw_identify:
        cmp     byte [have_id], 0
        jne     .ready
        canvas_text 16, 76, MUTED, id_empty
        ret
.ready:
        canvas_text 16, 74, MUTED, model_label
        lea     rsi, [identify + 54]
        mov     ecx, 40
        mov     r14d, 74
        call    text_field
        canvas_text 16, 98, MUTED, serial_label
        lea     rsi, [identify + 20]
        mov     ecx, 20
        mov     r14d, 98
        call    text_field
        canvas_text 16, 122, MUTED, firmware_label
        lea     rsi, [identify + 46]
        mov     ecx, 8
        mov     r14d, 122
        call    text_field
        canvas_text 16, 146, MUTED, ata_sectors_label
        mov     r14d, 146
        call    id_capacity
        call    decimal_at
        canvas_text 16, 170, MUTED, ata_smart_label
        mov     ecx, 82
        call    id_word
        lea     rcx, [no]
        lea     rdx, [yes]
        test    al, 1
        cmovnz  rcx, rdx
        mov     edi, 232
        mov     esi, 170
        mov     edx, INK
        jmp     draw_text

id_capacity:
        mov     ecx, 83
        call    id_word
        and     eax, 0xc400
        cmp     eax, 0x4400
        jne     .lba28
        mov     ecx, 103
        mov     r11d, 4
        jmp     .capacity
.lba28:
        mov     ecx, 61
        mov     r11d, 2
.capacity:
        xor     r10d, r10d
.word:
        call    id_word
        shl     r10, 16
        or      r10, rax
        dec     ecx
        dec     r11d
        jnz     .word
        mov     rax, r10
        ret

id_word:
        lea     rax, [identify]
        movzx   eax, word [rax + rcx * 2]
        rol     ax, 8
        ret

; Copy one fixed-width display field and replace nonprintable bytes.
text_field:
        lea     rdi, [line]
.copy:
        lodsb
        test    al, al
        jz      .end
        cmp     al, 32
        jb      .replace
        cmp     al, 126
        jbe     .store
.replace:
        mov     al, '?'
.store:
        stosb
        loop    .copy
.end:
        mov     byte [rdi], 0
        canvas_text 232, r14d, INK, line
        ret

decimal_at:
        lea     rdi, [number]
        call    format_decimal
        canvas_text 232, r14d, INK, number
        ret

include 'nvme.inc'

draw_smart:
        cmp     byte [have_smart],0
        jne     .ata
        cmp     byte [disk_ok],0
        je      .ata
        cmp     dword [disk+DISK_TRANSPORT],DISK_TRANSPORT_NVME
        je      draw_nvme_health
.ata:
        mov     eax,[health]
        cmp     eax,ATA_HEALTH_DISABLED
        ja      .data
        lea     rdx,[health_labels]
        mov     rcx,[rdx+rax*8]
        mov     edi,384
        mov     esi,67
        mov     edx,INK
        call    draw_text
.data:
        cmp     byte [have_smart], 0
        jne     .ready
        canvas_text 16, 76, MUTED, smart_empty
        ret
.ready:
        canvas_text 16, 67, MUTED, smart_columns
        canvas_text 312,67,MUTED,name_label
        mov     ebx, [smart_top]
        lea     r13d, [rbx + SMART_VISIBLE]
        cmp     r13d, [smart_count]
        cmova   r13d, [smart_count]
        mov     r14d, 86
.row:
        cmp     ebx, r13d
        jae     .out
        lea     rax, [smart_slots]
        movzx   eax, byte [rax + rbx]
        imul    eax, SMART_ROW
        lea     r12, [normalized + 2]
        add     r12, rax
        movzx   eax, byte [r12]
        mov     r15d, eax
        lea     rdi, [number]
        call    format_decimal
        canvas_text 16, r14d, INK, number
        movzx   eax, byte [r12 + 3]
        lea     rdi, [number]
        call    format_decimal
        canvas_text 56, r14d, INK, number
        movzx   eax, byte [r12 + 4]
        lea     rdi, [number]
        call    format_decimal
        canvas_text 120, r14d, INK, number
        lea     rsi, [normalized + 514]
        mov     ecx, SMART_SLOTS
.thr:
        cmp     [rsi], r15b
        je      .found
        add     rsi, SMART_ROW
        loop    .thr
        canvas_text 168, r14d, INK, unknown
        jmp     .raw
.found:
        movzx   eax, byte [rsi + 1]
        lea     rdi, [number]
        call    format_decimal
        canvas_text 168, r14d, INK, number
.raw:
        lea     rdi, [line]
        lea     rsi, [r12 + 10]
        lea     r8, [digits]
        mov     ecx, 6
.hex:
        movzx   eax, byte [rsi]
        mov     edx, eax
        shr     eax, 4
        mov     al, [r8 + rax]
        stosb
        and     edx, 15
        mov     al, [r8 + rdx]
        stosb
        dec     rsi
        loop    .hex
        mov     byte [rdi], 0
        canvas_text 208, r14d, INK, line
        call    draw_smart_name
        add     r14d, 18
        inc     ebx
        jmp     .row
.out:
        ret

caption db 'Hard Disk Drive INFOrmer v0.2'
.end:
browse_button      db 'F8 Pick', 0
heading            db 'HDD Info', 0
live_tab           db 'Live', 0
identify_tab       db 'IDENTIFY', 0
smart_tab          db 'SMART', 0
keys_label         db 'F2 Save  F3 IDENTIFY  F4 SMART file  F5 Refresh  F6 Disk  F7 SMART  Esc', 0
open_id_label      db 'Open original IDENTIFY dump (512 bytes)    Enter / Esc', 0
open_smart_label   db 'Open original SMART dump (1024 bytes)    Enter / Esc', 0
save_label         db 'Save original-format dump to path    Enter / Esc', 0
loaded             db 'Dump loaded.', 0
saved              db 'Dump saved.', 0
save_failed        db 'Could not save the dump.', 0
bad_dump           db 'Could not load the dump. Check its length and checksum.', 0
no_disk            db 'Boot disk information unavailable.', 0
transport_label    db 'Transport', 0
transport_value    db 'VirtIO block (PCI)', 0
transport_virtio_mmio db 'VirtIO block (PCI MMIO)', 0
transport_ahci     db 'SATA (AHCI DMA)', 0
transport_ata      db 'PCI IDE (ATA PIO)', 0
transport_ata_dma  db 'PCI IDE (ATA DMA)', 0
transport_sata_optical db 'SATA (ATAPI)', 0
transport_ide_optical db 'PCI IDE (ATAPI)', 0
transport_ramdisk  db 'Firmware RAM disk (volatile)', 0
transport_usb      db 'USB Mass Storage (BOT)', 0
transport_sd       db 'SD card (SDHCI PIO)', 0
transport_nvme     db 'PCI Express NVMe', 0
transport_sd_adma  db 'SD card (SDHCI ADMA2)', 0
serial_label       db 'Serial number', 0
sectors_label      db 'Capacity (512 B sectors)', 0
sector_bytes_label db 'Transfer sector (bytes)', 0
queue_label        db 'Queue descriptors', 0
access_label       db 'Access', 0
read_write         db 'Read / write', 0
readonly           db 'Read only', 0
volumes_label      db 'Volume  Start LBA           Sectors                 Sectors/block', 0
id_empty           db 'F3 opens an IDENTIFY dump.', 0
smart_empty        db 'No SMART attributes available. F4 opens a dump.', 0
health_passed      db 'SMART health: passed',0
health_failed      db 'SMART health: failed',0
health_disabled    db 'SMART disabled',0
confirm_enable     db 'Enable SMART on this disk? Enter confirms, Esc cancels.',0
confirm_disable    db 'Disable SMART on this disk? Enter confirms, Esc cancels.',0
smart_control_failed db 'The disk rejected the SMART change.',0
model_label        db 'Model number', 0
firmware_label     db 'Firmware revision', 0
ata_sectors_label  db 'Capacity (logical sectors)', 0
ata_smart_label    db 'SMART capability', 0
smart_columns      db 'ID   Current Worst Thr  Raw (hex)', 0
digits             db '0123456789ABCDEF'
unknown            db '--', 0
yes                db 'Yes', 0
no                 db 'No', 0
align 8
tabs dq live_tab, identify_tab, smart_tab, details_tab, commands_tab, control_tab
health_labels dq health_passed, health_failed, health_disabled
include 'identify.inc'
include '../common/text6.inc'
font6 file '../../kernel/desktop/assets/classic-font.raw'
include '../common/fileio.inc'
include '../common/canvas.inc'
include '../common/open-dialog.inc'
include '../common/path-display.inc'
include '../common/http-fields.inc'
include '../common/line-edit.inc'
include '../common/line-paste.inc'
include '../common/clipboard-snapshot.inc'
include '../common/clipboard-text.inc'
include '../common/utf8.inc'
