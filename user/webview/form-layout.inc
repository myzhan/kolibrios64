include 'form-associations.inc'
include 'form-style.inc'

; Return nonzero for either explicit or inherited disabled state.
form_disabled:
        lea     rsi,[fc_disabled_key]
        call    attribute
        mov     eax,1
        jnc     .done
        mov     rdi,[sheet_tree]
        mov     rsi,[raw]
        mov     rdx,[attrs]
        push    rbp
        mov     rbp,rsp
        and     rsp,-16
        call    wv_inactive
        mov     rsp,rbp
        pop     rbp
.done:
        ret

form_tag:
        cmp     r14d,T_LABEL
        je      form_label_tag
        cmp     r14d,T_FORM
        jne     .control
        mov     rax,[attrs]
        cmp     byte [close_tag],0
        je      .register
        xor     eax,eax
        jmp     .owner
.register:
        mov     qword [form_table_node],0
        mov     edx,[table_depth]
        mov     [form_owner_depth],edx
        mov     [form_table_depth],edx
        mov     dl,[table_cell_open]
        mov     [form_in_cell],dl
        mov     ecx,[form_node_count]
        cmp     ecx,FORM_MAX
        jae     .owner
        inc     dword [form_node_count]
        shl     ecx,4
        lea     rdx,[form_nodes]
        mov     [rdx+rcx],rax
        mov     r8,[tag_end]
        mov     [rdx+rcx+8],r8
        ; Only a form directly under table structure can supply the
        ; fallback for a subsequent row. A cell-local form ends in its cell.
        cmp     dword [table_depth],0
        je      .owner
        cmp     byte [table_cell_open],0
        jne     .owner
        add     rdx,rcx
        mov     [form_table_node],rdx
.owner:
        mov     [form_owner],rax
        mov     rax,[tag_end]
        mov     [form_owner_end],rax
        cmp     byte [sheet_invisible],0
        jne     tag_done
        jmp     block_break
.control:
        cmp     byte [close_tag],0
        jne     tag_done
        cmp     r14d,T_OPTION
        je      tag_done
        mov     qword [form_select],0
        cmp     r14d,T_INPUT
        je      .slot
        mov     [skip_tag],r14d
.slot:
        mov     eax,[form_count]
        cmp     eax,FORM_MAX
        jae     .full
        inc     dword [form_count]
        imul    eax,FC_BYTES
        lea     r12,[form_slots]
        add     r12,rax
        mov     rax,[attrs]
        cmp     rax,[r12+fc_tag]
        je      .place
        mov     rdi,r12
        mov     ecx,FC_BYTES
        xor     eax,eax
        rep stosb
        mov     rax,[attrs]
        mov     [r12+fc_tag],rax
        mov     rax,[tag_end]
        mov     [r12+fc_tag_end],rax
        mov     rax,[form_table_node]
        mov     [r12+fc_table_form],rax
        mov     rax,[form_owner]
        mov     [r12+fc_owner],rax
        mov     rax,[form_owner_end]
        mov     [r12+fc_owner_end],rax
        mov     dword [r12+fc_kind],FC_TEXT
        cmp     r14d,T_AREA
        je      .state
        cmp     r14d,T_SELECT
        jne     .button
        mov     dword [r12+fc_kind],FC_SELECT
        jmp     .state
.button:
        call    form_input_kind
        mov     [r12+fc_kind],eax
.state:
        call    form_disabled
        mov     [r12+fc_disabled],al
        lea     rsi,[fc_readonly_key]
        call    attribute
        setnc   [r12+fc_readonly]
        lea     rsi,[fc_checked_key]
        call    attribute
        setnc   [r12+fc_checked]
        lea     rsi,[attr_name]
        call    attribute
        jc      .value
        lea     rdi,[r12+fc_name]
        call    form_text
.value:
        cmp     r14d,T_AREA
        jne     .select
        call    form_inner_text
        jmp     .copy
.select:
        cmp     r14d,T_SELECT
        jne     .normal
        lea     rsi,[fc_multiple_key]
        call    attribute
        jc      .place
        mov     byte [r12+fc_disabled],1
        jmp     .place
