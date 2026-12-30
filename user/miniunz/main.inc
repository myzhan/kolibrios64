include '../common/console.inc'

native_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        syscall
        ret

start:
        cld
        and     rsp,-16
        call    miniunz_options
        test    eax,eax
        js      usage
        cmp     eax,2
        je      .parsed
        mov     edi,eax
        jmp     terminate
.parsed:
        mov     dword [archive_fd],-1
        mov     byte [output_explicit],1
        call    zip_open
        test    eax,eax
        jz      .open
        ; As in MiniUnz, try the exact name first, then append .zip.
        lea     rdi,[archive_path]
        mov     ecx,PATH_BYTES-4
        xor     eax,eax
        repne scasb
        jne     .invalid
        mov     dword [rdi-1],'.zip'
        mov     byte [rdi+3],0
        call    zip_open
        test    eax,eax
        jz      .open
.invalid:
        lea     rsi,[bad_archive]
        jmp     fail
.open:
        cmp     byte [list_only],0
        jne     list_archive
        call    zip_filter_members
        test    eax,eax
        jnz     .missing
        call    zip_check_output
        test    eax,eax
        jnz     .failed
        call    zip_extract_batch
        test    eax,eax
        jnz     .failed
        jmp     success
.missing:
        lea     rsi,[not_found]
        jmp     fail
.failed:
        lea     rsi,[failed]
        jmp     fail

usage:
        lea     rsi,[help]
fail:
        call    print
error:
        mov     edi,1
        jmp     terminate
success:
        xor     edi,edi
terminate:
        mov     eax,SYS_EXIT
        syscall
        ud2

; Do not send archive control characters to the terminal.
print_path:
        lea     rdi,[local_name]
.copy:
        lodsb
        test    al,al
        jz      .done
        cmp     al,32
        jb      .replace
        cmp     al,127
        jne     .store
.replace:
        mov     al,'?'
.store:
        stosb
        jmp     .copy
.done:
        stosb
        lea     rsi,[local_name]
print:
        xor     edx,edx
.count:
        cmp     byte [rsi+rdx],0
        je      .send
        inc     edx
        jmp     .count
.send:
        test    edx,edx
        jz      .done
        mov     edi,CONSOLE_WRITE
        xor     r10d,r10d
        mov     eax,SYS_CONSOLE
        syscall
        test    rax,rax
        jle     error
        add     rsi,rax
        sub     rdx,rax
        jmp     .send
.done:
        ret

; Called after zip_target has checked the entire decoded name, even in
; -e mode. Return zero to extract, one to skip, or -1 on failure.
mini_prepare:
        mov     byte [replace_this],0
        cmp     byte [flatten],0
        je      .keep
        cmp     byte [rbp+member_dir],0
        jne     .skip
        mov     rsi,rdi
.basename:
        cmp     rsi,r15
        jbe     .keep
        cmp     byte [rsi-1],'/'
        je      .move
        dec     rsi
        jmp     .basename
.move:
        mov     rcx,rdi
        sub     rcx,rsi
        inc     ecx
        mov     rdi,r15
        rep     movsb
.keep:
        cmp     byte [rbp+member_dir],0
        jne     .ok
        lea     rsi,[target]
        lea     rdi,[archive_path]
        call    zip_name_equal
        test    eax,eax
        jz      zip_error
        lea     rdi,[target]
        lea     rsi,[stat_buffer]
        mov     eax,SYS_STAT
        syscall
        test    rax,rax
        js      .ok
        test    byte [stat_buffer+8],0x10
        jnz     zip_error
        cmp     byte [overwrite],0
        jne     .replace
        lea     rsi,[replace_prompt]
        call    print
        lea     rsi,[target]
        call    print_path
        lea     rsi,[choices]
        call    print
.read:
        mov     edi,CONSOLE_READ
        lea     rsi,[answer]
        mov     edx,1
        xor     r10d,r10d
        mov     eax,SYS_CONSOLE
        syscall
        cmp     eax,1
        jne     zip_error
        mov     al,[answer]
        cmp     al,27
        je      zip_error
        or      al,32
        cmp     al,'y'
        je      .yes
        cmp     al,'n'
        je      .no
        cmp     al,'a'
        jne     .read
        mov     byte [overwrite],1
.yes:
        lea     rsi,[newline]
        call    print
.replace:
        mov     byte [replace_this],1
.ok:
        xor     eax,eax
        ret
.no:
        lea     rsi,[newline]
        call    print
.skip:
        mov     eax,1
        ret

mini_committed:
        lea     rsi,[extracting]
        call    print
        lea     rsi,[target]
        call    print_path
        lea     rsi,[newline]
        call    print
        xor     eax,eax
        ret

help db 'Usage: miniunz [-exvlo] [-p password] file.zip [member] [-d directory]',10
     db '-e flatten paths, -x retain paths, -v/-l list, -o overwrite',10,0
bad_archive db 'MiniUnz: cannot open ZIP archive.',10,0
failed db 'MiniUnz: extraction failed. Check member, password and destination.',10,0
not_found db 'MiniUnz: member not found.',10,0
replace_prompt db 'Replace ',0
choices db '? [y]es, [n]o, [a]ll: ',0
extracting db 'Extracting ',0
newline db 10,0

include 'list.inc'
include 'core.inc'
