check_library:
        call    check_memory_library
        mov     r14b, 'L'
        mov     edi, PROCESS_LIBRARY_OPEN
        lea     rsi, [invalid_image]
        call    process
        cmp     rax, -1
        jne     failure
        call    open_sample_library
        mov     r12, rax
        mov     edi, PROCESS_LIBRARY_RESOLVE
        mov     rsi, r12
        xor     edx, edx
        call    process
        test    rax, rax
        jle     failure
        mov     edi, 5
        call    rax
        cmp     eax, 42
        jne     failure
        mov     edi, PROCESS_LIBRARY_RESOLVE
        mov     rsi, r12
        mov     edx, 1
        call    process
        test    rax, rax
        jle     failure
        call    rax
        cmp     eax, 0x64001234
        jne     failure
        mov     edi, PROCESS_LIBRARY_RESOLVE
        mov     rsi, r12
        mov     edx, 2
        call    process
        cmp     rax, -1
        jne     failure
        mov     edi, PROCESS_LIBRARY_CLOSE
        mov     rsi, r12
        call    process
        test    rax, rax
        jnz     failure
        call    open_sample_library
        mov     r13, rax
        cmp     r13, r12
        je      failure
        mov     edi, PROCESS_LIBRARY_RESOLVE
        mov     rsi, r12
        xor     edx, edx
        call    process
        cmp     rax, -3
        jne     failure
        ; Exercise the production library in two slots away from its usual base.
        call    check_tinygl_instances
        ; Leave the legacy mapping installed while testing the new format.
        call    check_library_v2
        ret

; SysV stack alignment for the actual Clang-generated code. Each call to
; glClear dispatches through a relocated function table and uses private BSS.
check_tinygl_instances:
        mov     r14b,'g'
        push    rbp
        mov     rbp,rsp
        and     rsp,-16
        xor     ebx,ebx
.instance:
        mov     edi,PROCESS_LIBRARY_OPEN
        lea     rsi,[tgl_test_path]
        call    process
        test    rax,rax
        jle     failure
        mov     r12,rax
        lea     rdx,[tgl_test_open]
        call    .resolve
        mov     ecx,ebx
        shl     ecx,17
        lea     rdi,[tgl_test_frames]
        mov     edx,ebx
        shl     edx,10
        add     rdi,rdx
        lea     r8,[tgl_test_arenas]
        add     rcx,r8
        mov     r8d,131072
        mov     esi,16
        mov     edx,16
        call    rax
        lea     rdx,[tgl_test_color]
        call    .resolve
        xorps   xmm0,xmm0
        xorps   xmm1,xmm1
        xorps   xmm2,xmm2
        xorps   xmm3,xmm3
        mov     edx,0x3f800000
        test    ebx,ebx
        jnz     .blue
        movd    xmm0,edx
        jmp     .color
.blue:
        movd    xmm2,edx
.color:
        call    rax
        lea     rdx,[tgl_test_clear]
        call    .resolve
        test    ebx,ebx
        jnz     .both_ready
        mov     r13,r12
        mov     r15,rax
        inc     ebx
        jmp     .instance
.both_ready:
        cmp     rax,r15
        je      failure
        mov     edi,0x4000
        call    rax
        cmp     dword [tgl_test_frames+2044],0x0000ff
        jne     failure
        cmp     dword [tgl_test_frames],0
        jne     failure
        mov     rsi,r12
        call    .close
        mov     edi,0x4000
        call    r15
        cmp     dword [tgl_test_frames+1020],0xff0000
        jne     failure
        cmp     dword [tgl_test_frames+1024],0x0000ff
        jne     failure
        mov     rsi,r13
        call    .close
        mov     rsp,rbp
        pop     rbp
        ret
.resolve:
        mov     edi,PROCESS_LIBRARY_RESOLVE_NAME
        mov     rsi,r12
        call    process
        test    rax,rax
        jle     failure
        ret
.close:
        mov     edi,PROCESS_LIBRARY_CLOSE
        call    process
        test    rax,rax
        jnz     failure
        ret
