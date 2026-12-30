; Native programs/system/loaddrv. Report results on the debug board
; even when launched by Run. -u NAME unloads an existing service.
use64
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/process.inc'
include '../common/system.inc'
include '../common/drivers.inc'
include '../common/debuglog.inc'
virtual at 0x100600000
info      rb DRIVER_INFO_SIZE
qualified rb base_end-base_dir
target    rb PROCESS_PATH_BYTES
end virtual

start:
        cld
        mov     rsi,rdi
        test    rsi,rsi
        jz      .usage
        call    skip_spaces
        cmp     byte [rsi],0
        je      .usage
        xor     r13d,r13d
        cmp     word [rsi],'-u'
        jne     .target
        cmp     byte [rsi+2],' '
        je      .remove
        cmp     byte [rsi+2],9
        jne     .target
.remove:
        inc     r13d
        add     rsi,3
        call    skip_spaces
.target:
        call    read_target
        jc      .usage
        test    r13d,r13d
        jz      .load
        cmp     byte [rsi],0
        jne     .usage
        xor     esi,esi
        mov     ebx,DRIVER_SERVICE_LIMIT+1
.next:
        mov     edi,SYSTEM_DRIVER_INFO
        lea     rdx,[info]
        mov     r10d,DRIVER_INFO_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .unload_error
        cmp     byte [info+DRIVER_INFO_NAME],0
        je      .advance
        lea     rsi,[target]
        lea     rdi,[info+DRIVER_INFO_NAME]
        mov     ecx,16
.compare:
        lodsb
        scasb
        jne     .advance
        test    al,al
        jz      .unload
        loop    .compare
.advance:
        mov     rsi,qword [info+DRIVER_INFO_NEXT]
        test    rsi,rsi
        jz      .unload_error
        dec     ebx
        jnz     .next
        jmp     .unload_error
.unload:
        mov     rsi,qword [info+DRIVER_INFO_HANDLE]
        mov     edi,SYSTEM_DRIVER_UNLOAD
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .unload_error
        lea     rsi,[unloaded]
        mov     edx,unload_error-unloaded
        jmp     .success
.load:
        mov     rdx,rsi
        lea     rsi,[target]
        cmp     byte [rdx],0
        jne     .arguments
        xor     edx,edx
        cmp     byte [rsi],'/'
        je      .path
        mov     edi,SYSTEM_DRIVER_LOAD
        jmp     .request
.arguments:
        cmp     byte [rsi],'/'
        je      .path
        ; The by-name service does not accept arguments. Build its exact
        ; canonical path only for a simple name. The kernel still checks
        ; allowed characters, service roots and the registration name.
        cmp     ebx,15
        ja      .error
        mov     ecx,ebx
        mov     rdi,rsi
        mov     al,'/'
        repne   scasb
        je      .error
        mov     dword [rsi+rbx],'.SYS'
        mov     byte [rsi+rbx+4],0
        lea     rsi,[base_dir]
        lea     rdi,[qualified]
        mov     ecx,base_end-base_dir
        rep     movsb
        lea     rsi,[qualified]
.path:
        mov     edi,SYSTEM_DRIVER_LOAD_PATH
.request:
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     .error
        lea     rsi,[loaded]
        mov     edx,unloaded-loaded
.success:
        xor     ebx,ebx
        jmp     .log
.unload_error:
        lea     rsi,[unload_error]
        mov     edx,failed-unload_error
        jmp     .fail
.error:
        lea     rsi,[failed]
        mov     edx,msg_end-failed
        jmp     .fail
.usage:
        lea     rsi,[usage]
        mov     edx,msg_end-usage
.fail:
        mov     ebx,1
.log:
        mov     edi,SYSTEM_DEBUG_WRITE
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,ebx
        xor     eax,eax
        syscall
        ud2

; Consume just the name or path. The remainder of the argument page is
; passed verbatim, including any embedded spaces, quotes or # characters.
read_target:
        lea     rdi,[target]
        xor     ebx,ebx
        xor     edx,edx
        cmp     byte [rsi],34
        jne     .next
        mov     dl,34
        inc     rsi
.next:
        lodsb
        test    al,al
        jz      .end
        cmp     al,34
        je      .quote
        test    dl,dl
        jnz     .store
        cmp     al,' '
        je      .done
        cmp     al,9
        je      .done
.store:
        cmp     ebx,PROCESS_PATH_BYTES-1
        jae     .invalid
        stosb
        inc     ebx
        jmp     .next
.quote:
        test    dl,dl
        jz      .invalid
        cmp     byte [rsi],0
        je      .done
        cmp     byte [rsi],' '
        je      .done
        cmp     byte [rsi],9
        jne     .invalid
        jmp     .done
.end:
        test    dl,dl
        jnz     .invalid
        dec     rsi
.done:
        test    ebx,ebx
        jz      .invalid
        mov     byte [rdi],0
        call    skip_spaces
        clc
        ret
.invalid:
        stc
        ret

skip_spaces:
        cmp     byte [rsi],' '
        je      .skip
        cmp     byte [rsi],9
        jne     .done
.skip:
        inc     rsi
        jmp     skip_spaces
.done:
        ret

base_dir db '/SYS/DRIVERS/'
base_end:
loaded db 'I: LoadDrv: Driver loaded well',13,10
unloaded db 'I: LoadDrv: Driver unloaded',13,10
unload_error db 'E: LoadDrv: Error unloading driver',13,10
failed db 'E: LoadDrv: Error loading driver',13,10
usage db 'I: Usage: loaddrv <driver_name>',13,10
      db 'I: Driver must be stored as /sys/drivers/<driver_name>.sys',13,10
      db 'I: <driver_name> must be w/o extension and it is case-sensitive',13,10
      db 'I: loaddrv <name or driver path> [arguments] or loaddrv -u <name>',13,10
msg_end:
