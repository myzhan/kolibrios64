; A serialized loader transaction can have up to eight recursive frames.
; Each owns a private supervisor VA slice, with room for both compressed
; input and decoded output. Each slot retains {base, used} until unmap succeeds.
APP_LIBRARY_STAGE_BASE = 0xffffc04000000000
assert APP_LIBRARY_STAGE_BASE >= APP_SURFACES_VA + APP_WINDOW_LIMIT * VIDEO_MAX_FRAME
assert APP_LIBRARY_STAGE_BASE + 2*MM_NATIVE_LIBRARY_SLOTS*LIBRARY_MAX_BYTES <= MM_WINDOW_LIMIT
assert LIBRARY_MAX_BYTES mod MM_PAGE_SIZE = 0
assert APP_LIBRARY_INLINE <= SKIN_MAX_BYTES

; RCX descriptor, R14 initialized length, R15 compact scratch.
; Return EAX status, RDX buffer. The caller frees any mapped prefix.
app_library_stage_input:
        mov     rdx,r15
        xor     eax,eax
        cmp     r14,APP_LIBRARY_INLINE
        jbe     .done
        mov     rdx,r14
        jmp     app_library_stage_append
.done:
        ret

; Append a page-rounded buffer of RDX bytes to the caller's staging area.
; The loader only dereferences the supervisor VA. Both the packed input
; and decoded output may span the high and identity-mapped frame pools.
app_library_stage_append:
        app_enter
        mov     r12,rcx
        mov     rsi,[rcx]
        add     rsi,[rcx+8]
        mov     rdi,rsi
        lea     rbx,[rsi+rdx]
.more:
        call    pmm_alloc_ram
        test    eax,eax
        jnz     .nomem
        mov     r13,rdx
        mov     rcx,rdi
        mov     r8,MM_MAP_RW or MM_MAP_NX
        call    vmm_map_page
        test    eax,eax
        jnz     .uninstalled
        add     qword [r12+8],MM_PAGE_SIZE
        add     rdi,MM_PAGE_SIZE
        cmp     rdi,rbx
        jb      .more
        mov     rdx,rsi
        xor     eax,eax
        jmp     .out
.uninstalled:
        mov     rcx,r13
        call    pmm_free_ram
.nomem:
        mov     eax,APP_ENOMEM
.out:
        app_leave
        ret

; Keep ownership if the TLB shootdown failed. Never recycle a frame
; while an AP may still have a translation for the staging address.
app_library_stage_release:
        app_enter
        mov     rbx,rcx
        xor     edi,edi
.next:
        mov     rcx,[rbx]
        sub     rcx,MM_PAGE_SIZE
        add     rcx,[rbx+8]
        call    vmm_unmap_page
        test    eax,eax
        jnz     .retained
        sub     qword [rbx+8],MM_PAGE_SIZE
        mov     rcx,rdx
        call    pmm_free_ram
        test    eax,eax
        jz      .advance
        jmp     .error
.retained:
        mov     edi,APP_EIO
        jmp     .out
.error:
        mov     edi,APP_EIO
.advance:
        cmp     qword [rbx+8],0
        jne     .next
.out:
        mov     eax,edi
        app_leave
        ret

; Decode to separate scratch before loading any dependency. Return
; RCX = decoded image and EDX = initialized bytes on success.
app_library_unpack:
        app_enter
        mov     r12,rcx
        mov     r13,r14
        mov     r14,r15
        call    app_kpck_header
        test    eax,eax
        jnz     .out
        mov     eax,APP_EINVAL
        cmp     ebx,LIBRARY_HEADER_BYTES
        jbe     .out
        cmp     ebx,LIBRARY_MAX_BYTES
        ja      .out
        cmp     ebx,APP_LIBRARY_INLINE
        ja      .expanded
        cmp     r13,APP_LIBRARY_INLINE
        ja      .expanded
        lea     r14,[app_skin_input]
        mov     rsi,r15
        mov     rdi,r14
        mov     ecx,r13d
        cld
        rep     movsb
        jmp     .decode
.expanded:
        mov     rcx,r12
        mov     edx,ebx
        call    app_library_stage_append
        test    eax,eax
        jnz     .out
        mov     r15,rdx
.decode:
        call    app_kpck_decode
        mov     edx,ebx
        mov     rcx,r15
.out:
        app_leave
        ret
