; Model the codec verbs for one selector or mixer between ADC and pins.
format pe64 efi
entry start
section '.text' code readable executable
include '../../kernel/fasm2_compat.inc'
include '../../kernel/app/api.inc'
include '../../user/common/system.inc'
FS_EIO = -9
HDA_GET_PARAMETER = 0f0000h
HDA_GET_CONNECTION = 0f0200h
HDA_GET_PIN_DEFAULT = 0f1c00h
HDA_SET_CONNECTION = 070100h
HDA_SET_AMP = 030000h
HDA_SET_PIN = 070700h
include '../../kernel/drivers/audio/hda-input-route.inc'
include '../../kernel/drivers/audio/hda-input-pin.inc'

start:
        sub     rsp,40
        mov     r13d,PCM_CAPTURE_LINE
        ; Route 3 -> mic 4 / line 5. Pin 4 must never substitute for 5.
        call    find
        cmp     eax,1
        jne     failed
        cmp     dword [hda_capture_pin],5
        jne     failed
        call    hda_input_apply
        test    eax,eax
        jnz     failed
        cmp     byte [selector],1
        jne     failed
        call    hda_input_restore
        test    eax,eax
        jnz     failed
        cmp     byte [selector],0
        jne     failed
        mov     byte [stuck],1
        call    find
        cmp     eax,1
        jne     failed
        call    hda_input_apply
        cmp     eax,FS_EIO
        jne     failed
        call    hda_input_restore
        mov     byte [stuck],0
        ; Output path owns this widget. Neither a selector nor a mixer
        ; may be changed when it is feeding a live playback pin.
        mov     word [hda_route_input+6],1
        call    miss
        mov     dword [widget],020010bh
        call    miss
        mov     word [hda_route_input+6],0
        mov     dword [hda_speaker],5
        call    miss
        mov     dword [hda_speaker],0
        mov     dword [amp_caps],7
        call    miss
        mov     dword [amp_caps],80000007h
        mov     word [last],8004h       ; backward range
        call    miss
        mov     word [last],8005h       ; long range 4..5
        call    find
        cmp     eax,1
        jne     failed
        call    hda_input_apply
        test    eax,eax
        jnz     failed
        cmp     dword [amps],07078080h
        jne     failed
        call    verify_restore
        mov     r13d,PCM_CAPTURE_MIC
        call    find
        cmp     eax,1
        jne     failed
        call    hda_input_apply
        test    eax,eax
        jnz     failed
        cmp     dword [amps],80800707h
        jne     failed
        call    verify_restore
        ; Model a mixer that acknowledges but ignores a right-side mute.
        mov     byte [stuck],1
        call    find
        cmp     eax,1
        jne     failed
        call    hda_input_apply
        cmp     eax,FS_EIO
        jne     failed
        call    verify_restore
        mov     byte [stuck],0
        ; A line-in pin must stay unbiased even if the pin advertises
        ; microphone bias and firmware had already selected it.
        mov     r13d,PCM_CAPTURE_LINE
        call    find
        cmp     eax,1
        jne     failed
        mov     byte [hda_capture_ctl],24h
        call    hda_input_pin_enable
        test    eax,eax
        jnz     failed
        cmp     byte [pin_ctl],20h
        jne     failed
        cmp     word [pin_gain],0909h
        jne     failed
        call    restore_pin
        mov     r13d,PCM_CAPTURE_MIC
        lea     r12,[bias_cases]
.bias:
        movzx   eax,byte [r12]
        shl     eax,8
        or      eax,20h
        mov     [pin_caps],eax
        mov     al,[r12+1]
        mov     [hda_capture_ctl],al
        call    find
        cmp     eax,1
        jne     failed
        call    hda_input_pin_enable
        test    eax,eax
        jnz     failed
        mov     al,[r12+2]
        cmp     [pin_ctl],al
        jne     failed
        cmp     word [pin_gain],0909h
        jne     failed
        call    restore_pin
        add     r12,3
        cmp     byte [r12],0ffh
        jne     .bias
        ; A timeout after changing gain still requires full rollback.
        mov     byte [pin_error],1
        call    hda_input_pin_enable
        cmp     eax,FS_EIO
        jne     failed
        mov     byte [pin_error],0
        call    restore_pin
        ; Mono pin has no right amplifier. Preserve that register.
        and     dword [hda_input_pin_wcaps],not 1
        call    hda_input_pin_enable
        test    eax,eax
        jnz     failed
        cmp     word [pin_gain],8309h
        jne     failed
        call    restore_pin
        mov     eax,33
        jmp     finish
restore_pin:
        sub     rsp,40
        call    hda_input_pin_restore
        add     rsp,40
        test    eax,eax
        jnz     failed
        cmp     word [pin_gain],8384h
        jne     failed
        mov     al,[hda_capture_ctl]
        cmp     [pin_ctl],al
        jne     failed
        ret