tgl_test_path db '/LIB/TINYGL.K64',0
tgl_test_open db 'tgl_open',0
tgl_test_color db 'glClearColor',0
tgl_test_clear db 'glClear',0

open_sample_library:
        mov     edi, PROCESS_LIBRARY_OPEN
        lea     rsi, [sample_library]
        call    process
        test    rax, rax
        jle     failure
        ret

sample_library db '/PROGRAMS/SAMPLE.K64', 0

check_library_v2:
        mov     r14b, 'V'
        mov     edi, PROCESS_LIBRARY_OPEN
        lea     rsi, [oversize_library_v2]
        call    process
        cmp     rax, -1
        jne     failure
        mov     edi, PROCESS_LIBRARY_OPEN
        lea     rsi, [invalid_library_v2]
        call    process
        cmp     rax, -1
        jne     failure
        call    open_library_v2
        mov     r12, rax
        mov     edi, PROCESS_LIBRARY_RESOLVE_NAME
        mov     rsi, r12
        lea     rdx, [library_missing_name]
        call    process
        cmp     rax, -3
        jne     failure
        call    library_increment_address
        mov     r13, rax
        call    r13
        cmp     eax, 20
        jne     failure
        call    r13
        cmp     eax, 21
        jne     failure

        call    library_state_address
        mov     r15, rax
        cmp     qword [r15], 0
        jne     failure
        mov     qword [r15], 42
        lea     rdi, [sample_library_v2]
        xor     esi, esi
        mov     eax, 4
        syscall
        test    rax, rax
        js      failure
        mov     ebx, eax
        mov     edi, ebx
        mov     rsi, r13
        mov     edx, 1
        mov     eax, 5
        syscall
        cmp     rax, -11                ; RX code cannot be a read destination
        jne     failure
        mov     edi, ebx
        mov     rsi, r15
        mov     edx, 1
        mov     eax, 5
        syscall
        cmp     rax, 1                  ; BSS is writable through the normal ABI
        jne     failure
        cmp     byte [r15], 'K'
        jne     failure
        mov     edi, ebx
        mov     eax, 6
        syscall
        test    rax, rax
        jnz     failure
        mov     qword [r15], 42

        ; A second handle selects a different slot and reapplies relocations.
        mov     rbx, r12
        call    open_library_v2
        mov     r12, rax
        call    library_increment_address
        cmp     rax, r13
        je      failure
        call    rax
        cmp     eax, 20
        jne     failure
        call    library_state_address
        cmp     qword [rax], 0
        jne     failure
        cmp     qword [r15], 42
        jne     failure
        mov     edi, PROCESS_LIBRARY_CLOSE
        mov     rsi, rbx
        call    process
        test    rax, rax
        jnz     failure
        mov     edi, PROCESS_LIBRARY_RESOLVE_NAME
        mov     rsi, rbx
        lea     rdx, [library_increment_name]
        call    process
        cmp     rax, -3
        jne     failure
        call    open_library_v2
        mov     r12, rax
        call    library_state_address
        cmp     rax, r15                ; reclaimed VA with freshly zeroed data
        jne     failure
        cmp     qword [rax], 0
        jne     failure
        mov     qword [r15], 73
        lea     rdx, [library_nx_arg]
        call    spawn_probe
        mov     rbx, rax
        call    wait_child
        cmp     rdx, -9
        jne     failure
        cmp     qword [r15], 73
        jne     failure
        ret

open_library_v2:
        mov     edi, PROCESS_LIBRARY_OPEN
        lea     rsi, [sample_library_v2]
        call    process
        test    rax, rax
        jle     failure
        ret

library_increment_address:
        mov     edi, PROCESS_LIBRARY_RESOLVE_NAME
        mov     rsi, r12
        lea     rdx, [library_increment_name]
        call    process
        test    rax, rax
        jle     failure
        ret

library_state_address:
        mov     edi, PROCESS_LIBRARY_RESOLVE
        mov     rsi, r12
        mov     edx, 1
        call    process
        test    rax, rax
        jle     failure
        call    rax
        ret

library_nx_fault:
        call    open_library_v2
        mov     r12, rax
        call    library_state_address
        cmp     qword [rax], 0
        jne     child_error
        mov     byte [rax], 0xc3       ; controlled RET must not execute from BSS
        call    rax
        jmp     child_error

sample_library_v2   db '/PROGRAMS/SAMPLE2.K64', 0
oversize_library_v2 db '/PROGRAMS/OVERLIB.K64', 0
invalid_library_v2  db '/PROGRAMS/BADLIB.K64', 0
library_missing_name db 'incremen', 0
library_increment_name db 'increment', 0
library_nx_arg db 'j', 0

; The monitor reads both processes' page tables while they wait on a gate.
; Open the same images in opposite order, so their slot addresses differ.
library_sharing_probe:
        mov     r14b, 'M'
        mov     edx, PROCESS_SHARED_CREATE
        call    library_sharing_gate
        lea     rdx, [library_sharing_arg]
        call    spawn_probe
        mov     rbx, rax
        call    library_legacy_echo
        push    rax
        call    library_v2_views
        pop     r12
        mov     qword [r13], 42
        mov     r15d, 0x4c494201
        call    library_sharing_wait
.await_child:
        pause
        cmp     byte [rbp], 2
        jne     .await_child
        call    wait_child
        test    rdx, rdx
        jnz     failure
        mov     edi, 5
        call    r12                    ; child dropped its mapping first
        cmp     eax, 42
        jne     failure
        cmp     qword [r13], 42
        jne     failure
        call    r14
        cmp     eax, 20
        jne     failure
        mov     edi, 5
        lea     rsi, [marker_pass]
        lea     rdx, [message]
        mov     r10d, 4
        call    mutate_ok
        xor     edi, edi
        jmp     exit

library_sharing_child:
        mov     r14b, 'J'
        xor     edx, edx
        call    library_sharing_gate
        call    library_v2_views
        call    library_legacy_echo
        mov     r12, rax
        mov     rbx, rdx
        mov     r15d, 0x4c494202
        call    library_sharing_wait
        cmp     qword [r13], 0
        jne     failure
        mov     edi, PROCESS_LIBRARY_CLOSE
        mov     rsi, rbx
        call    process
        test    rax, rax
        jnz     failure
        mov     byte [rbp], 2
        xor     edi, edi
        jmp     exit

library_sharing_gate:
        mov     edi, PROCESS_SHARED_OPEN
        mov     esi, 0x4c494203
        call    process
        test    rax, rax
        jle     failure
        mov     rbp, rax
        ret

library_sharing_wait:
        mov     ecx, 65536
.spin:
        pause
        cmp     byte [rbp], 0
        jne     .ready
        loop    .spin
        mov     eax, 2
        syscall
        cmp     al, ' '
        jne     library_sharing_wait
        ; The child may already have signaled completion on the other CPU.
        xor     eax, eax
        mov     edx, 1
        lock cmpxchg byte [rbp], dl
.ready:
        ret

library_legacy_echo:
        call    open_sample_library
        push    rax
        mov     rsi, rax
        mov     edi, PROCESS_LIBRARY_RESOLVE
        xor     edx, edx
        call    process
        pop     rdx
        test    rax, rax
        jle     failure
        ret

library_v2_views:
        call    open_library_v2
        mov     r12, rax
        call    library_increment_address
        mov     r14, rax
        call    library_state_address
        mov     r13, rax
        ret

library_sharing_arg db 'G', 0

