; Native command interpreter for KolibriOS. The UI is provided by Terminal.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

include '../common/console.inc'
include '../common/system.inc'
include '../common/drivers.inc'
include '../common/display-mode.inc'
include '../common/events.inc'
include '../common/dirent.inc'
include '../common/file-write.inc'
include '../common/file-info.inc'

SYS_EXIT = 0
SYS_OPEN = 4
SYS_READ = 5
SYS_CLOSE = 6
SYS_STAT = 8
SYS_MUTATE = 11
PATH_MAX = 4096
COMMAND_MAX = PROCESS_ARGUMENT_BYTES-1+PATH_MAX+8
DIR_ATTRIBUTE = 0x10
READ_CHUNK = 512
HISTORY_LIMIT = 10
SCRIPT_DEPTH = 6
ALIAS_LIMIT = 256
ALIAS_FIELD_BYTES = 256
ALIAS_ENTRY_BYTES = ALIAS_FIELD_BYTES*2

virtual at 0
script_fd       rd 1
script_offset   rd 1
script_limit    rd 1
script_buffer   rb READ_CHUNK
SCRIPT_FRAME_BYTES = $
end virtual

virtual at 0x100600000
current_path    rb PATH_MAX
first_path      rb PATH_MAX
second_path     rb PATH_MAX
command         rb COMMAND_MAX + 1
input_byte      rb 1
file_info       rb 64
data            rb UTF8_DIRENT_LONG_SIZE
line            rb UTF8_DIRENT_LONG_SIZE
decimal         rb 21
used            rd 1
command_overflow db 1
list_stride     rd 1
list_column     rd 1
history_count   rd 1
history_head    rd 1
history_age     rd 1
key_sequence    db 1
history_lines   rb HISTORY_LIMIT*(COMMAND_MAX+1)
history_sizes   rd HISTORY_LIMIT
active_scripts  rd 1
last_pid        rq 1
script_frames   rb (SCRIPT_DEPTH+1)*SCRIPT_FRAME_BYTES
process_details rb SYSTEM_MAX_PROCESSES*SYSTEM_PROCESS_DETAILS_SIZE
driver_details  rb DRIVER_RECORD_LIMIT*DRIVER_RECORD_SIZE
ram_info        rq RAM_INFO_SIZE/8
task_switches   rq 1
alias_count     rd 1
alias_input     rb COMMAND_MAX+1
aliases         rb ALIAS_LIMIT*ALIAS_ENTRY_BYTES
end virtual

start:
        cld
        mov     r12,rdi
        mov     edi, CONSOLE_INFO
        mov     eax, SYS_CONSOLE
        syscall
        cmp     eax, CONSOLE_ATTACHED
        je      .attached
if defined CLASSIC_CMD
        jmp     classic_terminal
end if
        mov     edi, PROC_SPAWN        ; direct execution opens a terminal
        lea     rsi,[terminal_path]
        mov     rdx,r12
        mov     eax, SYS_PROCESS
        syscall
        xor     edi, edi
        test    rax, rax
        setns   al
        xor     al, 1
        movzx   edi, al
        jmp     shell_exit
.attached:
        mov     byte [current_path], '/'
if defined CLASSIC_CMD
        cmp     byte [r12],0
        jne     .initial
        lea     rsi,[classic_auto]
        call    try_script
        jmp     .prompt
.initial:
else
        lea     rsi,[welcome]
        call    write_z
end if
        cmp     byte [r12],0
        je      .profile
        mov     rsi,r12
        lea     rdi,[command]
        call    copy_string           ; process launch capacity fits command
        call    execute_line
        jmp     .prompt
.profile:
        call    load_profile
.prompt:
        mov     dword [used], 0
        mov     byte [command_overflow],0
        mov     dword [history_age],-1
        mov     byte [key_sequence],0
        mov     byte [command], 0
if defined CLASSIC_CMD
        lea     rsi,[classic_prompt]
else
        call    write_prompt_path
        lea     rsi, [prompt_text]
end if
        call    write_z
.key:
        mov     edi, CONSOLE_READ
        lea     rsi, [input_byte]
        mov     edx, 1
        xor     r10d, r10d
        mov     eax, SYS_CONSOLE
        syscall
        cmp     rax, 1
        jne     disconnected
        mov     al,[input_byte]
        call    history_key
        jc      .key
        cmp     al, 10
        je      .dispatch
        cmp     al, 8
        je      .erase
        cmp     al,9
        je      .store
        cmp     al,32
        jb      .key
        cmp     al,127
        je      .key
