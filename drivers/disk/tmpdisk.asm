; KolibriOS drivers/disk/tmpdisk.asm (CleverMouse), API version 1.
; The kernel owns the sparse FAT32 media, including across service unload.
define DRIVER_SEPARATE_STATUS 1
include '../service.inc'
include '../../user/common/tmpdisk.inc'

service_name db 'tmpdisk',0

service_proc:
        xor     edx,edx
        mov     eax,1                    ; invalid request
        mov     rcx,[rdi+DRIVER_REQUEST_CODE]
        test    rcx,rcx
        jz      .version
        cmp     rcx,1
        je      .create
        cmp     rcx,2
        jne     .out
        cmp     qword [rdi+DRIVER_REQUEST_INPUT_BYTES],1
        jne     .out
        movzx   edx,byte [rdi+DRIVER_REQUEST_DATA]
        mov     esi,TMPDISK_REMOVE
        jmp     .invoke
.version:
        cmp     qword [rdi+DRIVER_REQUEST_OUTPUT_BYTES],4
        jb      .out
        mov     dword [rsi],1
        mov     edx,4
        xor     eax,eax
.out:
        ret
.create:
        cmp     qword [rdi+DRIVER_REQUEST_INPUT_BYTES],5
        jne     .out
        movzx   edx,byte [rdi+DRIVER_REQUEST_DATA+4]
        mov     r10d,[rdi+DRIVER_REQUEST_DATA]
        mov     eax,2
        cmp     edx,10
        jae     .done
        mov     eax,3
        cmp     r10d,TMPDISK_MAX_MIB*TMPDISK_SECTORS_MIB
        ja      .done
        inc     eax
        cmp     r10d,TMPDISK_MIN_SECTORS
        jb      .done
        mov     esi,TMPDISK_CREATE_SECTORS
.invoke:
        mov     edi,SYSTEM_TMPDISK
        mov     eax,SYS_SYSTEM
        syscall
        test    eax,eax
        jz      .done
        cmp     eax,-12                  ; EBUSY, volume still in use
        je      .done
        cmp     eax,-1                   ; EINVAL (ID), ENOENT, EEXIST
        je      .bad_id
        cmp     eax,-3
        je      .bad_id
        cmp     eax,-4
        je      .bad_id
        mov     eax,5                    ; allocation or format failed
        jmp     .done
.bad_id:
        mov     eax,2
.done:
        xor     edx,edx
        ret
