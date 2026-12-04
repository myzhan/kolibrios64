; File-backed disk images, managed through the native block service.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, entry - APP_BASE
        dq 0
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/process.inc'
include '../common/virtdisk.inc'
include '../common/console.inc'
SYS_SYSTEM = 13
ROW_TOP = 42
ROW_PITCH = 33

virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
mask rd 1
volumes rd 1
selected rd 1
part rd 1
mode rb 1                     ; 0 list, 1 mount, 2 detach confirmation
access rb 1
length rd 1
status rq 1
address rb 128
path rb 128
root rb 8
label_buffer rb 8
end virtual

entry:
        cld
        mov     r12,rdi
        call    cli_skip_spaces
        cmp     byte [r12],'-'
        je      virtdisk_cli
        set_native_caption caption
        cmp     byte [r12],'/'
        je      .argument
        cmp     word [r12+1],':/'
        jne     .paint
.argument:
        mov     rsi,r12
        lea     rdi,[address]
        mov     ecx,127
.copy:
        lodsb
        test    al,al
        jz      .edit_argument
        stosb
        inc     dword [length]
        loop    .copy
.edit_argument:
        mov     byte [mode],1
.paint:
        mov     esi,VIRTDISK_LIST
        call    request
        mov     [mask],eax
        mov     esi,VIRTDISK_VOLUMES
        call    request
        mov     [volumes],eax
        call    clear_canvas
        canvas_text 24,12,COLOR_TITLE,heading
        xor     r12d,r12d
.row:
        mov     esi,r12d
        imul    esi,ROW_PITCH
        add     esi,ROW_TOP
        cmp     r12d,[selected]
        jne     .name
        canvas_box 24,esi,592,ROW_PITCH,COLOR_SELECTED
.name:
        mov     dword [label_buffer],'/vd0'
        mov     eax,r12d
        add     al,'0'
        mov     byte [label_buffer+3],al
        mov     edi,36
        mov     esi,r12d
        imul    esi,ROW_PITCH
        add     esi,ROW_TOP+3
        mov     edx,COLOR_TEXT
        lea     rcx,[label_buffer]
        call    draw_text
        bt      dword [mask],r12d
        jnc     .empty
        mov     esi,VIRTDISK_INFO
        mov     edx,r12d
        call    request
        lea     r13,[access_ro]
        test    edx,edx
        jz      .kind
        lea     r13,[access_rw]
.kind:
        mov     edi,90
        mov     esi,r12d
        imul    esi,ROW_PITCH
        add     esi,ROW_TOP+3
        mov     edx,COLOR_MUTED
        mov     rcx,r13
        call    draw_text
        mov     esi,VIRTDISK_PATH
        mov     edx,r12d
        lea     r10,[path]
        call    request
        lea     rcx,[path]
        jmp     .line
.empty:
        lea     rcx,[unused]
.line:
        mov     edi,128
        mov     esi,r12d
        imul    esi,ROW_PITCH
        add     esi,ROW_TOP+3
        mov     edx,COLOR_TEXT
        call    draw_text
        inc     r12d
        cmp     r12d,4
        jb      .row
        cmp     byte [mode],1
        je      .prompt
        cmp     byte [mode],2
        je      .confirm
        canvas_text 24,198,COLOR_MUTED,actions
        mov     eax,[part]
        add     al,'1'
        mov     [label_buffer],al
        mov     byte [label_buffer+1],0
        canvas_text 24,223,COLOR_MUTED,partition
        canvas_text 304,223,COLOR_TEXT,label_buffer
        jmp     .status
.prompt:
        canvas_text 24,192,COLOR_TITLE,image_path
        canvas_box 24,216,592,23,COLOR_PANEL
        lea     rcx,[address]
        mov     eax,[length]
        cmp     eax,70
        jbe     .path_visible
        lea     rcx,[rcx+rax-70]
.path_visible:
        mov     edi,32
        mov     esi,220
        mov     edx,COLOR_TEXT
        call    draw_text
        lea     rcx,[mount_ro]
        cmp     byte [access],0
        je      .mount_mode
        lea     rcx,[mount_rw]
.mount_mode:
        mov     edi,24
        mov     esi,249
        mov     edx,COLOR_MUTED
        call    draw_text
        jmp     .status
.confirm:
        canvas_text 24,220,COLOR_TITLE,detach_prompt
.status:
        mov     rcx,[status]
        test    rcx,rcx
        jz      .flip
        mov     edi,24
        mov     esi,292
        mov     edx,COLOR_TITLE
        call    draw_text
.flip:
        call    present_canvas
.wait:
        mov     edi,EVENT_MASK
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_KEY
        jnz     .key
        test    eax,EVENT_POINTER
        jz      .wait
        mov     eax,SYS_POLL
        mov     edi,POLL_CLIENT
        syscall
        test    edx,POLL_PRESS
        jz      .wait
        cmp     byte [mode],0
        jne     .wait
        shr     eax,16
        sub     eax,ROW_TOP
        cmp     eax,4*ROW_PITCH
        jae     .wait
        xor     edx,edx
        mov     ecx,ROW_PITCH
        div     ecx
        mov     [selected],eax
        jmp     .selection