.store:
        mov     ecx,[used]
        cmp     ecx,COMMAND_MAX
        jae     .overflow
        lea     rdi, [command]
        mov     [rdi + rcx], al
        inc     ecx
        mov     [used], ecx
        mov     byte [rdi + rcx], 0
        lea     rsi, [input_byte]
        mov     edx, 1
        call    write_bytes
        jmp     .key
.overflow:
        mov     byte [command_overflow],1
        jmp     .key
.erase:
        mov     ecx,[used]
        test    ecx,ecx
        jz      .key
        lea     rdi,[command]
.previous:
        dec     ecx
        jz      .remove
        mov     al,[rdi+rcx]
        and     al,0xc0
        cmp     al,0x80
        je      .previous
.remove:
        mov     [used],ecx
        mov     byte [rdi+rcx],0
        lea     rsi, [backspace]
        call    write_z
        jmp     .key
.dispatch:
        call    newline
        cmp     byte [command_overflow],0
        jne     .too_long
        call    save_history
        call    execute_line
        jmp     .prompt
.too_long:
        lea     rsi,[long_command_error]
        call    write_z
        jmp     .prompt

; The line buffer can be reused as soon as a command has accepted its
; arguments. A script frame retains its input cursor independently.
execute_line:
if defined CLASSIC_CMD
        jmp     classic_line
end if
        xor     r14d,r14d
.parse:
        cmp     dword [alias_count],0
        je      .token
        lea     rsi,[command]
        lea     rdi,[alias_input]
        call    copy_string
.token:
        lea     rsi,[command]
        call    next_arg
        test    rax,rax
        jz      .done
        cmp     byte [rax],'#'
        je      .done
        mov     r12,rsi
        mov     r13,rax
        call    builtin_lookup
        test    rax,rax
        jz      .alias
        mov     rsi,r12
        jmp     rax
.alias:
        cmp     dword [alias_count],0
        je      run_named_command
        lea     rsi,[alias_input]
        call    trim_command_text
        call    alias_lookup
        test    rax,rax
        jz      run_named_command
        inc     r14d
        cmp     r14d,[alias_count]
        ja      alias_cycle
        lea     rsi,[rax+ALIAS_FIELD_BYTES]
        lea     rdi,[command]
        call    copy_string
        jmp     .parse
.done:
        ret

; R13 = name, RAX = builtin handler or zero.
builtin_lookup:
        lea     r15,[commands]
.next:
        mov     rdi,[r15]
        test    rdi,rdi
        jz      .missing
        mov     rsi,r13
.compare:
        lodsb
        scasb
        jne     .advance
        test    al,al
        jnz     .compare
        mov     rax,[r15+8]
        ret
.advance:
        add     r15,24
        jmp     .next
.missing:
        xor     eax,eax
        ret

include 'help.inc'

cmd_pwd:
        lea     rsi,[current_path]
        call    write_z
        jmp     newline

write_prompt_path:
        cmp     byte [current_path], '/'
        jne     .path
        lea     rsi,[default_volume_label]
        call    write_z
.path:
        lea     rsi, [current_path]
        jmp     write_z

default_volume_label db '0:',0

include 'echo.inc'

cmd_clear:
        lea     rsi, [formfeed]
        jmp     write_z

cmd_exit:
        call    next_arg
        xor     edi, edi
        test    rax, rax
        jz      shell_exit
        mov     rsi, rax
.digit:
        lodsb
        test    al, al
        jz      shell_exit
        movzx   eax, al
        sub     eax, '0'
        cmp     eax, 9
        ja      command_usage
        imul    edi, edi, 10
        add     edi, eax
        cmp     edi, 255
        jbe     .digit
        jmp     command_usage

disconnected:
        xor     edi, edi
shell_exit:
        mov     eax, SYS_EXIT
        syscall
        ud2

cmd_cd:
        call    first_argument
        jc      command_usage
        lea     rdi, [first_path]
        lea     rsi, [file_info]
        mov     eax, SYS_STAT
        syscall
        test    rax, rax
        jnz     file_error
        test    byte [file_info + 8], DIR_ATTRIBUTE
        jz      file_error
        lea     rsi, [first_path]
        lea     rdi, [current_path]
        jmp     copy_string

include 'list.inc'

cmd_cat:
        call    first_argument
        jc      command_usage
        lea     rdi, [first_path]
        call    open_file
        js      file_error
        mov     r13d, eax
