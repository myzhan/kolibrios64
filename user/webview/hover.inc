; Supply the actual font advances and lowered hit heights to engine/hit.h.
; Index bits 0..3 are the upper style nibble, bit 4 is the lowered flag.
build_hit_metrics:
        lea     rbx,[hit_sample]
        lea     rdi,[hit_metrics]
        xor     ecx,ecx
.next:
        mov     eax,ecx
        shl     eax,4
        mov     [rbx+16],al
        mov     eax,ecx
        and     eax,16
        shl     eax,3
        mov     [rbx+17],al
        call    glyph_hit_size
        mov     [rdi+rcx*2],r8b
        mov     [rdi+rcx*2+1],r9b
        inc     ecx
        cmp     ecx,32
        jb      .next
        ret

; Keep a client position, never a record pointer across layout changes.
; Return ZF when no repaint is needed. Cursor handles belong to the process.
refresh_hover:
        mov     eax,[hover_point]
        cmp     eax,-1
        je      clear_hover
        cmp     byte [popup],0
        jne     clear_hover
        cmp     byte [drag_kind],0
        jne     clear_hover
        cmp     qword [dialog_pid],0
        jne     clear_hover
        movzx   edi,ax
        shr     eax,16
        mov     esi,eax
        call    find_page_link
        mov     edx,1
        test    eax,eax
        jnz     set_hover
        test    r13d,r13d
        jg      set_hover
        test    r12,r12
        jz      clear_hover
        mov     rdi,r12
        call    form_is_clickable
        mov     edx,eax
        xor     eax,eax
        jmp     set_hover
clear_hover:
        xor     eax,eax
        xor     edx,edx
set_hover:
        cmp     dl,[hover_hand]
        jne     .cursor
        cmp     eax,[hover_link]
        mov     [hover_link],eax
        ret
.cursor:
        mov     [hover_link],eax
        mov     [hover_hand],dl
        xor     esi,esi
        test    dl,dl
        jz      .select
        mov     rsi,[cursor_finger]
        test    rsi,rsi
        jnz     .select
        mov     edi,SYSTEM_CURSOR_LOAD
        lea     rsi,[finger_data]
        mov     edx,CURSOR_LOAD_MEMORY
        mov     r10d,finger_data.end-finger_data
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     .changed
        mov     [cursor_finger],rax
        mov     rsi,rax
.select:
        mov     edi,SYSTEM_CURSOR_SELECT
        mov     eax,SYS_SYSTEM
        syscall
.changed:
        or      eax,1
.done:
        ret

finger_data file 'pointer.cur'
.end:
include 'hit.inc'
