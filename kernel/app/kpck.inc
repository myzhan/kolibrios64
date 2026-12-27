; R14 = private file block, R13 = bytes. The syscall gate excludes APs
; during decode, keeping both buffers private and the scratch table serial.
app_kpck_unpack:
        ; 68.27 eagerly decodes untrusted file headers with a 32-bit
        ; codec. Do not size its scratch/output budget from the VA arena.
        cmp     r13,KPCK_FILE_MAX
        ja      .too_large
        call    app_kpck_header
        test    eax,eax
        jnz     .error
        cmp     ebx,KPCK_FILE_MAX
        ja      .too_large
        xor     ecx,ecx
        mov     edx,ebx
        call    app_block_request
        test    rax,rax
        js      .error
        mov     r15,rax

        call    app_kpck_decode
        test    eax,eax
        jnz     .drop_output
.done:
        mov     rcx,r14
        xor     edx,edx
        call    app_block_request
        test    rax,rax
        js      .drop_output
        mov     r14,r15
        mov     r13d,ebx
        jmp     app_block_load_file.success
.drop_output:
        mov     [rsp+32],eax
        mov     rcx,r15
        xor     edx,edx
        call    app_block_request
        mov     eax,[rsp+32]
        jmp     .error
.too_large:
        mov     eax,APP_ENOMEM
.error:
        mov     r15d,eax
        jmp     app_block_load_file.release

; Shared with the native program and SKIN loaders. R14 is a mutable private copy, R13
; its length. On success EBX holds the required output size. The caller
; must check its own size limit before allocating the output buffer.
app_kpck_header:
        cmp     r13,16
        jb      .bad_header
        mov     ebx,[r14+4]
        test    ebx,ebx
        jz      .bad_header
        mov     eax,[r14+8]
        cmp     eax,1
        je      .ok
        cmp     eax,65
        je      .filtered
        cmp     eax,129
        jne     .unsupported
.filtered:
        cmp     r13,21
        jb      .bad_header
.ok:
        xor     eax,eax
        ret
.unsupported:
        mov     eax,FS_ENOTSUP
        ret
.bad_header:
        mov     eax,APP_EIO
        ret

; R15 points to a distinct EBX-byte destination. The caller serializes
; access to the decoder's scratch table and discards partial output.
app_kpck_decode:
        app_enter
        ; KPCK stores the initial range coder word reversed. The zero
        ; high byte of the method supplies LZMA's leading zero byte.
        mov     eax,[r14+12]
        bswap   eax
        mov     [r14+12],eax
        mov     rdi,r15
        mov     esi,ebx
        lea     rdx,[r14+11]
        lea     ecx,[r13-11]
        cmp     byte [r14+8],1
        je      .decode
        sub     ecx,5
.decode:
        ; The common decoder uses SysV AMD64 and SIMD. Its allocation
        ; callbacks are static kernel addresses. Preserve user FP state.
        sub     rsp,512
        fxsave64 [rsp]
        call    kpck_codec.decode_kp
        fxrstor64 [rsp]
        add     rsp,512
        test    eax,eax
        jz      .damaged
        cmp     byte [r14+8],1
        je      .done

        ; Undo the relative call/jump filter, also Jcc for method 129.
        mov     ecx,[r14+r13-5]
        mov     dl,[r14+r13-1]
        xor     esi,esi
.next:
        test    ecx,ecx
        jz      .done
.scan:
        cmp     esi,ebx
        jae     .damaged
        mov     al,[r15+rsi]
        inc     esi
.opcode:
        cmp     al,0xe8
        je      .operand
        cmp     al,0xe9
        je      .operand
        cmp     al,0x0f
        jne     .scan
        cmp     byte [r14+8],129
        jne     .scan
        cmp     esi,ebx
        jae     .damaged
        mov     al,[r15+rsi]
        inc     esi
        cmp     al,0x80
        jb      .opcode
        cmp     al,0x90
        jae     .opcode
.operand:
        lea     eax,[rsi+4]
        cmp     eax,ebx
        ja      .damaged
        mov     eax,[r15+rsi]
        cmp     al,dl
        jne     .scan
        bswap   eax
        and     eax,0xffffff
        cmp     eax,ebx
        jae     .damaged
        add     esi,4
        sub     eax,esi
        mov     [r15+rsi-4],eax
        dec     ecx
        jmp     .next
.done:
        xor     eax,eax
        jmp     .out
.damaged:
        mov     eax,APP_EIO
.out:
        app_leave
        ret

; EAX = validated image size. Return R14D = code plus data pages.
; Both direct and KPCK launches use the same workspace floor.
app_native_layout:
        mov     [rbp+task_image_bytes],eax
        mov     [rbp+task_rx_bytes],eax
        mov     rcx,APP_USER_CODE_BASE
        mov     [rbp+task_image_base],rcx
        mov     dword [rbp+task_launch_tables],APP_TABLE_BUDGET
        add     eax,MM_PAGE_SIZE-1
        shr     eax,MM_PAGE_SHIFT
        mov     [rbp+task_code_pages],eax
        lea     r14d,[rax+APP_DATA_PAGES]
        shl     eax,MM_PAGE_SHIFT
        mov     ecx,0x10000
        cmp     eax,ecx
        cmovb   eax,ecx
        mov     rcx,APP_USER_CODE_BASE
        add     rax,rcx
        mov     [rbp+task_workspace_base],rax
        ret

; Original 70.7 fs_execute calls load_file before testing the program
; header. Use the built-in decoder and return to the regular native
; header, entry point and import checks before entering user mode.
; No thread has entered user mode yet. Borrow one RW/NX block in this
; task's private domain. On any error the launcher's normal teardown
; owns both the temporary block and every page in app_pages_held.
app_kpck_image:
        app_enter
        mov     r13,[app_image_size]
        mov     r14,[rbp+task_pages]
        call    app_kpck_header
        test    eax,eax
        jnz     .out
        cmp     ebx,APP_EXEC_HEADER_SIZE
        jb      .invalid
        cmp     ebx,MM_IMAGE_BYTES
        ja      .invalid
        mov     r12d,[rbp+task_code_pages]
        shl     r12d,MM_PAGE_SHIFT
        lea     edx,[r12+rbx]
        xor     ecx,ecx
        call    app_block_request
        test    rax,rax
        js      .out
        mov     r14,rax
        lea     r15,[rax+r12]
        mov     rdi,r14
        xor     r12d,r12d
        cld
.input:
        app_frame_slot rsi,rbp,r12,rax
        mov     rsi,[rsi]
        mov     ecx,MM_PAGE_SIZE/8
        rep movsq
        ; A shorter decoded image can turn a packed code page into
        ; the first data page. Clear the old bytes before reusing it.
        mov     rdx,rdi
        app_frame_slot rdi,rbp,r12,rax
        mov     rdi,[rdi]
        mov     ecx,MM_PAGE_SIZE/8
        xor     eax,eax
        rep stosq
        mov     rdi,rdx
        inc     r12d
        cmp     r12d,[rbp+task_code_pages]
        jb      .input
        call    app_kpck_decode
        test    eax,eax
        jnz     .out

        mov     eax,ebx
        mov     [app_image_size],rax
        call    app_native_layout
        mov     r12,[app_pages_held]
.resize:
        cmp     r12d,r14d
        je      .copy
        ja      .shrink
        call    app_image_allocate
        test    eax,eax
        jnz     .nomem
        inc     r12d
        mov     [app_pages_held],r12
        jmp     .resize
.shrink:
        dec     r12d
        call    app_image_free
        test    eax,eax
        jnz     .io
        mov     [app_pages_held],r12
        jmp     .resize
.copy:
        mov     rsi,r15
        xor     r12d,r12d
.output:
        app_frame_slot rdi,rbp,r12,rax
        mov     rdi,[rdi]
        mov     ecx,MM_PAGE_SIZE
        cmp     ebx,ecx
        cmovb   ecx,ebx
        sub     ebx,ecx
        rep movsb
        inc     r12d
        test    ebx,ebx
        jnz     .output

        call    app_block_release_all
        test    eax,eax
        jnz     .out
        ; The packed image's temporary subtree must be gone before the
        ; normal three-table code/data mapping budget is measured.
        mov     rcx,[rbp+task_low_pdpt]
        mm_check_private_empty rcx, .io
        mov     rcx,[mm_vmm_state+MM_VMM_STATE.table_allocs]
        mov     [app_table_base],rcx
        xor     eax,eax
        jmp     .out
.nomem:
        mov     eax,APP_ENOMEM
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
        jmp     .out
.io:
        mov     eax,APP_EIO
.out:
        app_leave
        ret

; Link the same generated, bounds-checked LZMA SDK code as KPack. The
; decoder has no OS calls and uses a fixed table in supervisor memory.
namespace kpck_codec
memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep movsb
        ret
align 16
kp_decode_bss = $
        rb 32768
include '../../user/kpack/decode.inc'
assert kp_decode_end = kp_decode_bss + 32768
end namespace
