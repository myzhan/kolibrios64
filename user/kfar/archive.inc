; Native replacement for the KFar_Arc ZIP interface. Keep Unz's central
; directory, Unicode path, local-header, inflate and CRC checks intact.
; The modal browser owns the table until far_zip_close.
macro zip_save_regs
        push rbx
        push rbp
        push r12
        push r13
        push r14
        push r15
end macro
macro zip_restore_regs
        pop r15
        pop r14
        pop r13
        pop r12
        pop rbp
        pop rbx
        ret
end macro

; SysV (archive, destination, media generation, table **), returns count.
far_zip_open:
        zip_save_regs
        push rcx
        mov [zip_generation],rdx
        mov byte [output_explicit],1
        mov dword [archive_fd],-1
        mov r8,rsi
        mov rsi,rdi
        lea rdi,[archive_path]
        call .copy
        mov rsi,r8
        lea rdi,[output_path]
        call .copy
        call zip_open
        pop rcx
        test eax,eax
        jnz .out
        mov rax,[members]
        mov [rcx],rax
        mov eax,[entry_count]
.out:
        zip_restore_regs
.copy:
        lodsb
        stosb
        test al,al
        jnz .copy
        ret

far_zip_check:
        cmp edi,[entry_count]
        jae zip_error
        zip_save_regs
        mov [password],rsi
        mov eax,edi
        call member_at
        call zip_check_password
        zip_restore_regs

far_zip_forget:
        jmp zip_clear_keys

far_zip_extract:
        cmp edi,[entry_count]
        jae zip_error
        zip_save_regs
        mov eax,edi
        call member_at
        call zip_extract
        zip_restore_regs

far_zip_close:
        mov dword [entry_count],0
        jmp zip_close

; KFar always supplies the other panel's directory.
zip_default_output:
        ret
bad_archive db 0

; Unz normally owns the whole heap. Insert its table between the directory
; name pools and the canvas instead. Guard every mutation except ABORT
; against a stale removable medium.
zip_service:
        cmp eax,SYS_SYSTEM
        je .allocate
        cmp eax,SYS_MUTATE
        jne .dispatch
        cmp edi,9
        je .dispatch
        bts rdi,MUTATE_CHECK_MEDIA_BIT
        mov r8,[zip_generation]
.dispatch:
if defined KFAR_ZIP_HOST
        jmp zip_fixture
else
        syscall
        ret
end if
.allocate:
        cmp edi,SYSTEM_HEAP_RESIZE
        jne zip_error
        mov edi,esi
        push rbp
        mov rbp,rsp
        and rsp,-16
        call far_zip_space
        mov rsp,rbp
        pop rbp
        ret

macro syscall
        call zip_service
end macro
include '../unz/zip.inc'
include '../unz/zip64.inc'
include '../unz/names.inc'
include '../unz/extract.inc'
include '../miniunz/crypt.inc'
include '../unz/password-check.inc'
purge syscall
INFLATE_ZLIB = 0
include '../common/inflate.inc'
include '../common/crc32-table.inc'