bias_cases:
        ; VREF mask, saved firmware control, expected input control
        db 32h,0,24h, 32h,21h,21h, 22h,0,21h, 20h,0,25h
        db 05h,22h,20h, 00h,0,20h, 12h,25h,24h, 0ffh
failed:
        mov     eax,34
finish:
        out     0f4h,eax
        hlt
verify_restore:
        sub     rsp,40
        call    hda_input_restore
        add     rsp,40
        test    eax,eax
        jnz     failed
        cmp     dword [amps],12218304h
        jne     failed
        ret
miss:
        sub     rsp,40
        call    find
        add     rsp,40
        test    eax,eax
        jnz     failed
        ret
find:
        mov     esi,3
        jmp     hda_capture_route

hda_verb:
        cmp     ecx,3
        je      .route
        cmp     ecx,4
        jb      failed
        cmp     ecx,5
        ja      failed
        mov     eax,040000bh
        cmp     edx,HDA_GET_PARAMETER+9
        je      .ok
        mov     eax,80001209h
        cmp     edx,HDA_GET_PARAMETER+0dh
        je      .ok
        movzx   eax,byte [pin_gain]
        cmp     edx,0a2000h
        je      .ok
        movzx   eax,byte [pin_gain+1]
        cmp     edx,0a0000h
        je      .ok
        mov     eax,edx
        and     eax,0fff00h
        cmp     eax,HDA_SET_PIN
        je      .control
        and     eax,0fc000h
        cmp     eax,HDA_SET_AMP+4000h
        je      .pin_amp
        mov     eax,[pin_caps]
        cmp     edx,HDA_GET_PARAMETER+0ch
        je      .ok
        cmp     edx,0f0700h
        je      .ok
        cmp     edx,HDA_GET_PIN_DEFAULT
        jne     failed
        mov     eax,0a00000h
        cmp     ecx,4
        je      .ok
        mov     eax,0800000h
        jmp     .ok
.pin_amp:
        test    edx,2000h
        jz      .right_pin
        mov     byte [pin_gain],dl
.right_pin:
        test    edx,1000h
        jz      .ok
        mov     byte [pin_gain+1],dl
        jmp     .ok
.control:
        mov     [pin_ctl],dl
        cmp     byte [pin_error],0
        je      .ok
        stc
        ret
.route:
        mov     eax,[widget]
        cmp     edx,HDA_GET_PARAMETER+9
        je      .ok
        mov     eax,[amp_caps]
        cmp     edx,HDA_GET_PARAMETER+0dh
        je      .ok
        mov     eax,82h
        cmp     edx,HDA_GET_PARAMETER+0eh
        je      .ok
        mov     eax,4
        cmp     edx,HDA_GET_CONNECTION
        je      .ok
        movzx   eax,[last]
        cmp     edx,HDA_GET_CONNECTION+1
        je      .ok
        movzx   eax,[selector]
        cmp     edx,0f0100h
        je      .ok
        mov     eax,edx
        and     eax,0fff00h
        cmp     eax,HDA_SET_CONNECTION
        jne     .amp
        cmp     byte [stuck],0
        jne     .ok
        mov     [selector],dl
        jmp     .ok
.amp:
        lea     r8,[amps]
        cmp     eax,0a2000h
        je      .get
        cmp     eax,0a0000h
        jne     .set
        inc     r8
.get:
        movzx   ecx,dl
        cmp     ecx,1
        ja      failed
        movzx   eax,byte [r8+rcx*2]
        jmp     .ok
.set:
        and     eax,0fc000h
        cmp     eax,HDA_SET_AMP+4000h
        jne     failed
        mov     ecx,edx
        shr     ecx,8
        and     ecx,15
        cmp     ecx,1
        ja      failed
        test    edx,2000h
        jz      .right
        mov     [r8+rcx*2],dl
.right:
        test    edx,1000h
        jz      .ok
        cmp     dl,80h
        jne     .write
        cmp     byte [stuck],0
        jne     .ok
.write:
        mov     [r8+rcx*2+1],dl
.ok:
        clc
        ret

section '.data' data readable writeable
include '../../kernel/drivers/audio/hda-input-state.inc'
hda_first_node dd 2
hda_end_node dd 6
hda_group dd 1
hda_speaker dd 0
hda_headphone dd 0
hda_capture_pin dd 0
hda_capture_ctl db 0
hda_route_input rw 128
widget dd 0300101h
amp_caps dd 80000007h
amps dd 12218304h
selector db 0
stuck db 0
last dw 5
pin_ctl db 0
pin_error db 0
pin_gain dw 8384h
pin_caps dd 3220h