.key:
        mov     eax,SYS_READ_KEY
        syscall
        test    edx,80h
        jnz     .wait
        cmp     byte [mode],1
        je      .edit
        cmp     byte [mode],2
        je      .confirmation
        cmp     edx,1
        je      .exit
        cmp     edx,0x148
        je      .up
        cmp     edx,0x150
        je      .down
        cmp     edx,0x14b
        je      .previous
        cmp     edx,0x14d
        je      .next_partition
        cmp     edx,0x3c
        je      .mount_prompt
        cmp     edx,0x153
        je      .detach_prompt
        cmp     edx,0x1c
        je      .open
        cmp     edx,0x3f
        je      .paint
        jmp     .wait
.up:
        cmp     dword [selected],0
        je      .wait
        dec     dword [selected]
        jmp     .selection
.down:
        cmp     dword [selected],3
        je      .wait
        inc     dword [selected]
.selection:
        mov     dword [part],0
.changed:
        mov     qword [status],0
        jmp     .paint
.previous:
        cmp     dword [part],0
        je      .wait
        dec     dword [part]
        jmp     .changed
.next_partition:
        mov     eax,[part]
        cmp     eax,3
        jae     .wait
        inc     eax
        mov     ecx,[selected]
        lea     ecx,[rax+rcx*4]
        bt      dword [volumes],ecx
        jnc     .wait
        mov     [part],eax
        jmp     .changed
.mount_prompt:
        mov     byte [mode],1
        mov     byte [access],0
        mov     dword [length],0
        mov     byte [address],0
        jmp     .changed
.edit:
        cmp     edx,1
        je      .cancel
        cmp     edx,0x3e
        je      .toggle
        cmp     edx,0x1c
        je      .attach
        mov     ecx,[length]
        cmp     edx,0x0e
        je      .erase
        cmp     al,32
        jb      .wait
        cmp     ecx,127
        jae     .wait
        lea     rdx,[address]
        mov     [rdx+rcx],al
        inc     ecx
        jmp     .edited
.erase:
        test    ecx,ecx
        jz      .wait
        dec     ecx
.edited:
        mov     [length],ecx
        lea     rdx,[address]
        mov     byte [rdx+rcx],0
        jmp     .changed
.toggle:
        xor     byte [access],1
        jmp     .changed
.attach:
        mov     esi,VIRTDISK_ATTACH
        lea     rdx,[address]
        movzx   r10d,byte [access]
        call    request
        test    rax,rax
        js      .attach_error
        mov     [selected],eax
        mov     dword [part],0
        lea     rax,[mounted]
        jmp     .done
.attach_error:
        lea     rax,[mount_failed]
        mov     [status],rax
        jmp     .paint
.detach_prompt:
        mov     ecx,[selected]
        bt      dword [mask],ecx
        jnc     .wait
        mov     byte [mode],2
        jmp     .changed
.confirmation:
        cmp     edx,1
        je      .cancel
        cmp     edx,0x1c
        jne     .wait
        mov     esi,VIRTDISK_DETACH
        mov     edx,[selected]
        call    request
        cmp     rax,-12
        je      .busy
        test    rax,rax
        js      .failed
        lea     rax,[detached]
        jmp     .done
.busy:
        lea     rax,[in_use]
        jmp     .done
.failed:
        lea     rax,[operation_failed]
.done:
        mov     [status],rax
        mov     byte [mode],0
        jmp     .paint
.cancel:
        mov     byte [mode],0
        jmp     .changed
.open:
        mov     ecx,[selected]
        bt      dword [mask],ecx
        jnc     .wait
        mov     dword [root],'/vd0'
        add     byte [root+3],cl
        mov     word [root+4],'/1'
        mov     ecx,[part]
        add     byte [root+5],cl
        mov     word [root+6],'/'
        lea     rsi,[files]
        lea     rdx,[root]
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      .failed
        jmp     .changed
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall

request:
        mov     edi,SYSTEM_VIRTDISK
        mov     eax,SYS_SYSTEM
        syscall
        ret

caption db 'Disk images'
.end:
heading db 'File-backed disk images',0
unused db 'Available slot',0
access_ro db 'RO',0
access_rw db 'RW',0
actions db 'F2 Mount   Enter Browse   Del Detach   F5 Refresh',0
partition db 'Left/Right select volume:',0
image_path db 'Absolute path to a RAW or ISO image',0
mount_ro db 'Read only   F4 Access mode   Enter Mount   Esc Cancel',0
mount_rw db 'Read/write   F4 Access mode   Enter Mount   Esc Cancel',0
detach_prompt db 'Detach this disk image?  Enter Yes  Esc No',0
mounted db 'Image attached.',0
detached db 'Image detached.',0
mount_failed db 'Could not mount the image. Check its path, access and format.',0
operation_failed db 'Could not complete the operation.',0
in_use db 'Close files and finish writes on this image before detaching it.',0
files db '/PROGRAMS/FILES.BIN',0

include '../common/canvas.inc'
include 'cli.inc'
