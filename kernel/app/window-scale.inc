; Maximized opaque windows use the same inverse image as the ordinary
; floor sampler. The BSP owns these parameters until all stripes retire.
; A pending full repaint must keep its priority over partial damage.
app_scale_ready:
        cmp     byte [video_gpu_online],0
        jne     .fail
        cmp     byte [video_gop_seeded],1
        jne     .fail
        cmp     byte [video_gpu_dirty],1
        je      .fail
        cmp     byte [app_tasks_ready],1
        jne     .fail
        clc
        ret
.fail:
        stc
        ret

; Project [a,b) to [ceil(a*D/S),ceil(b*D/S)). Downsampling can leave
; the result empty. All four coordinates are relative to the same fit,
; even after the clipper cuts a hole in the middle of a sampled pixel.
; Inputs from app_window_max_client, RSI points to the current source
; rectangle for partial updates. Outputs are screen-space edges in
; R12D,R14D,R13D,R15D. The caller saved all nonvolatile registers.
app_scale_bounds:
        mov     byte [app_scale_active],1
        mov     rax,[rbp+window_pixels]
        mov     [app_scale_pixels],rax
        mov     [app_scale_left],r10d
        mov     [app_scale_top],r11d
        mov     [app_scale_height],r9d
        mov     eax,[rbp+window_height]
        mov     [app_scale_rows],eax
        mov     r12d,r10d
        mov     r14d,r11d
        lea     r13d,[r10+r8]
        lea     r15d,[r11+r9]
        cmp     byte [app_replaying],0
        je      .dirty
        cmp     byte [rbp+window_dirty],2
        jae     .dirty
        ; A stack change may expose the matte. Treat the entire area
        ; below the title as opaque, including the zero-valued borders.
        mov     r12d,[app_work_left]
        mov     r14d,[app_work_top]
        mov     r13d,[app_work_width]
        mov     r15d,[app_work_height]
        add     r13d,r12d
        add     r15d,r14d
        add     r14d,APP_WINDOW_TITLE_H
        jmp     .map
.dirty:
        cmp     byte [rbp+window_dirty],2
        jb      .map
        mov     ecx,[rbp+window_width]
        iterate edge,window_damage_x,window_damage_x2,window_damage_y,window_damage_y2
                if edge = window_damage_y
                        mov     ecx,[rbp+window_height]
                end if
                mov     eax,[rsi+edge-window_damage_x]
                cmp     eax,ecx
                cmova   eax,ecx
                if edge = window_damage_x | edge = window_damage_x2
                        imul    eax,r8d
                else
                        imul    eax,r9d
                end if
                lea     eax,[rax+rcx-1]
                xor     edx,edx
                div     ecx
                if edge = window_damage_x
                        lea     r12d,[r10+rax]
                else if edge = window_damage_x2
                        lea     r13d,[r10+rax]
                else if edge = window_damage_y
                        lea     r14d,[r11+rax]
                else
                        lea     r15d,[r11+rax]
                end if
        end iterate
.map:
        ; Reuse the horizontal map across vertical changes, occluders,
        ; successive writes and windows with the same width ratio.
        mov     ecx,[rbp+window_width]
        cmp     ecx,[app_scale_columns]
        jne     .build
        cmp     r8d,[app_scale_width]
        je      .done
.build:
        mov     [app_scale_columns],ecx
        mov     [app_scale_width],r8d
        xor     r9d,r9d
.column:
        mov     eax,r9d
        imul    eax,ecx
        xor     edx,edx
        div     r8d
        mov     [app_scale_map+r9*4],eax
        inc     r9d
        cmp     r9d,r8d
        jb      .column
.done:
        ret

; Render a horizontal piece into the owning CPU's row at RSI.
; R13D left, R14D top, R12D width, EAX maximum rows. Return in EAX
; how many destination rows share this source. Never borrow a pixel
; from a previously composed row, which could contain another window.
app_scale_row:
        push    rdi
        mov     rdi,rsi
        mov     r11d,eax
        mov     eax,r14d
        sub     eax,[app_scale_top]
        jc      .above
        cmp     eax,[app_scale_height]
        jae     .black
        imul    eax,[app_scale_rows]
        xor     edx,edx
        div     dword [app_scale_height]
        mov     r8d,eax
        imul    r8d,[app_scale_columns]
        mov     r9,[app_scale_pixels]
        lea     r9,[r9+r8*4]
        ; Remaining repeats = ceil((destination height - remainder)/S).
        mov     eax,[app_scale_height]
        mov     ecx,[app_scale_rows]
        cmp     eax,ecx
        ja      .repeat
        mov     r11d,1
        jmp     .horizontal
.repeat:
        sub     eax,edx
        lea     eax,[rax+rcx-1]
        xor     edx,edx
        div     ecx
        cmp     r11d,eax
        cmova   r11d,eax
.horizontal:
        mov     r10d,r12d
        mov     r8d,r13d
        sub     r8d,[app_scale_left]
        jnc     .inside
        mov     ecx,r8d
        neg     ecx
        cmp     ecx,r10d
        cmova   ecx,r10d
        sub     r10d,ecx
        xor     eax,eax
        rep     stosd
        xor     r8d,r8d
.inside:
        mov     ecx,[app_scale_width]
        sub     ecx,r8d
        jbe     .right
        cmp     ecx,r10d
        cmova   ecx,r10d
        sub     r10d,ecx
        jrcxz   .right
        mov     eax,[app_scale_width]
        cmp     eax,[app_scale_columns]
        jne     .sample
        push    rsi
        lea     rsi,[r9+r8*4]
        rep     movsd
        pop     rsi
        jmp     .right
.sample:
        lea     r8,[app_scale_map+r8*4]
.pixel:
        mov     edx,[r8]
        add     r8,4
        mov     eax,[r9+rdx*4]
        stosd
        dec     ecx
        jnz     .pixel
.right:
        mov     ecx,r10d
        jmp     .clear
.above:
        neg     eax
        cmp     r11d,eax
        cmova   r11d,eax
.black:
        mov     ecx,r12d
.clear:
        xor     eax,eax
        rep     stosd
        mov     eax,r11d
        pop     rdi
        ret

; The band clipper has isolated the portion under the moving owner.
; Send each repeated row directly to its circular snapshot without any
; canvas damage. This serial BSP operation runs between joined tile jobs.
app_scale_cache:
        app_enter
        mov     r13d,r10d
        mov     r12d,r8d
        mov     r15d,r9d
        lea     rsi,[video_gop_row]
.next:
        mov     eax,r15d
        call    app_scale_row
        mov     ebx,eax
        mov     r10d,r13d
        mov     r11d,r14d
        mov     r8d,r12d
        mov     r9d,ebx
        mov     [rsp+32],r12d
        mov     r12d,3
        call    app_drag_strip
        mov     r12d,[rsp+32]
        add     r14d,ebx
        sub     r15d,ebx
        jnz     .next
        app_leave
        ret
