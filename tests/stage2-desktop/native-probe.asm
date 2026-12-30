; Test the runtime ABI from Ring 3 on a disposable disk image.
use64
APP_BASE = 0x100400000
PAYLOAD_SIZE = 98317
include '../../user/common/system.inc'
include '../../user/common/thread-info.inc'
include '../../user/common/dirent.inc'
include '../../user/common/events.inc'
include '../../user/common/futex.inc'
include '../../user/common/shared-memory.inc'
include '../../user/common/pipe.inc'
include '../../user/common/library.inc'
include '../../user/common/process.inc'
include '../../user/common/tmpdisk.inc'
include '../../user/common/file-info.inc'
include '../../user/common/file-write.inc'
include '../../user/common/volumes.inc'
include '../../user/common/clipboard.inc'
include '../../user/common/screen.inc'
org APP_BASE
        db      'K64APP01'
        dd      24, start - APP_BASE
        dq      PROCESS_IMAGE_LONG_ARGUMENTS

virtual at 0x100600000
done            rb 1
worker_gate     rb 1
worker_count    rb 1
result          rb 8
file_metadata   rb FILE_INFO_SIZE
file_metadata_copy rb FILE_INFO_SIZE
payload         rb PAYLOAD_SIZE
                align 4096
clipboard_data  rb 8192
pool_children   rq SYSTEM_MAX_PROCESSES
system_snapshot rb SYSTEM_MAX_PROCESSES * SYSTEM_PROCESS_DETAILS_SIZE
                align 4
futex_word      rd 1
futex_ready     rd 1
futex_done      rd 1
futex_gate      rd 1
futex_late_done rd 1
futex_result    rq 1
pipe_probe_buffer rb PROCESS_PIPE_BYTES
                align 8
smp_probe_page  rq 1
smp_probe_stage rd 1
smp_ymm         rb 1
smp_ymm_main    rb 512
smp_ymm_child   rb 512
                align 4096
spawn_test_pages rb 8192
tgl_test_frames rd 2*16*16
tgl_test_arenas rb 2*131072
copy_stat       rb 64
metadata_entries rb 2*UTF8_DIRENT_LONG_SIZE
worker_ready    rb 1
                align 8
worker_top      rq 1
pair_probe_data rb PROCESS_SOCKET_BYTES + 1
assert $ < 0x1007ef000-8
end virtual

start:
        cld
        cmp     byte [rdi],'X'
        je      exception_child
        cmp     byte [rdi],'Y'
        je      signal_child
        cmp     byte [rdi],'I'
        je      large_ipc_child
        cmp     byte [rdi],'Q'
        je      terminate_child
        cmp     byte [rdi], 'T'
        je      parallel_tree_child
        cmp     byte [rdi], 'J'
        je      long_argument_child
        cmp     byte [rdi], 'i'
        je      pipe_child
        cmp     byte [rdi], 'U'
        je      pair_child
        cmp     byte [rdi], 'm'
        je      shared_child
        cmp     byte [rdi], 'R'
        je      sized_region_reader
        cmp     byte [rdi], 'N'
        je      sized_region_nx_fault
        cmp     byte [rdi], 'B'
        je      ring_nx_fault
        cmp     byte [rdi], 'j'
        je      library_nx_fault
        cmp     byte [rdi], 'M'
        je      library_sharing_probe
        cmp     byte [rdi], 'G'
        je      library_sharing_child
        cmp     byte [rdi], 'f'
        je      futex_child
        cmp     byte [rdi], 'h'
        je      heap_child
        cmp     byte [rdi], 'c'
        je      child
        cmp     byte [rdi], 'z'
        je      instant_child
        cmp     byte [rdi], 'a'
        je      abandon_write
        cmp     byte [rdi], 'w'
        je      wait_for_message
        cmp     byte [rdi], 'x'
        je      fault_child
        cmp     byte [rdi], 'l'
        je      low_space
        cmp     byte [rdi], 'p'
        je      pin_file
        cmp     byte [rdi], 'v'
        je      volume_probe
        cmp     byte [rdi], 'u'
        je      long_name_probe
        cmp     byte [rdi], 'e'
        je      rename_failure_probe
        cmp     byte [rdi], 'd'
        je      directory_move_probe
        cmp     byte [rdi], 'b'
        je      directory_move_failure_probe
        cmp     byte [rdi], 'q'
        je      directory_copy_probe
        cmp     byte [rdi], 'y'
        je      volume_move_full_probe
        cmp     byte [rdi], 'S'
        je      smp_ymm_probe
        cmp     byte [rdi], 's'
        je      smp_parallel_probe
        mov     r14b, 'A'
        mov     edi, 1
        call    process
        test    rax, rax
        jle     failure
        mov     edi, 8
        lea     rsi, [message]
        mov     edx, 4
        call    process
        test    rax, rax
        jnz     failure

        mov     r14b, 'B'
        call    spawn_child
        mov     r12, rax
        call    spawn_child
        mov     r13, rax
        cmp     r12, r13
        je      failure
        mov     rbx, r12
        call    send_child
        mov     rbx, r13
        call    send_child
        mov     r14b, 'C'
        mov     rbx, r12
        call    wait_child
        cmp     rdx, 37
        jne     failure
        mov     rbx, r13
        call    wait_child
        cmp     rdx, 37
        jne     failure
        xor     edi, edi
        lea     rsi, [invalid_image]
        xor     edx, edx
        call    process
        test    rax, rax
        jle     failure
        mov     rbx, rax
        call    wait_child
        cmp     rdx, -1
        jne     failure

        call    check_heap
        call    check_system_directory
        call    check_image_workspace
        call    check_process_errors
        call    check_checked_spawn
        call    check_long_arguments
        call    check_bad_headers
        call    check_system
        call    check_resource_stats
        call    check_thread_terminate
        call    check_custom_stack
        call    check_large_ipc
        call    check_signals
        call    check_exceptions
        call    check_hotkeys
        call    check_notice_errors
        call    check_event_wait
        call    check_clipboard
        call    check_screen
        call    check_futex
        call    check_shared_memory
        call    check_sized_region
        call    check_pipe
        call    check_socket_pair
        call    check_library_link
        call    check_executable_link
        call    check_unicode_library
        call    check_library
        call    check_thread_slots
        call    check_tmpdisk

        mov     r14b, 'D'
        mov     edi, 1
        lea     rsi, [folder]
        call    mutate_ok
        mov     byte [payload], 'K'
        mov     byte [payload + PAYLOAD_SIZE - 1], 'Z'
        xor     edi, edi
        lea     rsi, [first_file]
        lea     rdx, [payload]
        mov     r10d, PAYLOAD_SIZE
        call    mutate_ok
        ; Replace the same file with a fresh chain. Its old clusters
        ; must be released after the replacement is published.
        mov     byte [payload + 1024], 'L'
        xor     edi, edi
        lea     rsi, [first_file]
        lea     rdx, [payload]
        mov     r10d, PAYLOAD_SIZE
        call    mutate_ok
        call    check_read_at
        mov     edi, 4
        lea     rsi, [first_file]
        lea     rdx, [copied_file]
        call    mutate_ok
        mov     edi, 4
        lea     rsi, [first_file]
        lea     rdx, [copied_file]
        call    mutate
        cmp     rax, -4
        jne     failure
        mov     edi, 3
        lea     rsi, [copied_file]
        lea     rdx, [moved_file]
        call    mutate_ok
        mov     edi, 2
        lea     rsi, [folder]
        call    mutate
        cmp     rax, -12
        jne     failure

        mov     r14b, 'E'
        lea     rdi, [first_file]
        xor     esi, esi
        mov     eax, 4
        syscall
        test    rax, rax
        js      failure
        mov     ebx, eax
        mov     edi, 2
        lea     rsi, [first_file]
        call    mutate
        cmp     rax, -12
        jne     failure
        mov     edi, ebx
        mov     eax, 6
        syscall
        mov     edi, 2
        lea     rsi, [first_file]
        call    mutate_ok
        mov     edi, 2
        lea     rsi, [folder]
        call    mutate_ok
        call    check_stream
        call    check_cross_process_fd
        mov     edi, 5
        lea     rsi, [marker_pass]
        lea     rdx, [message]
        mov     r10d, 4
        call    mutate_ok
        xor     edi, edi
        jmp     exit

volume_probe:
        mov     r14b, 'P'
        mov     eax, 12
        syscall
        cmp     eax, 2
        jne     failure
        lea     rdi, [volume_zero_mark]
        call    open_volume_file
        mov     r12d, eax
        lea     rdi, [volume_one_mark]
        call    open_volume_file
        mov     r13d, eax
        mov     edi, r12d
        call    read_volume_byte
        cmp     byte [result], 'Z'
        jne     failure
        mov     edi, r13d
        call    read_volume_byte
        cmp     byte [result], 'O'
        jne     failure
        mov     edi, r12d
        call    read_volume_byte
        cmp     byte [result], 'E'
        jne     failure
        mov     edi, r13d
        call    read_volume_byte
        cmp     byte [result], 'N'
        jne     failure
        lea     rdi, [missing_volume_mark]
        xor     esi, esi
        mov     eax, 4
        syscall
        cmp     rax, -3
        jne     failure

        mov     r14b, 'Q'
        mov     edi, 6
        lea     rsi, [volume_stream]
        mov     edx, 1
        call    mutate_ok
        call    append_volume_data
        mov     edi, r12d
        call    read_volume_byte
        cmp     byte [result], 'R'
        jne     failure
        call    append_volume_data
        mov     edi, r12d
        call    read_volume_byte
        cmp     byte [result], 'O'
        jne     failure
        mov     edi, 8
        call    mutate_ok
        mov     edi, 4
        lea     rsi, [volume_source_dir]
        lea     rdx, [volume_copied_dir]
        call    mutate_ok
        call    check_cross_volume_moves
        call    check_stream_move
        call    check_tree_jobs
        mov     edi, 5
        lea     rsi, [marker_pass]
        lea     rdx, [message]
        mov     r10d, 4
        call    mutate_ok
        xor     edi, edi
        jmp     exit

; Path reads have no persistent descriptor and must not disturb the
; offsets of already open files, including when every slot is occupied.
check_read_at:
        xor     ebx,ebx
.fill:
        lea     rdi,[first_file]
        call    open_volume_file
        cmp     eax,ebx
        jne     failure
        inc     ebx
        cmp     ebx,8
        jb      .fill
        call    check_indexed_directory
        mov     edi,MUTATE_READ_AT
        lea     rsi,[first_file]
        lea     rdx,[clipboard_data+4095]
        mov     r9d,1024
        mov     r10d,4097
        call    mutate_ok
        cmp     rdx,4097
        jne     failure
        lea     rdi,[clipboard_data+4095]
        lea     rsi,[payload+1024]
        mov     ecx,4097
        repe cmpsb
        jne     failure
        mov     edi,MUTATE_READ_AT
        lea     rsi,[first_file]
        lea     rdx,[clipboard_data]
        mov     byte [clipboard_data+1],0x7b
        mov     r9d,PAYLOAD_SIZE-1
        mov     r10d,2
        call    mutate
        cmp     rax,READ_AT_EOF
        jne     failure
        cmp     rdx,1
        jne     failure
        cmp     word [clipboard_data],0x7b5a
        jne     failure
        mov     r9,0x100000000           ; no truncation to offset zero
        lea     rdx,[clipboard_data]
        call    mutate
        cmp     rax,READ_AT_EOF
        jne     failure
        test    rdx,rdx
        jnz     failure
        xor     r9d,r9d
        xor     r10d,r10d
        call    mutate_ok                ; zero bytes, null buffer
        test    rdx,rdx
        jnz     failure
        mov     r10d,1
        lea     rdx,[first_file]          ; read-only image
        call    mutate
        cmp     rax,-11
        jne     failure
        test    rdx,rdx
        jnz     failure
        lea     rsi,[folder]
        lea     rdx,[clipboard_data]
        call    mutate
        cmp     rax,-5
        jne     failure
        test    rdx,rdx
        jnz     failure
        lea     rsi,[missing_program]
        lea     rdx,[clipboard_data]
        call    mutate
        cmp     rax,-3
        jne     failure
        test    rdx,rdx
        jnz     failure
        xor     edi,edi
        lea     rsi,[clipboard_data]
        mov     edx,1
        mov     eax,5
        syscall
        cmp     rax,1
        jne     failure
        cmp     byte [clipboard_data],'K'
        jne     failure
.close:
        dec     ebx
        mov     edi,ebx
        mov     eax,6
        syscall
        test    rax,rax
        jnz     failure
        test    ebx,ebx
        jnz     .close
        ret

; Eight descriptors are held and the directory contains only ONE.TXT.
check_indexed_directory:
        mov     edi,MUTATE_READ_DIR_AT
        lea     rsi,[folder]
        xor     edx,edx
        xor     r10d,r10d
        xor     r9d,r9d
        call    mutate_ok
        test    rdx,rdx
        jnz     failure
        cmp     r9,1
        jne     failure
        lea     rdx,[clipboard_data]
        mov     byte [clipboard_data+UTF8_DIRENT_LONG_SIZE],0x5a
        mov     r10d,2
        xor     r9d,r9d
        call    mutate
        cmp     rax,READ_AT_EOF
        jne     failure
        cmp     rdx,1
        jne     failure
        cmp     r9,1
        jne     failure
        cmp     qword [clipboard_data+8],PAYLOAD_SIZE
        jne     failure
        cmp     byte [clipboard_data+UTF8_DIRENT_LONG_SIZE],0x5a
        jne     failure
        lea     rdx,[clipboard_data]
        mov     r9,0x100000000
        call    mutate
        cmp     rax,READ_AT_EOF
        jne     failure
        test    rdx,rdx
        jnz     failure
        cmp     r9,1
        jne     failure
        lea     rdx,[start]
        call    mutate
        cmp     rax,-11
        jne     failure
        or      rdx,r9
        jnz     failure
        mov     r10,0x100000000
        call    mutate
        cmp     rax,-1
        jne     failure
        or      rdx,r9
        jnz     failure
        lea     rsi,[first_file]
        xor     r10d,r10d
        call    mutate
        cmp     rax,-5
        jne     failure
        or      rdx,r9
        jnz     failure
        ret

