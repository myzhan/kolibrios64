; Text, block and list scopes share one stack. Closing a
; mismatched element may pop its nested descendants, but never underflows.
push_style:
        mov     eax, [depth]
        cmp     eax, 64
        jae     .full
        imul    eax,STYLE_ENTRY_BYTES
        lea     rdi, [style_stack]
        add     rdi, rax
        mov     eax, r14d
        stosd
        lea     rsi, [style]
        mov     ecx, 4
        rep movsd
        mov     eax, [margin]
        stosd
        mov     eax,[layout_align]
        stosd
        mov     eax,[right_margin]
        stosd
        xor     eax,eax
        mov     ecx,4                   ; deferred geometry, see block-box.inc
        rep     stosd
        inc     dword [depth]
        imul    eax,[depth],FF_BYTES
        add     rax,[table_stack]
        mov     qword [rax+FLEX_STACK_OFFSET+ff_count],0
        mov     qword [rax+FLEX_STACK_OFFSET+ff_owner],0
        mov     dword [rax+FLEX_STACK_OFFSET+ff_position],0
        mov     qword [rax+FLEX_STACK_OFFSET+ff_waiting],0
        mov     dword [rax+FLEX_STACK_OFFSET+ff_clip_limit],-1
        call    sheet_save_node
        clc
        ret
.full:
        stc
        ret

restore_style:
        mov     ecx, [depth]
        lea     rsi, [style_stack]
        imul    eax,ecx,STYLE_ENTRY_BYTES
        add     rsi, rax
.search:
        test    ecx, ecx
        jz      .miss
        cmp     byte [table_cell_open],0
        je      .next_style
        cmp     ecx,[table_cell_depth]
        jbe     .miss
.next_style:
        sub     rsi,STYLE_ENTRY_BYTES
        dec     ecx
        cmp     [rsi], r14d
        je      .found
        ; Do not let a stray closer consume an enclosing list scope.
        cmp     dword [rsi],T_OL
        je      .miss
        cmp     dword [rsi],T_UL
        jne     .search
        jmp     .miss
.found:
        call    block_finish_scopes
        mov     [depth], ecx
        add     rsi, 4
        lea     rdi, [style]
        mov     ecx, 4
        rep movsd
        lodsd
        mov     [margin], eax
        lodsd
        mov     [layout_align],eax
        lodsd
        mov     [right_margin],eax
        clc
        ret
.miss:
        stc
        ret