.next:
        mov     edi, r13d
        lea     rsi, [data]
        mov     edx, READ_CHUNK
        mov     eax, SYS_READ
        syscall
        test    rax, rax
        js      close_with_error
        jz      .done
        lea     rsi, [data]
        mov     edx, eax
        call    write_bytes
        jmp     .next
.done:
        call    close_file
        jmp     newline

cmd_readlink:
        call    first_argument
        jc      command_usage
        mov     edi,MUTATE_READ_SYMLINK
        lea     rsi,[first_path]
        lea     rdx,[second_path]
        mov     r10d,PATH_MAX
        mov     eax,SYS_MUTATE
        syscall
        test    rax,rax
        js      file_error
        dec     edx                     ; omit the returned terminator
        lea     rsi,[second_path]
        call    write_bytes
        jmp     newline

cmd_ln:
        call    next_arg
        test    rax,rax
        jz      command_usage
        cmp     word [rax],'-s'
        jne     .hard
        cmp     byte [rax+2],0
        jne     .hard
        call    next_arg
        test    rax,rax
        jz      command_usage
        mov     r13,rax
        call    first_argument
        jc      command_usage
        cmp     byte [r12],0
        jne     command_usage
        lea     rsi,[first_path]
        mov     rdx,r13
        mov     edi,MUTATE_SYMBOLIC_LINK
        jmp     apply_mutation
.hard:
        call    first_argument.resolve
        jc      command_usage
        mov     rsi,r12
        call    next_arg
        test    rax,rax
        jz      command_usage
        cmp     byte [rsi],0
        jne     command_usage
        mov     rsi,rax
        lea     rdi,[second_path]
        call    canonical_path
        jc      command_usage
        lea     rsi,[first_path]
        lea     rdx,[second_path]
        mov     edi,MUTATE_HARD_LINK
        jmp     apply_mutation

open_file:
        xor     esi, esi
        mov     eax, SYS_OPEN
        syscall
        test    rax, rax
        ret

close_with_error:
        call    close_file
        jmp     file_error

close_file:
        mov     edi, r13d
        mov     eax, SYS_CLOSE
        syscall
        ret

cmd_rm:
        call    next_arg
        test    rax,rax
        jz      command_usage
        cmp     word [rax],'-r'
        jne     .single
        cmp     byte [rax+2],0
        jne     .single
        call    first_argument
        jc      command_usage
        cmp     byte [r12],0
        jne     command_usage
        mov     edi,10
        jmp     .apply
.single:
        call    first_argument.resolve
        jc      command_usage
        mov     edi,2
.apply:
        lea     rsi,[first_path]
        jmp     apply_mutation
cmd_mv:
        mov     ebx, MUTATE_MOVE_REPLACE
        jmp     cmd_mutate
cmd_cp:
        mov     ebx, MUTATE_COPY_REPLACE
cmd_mutate:
        call    first_argument
        jc      command_usage
        mov     rsi, r12
        call    next_arg
        test    rax, rax
        jz      command_usage
        cmp     byte [rsi], 0
        jne     command_usage
        mov     rsi, rax
        lea     rdi, [second_path]
        call    canonical_path
        jc      command_usage
        call    resolve_transfer_destination
        jc      file_error
        lea     rsi, [first_path]
        lea     rdx, [second_path]
        mov     edi, ebx
apply_mutation:
        mov     eax, SYS_MUTATE
        syscall
        test    rax, rax
        jnz     file_error
        ret

include 'file-commands.inc'

cmd_run:
        call    next_arg
        test    rax,rax
        jz      command_usage
        cmp     word [rax],'-c'
        jne     .background_option
        cmp     byte [rax+2],0
        je      .console
.background_option:
        cmp     word [rax],'-b'
        jne     .foreground
        cmp     byte [rax+2],0
        jne     .foreground
        call    first_argument
        jc      command_usage
        lea     rsi,[first_path]
        mov     rdx,r12
        jmp     shell_start_background
.foreground:
        call    first_argument.resolve
        jc      command_usage
        lea     rsi,[first_path]
        call    try_script
        jc      .done
        xor     r14d,r14d
        lea     rsi,[first_path]
        mov     rdx,r12
        jmp     shell_run_child
.done:
        ret
.console:
        call    first_argument
        jc      command_usage
        lea     rsi,[first_path]
        mov     rdx,r12
        xor     r14d,r14d
        mov     edi, PROC_SPAWN_FOREGROUND
        jmp     shell_spawn_and_wait