.normal:
        lea     rsi,[fc_value_key]
        call    attribute
        jnc     .copy
        mov     eax,[r12+fc_kind]
        sub     eax,FC_CHECK
        cmp     eax,1
        ja      .label
        lea     rsi,[fc_on]
        mov     ecx,2
.copy:
        lea     rdi,[r12+fc_value]
        call    form_text
        mov     [r12+fc_length],eax
        mov     [r12+fc_cursor],eax
.label:
        cmp     r14d,T_BUTTON
        jne     .input
        call    form_inner_text
        lea     rdi,[r12+fc_label]
        call    form_text
        jmp     .place
.input:
        lea     rsi,[fc_placeholder_key]
        call    attribute
        jc      .place
        lea     rdi,[r12+fc_label]
        call    form_text
.place:
        cmp     r14d,T_SELECT
        jne     .measure
        mov     [form_select],r12
        mov     dword [r12+fc_options],0
        mov     dword [r12+fc_choice],0
.measure:
        cmp     byte [sheet_invisible],0
        jne     .unplaced
        mov     eax,[r12+fc_kind]
        cmp     eax,FC_HIDDEN
        je      tag_done
        call    form_measure
        mov     dword [r12+fc_custom],0
        mov     dword [r12+fc_height],22
        cmp     byte [fc_replace],0
        je      .flex
        call    form_indicator_store
        mov     dword [r12+fc_custom],1
.flex:
        cmp     r14d,T_INPUT
        jne     .width
        call    flex_input
        jnc     tag_done
.width:
        mov     edx,[right_margin]
        sub     edx,[margin]
        cmp     dword [r12+fc_custom],0
        je      .standard
        sub     edx,[fc_margins+4]
        sub     edx,[fc_margins+12]
        jle     .unplaced
        jmp     .clamp
.standard:
        cmp     edx,20
        jl      .unplaced
.clamp:
        cmp     ebx,edx
        cmova   ebx,edx
        mov     [r12+fc_width],ebx
        cmp     dword [r12+fc_custom],0
        je      .fit
        add     ebx,[fc_margins+4]
        add     ebx,[fc_margins+12]
.fit:
        mov     eax,[layout_x]
        add     eax,ebx
        cmp     eax,[line_right]
        jle     .position
        call    block_break
        mov     eax,ebx
        call    float_room
.position:
        assert FORM_MAX <= 32
        movzx   ecx,byte [line_control_count]
        lea     rdx,[line_control_y]
        lea     rax,[r12+fc_y]
        mov     [rdx+rcx*8],rax
        inc     byte [line_control_count]
        mov     eax,[layout_x]
        cmp     dword [r12+fc_custom],0
        je      .native
        add     eax,[fc_margins+12]
        mov     [r12+fc_x],eax
        add     eax,[r12+fc_width]
        add     eax,[fc_margins+4]
        mov     [layout_x],eax
        mov     eax,[layout_y]
        add     eax,[fc_margins]
        mov     edx,[r12+fc_height]
        add     edx,[fc_margins]
        add     edx,[fc_margins+8]
        jmp     .reserve
.native:
        mov     [r12+fc_x],eax
        add     eax,[r12+fc_width]
        add     eax,4
        mov     [layout_x],eax
        mov     eax,[layout_y]
        mov     edx,25
.reserve:
        mov     [r12+fc_y],eax
        mov     eax,[total_glyphs]
        mov     [word_start],eax
        mov     byte [need_space],0
        cmp     [line_height],edx
        jae     tag_done
        mov     [line_height],edx
        ret
.unplaced:
        mov     dword [r12+fc_width],0
        cmp     [form_focus],r12
        jne     tag_done
        mov     qword [form_focus],0
        ret
.full:
        mov     byte [form_overflow],1
        ret

; Decode the bounded attribute using the document encoding, including
; character references. Refuse submission of truncated values.
form_text:
        mov     eax,255
form_decode:
        call    decode_attribute_text
        cmp     eax,-1
        jne     .done
        mov     byte [r12+fc_invalid],1
        xor     eax,eax