check_library_link:
        mov     r14b, 'K'
        mov     edi, PROCESS_LIBRARY_OPEN
        lea     rsi, [link_cycle]
        call    process
        cmp     rax, -1
        jne     failure
        mov     edi, PROCESS_LIBRARY_OPEN
        lea     rsi, [link_missing]
        call    process
        cmp     rax, -3
        jne     failure
        call    open_link_fixture      ; diamond graph uses four slots
        mov     r12, rax
        ; Fill the other four. A leaked slot from either failed load
        ; must prevent at least one of these independent opens.
        repeat 4
                call    open_sample_library
                push    rax
        end repeat
        mov     edi, PROCESS_LIBRARY_OPEN
        lea     rsi, [sample_library]
        call    process
        cmp     rax, -2
        jne     failure
        repeat 4
                pop     rsi
                mov     edi, PROCESS_LIBRARY_CLOSE
                call    process
                test    rax, rax
                jnz     failure
        end repeat
        mov     edi, PROCESS_LIBRARY_RESOLVE_NAME
        mov     rsi, r12
        lea     rdx, [link_export_name]
        call    process
        test    rax, rax
        jle     failure
        mov     r13, rax
        call    r13
        cmp     eax, 41                ; both branches use the same dependency
        jne     failure
        call    r13
        cmp     eax, 45
        jne     failure
        mov     edi, PROCESS_LIBRARY_CLOSE
        mov     rsi, r12
        call    process
        test    rax, rax
        jnz     failure
        call    open_link_fixture
        cmp     rax, r12
        je      failure
        mov     r12, rax
        mov     edi, PROCESS_LIBRARY_RESOLVE
        mov     rsi, r12
        xor     edx, edx
        call    process
        test    rax, rax
        jle     failure
        call    rax
        cmp     eax, 41                ; new graph has fresh dependency state
        jne     failure
        mov     edi, PROCESS_LIBRARY_CLOSE
        mov     rsi, r12
        call    process
        test    rax, rax
        jnz     failure
        ret

open_link_fixture:
        mov     edi, PROCESS_LIBRARY_OPEN
        lea     rsi, [link_root]
        call    process
        test    rax, rax
        jle     failure
        ret

link_root db '/PROGRAMS/LIBROOT.K64', 0
link_missing db '/PROGRAMS/LIBMISS.K64', 0
link_cycle db '/PROGRAMS/LIBCYCLE.K64', 0
link_export_name db 'combined', 0

check_executable_link:
        mov     r14b, '!'
        mov     edi, PROCESS_SPAWN_CHECKED
        lea     rsi, [exec_link_missing]
        xor     edx, edx
        call    process
        cmp     rax, -3
        jne     failure
        mov     edi, PROCESS_SPAWN_CHECKED
        lea     rsi, [exec_link_invalid]
        xor     edx, edx
        call    process
        cmp     rax, -1
        jne     failure
        call    run_importing_program
        call    run_importing_program   ; fresh dependency BSS on each launch
        ret

run_importing_program:
        mov     edi, PROCESS_SPAWN_CHECKED
        lea     rsi, [exec_link_program]
        xor     edx, edx
        call    process
        test    rax, rax
        jle     failure
        mov     rbx, rax
        call    wait_child
        cmp     rdx, 42
        jne     failure
        ret

exec_link_program db '/PROGRAMS/EXEIMP.BIN', 0
exec_link_missing db '/PROGRAMS/EXEMISS.BIN', 0
exec_link_invalid db '/PROGRAMS/EXEBAD.BIN', 0

