; The preview always shows the full snapshot. Two inclusive corner clicks
; select a half-open source rectangle, in either direction. The last preview
; pixel includes the final source column and row even for odd dimensions.
shot_whole:
        mov     dword [shot_origin],0
        mov     byte [selecting],0
        mov     eax,[full_w]
        mov     [shot_width],eax
        mov     eax,[full_h]
        mov     [shot_height],eax
        mov     eax,SCREEN_READ_MAX_PIXELS
        xor     edx,edx
        div     dword [full_w]
        mov     [batch_rows],eax
        ret

; EAX packed client coordinates. Leave the existing crop in place when
; clicking outside the image (including the aspect-ratio margins).
shot_corner:
        movzx   ecx,ax
        shr     eax,16
        sub     ecx,[fit_x]
        cmp     ecx,[fit_w]
        jae     .outside
        sub     eax,[fit_y]
        cmp     eax,[fit_h]
        jae     .outside
        cmp     byte [selecting],0
        jne     .end
        mov     [corner_x],ecx
        mov     [corner_y],eax
        mov     byte [selecting],1
        lea     rax,[other_corner]
        ret
.end:
        mov     r8d,[corner_x]
        mov     r9d,[corner_y]
        cmp     ecx,r8d
        jae     @f
        xchg    ecx,r8d
@@:
        cmp     eax,r9d
        jae     @f
        xchg    eax,r9d
@@:
        mov     [corner_x],r8d
        mov     [corner_y],r9d
        mov     [last_x],ecx
        mov     [last_y],eax
        imul    r8d,[full_w]
        mov     eax,r8d
        xor     edx,edx
        div     dword [fit_w]
        mov     word [shot_origin],ax
        mov     r8d,eax
        imul    r9d,[full_h]
        mov     eax,r9d
        xor     edx,edx
        div     dword [fit_h]
        mov     word [shot_origin+2],ax
        mov     r9d,eax
        mov     eax,[last_x]
        inc     eax
        imul    eax,[full_w]
        xor     edx,edx
        div     dword [fit_w]
        sub     eax,r8d
        mov     [shot_width],eax
        mov     eax,[last_y]
        inc     eax
        imul    eax,[full_h]
        xor     edx,edx
        div     dword [fit_h]
        sub     eax,r9d
        mov     [shot_height],eax
        ; The original batch length remains valid for narrower rows.
        mov     byte [selecting],2
        lea     rax,[region_ready]
        ret
.outside:
        xor     eax,eax
        ret

; Draw the selection only on the UI, never on the saved snapshot.
shot_mark:
        cmp     byte [selecting],0
        je      .done
        mov     ebx,[corner_x]
        add     ebx,[fit_x]
        mov     ebp,[corner_y]
        add     ebp,[fit_y]
        cmp     byte [selecting],1
        jne     .border
        canvas_box ebx,ebp,1,1,0xffcc33
        ret
.border:
        mov     r12d,[last_x]
        add     r12d,[fit_x]
        mov     r13d,[last_y]
        add     r13d,[fit_y]
        lea     r14d,[r12+1]
        sub     r14d,ebx
        lea     r15d,[r13+1]
        sub     r15d,ebp
        canvas_box ebx,ebp,r14d,1,0xffcc33
        canvas_box ebx,r13d,r14d,1,0xffcc33
        canvas_box ebx,ebp,1,r15d,0xffcc33
        canvas_box r12d,ebp,1,r15d,0xffcc33
.done:
        ret
