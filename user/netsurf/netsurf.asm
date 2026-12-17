; Native counterpart of programs/network/netsurf/netsurf.asm.
; The upstream download is a 32-bit package. Use a native distribution
; from the installation volume, or unpack a locally supplied ZIP.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/process.inc'
include '../common/system.inc'
include '../common/file-write.inc'

virtual at 0x100600000
record rb 64
signature rq 1
end virtual

start:
        cld
        mov     r15,rdi
        lea     r14,[locations]
.next:
        mov     r13,[r14]
        add     r14,8
        test    r13,r13
        jz      .package
        mov     rdi,r13
        call    stat_path
        test    eax,eax
        jnz     .next
        call    check_image
        jc      .incompatible
.run:
        mov     rsi,r13
        mov     rdx,r15
        call    start_checked
        test    rax,rax
        js      .failed
        xor     edi,edi
        jmp     exit
.package:
        lea     rdi,[archive]
        call    stat_path
        test    eax,eax
        jnz     .missing
        ; Never merge partial contents with a previous extraction.
        lea     rdi,[staging]
        call    stat_path
        cmp     eax,-3
        jne     .failed
        mov     edi,1
        lea     rsi,[staging]
        mov     eax,11
        syscall
        test    rax,rax
        jnz     .failed
        lea     rsi,[unzip]
        lea     rdx,[unpack]
        call    start_checked
        test    rax,rax
        js      .cleanup
        mov     rsi,rax
        mov     edi,11                  ; wait for this specific Unz child
        mov     eax,10
        syscall
        test    rax,rax
        jnz     .cleanup
        test    rdx,rdx
        jnz     .cleanup
        lea     r13,[staged_image]
        call    check_image
        jc      .wrong_image
        ; Validate imports and entry point before publishing. A suspended
        ; child never runs from the temporary path.
        mov     edi,PROCESS_SPAWN_SUSPENDED
        mov     rsi,r13
        mov     rdx,r15
        mov     eax,10
        syscall
        test    rax,rax
        js      .wrong_image
        mov     rbx,rax
        mov     rsi,rbx
        mov     edi,PROCESS_CHILD_CONTROL
        mov     edx,CHILD_TERMINATE
        mov     eax,10
        syscall
        test    rax,rax
        jnz     .cleanup
        mov     rsi,rbx
        mov     edi,11
        mov     eax,10
        syscall
        test    rax,rax
        jnz     .cleanup
        mov     edi,MUTATE_RENAME_LOCAL
        lea     rsi,[staging]
        lea     rdx,[install_dir]
        mov     eax,11
        syscall
        test    rax,rax
        jnz     .cleanup
        lea     r13,[installed]
        jmp     .run
.missing:
        lea     rsi,[missing]
        mov     edx,missing_len
        jmp     notify
.wrong_image:
        call    discard_stage
.incompatible:
        lea     rsi,[incompatible]
        mov     edx,incompatible_len
        jmp     notify
.cleanup:
        call    discard_stage
.failed:
        lea     rsi,[failed]
        mov     edx,failed_len
notify:
        mov     edi,SYSTEM_NOTIFY
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,1
exit:
        xor     eax,eax
        syscall
        ud2

; Reached only for the staging directory created by this invocation.
; A pre-existing staging tree is never reused or deleted.
discard_stage:
        mov     edi,MUTATE_TREE_REMOVE
        lea     rsi,[staging]
.step:
        mov     eax,11
        syscall
        mov     edi,MUTATE_TREE_STEP
        test    rax,rax
        jg      .step
        ret

stat_path:
        lea     rsi,[record]
        mov     eax,8
        syscall
        ret

start_checked:
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,10
        syscall
        ret

; Reject foreign images before publishing the directory. The native
; loader also validates the complete header, imports and entry point.
check_image:
        mov     rdi,r13
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      .bad
        mov     rdi,rax
        lea     rsi,[signature]
        mov     edx,8
        mov     eax,5
        syscall
        mov     rbx,rax
        mov     eax,6
        syscall
        cmp     rbx,8
        jne     .bad
        mov     rax,'K64APP01'
        cmp     [signature],rax
        jne     .bad
        clc
        ret
.bad:
        stc
        ret

locations dq installed,distribution,downloads,tmp_downloads,0
installed db '/NETSURF/NETSURF',0
distribution db '/KOLIBRIOS/NETSURF/NETSURF',0
downloads db '/DOWNLOADS/NETSURF/NETSURF',0
tmp_downloads db '/TMP0/1/DOWNLOADS/NETSURF/NETSURF',0
archive db '/NETSURF.ZIP',0
staging db '/NETSURF.NEW',0
staged_image db '/NETSURF.NEW/NETSURF',0
install_dir db '/NETSURF',0
unzip db '/PROGRAMS/UNZ.BIN',0
unpack db '-h -o /NETSURF.NEW /NETSURF.ZIP',0
missing db 'NetSurf needs a native /NETSURF.ZIP'
missing_len = $-missing
incompatible db 'NetSurf requires a native 64-bit image'
incompatible_len = $-incompatible
failed db 'NetSurf failed. Check /NETSURF.NEW'
failed_len = $-failed