check_unicode_library:
        mov     r14b, ':'
        mov     edi, PROCESS_LIBRARY_OPEN
        lea     rsi, [unicode_library_path]
        call    process
        test    rax, rax
        jle     failure
        mov     r12, rax
        lea     rdx, [unicode_count_codepoints]
        call    resolve_unicode_symbol
        lea     rdi, [unicode_text]
        call    rax
        cmp     eax, 5
        jne     failure
        lea     rdx, [unicode_count_graphemes]
        call    resolve_unicode_symbol
        lea     rdi, [unicode_text]
        call    rax
        cmp     eax, 2
        jne     failure
        lea     rdx, [unicode_valid_char]
        call    resolve_unicode_symbol
        mov     r13, rax
        lea     rdi, [unicode_text + 2]  ; U+0301 takes two bytes
        mov     esi, 2
        call    r13
        cmp     eax, 2
        jne     failure
        lea     rdi, [unicode_text + 2]
        mov     esi, 1
        call    r13
        test    eax, eax
        jnz     failure
        lea     rdi, [unicode_invalid]
        mov     esi, 3
        call    r13                     ; UTF-8 encoding of a surrogate
        test    eax, eax
        jnz     failure
        lea     rdx, [unicode_validate_span]
        call    resolve_unicode_symbol
        mov     r13, rax
        lea     rdi, [unicode_text]
        mov     esi, unicode_text_end - unicode_text - 1
        call    r13
        test    eax, eax
        jnz     failure
        lea     rdi, [unicode_text]
        mov     esi, unicode_text_end - unicode_text
        call    r13                     ; NUL lies inside this span
        cmp     eax, -1
        jne     failure
        mov     edi, PROCESS_LIBRARY_CLOSE
        mov     rsi, r12
        call    process
        test    rax, rax
        jnz     failure
        ret

resolve_unicode_symbol:
        mov     edi, PROCESS_LIBRARY_RESOLVE_NAME
        mov     rsi, r12
        call    process
        test    rax, rax
        jle     failure
        ret

unicode_library_path   db '/LIB/UNICODE.K64', 0
unicode_count_codepoints db 'utf8.count_codepoints', 0
unicode_count_graphemes  db 'utf8.count_graphemes', 0
unicode_valid_char       db 'utf8.is_valid_char', 0
unicode_validate_span    db 'utf8.validate', 0
unicode_text db 'AB', 0xcc, 0x81, 0xe2, 0x80, 0x8d, 0xf0, 0x9f, 0x98, 0x80, 0
unicode_text_end:
unicode_invalid db 0xed, 0xa0, 0x80

; An anonymous module must not retain a writable alias of its code.
check_memory_library:
        mov     r14b, 'm'
        mov     edi, PROCESS_LIBRARY_OPEN_MEMORY
        xor     esi, esi
        mov     edx, .end_image - .image
        call    process
        cmp     rax, -11
        jne     failure
        mov     edi, PROCESS_LIBRARY_OPEN_MEMORY
        lea     rsi, [.image]
        mov     edx, LIBRARY_MAX_BYTES + 1
        call    process
        cmp     rax, -1
        jne     failure
        ; Repeated failed transactions must not exhaust the module slots.
        mov     ebx, 16
.retry:
        mov     edi, PROCESS_LIBRARY_OPEN_MEMORY
        lea     rsi, [.image]
        mov     edx, .end_image - .image - 1
        call    process
        cmp     rax, -1
        jne     failure
        dec     ebx
        jnz     .retry
        lea     rsi, [.image]
        lea     rdi, [clipboard_data]
        mov     ecx, .end_image - .image
        cld
        rep     movsb
        mov     edi, PROCESS_LIBRARY_OPEN_MEMORY
        lea     rsi, [clipboard_data]
        mov     edx, .end_image - .image
        call    process
        test    rax, rax
        jle     failure
        mov     r12, rax
        lea     rdi, [clipboard_data]
        mov     ecx, .end_image - .image
        xor     eax, eax
        rep     stosb
        mov     edi, PROCESS_LIBRARY_RESOLVE_NAME
        mov     rsi, r12
        lea     rdx, [.name]
        call    process
        test    rax, rax
        jle     failure
        call    rax
        cmp     eax, 2026
        jne     failure
        mov     edi, PROCESS_LIBRARY_CLOSE
        mov     rsi, r12
        call    process
        test    rax, rax
        jnz     failure
        ret
.image:
        dq LIBRARY_V3_MAGIC
        dd .end_image - .image, 1, 4096, 4096, 0, .code - .image
        dd 0, 0
        dd .code - .image, .name - .image
.name   db 'answer', 0
.code:
        mov     eax, 2026
        ret
        times 4096 - ($ - .image) db 0
.end_image:
