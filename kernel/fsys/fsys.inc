;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2026. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; FS-v1 M3 (task 133): the file syscall adapter and the fsprobe leg.
;;
;; Six handlers registered through cpu_syscall_set_handler on numbers
;; 4..9. Each takes RCX = the 184 byte SYSCALL frame under the MS x64
;; ABI, pulls the Linux-style arguments out of the saved RDI/RSI/RDX,
;; adapts the frozen M2 EAX-status/RDX-result fs API onto the single
;; RAX return and maps every FS_E* status onto the K64 errno set.
;;
;; User pointer safety, the 32-bit file_system_is_operation_safe idea
;; rebuilt for long mode: every user buffer is validated over its full
;; range inside the frozen user VA domain, every covered page must be
;; a present 4 KiB user leaf (plus RW for write targets), and the fs
;; core never sees a user pointer at all: paths, stat output and read
;; payloads travel through the module bounce page, copied to and from
;; the user pages through the identity map after validation.
;;
;; The module calls fs_open/fs_read/fs_seek/fs_close/fs_stat/fs_readdir,
;; mm_vmm_resolve/vmm_map_user_page/pmm_alloc_page, the cpu syscall
;; registration and console seams and nothing else. It never panics,
;; never executes STI and never changes the fs/blk internals.
;;

; ------------------------------------------------------------------
; map a negative FS_E* status in EAX onto the frozen K64 errno set
; in
; eax = the fs status, negative
; out
; eax = the K64 code; anything outside the table is EIO
; ------------------------------------------------------------------

fsys_map_error:
        neg     eax
        cmp     eax, fsys_errmap_end - fsys_errmap - 1
        ja      .eio
        lea     rcx, [fsys_errmap]
        movsx   eax, byte [rcx + rax]
        ret
.eio:
        mov     eax, FSYS_EIO
        ret

; ------------------------------------------------------------------
; validate a user buffer over its full range
; in
; rcx = user VA, rdx = byte length, r8d = 1 when the buffer is written
; out
; eax = 0, or FSYS_EFAULT when any byte leaves the frozen domain, the
;       length overflows, or a covered page is not a present 4 KiB
;       user leaf (writable when r8d = 1)
; a zero length is an empty range and passes without touching a page
; ------------------------------------------------------------------

fsys_check_range:
        fsys_enter
        test    rdx, rdx
        jz      .ok
        js      .fault
        mov     r12, rcx                ; page cursor
        mov     r13, rcx
        add     r13, rdx                ; exclusive end
        jc      .fault
        mov     r14d, r8d               ; write target flag
        mov     rax, FSYS_USER_VA_BASE
        cmp     r12, rax
        jb      .fault
        mov     rax, FSYS_USER_VA_LIMIT
if defined K64_RUNTIME
        mm_native_range_limit r12
end if
        cmp     r13, rax
        ja      .fault
.loop:
        cmp     r12, r13
        jae     .ok
        mov     rcx, r12
        mov     rdx, fsys_resolve_rec
if defined K64_RUNTIME
        call    app_block_resolve
else
        call    mm_vmm_resolve
end if
        test    eax, eax
        jnz     .fault
        cmp     qword [fsys_resolve_rec + 8], 0x1000
        jne     .fault                  ; only 4 KiB leaves in the domain
        cmp     qword [fsys_resolve_rec + 24], 1
        jne     .fault                  ; effective US over the whole path
        test    r14d, r14d
        jz      .next
        cmp     qword [fsys_resolve_rec + 16], 1
        jne     .fault                  ; effective RW for write targets
.next:
        mov     rax, r12
        and     rax, -0x1000
        add     rax, 0x1000
        mov     r12, rax
        jmp     .loop
.ok:
        xor     eax, eax
        jmp     .out
.fault:
        mov     eax, FSYS_EFAULT
.out:
        fsys_leave
        ret

; ------------------------------------------------------------------
; copy a NUL-terminated user path into the kernel bounce path buffer
; in
; rcx = user path VA
; out
; eax = 0, FSYS_EFAULT (unmapped/supervisor page on the way) or
;       FSYS_EINVAL (no NUL inside the frozen FS_PATH_MAX budget)
; The native reader resolves each frame once and transcodes tagged paths.
; The standalone probe retains its fixed byte-oriented ABI.
; ------------------------------------------------------------------

if defined K64_RUNTIME
include 'path-encoding.inc'
else
fsys_copy_path:
        fsys_enter
        mov     r12, rcx                ; user cursor
        mov     r13, fsys_path_buf
        xor     r14d, r14d              ; bytes copied
.loop:
        cmp     r14d, FS_PATH_MAX
        jae     .einval
        mov     rcx, r12
        mov     rdx, fsys_resolve_rec
        call    mm_vmm_resolve
        test    eax, eax
        jnz     .fault
        cmp     qword [fsys_resolve_rec + 8], 0x1000
        jne     .fault
        cmp     qword [fsys_resolve_rec + 24], 1
        jne     .fault
        ; rec+48 already carries the page offset: the full identity
        ; address of this exact user byte, never add the offset twice
        mov     rax, [fsys_resolve_rec + 48]
        mov     al, [rax]               ; identity read of the user byte
        mov     [r13], al
        inc     r13
        inc     r12
        inc     r14d
        test    al, al
        jnz     .loop
        xor     eax, eax
        jmp     .out
.einval:
        mov     eax, FSYS_EINVAL
        jmp     .out
.fault:
        mov     eax, FSYS_EFAULT
.out:
        fsys_leave
        ret

end if

; ------------------------------------------------------------------
; copy kernel bytes into a validated user buffer, page by page
; in
; rcx = user destination VA, rdx = kernel source VA, r8 = byte count
; out
; eax = 0 or FSYS_EFAULT; the caller validated the range first, a
;       fault here means the tables changed under us and is refused
; Runtime copies resolve each physical frame to its supervisor alias.
; The standalone probe uses the low identity map.
; ------------------------------------------------------------------

fsys_copy_to_user:
        fsys_enter
        cld
        mov     r12, rcx                ; destination cursor
        mov     r13, rdx                ; source cursor
        mov     r14, r8                 ; bytes left
.loop:
        test    r14, r14
        jz      .ok
        mov     rcx, r12
        mov     rdx, fsys_resolve_rec
if defined K64_RUNTIME
        call    app_block_resolve
else
        call    mm_vmm_resolve
end if
        test    eax, eax
        jnz     .fault
        cmp     qword [fsys_resolve_rec + 8], 0x1000
        jne     .fault
        cmp     qword [fsys_resolve_rec + 24], 1
        jne     .fault
        cmp     qword [fsys_resolve_rec + 16], 1
        jne     .fault
        mov     rdi, r12
        and     edi, 0xFFF              ; offset inside the page
        mov     rbx, 0x1000
        sub     rbx, rdi                ; room left in the page
        ; rec+48 already carries the page offset: the full identity
        ; address of the destination byte, never add the offset twice
        mov     rdi, [fsys_resolve_rec + 48]
        cmp     rbx, r14
        cmova   rbx, r14                ; chunk = min(room, left)
        mov     rsi, r13
        mov     rcx, rbx
        rep     movsb
        add     r12, rbx
        add     r13, rbx
        sub     r14, rbx
        jmp     .loop
.ok:
        xor     eax, eax
        jmp     .out
.fault:
        mov     eax, FSYS_EFAULT
.out:
        fsys_leave
        ret

; ------------------------------------------------------------------
; syscall 4, OPEN: rdi = path VA, esi = path encoding flags, read-only
; rax = fd 0..7 or -errno
; ------------------------------------------------------------------

fsys_h_open:
        fsys_enter
        mov     r12, rcx                ; the SYSCALL frame
        mov     esi, [r12 + CPU_FRAME_RSI]
        mov     rcx, [r12 + CPU_FRAME_RDI]
if defined K64_RUNTIME
        test    esi,0xffffffff xor (3 shl OPEN_PATH_SHIFT)
        jnz     .enotsup                ; write modes remain unsupported
        mov     edx,esi
        shr     edx,OPEN_PATH_SHIFT
        call    fsys_expand_input
else
        test    esi, esi
        jnz     .enotsup
        call    fsys_copy_path
end if
        test    eax, eax
        jnz     .out
        mov     rcx, fsys_path_buf
        xor     edx, edx
        call    fs_open
        test    eax, eax
        jnz     .fs_error
        mov     eax, edx                ; the fd slot
        jmp     .out
.fs_error:
        call    fsys_map_error
        jmp     .out
.enotsup:
        mov     eax, FSYS_ENOTSUP