long_name_probe:
        mov     r14b, '0'
        lea     rdi, [root_path]
        call    open_volume_file
        mov     r12d, eax
        mov     edi, SYSTEM_READDIR_UTF8
        mov     esi, eax
        lea     rdx, [payload]
        mov     r10d, 8192
        mov     eax, SYS_SYSTEM
        syscall
        cmp     rax, 18 * UTF8_DIRENT_SIZE
        jb      failure
        lea     rsi, [payload + 14 * UTF8_DIRENT_SIZE + UTF8_DIRENT_NAME]
        lea     rdi, [listed_directory]
        mov     ecx, listed_directory.end - listed_directory
        repe cmpsb
        jne     failure
        lea     rsi, [payload + 15 * UTF8_DIRENT_SIZE + UTF8_DIRENT_NAME]
        lea     rdi, [listed_unicode]
        mov     ecx, listed_unicode.end - listed_unicode
        repe cmpsb
        jne     failure
        cmp     byte [payload + 16 * UTF8_DIRENT_SIZE + UTF8_DIRENT_NAME], 0
        jne     failure
        cmp     byte [payload + 17 * UTF8_DIRENT_SIZE + UTF8_DIRENT_NAME], 0
        jne     failure
        mov     edi, r12d
        mov     eax, 6
        syscall
        test    rax, rax
        jnz     failure
        ; Indexes count visible names, ignoring all preceding VFAT slots.
        mov     edi,MUTATE_READ_DIR_AT
        lea     rsi,[root_path]
        lea     rdx,[payload]
        mov     r9d,14
        mov     r10d,2
        call    mutate_ok
        cmp     rdx,2
        jne     failure
        cmp     r9,18
        jb      failure
        lea     rsi,[payload+UTF8_DIRENT_NAME]
        lea     rdi,[listed_directory]
        mov     ecx,listed_directory.end-listed_directory
        repe cmpsb
        jne     failure
        lea     rsi,[payload+UTF8_DIRENT_LONG_SIZE+UTF8_DIRENT_NAME]
        lea     rdi,[listed_unicode]
        mov     ecx,listed_unicode.end-listed_unicode
        repe cmpsb
        jne     failure
        mov     r14b, '1'
        lea     rdi, [long_nested_file]
        call    check_long_file
        mov     r14b, '2'
        lea     rdi, [long_unicode_file]
        call    check_long_file
        mov     r14b, '3'
        lea     rdi, [long_alias_file]
        call    check_long_file
        mov     r14b, '4'
        lea     rdi, [bad_checksum_file]
        call    reject_long_file
        mov     r14b, '5'
        lea     rdi, [bad_sequence_file]
        call    reject_long_file
        mov     r14b, '6'
        lea     rdi, [bad_utf8_file]
        xor     esi, esi
        mov     eax, 4
        syscall
        cmp     rax, -1
        jne     failure
        mov     r14b, '7'
        lea     rdi, [long_unicode_file]
        lea     rsi, [payload]
        mov     eax, 8
        syscall
        test    rax, rax
        jnz     failure
        cmp     qword [payload], 20
        jne     failure
        mov     r14b, '8'
        xor     edi, edi
        lea     rsi, [long_child_path]
        lea     rdx, [wait_argument]
        call    process
        test    rax, rax
        jle     failure
        mov     rbx, rax
        call    send_child
        call    wait_child
        cmp     rdx, 39
        jne     failure
        call    check_long_mutations
        mov     edi, 5
        lea     rsi, [marker_pass]
        lea     rdx, [message]
        mov     r10d, 4
        call    mutate_ok
        xor     edi, edi
        jmp     exit

check_long_mutations:
        mov     r14b, 'g'
        mov     edi, 5
        lea     rsi, [created_long_file]
        lea     rdx, [message]
        mov     r10d, 4
        call    mutate_ok
        lea     rdi, [created_alias]
        call    open_volume_file
        mov     r12d, eax
        mov     edi, eax
        call    read_volume_byte
        cmp     byte [result], 'D'
        jne     failure
        mov     edi, r12d
        mov     eax, 6
        syscall
        test    rax, rax
        jnz     failure

        mov     r14b, 'h'
        xor     edi, edi
        lea     rsi, [created_folded_file]
        lea     rdx, [updated_payload]
        mov     r10d, 4
        call    mutate_ok
        mov     edi, 4
        lea     rsi, [created_long_file]
        lea     rdx, [copied_long_file]
        call    mutate_ok
        mov     edi, 3
        lea     rsi, [created_long_file]
        lea     rdx, [renamed_long_file]
        call    mutate_ok
        lea     rdi, [created_long_file]
        call    reject_long_file
        mov     edi, 3
        lea     rsi, [renamed_long_file]
        lea     rdx, [case_renamed_file]
        call    mutate_ok

        mov     r14b, 'i'
        mov     edi, 1
        lea     rsi, [created_long_dir]
        call    mutate_ok
        mov     edi, 5
        lea     rsi, [created_long_empty]
        xor     edx, edx
        xor     r10d, r10d
        call    mutate_ok
        mov     edi, 3
        lea     rsi, [created_long_dir]
        lea     rdx, [renamed_long_dir]
        call    mutate_ok
        lea     rdi, [created_long_dir]
        call    reject_long_file
        mov     edi, 2
        lea     rsi, [renamed_long_dir]
        call    mutate
        cmp     rax, -12                 ; nonempty directory
        jne     failure
        mov     edi, 2
        lea     rsi, [renamed_long_empty]
        call    mutate_ok
        mov     edi, 2
        lea     rsi, [renamed_long_dir]
        call    mutate_ok
        lea     rdi, [renamed_long_dir]
        call    reject_long_file

        mov     r14b, 'j'
        mov     edi, 5
        lea     rsi, [forbidden_long_file]
        xor     edx, edx
        xor     r10d, r10d
        call    mutate
        cmp     rax, -1
        jne     failure
        mov     edi, 5
        lea     rsi, [long_punctuation_file]
        lea     rdx, [updated_payload]
        mov     r10d, 4
        call    mutate_ok
        mov     r14b, 'k'
        mov     edi, 5
        lea     rsi, [uppercase_file]
        lea     rdx, [updated_payload]
        mov     r10d, 4
        call    mutate_ok
        mov     edi, 3
        lea     rsi, [uppercase_file]
        lea     rdx, [mixed_case_file]
        call    mutate_ok
        ret

rename_failure_probe:
        mov     r14b, 'r'
        mov     edi, 3
        lea     rsi, [disk_filler]
        lea     rdx, [long_disk_filler]
        call    mutate
        cmp     rax, -9
        jne     failure
        lea     rdi, [long_disk_filler]
        call    reject_long_file
        lea     rdi, [disk_filler]
        call    open_volume_file
        mov     edi, eax
        mov     eax, 6
        syscall
        test    eax, eax
        jnz     failure
        mov     edi, 5
        lea     rsi, [marker_pass]
        lea     rdx, [message]
        mov     r10d, 4
        call    mutate_ok
        xor     edi, edi
        jmp     exit

directory_move_failure_probe:
        mov     r15d, 1
        jmp     setup_directory_move
directory_move_probe:
        xor     r15d, r15d
setup_directory_move:
        mov     r14b, 's'
        mov     edi, 1
        lea     rsi, [move_from_dir]
        call    mutate_ok
        mov     edi, 1
        lea     rsi, [move_to_dir]
        call    mutate_ok
        mov     edi, 1
        lea     rsi, [move_old_path]
        call    mutate_ok
        mov     edi, 1
        lea     rsi, [move_old_child]
        call    mutate_ok
        lea     rsi, [move_keep_file]
        call    create_move_marker
        lea     rsi, [move_from_mark]
        call    create_move_marker
        lea     rsi, [move_to_mark]
        call    create_move_marker

        mov     r14b, 't'
        mov     edi, 3
        lea     rsi, [move_old_path]
        lea     rdx, [move_descendant]
        call    mutate
        cmp     rax, -1
        jne     failure
        mov     edi, 3
        lea     rsi, [move_old_path]
        lea     rdx, [move_self_parent]
        call    mutate
        cmp     rax, -1
        jne     failure
        mov     edi, 3
        lea     rsi, [move_old_path]
        lea     rdx, [move_new_path]
        call    mutate
        test    r15d, r15d
        jnz     .expected_error
        test    rax, rax
        jnz     failure
        lea     rdi, [move_old_path]
        call    reject_long_file
        lea     rdi, [move_moved_mark]
        call    verify_move_marker
        lea     rdi, [move_new_keep_file]
        call    verify_move_marker

        mov     r14b, 'v'
        mov     edi, 1
        lea     rsi, [move_root_dir]
        call    mutate_ok
        mov     edi, 3
        lea     rsi, [move_root_dir]
        lea     rdx, [move_root_to_dir]
        call    mutate_ok
        lea     rdi, [move_root_to_mark]
        call    verify_move_marker
        mov     edi, 3
        lea     rsi, [move_root_to_dir]
        lea     rdx, [move_root_dir]
        call    mutate_ok
        lea     rdi, [move_root_readme]
        call    open_volume_file
        mov     edi, eax
        mov     eax, 6
        syscall
        test    eax, eax
        jnz     failure
        jmp     .pass
.expected_error:
        cmp     rax, -9
        jne     failure
        lea     rdi, [move_new_path]
        call    reject_long_file
        lea     rdi, [move_original_mark]
        call    verify_move_marker
        lea     rdi, [move_keep_file]
        call    verify_move_marker
.pass:
        lea     rsi, [marker_pass]
        call    create_move_marker
        xor     edi, edi
        jmp     exit

create_move_marker:
        mov     edi, 5
        lea     rdx, [message]
        mov     r10d, 4
        jmp     mutate_ok

; The two tasks share a read-only source, but have independent destinations.
check_parallel_trees:
        mov     edx,7
        call    .create
        mov     edx,8
        call    .create
        lea     rdx,[tree_parent_to]
        call    begin_parallel_tree
        call    partial_tree_step
        xor     edi,edi
        lea     rsi,[probe_path]
        lea     rdx,[tree_child_arg]
        call    process
        test    rax,rax
        jle     failure
        mov     rbx,rax
        call    wait_child
        test    rdx,rdx
        jnz     failure
        call    finish_parallel_tree
        lea     rdi,[tree_parent_file]
        call    verify_move_marker
        lea     rdi,[tree_child_file]
        call    verify_move_marker
        lea     rdi,[tree_orphan_to]
        call    reject_long_file
        mov     edx,7
        call    .remove
        mov     edx,8
.remove:
        mov     esi,TMPDISK_REMOVE
        jmp     .disk
.create:
        mov     esi,TMPDISK_CREATE
        mov     r10d,33
.disk:
        call    temporary_disk
        test    rax,rax
        jnz     failure
        ret

parallel_tree_child:
        mov     r14b,'T'
        mov     edi,MUTATE_TREE_ABORT
        call    mutate
        cmp     rax,-1
        jne     failure
        mov     esi,TMPDISK_REMOVE
        mov     edx,7
        call    temporary_disk
        cmp     rax,-12
        jne     failure
        mov     edi,MUTATE_TREE_BEGIN
        lea     rsi,[copy_source_dir]
        lea     rdx,[tree_parent_to]
        call    mutate
        cmp     rax,TREE_WAIT
        jne     failure
        lea     rdx,[tree_child_to]
        call    begin_parallel_tree
        call    finish_parallel_tree
        ; Leave an unpublished tree for process teardown to discard.
        lea     rdx,[tree_orphan_to]
        call    begin_parallel_tree
        call    partial_tree_step
        xor     edi,edi
        jmp     exit

begin_parallel_tree:
        mov     edi,MUTATE_TREE_BEGIN
        lea     rsi,[copy_source_dir]
        call    mutate
        cmp     rax,1
        jne     failure
        ret

partial_tree_step:
        mov     edi,MUTATE_TREE_STEP
        call    mutate
        test    rax,rax
        jle     failure
        ret

finish_parallel_tree:
        mov     ebp,256
.step:
        mov     edi,MUTATE_TREE_STEP
        call    mutate
        test    rax,rax
        js      failure
        jz      .done
        dec     ebp
        jnz     .step
        jmp     failure
.done:
        ret

directory_copy_probe:
        mov     r14b, 'f'
        mov     edi, 1
        lea     rsi, [copy_source_dir]
        call    mutate_ok
        mov     edi, MUTATE_SET_FILE_INFO
        lea     rsi, [copy_source_dir]
        lea     rdx, [copy_root_metadata]
        mov     r10d, FILE_INFO_SET_ALL
        call    mutate_ok
        mov     edi, 1
        lea     rsi, [copy_source_child]
        call    mutate_ok
        mov     edi, 1
        lea     rsi, [copy_source_empty_dir]
        call    mutate_ok
        lea     rsi, [copy_source_file]
        call    create_move_marker
        mov     edi, 5
        lea     rsi, [copy_source_empty_file]
        xor     edx, edx
        xor     r10d, r10d
        call    mutate_ok
        lea     rsi, [copy_padding_path]
        lea     rdi, [payload]
        mov     ecx, copy_padding_end - copy_padding_path
        rep movsb
        xor     r13d, r13d
.padding:
        mov     eax, r13d
        xor     edx, edx
        mov     ecx, 10
        div     ecx
        add     al, '0'
        add     dl, '0'
        mov     [payload + copy_padding_digits - copy_padding_path], al
        mov     [payload + copy_padding_digits - copy_padding_path + 1], dl
        lea     rsi, [payload]
        call    create_move_marker
        inc     r13d
        cmp     r13d, 20
        jb      .padding
        mov     edi, 4
        lea     rsi, [copy_source_dir]
        lea     rdx, [copy_into_source]
        call    mutate
        cmp     rax, -1
        jne     failure
        mov     r14b, 'g'
        lea     rdi,[payload]
        mov     ecx,PAYLOAD_SIZE
        mov     al,05ah
        rep stosb
        mov     edi,5
        lea     rsi,[copy_large_file]
        lea     rdx,[payload]
        mov     r10d,PAYLOAD_SIZE
        call    mutate_ok
        call    check_parallel_trees
        ; Suspending must leave the name unpublished and scratch buffers
        ; available for lookups. Discard a partially written chain.
        call    .begin_tree
        mov     edi,MUTATE_TREE_STEP
        call    mutate
        test    rax,rax
        jle     failure
        lea     rdi,[copy_target_dir]
        call    reject_long_file
        mov     edi,MUTATE_TREE_ABORT
        call    mutate_ok
        lea     rdi,[copy_target_dir]
        call    reject_long_file
        ; An intervening filesystem change invalidates the saved traversal.
        call    .begin_tree
        lea     rsi,[copy_changed_file]
        call    create_move_marker
        mov     edi,MUTATE_TREE_STEP
        call    mutate
        cmp     rax,-9
        jne     failure
        lea     rdi,[copy_target_dir]
        call    reject_long_file
        call    .begin_tree
        xor     r13d,r13d
        mov     ebp,256
.resume:
        mov     edi,MUTATE_TREE_STEP
        call    mutate
        test    rax,rax
        js      failure
        jz      .complete
        cmp     rax,r13
        jb      failure
        mov     r13,rax
        lea     rdi,[copy_target_dir]
        call    reject_long_file
        dec     ebp
        jnz     .resume
        jmp     failure
.complete:
        cmp     r13,1
        jbe     failure
        mov     edi, MUTATE_GET_FILE_INFO
        lea     rsi, [copy_target_dir]
        lea     rdx, [file_metadata]
        call    mutate_ok
        lea     rsi, [copy_root_metadata]
        lea     rdi, [file_metadata]
        mov     ecx, FILE_INFO_SIZE / 8
        repe    cmpsq
        jne     failure
        lea     rdi, [copy_target_file]
        call    verify_move_marker
        lea     rdi, [copy_source_file]
        call    verify_move_marker
        mov     r14b, 'r'
        mov     edi, 10
        lea     rsi, [root_path]
        call    mutate
        cmp     rax, -1
        jne     failure
        mov     edi, 10
        lea     rsi, [readonly_tree_path]
        call    mutate
        cmp     rax, -5
        jne     failure
        lea     rdi, [pin_directory_dot]
        call    open_volume_file
        mov     r12d, eax
        mov     edi, 10
        lea     rsi, [copy_source_dir]
        call    mutate
        cmp     rax, -12
        jne     failure
        mov     edi, r12d
        mov     eax, 6
        syscall
        test    eax, eax
        jnz     failure
        mov     edi, 4
        lea     rsi, [copy_source_dir]
        lea     rdx, [copy_target_dir]
        call    mutate
        cmp     rax, -4
        jne     failure
        lea     rsi, [marker_pass]
        call    create_move_marker
        xor     edi, edi
        jmp     exit

.begin_tree:
        mov     edi,MUTATE_TREE_BEGIN
        lea     rsi,[copy_source_dir]
        lea     rdx,[copy_target_dir]
        call    mutate
        cmp     rax,1
        jne     failure
        ret

verify_move_marker:
        call    open_volume_file
        mov     r12d, eax
        mov     edi, eax
        call    read_volume_byte
        cmp     byte [result], 'D'
        jne     failure
        mov     edi, r12d
        mov     eax, 6
        syscall
        test    eax, eax
        jnz     failure
        ret

