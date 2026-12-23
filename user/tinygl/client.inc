include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
virtual at 0x100600000
frame rd TGL_WIDTH*TGL_HEIGHT
demo_bss = $
end virtual
entry:
        cld
        fninit
        and     rsp,-16
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,TGL_WIDTH or (TGL_HEIGHT shl 16)
        mov     edx,100 or (100 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      quit
        set_native_caption caption
        lea     rsi,[demo_initial]
        lea     rdi,[demo_rw]
        mov     ecx,demo_initial_end-demo_initial
        rep movsb
        xor     edi,edi
        xor     esi,esi
        call    main
quit:
        xor     edi,edi
exit:
        mov     eax,SYS_EXIT
        syscall
ui_loop:
        sub     rsp,8
        lea     rdi,[frame+TGL_TOP*TGL_WIDTH*4]
        mov     esi,TGL_WIDTH
        mov     edx,TGL_HEIGHT-TGL_TOP
        lea     rcx,[demo_end]
        mov     r8d,0x1007ef000-demo_end
        call    tgl_open
        call    init
        mov     edi,TGL_WIDTH
        mov     esi,TGL_HEIGHT
        call    reshape
        call    draw
        xor     r13d,r13d
.wait:
if TGL_TOP
        mov     edi,EVENT_KEY or EVENT_POINTER
else
        mov     edi,EVENT_KEY
end if
        mov     rsi,TGL_WAIT
if TGL_TOP
        ; EVENT_POINTER signals presses. Only sample motion during a drag.
        test    r13d,r13d
        jz      .sleep
        mov     esi,1
.sleep:
end if
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    rax,rax
        js      quit
if TGL_TOP
        test    al,EVENT_KEY
        jnz     .keyboard
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        mov     edi,eax
        mov     esi,edx
        mov     r13d,edx
        and     r13d,1
        call    pointer_event
        jmp     .wait
.keyboard:
else
        jz      .animate
end if
        call    key_event
        movzx   edi,al
        shr     eax,8
        mov     edx,0xe004
        cmp     al,1
        cmove   edi,edx
        mov     edx,0xe000
        cmp     al,72
        cmove   edi,edx
        inc     edx
        cmp     al,80
        cmove   edi,edx
        inc     edx
        cmp     al,75
        cmove   edi,edx
        inc     edx
        cmp     al,77
        cmove   edi,edx
.dispatch:
        xor     esi,esi
        call    key
.animate:
        call    idle
        jmp     .wait
tkSwapBuffers:
        mov     edi,TGL_WIDTH
        mov     esi,TGL_HEIGHT
        jmp     present
include '../common/native-calls.inc'
font = APP_BASE
assert demo_end mod 16 = 0
assert demo_end+TGL_WIDTH*(TGL_HEIGHT-TGL_TOP)*2+65536 <= 0x1007ef000
