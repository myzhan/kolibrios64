; Native port of programs/develop/libraries/vector/example_logo.asm.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../common/window.inc'
include '../common/system.inc'
include '../common/process.inc'
include '../common/library.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/console.inc'

VECT_PARAM_COLOR = 0x8000
VECT_PARAM_PROP_L = 0x4000
VECT_CONT_BEZIER = 0x200
include 'logo.inc'
align 4
delt_angl dd 0.15708
delt_size dd 0.05
delt_x dd 10.0
initial dd 200.0,150.0,0.0,0.35
title db 'Drawing vector image'
.end:
lib db '/LIB/VECTORS.K64',0
names:
        db 'vect_buf_create',0,'vect_buf_set_active',0,'vect_buf_clear',0
        db 'vect_buf_draw',0,'vect_buf_delete',0,'vect_conv_cont',0,'vect_draw_cont',0
.end:
virtual at 0x100600000
        create_buffer rq 1
        activate_buffer rq 1
        clear_buffer rq 1
        show_image rq 1
        delete_buffer rq 1
        convert rq 1
        draw_contour rq 1
        origin rd 4
        contour rb logo_end-arr1v
end virtual
start:
        cld
        and rsp,-16
        mov edi,PROCESS_LIBRARY_OPEN
        lea rsi,[lib]
        mov eax,SYS_PROCESS
        syscall
        test rax,rax
        js fail
        mov r12,rax
        lea r13,[names]
        lea r14,[create_buffer]
.next:
        mov edi,PROCESS_LIBRARY_RESOLVE_NAME
        mov rsi,r12
        mov rdx,r13
        mov eax,SYS_PROCESS
        syscall
        test rax,rax
        jle fail
        mov [r14],rax
        add r14,8
.skip:
        inc r13
        cmp byte [r13-1],0
        jne .skip
        lea rax,[names.end]
        cmp r13,rax
        jb .next
        lea rsi,[initial]
        lea rdi,[origin]
        mov ecx,4
        rep movsd
        lea rsi,[arr1v]
        lea rdi,[contour]
        mov ecx,logo_end-arr1v
        rep movsb
        lea rdi,[contour]
        mov esi,logo_end-arr1v
        call [convert]
        test eax,eax
        jnz fail
        mov edi,24*256+1
        mov esi,0xffffd0
        mov edx,500*65536+350
        mov ecx,5*65536+40
        call [create_buffer]
        test eax,eax
        jnz fail
        mov edi,1
        call [activate_buffer]
        set_native_caption title
        mov edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov esi,1
        mov eax,SYS_SYSTEM
        syscall
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,520 or (406 shl 16)
        mov edx,10 or (10 shl 16)
        xor r10d,r10d
        mov eax,SYS_SYSTEM
        syscall
        test rax,rax
        js fail
redraw:
        mov edi,SYSTEM_DRAW_RECT
        mov esi,520
        mov edx,406
        mov r10d,0xffffff
        mov eax,SYS_SYSTEM
        syscall
        mov edi,SYSTEM_DRAW_TEXT
        mov esi,5*65536+5
        mov edx,0x80808000
        lea r10,[txtInfo1]
        mov eax,SYS_SYSTEM
        syscall
        mov esi,5*65536+20
        lea r10,[txtInfo2]
        mov eax,SYS_SYSTEM
        syscall
render:
        mov edi,1
        call [clear_buffer]
        lea rdi,[origin]
        lea rsi,[contour]
        mov edx,0x808000
        mov ecx,logo_end-arr1v
        call [draw_contour]
        test eax,eax
        jnz fail
        mov edi,1
        call [show_image]
        test eax,eax
        js fail
wait_input:
        mov edi,EVENT_REDRAW or EVENT_KEY or EVENT_WINDOW_CLOSE
        mov rsi,EVENT_FOREVER
        mov eax,SYS_WAIT_EVENT
        syscall
        test eax,EVENT_WINDOW_CLOSE
        jnz quit
        test eax,EVENT_REDRAW
        jnz redraw
        mov eax,SYS_READ_KEY
        syscall
        cmp edx,1
        je quit
        cmp edx,0x14b
        je left_key
        cmp edx,0x14d
        je right_key
        cmp edx,0x148
        je grow
        cmp edx,0x150
        je shrink
        cmp al,'a'
        je move_left
        cmp al,'d'
        je move_right
        cmp al,'w'
        je move_up
        cmp al,'s'
        je move_down
        jmp wait_input

macro adjust name,offset,operation,step
name:
        movss xmm0,[origin+offset]
        operation xmm0,[step]
        movss [origin+offset],xmm0
        jmp render
end macro
adjust left_key,8,subss,delt_angl
adjust right_key,8,addss,delt_angl
adjust grow,12,addss,delt_size
adjust move_left,0,subss,delt_x
adjust move_right,0,addss,delt_x
adjust move_up,4,subss,delt_x
adjust move_down,4,addss,delt_x
shrink:
        movss xmm0,[origin+12]
        subss xmm0,[delt_size]
        maxss xmm0,[delt_size]
        movss [origin+12],xmm0
        jmp render
quit:
        mov edi,1
        call [delete_buffer]
        mov edi,PROCESS_LIBRARY_CLOSE
        mov rsi,r12
        mov eax,SYS_PROCESS
        syscall
        xor edi,edi
        jmp exit
fail:
        mov edi,1
exit:
        mov eax,SYS_EXIT
        syscall
        ud2