check_long_file:
        call    open_volume_file
        mov     r12d, eax
        mov     edi, eax
        call    read_volume_byte
        cmp     byte [result], 'N'
        jne     failure
        mov     edi, r12d
        mov     eax, 6
        syscall
        test    rax, rax
        jnz     failure
        ret

reject_long_file:
        xor     esi, esi
        mov     eax, 4
        syscall
        cmp     rax, -3
        jne     failure
        ret

open_volume_file:
        xor     esi, esi
        mov     eax, 4
        syscall
        test    rax, rax
        js      failure
        ret

check_cross_volume_moves:
        mov     r14b, 'z'
        mov     edi, 3
        lea     rsi, [volume_source_dir]
        lea     rdx, [volume_readonly_target]
        call    mutate
        cmp     rax, -5
        jne     failure
        lea     rdi, [volume_readonly_target]
        call    reject_long_file
        mov     edi, 1
        lea     rsi, [volume_move_tree]
        call    mutate_ok
        mov     edi, 1
        lea     rsi, [volume_move_child]
        call    mutate_ok
        lea     rsi, [volume_move_leaf]
        call    create_move_marker
        lea     rdi, [volume_move_leaf]
        call    open_volume_file
        mov     r12d, eax
        mov     edi, 3
        lea     rsi, [volume_move_tree]
        lea     rdx, [volume_moved_tree]
        call    mutate
        cmp     rax, -12
        jne     failure
        lea     rdi, [volume_moved_tree]
        call    reject_long_file
        mov     edi, r12d
        mov     eax, 6
        syscall
        test    rax, rax
        jnz     failure
        mov     edi, 3
        lea     rsi, [volume_move_tree]
        lea     rdx, [volume_moved_tree]
        call    mutate_ok
        lea     rdi, [volume_move_tree]
        call    reject_long_file
        lea     rdi, [volume_moved_leaf]
        call    verify_move_marker
        mov     edi, 3
        lea     rsi, [volume_move_file]
        lea     rdx, [volume_moved_file]
        call    mutate_ok
        lea     rdi, [volume_move_file]
        call    reject_long_file
        lea     rdi, [volume_moved_file]
        call    verify_move_marker
        ret

check_tree_jobs:
        mov     r14b,'J'
        mov     edi,1
        lea     rsi,[job_from]
        call    mutate_ok
        mov     edi,5
        lea     rsi,[job_empty]
        xor     edx,edx
        xor     r10d,r10d
        call    mutate_ok
        lea     rdi,[payload]
        mov     ecx,PAYLOAD_SIZE
        mov     al,'D'
        rep stosb
        mov     edi,5
        lea     rsi,[job_large]
        lea     rdx,[payload]
        mov     r10d,PAYLOAD_SIZE
        call    mutate_ok
        ; Ensure even a validation-only removal spans multiple slices.
        lea     rsi,[job_pad]
        lea     rdi,[payload]
        mov     ecx,job_pad_end-job_pad
        rep movsb
        xor     r13d,r13d
.fill:
        mov     eax,r13d
        xor     edx,edx
        mov     ecx,10
        div     ecx
        add     al,'0'
        add     dl,'0'
        mov     [payload+job_digits-job_pad],al
        mov     [payload+job_digits-job_pad+1],dl
        mov     edi,5
        lea     rsi,[payload]
        xor     edx,edx
        xor     r10d,r10d
        call    mutate_ok
        inc     r13d
        cmp     r13d,34
        jb      .fill
        call    .move
        call    .first_slice
        mov     edi,MUTATE_TREE_ABORT
        call    mutate_ok
        call    .unchanged
        call    .move
        call    .first_slice
        lea     rdi,[job_empty]
        call    .pin
        call    .unchanged
        call    .move
        call    .finish
        test    rax,rax
        jnz     failure
        lea     rdi,[job_from]
        call    reject_long_file
        lea     rdi,[job_result]
        call    verify_move_marker
        call    .remove
        call    .first_slice
        mov     edi,MUTATE_TREE_ABORT
        call    mutate_ok
        lea     rdi,[job_result]
        call    verify_move_marker
        call    .remove
        call    .first_slice
        lea     rdi,[job_result]
        call    .pin
        call    .remove
        call    .finish
        test    rax,rax
        jnz     failure
        lea     rdi,[job_to]
        jmp     reject_long_file
.unchanged:
        lea     rdi,[job_to]
        call    reject_long_file
        lea     rdi,[job_large]
        jmp     verify_move_marker
.move:
        mov     edi,MUTATE_TREE_MOVE
        lea     rsi,[job_from]
        lea     rdx,[job_to]
        jmp     .begin
.remove:
        mov     edi,MUTATE_TREE_REMOVE
        lea     rsi,[job_to]
.begin:
        call    mutate
        cmp     rax,1
        jne     failure
        ret
.first_slice:
        mov     edi,MUTATE_TREE_STEP
        call    mutate
        cmp     rax,1
        jle     failure
        ret
.pin:
        ; Open an entry already visited by the walker.
        call    open_volume_file
        mov     r12d,eax
        call    .finish
        cmp     rax,-12
        jne     failure
        mov     edi,r12d
        mov     eax,6
        syscall
        test    rax,rax
        jnz     failure
        ret
.finish:
        mov     ebp,256
.step:
        mov     edi,MUTATE_TREE_STEP
        call    mutate
        test    rax,rax
        jle     .done
        dec     ebp
        jnz     .step
        jmp     failure
.done:
        ret

check_stream_move:
        mov     r14b,'Z'
        ; Volume lookup must also work for a not-yet-created leaf.
        mov     edi,VOLUMES_PATH
        lea     rsi,[stream_move_from]
        mov     eax,SYS_VOLUMES
        syscall
        test    rax,rax
        jnz     failure
        mov     edi,VOLUMES_PATH
        lea     rsi,[stream_move_to]
        mov     eax,SYS_VOLUMES
        syscall
        cmp     rax,1
        jne     failure
        ; Two appends with a non-sector-aligned tail, like KFM.
        lea     rdi,[payload]
        mov     ecx,16384
        mov     al,'a'
        rep stosb
        mov     ecx,173
        mov     al,'b'
        rep stosb
        mov     edi,5
        lea     rsi,[stream_move_from]
        lea     rdx,[payload]
        mov     r10d,16384+173
        call    mutate_ok
        lea     rdi,[stream_move_from]
        lea     rsi,[copy_stat]
        mov     eax,8
        syscall
        test    rax,rax
        jnz     failure
        lea     rdi,[stream_move_from]
        call    open_volume_file
        mov     r12d,eax
        mov     edi,6
        lea     rsi,[stream_move_to]
        mov     edx,1
        call    mutate_ok
        mov     ebp,16384
.read:
        mov     edi,r12d
        lea     rsi,[payload]
        mov     edx,ebp
        mov     eax,5
        syscall
        cmp     eax,ebp
        jne     failure
        mov     edi,7
        lea     rsi,[payload]
        mov     edx,ebp
        call    mutate_ok
        cmp     ebp,173
        je      .pinned
        mov     ebp,173
        jmp     .read
.pinned:
        lea     rdi,[stream_move_from]
        call    open_volume_file
        mov     r13d,eax
        ; The second descriptor has not reached EOF. Neither attempt may
        ; publish the target or invalidate the original descriptor.
        mov     r10d,r13d
        call    .commit
        cmp     rax,-1
        jne     failure
        mov     r10d,r12d
        call    .commit
        cmp     rax,-12
        jne     failure
        lea     rdi,[stream_move_to]
        call    reject_long_file
        mov     edi,r13d
        mov     eax,6
        syscall
        test    eax,eax
        jnz     failure
        mov     r10d,r12d
        call    .commit
        test    rax,rax
        jnz     failure
        lea     rdi,[stream_move_from]
        call    reject_long_file
        ret
.commit:
        call    copy_commit_args
        mov     edi,MUTATE_COMMIT_MOVE
        lea     rsi,[stream_move_from]
        jmp     mutate

volume_move_full_probe:
        mov     r14b, 'Y'
        mov     edi, 10
        lea     rsi, [volume_shared_tree]
        call    mutate
        cmp     rax, -9
        jne     failure
        mov     edi, 3
        lea     rsi, [volume_shared_tree]
        lea     rdx, [volume_shared_target]
        call    mutate
        cmp     rax, -9
        jne     failure
        lea     rdi, [volume_shared_target]
        call    reject_long_file
        mov     edi, 1
        lea     rsi, [volume_failing_tree]
        call    mutate_ok
        mov     edi, 4
        lea     rsi, [volume_big_source]
        lea     rdx, [volume_failing_leaf]
        call    mutate_ok
        mov     edi, 3
        lea     rsi, [volume_failing_tree]
        lea     rdx, [volume_failing_target]
        call    mutate
        cmp     rax, -2
        jne     failure
        lea     rdi, [volume_failing_target]
        call    reject_long_file
        lea     rsi, [marker_pass]
        call    create_move_marker
        xor     edi, edi
        jmp     exit

read_volume_byte:
        lea     rsi, [result]
        mov     edx, 1
        mov     eax, 5
        syscall
        cmp     rax, 1
        jne     failure
        ret

append_volume_data:
        mov     edi, 7
        lea     rsi, [message]
        mov     edx, 4
        jmp     mutate_ok

copy_commit_args:
        mov     edi,MUTATE_COMMIT_COPY
        lea     rsi,[stream_file]
        mov     edx,dword [copy_stat+FILE_STAT_MODIFIED]
        shl     rdx,8
        mov     dl,[copy_stat+8]
        ret

check_stream:
        ; An empty staged file commits without allocating a cluster.
        mov     r14b, 'F'
        mov     edi, 6
        lea     rsi, [stream_file]
        mov     edx, 1
        call    mutate_ok
        mov     edi, 6
        call    mutate
        cmp     rax, -12
        jne     failure
        mov     edi, 8
        call    mutate_ok

        ; Copy commits must validate the source stamp and length, reject
        ; destination collisions and leave a rejected stream abortable.
        lea     rdi,[stream_file]
        lea     rsi,[copy_stat]
        mov     eax,8
        syscall
        test    rax,rax
        jnz     failure
        mov     edi,6
        lea     rsi,[stream_file]
        mov     edx,1
        call    mutate_ok
        call    copy_commit_args
        xor     dl,1
        call    mutate
        cmp     rax,-1
        jne     failure
        call    copy_commit_args
        call    mutate
        cmp     rax,-4
        jne     failure
        mov     edi,7
        lea     rsi,[message]
        mov     edx,4
        call    mutate_ok
        call    copy_commit_args
        call    mutate
        cmp     rax,-1
        jne     failure
        mov     edi,9
        call    mutate_ok

        ; Replace that file using chunks that cross sector boundaries.
        mov     edi, 6
        lea     rsi, [stream_file]
        xor     edx, edx
        call    mutate_ok
        call    copy_commit_args
        call    mutate
        cmp     rax,-1
        jne     failure
        mov     edi, 7
        xor     esi, esi
        mov     edx, 1
        call    mutate
        cmp     rax, -11
        jne     failure
        mov     edi, 7
        lea     rsi, [message]
        mov     edx, 4
        call    mutate_ok
        mov     ebp, 3
.chunk:
        mov     edi, 7
        lea     rsi, [payload]
        mov     edx, PAYLOAD_SIZE
        call    mutate_ok
        dec     ebp
        jnz     .chunk

        mov     r14b, 'G'
        lea     rdi, [stream_file]
        xor     esi, esi
        mov     eax, 4
        syscall
        test    rax, rax
        js      failure
        mov     ebx, eax
        mov     edi, 8
        call    mutate
        cmp     rax, -12
        jne     failure
        mov     edi, ebx
        lea     rsi, [result]
        mov     edx, 1
        mov     eax, 5
        syscall
        test    rax, rax
        jnz     failure
        mov     edi, ebx
        mov     eax, 6
        syscall
        mov     edi, 8
        call    mutate_ok

        mov     r14b, 'H'
        mov     edi, 6
        lea     rsi, [cancel_file]
        xor     edx, edx
        call    mutate_ok
        mov     edi, 7
        lea     rsi, [payload]
        mov     edx, PAYLOAD_SIZE
        call    mutate_ok
        mov     edi, 9
        call    mutate_ok

        xor     edi, edi
        lea     rsi, [probe_path]
        lea     rdx, [abandon_argument]
        call    process
        test    rax, rax
        jle     failure
        mov     rbx, rax
        call    wait_child
        cmp     rdx, 38
        jne     failure
        ret

abandon_write:
        mov     r14b, 'I'
        mov     edi, 6
        lea     rsi, [abandon_file]
        mov     edx, 1
        call    mutate_ok
        mov     edi, 7
        lea     rsi, [message]
        mov     edx, 4
        call    mutate_ok
        mov     edi, 38
        jmp     exit

child:
        cmp     byte [rdi + 1], 0
        jne     child_error
        mov     edi, 9
        lea     rsi, [result]
        mov     edx, 8
        call    process
        cmp     rax, 4
        jne     child_error
        cmp     dword [result], 'DATA'
        jne     child_error
        call    receive_message
        mov     edi, 2
        lea     rsi, [worker]
        mov     edx, 42
        call    process
        cmp     rax, 1
        jne     child_error
        mov     ebx, 0x12345678
        movd    xmm1, ebx
        fld1
.spin:
        pause
        cmp     byte [done], 42
        jne     .spin                  ; no syscall: requires timer preemption
        movd    eax, xmm1
        cmp     eax, ebx
        jne     child_error
        fistp   dword [result]
        cmp     dword [result], 1
        jne     child_error
        mov     edi, 37
        jmp     exit
worker:
        cmp     edi, 42
        jne     child_error
        cmp     edx, 1
        jne     child_error
        pxor    xmm1, xmm1
        fldz
        mov     [done], dil
        mov     edi, 3
        call    process
        ud2
child_error:
        mov     edi, 99
        jmp     exit

; The host observes both user threads before asking us to replace a mapping.
; Require enabled AVX2 before touching the extended registers. Check the
; entire register file, with distinct low/high qwords and worker patterns.
smp_ymm_probe:
        mov     r14b,'V'
        mov     eax,1
        cpuid
        and     ecx,0x1c000000
        cmp     ecx,0x1c000000
        jne     failure
        xor     ecx,ecx
        xgetbv
        cmp     eax,7
        jne     failure
        test    edx,edx
        jnz     failure
        mov     eax,7
        xor     ecx,ecx
        cpuid
        test    ebx,32
        jz      failure
        mov     byte [smp_ymm],1
        lea     rsi,[smp_ymm_a]
        call    smp_ymm_load
        jmp     smp_parallel_probe

smp_ymm_load:
        iterate reg,ymm0,ymm1,ymm2,ymm3,ymm4,ymm5,ymm6,ymm7,ymm8,ymm9,ymm10,ymm11,ymm12,ymm13,ymm14,ymm15
                vmovdqu reg,[rsi+(%-1)*32]
        end iterate
        ret
smp_ymm_expect:
        iterate reg,ymm0,ymm1,ymm2,ymm3,ymm4,ymm5,ymm6,ymm7,ymm8,ymm9,ymm10,ymm11,ymm12,ymm13,ymm14,ymm15
                vmovdqu [rdi+(%-1)*32],reg
        end iterate
        cld
        mov     ecx,64
        repe cmpsq
        jne     failure
        ret
smp_ymm_zero dq 64 dup 0
smp_ymm_a:
        repeat 64
                dq 0x1122334455667700 + %
        end repeat
smp_ymm_b:
        repeat 64
                dq 0xffeeddccbbaa9900 - %
        end repeat

