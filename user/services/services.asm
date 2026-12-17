; Native programs/other/drv_view/SERVICES.ASM. Use the same snapshot as
; lsmod: service class and instance count replace the 32-bit handler and
; procedure addresses, which are intentionally absent from the native ABI.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
WINDOW_CLIENT_WIDTH = 383
WINDOW_CLIENT_HEIGHT = 436
VISIBLE_ROWS = 24
ROW_HEIGHT = 15
FILE_DIALOG_LONG = 1
include '../common/console.inc'
include '../common/process.inc'
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/drivers.inc'
include '../common/file-write.inc'

virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
records rb DRIVER_RECORD_LIMIT*DRIVER_RECORD_SIZE
path rb PROCESS_ARGUMENT_BYTES
count rd 1
first rd 1
notice rq 1
digits rb 24
colors rd SC_MAX_SIZE/4
deadline rq 1
dialog_pid rq 1
dialog_reader rq 1
dialog_arg rb 32
dialog_path rb PROCESS_PATH_BYTES
end virtual

start:
        cld
        test    rdi,rdi
        jz      .place
        mov     rsi,rdi
        lea     rdi,[path]
        cmp     byte [rsi],'"'
        jne     .copy
        inc     rsi
        mov     ecx,PROCESS_ARGUMENT_BYTES-1
.quoted:
        lodsb
        test    al,al
        jz      .invalid
        cmp     al,'"'
        je      .end_quote
        stosb
        loop    .quoted
        jmp     .invalid
.end_quote:
        cmp     byte [rsi],0
        jne     .invalid
        lea     rax,[path]
        cmp     rdi,rax
        je      .invalid
        mov     byte [rdi],0
        jmp     .place
.copy:
        mov     ecx,PROCESS_ARGUMENT_BYTES
.copy_byte:
        lodsb
        stosb
        test    al,al
        jz      .place
        loop    .copy_byte
.invalid:
        mov     byte [path],0
        lea     rax,[invalid_path]
        mov     [notice],rax
