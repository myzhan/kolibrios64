; R12 is the clicked button or the text field that received Enter.
form_submit:
        mov     rbx,[r12+fc_owner]
        test    rbx,rbx
        jz      .done
        cmp     byte [form_overflow],0
        jne     .large
        mov     r13,r12
        cmp     dword [r12+fc_kind],FC_SUBMIT
        je      .method
        lea     r13,[form_slots]
        mov     ecx,[form_count]
.first:
        cmp     rbx,[r13+fc_owner]
        jne     .next
        cmp     dword [r13+fc_kind],FC_SUBMIT
        jne     .next
        cmp     byte [r13+fc_disabled],0
        je      .method
.next:
        add     r13,FC_BYTES
        loop    .first
        xor     r13d,r13d
.method:
        mov     byte [form_post],0
        lea     rsi,[fc_method_override]
        lea     rdi,[fc_method]
        call    form_attribute
        jc      .action
        lea     rdi,[fc_post]
        call    style_word_equals
        sete    [form_post]
.action:
        lea     rsi,[fc_action_override]
        lea     rdi,[fc_action]
        call    form_attribute
        jc      .self
        test    ecx,ecx
        jz      .self
        lea     rdi,[reference]
        mov     eax,URL_MAX
        call    form_decode
        cmp     byte [r12+fc_invalid],0
        jne     .large
        lea     rsi,[reference]
        call    resolve_link_target
        jc      .large
        jmp     .target
.self:
        lea     rsi,[doc_url]
.target:
        lea     rdi,[form_target]
        mov     ecx,URL_MAX
        call    copy_bounded_text
        lea     rsi,[form_target]
        call    link_http_scheme
        cmp     eax,1
        je      .fields
        ; The configured relay only understands GET. Use a query for
        ; non-secret forms, preserving any query in the POST action.
        shl     byte [form_post],1
.fields:
        lea     r14,[form_slots]
        mov     r15d,[form_count]
        lea     rdi,[form_body]
        lea     r8,[form_body+URL_MAX]
.field:
        cmp     rbx,[r14+fc_owner]
        jne     .skip
        cmp     byte [r14+fc_disabled],0
        jne     .skip
        cmp     byte [r14+fc_invalid],0
        jne     .large
        cmp     byte [r14+fc_name],0
        je      .skip
        mov     eax,[r14+fc_kind]
        cmp     eax,FC_SELECT
        jne     .button
        cmp     dword [r14+fc_choice],0
        je      .skip
        jmp     .pair
.button:
        cmp     eax,FC_RESET
        jae     .skip
        cmp     eax,FC_SUBMIT
        jne     .option
        cmp     r14,r13
        jne     .skip
.option:
        cmp     eax,FC_PASSWORD
        jne     .check
        cmp     byte [form_post],1
        jne     .secret
.check:
        sub     eax,FC_CHECK
        cmp     eax,1
        ja      .pair
        cmp     byte [r14+fc_checked],0
        je      .skip
.pair:
        lea     rax,[form_body]
        cmp     rdi,rax
        je      .name
        cmp     rdi,r8
        jae     .large
        mov     al,'&'
        stosb
.name:
        lea     rsi,[r14+fc_name]
        call    encode_query_value
        jc      .large
        cmp     rdi,r8
        jae     .large
        mov     al,'='
        stosb
        lea     rsi,[r14+fc_value]
        call    encode_query_value
        jc      .large
.skip:
        add     r14,FC_BYTES
        dec     r15d
        jnz     .field
        mov     byte [rdi],0
        lea     rdi,[form_target]
        mov     dl,'?'
.cut:
        mov     al,[rdi]
        test    al,al
        jz      .end
        cmp     al,'#'
        je      .end
        cmp     al,'?'
        jne     .more
        cmp     byte [form_post],0
        je      .end
        mov     dl,'&'
.more:
        inc     rdi
        jmp     .cut
.end:
        mov     byte [rdi],0
        cmp     byte [form_post],1
        je      .post
        lea     rcx,[form_target+URL_MAX]
        sub     rcx,rdi
        jbe     .large
        mov     al,dl
        stosb
        dec     ecx
        lea     rsi,[form_body]
        call    copy_bounded_text
        cmp     byte [rsi+rax],0
        jne     .large
        jmp     .go
.post:
        mov     byte [form_pending],1
.go:
        lea     rsi,[form_target]
        call    navigate
        mov     byte [form_pending],0
        jmp     .wipe
.large:
        lea     rax,[fc_limit_text]
        jmp     .error
.secret:
        lea     rax,[fc_secret_text]
.error:
        mov     [message],rax
.wipe:
        lea     rdi,[form_body]
        mov     ecx,URL_MAX+1
        xor     eax,eax
        rep stosb
.done:
        ret

; Prefer overrides on the submitter. Attribute spans refer to the raw
; document and are only consulted until navigation starts.
form_attribute:
        test    r13,r13
        jz      .owner
        push    rdi
        mov     rax,[r13+fc_tag]
        mov     [attrs],rax
        mov     rax,[r13+fc_tag_end]
        mov     [tag_end],rax
        call    attribute
        pop     rdi
        jnc     .done
.owner:
        mov     [attrs],rbx
        mov     rax,[r12+fc_owner_end]
        mov     [tag_end],rax
        mov     rsi,rdi
        jmp     attribute
.done:
        ret

; Convert the just-built direct GET to a POST. Keep the action URL as
; the sole history entry. The body never enters address or tab storage.
form_make_post:
        lea     rsi,[request]
        mov     ecx,[req_len]
        sub     ecx,2
        add     rsi,rcx
        mov     rdi,rsi
        dec     rsi
        push    rdi
        std
        rep movsb
        cld
        pop     rdi
        mov     dword [request],'POST'
        inc     rdi
        lea     rsi,[fc_post_headers]
        mov     ecx,fc_post_headers.end-fc_post_headers
        rep movsb
        xor     eax,eax
        lea     rsi,[form_body]
.length:
        cmp     byte [rsi+rax],0
        je      .size
        inc     eax
        jmp     .length
.size:
        mov     [form_body_bytes],eax
        push    rax
        call    format_decimal
        dec     rdi
        mov     eax,0x0a0d0a0d
        stosd
        pop     rcx
        lea     rsi,[form_body]
        rep movsb
        lea     rax,[request]
        sub     rdi,rax
        mov     [req_len],edi
        mov     [form_post_bytes],edi
        ret
fc_post_headers db 'Content-Type: application/x-www-form-urlencoded',13,10,'Content-Length: '
.end:
fc_method db 'method',0
fc_method_override db 'formmethod',0
fc_action db 'action',0
fc_action_override db 'formaction',0
fc_post db 'post',0
fc_limit_text db 'Form too large. Nothing sent.',0
fc_secret_text db 'Cannot send a password in a URL.',0

; A 307/308 keeps POST only on the original HTTP host and effective port.
; Never forward form bodies to a different origin or to a GET-only relay.
form_redirect:
        cmp     dword [form_post_bytes],0
        je      parse_url
        cmp     dword [status_code],307
        je      .repeat
        cmp     dword [status_code],308
        je      .repeat
        call    form_clear_post
        jmp     parse_url
.repeat:
        lea     rsi,[url]
        call    link_http_scheme
        cmp     eax,1
        jne     .reject
        mov     eax,[remote_port]
        mov     [form_original_port],eax
        lea     rsi,[hostname]
        lea     rdi,[form_original_host]
        mov     ecx,253
        call    copy_bounded_text
        mov     eax,[form_post_bytes]
        mov     ecx,[form_body_bytes]
        sub     eax,ecx
        lea     rsi,[request]
        add     rsi,rax
        lea     rdi,[form_body]
        rep movsb
        mov     byte [rdi],0
        call    form_clear_post
        call    parse_url
        jc      .bad
        mov     eax,[remote_port]
        cmp     eax,[form_original_port]
        jne     .bad
        lea     rdi,[form_original_host]
        lea     rsi,[hostname]
.compare:
        lodsb
        scasb
        jne     .bad
        test    al,al
        jnz     .compare
        call    form_make_post
        clc
        jmp     .wipe
.bad:
        stc
.wipe:
        lea     rdi,[form_body]
        mov     ecx,URL_MAX+1
        mov     eax,0
        rep stosb
        ret
.reject:
        call    form_clear_post
        stc
        ret

form_clear_post:
        mov     ecx,[form_post_bytes]
        test    ecx,ecx
        jz      .done
        lea     rdi,[request]
        xor     eax,eax
        rep stosb
        mov     [form_post_bytes],eax
        mov     [form_body_bytes],eax
.done:
        ret