.out:
        movsxd  rax, eax
        fsys_leave
        ret

; ------------------------------------------------------------------
; syscall 5, READ: rdi = fd, rsi = buffer VA, rdx = length
; rax = bytes read (0 = EOF) or -errno; the payload lands in the
; bounce page first and is copied out in <= 4 KiB chunks.
; POSIX partial read (task 138 S2): once N > 0 bytes were delivered,
; a later EIO/EFAULT returns N, never -errno; only a failure before
; the first delivered byte returns the negative errno. The return is
; full 64 bit wide (task 138 S1), movsxd serves the error path only.
; ------------------------------------------------------------------

fsys_h_read:
        fsys_enter
        mov     r15, [rcx + CPU_FRAME_RDI]      ; fd
        mov     r13, [rcx + CPU_FRAME_RSI]      ; buffer cursor
        mov     r14, [rcx + CPU_FRAME_RDX]      ; bytes left
        cmp     r15, FS_MAX_FDS
        jae     .einval
        test    r14, r14
        js      .einval
        mov     rcx, r13
        mov     rdx, r14
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .out
if defined K64_RUNTIME
        xor     ebp,ebp                 ; a regular descriptor in R15D
        ; READ_AT joins with RBP = stack descriptor and R15 = syscall
        ; frame. R13/R14 always carry the validated cursor and length.
.from_path:
end if
        xor     r12d, r12d              ; total bytes read
.loop:
        test    r14, r14
        jz      .done
        mov     rbx, r14
        cmp     rbx, FSYS_BOUNCE_SIZE
        jbe     .chunk
        mov     ebx, FSYS_BOUNCE_SIZE
.chunk:
        mov     ecx, r15d
        mov     rdx, fsys_bounce
        mov     r8, rbx
if defined K64_RUNTIME
        test    rbp,rbp
        jz      .public
        mov     rcx,rbp
        call    fs_read_private
        test    eax,eax
        jnz     fsys_h_mutate.read_count
        jmp     .copy
.public:
end if
        call    fs_read
        test    eax, eax
        jnz     .fs_error
.copy:
        mov     rbx, rdx                ; n, the clamped byte count
        mov     rcx, r13
        mov     rdx, fsys_bounce
        mov     r8, rbx
        call    fsys_copy_to_user
        test    eax, eax
        jnz     .copy_error
        add     r12, rbx                ; delivered bytes only (S2)
        add     r13, rbx
        sub     r14, rbx
        ; a short read against the requested chunk means EOF
        mov     rax, r14
        add     rax, rbx                ; bytes left before this read
        cmp     rax, FSYS_BOUNCE_SIZE
        jbe     .small
        mov     eax, FSYS_BOUNCE_SIZE
.small:
        cmp     rbx, rax
        jb      .done
        jmp     .loop
.done:
if defined K64_RUNTIME
        test    rbp,rbp
        jz      .regular
        xor     eax,eax
        test    r14,r14
        jz      fsys_h_mutate.read_count
        mov     eax,READ_AT_EOF
        jmp     fsys_h_mutate.read_count
.regular:
end if
        mov     rax, r12                ; full width byte count (S1)
        fsys_leave
        ret
.fs_error:
        test    r12, r12                ; POSIX partial read (S2)
        jnz     .done
        call    fsys_map_error
        jmp     .out
.copy_error:
if defined K64_RUNTIME
        test    rbp,rbp
        jnz     fsys_h_mutate.read_count
end if
        test    r12, r12                ; delivered bytes win (S2)
        jnz     .done
        mov     eax, FSYS_EFAULT
        jmp     .out
.einval:
        mov     eax, FSYS_EINVAL
.out:
        movsxd  rax, eax                ; error path sign extension only
        fsys_leave
        ret

; ------------------------------------------------------------------
; syscall 6, CLOSE: rdi = fd, rax = 0 or -errno
; ------------------------------------------------------------------

fsys_h_close:
        fsys_enter
        mov     rcx, [rcx + CPU_FRAME_RDI]
        cmp     rcx, FS_MAX_FDS
        jae     .einval
        call    fs_close
        test    eax, eax
        jnz     .fs_error
        xor     eax, eax
        jmp     .out
.fs_error:
        call    fsys_map_error
        jmp     .out
.einval:
        mov     eax, FSYS_EINVAL
.out:
        movsxd  rax, eax
        fsys_leave
        ret

; ------------------------------------------------------------------
; syscall 7, SEEK: rdi = fd, rsi = signed offset, edx = whence 0/1/2
; rax = the new absolute offset, full 64 bit wide (task 138 W1), or
; -errno; fs_seek itself already accepts and returns the full i64
; ------------------------------------------------------------------

fsys_h_seek:
        fsys_enter
        mov     r12, rcx
        mov     rcx, [r12 + CPU_FRAME_RDI]
        cmp     rcx, FS_MAX_FDS
        jae     .einval
        mov     rdx, [r12 + CPU_FRAME_RSI]
        mov     r8d, [r12 + CPU_FRAME_RDX]
        cmp     r8d, FS_SEEK_END
        ja      .einval
        call    fs_seek
        test    eax, eax
        jnz     .fs_error
        mov     rax, rdx                ; full 64 bit offset (W1)
        fsys_leave
        ret
.fs_error:
        call    fsys_map_error
        jmp     .out
.einval:
        mov     eax, FSYS_EINVAL
.out:
        movsxd  rax, eax
        fsys_leave
        ret

; ------------------------------------------------------------------
; syscall 8, STAT: rdi = path VA, rsi = 64 byte output buffer
; rax = 0 or -errno; the record is built in the bounce area and
; copied out only on success
; ------------------------------------------------------------------

fsys_h_stat:
        fsys_enter
        mov     r12, rcx
        mov     r13, [r12 + CPU_FRAME_RSI]      ; output buffer
        mov     r14, [r12 + CPU_FRAME_RDI]      ; path
if defined K64_RUNTIME
        xor     r15d,r15d                        ; default tag handling
.validate:
end if
        mov     rcx, r13
        mov     edx, FS_STAT_SIZE
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .out
        mov     rcx,r14
if defined K64_RUNTIME
        mov     edx,r15d
        call    fsys_expand_input
else
        call    fsys_copy_path
end if
        test    eax, eax
        jnz     .out
        mov     rcx, fsys_path_buf
        mov     rdx, fsys_stat_buf
        call    fs_stat
        test    eax, eax
        jnz     .fs_error
        mov     rcx, r13
        mov     rdx, fsys_stat_buf
        mov     r8d, FS_STAT_SIZE
        call    fsys_copy_to_user
        jmp     .out
.fs_error:
        call    fsys_map_error
.out:
        movsxd  rax, eax
        fsys_leave
        ret

; ------------------------------------------------------------------
; syscall 9, READDIR: rdi = directory fd, rsi = buffer, rdx = length
; rax = bytes written (a multiple of the frozen 32 byte entry) or
; -errno; chunks are whole entries, at most one bounce page.
; POSIX partial read semantics and the full 64 bit return follow the
; READ handler (task 138 S1/S2).
; ------------------------------------------------------------------

if defined K64_RUNTIME
fsys_h_readdir_utf8:
        fsys_enter
        mov     r15, [rcx + CPU_FRAME_RSI]
        mov     r13, [rcx + CPU_FRAME_RDX]
        mov     r14, [rcx + CPU_FRAME_R10]
        mov     ebp, UTF8_DIRENT_SIZE
        cmp     qword [rcx + CPU_FRAME_RDI], SYSTEM_READDIR_UTF8_LONG
        jne     fsys_h_readdir.check
        mov     ebp, UTF8_DIRENT_LONG_SIZE
        jmp     fsys_h_readdir.check
end if
fsys_h_readdir:
        fsys_enter
        mov     r15, [rcx + CPU_FRAME_RDI]      ; fd
        mov     r13, [rcx + CPU_FRAME_RSI]      ; buffer cursor
        mov     r14, [rcx + CPU_FRAME_RDX]      ; bytes left
if defined K64_RUNTIME
        mov     ebp, FS_DIRENT_SIZE
.check:
        mov     esi, ebp
        neg     rsi                    ; mask for whole records
end if
        cmp     r15, FS_MAX_FDS
        jae     .einval
        test    r14, r14
        js      .einval
if defined K64_RUNTIME
        cmp     r14, rbp
else
        cmp     r14, FS_DIRENT_SIZE
end if
        jb      .einval
        mov     rcx, r13
        mov     rdx, r14
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .out
        xor     r12d, r12d              ; total bytes written