cmd_notify:
        mov     r14d,1
        mov     rdx,rsi
        lea     rsi,[notify_path]
shell_run_child:
        mov     edi, PROC_SPAWN
shell_spawn_and_wait:
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        js      file_error
        mov     rsi, rax
        mov     edi, PROC_WAIT_BLOCK
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        jnz     file_error
        mov     r13, rdx
        lea     rsi, [exit_status]
        test    r14d,r14d
        jz      .report
        test    r13,r13
        jle     .report
        lea     rsi,[notify_handle]
.report:
        call    write_z
        mov     rax, r13
        test    rax, rax
        jns     .status
        lea     rsi, [minus]
        call    write_z
        mov     rax, r13
        neg     rax
.status:
        lea     rdi, [decimal]
        call    format_decimal
        lea     rsi, [decimal]
        call    write_z
        jmp     newline

first_argument:
        call    next_arg
        test    rax, rax
        jz      .missing
.resolve:
        mov     r12, rsi
        mov     rsi, rax
        lea     rdi, [first_path]
        jmp     canonical_path
.missing:
        stc
        ret

command_usage:
if defined CLASSIC_CMD
        mov     byte [classic_stop],1
end if
        lea     rsi, [usage]
        jmp     write_z
file_error:
if defined CLASSIC_CMD
        mov     byte [classic_stop],1
end if
        lea     rsi, [operation_error]
        jmp     write_z
newline:
        lea     rsi, [lf]
        jmp     write_z

; Extract one optional quoted command argument in-place.
; RAX = argument or zero, RSI = remaining text.
next_arg:
.space:
        cmp     byte [rsi],9
        je      .space_next
        cmp     byte [rsi], ' '
        jne     .start
.space_next:
        inc     rsi
        jmp     .space
.start:
        mov     eax, 0
        cmp     byte [rsi], 0
        je      .out
        mov     dl, ' '
        cmp     byte [rsi], '"'
        jne     .scan_start
        inc     rsi
        mov     dl, '"'
.scan_start:
        mov     rax, rsi
.scan:
        mov     dh, [rsi]
        test    dh, dh
        jz      .terminal
        cmp     dh,dl
        je      .split
        cmp     dl,' '
        jne     .scan_next
        cmp     dh,9
        je      .split
.scan_next:
        inc     rsi
        jmp     .scan
.terminal:
        cmp     dl, '"'
        jne     .out
        xor     eax, eax
        ret
.split:
        mov     byte [rsi], 0
        inc     rsi
.more:
        cmp     byte [rsi],9
        je      .more_next
        cmp     byte [rsi], ' '
        jne     .out
.more_next:
        inc     rsi
        jmp     .more
.out:
        ret

; Normalize a path. Relative paths use the current directory.
; Absolute paths use the current volume. Device and distribution aliases are global.
; A default-volume path can use the entire path budget without a qualifier.
; RSI source, RDI writable PATH_MAX destination. Carry denotes overflow
; or a malformed prefix. Keep the command's saved argument registers.
canonical_path:
        lea     r9, [rdi + PATH_MAX - 1]
        lea     r10, [current_path]
        cmp     byte [rsi], 0
        je      .error
        cmp     byte [rsi + 1], ':'
        jne     .relative
        cmp     byte [rsi + 2], '/'
        jne     .error
        mov     ax, [rsi]
        mov     [rdi], ax
        add     rsi, 3
        add     rdi, 2
        jmp     .root
.relative:
        xor     eax,eax
        cmp     byte [r10+1],':'
        jne     .volume_ready
        mov     ax,[r10]
.volume_ready:
        cmp     byte [rsi],'/'
        jne     .prefix
        cmp     ax,'0:'
        jne     .aliases
        xor     eax,eax
.aliases:
        mov     cl,[rsi+1]
        or      cl,20h
        cmp     cl,'k'
        jne     .physical
        cmp     byte [rsi+2],'/'
        je      .short_alias
        cmp     byte [rsi+2],0
        je      .short_alias
        mov     ecx,[rsi+1]
        or      ecx,20202020h
        cmp     ecx,'koli'
        jne     .physical
        mov     ecx,[rsi+5]
        or      ecx,20202020h
        cmp     ecx,'brio'
        jne     .physical
        mov     cl,[rsi+9]
        or      cl,20h
        cmp     cl,'s'
        jne     .physical
        cmp     byte [rsi+10],'/'
        je      .long_alias
        cmp     byte [rsi+10],0
        jne     .physical
.long_alias:
        add     rsi,8