.done:
        ret

form_input_kind:
        lea     rsi,[fc_type_key]
        call    attribute
        jnc     .present
        xor     ecx,ecx
.present:
        xor     edx,edx
        cmp     r14d,T_BUTTON
        sete    dl
; RSI/ECX = raw type or method, EDX = input (0), button (1), method (2).
; Decode references before case folding. The private copy is also used
; when measuring a flex item, before any form slot exists.
form_keyword:
        assert FC_TEXT=1 & FC_PASSWORD=2 & FC_CHECK=3 & FC_RADIO=4
        assert FC_SUBMIT=5 & FC_HIDDEN=6 & FC_RESET=7 & FC_BUTTON=8
        push    rbx
        mov     rbx,rsp
        and     rsp,-16
        sub     rsp,32
        mov     [rsp+16],edx
        mov     rdi,rsp
        mov     eax,15
        call    decode_attribute_text
        ; A present but invalid button type must not become an empty
        ; (default-submit) type. Use an unmatched keyword instead.
        test    eax,eax
        jns     .decoded
        mov     word [rsp],'?'
.decoded:
        mov     rdi,rsp
        mov     esi,[rsp+16]
        call    wv_form_keyword
        mov     rsp,rbx
        pop     rbx
        ret

; EAX = kind. Share intrinsic widths between row planning and actual layout.
form_measure:
        mov     byte [fc_replace],0
        sub     eax,FC_CHECK
        cmp     eax,1
        ja      .other
        jmp     form_indicator
.other:
        add     eax,FC_CHECK
        mov     ebx,104
        cmp     eax,FC_PASSWORD
        ja      .width
        mov     ebx,172
        lea     rsi,[fc_size_key]
        call    attribute
        jc      .width
        call    decimal_attr
        dec     eax
        cmp     eax,63
        ja      .width
        lea     ebx,[rax*8+20]
.width:
        ret

fc_type_key db 'type',0
fc_size_key db 'size',0
fc_checked_key db 'checked',0
fc_readonly_key db 'readonly',0
fc_disabled_key db 'disabled',0
fc_value_key db 'value',0
fc_placeholder_key db 'placeholder',0
fc_on db 'on',0

; Reuse the token stream for options. Only the chosen value is retained,
; so long option lists do not consume one field slot per item.
form_option:
        cmp     byte [close_tag],0
        jne     .out
        mov     r12,[form_select]
        test    r12,r12
        jz      .out
        call    form_disabled
        test    eax,eax
        jnz     .out
        inc     dword [r12+fc_options]
        mov     eax,[r12+fc_desired]
        test    eax,eax
        jz      .default
        cmp     eax,[r12+fc_options]
        jne     .out
        jmp     .choose
.default:
        cmp     dword [r12+fc_choice],0
        je      .choose
        lea     rsi,[fc_selected_key]
        call    attribute
        jc      .out
.choose:
        mov     eax,[r12+fc_options]
        mov     [r12+fc_choice],eax
        call    form_inner_text
        lea     rdi,[r12+fc_label]
        call    form_text
        lea     rsi,[fc_value_key]
        call    attribute
        jnc     .value
        lea     rsi,[r12+fc_label]
        lea     rdi,[r12+fc_value]
        mov     ecx,255
        jmp     copy_bounded_text
.value:
        lea     rdi,[r12+fc_value]
        jmp     form_text
.out:
        ret

form_inner_text:
        mov     rsi,[html_cursor]
        mov     rdi,rsi
.scan:
        cmp     rdi,[html_end]
        jae     .trim
        cmp     byte [rdi],'<'
        je      .trim
        inc     rdi
        jmp     .scan
.trim:
        cmp     rsi,rdi
        jae     .length
        cmp     byte [rsi],32
        ja      .right
        inc     rsi
        jmp     .trim
.right:
        cmp     byte [rdi-1],32
        ja      .length
        dec     rdi
        jmp     .trim
.length:
        mov     rcx,rdi
        sub     rcx,rsi
        ret
fc_multiple_key db 'multiple',0
fc_selected_key db 'selected',0