.loop:
        test    r14, r14
        jz      .done
        mov     rbx, r14
        cmp     rbx, FSYS_BOUNCE_SIZE
        jbe     .cap
        mov     ebx, FSYS_BOUNCE_SIZE
.cap:
if defined K64_RUNTIME
        and     rbx, rsi
else
        and     rbx, -FS_DIRENT_SIZE
end if
        jz      .done
        mov     ecx, r15d
        mov     rdx, fsys_bounce
        mov     r8, rbx
if defined K64_RUNTIME
        cmp     ebp, UTF8_DIRENT_SIZE
        je      .utf8_records
        cmp     ebp, UTF8_DIRENT_LONG_SIZE
        jne     .short_records
        call    fs_readdir_utf8_long
        jmp     .records_ready
.utf8_records:
        call    fs_readdir_utf8
        jmp     .records_ready
.short_records:
end if
        call    fs_readdir
if defined K64_RUNTIME
.records_ready:
end if
        test    eax, eax
        jnz     .fs_error
        mov     rbx, rdx                ; n, a multiple of 32
        mov     rcx, r13
        mov     rdx, fsys_bounce
        mov     r8, rbx
        call    fsys_copy_to_user
        test    eax, eax
        jnz     .copy_error
        add     r12, rbx                ; delivered bytes only (S2)
        add     r13, rbx
        sub     r14, rbx
        ; a short emit against the requested chunk ends the directory
        mov     rax, r14
        add     rax, rbx
        cmp     rax, FSYS_BOUNCE_SIZE
        jbe     .small
        mov     eax, FSYS_BOUNCE_SIZE
.small:
if defined K64_RUNTIME
        and     rax, rsi
else
        and     rax, -FS_DIRENT_SIZE
end if
        cmp     rbx, rax
        jb      .done
        jmp     .loop
.done:
        mov     rax, r12                ; full width byte count (S1)
        fsys_leave
        ret
.fs_error:
        test    r12, r12                ; POSIX partial read (S2)
        jnz     .done
        call    fsys_map_error
        jmp     .out
.copy_error:
        test    r12, r12                ; delivered bytes win (S2)
        jnz     .done
        mov     eax, FSYS_EFAULT
        jmp     .out
.einval:
        mov     eax, FSYS_EINVAL
.out:
        movsxd  rax, eax                ; error path sign extension only
        fsys_leave
        ret

; ------------------------------------------------------------------
; syscall 0, EXIT: probe-private, registered only while the fsprobe
; leg runs. It parks the exit code and jumps back into the parked
; kernel context instead of SYSRETing, so the foundation leg continues
; on its own stack with IF = 0.
; ------------------------------------------------------------------

if defined K64_RUNTIME
include '../../user/common/volumes.inc'
include '../../user/common/file-write.inc'
include 'bdfe.inc'
include 'rename-local.inc'

; Syscall 11: RDI operation. Path operations use RSI as the path,
; RDX as the second path or data and R10 as the length. Stream operations
; 6/7/8/9 begin, append, commit and abort one staged write per process.
; Operation 10 recursively removes a directory. Operation 11 commits an open
; stream to an alternate path (RSI) on its original volume.
fsys_h_mutate:
        fsys_enter
        mov     r12, rcx
        mov     rax, [rcx + CPU_FRAME_RDI]
        btr     rax, MUTATE_CHECK_MEDIA_BIT
        setc    r11b
        mov     eax,eax                 ; dispatch by low dword only
        cmp     rax,MUTATE_READ_SYMLINK
        je      .transfer
        cmp     rax,MUTATE_STAT_PATH
        je      .media
        cmp     rax,MUTATE_RENAME_LOCAL
        je      .media
        cmp     rax,MUTATE_REWRITE_FILE
        je      .transfer
        cmp     rax,MUTATE_SET_BDFE
        je      .media
        cmp     rax,MUTATE_GET_BDFE
        je      .transfer
        cmp     rax,MUTATE_READ_FOLDER
        je      .indexed
        cmp     rax,MUTATE_READ_DEVICE_ROOT
        je      .indexed
        cmp     rax,MUTATE_READ_DIR_AT
        jb      .file_transfer
        cmp     rax,MUTATE_READ_BDFE_AT
        ja      .invalid
.indexed:
        mov     r15,[r12+CPU_FRAME_R9]
        mov     qword [r12+CPU_FRAME_R9],0
        jmp     .transfer
.file_transfer:
        cmp     rax,MUTATE_READ_AT
        je      .transfer
        cmp     rax,MUTATE_WRITE_AT
        jne     .media
.transfer:
        mov     rdx,[r12+CPU_FRAME_RDX]
        mov     [rsp+32],rdx
        mov     qword [r12+CPU_FRAME_RDX],0
.media:
        mov     rdx,[rcx+CPU_FRAME_RDI]
        shr     rdx,MUTATE_PATH_SHIFT+2 ; reject all reserved high bits
        jnz     .invalid
        test    r11b,r11b
        jz      .operation
        mov     rdx, [rcx + CPU_FRAME_R8]
        cmp     rdx, [fs_media_generation]
        jne     .io
.operation:
        cmp     rax,MUTATE_STAT_PATH
        jne     .check_bdfe
        ; Both handlers use fsys_enter. Keep SYS_STAT callers free to
        ; leave arbitrary values in the unused syscall registers.
        mov     r13,[r12+CPU_FRAME_RDX]
        mov     r14,[r12+CPU_FRAME_RSI]
        mov     r15,[r12+CPU_FRAME_RDI]
        shr     r15,MUTATE_PATH_SHIFT
        jmp     fsys_h_stat.validate
.check_bdfe:
        cmp     rax,MUTATE_GET_BDFE
        jne     .dispatch
        mov     rdx,[rsp+32]
        call    fsys_bdfe_stat
        jmp     .out
.dispatch:
        mov     ebx,eax
        cmp     ebx,MUTATE_READ_SYMLINK
        je      .path
        cmp     ebx,MUTATE_RENAME_LOCAL
        je      .path
        cmp     ebx,MUTATE_REWRITE_FILE
        je      .path
        cmp     ebx,MUTATE_SET_BDFE
        je      .path
        cmp     ebx,MUTATE_READ_AT
        jae     .read_at
        mov     rbp, [app_task_running]
        lea     rbp, [rbp + task_fs_stream]
        cmp     ebx,MUTATE_TREE_MOVE
        jae     .path
        cmp     ebx,MUTATE_TREE_STEP
        jae     .tree_resume
        cmp     ebx,MUTATE_TREE_BEGIN
        je      .path
        cmp     ebx, MUTATE_COMMIT_COPY
        jae     .copy_commit
        cmp     ebx, 7
        jb      .path
        cmp     ebx, 9
        jbe     .stream
.path:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        call    fsys_copy_mutation_path
        test    eax, eax
        jnz     .out
        lea     rcx, [fsys_path_buf]
        call    fs_path_volume
        test    eax, eax
        jnz     .out
        mov     r14d, edx
        mov     eax, edx
        call    fs_select_volume
        cmp     ebx,MUTATE_READ_SYMLINK
        je      .read_link
        cmp     ebx,MUTATE_TREE_MOVE
        jae     .write_access
        cmp     ebx,MUTATE_TREE_BEGIN
        je      .second
        cmp     ebx, 4                  ; copying may read a read-only source
        je      .second
        cmp     ebx,MUTATE_COPY_REPLACE
        je      .second
        cmp     ebx,MUTATE_MOVE_REPLACE
        je      .write_access
        cmp     ebx, MUTATE_GET_FILE_INFO
        je      .get_info
        cmp     ebx, MUTATE_SET_FILE_INFO
        je      .write_access
        cmp     ebx, MUTATE_READ_LINK
        je      .read_link
        cmp     ebx, MUTATE_SYMBOLIC_LINK
        jae     .link_access
        cmp     ebx,MUTATE_WRITE_AT
        je      .write_access
        cmp     ebx,MUTATE_RESIZE_FILE
        je      .write_access
        cmp     ebx,MUTATE_WRITE_FILE
        je      .write_access
        cmp     ebx,5                  ; create-only file write
        je      .write_access
        cmp     ebx,MUTATE_APPEND_FILE
        je      .write_access
        cmp     ebx,MUTATE_TOUCH
        je      .write_access
        cmp     ebx,1                  ; create a directory
        je      .write_access
        cmp     ebx,MUTATE_RMDIR
        je      .write_access
        cmp     ebx,2                  ; unlink an ordinary file
        je      .write_access
        cmp     ebx,10                 ; recursive removal
        je      .write_access
        cmp     ebx,3                  ; same-volume rename
        je      .write_access
        cmp     dword [fs_ext_inodes],0
        jne     .readonly
        jmp     .write_access
.link_access:
        cmp     dword [fs_ext_inodes],0
        je      .link_unsupported
.write_access:
        cmp     dword [fs_iso_blocks],0
        jne     .readonly
        cmp     byte [blk_readonly], 0
        jne     .readonly
        cmp     qword [fs_ready], 0
        je      .notready
        cmp     byte [fs_write_failed], 0
        jne     .io
        cmp     ebx,MUTATE_REWRITE_FILE
        je      .write_at
        cmp     ebx,MUTATE_SET_BDFE
        je      .set_bdfe
        cmp     ebx,MUTATE_TREE_REMOVE
        je      .tree_remove
        cmp     ebx, 3
        je      .second
        cmp     ebx,MUTATE_SYMBOLIC_LINK
        jae     .second
        cmp     ebx, 11
        je      .commit_as
        cmp     ebx, MUTATE_SET_FILE_INFO
        je      .set_info
        cmp     ebx, 6
        je      .begin
        cmp     ebx, 1
        je      .mkdir
        cmp     ebx, 2
        je      .delete
        cmp     ebx, 10
        je      .delete_tree
        cmp     ebx, MUTATE_RMDIR
        je      .rmdir
        cmp     ebx, MUTATE_TOUCH
        je      .touch
        cmp     ebx, MUTATE_RESIZE_FILE
        je      .resize
        cmp     ebx, MUTATE_WRITE_AT
        je      .write_at
        mov     r15, rcx
        mov     r13, [r12 + CPU_FRAME_R10]
        mov     rcx, [r12 + CPU_FRAME_RDX]
        mov     rdx, r13
        xor     r8d, r8d
        call    fsys_check_range
        test    eax, eax
        jnz     .out
        mov     rcx, r15
        mov     rdx, [r12 + CPU_FRAME_RDX]
        mov     r8, r13
        xor     r9d, r9d
        cmp     ebx,5
        sete    r9b
        cmp     ebx,MUTATE_APPEND_FILE
        jne     .write_file
        mov     r9d,2
.write_file:
        call    fs_write_file
        jmp     .out
.mkdir:
        call    fs_make_dir
        jmp     .out
.delete:
        call    fs_delete_path
        jmp     .out
.delete_tree:
        call    fs_delete_tree
        jmp     .out
.rmdir:
        call    fs_remove_dir
        jmp     .out
.touch:
        mov     rdx,[r12+CPU_FRAME_RDX]
        mov     eax,edx
        cmp     rax,rdx
        jne     .invalid
        call    fs_touch_path
        jmp     .out
.resize:
        mov     rdx,[r12+CPU_FRAME_RDX]
        call    fs_resize_file
        jmp     .out
.read_at:
        mov     rcx,[r12+CPU_FRAME_RSI]
        call    fsys_copy_mutation_path
        test    eax,eax
        jnz     .out
        mov     r13,[rsp+32]
        mov     r14,[r12+CPU_FRAME_R10]
        cmp     ebx,MUTATE_READ_FOLDER
        jne     .device_root
        cmp     word [fsys_path_buf],'/'
        jne     .bdfe_size
        mov     ebx,MUTATE_READ_DEVICE_ROOT
.device_root:
        cmp     ebx,MUTATE_READ_DEVICE_ROOT
        jne     .regular_dir
        cmp     word [fsys_path_buf],'/'
        jne     .invalid
        jmp     .bdfe_size
.regular_dir:
        cmp     ebx,MUTATE_READ_BDFE_AT
        jne     .native_count
.bdfe_size:
        mov     rax,r14
        shr     rax,BDFE_ENCODING_SHIFT
        cmp     eax,BDFE_UTF8
        ja      .invalid
        mov     r14d,r14d
        mov     edx,BDFE_OEM_SIZE
        cmp     eax,BDFE_CP866
        jbe     .bdfe_count
        mov     edx,BDFE_UNICODE_SIZE
.bdfe_count:
        imul    rdx,r14
        add     rdx,BDFE_HEADER_SIZE
        mov     rcx,r13
        add     r13,BDFE_HEADER_SIZE
        jmp     .read_validate
.native_count:
        test    r14,r14
        js      .invalid
        mov     rcx,r13
        mov     rdx,r14
        cmp     ebx,MUTATE_READ_DIR_AT
        jne     .read_validate
        mov     eax,r14d
        cmp     rax,r14
        jne     .invalid
        imul    rdx,UTF8_DIRENT_LONG_SIZE
.read_validate:
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .out
        ; Keep shadow space below the descriptor. It owns no public
        ; slot or heap storage, so every return path simply drops it.
        ; Remember the view separately: the BDFE packer is free to
        ; reuse the path buffer once the private descriptor is open.
        sub     rsp,FS_FD_SIZE+16
        lea     rbp,[rsp+32]
        mov     [rbp+FS_FD_SIZE],ebx
        cmp     ebx,MUTATE_READ_DEVICE_ROOT
        jne     .private
        mov     qword [rbp+FS_FD_POS],0
        jmp     .read_dir
.private:
        lea     rcx,[fsys_path_buf]
        mov     rdx,rbp
        call    fs_open_private
        test    eax,eax
        jnz     .read_return
        cmp     ebx,MUTATE_READ_FOLDER
        je      .folder
        cmp     ebx,MUTATE_READ_DIR_AT
        jae     .read_dir
        cmp     qword [rbp+FS_FD_IS_DIR],0
        jne     .read_directory
        mov     rax,[r12+CPU_FRAME_R9]
        mov     [rbp+FS_FD_POS],rax
        mov     r15,r12
        jmp     fsys_h_read.from_path
.read_count:
        mov     [r15+CPU_FRAME_RDX],r12
        jmp     .read_return
; A partition directory is virtual. A physical volume root has no
; component left after the device or volume prefix and leading slashes.
.folder:
        mov     dword [rbp+FS_FD_SIZE],MUTATE_READ_BDFE_AT
        cmp     qword [rbp+FS_FD_IS_DIR],1
        jne     .read_dir
        lea     rcx,[fsys_path_buf]
        call    fs_path_volume
        test    eax,eax
        jnz     .read_return
.folder_prefix:
        cmp     byte [rcx],0
        je      .read_dir
        cmp     byte [rcx],'/'
        jne     .subdirectory
        inc     rcx
        jmp     .folder_prefix
.subdirectory:
        mov     dword [rbp+FS_FD_SIZE],MUTATE_READ_FOLDER
; Count visible entries, never raw slots, so long names and deleted
; FAT entries do not shift indexes. Outside the requested window a short
; stride counts up to 128 entries per bounce page without exporting LFNs.
assert UTF8_DIRENT_LONG_SIZE = 1 shl 10
assert FS_DIRENT_SIZE = 1 shl 5
.read_dir:
        xor     ebx,ebx                  ; total scanned
.dir_next:
        mov     esi,FS_DIRENT_SIZE
        mov     r8d,FSYS_BOUNCE_SIZE / FS_DIRENT_SIZE
        mov     rax,r15
        sub     rax,rbx
        ja      .dir_limit               ; skip before requested index
        test    r14,r14
        jz      .dir_batch               ; count the tail
        mov     esi,UTF8_DIRENT_LONG_SIZE
        mov     r8d,FSYS_BOUNCE_SIZE / UTF8_DIRENT_LONG_SIZE
        mov     rax,r14
.dir_limit:
        cmp     r8,rax
        cmova   r8,rax
.dir_batch:
        imul    r8,rsi
        mov     r9,rsi
        mov     rcx,rbp
        lea     rdx,[fsys_bounce]
        cmp     dword [rbp+FS_FD_SIZE],MUTATE_READ_DEVICE_ROOT
        jne     .check_dots
        call    fs_device_root_next
        jmp     .batch_status
.check_dots:
        cmp     rbx,2
        jae     .disk_dir
        cmp     dword [rbp+FS_FD_SIZE],MUTATE_READ_FOLDER
        jne     .disk_dir
        ; All native enumerators skip the navigation entries. Emit one
        ; per iteration to share the normal skip/limit/encoding logic.
        mov     rdx,rsi
        cmp     esi,FS_DIRENT_SIZE
        je      .dir_skip_dot
        lea     rdi,[fsys_bounce]
        xor     eax,eax
        mov     ecx,UTF8_DIRENT_LONG_SIZE/8
        rep stosq
        mov     byte [fsys_bounce],FS_ATTR_DIRECTORY
        mov     byte [fsys_bounce+UTF8_DIRENT_NAME],'.'
        mov     byte [fsys_bounce+UTF8_DIRENT_NAME+rbx],'.'
        jmp     .batch_status
.dir_skip_dot:
        inc     rbx
        jmp     .dir_next
.disk_dir:
        call    fs_readdir_private
        test    eax,eax
        jnz     .read_return
        cmp     dword [r12+CPU_FRAME_RDI],MUTATE_READ_FOLDER
        jne     .batch_status
        cmp     qword [rbp+FS_FD_IS_DIR],FS_FD_DEVICE_DIRECTORY
        jne     .batch_status
        ; Original virtual folders carry exactly 0x10. The native
        ; descriptor keeps its extra read-only hint for other APIs.
        mov     rcx,rdx
.partition_attr:
        sub     rcx,rsi
        jb      .batch_status
        mov     byte [fsys_bounce+rcx],FS_ATTR_DIRECTORY
        jmp     .partition_attr
.batch_status:
        test    eax,eax
        jnz     .read_return
        test    rdx,rdx
        jz      .dir_end
        mov     rdi,rdx
        cmp     esi,FS_DIRENT_SIZE
        je      .dir_skip
        lea     rdx,[fsys_bounce]
        mov     r8,rdi
        cmp     dword [r12+CPU_FRAME_RDI],MUTATE_READ_DIR_AT
        je      .dir_copy
        mov     eax,[r12+CPU_FRAME_R10+4]
        call    fsys_pack_bdfe
        test    eax,eax
        jnz     .read_return
        lea     rdx,[fsys_path_buf]
.dir_copy:
        mov     rcx,r13
        lea     rsi,[r13+r8]
        call    fsys_copy_to_user
        test    eax,eax
        jnz     .read_return
        mov     r13,rsi
        shr     rdi,10
        sub     r14,rdi
        add     [r12+CPU_FRAME_RDX],rdi
        jmp     .dir_count
.dir_skip:
        shr     rdi,5
.dir_count:
        add     rbx,rdi
        jmp     .dir_next
.dir_end:
        cmp     dword [r12+CPU_FRAME_RDI],MUTATE_READ_DIR_AT
        je      .dir_total
        mov     eax,ebx
        cmp     rax,rbx
        jne     .dir_overflow
        lea     rdi,[fsys_bounce]
        mov     ecx,BDFE_HEADER_SIZE/8
        xor     eax,eax
        rep stosq
        lea     rdx,[fsys_bounce]
        mov     dword [rdx+BDFE_VERSION],1
        mov     eax,[r12+CPU_FRAME_RDX]
        mov     [rdx+BDFE_COPIED],eax
        mov     [rdx+BDFE_TOTAL],ebx
        mov     rcx,[rsp+FS_FD_SIZE+16+32]
        mov     r8d,BDFE_HEADER_SIZE
        call    fsys_copy_to_user
        test    eax,eax
        jnz     .read_return
.dir_total:
        mov     [r12+CPU_FRAME_R9],rbx
        test    r14,r14
        jz      .read_return
        mov     eax,READ_AT_EOF
        jmp     .read_return
.dir_overflow:
        mov     eax,FS_EOVERFLOW
        jmp     .read_return
.read_directory:
        mov     eax,FS_EPERM
.read_return:
        add     rsp,FS_FD_SIZE+16
        jmp     .out
.write_at:
        mov     r15,rcx
        mov     r13,[r12+CPU_FRAME_R10]
        cmp     ebx,MUTATE_REWRITE_FILE
        jne     .positioned
        mov     eax,r13d
        cmp     rax,r13
        jne     .file_overflow
        jmp     .write_buffer
.positioned:
        mov     r14,[r12+CPU_FRAME_R9]
        mov     rax,r13
        add     rax,r14
        jc      .file_overflow
        cmp     dword [fs_ext_inodes],0
        jne     .write_buffer
        cmp     dword [fs_ntfs_active],0
        jne     .write_buffer
        shr     rax,32
        jnz     .file_overflow
.write_buffer:
        mov     rcx,[rsp+32]
        mov     rdx,r13
        xor     r8d,r8d
        call    fsys_check_range
        test    eax,eax
        jnz     .out
        mov     rcx,r15
        mov     rdx,[rsp+32]
        mov     r8,r13
        cmp     ebx,MUTATE_REWRITE_FILE
        jne     .positioned_write
        call    fs_rewrite_file
        jmp     .write_result
.positioned_write:
        mov     r9,r14
        call    fs_write_at
.write_result:
        mov     [r12+CPU_FRAME_RDX],rdx
        jmp     .out
.file_overflow:
        mov     eax,FS_EOVERFLOW
        jmp     .out
.read_link:
        lea     rdx,[fsys_bounce]
        call    fs_read_link
        test    eax,eax
        jnz     .out
        mov     r13,[r12+CPU_FRAME_R10]
        test    r13,r13
        jz      .out
        lea     r14,[rdx+1]
        cmp     r14,r13
        cmova   r14,r13
        mov     byte [fsys_bounce+r14-1],0
        mov     r13,[r12+CPU_FRAME_RDX]
        cmp     ebx,MUTATE_READ_SYMLINK
        jne     .link_buffer
        mov     r13,[rsp+32]
.link_buffer:
        mov     rcx,r13
        mov     rdx,r14
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .out
        mov     rcx,r13
        lea     rdx,[fsys_bounce]
        mov     r8,r14
        call    fsys_copy_to_user
        test    eax,eax
        jnz     .out
        ; 70.12 counts the NUL even on truncation. Preserve operation
        ; 19's payload-only result for callers built against the old ABI.
        cmp     ebx,MUTATE_READ_SYMLINK
        jne     .link_payload
        mov     [r12+CPU_FRAME_RDX],r14
        jmp     .out
.link_payload:
        lea     eax,[r14-1]
        jmp     .out
.get_info:
        mov     r15,rcx
        mov     r13,[r12+CPU_FRAME_RDX]
        mov     rcx,r13
        mov     edx,FILE_INFO_SIZE
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .out
        mov     rcx,r15
        lea     rdx,[fsys_stat_buf]
        call    fs_get_file_info
        test    eax,eax
        jnz     .out
        mov     rcx,r13
        lea     rdx,[fsys_stat_buf]
        mov     r8d,FILE_INFO_SIZE
        call    fsys_copy_to_user
        jmp     .out
.set_bdfe:
        call    fsys_bdfe_set
        jmp     .out
.set_info:
        mov     r15,rcx
        mov     r13,[r12+CPU_FRAME_RDX]
        mov     rcx,r13
        mov     edx,FILE_INFO_SIZE
        xor     r8d,r8d
        call    fsys_check_range
        test    eax,eax
        jnz     .out
        mov     r8,[r12+CPU_FRAME_R10]
        cmp     r8,FILE_INFO_SET_ALL
        ja      .invalid
        mov     rcx,r15
        mov     rdx,r13
        call    fs_set_file_info
        jmp     .out
.second:
        lea     rsi, [fsys_path_buf]
        lea     rdi, [fs_mutation_path]
        sub     rcx, rsi
        lea     r15, [rdi + rcx]
        mov     ecx, FS_PATH_MAX / 8
        rep     movsq
        mov     rcx, [r12 + CPU_FRAME_RDX]
        cmp     ebx,MUTATE_RENAME_LOCAL
        je      .rename_local
        cmp     ebx,MUTATE_SYMBOLIC_LINK
        je      .symbolic_link
        call    fsys_copy_mutation_path
        test    eax, eax
        jnz     .out
        lea     rcx, [fsys_path_buf]
        call    fs_path_volume
        test    eax, eax
        jnz     .out
        cmp     ebx,MUTATE_HARD_LINK
        je      .hard_link
        mov     r8d, edx
        mov     eax, edx
        call    fs_select_volume
        cmp     dword [fs_ext_inodes],0
        je      .target_access
        cmp     ebx,3
        je      .rename_volume
        cmp     ebx,MUTATE_MOVE_REPLACE
        jne     .readonly
.rename_volume:
        cmp     r14d,r8d
        jne     .readonly
.target_access:
        cmp     dword [fs_iso_blocks],0
        jne     .readonly
        cmp     byte [blk_readonly], 0
        jne     .readonly
        cmp     qword [fs_ready], 0
        je      .notready
        cmp     byte [fs_write_failed], 0
        jne     .io
        cmp     ebx,MUTATE_TREE_BEGIN
        jb      .target_ready
        mov     eax,[fs_ntfs_active]
        or      eax,[fs_exfat_active]
        or      eax,[fs_xfs_version]
        jnz     .readonly
.target_ready:
        mov     r13d,[fs_ntfs_active]
        mov     eax, r14d
        call    fs_select_volume
        mov     rdx, rcx
        mov     rcx, r15
        cmp     ebx,MUTATE_TREE_BEGIN
        jae     .tree_begin
        cmp     ebx, 3
        je      .move
        cmp     ebx,MUTATE_MOVE_REPLACE
        je      .move
        cmp     ebx,MUTATE_COPY_REPLACE
        je      .copy_replace
        call    fs_copy_path
        jmp     .out
.tree_remove:
        mov     r8d,r14d
        xor     edx,edx
        mov     r9d,TREE_REMOVE
        jmp     .start_tree
.tree_begin:
        xor     r9d,r9d
        cmp     ebx,MUTATE_TREE_MOVE
        jne     .start_tree
        cmp     r8d,r14d
        je      .invalid
        mov     r9d,TREE_MOVE
.start_tree:
        call    fs_job_begin
        jmp     .tree_result
.tree_resume:
        mov     rcx,[app_task_running]
        cmp     byte [rcx+task_tree_live],0
        je      .invalid
        cmp     ebx,MUTATE_TREE_ABORT
        je      .tree_abort
        call    fs_job_step
.tree_result:
        cmp     eax,1
        jne     .out
        mov     rax,[fs_job_bytes]
        inc     rax
        fsys_leave
        ret
.tree_abort:
        call    fs_job_cancel
        jmp     .out
.copy_replace:
        test    r13d,r13d
        je      .copy_replace_fat
        call    fs_ntfs_copy_replace
        jmp     .out
.copy_replace_fat:
        call    fs_copy_replace
        jmp     .out
.rename_local:
        mov     rdx,r15
        call    fsys_rename_local
        jmp     .out
.symbolic_link:
        call    fsys_copy_mutation_literal
        test    eax,eax
        jnz     .out
        mov     rcx,r15
        lea     rdx,[fsys_path_buf]
        call    fs_ext_make_symlink
        jmp     .out
.hard_link:
        cmp     edx,r14d
        jne     .link_unsupported
        mov     rdx,rcx
        mov     rcx,r15
        call    fs_ext_make_hardlink
        jmp     .out
.link_unsupported:
        mov     eax,FS_ENOTSUP
        jmp     .out
.move:
        cmp     byte [fs_write_failed], 0
        jne     .io
        cmp     r14d, r8d
        jne     .move_copy
        cmp     ebx,MUTATE_MOVE_REPLACE
        jne     .rename_same
        cmp     dword [fs_ntfs_active],0
        je      .rename_same
        call    fs_ntfs_rename_replace
        jmp     .out
.rename_same:
        mov     [rsp+32],rdx
        call    fs_move_path
        cmp     ebx,MUTATE_MOVE_REPLACE
        jne     .out
        cmp     eax,FS_EEXIST
        jne     .out
        cmp     dword [fs_ext_inodes],0
        jne     .out
        mov     rcx,r15
        mov     rdx,[rsp+32]
        mov     r8d,r14d
.move_copy:
        xor     r9d,r9d
        cmp     ebx,MUTATE_MOVE_REPLACE
        jne     .move_dispatch
        mov     r9d,FS_MOVE_REPLACE_FAT
        mov     eax,FS_MOVE_REPLACE_NTFS
        test    r13d,r13d
        cmovnz  r9d,eax
.move_dispatch:
        call    fs_move_between_volumes
        jmp     .out
.begin:
        ; Detached cluster chains are FAT32-specific. Reject other writable
        ; formats before the first append, not just when preparing the entry.
        cmp     dword [fs_ntfs_active],0
        jne     .readonly
        cmp     dword [fs_xfs_version],0
        jne     .readonly
        cmp     dword [fs_exfat_active],0
        jne     .readonly
        cmp     byte [rbp + FS_STREAM_PATH], 0
        jne     .busy
        cmp     byte [rcx], 0
        je      .invalid
        mov     rax, [r12 + CPU_FRAME_RDX]
        cmp     rax, 1
        ja      .invalid
        mov     [rbp + FS_STREAM_CREATE_ONLY], eax
        mov     [rbp + FS_STREAM_VOLUME], r14b
        mov     rsi, rcx
        lea     rdi, [rbp + FS_STREAM_PATH]
.save_path:
        lodsb
        stosb
        test    al, al
        jnz     .save_path
        xor     eax, eax
        jmp     .out
.copy_commit:
        cmp     byte [rbp + FS_STREAM_PATH], 0
        je      .invalid
        cmp     dword [rbp + FS_STREAM_CREATE_ONLY], 1
        jne     .invalid
        mov     rcx,[r12 + CPU_FRAME_RSI]
        call    fsys_copy_mutation_path
        test    eax,eax
        jnz     .out
        lea     rcx,[fsys_path_buf]
        lea     rdx,[fsys_stat_buf]
        call    fs_stat
        test    eax,eax
        jnz     .out
        mov     rax,[fsys_stat_buf]
        cmp     rax,[rbp + fs_staged_size]
        jne     .invalid
        test    byte [fsys_stat_buf+8],FS_ATTR_DIRECTORY
        jnz     .invalid
        mov     eax,[fsys_stat_buf + FILE_STAT_MODIFIED]
        shl     rax,8
        mov     al,[fsys_stat_buf+8]
        cmp     rax,[r12 + CPU_FRAME_RDX]
        jne     .invalid
        ; Match fs_copy_path. Only a FAT source has a reusable short entry.
        mov     eax,[fs_iso_blocks]
        or      eax,[fs_ext_inodes]
        or      eax,[fs_ntfs_active]
        or      eax,[fs_exfat_active]
        or      eax,[fs_xfs_version]
        jnz     .plain_commit
        cmp     ebx,MUTATE_COMMIT_MOVE
        jne     .save_copy_metadata
        mov     r15d,[fs_active_volume]
        cmp     r15b,[rbp+FS_STREAM_VOLUME]
        je      .invalid
        mov     rax,[r12+CPU_FRAME_R10]
        cmp     rax,FS_MAX_FDS
        jae     .invalid
        shl     eax,6
        lea     r14,[fs_fd_table+rax]
        call    fs_stream_move_check
        test    eax,eax
        jnz     .out
.save_copy_metadata:
        lea     rsi,[fs_ent_buf]
        lea     rdi,[fs_mutation_path]
        mov     ecx,FS_ENTRY_SIZE / 8
        rep     movsq
        jmp     .stream
.plain_commit:
        cmp     ebx,MUTATE_COMMIT_MOVE
        je      .readonly
        mov     ebx,8
.stream:
        cmp     byte [rbp + FS_STREAM_PATH], 0
        je      .invalid
        movzx   eax, byte [rbp + FS_STREAM_VOLUME]
        call    fs_select_volume
        cmp     ebx, 9
        je      .abort
        cmp     dword [fs_ext_inodes],0
        jne     .readonly
        cmp     dword [fs_iso_blocks],0
        jne     .readonly
        cmp     byte [blk_readonly], 0
        jne     .readonly
        cmp     qword [fs_ready], 0
        je      .notready
        cmp     byte [fs_write_failed], 0
        jne     .io
        cmp     ebx,MUTATE_COMMIT_COPY
        jae     .commit
        cmp     ebx, 8
        je      .commit
.append:
        mov     r13, [r12 + CPU_FRAME_RSI]
        mov     r14, [r12 + CPU_FRAME_RDX]
        mov     rcx, r13
        mov     rdx, r14
        xor     r8d, r8d
        call    fsys_check_range
        test    eax, eax
        jnz     .out
        mov     rcx, rbp
        mov     rdx, r13
        mov     r8, r14
        call    fs_append_write
        test    eax, eax
        jnz     .discard
        jmp     .out
.commit_as:
        ; Publish the same staged chain under a new name after a collision.
        ; Preserve it on a prepare error; a chain belongs to exactly one volume.
        cmp     byte [rbp + FS_STREAM_PATH], 0
        je      .invalid
        cmp     [rbp + FS_STREAM_VOLUME], r14b
        jne     .invalid
        jmp     .prepare_commit
.commit:
        lea     rcx, [rbp + FS_STREAM_PATH]
.prepare_commit:
        mov     edx, [rbp + FS_STREAM_CREATE_ONLY]
        call    fs_prepare_file
        test    eax, eax
        jnz     .out
        cmp     ebx,MUTATE_COMMIT_COPY
        jb      .publish_stream
        lea     rcx,[fs_mutation_path]
        call    fs_copy_entry_metadata
.publish_stream:
        mov     rcx, rbp
        call    fs_publish_write
        test    eax, eax
        jnz     .discard
        mov     byte [rbp + FS_STREAM_PATH], 0
        cmp     ebx,MUTATE_COMMIT_MOVE
        jne     .out
        call    fs_stream_move_finish
        jmp     .out
.discard:
        mov     ebx, eax
        mov     byte [rbp + FS_STREAM_PATH], 0
        mov     rcx, rbp
        call    fs_discard_write
        mov     eax, ebx
        jmp     .out
.abort:
        mov     byte [rbp + FS_STREAM_PATH], 0
        mov     rcx, rbp
        call    fs_discard_write
        jmp     .out
.busy:
        mov     eax, FS_EBUSY
        jmp     .out
.invalid:
        mov     eax, FS_EINVAL
        jmp     .out
.notready:
        mov     eax, FS_ENOTREADY
        jmp     .out
.readonly:
        mov     eax, FS_EPERM
        jmp     .out
.io:
        mov     eax, FS_EIO
.out:
        cdqe
        fsys_leave
        ret
; The legacy query discovers optical media and returns assigned slots.
; The opt-in snapshot is side-effect free and distinguishes vacant SD/USB slots.
fsys_h_volumes:
        cmp     qword [rcx + CPU_FRAME_RDI], VOLUMES_PATH
        je      .path
        cmp     qword [rcx + CPU_FRAME_RDI], VOLUMES_SNAPSHOT
        je      .snapshot
        cmp     qword [rcx + CPU_FRAME_RDI], VOLUMES_MEDIUM
        je      .medium
        sub     rsp,40
        call    fs_optical_discover
        add     rsp,40
        mov     eax, [fs_volume_count]
        ret
.path:
        fsys_enter
        mov     rcx,[rcx+CPU_FRAME_RSI]
        call    fsys_copy_path
        test    eax,eax
        jnz     .path_result
        lea     rcx,[fsys_path_buf]
        call    fs_path_volume
        test    eax,eax
        cmovz   eax,edx
.path_result:
        cdqe
        fsys_leave
        ret
.medium:
        mov     rcx, [rcx + CPU_FRAME_RSI]
        mov     eax, [fs_volume_count]
        cmp     rcx, rax
        jae     .invalid_volume
        movzx   eax, byte [fs_volume_medium + rcx]
        ret
.invalid_volume:
        mov     rax, FS_ENOENT
        ret
.snapshot:
        mov     eax, [fs_volume_count]
        mov     r10, rcx
        xor     edx, edx
        xor     r8d, r8d
        xor     ecx, ecx
        lea     r9, [fs_volume_geometry]
.volume:
        cmp     ecx, eax
        jae     .result
        bt      dword [fs_volume_removable],ecx
        jnc     .available
        bts     edx, ecx
        cmp     qword [r9], 0
        je      .next
.available:
        bts     r8d, ecx
.next:
        inc     ecx
        add     r9, FS_VOLUME_GEOMETRY
        jmp     .volume
.result:
        mov     [r10 + CPU_FRAME_RDX], rdx
        mov     [r10 + CPU_FRAME_R8], r8
        mov     r9, [fs_media_generation]
        mov     [r10 + CPU_FRAME_R9], r9
        ret
end if

fsys_h_exit:
        mov     rax, [rcx + CPU_FRAME_RDI]
        mov     [fsys_exit_code], rax
        mov     rsp, [fsys_probe_rsp]
        jmp     qword [fsys_probe_rip]

; ------------------------------------------------------------------
; fsys_init: register the six file handlers on numbers 4..9
; out
; eax = 0, EPERM (not ring 0 / IF set), EALREADY (second init) or the
;       cpu registration status
; ------------------------------------------------------------------

fsys_init:
        fsys_enter
        mov     ax, cs
        test    al, 3
        jnz     .eperm
        pushfq
        pop     rax
        test    eax, 0x200              ; IF must stay masked
        jnz     .eperm
        cmp     qword [fsys_ready], 0
        jne     .ealready
        mov     ecx, FSYS_SYS_OPEN
        lea     rdx, [fsys_h_open]
        call    cpu_syscall_set_handler
        test    eax, eax
        jnz     .out
        mov     ecx, FSYS_SYS_READ
        lea     rdx, [fsys_h_read]
        call    cpu_syscall_set_handler
        test    eax, eax
        jnz     .out
        mov     ecx, FSYS_SYS_CLOSE
        lea     rdx, [fsys_h_close]
        call    cpu_syscall_set_handler
        test    eax, eax
        jnz     .out
        mov     ecx, FSYS_SYS_SEEK
        lea     rdx, [fsys_h_seek]
        call    cpu_syscall_set_handler
        test    eax, eax
        jnz     .out
        mov     ecx, FSYS_SYS_STAT
        lea     rdx, [fsys_h_stat]
        call    cpu_syscall_set_handler
        test    eax, eax
        jnz     .out
        mov     ecx, FSYS_SYS_READDIR
        lea     rdx, [fsys_h_readdir]
        call    cpu_syscall_set_handler
        test    eax, eax
        jnz     .out
        mov     qword [fsys_ready], 1
        xor     eax, eax
        jmp     .out
.eperm:
        mov     eax, FSYS_EPERM
        jmp     .out
.ealready:
        mov     eax, FSYS_EALREADY
.out:
        movsxd  rax, eax
        fsys_leave
        ret

; ------------------------------------------------------------------
; fsys_probe: the Ring 3 leg. Allocates the frozen nine page footprint,
; maps it into the user domain through vmm_map_user_page, asserts the
; +3 table budget, enters ring 3 at the embedded fsprobe image and
; judges the exit code plus the evidence mask after the EXIT handler
; parks the kernel context back here. Every exit path then tears the
; footprint down (task 138 W3): all nine leaves are unmapped through
; vmm_unmap_user_page, the empty table pages are reclaimed and the
; physical frames go back to pmm_free_page, so the user domain is left
; exactly as the probe found it (the APP-v1 exit path groundwork).
; out
; eax = 0 on a clean probe, ENOTREADY/ENOMEM/EIO or the mapper status
; the frozen fs/blk sector counters are snapshotted and restored, so
; the QEMU judge keeps reading the M1/M2 finals (34/58, 24/48).
; ------------------------------------------------------------------

fsys_probe:
        fsys_enter
        cmp     qword [fsys_ready], 1
        jne     .enotready
        ; snapshot the frozen counters and the table alloc/drop baseline
        mov     rax, [fs_test_reads]
        mov     [fsys_saved_fs_reads], rax
        mov     rax, [blk_test_reads]
        mov     [fsys_saved_blk_reads], rax
        mov     rax, [mm_vmm_state + MM_VMM_STATE.table_allocs]
        mov     [fsys_table_base], rax
        mov     rax, [mm_vmm_state + MM_VMM_STATE.table_drops]
        mov     [fsys_drops_base], rax
        ; nine zeroed leaf pages from the public allocator
        xor     r12d, r12d
.alloc:
        call    pmm_alloc_page
        test    eax, eax
        jnz     .enomem
        mov     [fsys_pages + r12*8], rdx
        inc     r12d
        cmp     r12d, FSYS_PROBE_PAGES
        jb      .alloc
        mov     [fsys_pages_held], r12
        ; stage the embedded image into the code pages through the
        ; identity map, one page at a time
        cld
        mov     r13, fsys_probe_image
        mov     r14d, fsys_probe_image_end - fsys_probe_image
        xor     r12d, r12d
.copy:
        test    r14d, r14d
        jz      .map_code
        mov     rdi, [fsys_pages + r12*8]
        mov     rbx, r14
        cmp     rbx, 0x1000
        jbe     .copy_chunk
        mov     ebx, 0x1000
.copy_chunk:
        mov     rsi, r13
        mov     rcx, rbx
        rep     movsb
        add     r13, rbx
        sub     r14, rbx
        inc     r12d
        jmp     .copy
.map_code:
        ; four code pages, pure US = read-only executable
        xor     r12d, r12d
.code_loop:
        mov     rcx, FSYS_USER_CODE_BASE
        mov     rax, r12
        shl     rax, 12
        add     rcx, rax
        mov     rdx, [fsys_pages + r12*8]
        mov     r8, MM_MAP_US
        call    vmm_map_user_page
        test    eax, eax
        jnz     .fail
        inc     r12d
        cmp     r12d, FSYS_CODE_PAGES
        jb      .code_loop
        ; one data page, US|RW|NX
        mov     rcx, FSYS_USER_DATA_BASE
        mov     rdx, [fsys_pages + FSYS_CODE_PAGES*8]
        mov     r8, MM_MAP_US or MM_MAP_RW or MM_MAP_NX
        call    vmm_map_user_page
        test    eax, eax
        jnz     .fail
        ; four stack pages at the domain tail, US|RW|NX
        xor     r12d, r12d
.stack_loop:
        mov     rcx, FSYS_USER_STACK_TOP - FSYS_USER_STACK_SIZE
        mov     rax, r12
        shl     rax, 12
        add     rcx, rax
        mov     rdx, [fsys_pages + (FSYS_CODE_PAGES + FSYS_DATA_PAGES)*8 + r12*8]
        mov     r8, MM_MAP_US or MM_MAP_RW or MM_MAP_NX
        call    vmm_map_user_page
        test    eax, eax
        jnz     .fail
        inc     r12d
        cmp     r12d, FSYS_STACK_PAGES
        jb      .stack_loop
        ; the frozen budget: exactly one PD and two PTs were published
        mov     rax, [mm_vmm_state + MM_VMM_STATE.table_allocs]
        sub     rax, [fsys_table_base]
        mov     [fsys_table_delta], rax
        cmp     rax, FSYS_TABLE_BUDGET
        jne     .fail_eio
        ; a private syscall stack: the SYSCALL entry builds its frame
        ; at TSS.RSP0, which must not point into the live foundation
        ; stack while the probe runs
        mov     rax, [cpu_tss_rsp0]
        mov     [fsys_saved_rsp0], rax
        mov     rcx, fsys_syscall_stack_top
        call    cpu_set_rsp0
        test    eax, eax
        jnz     .fail
        ; the probe-private EXIT on number 0; a registration failure
        ; must restore TSS.RSP0 before the teardown (task 138 S3)
        mov     ecx, FSYS_SYS_EXIT
        lea     rdx, [fsys_h_exit]
        call    cpu_syscall_set_handler
        test    eax, eax
        jnz     .fail_rsp0
        ; park the kernel context and enter ring 3, IF stays 0
        mov     [fsys_probe_rsp], rsp
        lea     rax, [.resume]
        mov     [fsys_probe_rip], rax
        push    FSYS_USER_SS
        mov     rax, FSYS_USER_STACK_TOP
        push    rax
        push    FSYS_USER_RFLAGS
        push    FSYS_USER_CS
        mov     rax, FSYS_USER_CODE_BASE
        push    rax
        iretq
.resume:
        ; ring 0 again, IF = 0, rsp restored by fsys_h_exit
        mov     ecx, FSYS_SYS_EXIT
        xor     edx, edx
        call    cpu_syscall_set_handler
        mov     rcx, [fsys_saved_rsp0]
        call    cpu_set_rsp0
        ; read the evidence page back through the identity map
        mov     r13, [fsys_pages + FSYS_CODE_PAGES*8]
        mov     rax, [r13]
        mov     [fsys_probe_mask], rax
        mov     rax, [r13 + 8]
        mov     [fsys_probe_fail], rax
        lea     r12, [fsys_probe_evidence]
        mov     r14d, FSYS_FP_EVIDENCE
        add     r13, 16
.ev:
        mov     rax, [r13]
        mov     [r12], rax
        add     r13, 8
        add     r12, 8
        dec     r14d
        jnz     .ev
        ; snapshot the whole guest data page into the bounce page while
        ; the mapping is still live: the QEMU evidence reads it back
        ; after the W3 teardown has released the user domain
        cld
        mov     rsi, [fsys_pages + FSYS_CODE_PAGES*8]
        mov     rdi, fsys_bounce
        mov     ecx, FSYS_BOUNCE_SIZE / 8
        rep     movsq
        ; restore the frozen counters before the verdict
        mov     rax, [fsys_saved_fs_reads]
        mov     [fs_test_reads], rax
        mov     rax, [fsys_saved_blk_reads]
        mov     [blk_test_reads], rax
        cmp     qword [fsys_exit_code], 0
        jne     .fail_eio
        cmp     qword [fsys_probe_mask], FSYS_FP_MASK_ALL
        jne     .fail_eio
        xor     r15d, r15d
        jmp     .teardown
.enomem:
        mov     [fsys_pages_held], r12
        mov     r15d, FSYS_ENOMEM
        jmp     .teardown
.enotready:
        mov     eax, FSYS_ENOTREADY
        jmp     .out
.fail_eio:
        mov     r15d, FSYS_EIO
        jmp     .teardown
.fail_rsp0:
        ; S3: cpu_set_rsp0 succeeded, the EXIT registration failed; put
        ; the foundation RSP0 back before the common failure teardown
        mov     r15d, eax
        mov     rcx, [fsys_saved_rsp0]
        call    cpu_set_rsp0
        mov     eax, r15d
.fail:
        test    eax, eax
        jnz     .fail_park
        mov     eax, FSYS_EIO
.fail_park:
        mov     r15d, eax
.teardown:
        ; W3: release every leaf mapping; ENOENT is tolerated so the
        ; partial allocation and partial map failure paths share the
        ; same loop
        xor     r12d, r12d
.unmap_loop:
        cmp     r12d, FSYS_PROBE_PAGES
        jae     .unmapped
        cmp     r12d, FSYS_CODE_PAGES
        jb      .code_va
        je      .data_va
        mov     rcx, FSYS_USER_STACK_TOP - FSYS_USER_STACK_SIZE
        mov     rax, r12
        sub     rax, FSYS_CODE_PAGES + FSYS_DATA_PAGES
        shl     rax, 12
        add     rcx, rax
        jmp     .unmap_call
.code_va:
        mov     rcx, FSYS_USER_CODE_BASE
        mov     rax, r12
        shl     rax, 12
        add     rcx, rax
        jmp     .unmap_call
.data_va:
        mov     rcx, FSYS_USER_DATA_BASE
.unmap_call:
        call    vmm_unmap_user_page
        test    eax, eax
        jz      .unmap_next
        cmp     eax, MM_ENOENT
        jne     .teardown_eio
.unmap_next:
        inc     r12d
        jmp     .unmap_loop
.unmapped:
        ; the net table count must be back at the snapshot baseline:
        ; every published PD/PT was reclaimed, nothing leaked
        mov     rax, [mm_vmm_state + MM_VMM_STATE.table_allocs]
        sub     rax, [mm_vmm_state + MM_VMM_STATE.table_drops]
        mov     rdx, [fsys_table_base]
        sub     rdx, [fsys_drops_base]
        cmp     rax, rdx
        jne     .teardown_eio
        mov     rax, [mm_vmm_state + MM_VMM_STATE.table_drops]
        sub     rax, [fsys_drops_base]
        mov     [fsys_table_released], rax
        ; free the physical frames actually held, zero the array
        xor     r12d, r12d
.free_loop:
        cmp     r12, [fsys_pages_held]
        jae     .freed
        mov     rcx, [fsys_pages + r12*8]
        call    pmm_free_page
        test    eax, eax
        jnz     .teardown_eio
        mov     qword [fsys_pages + r12*8], 0
        inc     r12d
        jmp     .free_loop
.freed:
        mov     qword [fsys_pages_held], 0
        mov     eax, r15d
        jmp     .out
.teardown_eio:
        mov     eax, FSYS_EIO
.out:
        movsxd  rax, eax
        fsys_leave
        ret

; ------------------------------------------------------------------
; read-only tables and the embedded user image, inside the code region
; ------------------------------------------------------------------

align 8
fsys_errmap:
        ; index = -status: OK, EINVAL, ENOMEM, ENOENT, EEXIST, EPERM,
        ; ENOTSUP, ENOTREADY, EALREADY, EIO, EOVERFLOW, EFAULT, EBUSY
        db      0, -1, -9, -3, -1, -6, -6, -9, -1, -9, -1, -11, -9
fsys_errmap_end:
if fsys_errmap_end - fsys_errmap <> 13
        err 'the error map covers exactly the frozen FS_E* table'
end if

align 8
fsys_probe_image:
        file    '../../build/user-fsprobe/fsprobe.bin'
fsys_probe_image_end:
if fsys_probe_image_end - fsys_probe_image > FSYS_USER_CODE_SIZE
        err 'the fsprobe image exceeds the frozen code domain'
end if
if fsys_probe_image_end = fsys_probe_image
        err 'the fsprobe image must not be empty'
end if
