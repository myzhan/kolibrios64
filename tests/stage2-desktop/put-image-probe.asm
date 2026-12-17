use64
include '../../user/common/screen.inc'
include '../../user/common/events.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

virtual at 0x100600000
colors rd 256
stage rb 1
end virtual

macro image tag,source,width,height,x,y,depth,delta,palette,status
        mov     byte [stage],tag
        mov     edi,SYSTEM_PUT_IMAGE
        mov     rsi,source
        mov     edx,(width shl 16) or height
        mov     r10d,(x shl 16) or y
        mov     r8,palette
        mov     r9,(((delta) and 0xffffffff) shl IMAGE_ROW_DELTA_SHIFT) or depth
        mov     eax,13
        syscall
        cmp     rax,status
        jne     report
end macro

start:
        mov     byte [stage],'P'
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,320 or (200 shl 16)
        mov     edx,110 or (110 shl 16)
        xor     r10d,r10d
        mov     eax,13
        syscall
        test    rax,rax
        jnz     report
        lea     rdi,[colors]
        xor     ecx,ecx
.palette:
        imul    eax,ecx,0x10101
        xor     eax,0xfabc1234
        stosd
        inc     ecx
        cmp     ecx,256
        jb      .palette

        image '1',pixels,11,3,8,10,1,3,colors,0
        image '2',pixels,11,3,8,20,2,3,colors,0
        image '3',pixels,11,3,8,30,4,3,colors,0
        image '4',pixels,11,3,8,40,8,3,colors,0
        image '5',pixels,11,3,8,50,9,3,-1,0
        image '6',pixels,11,3,8,60,15,3,-1,0
        image '7',pixels,11,3,8,70,16,3,-1,0
        image '8',pixels,11,3,8,80,24,3,-1,0
        image '9',pixels,11,3,8,90,32,3,-1,0
        image 'A',pixels,11,3,313,198,4,3,colors,0
        image 'B',pixels+72,11,3,8,100,24,-69,-1,0
        image 'C',pixels,11,3,8,10,3,0,colors,-1
        image 'D',pixels,0,3,8,10,8,0,colors,-1
        image 'E',pixels,11,3,8,10,8,0,0x100800000-1023,-11
        ; The final row faults: the first two rows must remain untouched.
        image 'F',0x100800000-22,11,3,8,10,8,0,colors,-11
        image 'G',pixels,11,3,320,0,24,0,0,0
        mov     byte [stage],'0'
report:
        xor     edi,edi
        lea     rsi,[result]
        lea     rdx,[stage]
        mov     r10d,1
        mov     eax,11
        syscall
.wait:
        mov     edi,EVENT_KEY
        mov     esi,100
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_KEY
        jz      .wait
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2
result db '/RESULT.TXT',0
pixels:
repeat 160
        db ((%-1)*37+13) and 255
end repeat
