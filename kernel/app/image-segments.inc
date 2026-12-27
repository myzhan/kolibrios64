; Keep the original 1024 inline slots. Larger images acquire low, zeroed
; directory pages only as needed. A slot holds a supervisor CPU address
; for reads, import patching and comparison with an inactive IPC peer.
assert APP_LOAD_PAGES = 1024
assert MM_IMAGE_BASE = PROCESS_IMAGE_RX_BASE
assert MM_GLOBAL_BASE = PROCESS_IMAGE_RW_BASE
assert MM_HIGH_LIMIT = 1 shl 39
APP_IMAGE_LEAVES = (MM_IMAGE_BYTES/MM_PAGE_SIZE+APP_DATA_PAGES-APP_LOAD_PAGES)/512
macro app_frame_slot dest, owner, idx, tmp
        local ready
        lea     dest,[owner+task_pages+idx*8]
        cmp     idx,APP_LOAD_PAGES
        jb      ready
        mov     tmp,idx
        shr     tmp,9
        mov     dest,[owner+task_image_leaves+(tmp-2)*8]
        mov     tmp,idx
        and     tmp,511
        lea     dest,[dest+tmp*8]
ready:
end macro

; Low frames are identity mapped. High aliases add MM_HIGH_BASE, outside
; the entire 39-bit physical window. Only slot values may be converted.
macro app_frame_physical reg
        shl     reg,25
        shr     reg,25
end macro

; R12 = next sequential frame. Caller owns the successfully installed prefix.
app_image_allocate:
        app_enter
        lea     rdi,[rbp+task_pages+r12*8]
        cmp     r12,APP_LOAD_PAGES
        jb      .frame
.extended:
        mov     ebx,r12d
        shr     ebx,9
        lea     rdi,[rbp+task_image_leaves+(rbx-2)*8]
        cmp     qword [rdi],0
        jne     .leaf
        call    pmm_alloc_page
        test    eax,eax
        jnz     .out
        mov     [rdi],rdx
.leaf:
        mov     rdi,[rdi]
        mov     ebx,r12d
        and     ebx,511
        lea     rdi,[rdi+rbx*8]
.frame:
        call    pmm_alloc_alias
        test    eax,eax
        jnz     .out
        mov     [rdi],rdx
.out:
        app_leave
        ret

app_image_free:
        push    rbx
        sub     rsp,32
        app_frame_slot rbx,rbp,r12,rax
        mov     rcx,[rbx]
        call    pmm_free_alias
        test    eax,eax
        jnz     .out
        mov     qword [rbx],0
.out:
        add     rsp,32
        pop     rbx
        ret

app_image_drop_index:
        app_enter
        lea     rdi,[rbp+task_image_leaves]
        mov     ebx,APP_IMAGE_LEAVES
        xor     eax,eax
.next:
        mov     rcx,[rdi]
        test    rcx,rcx
        jz      .done
        call    pmm_free_page
        test    eax,eax
        jnz     .done
        mov     qword [rdi],0
        add     rdi,8
        dec     ebx
        jnz     .next
.done:
        app_leave
        ret

; RDX points at the first frame. Check all lengths before selecting the
; extended address space. The file is immutable, including the NX suffix.
app_image_segments:
        cmp     dword [rdx+8],PROCESS_IMAGE_SEGMENT_HEADER
        jne     .bad
        cmp     dword [rdx+12],PROCESS_IMAGE_SEGMENT_HEADER
        jb      .bad
        test    byte [rdx+16],PROCESS_IMAGE_IMPORTS
        jnz     .lengths
        mov     rax,[rdx+24]
        or      rax,[rdx+32]
        jnz     .bad
.lengths:
        mov     ecx,[rdx+40]
        test    ecx,MM_PAGE_SIZE-1
        jnz     .bad
        cmp     [rdx+12],ecx
        jae     .bad
        mov     rax,[app_image_size]
        sub     rax,rcx
        jc      .bad
        cmp     eax,[rdx+44]
        ja      .bad
        cmp     dword [rdx+44],MM_GLOBAL_BYTES
        ja      .bad
        mov     [rbp+task_rx_bytes],ecx
        mov     eax,[rbp+task_code_pages]
        add     eax,511
        shr     eax,9
        ; One PD and one PT for legacy data and stacks. A second PD
        ; and as many PTs as required for the immutable image.
        add     eax,3
        mov     [rbp+task_launch_tables],eax
        mov     rax,APP_USER_DATA_BASE
        mov     [rbp+task_workspace_base],rax
        mov     rax,MM_IMAGE_BASE
        mov     [rbp+task_image_base],rax
        mov     ecx,[rdx+12]
        add     rax,rcx
        clc
        ret
.bad:
        stc
        ret

; Entry is not runnable yet. Import patches in the NX suffix are complete.
app_image_globals:
        app_enter
        mov     rax,[rbp+task_pages]
        mov     ecx,[rax+44]
        add     ecx,MM_PAGE_SIZE-1
        shr     ecx,MM_PAGE_SHIFT
        lea     rsi,[rbp+task_global_pages]
        mov     rdi,MM_GLOBAL_BASE
        call    app_region_grow
        test    rax,rax
        js      .out
        mov     esi,[rbp+task_rx_bytes]
        mov     ecx,[rbp+task_image_bytes]
        sub     ecx,esi
        mov     rax,MM_IMAGE_BASE
        add     rsi,rax
        cld
        rep movsb
        xor     eax,eax
.out:
        app_leave
        ret
