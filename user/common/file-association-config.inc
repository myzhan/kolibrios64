; RSI points to the document. Return EAX = number of ordered candidates.
; Unknown extensions and malformed handlers leave the stock preview route.
association_resolve:
        push    r12
        mov     r12, rsi
        mov     dword [assoc_count], 0
        mov     byte [assoc_ext], 0
        call    association_extension
        jc      .fallback
        call    association_configured
.fallback:
        ; Install the built-in handler last. Unavailable or broken
        ; configuration cannot disable the normal file preview.
        mov     rsi, r12
        call    native_file_handler
        test    rax, rax
        jz      .out
        mov     rsi, rax
        call    association_offer
.out:
        mov     eax, [assoc_count]
        pop     r12
        ret

; Resolve assoc_ext (including the original "/" directory key).
association_configured:
        push    rbx
        call    association_load
        test    rax, rax
        js      .done
        lea     rsi, [assoc_root]
        lea     rdx, [assoc_ext]
        call    association_value
        jc      .done
        mov     ebx, ASSOC_CHAIN_LIMIT
.next:
        cmp     byte [assoc_ref], '$'
        jne     .direct
        lea     rsi, [assoc_ref + 1]
        lea     rdi, [assoc_section]
        mov     ecx, ASSOC_PATH_BYTES - 1
        call    copy_bounded_text
        test    eax, eax
        jz      .done
        lea     rsi, [assoc_section]
        lea     rdx, [assoc_exec]
        call    association_value
        jc      .link
        lea     rsi, [assoc_ref]
        call    association_offer
.link:
        dec     ebx
        jz      .done
        lea     rsi, [assoc_section]
        lea     rdx, [assoc_next]
        call    association_value
        jnc     .next
        jmp     .done
.direct:
        lea     rsi, [assoc_ref]
        call    association_offer
.done:
        pop     rbx
        ret

; Derive the key from the final component, preserving the original path
; for the application's argument. ini_value does the case folding.
association_extension:
        xor     r8d, r8d
        mov     ecx, ASSOC_DOCUMENT_BYTES
.scan:
        lodsb
        test    al, al
        jz      .end
        cmp     al, '/'
        jne     .dot
        xor     r8d, r8d
.dot:
        cmp     al, '.'
        cmove   r8, rsi
        loop    .scan
        jmp     .missing
.end:
        test    r8, r8
        jz      .missing
        mov     rcx, rsi
        sub     rcx, r8
        cmp     rcx, ASSOC_EXT_BYTES
        ja      .missing
        cmp     ecx, 1
        jbe     .missing
        lea     rdi, [assoc_ext]
        mov     rsi, r8
.key:
        lodsb
        test    al, al
        jz      .key_end
        cmp     al, '-'
        je      .key_byte
        cmp     al, '_'
        je      .key_byte
        cmp     al, '0'
        jb      .missing
        cmp     al, '9'
        jbe     .key_byte
        or      al, 32
        cmp     al, 'a'
        jb      .missing
        cmp     al, 'z'
        ja      .missing
.key_byte:
        stosb
        jmp     .key
.key_end:
        stosb
        clc
        ret
.missing:
        mov     byte [assoc_ext], 0
        stc
        ret

association_load:
        lea     rdi, [assoc_system_ini]
        call    .read
        cmp     rax, -3
        jne     .done
        lea     rdi, [assoc_default_ini]
.read:
        mov     [assoc_ini_path], rdi
        lea     rsi, [assoc_ini]
        mov     edx, ASSOC_INI_CAP
        call    load_bounded
        mov     [assoc_ini_size], eax
.done:
        ret

; Section RSI, key RDX. Copy a nonempty bounded value to assoc_ref.
association_value:
        lea     rdi, [assoc_ini]
        mov     ecx, [assoc_ini_size]
        call    ini_value
        jc      .missing
        test    ecx, ecx
        jz      .missing
        cmp     ecx, ASSOC_PATH_BYTES
        jae     .missing
        lea     rdi, [assoc_ref]
        rep     movsb
        mov     byte [rdi], 0
        clc
        ret
.missing:
        stc
        ret

; RSI = configured path. RAX = validated alias or zero.
association_program:
        push    rbx
        push    r12
        mov     r12, rsi
        lea     rbx, [assoc_legacy]
.alias:
        mov     rdi, [rbx]
        test    rdi, rdi
        jz      .path
        mov     rsi, r12
        call    association_equal
        je      .mapped
        add     rbx, 16
        jmp     .alias
.mapped:
        mov     r12, [rbx + 8]
.path:
        cmp     byte [r12], '/'
        je      .validate
        movzx   eax, byte [r12]
        sub     eax, '0'
        cmp     eax, 9
        ja      .bad
        cmp     word [r12 + 1], ':/'
        jne     .bad
.validate:
        mov     rsi, r12
        mov     ecx, ASSOC_PATH_BYTES
.check:
        lodsb
        test    al, al
        jz      .valid
        cmp     al, 32
        jb      .bad
        loop    .check
        jmp     .bad
.bad:
        xor     r12d,r12d
.valid:
        mov     rax,r12
        pop     r12
        pop     rbx
        ret

; Add one native program path. EAX = entry index or -1.
association_offer:
        push    rbx
        push    r12
        call    association_program
        test    rax,rax
        jz      .bad
        mov     r12,rax
        lea     rbx, [assoc_entries]
        xor     edx, edx
.entry:
        cmp     edx, [assoc_count]
        jae     .append
        mov     rsi, r12
        mov     rdi, rbx
        call    association_equal
        je      .exists
        add     rbx, ASSOC_PATH_BYTES
        inc     edx
        jmp     .entry
.append:
        cmp     edx, ASSOC_LIMIT
        jae     .bad
        push    rdx
        mov     rsi, r12
        mov     rdi, rbx
        mov     ecx, ASSOC_PATH_BYTES - 1
        call    copy_bounded_text
        pop     rdx
        inc     dword [assoc_count]
.exists:
        mov     eax, edx
        jmp     .out
.bad:
        mov     eax, -1
.out:
        pop     r12
        pop     rbx
        ret

; ASCII case-insensitive path comparison, preserving the caller's EDX.
association_equal:
        lodsb
        scasb
        je      .same
        or      al, 32
        mov     ah, [rdi - 1]
        or      ah, 32
        cmp     al, 'a'
        jb      .different
        cmp     al, 'z'
        ja      .different
        cmp     al, ah
        jne     .different
.same:
        test    al, al
        jnz     association_equal
        ret
.different:
        mov     eax, 1
        test    eax, eax
        ret

; RSI = document path. Try configured applications in order.
; Return a PID, or -3 if no application could be launched.
association_open:
        push    rsi
        call    association_resolve
        pop     rsi
association_try_handlers:
        push    rbx
        push    r12
        mov     r12, rsi
        xor     ebx, ebx
.try:
        cmp     ebx, [assoc_count]
        jae     .missing
        imul    esi, ebx, ASSOC_PATH_BYTES
        lea     rax, [assoc_entries]
        add     rsi, rax
        mov     rdx, r12
        call    association_spawn
        test    rax, rax
        jns     .out
        inc     ebx
        jmp     .try
.missing:
        mov     rax, -3
.out:
        pop     r12
        pop     rbx
        ret

; RSI = executable, RDX = document. Wait for the native loader's result.
association_spawn:
        mov     edi, PROCESS_SPAWN_CHECKED
        mov     eax, 10
        syscall
        ret

assoc_system_ini db '/SYS/SETTINGS/ASSOC.INI',0
assoc_default_ini db '/SETTINGS/ASSOC.INI',0
assoc_root db 'Assoc',0
assoc_exec db 'exec',0
assoc_next db 'next',0
assoc_tinypad db '/PROGRAMS/TINYPAD.BIN',0
assoc_heed db '/PROGRAMS/HEED.BIN',0
assoc_animage db '/PROGRAMS/ANIMAGE.BIN',0

old_cedit db '/sys/develop/cedit',0
old_tinypad db '/sys/tinypad',0
old_heed db '/sys/develop/heed',0
old_webview db '/sys/network/webview',0
old_kiv db '/sys/media/kiv',0
old_animage db '/sys/media/animage',0
old_rtfread db '/sys/rtfread',0
old_fb2read db '/sys/fb2read',0
old_view3ds db '/sys/3d/view3ds',0
old_unz db '/sys/unz',0
old_graph db '/sys/graph',0

align 8
assoc_legacy:
        dq old_cedit, assoc_cedit, old_tinypad, assoc_tinypad, old_heed, assoc_heed
        dq old_webview, assoc_webview, old_kiv, assoc_kiv, old_animage, assoc_animage
        dq old_rtfread, assoc_rtfread, old_fb2read, assoc_fb2read, old_view3ds, assoc_view3ds
        dq old_unz, assoc_unz, old_graph, assoc_graph
        dq 0

include 'ini.inc'
include 'process.inc'