smp_parallel_probe:
        mov     r14b, 'S'
        mov     edi, PROCESS_SHARED_OPEN
        mov     esi, 0x534d5011
        mov     edx, PROCESS_SHARED_CREATE
        call    process
        test    rax, rax
        js      failure
        mov     [smp_probe_page], rax
        mov     dword [rax], 0x13579bdf
        mov     edi, PROCESS_RING_ALLOC
        mov     esi, 4096
        call    process
        test    rax, rax
        js      failure
        mov     r13, rax
        mov     dword [r13+4094], 'orig'
        mov     edi, 2
        lea     rsi, [smp_parallel_worker]
        mov     rdx, r13
        call    process
        cmp     eax, 1
        jne     failure
        mov     r15d, 0x534d5001
.poll:
        mov     ecx, 65536
.spin:
        pause
        dec     ecx
        jnz     .spin
        mov     eax, 2
        syscall
        cmp     al, ' '
        jne     .poll
        cmp     dword [smp_probe_stage], 1
        jne     failure
        mov     edi, PROCESS_SHARED_CLOSE
        mov     rsi, [smp_probe_page]
        call    process
        test    eax, eax
        jnz     failure
        mov     edi, PROCESS_RING_FREE
        mov     rsi, r13
        call    process
        test    eax, eax
        jnz     failure
        ; Occupy recently freed frames before opening a different object
        ; at the shared aperture's first slot.
        mov     edi, SYSTEM_HEAP_RESIZE
        mov     esi, 16 * PROCESS_SHARED_PAGE_BYTES
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        js      failure
        mov     edi, PROCESS_SHARED_OPEN
        mov     esi, 0x534d5022
        mov     edx, PROCESS_SHARED_CREATE
        call    process
        cmp     rax, [smp_probe_page]
        jne     failure
        cmp     dword [rax], 0
        jne     failure
        mov     dword [rax], 0x2468ace0
        mov     edi, PROCESS_RING_ALLOC
        mov     esi, 4096
        call    process
        cmp     rax, r13
        jne     failure
        cmp     dword [r13+4094], 0
        jne     failure
        mov     dword [r13+4094], 'swap'
        cmp     byte [smp_ymm],0
        je      .publish
        lea     rsi,[smp_ymm_a]
        lea     rdi,[smp_ymm_main]
        call    smp_ymm_expect
.publish:
        mov     dword [smp_probe_stage], 2
.wait_remap:
        pause
        cmp     dword [smp_probe_stage], 3
        jne     .wait_remap
        cmp     dword [r13], 'echo'
        jne     failure
        ; Leave the ring mapped so process teardown must drop both views.
        mov     edi, 5
        lea     rsi, [marker_pass]
        lea     rdx, [message]
        mov     r10d, 4
        call    mutate_ok
        xor     edi, edi
        jmp     exit
smp_parallel_worker:
        mov     r14b, 's'
        mov     r13, rdi
        cmp     dword [r13+4094], 'orig' ; prime translations for both views
        jne     failure
        mov     rbx, [smp_probe_page]
        cmp     dword [rbx], 0x13579bdf
        jne     failure
        cmp     byte [smp_ymm],0
        je      .publish
        lea     rsi,[smp_ymm_zero]
        lea     rdi,[smp_ymm_child]
        call    smp_ymm_expect
        lea     rsi,[smp_ymm_b]
        call    smp_ymm_load
.publish:
        mov     dword [smp_probe_stage], 1
        mov     r15d, 0x534d5002
.spin:
        pause
        cmp     dword [smp_probe_stage], 2
        jne     .spin
        cmp     dword [rbx], 0x2468ace0
        jne     failure
        cmp     dword [r13+4094], 'swap'
        jne     failure
        cmp     word [r13], 'ap'
        jne     failure
        cmp     byte [smp_ymm],0
        je      .echo
        lea     rsi,[smp_ymm_b]
        lea     rdi,[smp_ymm_child]
        call    smp_ymm_expect
        ; Exercise an AVX2 instruction on the worker as well as VMOVDQU.
        vpcmpeqd ymm15,ymm15,ymm15
        vpmovmskb eax,ymm15
        cmp     eax,-1
        jne     failure
.echo:
        mov     dword [r13+4096], 'echo'
        mov     dword [smp_probe_stage], 3
        mov     edi, 3
        call    process
        ud2

check_process_errors:
        mov     r14b, 'J'
        mov     edi, 3                      ; the main thread cannot use thread-exit
        call    process
        cmp     rax, -1
        jne     failure
        mov     edi, 2
        lea     rsi, [payload]              ; data pages are not thread entry points
        call    process
        cmp     rax, -1
        jne     failure
        mov     edi, 4
        mov     esi, 0x80000000
        call    process
        cmp     rax, -1
        jne     failure
        mov     edi, 5
        mov     rsi, rbx                    ; previous exit status already reaped
        call    process
        cmp     rax, -3
        jne     failure
        mov     edi, 7
        lea     rsi, [result]
        mov     edx, 8
        call    process
        test    rax, rax
        jnz     failure
        mov     edi, 9
        lea     rsi, [result]
        mov     edx, 3
        call    process
        cmp     rax, -10
        jne     failure
        mov     edi, 9
        lea     rsi, [message]              ; RX code page
        mov     edx, 4
        call    process
        cmp     rax, -11
        jne     failure

        mov     edi, 1
        call    process
        mov     rbx, rax
        call    send_child
        mov     edi, 6
        mov     rsi, rbx
        lea     rdx, [message]
        mov     r10d, 4
        call    process
        cmp     rax, -12                    ; the mailbox holds one message
        jne     failure
        call    receive_message
        cmp     rdx, rbx
        jne     failure
        mov     edi, EVENT_MESSAGE
        xor     esi, esi
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    rax, rax                   ; consuming the mailbox clears readiness
        jnz     failure

        mov     r14b, 'K'
        xor     edi, edi
        lea     rsi, [probe_path]
        lea     rdx, [fault_argument]
        call    process
        test    rax, rax
        jle     failure
        mov     rbx, rax
        call    wait_child
        cmp     rdx, -9
        jne     failure
        ; Fill every remaining slot, including slots formerly dedicated
        ; to menu entries. Verify rejection at capacity and reap all PIDs.
        mov     edi,SYSTEM_PROCESSES
        lea     rsi,[system_snapshot]
        mov     edx,SYSTEM_MAX_PROCESSES*SYSTEM_PROCESS_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     failure
        mov     r12d,SYSTEM_MAX_PROCESSES
        sub     r12,rax
        jbe     failure
        lea     r15,[pool_children]
        xor     r13d,r13d
.fill_pool:
        lea     rdx,[wait_argument]
        call    spawn_probe
        mov     [r15+r13*8],rax
        inc     r13
        cmp     r13,r12
        jb      .fill_pool
        xor     edi,edi
        lea     rsi,[probe_path]
        lea     rdx,[wait_argument]
        call    process
        cmp     rax,-2
        jne     failure
        xor     r13d,r13d
.release_pool:
        mov     rbx,[r15+r13*8]
        call    send_child
        inc     r13
        cmp     r13,r12
        jb      .release_pool
.reap_pool:
        dec     r13
        mov     rbx,[r15+r13*8]
        call    wait_child
        cmp     rdx,39
        jne     failure
        test    r13,r13
        jnz     .reap_pool
        ret

wait_for_message:
        call    receive_message
        mov     edi, 39
        jmp     exit

receive_message:
        mov     edi, EVENT_MESSAGE
        mov     esi, 250
        mov     eax, SYS_WAIT_EVENT
        syscall
        cmp     rax, EVENT_MESSAGE
        jne     child_error
        mov     edi, 7
        lea     rsi, [result]
        mov     edx, 3
        call    process
        cmp     rax, -10                    ; a short buffer retains the event and message
        jne     child_error
        mov     edi, EVENT_MESSAGE
        xor     esi, esi
        mov     eax, SYS_WAIT_EVENT
        syscall
        cmp     rax, EVENT_MESSAGE
        jne     child_error
        mov     edi, 7
        lea     rsi, [result]
        mov     edx, 8
        call    process
        cmp     rax, 4
        jne     child_error
        test    rdx, rdx                    ; the ABI returns the sender PID
        jz      child_error
        cmp     dword [result], 'DATA'
        jne     child_error
        ret

fault_child:
        lea     rax, [payload]
        mov     byte [rax], 0xC3            ; attempting to execute data faults
        jmp     rax

instant_child:
        mov     edi, 41
        jmp     exit

check_checked_spawn:
        mov     r14b, 'Z'
        mov     edi, PROCESS_SPAWN_CHECKED
        lea     rsi, [missing_program]
        xor     edx, edx
        call    process
        cmp     rax, -3
        jne     failure
        mov     r14b, '%'
        mov     edi, PROCESS_SPAWN_CHECKED
        lea     rsi, [invalid_image]
        xor     edx, edx
        call    process
        cmp     rax, -1
        jne     failure
        mov     r14b, '&'
        mov     edi, PROCESS_SPAWN_CHECKED
        lea     rsi, [probe_path]
        lea     rdx, [wait_argument]
        call    process
        test    rax, rax
        jle     failure
        mov     rbx, rax
        call    send_child
        call    wait_child
        cmp     rdx, 39
        jne     failure
        mov     r14b, '='
        mov     edi, PROCESS_SPAWN_CHECKED
        lea     rsi, [probe_path]
        lea     rdx, [instant_argument]
        call    process
        test    rax, rax
        jle     failure
        mov     rbx, rax
        call    wait_child
        cmp     rdx, 41
        jne     failure
        mov     r14b, '?'
        mov     edi, 5
        xor     esi, esi
        call    process
        cmp     rax, -3
        jne     failure
        ret

check_long_arguments:
        mov     r14b,'J'
        ; A maximum-length argument spanning two source pages.
        lea     r15,[spawn_test_pages+2048]
        mov     rdi,r15
        mov     ecx,PROCESS_ARGUMENT_BYTES
        mov     al,'~'
        rep stosb
        mov     byte [r15],'J'
        mov     byte [r15+PROCESS_ARGUMENT_BYTES-1],0
        mov     edi,PROCESS_SPAWN_CHECKED
        lea     rsi,[probe_path]
        mov     rdx,r15
        call    process
        test    rax,rax
        jle     failure
        mov     rbx,rax
        call    wait_child
        cmp     rdx,42
        jne     failure

        ; An unflagged program retains the short argument ABI.
        mov     r14b,'j'
        mov     edi,PROCESS_SPAWN_CHECKED
        lea     rsi,[short_argument_program]
        mov     rdx,r15
        call    process
        cmp     rax,-1
        jne     failure

        ; A terminator one byte beyond the capacity must not be accepted.
        mov     r14b,'k'
        mov     byte [r15+PROCESS_ARGUMENT_BYTES-1],'~'
        mov     byte [r15+PROCESS_ARGUMENT_BYTES],0
        mov     edi,PROCESS_SPAWN_CHECKED
        lea     rsi,[probe_path]
        mov     rdx,r15
        call    process
        cmp     rax,-1
        jne     failure

        ; The byte following the end of this heap page is unmapped.
        mov     r14b,'K'
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     esi,4096
        call    system
        test    rax,rax
        js      failure
        lea     r15,[rax+4094]
        mov     word [r15],'z'
        mov     edi,PROCESS_SPAWN_CHECKED
        lea     rsi,[probe_path]
        mov     rdx,r15
        call    process
        test    rax,rax
        jle     failure
        mov     rbx,rax
        call    wait_child
        cmp     rdx,41
        jne     failure
        mov     byte [r15+1],'~'
        mov     edi,PROCESS_SPAWN_CHECKED
        lea     rsi,[probe_path]
        mov     rdx,r15
        call    process
        cmp     rax,-11
        jne     failure
        mov     edi,SYSTEM_HEAP_RESIZE
        xor     esi,esi
        call    system
        test    rax,rax
        js      failure
        ret

long_argument_child:
        inc     rdi
        mov     al,'~'
        mov     ecx,PROCESS_ARGUMENT_BYTES-2
        repe scasb
        jne     child_error
        cmp     byte [rdi],0
        jne     child_error
        mov     edi,42
        jmp     exit

check_tmpdisk:
        mov     r14b, '~'
        mov     esi, TMPDISK_CREATE
        xor     edx, edx
        mov     r10d, 32
        call    temporary_disk
        cmp     rax, -1
        jne     failure
        mov     esi, TMPDISK_CREATE
        xor     edx, edx
        mov     r10d, 33
        call    temporary_disk
        test    rax, rax
        jnz     failure
        mov     esi, TMPDISK_CREATE
        mov     edx, 9
        mov     r10d, 1024
        call    temporary_disk
        test    rax, rax
        jnz     failure
        mov     esi, TMPDISK_LIST
        call    temporary_disk
        cmp     rax, 0x201
        jne     failure
        lea     rdi, [tmp0_root]
        lea     rsi, [file_metadata]
        mov     eax, 8                  ; SYS_STAT
        syscall
        test    rax, rax
        jnz     failure
        test    byte [file_metadata+8], 0x10
        jz      failure

        xor     edi, edi
        lea     rsi, [tmp0_file]
        lea     rdx, [message]
        mov     r10d, 4
        call    mutate_ok
        mov     edi, 4
        lea     rsi, [tmp0_file]
        lea     rdx, [tmp9_file]
        call    mutate_ok
        lea     rdi, [tmp0_file]
        xor     esi, esi
        mov     eax, 4
        syscall
        test    rax, rax
        js      failure
        mov     r12d, eax
        mov     esi, TMPDISK_REMOVE
        xor     edx, edx
        call    temporary_disk
        cmp     rax, -12
        jne     failure
        call    check_file_metadata
        mov     r14b, '~'
        mov     edi, r12d
        mov     eax, 6
        syscall
        test    eax, eax
        jnz     failure

        mov     edi, 6
        lea     rsi, [tmp0_file]
        xor     edx, edx
        call    mutate_ok
        mov     esi, TMPDISK_REMOVE
        xor     edx, edx
        call    temporary_disk
        cmp     rax, -12
        jne     failure
        mov     edi, 9
        call    mutate_ok
        mov     esi, TMPDISK_REMOVE
        xor     edx, edx
        call    temporary_disk
        test    rax, rax
        jnz     failure
        lea     rdi, [tmp0_file]
        xor     esi, esi
        mov     eax, 4
        syscall
        cmp     rax, -3
        jne     failure
        lea     rdi, [tmp0_root]
        lea     rsi, [file_metadata]
        mov     eax, 8
        syscall
        cmp     rax, -3
        jne     failure

        mov     esi, TMPDISK_INFO
        mov     edx, 9
        call    temporary_disk
        cmp     rax, 1024
        jne     failure
        lea     rdi, [tmp9_file]
        xor     esi, esi
        mov     eax, 4
        syscall
        test    rax, rax
        js      failure
        mov     r12d, eax
        mov     edi, eax
        lea     rsi, [result]
        mov     edx, 4
        mov     eax, 5
        syscall
        cmp     rax, 4
        jne     failure
        cmp     dword [result], 'DATA'
        jne     failure
        mov     edi, r12d
        mov     eax, 6
        syscall
        mov     esi, TMPDISK_REMOVE
        mov     edx, 9
        call    temporary_disk
        test    rax, rax
        jnz     failure
        mov     esi, TMPDISK_CREATE
        xor     edx, edx
        mov     r10d, 33
        call    temporary_disk
        test    rax, rax
        jnz     failure
        lea     rdi, [tmp0_file]
        xor     esi, esi
        mov     eax, 4
        syscall
        cmp     rax, -3
        jne     failure
        mov     esi, TMPDISK_REMOVE
        xor     edx, edx
        call    temporary_disk
        test    rax, rax
        jnz     failure
        ret