.place:
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,255 or (21 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     exit
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        mov     eax,SYS_SYSTEM
        syscall
        call    snapshot
        test    eax,eax
        js      draw
        cmp     byte [path],0
        je      draw
        lea     rsi,[path]
save_data:
        imul    r10d,eax,DRIVER_RECORD_SIZE
        lea     rdx,[records]
        mov     edi,MUTATE_WRITE_FILE
        mov     eax,11
        syscall
        lea     rcx,[saved]
        lea     rdx,[save_error]
        test    rax,rax
        cmovs   rcx,rdx
        mov     [notice],rcx
        jmp     draw
save_as:
        call    open_save_dialog
        test    rax,rax
        js      .failed
        xor     ebx,ebx
.poll:
        call    poll_file_dialog
        or      ebx,eax
        cmp     qword [dialog_pid],0
        je      .reaped
        mov     edi,EVENT_WINDOW_CLOSE
        mov     esi,2
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_WINDOW_CLOSE
        jnz     exit
        jmp     .poll
.reaped:
        test    ebx,ebx
        jz      refresh
        call    snapshot
        test    eax,eax
        js      draw
        lea     rsi,[dialog_path]
        jmp     save_data
.failed:
        lea     rax,[save_error]
        mov     [notice],rax
        jmp     draw

macro work_label x,y,label
        lea     r8,[frame+(x)*4+(y)*STRIDE]
        lea     rsi,[label]
        mov     ebx,[colors+SC_WORK_TEXT]
        call    draw_text6
end macro

refresh:
        call    snapshot
draw:
        mov     edi,SYSTEM_GET_COLORS
        lea     rsi,[colors]
        mov     edx,SC_MAX_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        cmp     eax,SC_MAX_SIZE
        jne     exit
        canvas_box 0,0,CLIENT_W,CLIENT_H,[colors+SC_WORK]
        ; Original 3-pixel table border at y=55..450 including title.
        canvas_box 8,31,368,3,[colors+SC_WORK_TEXT]
        canvas_box 8,424,368,3,[colors+SC_WORK_TEXT]
        canvas_box 8,31,3,396,[colors+SC_WORK_TEXT]
        canvas_box 376,31,3,396,[colors+SC_WORK_TEXT]
        work_label 21,11,heading
        work_label 222,11,class_heading
        work_label 304,11,count_heading
        mov     r12d,[first]
        lea     rbp,[frame+39*STRIDE]
        mov     r14d,VISIBLE_ROWS
.rows:
        cmp     r12d,[count]
        jae     .footer
        imul    eax,r12d,DRIVER_RECORD_SIZE
        lea     r13,[records]
        add     r13,rax
        mov     ebx,[colors+SC_WORK_TEXT]
        lea     rsi,[r13+DRIVER_RECORD_NAME]
        lea     r8,[rbp+21*4]
        call    draw_text6
        mov     eax,[r13+DRIVER_RECORD_CLASS]
        lea     rsi,[unknown]
        cmp     eax,DRIVER_CLASS_SERIAL
        ja      .class
        lea     rcx,[classes]
        mov     rsi,[rcx+rax*8]
.class:
        lea     r8,[rbp+222*4]
        call    draw_text6
        lea     rdi,[digits]
        mov     eax,[r13+DRIVER_RECORD_COUNT]
        call    format_decimal
        lea     rsi,[digits]
        lea     r8,[rbp+304*4]
        call    draw_text6
        inc     r12d
        add     rbp,ROW_HEIGHT*STRIDE
        dec     r14d
        jnz     .rows
.footer:
        mov     rsi,[notice]
        test    rsi,rsi
        jnz     .message
        work_label 21,404,total
        mov     eax,[count]
        lea     rdi,[digits]
        call    format_decimal
        work_label 85,404,digits
        jmp     .save_button
.message:
        lea     r8,[frame+404*STRIDE+21*4]
        mov     ebx,[colors+SC_WORK_TEXT]
        call    draw_text6
.save_button:
        canvas_box 276,398,90,21,[colors+SC_WORK_BUTTON]
        lea     r8,[frame+404*STRIDE+288*4]
        mov     ebx,[colors+SC_WORK_BUTTON_TEXT]
        lea     rsi,[button_save]
        call    draw_text6
        call    present_canvas
.wait:
        ; Time to the next scheduled sample, independent of input traffic.
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     rsi,[deadline]
        sub     rsi,rdx
        jle     refresh
        mov     edi,EVENT_KEY or EVENT_POINTER or EVENT_SCROLL or EVENT_WINDOW_CLOSE or EVENT_REDRAW
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,eax
        js      exit
        jz      refresh
        test    eax,EVENT_WINDOW_CLOSE
        jnz     exit
        test    eax,EVENT_REDRAW
        jnz     draw
        test    eax,EVENT_SCROLL
        jnz     .scroll
        test    eax,EVENT_POINTER
        jnz     .click
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,1
        je      exit
        cmp     edx,0x3c
        je      save_as
        cmp     edx,0x3f
        je      .manual
        cmp     edx,0x147
        je      .home
        cmp     edx,0x14f
        je      .end
        mov     ecx,1
        cmp     edx,0x150
        je      .move
        neg     ecx
        cmp     edx,0x148
        je      .move
        mov     ecx,VISIBLE_ROWS
        cmp     edx,0x151
        je      .move
        neg     ecx
        cmp     edx,0x149
        jne     .wait
        jmp     .move
.manual:
        mov     qword [notice],0
        jmp     refresh
.click:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      .wait
        movzx   ecx,ax
        shr     eax,16
        sub     ecx,276
        cmp     ecx,90
        jae     .wait
        sub     eax,398
        cmp     eax,21
        jae     .wait
        jmp     save_as
.home:
        mov     ecx,-DRIVER_RECORD_LIMIT
        jmp     .move
.end:
        mov     ecx,DRIVER_RECORD_LIMIT
        jmp     .move
.scroll:
        mov     edi,SYSTEM_POINTER_SCROLL
        mov     eax,SYS_SYSTEM
        syscall
        mov     ecx,eax
        neg     ecx
.move:
        add     [first],ecx
        call    bound_first
        jmp     draw

snapshot:
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        add     rdx,2*EVENT_TICKS_PER_SECOND
        mov     [deadline],rdx
        mov     edi,SYSTEM_DRIVER_SNAPSHOT
        lea     rsi,[records]
        mov     edx,DRIVER_RECORD_LIMIT*DRIVER_RECORD_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        test    eax,eax
        js      .error
        mov     [count],eax
        lea     rcx,[read_error]
        cmp     [notice],rcx
        jne     .ok
        mov     qword [notice],0
.ok:
        call    bound_first
        mov     eax,[count]
        ret
.error:
        lea     rdx,[read_error]
        mov     [notice],rdx
        ret

bound_first:
        mov     ecx,[count]
        sub     ecx,VISIBLE_ROWS
        xor     edx,edx
        cmovs   ecx,edx
        mov     eax,[first]
        cmp     eax,ecx
        cmovg   eax,ecx
        test    eax,eax
        cmovs   eax,edx
        mov     [first],eax
        ret

exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall

caption db 'list_services'
.end:
heading db 'Service_name',0
class_heading db 'Class',0
count_heading db 'Count',0
total db 'Services:',0
button_save db 'Save... F2',0
unknown db 'Unknown',0
saved db 'Driver snapshot saved.',0
save_error db 'Could not save the driver snapshot.',0
invalid_path db 'Invalid export path.',0
read_error db 'Could not read the driver list.',0
classes dq .platform,.display,.input,.storage,.network,.audio,.usb,.serial
.platform db 'Platform',0
.display db 'Display',0
.input db 'Input',0
.storage db 'Storage',0
.network db 'Network',0
.audio db 'Audio',0
.usb db 'USB',0
.serial db 'Serial',0
include '../common/canvas.inc'

include '../common/text6.inc'
include '../common/open-dialog.inc'
font6 file '../../kernel/desktop/assets/classic-font.raw'
