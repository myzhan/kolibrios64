; Native Rainbow named-color viewer.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start - APP_BASE
        dq 0

; The shared font renderer writes to a fixed-pitch staging surface.
VIEW_W = 315
VIEW_H = 160
WINDOW_CLIENT_WIDTH = VIEW_W
WINDOW_CLIENT_HEIGHT = VIEW_H
BATCH = 16
include '../common/display-mode.inc'
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'

virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
stripe rd DISPLAY_MAX_WIDTH*BATCH
frame_w rd 1
frame_h rd 1
label_y rd 1
index rd 1
in_fullscreen rb 1
end virtual

start:
        cld
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,VIEW_W or (VIEW_H shl 16)
        mov     edx,300 or (300 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     exit
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        mov     eax,SYS_SYSTEM
        syscall
paint:
        mov     ebx,[index]
        lea     rax,[colors]
        mov     r13d,[rax+rbx*4]
        shl     ebx,5
        lea     r14,[names]
        add     r14,rbx
        cmp     byte [in_fullscreen],0
        jne     paint_fullscreen
        mov     ecx,CLIENT_W*VIEW_H
        call    fill
        mov     edi,VIEW_W
        mov     esi,(VIEW_H-16)/2
        call    label_at
        lea     rdi,[frame]
        mov     esi,CLIENT_X
        mov     edx,CLIENT_Y
        mov     r10d,VIEW_W
        mov     r8d,VIEW_H
        mov     eax,SYS_BLIT
        syscall
wait_event:
        mov     edi,EVENT_KEY or EVENT_WINDOW_CLOSE
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_WINDOW_CLOSE
        jnz     exit
        test    eax,EVENT_KEY
        jz      wait_event
        mov     eax,SYS_READ_KEY
        syscall
        test    edx,0x80
        jnz     wait_event
        and     edx,0xff
        cmp     edx,0x3f                   ; F5
        je      toggle_fullscreen
        cmp     edx,1
        je      escape
        cmp     edx,0x48
        je      previous
        cmp     edx,0x4b
        je      previous
        cmp     edx,0x49
        je      previous
        cmp     edx,0x4d
        je      next
        cmp     edx,0x50
        je      next
        cmp     edx,0x51
        jne     wait_event
next:
        inc     dword [index]
        cmp     dword [index],COLOR_COUNT
        jb      paint
        mov     dword [index],0
        jmp     paint
previous:
        sub     dword [index],1
        jnc     paint
        mov     dword [index],COLOR_COUNT-1
        jmp     paint

escape:
        cmp     byte [in_fullscreen],0
        je      exit
leave_fullscreen:
        mov     esi,FULLSCREEN_RELEASE
        call    fullscreen
        mov     byte [in_fullscreen],0
        jmp     paint
toggle_fullscreen:
        cmp     byte [in_fullscreen],0
        jne     leave_fullscreen
        mov     esi,FULLSCREEN_ACQUIRE_NATIVE
        call    fullscreen
        test    eax,eax
        jz      .size
        cmp     eax,-2
        jne     wait_event
        mov     esi,FULLSCREEN_ACQUIRE
        call    fullscreen
        test    eax,eax
        jnz     wait_event
        mov     edx,1024 or (768 shl 16)
.size:
        movzx   eax,dx
        shr     edx,16
        mov     [frame_w],eax
        mov     [frame_h],edx
        shr     edx,1
        sub     edx,8
        mov     [label_y],edx
        mov     byte [in_fullscreen],1
        jmp     paint

paint_fullscreen:
        xor     r12d,r12d
.batch:
        ; Split exactly at the first glyph row so all 16 rows fit together.
        mov     ebp,[label_y]
        sub     ebp,r12d
        jg      .limit
        mov     ebp,[frame_h]
        sub     ebp,r12d
.limit:
        mov     ecx,BATCH
        cmp     ebp,ecx
        cmova   ebp,ecx
        mov     ecx,[frame_w]
        imul    ecx,ebp
        lea     rdi,[stripe]
        mov     eax,r13d
        rep stosd
        cmp     r12d,[label_y]
        jne     .upload
        mov     ecx,VIEW_W*16
        call    fill
        mov     edi,VIEW_W
        xor     esi,esi
        call    label_at
        lea     rsi,[frame]
        lea     rdi,[stripe]
        mov     eax,[frame_w]
        shr     eax,1
        sub     eax,VIEW_W/2
        lea     rdi,[rdi+rax*4]
        mov     eax,[frame_w]
        sub     eax,VIEW_W
        mov     edx,16
.copy:
        mov     ecx,VIEW_W
        rep movsd
        lea     rdi,[rdi+rax*4]
        dec     edx
        jnz     .copy
.upload:
        lea     rdx,[stripe]
        mov     r10d,r12d
        mov     r8d,ebp
        mov     esi,FULLSCREEN_UPLOAD
        call    fullscreen
        test    rax,rax
        jnz     leave_fullscreen
        add     r12d,ebp
        cmp     r12d,[frame_h]
        jb      .batch
        mov     esi,FULLSCREEN_PRESENT
        xor     edx,edx
        call    fullscreen
        test    rax,rax
        jnz     leave_fullscreen
        jmp     wait_event

fullscreen:
        mov     edi,SYSTEM_FULLSCREEN
        mov     eax,SYS_SYSTEM
        syscall
        ret

fill:
        lea     rdi,[frame]
        mov     eax,r13d
        rep stosd
        ret

; EDI = visible width, ESI = top of text, R14 = NUL-terminated name.
label_at:
        xor     ecx,ecx
.length:
        cmp     byte [r14+rcx],0
        je      .contrast
        inc     ecx
        jmp     .length
.contrast:
        shl     ecx,3
        sub     edi,ecx
        shr     edi,1
        movzx   eax,r13b
        mov     edx,r13d
        shr     edx,8
        movzx   edx,dl
        add     eax,edx
        mov     edx,r13d
        shr     edx,16
        add     eax,edx
        cmp     eax,128*3
        sbb     edx,edx
        and     edx,0xffffff
        mov     rcx,r14
        jmp     draw_text

exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall

caption db 'Rainbow',0
.end:
include '../common/text.inc'
include 'colors.inc'