; A first file in a second 33 MiB RAM disk has the same on-disk
; coordinates as the currently pinned file in TMP0.
check_file_metadata:
        mov     r14b,'V'
        mov     esi,TMPDISK_CREATE
        mov     edx,1
        mov     r10d,33
        call    temporary_disk
        test    rax,rax
        jnz     failure
        lea     rsi,[tmp1_file]
        call    create_move_marker
        mov     edi,MUTATE_SET_FILE_INFO
        lea     rdx,[file_metadata_input]
        mov     r10d,FILE_INFO_SET_ALL
        call    file_metadata_ok
        mov     edi,MUTATE_GET_FILE_INFO
        lea     rdx,[file_metadata]
        call    file_metadata_ok
        lea     rsi,[file_metadata_input]
        lea     rdi,[file_metadata]
        mov     ecx,FILE_INFO_SIZE/8
        repe    cmpsq
        jne     failure
        ; Alias-only FAT entries also expose the full timestamp tail.
        lea     rdi,[tmp1_root]
        call    open_volume_file
        mov     r13d,eax
        mov     esi,eax
        mov     edi,SYSTEM_READDIR_UTF8_LONG
        lea     rdx,[metadata_entries]
        mov     r10d,2*UTF8_DIRENT_LONG_SIZE
        call    system
        cmp     rax,UTF8_DIRENT_LONG_SIZE
        jne     failure
        cmp     dword [metadata_entries+16],'DATA'
        jne     failure
        cmp     dword [metadata_entries+UTF8_DIRENT_CREATED],4aa35200h
        jne     failure
        cmp     word [metadata_entries+UTF8_DIRENT_ACCESSED],4aa2h
        jne     failure
        cmp     word [metadata_entries+UTF8_DIRENT_CREATE_FRACTION],145
        jne     failure
        cmp     dword [metadata_entries+UTF8_DIRENT_MODIFIED],4aa15564h
        jne     failure
        mov     edi,r13d
        mov     eax,6
        syscall
        test    rax,rax
        jnz     failure
        mov     edi,2
        lea     rsi,[tmp1_file]
        call    mutate
        cmp     rax,-5
        jne     failure
        lea     rdi,[tmp1_file]
        call    open_volume_file
        mov     r13d,eax
        and     dword [file_metadata+FILE_INFO_ATTRIBUTES],not FILE_INFO_READ_ONLY
        mov     edi,MUTATE_SET_FILE_INFO
        lea     rsi,[tmp1_file]
        lea     rdx,[file_metadata]
        mov     r10d,FILE_INFO_SET_ATTRIBUTES
        call    mutate
        cmp     rax,-12
        jne     failure
        mov     edi,r13d
        mov     eax,6
        syscall
        test    rax,rax
        jnz     failure
        mov     edi,MUTATE_SET_FILE_INFO
        lea     rdx,[file_metadata]
        mov     r10d,FILE_INFO_SET_ATTRIBUTES
        call    file_metadata_ok
        mov     edi,MUTATE_GET_FILE_INFO
        lea     rdx,[file_metadata]
        call    file_metadata_ok
        cmp     dword [file_metadata+FILE_INFO_ATTRIBUTES],FILE_INFO_HIDDEN or FILE_INFO_ARCHIVE
        jne     failure
        cmp     dword [file_metadata+FILE_INFO_MODIFIED],4aa15564h
        jne     failure
        mov     edi,4
        lea     rsi,[tmp1_file]
        lea     rdx,[tmp0_copy]
        call    mutate_ok
        mov     edi,MUTATE_GET_FILE_INFO
        lea     rsi,[tmp0_copy]
        lea     rdx,[file_metadata_copy]
        call    mutate_ok
        lea     rsi,[file_metadata]
        lea     rdi,[file_metadata_copy]
        mov     ecx,FILE_INFO_SIZE/8
        repe    cmpsq
        jne     failure
        mov     edi,MUTATE_GET_FILE_INFO
        lea     rsi,[tmp1_file]
        xor     edx,edx
        call    mutate
        cmp     rax,-11
        jne     failure
        push    r12
        lea     rdi,[tmp1_file]
        call    verify_move_marker
        pop     r12
        mov     edi,2
        lea     rsi,[tmp1_file]
        call    mutate_ok
        mov     esi,TMPDISK_REMOVE
        mov     edx,1
        call    temporary_disk
        test    rax,rax
        jnz     failure
        ret
file_metadata_ok:
        lea     rsi,[tmp1_file]
        jmp     mutate_ok

temporary_disk:
        mov     edi, SYSTEM_TMPDISK
        jmp     system

check_bad_headers:
        mov     r14b, 'O'
        lea     r12, [bad_headers]
.next:
        xor     edi, edi
        lea     rsi, [header_file]
        mov     rdx, r12
        mov     r10d, HEADER_CASE_SIZE
        call    mutate_ok
        xor     edi, edi
        lea     rsi, [header_file]
        xor     edx, edx
        call    process
        test    rax, rax
        jle     failure
        mov     rbx, rax
        call    wait_child
        cmp     rdx, -1
        jne     failure
        add     r12, HEADER_CASE_SIZE
        lea     rax, [bad_headers_end]
        cmp     r12, rax
        jb      .next
        mov     edi, 2
        lea     rsi, [header_file]
        jmp     mutate_ok

check_system:
        mov     r14b, 'R'
        mov     edi, SYSTEM_TIME
        call    system
        test    rax, rax
        js      failure
        cmp     al, 59
        ja      failure
        cmp     ah, 59
        ja      failure
        shr     eax, 16
        cmp     eax, 23
        ja      failure
        mov     edi, SYSTEM_PROCESSES
        lea     rsi, [system_snapshot]
        xor     edx, edx
        call    system
        cmp     rax, -10
        jne     failure
        mov     edi, SYSTEM_PROCESSES
        lea     rsi, [message]
        mov     edx, SYSTEM_MAX_PROCESSES * SYSTEM_PROCESS_SIZE
        call    system
        cmp     rax, -11
        jne     failure
        mov     edi, SYSTEM_TERMINATE
        xor     esi, esi
        call    system
        cmp     rax, -3
        jne     failure
        mov     edi, 1
        call    process
        mov     rsi, rax
        mov     edi, SYSTEM_TERMINATE
        call    system
        cmp     rax, -5
        jne     failure
        ret

system:
        mov     eax, SYS_SYSTEM
        syscall
        ret

check_resource_stats:
        mov     r14b,'P'
        mov     edi,SYSTEM_MEMORY
        call    system
        test    rax,rax
        jle     failure
        cmp     rdx,rax
        ja      failure
        or      rdx,rax
        test    edx,4095
        jnz     failure
        mov     edi,SYSTEM_PROCESS_DETAILS
        lea     rsi,[system_snapshot]
        xor     edx,edx
        call    system
        cmp     rax,-10
        jne     failure
        mov     edi,SYSTEM_PROCESS_DETAILS
        lea     rsi,[message]
        mov     edx,SYSTEM_MAX_PROCESSES*SYSTEM_PROCESS_DETAILS_SIZE
        call    system
        cmp     rax,-11
        jne     failure

        mov     edi,1
        call    process
        mov     r12,rax
        call    own_private_kib
        cmp     rax,2048
        jb      failure
        mov     r13,rax
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     esi,4096
        call    system
        test    rax,rax
        js      failure
        call    own_private_kib
        sub     rax,r13
        cmp     rax,4
        jne     failure
        mov     edi,SYSTEM_HEAP_RESIZE
        xor     esi,esi
        call    system
        test    rax,rax
        js      failure
        call    own_private_kib
        cmp     rax,r13
        jne     failure
        call    check_block_memory
        call    check_ram_info
        push    rax
        call    check_block_decommit
        call    check_ram_info
        pop     rbx
        cmp     rax,rbx
        jbe     failure
        call    check_load_file
        call    check_kpck
        jmp     check_ring_memory

include 'memory-block-probe.inc'
include 'ring-memory-probe.inc'

own_private_kib:
        mov     edi,SYSTEM_PROCESS_DETAILS
        lea     rsi,[system_snapshot]
        mov     edx,SYSTEM_MAX_PROCESSES*SYSTEM_PROCESS_DETAILS_SIZE
        call    system
        test    rax,rax
        jle     failure
        cmp     eax,SYSTEM_MAX_PROCESSES
        ja      failure
        mov     ecx,eax
        lea     rdx,[system_snapshot]
.next:
        cmp     [rdx+SYSTEM_PROCESS_PID],r12
        je      .self
        add     rdx,SYSTEM_PROCESS_DETAILS_SIZE
        loop    .next
        jmp     failure
.self:
        mov     rax,[rdx+SYSTEM_PROCESS_PRIVATE_KIB]
        ret

; No rejected request may occupy a notification slot or dereference a bad pointer.
check_notice_errors:
        mov     edi,SYSTEM_NOTIFY
        lea     rsi,[message]
        xor     r10d,r10d
        xor     edx,edx
        call    system
        cmp     rax,-1
        jne     failure
        mov     edx,121
        call    system
        cmp     rax,-1
        jne     failure
        mov     edx,4
        mov     r10d,12
        call    system
        cmp     rax,-1
        jne     failure
        xor     r10d,r10d
        xor     esi,esi
        call    system
        cmp     rax,-11
        jne     failure
        lea     rsi,[notice_newline]
        mov     edx,1
        call    system
        cmp     rax,-1
        jne     failure
        ret
notice_newline db 10

check_screen:
        mov     r14b, 'I'
        mov     edi, SYSTEM_SCREEN_INFO
        call    system
        cmp     eax, 1024 or (768 shl 16)
        jne     failure
        mov     edi, SYSTEM_SCREEN_READ
        lea     rsi, [result]
        xor     edx, edx
        mov     r10d, 1 or (1 shl 16)
        call    system
        cmp     rax, 4
        jne     failure
        mov     edi, SYSTEM_SCREEN_READ
        xor     esi, esi
        xor     edx, edx
        mov     r10d, 1 or (1 shl 16)
        call    system
        cmp     rax, -11
        jne     failure
        mov     edi, SYSTEM_SCREEN_READ
        lea     rsi, [result]
        mov     edx, 1024
        mov     r10d, 1 or (1 shl 16)
        call    system
        cmp     rax, -1
        jne     failure
        mov     edi, SYSTEM_SCREEN_READ
        lea     rsi, [result]
        xor     edx, edx
        mov     r10d, 1024 or (5 shl 16)
        call    system
        cmp     rax, -1
        jne     failure
        ret

check_clipboard:
        mov     r14b, 'K'
        mov     edi, SYSTEM_CLIP_CLEAR
        call    system
        test    rax, rax
        jnz     failure
        mov     edi, SYSTEM_CLIP_COUNT
        call    system
        test    rax, rax
        jnz     failure
        mov     r13, rdx
        call    .poll
        mov     edi, SYSTEM_CLIP_PUSH
        lea     rsi, [clipboard_data]
        mov     edx, CLIPBOARD_MAX_BYTES + 1
        mov     r10d, CLIPBOARD_TEXT
        call    system
        cmp     rax, -1
        jne     failure

        mov     edi, SYSTEM_CLIP_PUSH
        xor     esi, esi
        mov     edx, 512
        mov     r10d, CLIPBOARD_RAW
        call    system
        cmp     rax, -11
        jne     failure
        mov     edi, SYSTEM_CLIP_COUNT
        call    system
        test    rax, rax
        jnz     failure
        cmp     rdx, r13
        jne     failure

        call    .poll
        test    rax, rax
        jnz     failure
        mov     edi, 8                      ; legacy clipboard SET
        lea     rsi, [message]
        mov     edx, 4
        call    process
        test    rax, rax
        jnz     failure
        mov     byte [clipboard_data + 511], 'Z'
        mov     edi, SYSTEM_CLIP_PUSH
        lea     rsi, [clipboard_data]
        mov     edx, 512
        mov     r10d, CLIPBOARD_RAW
        call    system
        test    rax, rax
        jnz     failure
        mov     edi, SYSTEM_CLIP_COUNT
        call    system
        cmp     rax, 2
        jne     failure
        cmp     rdx, r13
        jbe     failure

        mov     edi, SYSTEM_CLIP_READ
        mov     esi, 1
        xor     edx, edx
        xor     r10d, r10d
        call    system
        cmp     rax, 512
        jne     failure
        cmp     edx, CLIPBOARD_RAW
        jne     failure
        mov     edi, SYSTEM_CLIP_READ
        mov     esi, 1
        lea     rdx, [result]
        mov     r10d, 8
        call    system
        cmp     rax, -10
        jne     failure
        mov     edi, SYSTEM_CLIP_READ
        mov     esi, 1
        lea     rdx, [clipboard_data + 3900]
        mov     r10d, 512
        call    system
        cmp     rax, 512
        jne     failure
        cmp     byte [clipboard_data + 4411], 'Z'
        jne     failure

        mov     edi, SYSTEM_CLIP_POP
        call    system
        test    rax, rax
        jnz     failure
        mov     edi, 9                      ; legacy clipboard GET
        lea     rsi, [result]
        mov     edx, 8
        call    process
        cmp     rax, 4
        jne     failure
        mov     eax, dword [message]
        cmp     dword [result], eax
        jne     failure
        mov     edi, SYSTEM_CLIP_CLEAR
        call    system
        test    rax, rax
        jnz     failure
        mov     edi, SYSTEM_CLIP_COUNT
        call    system
        test    rax, rax
        jnz     failure
        xor     edi, edi                    ; masked poll must preserve the update
        call    .wait
        test    rax, rax
        jnz     failure
        call    .poll
        cmp     rax, EVENT_CLIPBOARD
        jne     failure
        call    .poll
        test    rax, rax
        jnz     failure

        call    check_clipboard_text
        mov     word [clipboard_data + 4087], 0x5241
        mov     byte [clipboard_data + 8191], 'Z'
        xor     ebx, ebx
.large:
        mov     edi, SYSTEM_CLIP_PUSH
        lea     rsi, [clipboard_data]
        mov     edx, 8192
        mov     r10d, ebx
        call    system
        test    rax, rax
        jnz     failure
        mov     edi, SYSTEM_CLIP_COUNT
        call    system
        mov     r13, rdx
        lea     rsi, [rax-1]
        mov     word [result], 0
        mov     edi, SYSTEM_CLIP_SNAPSHOT
        lea     rdx, [result]
        mov     r10d, 2
        lea     r8, [r13-1]
        mov     r9d, 4087
        call    system
        cmp     rax, -12
        jne     failure
        cmp     word [result], 0
        jne     failure
        mov     edi, SYSTEM_CLIP_SNAPSHOT
        lea     rdx, [result]
        mov     r8, r13
        call    system
        cmp     rax, 2
        jne     failure
        cmp     edx, ebx
        jne     failure
        test    r9, r9                      ; default encoding and raw metadata
        jnz     failure
        cmp     word [result], 0x5241
        jne     failure
        mov     edi, SYSTEM_CLIP_SNAPSHOT
        lea     rdx, [clipboard_data]
        mov     r10d, 8191
        mov     r9, -1
        call    system
        cmp     rax, -10
        jne     failure
        mov     byte [clipboard_data + 8191], 0
        mov     edi, SYSTEM_CLIP_SNAPSHOT
        lea     rdx, [clipboard_data]
        mov     r10d, 8192
        call    system
        cmp     rax, 8192
        jne     failure
        cmp     byte [clipboard_data + 8191], 'Z'
        jne     failure
        cmp     ebx, CLIPBOARD_RAW
        je      .cleanup
        mov     ebx, CLIPBOARD_RAW
        jmp     .large
.cleanup:
        mov     edi, SYSTEM_CLIP_CLEAR
        call    system
        test    rax, rax
        jnz     failure
        call    .poll
        cmp     rax, EVENT_CLIPBOARD
        jne     failure
        ret
