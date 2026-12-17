; Write the data to the clipboard. Port of develop/examples/clipboard/clip_put.asm.
; Copyright (c) 2013, Marat Zakiyanov aka Mario79, aka Mario. See LICENSE.TXT.
; Widen the buttons so the 8x16 labels fit without overlapping.
WINDOW_CLIENT_WIDTH = 384
WINDOW_CLIENT_HEIGHT = 100-24
include 'window.inc'

virtual at example_data
operation_result rb 1
number rb 9
end virtual

key:
        jmp     still
button:
        sub     ecx,20
        cmp     ecx,155
        jb      .write_button
        sub     ecx,165
        cmp     ecx,179
        jae     still
.delete_button:
        mov     edi,SYSTEM_CLIP_POP
        jmp     .invoke
.write_button:
        mov     edi,SYSTEM_CLIP_PUSH_TEXT
        lea     rsi,[buffer_data]
        mov     edx,buffer_data.end-buffer_data
        mov     r10d,CLIP_CP866
.invoke:
        mov     eax,SYS_SYSTEM
        syscall
        ; Function 54.2/3 reported 0 on success or 1 on error.
        test    rax,rax
        setnz   byte [operation_result]
        jmp     red

draw_window:
        canvas_button 20,BUTTON_Y,155,21,0xcccccc
        canvas_button 185,BUTTON_Y,179,21,0xcccccc
        canvas_text 25,BUTTON_Y+3,0,write_button_text
        canvas_text 190,BUTTON_Y+3,0,delete_button_text
        canvas_text 25,77-24,0,operation_result_text
redraw_operation_result:
        lea     rdi,[number]
        mov     rax,'00000000'
        stosq
        mov     al,[operation_result]
        add     [rdi-1],al
        mov     byte [rdi],0
        canvas_text 225,77-24,0,number
        ret

title db 'Write the data to the clipboard'
.end:
write_button_text db 'Write to clipboard',0
delete_button_text db 'Delete from clipboard',0
operation_result_text db 'Result of the operation:',0
buffer_data db 'Test message to the clipboard'
.end:
