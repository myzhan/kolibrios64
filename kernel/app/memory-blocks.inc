; Each block head stores a nonzero page count. Interior and free entries
; are zero. A first-fit scan always skips whole live blocks, so an interior
; address cannot be freed and adjacent released spans coalesce implicitly.
assert MM_NATIVE_BLOCK_PAGES > 0
include 'block-index.inc'

app_block_capacity:
        mov     rax,MM_NATIVE_BLOCK_BYTES
        jmp     app_h_process.out

; A size query never faults in data, even for a decommitted head.
app_block_size:
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     rax,MM_NATIVE_BLOCK_BASE
        sub     rcx,rax
        mov     rax,MM_NATIVE_BLOCK_BYTES
        cmp     rcx,rax
        jae     app_h_process.invalid
        test    ecx,MM_PAGE_SIZE-1
        jnz     app_h_process.invalid
        shr     rcx,MM_PAGE_SHIFT
        call    app_block_lookup
        test    eax,eax
        jz      app_h_process.missing
        shl     rax,MM_PAGE_SHIFT
        jmp     app_h_process.out

; The low bit of the allocation options selects first touch. The upper
; bits hold (alignment-1) in pages, zero for the ordinary 4 KiB case.
app_block_aligned:
        mov     rdx,[r12+CPU_FRAME_R10]
        cmp     rdx,1
        ja      app_h_process.invalid
        mov     rcx,[r12+CPU_FRAME_RDX]
        test    rcx,rcx
        jz      app_h_process.invalid
        lea     rax,[rcx-1]
        test    rax,rcx
        jnz     app_h_process.invalid
        mov     r8,MM_NATIVE_BLOCK_BYTES
        cmp     rcx,r8
        ja      app_block_resize.nomem
        shr     rax,MM_PAGE_SHIFT
        lea     edx,[rdx+rax*2]
        mov     rax,[r12+CPU_FRAME_RSI]
        test    rax,rax
        jz      app_h_process.invalid
        xor     r14d,r14d
        mov     [rsp+36],edx
        jmp     app_block_resize.size

app_block_reserve:
        mov     rax,[r12+CPU_FRAME_RSI]
        test    rax,rax
        jz      app_h_process.invalid
        xor     r14d,r14d
        mov     dword [rsp+36],1
        jmp     app_block_resize.size
app_block_alloc:
        xor     r14d,r14d
        mov     rax,[r12+CPU_FRAME_RSI]
        test    rax,rax
        jz      app_h_process.invalid
        jmp     app_block_resize.request
app_block_free:
        mov     r14,[r12+CPU_FRAME_RSI]
        test    r14,r14
        jz      app_h_process.invalid
        xor     eax,eax
        jmp     app_block_resize.request
; RCX = old base or zero, RDX = new byte size (zero releases).
; Use the same save area and exit as the syscall handler.
app_block_request:
        app_enter
        mov     r14,rcx
        mov     rax,rdx
        jmp     app_block_resize.request

app_block_resize:
        mov     r14,[r12+CPU_FRAME_RSI]
        mov     rax,[r12+CPU_FRAME_RDX]
.request:
        mov     dword [rsp+36],0
.size:
        mov     rcx,MM_NATIVE_BLOCK_BYTES
        cmp     rax,rcx
        ja      .nomem
        lea     r12,[rax+MM_PAGE_SIZE-1]
        shr     r12,MM_PAGE_SHIFT
        test    r14,r14
        jz      .find
        mov     rax,MM_NATIVE_BLOCK_BASE
        mov     r15,r14
        sub     r15,rax
        cmp     r15,rcx
        jae     app_h_process.invalid
        test    r15d,MM_PAGE_SIZE-1
        jnz     app_h_process.invalid
        shr     r15,MM_PAGE_SHIFT
        mov     ecx,r15d
        call    app_block_lookup
        mov     r13d,eax
        test    r13d,r13d
        jz      app_h_process.missing
        ; The entry stack may still be in use on a sibling CPU. Do
        ; not change even its base until the worker's lifetime ends.
        call    app_block_pinned
        jc      app_h_process.busy
        cmp     r12d,r13d
        jbe     .trim

        ; The old block ends at a known boundary. Any nonzero head in
        ; its proposed extension forces a move instead of in-place growth.
        lea     r9d,[r15+r12]
        cmp     r9d,MM_NATIVE_BLOCK_PAGES
        ja      .find
        lea     ecx,[r15+r13]
.check:
        call    app_block_lookup
        test    eax,eax
        jne     .find
        inc     ecx
        cmp     ecx,r9d
        jb      .check
        mov     ebx,r15d
        mov     rdi,r14
        mov     [rsp+32],r13d
        jmp     .map
.find:
        test    r12d,r12d
        jz      app_h_process.ok
        mov     eax,MM_NATIVE_BLOCK_PAGES
        sub     eax,[rbp+task_block_pages]
        cmp     eax,r12d
        jb      .nomem
        mov     r10d,[rsp+36]
        shr     r10d,1
        mov     r11d,r10d
        not     r11d
        xor     ecx,ecx
.candidate:
        ; Round the absolute virtual page, not the arena-relative index.
        ; ECX still visits every intervening head. A live span beginning
        ; in the alignment gap may cover the proposed allocation.
        lea     ebx,[rcx+r10+(MM_NATIVE_BLOCK_BASE shr MM_PAGE_SHIFT)]
        and     ebx,r11d
        sub     ebx,MM_NATIVE_BLOCK_BASE shr MM_PAGE_SHIFT
        lea     r9d,[rbx+r12]
        cmp     r9d,MM_NATIVE_BLOCK_PAGES
        ja      .nomem
.scan:
        call    app_block_lookup
        test    eax,eax
        jz      .hole
        add     ecx,eax
        jmp     .candidate
.hole:
        ; Missing leaves contain no heads. A live span from an earlier
        ; leaf has already been skipped in its entirety.
        test    rdx,rdx
        jnz     .step
        or      ecx,511
.step:
        inc     ecx
        cmp     ecx,r9d
        jb      .scan
        mov     rdi,MM_NATIVE_BLOCK_BASE
        mov     eax,ebx
        shl     rax,MM_PAGE_SHIFT
        add     rdi,rax
        mov     dword [rsp+32],0
.map:
        mov     ecx,ebx
        call    app_block_prepare
        test    eax,eax
        jnz     .nomem
        lea     rsi,[rsp+32]
        test    byte [rsp+36],1
        jnz     .reserve
        mov     ecx,r12d
        test    r14,r14
        jz      .dense
        cmp     rdi,r14
        je      .dense
        cmp     dword [rbp+task_block_holes],0
        je      .dense
        call    app_block_clone
        call    app_block_account
        test    rax,rax
        js      app_h_process.out
        mov     r12,rdi
        xor     ecx,ecx
        jmp     .release
.dense:
        call    app_region_grow
        call    app_block_account
        test    rax,rax
        js      app_h_process.out
        test    r14,r14
        jz      app_h_process.out
        cmp     rdi,r14
        je      app_h_process.out
        ; Both disjoint ranges are live private mappings. Sibling APs
        ; are quiescent and all destination pages have been installed.
        mov     r12,rdi
        mov     rsi,r14
        mov     ecx,r13d
        shl     rcx,MM_PAGE_SHIFT-3
        cld
        rep     movsq
        xor     ecx,ecx
        jmp     .release
.reserve:
        mov     eax,[rsi]
        cmp     eax,r12d
        jae     .reserved
        lea     ecx,[rbx+rax]
        mov     edx,r12d
        sub     edx,eax
        call    app_block_mark_span
        test    eax,eax
        jnz     .rollback
        add     [rsi],ecx
        jmp     .reserve
.reserved:
        mov     rax,rdi
        call    app_block_account
        jmp     app_h_process.out
.rollback:
        xor     ecx,ecx
        call    app_block_trim
        call    app_block_account
        jmp     .nomem
.trim:
        mov     ecx,r12d
        test    ecx,ecx
        cmovnz  r12,r14
.release:
        mov     ebx,r15d
        mov     rdi,r14
        mov     [rsp+32],r13d
        lea     rsi,[rsp+32]
        call    app_block_trim
        call    app_block_account
        test    eax,eax
        jnz     app_h_process.signed
        mov     rax,r12
        jmp     app_h_process.out
.nomem:
        mov     eax,APP_ENOMEM
        jmp     app_h_process.signed

; Publish the number actually installed, including a partial rollback.
; EBX = block head, RSI = page counter. Preserve the mapper's RAX.
app_block_account:
        push    rax
        mov     ecx,ebx
        call    app_block_lookup
        ; Rollback of a sparse mapping may already have released the
        ; last hole and with it the destination's unpublished leaf.
        test    rdx,rdx
        jz      .done
        sub     [rbp+task_block_pages],eax
        test    eax,eax
        jz      .new
        dec     dword [rdx+BLOCK_REFS]
.new:
        mov     eax,[rsi]
        mov     [rdx+r8*4],eax
        add     [rbp+task_block_pages],eax
        test    eax,eax
        jz      .reap
        inc     dword [rdx+BLOCK_REFS]
        jmp     .done
.reap:
        sub     rsp,32
        call    app_block_reap
        add     rsp,32
.done:
        pop     rax
        ret

app_block_release_all:
        app_enter
        xor     ebx,ebx
        lea     rsi,[rsp+32]
.next:
        cmp     dword [rbp+task_block_pages],0
        je      .done
        cmp     ebx,MM_NATIVE_BLOCK_PAGES
        jae     .io
        mov     ecx,ebx
        call    app_block_lookup
        test    rdx,rdx
        jnz     .present
        or      ebx,511
        jmp     .advance
.present:
        test    eax,eax
        jz      .advance
        mov     [rsi],eax
        mov     rdi,MM_NATIVE_BLOCK_BASE
        mov     eax,ebx
        shl     rax,MM_PAGE_SHIFT
        add     rdi,rax
        xor     ecx,ecx
        call    app_block_trim
        call    app_block_account
        test    eax,eax
        jnz     .out
.advance:
        inc     ebx
        jmp     .next
.done:
        xor     eax,eax
        jmp     .out
.io:
        mov     eax,APP_EIO
.out:
        app_leave
        ret

; Whole-file load into a newly mapped, private RW/NX allocation. The BSP
; keeps the process address space installed and sibling threads stopped
; throughout the read. No user-supplied destination or fd is involved.
app_block_load_file_encoded:
        mov     rdx,[r12+CPU_FRAME_RDX]
        mov     qword [r12+CPU_FRAME_RDX],0
        cmp     rdx,FILE_PATH_UTF8
        ja      app_h_process.invalid
        jmp     app_block_load_file.decode
app_block_load_file:
        ; 68.27 never consumes RDX. Keep accepting tagged and plain paths.
        mov     qword [r12+CPU_FRAME_RDX],0
        xor     edx,edx
.decode:
        mov     rcx,[r12+CPU_FRAME_RSI]
        call    fsys_expand_input
        test    eax,eax
        jnz     app_h_process.signed
        lea     rcx,[fsys_path_buf]
        lea     rdx,[app_stat_buf]
        call    fs_stat
        test    eax,eax
        jnz     app_h_process.signed
        test    byte [app_stat_buf+8],FS_ATTR_DIRECTORY
        jnz     .directory
        mov     r13,[app_stat_buf]
        lea     rcx,[fsys_path_buf]
        xor     edx,edx
        call    fs_open
        test    eax,eax
        jnz     app_h_process.signed
        mov     ebx,edx
        xor     ecx,ecx
        mov     edx,1
        test    r13,r13
        cmovnz  rdx,r13
        call    app_block_request
        mov     r14,rax
        test    rax,rax
        js      .close_error
        mov     ecx,ebx
        mov     rdx,r14
        mov     r8,r13
        call    fs_read
        mov     r15d,eax
        test    eax,eax
        jnz     .close
        cmp     rdx,r13
        je      .close
        mov     r15d,APP_EIO
.close:
        mov     ecx,ebx
        call    fs_close
        test    r15d,r15d
        cmovz   r15d,eax
        test    r15d,r15d
        jnz     .release
        cmp     r13,4
        jb      .success
        cmp     dword [r14],'KPCK'
        je      app_kpck_unpack
        jmp     .success
.release:
        mov     rcx,r14
        xor     edx,edx
        call    app_block_request
        test    rax,rax
        js      app_h_process.out
        mov     eax,r15d
        jmp     app_h_process.signed
.close_error:
        mov     ecx,ebx
        call    fs_close
        mov     rax,r14
        jmp     app_h_process.out
.directory:
        mov     eax,FS_EPERM
        jmp     app_h_process.signed
.success:
        mov     [r12+CPU_FRAME_RDX],r13
        mov     rax,r14
        jmp     app_h_process.out

include 'kpck.inc'

include 'block-reserve.inc'