.poll:
        mov     edi, EVENT_CLIPBOARD
.wait:
        xor     esi, esi
        mov     eax, SYS_WAIT_EVENT
        syscall
        ret

include '../../user/common/clipboard-text.inc'

check_clipboard_text:
        mov     edi, SYSTEM_CLIP_PUSH_TEXT
        lea     rsi, [clipboard_data]
        mov     word [rsi], 0xb380          ; CP866 А│
        mov     edx, 2
        mov     r10d, CLIP_ENCODING_MAX + 1
        call    system
        cmp     rax, -1
        jne     failure
        mov     edi, SYSTEM_CLIP_PUSH_TEXT
        mov     r10d, CLIP_CP866
        call    system
        test    rax, rax
        jnz     failure
        mov     edi, SYSTEM_CLIP_COUNT
        call    system
        cmp     rax, 1
        jne     failure
        mov     r8, rdx
        mov     r9, -1
        mov     edi, SYSTEM_CLIP_SNAPSHOT
        xor     esi, esi
        lea     rdx, [result]
        mov     r10d, 8
        call    system
        cmp     rax, 2
        jne     failure
        cmp     edx, CLIPBOARD_TEXT
        jne     failure
        cmp     r9, CLIP_CP866
        jne     failure
        mov     r8d, CLIP_UTF8
        mov     r10d, 4
        call    .convert
        jnc     failure
        cmp     word [result], 0xb380
        jne     failure
        mov     eax, 2
        mov     r8d, CLIP_UTF8
        mov     r9d, CLIP_CP866
        mov     r10d, 5
        call    .convert
        jc      failure
        cmp     eax, 5
        jne     failure
        cmp     dword [result], 0x94e290d0
        jne     failure
        cmp     byte [result+4], 0x82
        jne     failure
        mov     r8d, CLIP_CP866
        mov     r9d, CLIP_UTF8
        mov     r10d, 8
        call    .convert
        jc      failure
        cmp     eax, 2
        jne     failure
        cmp     word [result], 0xb380
        jne     failure
        mov     word [result], 0xb8a8        ; CP1251 Ёё
        mov     r8d, CLIP_CP866
        mov     r9d, CLIP_CP1251
        mov     r10d, 8
        call    .convert
        jc      failure
        cmp     word [result], 0xf1f0
        jne     failure
        mov     dword [result], 0x9080e041   ; overlong after a valid prefix
        mov     eax, 4
        mov     r8d, CLIP_CP866
        mov     r9d, CLIP_UTF8
        mov     r10d, 8
        call    .convert
        jnc     failure
        cmp     dword [result], 0x9080e041
        jne     failure
        mov     word [result], 0xa3b3        ; KOI8-R Ёё
        mov     edi, SYSTEM_CLIP_PUSH_TEXT
        lea     rsi, [result]
        mov     edx, 2
        mov     r10d, CLIP_KOI8R
        call    system
        test    rax, rax
        jnz     failure
        mov     edi, SYSTEM_CLIP_COUNT
        call    system
        cmp     rax, 2
        jne     failure
        mov     r8, rdx
        mov     r9d, 1
        mov     edi, SYSTEM_CLIP_SNAPSHOT
        mov     esi, 1
        lea     rdx, [result]
        mov     r10d, 1
        call    system
        cmp     rax, 1
        jne     failure
        cmp     edx, CLIPBOARD_TEXT
        jne     failure
        cmp     r9, CLIP_KOI8R
        jne     failure
        cmp     byte [result], 0xa3
        jne     failure
        mov     edi, SYSTEM_CLIP_COUNT
        call    system
        mov     r13, rdx
        mov     edi, SYSTEM_CLIP_PUSH
        lea     rsi, [result]
        mov     edx, 1
        mov     r10d, CLIPBOARD_FILES
        call    system
        test    rax, rax
        jnz     failure
        mov     edi, SYSTEM_CLIP_POP_AT
        mov     rsi, r13
        call    system
        cmp     rax, -12
        jne     failure
        mov     edi, SYSTEM_CLIP_COUNT
        call    system
        cmp     rax, 3
        jne     failure
        mov     edi, SYSTEM_CLIP_POP_AT
        mov     rsi, rdx
        call    system
        test    rax, rax
        jnz     failure
        mov     edi, SYSTEM_CLIP_COUNT
        call    system
        cmp     rax, 2
        jne     failure
        ; Typed clients retain rectangular text. Legacy readers still paste
        ; the same bytes as plain text, including line separators.
        mov     r13, rdx
        mov     dword [result], 0xe10a0de0
        mov     edi, SYSTEM_CLIP_PUSH_BLOCK
        lea     rsi, [result]
        mov     edx, 4
        mov     r10d, CLIP_CP1251
        call    system
        test    rax, rax
        jnz     failure
        mov     dword [result], 0x12345678
        mov     r8, r13
        mov     r9d, 1
        mov     edi, SYSTEM_CLIP_TYPED_SNAPSHOT
        mov     esi, 2
        lea     rdx, [result]
        mov     r10d, 2
        call    system
        cmp     rax, -12
        jne     failure
        cmp     dword [result], 0x12345678
        jne     failure
        mov     edi, SYSTEM_CLIP_COUNT
        call    system
        cmp     rax, 3
        jne     failure
        mov     r13, rdx
        mov     r8, rdx
        mov     r9d, 1
        mov     edi, SYSTEM_CLIP_TYPED_SNAPSHOT
        mov     esi, 2
        lea     rdx, [result]
        mov     r10d, 2
        call    system
        cmp     rax, 2
        jne     failure
        cmp     edx, CLIPBOARD_TEXT_BLOCK
        jne     failure
        cmp     r9d, CLIP_CP1251
        jne     failure
        cmp     dword [result], 0x12340a0d
        jne     failure
        mov     edi, SYSTEM_CLIP_READ
        mov     esi, 2
        lea     rdx, [result]
        mov     r10d, 4
        call    system
        cmp     rax, 4
        jne     failure
        cmp     edx, CLIPBOARD_TEXT
        jne     failure
        cmp     dword [result], 0xe10a0de0
        jne     failure
        mov     edi, SYSTEM_CLIP_POP_AT
        mov     rsi, r13
        call    system
        test    rax, rax
        jnz     failure
        ret
.convert:
        lea     rsi, [result]
        lea     rdi, [clipboard_data]
        jmp     clipboard_convert

check_event_wait:
        mov     r14b, '@'               ; Q identifies the cross-volume test
        mov     edi, EVENT_WINDOW_RESIZE or EVENT_THREAD_MESSAGE
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    rax,rax
        js      failure
        ; This process owns no serial ports. Polling RX is valid, but
        ; it must not report any pending input from another process.
        mov     edi, EVENT_SERIAL_RX
        xor     esi, esi
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    rax, rax
        jnz     failure
        mov     edi, EVENT_BACKGROUND
        xor     esi, esi
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    rax, not EVENT_BACKGROUND
        jnz     failure
        ; Reject the first undefined bit and a mask whose low dword
        ; alone would be legal. Check the full native register width.
        iterate mask, EVENT_BACKGROUND shl 1, (1 shl 32) or EVENT_SIGNAL
                mov     rdi, mask
                xor     esi, esi
                mov     eax, SYS_WAIT_EVENT
                syscall
                cmp     rax, -1
                jne     failure
        end iterate

        xor     edi, edi
        mov     rsi, -2
        mov     eax, SYS_WAIT_EVENT
        syscall
        cmp     rax, -1
        jne     failure

        xor     edi, edi
        xor     esi, esi
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    rax, rax
        jnz     failure
        lea     rbx, [rdx + 5]

        xor     edi, edi
        mov     esi, 5
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    rax, rax
        jnz     failure
        cmp     rdx, rbx
        jb      failure
        ret

ipc_send_test:
        mov     edi,PROCESS_IPC_SEND
        lea     rdx,[message]
        mov     r10d,4
        jmp     process

check_ipc:
        push    rbx
        mov     r14b,'I'
        lea     r13,[rbx+8192]
        mov     edi,PROCESS_IPC_REGISTER
        mov     rsi,r13
        mov     edx,IPC_HEADER+2*IPC_DATA+7
        call    process
        test    rax,rax
        jnz     failure
        cmp     dword [r13+IPC_USED],IPC_HEADER
        jne     failure
        mov     edi,PROCESS_THREAD_SELF
        call    process
        mov     rsi,rax
        mov     edi,PROCESS_IPC_SEND
        xor     edx,edx
        mov     r10d,4
        call    process
        cmp     rax,-11
        jne     failure
        cmp     dword [r13+IPC_USED],IPC_HEADER
        jne     failure
        mov     dword [r13+IPC_LOCK],1
        call    ipc_send_test
        cmp     rax,-12
        jne     failure
        mov     dword [r13+IPC_LOCK],0
        mov     dword [r13+IPC_USED],-1
        call    ipc_send_test
        cmp     rax,-10
        jne     failure
        cmp     dword [r13+IPC_LOCK],0
        jne     failure
        mov     dword [r13+IPC_USED],IPC_HEADER
        lea     rdx,[heap_argument]
        call    spawn_probe
        mov     rbx,rax
        mov     rsi,rbx
        xor     edx,edx
        mov     edi,PROCESS_THREAD_LOOKUP
        call    process
        mov     r15,rax
        call    send_child
        mov     edi,EVENT_IPC
        mov     esi,250
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     rax,EVENT_IPC
        jne     failure
        call    wait_child
        cmp     rdx,53
        jne     failure
        cmp     dword [r13+IPC_USED],IPC_HEADER+2*IPC_DATA+7
        jne     failure
        add     r13,IPC_HEADER
        cmp     [r13+IPC_SENDER],r15
        jne     failure
        cmp     qword [r13+IPC_LENGTH],4
        jne     failure
        cmp     dword [r13+IPC_DATA],'DATA'
        jne     failure
        add     r13,IPC_DATA+4
        cmp     [r13+IPC_SENDER],r15
        jne     failure
        cmp     qword [r13+IPC_LENGTH],3
        jne     failure
        cmp     word [r13+IPC_DATA],'AT'
        jne     failure
        cmp     byte [r13+IPC_DATA+2],'A'
        jne     failure
        pop     rbx
        mov     dword [rbx+8192+IPC_USED],IPC_HEADER
        mov     edi,EVENT_IPC
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    rax,rax
        jnz     failure
        mov     r14b,'h'
        ret

check_thread_slots:
        mov     r14b, 'L'
        mov     rax,0x1007ef000-8
        mov     qword [rax],0x43414249
        mov     ebx, 1
.create:
        call    create_worker
        cmp     eax, ebx
        jne     failure
        inc     ebx
        cmp     ebx, PROCESS_THREAD_LIMIT
        jb      .create
        call    create_worker
        cmp     rax, -2
        jne     failure
        mov     edi, 1
        call    process
        mov     rbx, rax
        mov     edi, SYSTEM_PROCESSES
        lea     rsi, [system_snapshot]
        mov     edx, SYSTEM_MAX_PROCESSES * SYSTEM_PROCESS_SIZE
        call    system
        test    rax, rax
        jle     failure
        lea     rcx, [system_snapshot]
.scan:
        cmp     [rcx + SYSTEM_PROCESS_PID], rbx
        je      .found
        add     rcx, SYSTEM_PROCESS_SIZE
        dec     eax
        jnz     .scan
        jmp     failure
.found:
        cmp     dword [rcx + SYSTEM_PROCESS_THREADS], PROCESS_THREAD_LIMIT
        jne     failure
        mov     ebp,PROCESS_THREAD_LIMIT-1
        call    .await_ready
        mov     edi,PROCESS_THREAD_LOOKUP
        mov     rsi,rbx
        mov     edx,PROCESS_THREAD_LIMIT
        call    process
        cmp     rax,-1
        jne     failure
        mov     edi,PROCESS_THREAD_LOOKUP
        mov     rsi,rbx
        mov     edx,PROCESS_THREAD_LIMIT-1
        call    process
        mov     r15,rax
        mov     edi,PROCESS_THREAD_OWNER
        mov     rsi,r15
        call    process
        cmp     rax,rbx
        jne     failure
        cmp     rdx,PROCESS_THREAD_LIMIT-1
        jne     failure
        ; Kernel copies must accept the stack and reject its guard.
        mov     r10,[worker_top]
        sub     r10,16384
        call    .copy
        test    rax,rax
        jnz     failure
        mov     r10,[worker_top]
        sub     r10,16384+4096
        call    .copy
        cmp     rax,-11
        jne     failure
        mov     edi,PROCESS_THREAD_TERMINATE
        mov     rsi,r15
        call    process
        test    rax,rax
        jnz     failure
        mov     r10,[worker_top]
        sub     r10,16384
        call    .copy
        cmp     rax,-11
        jne     failure
        mov     ebx,PROCESS_THREAD_LIMIT-1
        call    create_worker
        cmp     eax,ebx
        jne     failure
        inc     ebp
        call    .await_ready
        mov     edi,PROCESS_THREAD_OWNER
        mov     rsi,r15
        call    process
        cmp     rax,-3
        jne     failure
        mov     rax,0x1007ef000-8
        cmp     qword [rax],0x43414249
        jne     failure
        mov     byte [worker_gate], 1
        mov     ebx, 0
.reuse:
        call    create_worker
        cmp     rax, -2
        jne     .reused
        mov     edi, 4
        mov     esi, 1
        call    process
        jmp     .reuse
.reused:
        test    rax, rax
        jle     failure
.wait:
        cmp     byte [worker_count], PROCESS_THREAD_LIMIT
        je      .done
        mov     edi, 4
        mov     esi, 1
        call    process
        jmp     .wait
.done:
        ret
.copy:
        mov     edi,SYSTEM_THREAD_INFO
        xor     esi,esi
        xor     edx,edx
        jmp     system
.await_ready:
        cmp     [worker_ready],bpl
        je      .done
        mov     edi,4
        mov     esi,1
        call    process
        jmp     .await_ready
create_worker:
        mov     edi, 2
        lea     rsi, [gated_worker]
        mov     edx, ebx
        jmp     process
gated_worker:
        test    edi, edi
        jz      .wait
        cmp     edi, edx
        jne     child_error
        cmp     edx,4
        jae     .extra
        mov     rax,0x100800000
        imul    ecx,edx,16384
        sub     rax,rcx
        cmp     rsp,rax
        jne     child_error
        jmp     .check
.extra:
        mov     rax,0x100800000
        cmp     rsp,rax
        jbe     child_error
        cmp     edx,PROCESS_THREAD_LIMIT-1
        jne     .check
        mov     [worker_top],rsp
.check:
        cmp     qword [rsp-16384],0
        jne     child_error
        mov     [rsp-16384],rdx
        lock inc byte [worker_ready]
.wait:
        cmp     byte [worker_gate], 0
        jne     .exit
        mov     edi,4
        mov     esi,1
        call    process
        jmp     .wait
.exit:
        lock inc byte [worker_count]
        mov     edi, 3
        call    process
        ud2