.short_alias:
        add     rsi,2
        cmp     byte [rsi],'/'
        jne     .alias_root
        inc     rsi
.alias_root:
        mov     word [rdi],'k:'
        add     rdi,2
        jmp     .root
.physical:
        mov     ecx,[rsi]
        or      ecx,00202000h
        and     ecx,00ffffffh
        cmp     ecx,'/rd'
        jne     .disk_prefix
        cmp     byte [rsi+3],0
        je      .device_prefix
        cmp     byte [rsi+3],'/'
        jne     .prefix
        jmp     .device_prefix
.disk_prefix:
        cmp     ecx,'/hd'
        je      .disk_number
        cmp     ecx,'/sd'
        je      .disk_number
        cmp     ecx,'/vd'
        je      .short_volume_alias
        cmp     ecx,'/cd'
        je      .short_volume_alias
        cmp     ecx,'/sr'
        je      .short_volume_alias
        cmp     ecx,'/tm'
        je      .tmp_alias
        cmp     ecx,'/us'
        jne     .prefix
        mov     ecx,[rsi+2]
        or      ecx,20202020h
        cmp     ecx,'sbhd'
        jne     .prefix
        movzx   ecx,byte [rsi+6]
        jmp     .check_number
.disk_number:
        movzx   ecx,byte [rsi+3]
.check_number:
        sub     ecx,'0'
        cmp     ecx,9
        ja      .prefix
        jmp     .device_prefix
.short_volume_alias:
        lea     r8,[rsi+3]
        jmp     .alias_number
.tmp_alias:
        mov     cl,[rsi+3]
        or      cl,20h
        cmp     cl,'p'
        jne     .prefix
        lea     r8,[rsi+4]
.alias_number:
        movzx   ecx,byte [r8]
        sub     ecx,'0'
        cmp     ecx,9
        ja      .prefix
        cmp     byte [r8+1],0
        je      .device_prefix
        cmp     byte [r8+1],'/'
        jne     .prefix
.device_prefix:
        xor     eax,eax
.prefix:
        test    ax,ax
        jz      .prefix_done
        mov     [rdi], ax
        add     rdi, 2
.prefix_done:
        cmp     byte [rsi], '/'
        jne     .copy_cwd
        inc     rsi
.root:
        mov     byte [rdi], '/'
        inc     rdi
        mov     r11,rdi
        jmp     .scan
.copy_cwd:
        cmp     byte [r10+1],':'
        jne     .cwd_root
        add     r10,2
.cwd_root:
        lea     r11,[rdi+1]
.parent:
        mov     al, [r10]
        test    al, al
        jz      .scan
        stosb
        inc     r10
        jmp     .parent
.scan:
        cmp     byte [rsi], '/'
        jne     .start
        inc     rsi
        jmp     .scan
.start:
        cmp     byte [rsi], 0
        je      .done
        xor     ecx, ecx
.component:
        mov     al, [rsi + rcx]
        test    al, al
        jz      .length
        cmp     al, '/'
        je      .length
        inc     ecx
        jmp     .component
.length:
        cmp     byte [rsi], '.'
        jne     .append
        cmp     ecx, 1
        je      .skip
        cmp     ecx, 2
        jne     .append
        cmp     byte [rsi + 1], '.'
        jne     .append
.up:
        cmp     rdi, r11
        jbe     .skip
        dec     rdi
        cmp     byte [rdi - 1], '/'
        jne     .up
        cmp     rdi, r11
        je      .skip
        dec     rdi
.skip:
        add     rsi, rcx
        jmp     .scan
.append:
        cmp     byte [rdi - 1], '/'
        je      .copy_component
        cmp     rdi, r9
        jae     .error
        mov     byte [rdi], '/'
        inc     rdi
.copy_component:
        lea     rax, [rdi + rcx]
        cmp     rax, r9
        ja      .error
        rep     movsb
        jmp     .scan
.done:
        mov     byte [rdi], 0
        clc
        ret
.error:
        stc
        ret

copy_string:
        lodsb
        stosb
        test    al, al
        jnz     copy_string
        ret

write_z:
        xor     edx, edx
.length:
        cmp     byte [rsi + rdx], 0
        je      write_bytes
        inc     edx
        jmp     .length

; Blocking partial writes keep output intact under frontend backpressure.
write_bytes:
        push    r12
        push    r13
        mov     r12, rsi
        mov     r13d, edx
