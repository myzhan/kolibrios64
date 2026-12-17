; programs/other/outdated/RDInfo/RDInfo.asm. Keep the original five
; labels, 10-pixel grid and blue background. Allow 17 decimal digits at
; x=110 so that even a 64-bit byte capacity divided by 512 fits.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
WINDOW_CLIENT_WIDTH = 216
WINDOW_CLIENT_HEIGHT = 76
include '../common/window.inc'
include '../common/process.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/disk.inc'
include '../common/volumes.inc'

virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
path rq 1
display_path rb 33
FS_Info:
.all_clusters rq 1
.free_clusters rq 1
.cluster_size rq 1
.full_space rq 1
.free_space rq 1
digits rb 24
notice rq 1
delay rd 1
end virtual

start:
        cld
        ; /rd is the device directory on K64. Always use its first
        ; partition, never a physical boot disk that happens to be slot 0.
        lea     rsi,[ramdisk]
        test    rdi,rdi
        jz      .path
        cmp     byte [rdi],0
        je      .path
        mov     eax,[rdi]
        or      eax,0x00202000
        cmp     eax,'/rd'
        je      .path
        cmp     eax,'/rd/'
        jne     .argument
        cmp     byte [rdi+4],0
        je      .path
.argument:
        mov     rsi,rdi
.path:
        mov     [path],rsi
        lea     rdi,[display_path]
        mov     ecx,32
.copy:
        lodsb
        test    al,al
        jz      .end
        cmp     al,32
        jb      .replace
        cmp     al,127
        jb      .put
.replace:
        mov     al,'?'
.put:
        stosb
        loop    .copy
.end:
        mov     byte [rdi],0
        set_native_caption sz_caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        xor     edx,edx
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      exit

on_redraw:
        call    get_file_system_info
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xccddee
        xor     ebx,ebx
        repeat 5
                lea     rsi,[labels]
                mov     rsi,[rsi+8*(%-1)]
                lea     r8,[frame+10*4+10*%*STRIDE]
                call    draw_text6
                cmp     qword [notice],0
                jne     @f
                mov     rax,[FS_Info+8*(%-1)]
                lea     rdi,[digits]
                call    format_decimal
                lea     rsi,[digits]
                lea     r8,[frame+110*4+10*%*STRIDE]
                call    draw_text6
            @@:
        end repeat
        mov     rsi,[notice]
        mov     ebx,0x992222
        test    rsi,rsi
        jnz     .footer
        lea     rsi,[display_path]
        mov     ebx,0x365268
.footer:
        lea     r8,[frame+10*4+63*STRIDE]
        call    draw_text6
        call    present_canvas
.wait:
        mov     edi,EVENT_KEY or EVENT_REDRAW or EVENT_POINTER
        mov     esi,[delay]
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,eax
        js      exit
        jz      on_redraw
        test    eax,EVENT_KEY
        jnz     .key
        test    eax,EVENT_POINTER
        jz      on_redraw
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      .wait
        jmp     on_redraw
.key:
        mov     eax,SYS_READ_KEY
        syscall
        cmp     dl,1
        je      exit
        cmp     dl,0x3f
        je      on_redraw
        cmp     dl,0x1c
        je      on_redraw
        jmp     .wait
exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall

get_file_system_info:
        mov     dword [delay],2*EVENT_TICKS_PER_SECOND
        mov     edi,VOLUMES_PATH
        mov     rsi,[path]
        mov     eax,SYS_VOLUMES
        syscall
        test    rax,rax
        js      .error
        mov     r12,rax
        ; SYSTEM_VOLUME_SPACE reads a bounded amount of FAT or bitmap
        ; per call. Yield between batches so a large mount stays usable.
        mov     r13d,8
.next:
        mov     rsi,r12
        mov     edi,SYSTEM_VOLUME_SPACE
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,-12
        jne     .result
        dec     r13d
        jnz     .next
        mov     dword [delay],1
        lea     rcx,[scanning]
        jmp     .message
.result:
        test    rax,rax
        js      .error
        cmp     r8,512
        jb      .invalid
        cmp     rdx,rax
        ja      .invalid
        ; Convert only at the display boundary. The old 32-bit MUL
        ; discarded the high half before converting bytes to KiB.
        mov     [FS_Info.cluster_size],r8
        mov     r9,rdx
        mov     rcx,rax
        shr     rcx,10
        mov     [FS_Info.full_space],rcx
        shr     rdx,10
        mov     [FS_Info.free_space],rdx
        xor     edx,edx
        div     r8
        mov     [FS_Info.all_clusters],rax
        mov     rax,r9
        xor     edx,edx
        div     r8
        mov     [FS_Info.free_clusters],rax
        mov     qword [notice],0
        ret
.invalid:
        lea     rcx,[invalid_geometry]
        jmp     .message
.error:
        lea     rcx,[unavailable]
        lea     rdx,[unsupported]
        cmp     rax,-6
        cmove   rcx,rdx
        lea     rdx,[partition]
        cmp     rax,-5
        cmove   rcx,rdx
.message:
        mov     [notice],rcx
        ret

sz_caption db 'RDInfo'
.end:
ramdisk db '/rd/1',0
labels dq sz_all_clusters,sz_free_clusters,sz_cluster_size,sz_full_space,sz_free_space
sz_all_clusters  db 'All clusters:',0
sz_free_clusters db 'Free clusters:',0
sz_cluster_size  db 'Cluster size:',0
sz_full_space    db 'Full space(kb):',0
sz_free_space    db 'Free space(kb):',0
unavailable db 'Volume unavailable',0
partition db 'Choose a partition',0
unsupported db 'Space information unavailable',0
invalid_geometry db 'Invalid volume geometry',0
scanning db 'Scanning allocation map...',0
include '../common/canvas.inc'
include '../common/text6.inc'
font6 file '../../kernel/desktop/assets/classic-font.raw'