; Test syscall validation, deadline delivery, selective wake, private
; ownership, waiter reuse, and wake with EFAULT on heap unmap.
check_futex:
        mov     r14b, 'g'
        lea     rsi, [futex_word]
        mov     edi, PROCESS_FUTEX_WAIT
        mov     edx, 1
        xor     r10d, r10d
        call    process
        cmp     rax, PROCESS_FUTEX_CHANGED
        jne     failure
        inc     rsi
        call    process
        cmp     rax, -1
        jne     failure
        lea     rsi, [start]
        call    process
        cmp     rax, -11
        jne     failure
        lea     rsi, [futex_word]
        xor     edx, edx
        call    process
        cmp     rax, PROCESS_FUTEX_TIMED_OUT
        jne     failure
        call    futex_ticks
        mov     r15, rdx
        mov     edi, PROCESS_FUTEX_WAIT
        lea     rsi, [futex_word]
        xor     edx, edx
        mov     r10d, 4
        call    process
        cmp     rax, PROCESS_FUTEX_TIMED_OUT
        jne     failure
        call    futex_ticks
        sub     rdx, r15
        cmp     rdx, 4
        jb      failure

        mov     r14b, 'i'
        ; Reserve the lower slot but make it enter WAIT last. WAKE(1)
        ; must choose the earlier waiter, even in a higher slot.
        xor     edx, edx
        call    start_futex_worker
        lea     rdx, [futex_word]
        call    start_futex_worker
        mov     ebx, 1
        call    futex_wait_until_ready
        lea     rdx, [futex_child_arg]
        call    spawn_probe
        mov     rbx, rax
        call    wait_child
        cmp     rdx, 37
        jne     failure
        cmp     dword [futex_done], 0
        jne     failure
        mov     dword [futex_gate], 1
        mov     ebx, 2
        call    futex_wait_until_ready
        mov     dword [futex_word], 1
        mov     edx, 1
        call    wake_futex_word
        cmp     rax, 1
        jne     failure
        mov     ebx, 1
        call    futex_wait_until_done
        cmp     dword [futex_late_done], 0
        jne     failure
        cmp     qword [futex_result], 0
        jne     failure
        mov     edx, 1
        call    wake_futex_word
        cmp     rax, 1
        jne     failure
        mov     ebx, 2
        call    futex_wait_until_done
        cmp     dword [futex_late_done], 1
        jne     failure
        cmp     qword [futex_result], 0
        jne     failure
        mov     edx, 10
        call    wake_futex_word
        test    rax, rax
        jnz     failure

        mov     r14b, 'j'
        mov     edi, SYSTEM_HEAP_RESIZE
        mov     esi, 4096
        call    system
        test    rax, rax
        js      failure
        mov     rdx, rax
        call    start_futex_worker
        mov     ebx, 3
        call    futex_wait_until_ready
        mov     edi, SYSTEM_HEAP_RESIZE
        xor     esi, esi
        call    system
        test    rax, rax
        js      failure
        call    futex_wait_until_done
        cmp     qword [futex_result], -11
        jne     failure
        jmp     futex_work_slice     ; allow the last worker to discard its slot

start_futex_worker:
        mov     edi, 2
        lea     rsi, [futex_worker]
        call    process
        test    rax, rax
        jle     failure
        ret
futex_ticks:
        xor     edi, edi
        xor     esi, esi
        mov     eax, SYS_WAIT_EVENT
        syscall
        ret
wake_futex_word:
        mov     edi, PROCESS_FUTEX_WAKE
        lea     rsi, [futex_word]
        jmp     process
futex_work_slice:
        mov     edi, 4
        mov     esi, 6
        jmp     process
futex_wait_until_ready:
        call    futex_work_slice
        cmp     [futex_ready], ebx
        jne     futex_wait_until_ready
        jmp     futex_work_slice      ; let a worker preempted at WAIT enter it
futex_wait_until_done:
        call    futex_work_slice
        cmp     [futex_done], ebx
        jb      futex_wait_until_done
        jne     failure
        ret
futex_worker:
        push    rdi
        test    rdi, rdi
        jnz     .ready
.gate:
        call    futex_work_slice
        cmp     dword [futex_gate], 0
        je      .gate
        lea     rdi, [futex_word]
.ready:
        inc     dword [futex_ready]
        mov     rsi, rdi
        mov     edi, PROCESS_FUTEX_WAIT
        xor     edx, edx
        mov     r10, PROCESS_FUTEX_FOREVER
        call    process
        mov     [futex_result], rax
        pop     rdi
        test    rdi, rdi
        jnz     .done
        mov     dword [futex_late_done], 1
.done:
        inc     dword [futex_done]
        mov     edi, 3
        call    process
        ud2
futex_child:
        mov     edx, 10
        call    wake_futex_word
        test    rax, rax
        jnz     child_error
        mov     edi, 37
        jmp     exit
futex_child_arg db 'f', 0

; A separately loaded process sees the same physical page. Its exit drops
; one reference. Closing the last mapping allows a fresh zeroed page.
check_shared_memory:
        mov     r14b, 'm'
        xor     edx, edx
        call    open_shared_test_page
        cmp     rax, -3
        jne     failure
        mov     edx, PROCESS_SHARED_CREATE
        call    open_shared_test_page
        test    rax, rax
        js      failure
        mov     r13, rax
        cmp     qword [r13], 0
        jne     failure
        cmp     qword [r13 + PROCESS_SHARED_PAGE_BYTES - 8], 0
        jne     failure
        mov     dword [r13], 'TEST'
        xor     edx, edx
        call    open_shared_test_page
        cmp     rax, r13
        jne     failure
        lea     rdx, [shared_child_arg]
        call    spawn_probe
        mov     rbx, rax
        lea     rdx, [shared_child_arg]
        call    spawn_probe
        mov     r12, rax
.ready:
        call    futex_work_slice
        cmp     dword [r13 + 4], 2
        jne     .ready
        call    futex_work_slice

        ; Shared and private wake are distinct, and the byte offset matters.
        mov     r14b, 'k'
        mov     edi, PROCESS_SHARED_FUTEX_WAKE
        lea     rsi, [futex_word]
        mov     edx, 1
        call    process
        cmp     rax, -1
        jne     failure
        mov     edi, PROCESS_SHARED_FUTEX_WAKE
        lea     rsi, [r13 + 8]
        mov     edx, 1
        call    process
        test    rax, rax
        jnz     failure
        mov     edi, PROCESS_FUTEX_WAKE
        mov     rsi, r13
        mov     edx, 2
        call    process
        test    rax, rax
        jnz     failure

        mov     dword [r13], 'WAKE'
        call    wake_one_shared
        call    futex_work_slice
        cmp     dword [r13 + 8], 1
        jne     failure
        call    wake_one_shared
        call    wait_child
        cmp     rdx, 38
        jne     failure
        mov     rbx, r12
        call    wait_child
        cmp     rdx, 38
        jne     failure
        cmp     dword [r13], 'BACK'
        jne     failure

        mov     edi, PROCESS_SHARED_CLOSE
        lea     rsi, [r13 + 1]
        call    process
        cmp     rax, -1
        jne     failure
        mov     edi, PROCESS_SHARED_CLOSE
        mov     rsi, r13
        call    process
        test    rax, rax
        jnz     failure
        mov     edi, PROCESS_SHARED_CLOSE
        mov     rsi, r13
        call    process
        cmp     rax, -3
        jne     failure
        mov     edi, PROCESS_SHARED_FUTEX_WAKE
        mov     rsi, r13
        mov     edx, 1
        call    process
        cmp     rax, -11
        jne     failure
        xor     edx, edx
        call    open_shared_test_page
        cmp     rax, -3
        jne     failure
        mov     edx, PROCESS_SHARED_CREATE
        call    open_shared_test_page
        test    rax, rax
        js      failure
        cmp     qword [rax], 0
        jne     failure
        mov     rsi, rax
        mov     edi, PROCESS_SHARED_CLOSE
        call    process
        test    rax, rax
        jnz     failure
        ret

wake_one_shared:
        mov     edi, PROCESS_SHARED_FUTEX_WAKE
        mov     rsi, r13
        mov     edx, 1
        call    process
        cmp     rax, 1
        jne     failure
        ret

open_shared_test_page:
        mov     edi, PROCESS_SHARED_OPEN
        mov     rsi, 'K64share'
        jmp     process
shared_child:
        xor     edx, edx
        call    open_shared_test_page
        test    rax, rax
        js      child_error
        mov     r13, rax
        cmp     dword [r13], 'TEST'
        jne     child_error
        inc     dword [r13 + 4]
        mov     edi, PROCESS_SHARED_FUTEX_WAIT
        mov     rsi, r13
        mov     edx, 'TEST'
        mov     r10, PROCESS_FUTEX_FOREVER
        call    process
        test    rax, rax
        jnz     child_error
        cmp     dword [r13], 'WAKE'
        jne     child_error
        inc     dword [r13 + 8]
        cmp     dword [r13 + 8], 2
        jne     .done
        mov     dword [r13], 'BACK'
.done:
        mov     edi, 38
        jmp     exit
shared_child_arg db 'm', 0

include 'pipe-probe.inc'
include 'socket-pair-probe.inc'
include 'region-probe.inc'
include 'library-probe.inc'

check_cross_process_fd:
        mov     r14b, 'N'
        lea     rdx, [pin_argument]
        call    spawn_probe
        mov     rbx, rax
        call    send_child
        call    receive_message
        cmp     rdx, rbx
        jne     failure
        mov     edi, 2
        lea     rsi, [moved_file]
        call    mutate
        cmp     rax, -12
        jne     failure
        xor     edi, edi
        lea     rsi, [moved_file]
        lea     rdx, [message]
        mov     r10d, 4
        call    mutate
        cmp     rax, -12
        jne     failure
        call    send_child
        call    wait_child
        cmp     rdx, 40
        jne     failure
        ; With the other process gone, a no-op rename reaches the
        ; directory check instead of being rejected by an open FD.
        mov     edi, 3
        lea     rsi, [moved_file]
        lea     rdx, [moved_file]
        call    mutate_ok
        ret

pin_file:
        call    receive_message
        mov     rbx, rdx
        lea     rdi, [moved_file]
        xor     esi, esi
        mov     eax, 4
        syscall
        test    rax, rax
        js      child_error
        call    send_child
        call    receive_message
        mov     edi, 40                    ; exit with the file still open
        jmp     exit

low_space:
        mov     r14b, 'M'
        mov     edi, 5
        lea     rsi, [rollback_file]
        lea     rdx, [message]
        mov     r10d, 4
        call    mutate_ok
        mov     r14b,'q'
        mov     edi,MUTATE_APPEND_FILE
        lea     rsi,[rollback_file]
        lea     rdx,[payload]
        mov     r10d,PAYLOAD_SIZE
        call    mutate
        cmp     rax,-2
        jne     failure
        mov     r14b,'M'
        mov     edi, 6
        lea     rsi, [rollback_file]
        xor     edx, edx
        call    mutate_ok
        mov     edi, 7
        lea     rsi, [message]
        mov     edx, 4
        call    mutate_ok
        mov     edi, 7
        lea     rsi, [payload]
        mov     edx, PAYLOAD_SIZE
        call    mutate
        cmp     rax, -2
        jne     failure
        mov     edi, 8
        call    mutate
        cmp     rax, -1
        jne     failure
        mov     r14b, 'm'
        mov     edi, 3
        lea     rsi, [disk_filler]
        lea     rdx, [long_disk_filler]
        call    mutate_ok
        mov     edi, 3
        lea     rsi, [long_disk_filler]
        lea     rdx, [disk_filler]
        call    mutate_ok
        mov     r14b, 'n'
        mov     edi, 1
        lea     rsi, [large_tree_dir]
        call    mutate_ok
        mov     edi, 1
        lea     rsi, [large_tree_child]
        call    mutate_ok
        mov     edi, 3
        lea     rsi, [disk_filler]
        lea     rdx, [large_tree_file]
        call    mutate_ok
        mov     edi, 4
        lea     rsi, [large_tree_dir]
        lea     rdx, [large_tree_target]
        call    mutate
        cmp     rax, -2
        jne     failure
        lea     rdi, [large_tree_target]
        call    reject_long_file
        mov     edi, 3
        lea     rsi, [large_tree_file]
        lea     rdx, [disk_filler]
        call    mutate_ok
        mov     edi, 2
        lea     rsi, [large_tree_child]
        call    mutate_ok
        mov     edi, 2
        lea     rsi, [large_tree_dir]
        call    mutate_ok
        mov     edi, 5
        lea     rsi, [marker_pass]
        lea     rdx, [message]
        mov     r10d, 4
        call    mutate_ok
        xor     edi, edi
        jmp     exit

spawn_child:
        lea     rdx, [child_argument]
spawn_probe:
        xor     edi, edi
        lea     rsi, [probe_path]
        call    process
        test    rax, rax
        jle     failure
        ret
send_child:
        mov     edi, 6
        mov     rsi, rbx
        lea     rdx, [message]
        mov     r10d, 4
        call    process
        test    rax, rax
        jnz     failure
        ret
wait_child:
        mov     edi, 5
        mov     rsi, rbx
        call    process
        test    rax, rax
        jz      .done
        cmp     rax, -12
        jne     failure
        mov     edi, 4
        mov     esi, 1
        call    process
        jmp     wait_child
.done:
        ret
mutate_ok:
        call    mutate
        test    rax, rax
        jnz     failure
        ret
mutate:
        mov     eax, 11
        syscall
        ret
process:
        mov     eax, 10
        syscall
        ret
failure:
        mov     [result], r14b
        xor     edi, edi
        lea     rsi, [marker_fail]
        lea     rdx, [result]
        mov     r10d, 1
        call    mutate
        mov     edi, 1
exit:
        xor     eax, eax
        syscall
        ud2

probe_path      db '/PROGRAMS/PROBE.BIN', 0
short_argument_program db '/PROGRAMS/CALENDAR.BIN',0
child_argument  db 'c', 0
instant_argument db 'z', 0
heap_argument   db 'h', 0
invalid_image   db '/README.TXT', 0
missing_program db '/PROGRAMS/MISSING.BIN', 0
tmp0_root       db '/tmp0', 0
tmp0_file       db '/tmp0/DATA.TXT', 0
tmp1_root       db '/tmp1', 0
tmp1_file       db '/tmp1/DATA.TXT', 0
tmp9_file       db '/TMP9/COPY.TXT', 0
file_metadata_input:
        dd FILE_INFO_READ_ONLY or FILE_INFO_HIDDEN or FILE_INFO_ARCHIVE
        dd 4aa35200h
        dw 4aa2h
        db 145,0
        dd 4aa15564h
copy_root_metadata:
        dd FILE_INFO_HIDDEN or FILE_INFO_SYSTEM or FILE_INFO_DIRECTORY
        dd 4aa35200h
        dw 4aa2h
        db 145,0
        dd 4aa15564h
tmp0_copy db '/tmp0/DUP.TXT',0
message         db 'DATA'
folder          db '/TEMP', 0
first_file      db '/TEMP/ONE.TXT', 0
copied_file     db '/TEMP/TWO.TXT', 0
moved_file      db '/MOVED.TXT', 0
marker_pass     db '/PASS.TXT', 0
marker_fail     db '/FAIL.TXT', 0
stream_file     db '/STREAM.TXT', 0
cancel_file     db '/CANCEL.TXT', 0
abandon_file    db '/ABANDON.TXT', 0
abandon_argument db 'a', 0
fault_argument  db 'x', 0
wait_argument   db 'w', 0
rollback_file   db '/ORIG.TXT', 0
pin_argument    db 'p', 0
header_file     db '/BAD.BIN', 0
HEADER_CASE_SIZE = 25
bad_headers:
        db 'K64APP01'
        dd 23, 24
        dq 0
        db 0xCC
        db 'K64APP01'
        dd 24, 23
        dq 0
        db 0xCC
        db 'K64APP01'
        dd 24, 25
        dq 0
        db 0xCC
        db 'K64APP01'
        dd 24, 24
        dq PROCESS_IMAGE_LONG_ARGUMENTS shl 1
        db 0xCC
