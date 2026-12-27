; Master controls from drivers/audio/ac97.asm and programs/media/volume.
; The native PCM engine owns the shared level, persistence and notifications.
include '../service.inc'
include '../../user/common/sound-service.inc'
service_name db 'SOUND',0

service_proc:
        mov     eax,-1
        mov     rcx,[rdi+DRIVER_REQUEST_CODE]
        cmp     rcx,SOUND_SET_MASTER
        je      .set
        cmp     qword [rdi+DRIVER_REQUEST_INPUT_BYTES],0
        jne     .out
        cmp     qword [rdi+DRIVER_REQUEST_OUTPUT_BYTES],4
        jne     .out
        cmp     rcx,SOUND_VERSION
        je      .version
        cmp     rcx,SOUND_GET_POSITION
        je      .position
        cmp     rcx,SOUND_GET_MASTER
        jne     .out
        push    rsi
        mov     edi,SYSTEM_PCM_VOLUME
        mov     esi,PCM_VOLUME_GET
        mov     eax,SYS_SYSTEM
        syscall
        pop     rsi
        test    rax,rax
        js      .out
        mov     rcx,rax
        shr     rcx,32
        jz      .level
        xor     eax,eax             ; stock Volume sets the bottom step on mute
.level:
        sub     eax,PCM_VOLUME_MAX
        imul    eax,SOUND_STEP
        mov     [rsi],eax
        mov     eax,4
.out:
        ret
.version:
        mov     dword [rsi],SOUND_API_VERSION
        mov     eax,4
        ret
.position:
        push    rsi
        mov     edi,SYSTEM_PCM_POSITION
        mov     eax,SYS_SYSTEM
        syscall
        pop     rsi
        test    eax,eax
        js      .out
        mov     [rsi],eax
        mov     eax,4
        ret
.set:
        cmp     qword [rdi+DRIVER_REQUEST_INPUT_BYTES],4
        jne     .out
        cmp     qword [rdi+DRIVER_REQUEST_OUTPUT_BYTES],0
        jne     .out
        ; Clamp before negating, including INT_MIN. Round to the nearest
        ; of the eleven levels in the original volume panel.
        mov     eax,[rdi+DRIVER_REQUEST_DATA]
        xor     edx,edx
        test    eax,eax
        cmovg   eax,edx
        mov     ecx,-PCM_VOLUME_MAX*SOUND_STEP
        cmp     eax,ecx
        cmovl   eax,ecx
        neg     eax
        add     eax,SOUND_STEP/2
        mov     ecx,SOUND_STEP
        div     ecx
        mov     edx,PCM_VOLUME_MAX
        sub     edx,eax
        xor     r10d,r10d
        mov     esi,PCM_VOLUME_SET
        mov     edi,SYSTEM_PCM_VOLUME
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .out
        xor     eax,eax
        ret