.next:
        test    r13d, r13d
        jz      .out
        mov     edi, CONSOLE_WRITE
        mov     rsi, r12
        mov     edx, r13d
        xor     r10d, r10d
        mov     eax, SYS_CONSOLE
        syscall
        test    rax, rax
        jle     disconnected
        add     r12, rax
        sub     r13d, eax
        jmp     .next
.out:
        pop     r13
        pop     r12
        ret

align 8
commands:
        dq name_help, cmd_help, help_help
        dq name_ver, cmd_ver, help_ver
        dq name_about, cmd_about, help_about
        dq name_kfetch, cmd_kfetch, help_kfetch
        dq name_shutdown, cmd_shutdown, help_shutdown
        dq name_reboot, cmd_reboot, help_reboot
        dq name_pwd, cmd_pwd, help_pwd
        dq name_cd, cmd_cd, help_cd
        dq name_ls, cmd_ls, help_ls
        dq name_lsmod, cmd_lsmod, help_lsmod
        dq name_cat, cmd_cat, help_cat
        dq name_readlink, cmd_readlink, help_readlink
        dq name_ln, cmd_ln, help_ln
        dq name_more, cmd_cat, help_more
        dq name_echo, cmd_echo, help_echo
        dq name_alias, cmd_alias, help_alias
        dq name_mkdir, cmd_mkdir, help_mkdir
        dq name_rm, cmd_rm, help_rm
        dq name_cp, cmd_cp, help_cp
        dq name_mv, cmd_mv, help_mv
        dq name_touch, cmd_touch, help_touch
        dq name_ren, cmd_ren, help_ren
        dq name_rmdir, cmd_rmdir, help_rmdir
        dq name_run, cmd_run, help_run
        dq name_clear, cmd_clear, help_clear
        dq name_exit, cmd_exit, help_exit
        dq name_history, cmd_history, help_history
        dq name_date, cmd_date, help_date
        dq name_uptime, cmd_uptime, help_uptime
        dq name_free, cmd_free, help_free
        dq name_ps, cmd_ps, help_ps
        dq name_sleep, cmd_sleep, help_sleep
        dq name_kill, cmd_kill, help_kill
        dq name_pkill, cmd_pkill, help_pkill
        dq name_waitfor, cmd_waitfor, help_waitfor
        dq name_notify, cmd_notify, help_notify
commands_visible_end:
        dq notify_path, cmd_notify, help_notify
        dq 0, 0, 0
name_history    db 'history',0
name_date       db 'date',0
name_uptime     db 'uptime',0
name_free       db 'free',0
name_ps         db 'ps',0
name_sleep      db 'sleep',0
name_help       db 'help', 0
name_ver        db 'ver', 0
name_about      db 'about',0
name_kfetch     db 'kfetch',0
name_shutdown   db 'shutdown',0
name_reboot     db 'reboot',0
name_pwd        db 'pwd', 0
name_cd         db 'cd', 0
name_ls         db 'ls', 0
name_lsmod      db 'lsmod',0
name_cat        db 'cat', 0
name_readlink   db 'readlink', 0
name_ln         db 'ln', 0
name_more       db 'more', 0
name_echo       db 'echo', 0
name_mkdir      db 'mkdir', 0
name_touch      db 'touch', 0
name_ren        db 'ren', 0
name_rmdir      db 'rmdir', 0
name_rm         db 'rm', 0
name_cp         db 'cp', 0
name_mv         db 'mv', 0
name_run        db 'run', 0
name_clear      db 'clear', 0
name_exit       db 'exit', 0
terminal_path   db '/PROGRAMS/TERM.BIN', 0
name_notify     db '@notify', 0
notify_path     db '/sys/@notify', 0
notify_handle   db 'Notification ID: ', 0
welcome         db 'KolibriOS64 Shell', 10, 'Type help for commands.', 10, 0
prompt_text     db '> ', 0
unknown         db 'Unknown command. Type help.', 10, 0
usage           db 'Invalid or missing arguments. Type help.', 10, 0
long_command_error db 'Command exceeds the input limit.',10,0
operation_error db 'Operation failed.', 10, 0
exit_status     db 'Exit status: ', 0
minus           db '-', 0
backspace       db 8, 0
formfeed        db 12, 0
lf              db 10, 0

include '../common/decimal.inc'

include 'history.inc'

include 'script.inc'
include '../common/utf8.inc'

include 'system-commands.inc'
include 'machine-commands.inc'
include 'process-commands.inc'
include 'aliases.inc'

if defined CLASSIC_CMD
        include '../cmd/classic.inc'
end if