bad_headers_end:
volume_zero_mark db '0:/MARK.TXT', 0
volume_one_mark  db '1:/MARK.TXT', 0
missing_volume_mark db '2:/MARK.TXT', 0
volume_stream    db '1:/STREAM.TXT', 0
volume_source_dir db '0:/ROMS', 0
volume_copied_dir db '1:/ROMCOPY', 0
volume_readonly_target db '1:/Denied directory', 0
volume_move_tree db '0:/Long source tree', 0
volume_move_child db '0:/Long source tree/CHILD', 0
volume_move_leaf db '0:/Long source tree/CHILD/Long file.txt', 0
volume_moved_tree db '1:/Moved tree', 0
volume_moved_leaf db '1:/Moved tree/CHILD/Long file.txt', 0
job_from db '0:/Pending source',0
job_to db '1:/Pending destination',0
job_empty db '0:/Pending source/EMPTY.TXT',0
job_large db '0:/Pending source/LARGE.DAT',0
job_result db '1:/Pending destination/LARGE.DAT',0
job_pad db '0:/Pending source/F'
job_digits db '00.DAT',0
job_pad_end:
stream_move_from db '0:/SMFROM.BIN',0
stream_move_to db '1:/SMTO.BIN',0
volume_move_file db '0:/XFER.TXT', 0
volume_moved_file db '1:/Moved file.txt', 0
volume_big_source db '0:/SOURCE.BIN', 0
volume_failing_tree db '0:/FAILTREE', 0
volume_failing_leaf db '0:/FAILTREE/BIG.BIN', 0
volume_failing_target db '1:/Move too large', 0
volume_shared_tree db '0:/SHARED', 0
volume_shared_target db '1:/Shared target', 0
long_nested_file db '/long DIRECTORY name/okay.txt', 0
root_path        db '/', 0
listed_directory db 'Long directory name', 0
.end:
listed_unicode   db 'Привет 😀.txt', 0
.end:
long_unicode_file db '/привет 😀.TXT', 0
long_child_path  db '/Long directory name/PROBE.BIN', 0
long_alias_file  db '/UNICOD~1.TXT', 0
bad_checksum_file db '/Ghost filename.txt', 0
bad_sequence_file db '/Wrong sequence.txt', 0
bad_utf8_file    db '/long invalid ', 0xc0, 0xaf, '.txt', 0
created_long_file db '/Created filename across boundary.txt', 0
created_alias db '/K64~0002.TXT', 0
created_folded_file db '/CREATED filename across BOUNDARY.txt', 0
copied_long_file db '/Long directory name/Copy with spaces.txt', 0
renamed_long_file db '/Renamed with spaces.txt', 0
case_renamed_file db '/RENAMED with spaces.TXT', 0
created_long_dir db '/A newly created directory', 0
created_long_empty db '/A newly created directory/Empty file.txt', 0
renamed_long_dir db '/Renamed directory in place', 0
renamed_long_empty db '/Renamed directory in place/Empty file.txt', 0
disk_filler db '/FILLER.BIN', 0
long_disk_filler db '/Big disk filler.bin', 0
uppercase_file db '/Long directory name/CASE.TXT', 0
mixed_case_file db '/Long directory name/Case.txt', 0
move_from_dir db '/FROM', 0
move_to_dir db '/TO', 0
move_old_path db '/FROM/Directory to move', 0
move_old_child db '/FROM/Directory to move/CHILD', 0
move_new_path db '/TO/Moved directory name', 0
move_keep_file db '/FROM/Directory to move/CHILD/KEEP.TXT', 0
move_new_keep_file db '/TO/Moved directory name/CHILD/KEEP.TXT', 0
move_descendant db '/FROM/Directory to move/CHILD/loop', 0
move_self_parent db '/FROM/Directory to move/CHILD/../loop', 0
move_from_mark db '/FROM/A.TXT', 0
move_to_mark db '/TO/B.TXT', 0
move_original_mark db '/FROM/Directory to move/../A.TXT', 0
move_moved_mark db '/TO/Moved directory name/../B.TXT', 0
move_root_dir db '/Root mover long name', 0
move_root_to_dir db '/TO/Nested root mover', 0
move_root_to_mark db '/TO/Nested root mover/../B.TXT', 0
move_root_readme db '/Root mover long name/../README.TXT', 0
copy_large_file db '/Tree source/Long child directory/LARGE.BIN', 0
copy_changed_file db '/Tree source/CHANGED.TXT', 0
tree_child_arg db 'T',0
tree_parent_to db '/tmp7/PARENT',0
tree_parent_file db '/tmp7/PARENT/Long child directory/File with spaces.txt',0
tree_child_to db '/tmp8/CHILD',0
tree_child_file db '/tmp8/CHILD/Long child directory/File with spaces.txt',0
tree_orphan_to db '/tmp8/ABANDON',0
copy_source_dir db '/Tree source', 0
copy_source_child db '/Tree source/Long child directory', 0
copy_source_empty_dir db '/Tree source/EMPTY', 0
copy_source_file db '/Tree source/Long child directory/File with spaces.txt', 0
copy_source_empty_file db '/Tree source/ZERO.TXT', 0
copy_into_source db '/Tree source/Long child directory/Loop tree', 0
copy_target_dir db '/Tree target', 0
copy_target_file db '/Tree target/Long child directory/File with spaces.txt', 0
readonly_tree_path db '/ROMS', 0
pin_directory_dot db '/Tree source/Long child directory/.', 0
copy_padding_path db '/Tree source/PAD'
copy_padding_digits db '00.TXT', 0
copy_padding_end:
large_tree_dir db '/TMPDIR', 0
large_tree_child db '/TMPDIR/EMPTY', 0
large_tree_file db '/TMPDIR/FILLER.BIN', 0
large_tree_target db '/Copy temp tree', 0
forbidden_long_file db '/forbidden ? name.txt', 0
long_punctuation_file db '/Long directory name/Note,1.txt', 0
updated_payload db 'NEW!'


; A callable entry on the first page beyond the old 64 KiB image limit.
        db (0x10000 - ($ - APP_BASE)) dup 0
check_image_workspace:
        mov     r14b,'W'
        mov     edi,SYSTEM_WORKSPACE
        mov     esi,4096
        mov     eax,SYS_SYSTEM
        syscall
        lea     rdx,[workspace_expected]
        cmp     rax,rdx
        jne     failure
        mov     dword [rax+4092],0x71554933
        mov     edi,SYSTEM_WORKSPACE
        mov     esi,8192
        mov     eax,SYS_SYSTEM
        syscall
        lea     rdx,[workspace_expected]
        cmp     rax,rdx
        jne     failure
        cmp     dword [rax+4092],0x71554933
        jne     failure
        mov     byte [rax+8191],1
        mov     edi,SYSTEM_WORKSPACE
        mov     esi,WORKSPACE_MAX_BYTES
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,-1
        jne     failure
        ret
check_heap:
        push    rbx
        mov     r14b,'h'
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     esi,0x600001              ; crosses three additional PT boundaries
        call    system
        test    rax,rax
        js      failure
        mov     rbx,rax
        cmp     qword [rbx+0x600000],0
        jne     failure
        mov     dword [rbx+4094],0x74736574
        mov     dword [rbx+0x600000],0x12345678
        mov     edi,SYSTEM_CLIP_COUNT
        call    system
        mov     r15,rax
        mov     edi,SYSTEM_CLIP_PUSH
        lea     rsi,[rbx+4094]
        mov     edx,4
        mov     r10d,CLIPBOARD_RAW
        call    system
        test    rax,rax
        js      failure
        mov     edi,SYSTEM_CLIP_READ
        mov     rsi,r15
        lea     rdx,[rbx+0x4ffffe]
        mov     r10d,4
        call    system
        cmp     rax,4
        jne     failure
        cmp     dword [rbx+0x4ffffe],0x74736574
        jne     failure
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     esi,HEAP_MAX_BYTES+1
        call    system
        cmp     rax,-1
        jne     failure
        cmp     dword [rbx+0x600000],0x12345678
        jne     failure
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     esi,8192
        call    system
        cmp     rax,rbx
        jne     failure
        mov     edi,SYSTEM_CLIP_PUSH
        lea     rsi,[rbx+8190]           ; half of this source was unmapped
        mov     edx,4
        mov     r10d,CLIPBOARD_RAW
        call    system
        cmp     rax,-11
        jne     failure
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     esi,0x600001
        call    system
        cmp     rax,rbx
        jne     failure
        cmp     qword [rbx+0x600000],0
        jne     failure
        cmp     dword [rbx+4094],0x74736574
        jne     failure
        ; Transfer a multi-page image and query a slice across its first link.
        mov     edi,SYSTEM_CLIP_COUNT
        call    system
        mov     r15,rax
        mov     dword [rbx+4086],0x44332211
        mov     dword [rbx+12288],0x12345678
        mov     edi,SYSTEM_CLIP_PUSH
        mov     rsi,rbx
        mov     edx,12292
        mov     r10d,CLIPBOARD_IMAGE
        call    system
        test    rax,rax
        jnz     failure
        mov     edi,SYSTEM_CLIP_SLICE
        mov     rsi,r15
        lea     rdx,[result]
        mov     r10d,4
        mov     r8d,4086
        call    system
        cmp     rax,4
        jne     failure
        cmp     edx,CLIPBOARD_IMAGE
        jne     failure
        cmp     dword [result],0x44332211
        jne     failure
        mov     edi,SYSTEM_CLIP_READ
        mov     rsi,r15
        lea     rdx,[rbx+65535]
        mov     r10d,12292
        call    system
        cmp     rax,12292
        jne     failure
        cmp     dword [rbx+65535+12288],0x12345678
        jne     failure
        mov     edi,SYSTEM_CLIP_SLICE
        mov     rsi,r15
        lea     rdx,[result]
        mov     r10d,8
        mov     r8d,12288
        call    system
        cmp     rax,4
        jne     failure
        cmp     dword [result],0x12345678
        jne     failure
        mov     edi,SYSTEM_CLIP_SLICE
        mov     rsi,r15
        mov     r8d,12293
        call    system
        cmp     rax,-1
        jne     failure
        mov     edi,SYSTEM_CLIP_POP
        call    system
        test    rax,rax
        jnz     failure
        ; The child maps the same VA and writes its own marker there.
        call    check_ipc
        cmp     dword [rbx+4094],0x74736574
        jne     failure
        mov     edi,SYSTEM_HEAP_RESIZE
        xor     esi,esi
        call    system
        cmp     rax,rbx
        jne     failure
        mov     edi,SYSTEM_CLIP_PUSH
        mov     rsi,rbx
        mov     edx,4
        mov     r10d,CLIPBOARD_RAW
        call    system
        cmp     rax,-11
        jne     failure
        ; Reusing the heap VA must not reactivate the old IPC alias.
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     esi,0x201000
        call    system
        cmp     rax,rbx
        jne     failure
        mov     edi,PROCESS_THREAD_SELF
        call    process
        mov     rsi,rax
        call    ipc_send_test
        cmp     rax,-7
        jne     failure
        pop     rbx
        ret
heap_child:
        ; Live blocks are reclaimed even when the process does not free them.
        mov     edi,PROCESS_BLOCK_ALLOC
        mov     esi,8193
        call    process
        test    rax,rax
        js      child_error
        mov     byte [rax+8192],0x4d
        mov     rsi,rax
        mov     edi,PROCESS_BLOCK_DECOMMIT
        mov     edx,4096
        mov     r10d,4096
        call    process
        test    rax,rax
        jnz     child_error
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     esi,0x201000
        call    system
        test    rax,rax
        js      child_error
        cmp     dword [rax+4094],0
        jne     child_error
        mov     dword [rax+4094],0xdeadbeef
        call    receive_message
        mov     rsi,rdx
        xor     edx,edx
        mov     edi,PROCESS_THREAD_LOOKUP
        call    process
        mov     rsi,rax
        call    ipc_send_test
        test    rax,rax
        jnz     child_error
        lea     rdx,[message+1]
        mov     r10d,3
        mov     edi,PROCESS_IPC_SEND
        call    process
        test    rax,rax
        jnz     child_error
        call    ipc_send_test
        cmp     rax,-10
        jne     child_error
        mov     edi,53
        jmp     exit

; Changing the physical directory is atomic with respect to lookup. Operate
; through both public names, including two different paths in the same syscall.
check_system_directory:
        mov     r14b,'K'
        lea     rsi,[aux_root]
        mov     edi,SYSTEM_SET_AUX_DIR
        mov     eax,13
        syscall
        test    rax,rax
        jnz     failure
        lea     rsi,[aux_bad]
        mov     edi,SYSTEM_SET_AUX_DIR
        mov     eax,13
        syscall
        test    rax,rax
        jns     failure
        lea     rsi,[aux_source]
        lea     rdx,[aux_data]
        mov     r10d,4
        xor     edi,edi
        mov     eax,11
        syscall
        test    rax,rax
        jnz     failure
        lea     rsi,[aux_source]
        lea     rdx,[aux_copy]
        mov     edi,4
        mov     eax,11
        syscall
        test    rax,rax
        jnz     failure
        lea     rdi,[aux_physical]
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      failure
        mov     edi,eax
        lea     rsi,[result]
        mov     edx,4
        mov     eax,5
        syscall
        cmp     rax,4
        jne     failure
        cmp     dword [result],'AUX!'
        jne     failure
        mov     eax,6
        syscall
        ret
aux_root db '0:/PROGRAMS/',0
aux_bad db '0:/PROGRAMS/PROBE.BIN',0
aux_source db '/K/AUX1.TXT',0
aux_copy db '/KoLiBrIoS/AUX2.TXT',0
aux_physical db '0:/PROGRAMS/AUX2.TXT',0
aux_data db 'AUX!'

check_load_file:
        mov     r14b,'L'
        mov     edi,PROCESS_LOAD_FILE
        lea     rsi,[missing_program]
        mov     edx,123
        call    process
        cmp     rax,-3
        jne     failure
        test    rdx,rdx
        jnz     failure
        lea     rsi,[load_directory]
        call    process
        cmp     rax,-5
        jne     failure
        lea     rsi,[probe_path]
        call    process
        test    rax,rax
        jle     failure
        mov     rbx,rax
        cmp     rdx,load_image_end-APP_BASE
        jne     failure
        mov     rax,'K64APP01'
        cmp     [rbx],rax
        jne     failure
        cmp     dword [rbx+rdx-4],'tail'
        jne     failure
        mov     byte [rbx],0
        mov     edi,PROCESS_BLOCK_FREE
        mov     rsi,rbx
        call    process
        test    rax,rax
        jnz     failure
        call    own_private_kib
        cmp     rax,r13
        jne     failure
        ret
include 'thread-terminate-probe.inc'
include 'thread-stack-probe.inc'
include 'large-ipc-probe.inc'
include 'signal-probe.inc'
include 'exception-probe.inc'
include 'kpck-probe.inc'
; Duplicate registrations must not multiply events, and deletion is
; scoped to this task. Exercise make, break and modifier-only predicates.
check_hotkeys:
        mov     r14b,'H'
        mov     edi,PROCESS_HOTKEY_REGISTER
        mov     esi,0x200
        xor     edx,edx
        call    process
        cmp     rax,-1
        jne     failure
        mov     esi,0x45
        mov     edx,0x050
        call    process
        cmp     rax,-1
        jne     failure
        xor     edx,edx
        call    .pair
        mov     esi,0xc5
        mov     edx,0x432
        call    .pair
        xor     esi,esi
        mov     edx,0x011
.pair:
        mov     edi,PROCESS_HOTKEY_REGISTER
        call    process
        test    rax,rax
        jnz     failure
        call    process
        test    rax,rax
        jnz     failure
        mov     edi,PROCESS_HOTKEY_UNREGISTER
        call    process
        test    rax,rax
        jnz     failure
        call    process
        cmp     rax,-3
        jne     failure
        ret
load_directory db '/PROGRAMS',0
        db 'tail'
load_image_end:
workspace_expected = ($ + 4095) and -4096
