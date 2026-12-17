; SPDX-License-Identifier: GPL-2.0-or-later
; Native port of programs/develop/libraries/dll/{dll.asm,dll.inc}.
; (C) KolibriOS team (original dll.inc), (C) 2020-2022 Coldy.
; The kernel owns K64APP01 startup imports. These functions implement
; the explicit, runtime import table used after application startup.
use64
include '../common/library.inc'
include '../common/process.inc'
include '../common/console.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,6,image_end-base,image_end-base,0,code_start-base
        dd dll.Load-base,load_name-base
        dd dll.Link-base,link_name-base
        dd dll.GetProcAddress-base,sym_name-base
        dd dll.LoadLibrary-base,loadlib_name-base
        dd dll.Close-base,close_name-base
        dd dll.Unload-base,unload_name-base
load_name db 'dll_load',0
link_name db 'dll_link',0
sym_name db 'dll_sym',0
loadlib_name db 'dll_loadlib',0
close_name db 'dll_close',0
unload_name db 'dll_unload',0
code_start:
ERROR_LIBRARY_NOT_LOAD = 0x100
ERROR_ENTRY_NOT_FOUND = 0x101
MODULE_BYTES = 24
IMPORT_BYTES = 16

; For each import group call LoadLibrary, then Link. Keep committed
; groups separate from the current one until the whole group resolves.
dll.Load:
        push    rbx
        push    r12
        push    r13
        mov     rbx,rdi
        mov     r12,rdi
.next_lib:
        cmp     qword [rbx],0
        je      .success
        cmp     qword [rbx+16],0
        jne     .fail_load
        mov     rdi,[rbx+8]
        call    dll.LoadLibrary
        test    rax,rax
        jz      .fail_load
        mov     r13,rax
        mov     rdi,rax
        mov     rsi,[rbx]
        call    dll.Link
        test    eax,eax
        jnz     .fail_link
        mov     [rbx+16],r13
        add     rbx,MODULE_BYTES
        jmp     .next_lib
.fail_link:
        mov     rdi,r13
        call    dll.Close
        mov     r13d,ERROR_ENTRY_NOT_FOUND
        jmp     .undo
.fail_load:
        mov     r13d,ERROR_LIBRARY_NOT_LOAD
.undo:
        cmp     rbx,r12
        je      .out
        sub     rbx,MODULE_BYTES
        mov     rdi,rbx
        call    dll.Release
        jmp     .undo
.success:
        xor     r13d,r13d
.out:
        mov     eax,r13d
        pop     r13
        pop     r12
        pop     rbx
        ret

; Original dll.Link stops at the first missing name. Stage resolved
; qwords on the caller's stack so failures never publish a partial table.
dll.Link:
        push    rbx
        push    r12
        push    r13
        sub     rsp,LIBRARY_MAX_IMPORTS*8
        mov     rbx,rdi
        mov     r12,rsi
        xor     r13d,r13d
.next:
        mov     rsi,[r12]
        test    rsi,rsi
        jz      .commit
        cmp     r13d,LIBRARY_MAX_IMPORTS
        jae     .failed
        mov     rdi,rbx
        call    dll.GetProcAddress
        test    rax,rax
        jz      .failed
        mov     [rsp+r13*8],rax
        inc     r13d
        add     r12,IMPORT_BYTES
        jmp     .next
.failed:
        mov     eax,ERROR_ENTRY_NOT_FOUND
        jmp     .out
.commit:
        xor     eax,eax
        test    r13d,r13d
        jz      .out
.copy:
        dec     r13d
        sub     r12,IMPORT_BYTES
        mov     rdx,[rsp+r13*8]
        mov     [r12+8],rdx
        test    r13d,r13d
        jnz     .copy
.out:
        add     rsp,LIBRARY_MAX_IMPORTS*8
        pop     r13
        pop     r12
        pop     rbx
        ret

; Let the kernel resolve named and forwarded exports without exposing
; the backing module address. Preserve the original null failure result.
dll.GetProcAddress:
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,PROCESS_LIBRARY_RESOLVE_NAME
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jns     .done
        xor     eax,eax
.done:
        ret

dll.LoadLibrary:
        push    rbx
        sub     rsp,PROCESS_PATH_BYTES
        test    rdi,rdi
        jz      .fail
        mov     rsi,rdi
        cmp     byte [rsi],'/'
        je      .do_load
        cmp     byte [rsi],0
        je      .fail
        mov     dword [rsp],'/LIB'
        mov     byte [rsp+4],'/'
        mov     ecx,5
        xor     edx,edx
.read:
        lodsb
        test    al,al
        jz      .suffix
        cmp     ecx,PROCESS_PATH_BYTES-1
        jae     .fail
        cmp     al,'/'
        je      .fail
        cmp     al,92
        je      .fail
        cmp     al,'.'
        jne     .case
        inc     edx
.case:
        cmp     al,'a'
        jb      .store
        cmp     al,'z'
        ja      .store
        sub     al,32
.store:
        mov     byte [rsp+rcx],al
        inc     ecx
        jmp     .read
.suffix:
        test    edx,edx
        jnz     .path
        cmp     ecx,PROCESS_PATH_BYTES-5
        ja      .fail
        mov     dword [rsp+rcx],'.K64'
        add     ecx,4
.path:
        mov     byte [rsp+rcx],0
        mov     rsi,rsp
.do_load:
        mov     edi,PROCESS_LIBRARY_OPEN
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     .fail
        mov     rbx,rax
        mov     rsi,rax
        xor     edx,edx
        mov     r10,rsp
        mov     r8d,LIBRARY_NAME_BYTES
        mov     edi,PROCESS_LIBRARY_EXPORT_NAME
        mov     eax,SYS_PROCESS
        syscall
        cmp     eax,8
        jne     .done
        cmp     dword [rsp],'lib_'
        jne     .done
        cmp     dword [rsp+4],'init'
        jne     .done
        ; Only lib_init is an initializer. Other lib_* exports may be data.
        mov     rdi,rbx
        mov     rsi,rsp
        call    dll.GetProcAddress
        test    rax,rax
        jz      .bad_init
        call    rax
        test    eax,eax
        jz      .done
.bad_init:
        mov     rdi,rbx
        call    dll.Close
.fail:
        xor     ebx,ebx
.done:
        mov     rax,rbx
        add     rsp,PROCESS_PATH_BYTES
        pop     rbx
        ret

dll.Close:
        mov     rsi,rdi
        mov     edi,PROCESS_LIBRARY_CLOSE
        mov     eax,SYS_PROCESS
        syscall
        ret

dll.Release:
        mov     rdx,[rdi]
.clear:
        cmp     qword [rdx],0
        je      .close
        mov     qword [rdx+8],0
        add     rdx,IMPORT_BYTES
        jmp     .clear
.close:
        xor     esi,esi
        xchg    rsi,[rdi+16]
        mov     rdi,rsi
        jmp     dll.Close

dll.Unload:
        push    rbx
        mov     rbx,rdi
.next:
        cmp     qword [rbx],0
        je      .done
        cmp     qword [rbx+16],0
        je      .skip
        mov     rdi,rbx
        call    dll.Release
.skip:
        add     rbx,MODULE_BYTES
        jmp     .next
.done:
        pop     rbx
        ret

times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES
