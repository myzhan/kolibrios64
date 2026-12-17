; A label covers a half-open range of glyphs. Keep indices, since layout can
; still move glyphs into another line or table cell after closing the label.
include 'disclosure.inc'
form_label_tag:
        call    form_label_end
        cmp     byte [close_tag],0
        jne     .done
        mov     eax,[form_label_count]
        cmp     eax,LABEL_MAX
        jae     .done
        inc     dword [form_label_count]
        imul    eax,FL_BYTES
        lea     rdx,[form_labels]
        add     rdx,rax
        mov     [form_label_open],rdx
        mov     rax,[attrs]
        mov     [rdx+fl_attrs],rax
        mov     rax,[tag_end]
        mov     [rdx+fl_end],rax
        mov     eax,[total_glyphs]
        mov     [rdx+fl_first],eax
        mov     eax,[form_count]
        mov     [rdx+fl_control],eax
        mov     qword [rdx+fl_target],0
        mov     dword [rdx+fl_disclosure],0
.done:
        ret
form_label_end:
        mov     rdx,[form_label_open]
        test    rdx,rdx
        jz      .done
        mov     eax,[total_glyphs]
        mov     [rdx+fl_last],eax
        mov     eax,[form_count]
        mov     [rdx+fl_limit],eax
        mov     qword [form_label_open],0
.done:
        ret

; Both node lists start with the attribute span. Match decoded UTF-8 IDs
; case-sensitively, without accepting truncated prefixes. R12 is the source,
; R13 the first candidate, R14D its stride, R15D the remaining count.
form_find_id:
        mov     rax,[r12]
        mov     [attrs],rax
        mov     rax,[r12+8]
        mov     [tag_end],rax
        call    attribute
        jc      .implicit
        lea     rdi,[form_lookup]
        mov     eax,255
        call    decode_attribute_text
        test    eax,eax
        jle     .missing
        mov     ebx,eax
.next:
        test    r15d,r15d
        jz      .missing
        mov     rax,[r13]
        mov     [attrs],rax
        mov     rax,[r13+8]
        mov     [tag_end],rax
        lea     rsi,[attr_id]
        call    attribute
        jc      .skip
        lea     rdi,[form_candidate]
        mov     eax,255
        call    decode_attribute_text
        cmp     eax,ebx
        jne     .skip
        lea     rsi,[form_lookup]
        lea     rdi,[form_candidate]
        mov     ecx,ebx
        repe cmpsb
        je      .found
.skip:
        add     r13,r14
        dec     r15d
        jmp     .next
.missing:
        xor     r13d,r13d
.found:
        clc
        ret
.implicit:
        stc
        ret

; Resolve forward references only after all controls and forms are known.
bind_form_controls:
        call    form_label_end
        push    qword [attrs]
        push    qword [tag_end]
        lea     r12,[form_slots]
        imul    eax,[form_count],FC_BYTES
        add     rax,r12
        push    rax
.control:
        cmp     r12,[rsp]
        jz      .labels
        cmp     qword [r12+fc_owner],0
        jne     .advance
        lea     rsi,[fc_form_key]
        lea     r13,[form_nodes]
        mov     r14d,16
        mov     r15d,[form_node_count]
        call    form_find_id
        jc      .fallback
        test    r13,r13
        jnz     .assign
.fallback:
        mov     r13,[r12+fc_table_form]
        test    r13,r13
        jz      .advance
.assign:
        mov     rax,[r13]
        mov     [r12+fc_owner],rax
        mov     rax,[r13+8]
        mov     [r12+fc_owner_end],rax
.advance:
        add     r12,FC_BYTES
        jmp     .control
.labels:
        lea     r12,[form_labels]
        imul    eax,[form_label_count],FL_BYTES
        add     rax,r12
        mov     [rsp],rax
.label:
        cmp     r12,[rsp]
        jz      .done
        cmp     dword [r12+fl_disclosure],0
        jne     .next
        lea     rsi,[fc_for_key]
        lea     r13,[form_slots]
        mov     r14d,FC_BYTES
        mov     r15d,[form_count]
        call    form_find_id
        jnc     .target
        mov     eax,[r12+fl_control]
        cmp     eax,[r12+fl_limit]
        jae     .next
        imul    eax,FC_BYTES
        lea     r13,[form_slots]
        add     r13,rax
.target:
        test    r13,r13
        jz      .next
        cmp     dword [r13+fc_width],0
        jne     .bind
        ; A visually hidden switch remains activatable by its label.
        mov     eax,[r13+fc_kind]
        sub     eax,FC_CHECK
        cmp     eax,1
        ja      .next
.bind:
        mov     [r12+fl_target],r13
.next:
        add     r12,FL_BYTES
        jmp     .label
.done:
        pop     rax
        pop     qword [tag_end]
        pop     qword [attrs]
        ret
fc_form_key db 'form',0
fc_for_key db 'for',0
