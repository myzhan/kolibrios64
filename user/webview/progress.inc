; As in the C-- browser, the document occupies the first 30 percent.
; Linked sheets precede image transfers in the remaining queue.
paint_load_progress:
        mov     eax,[phase]
        sub     eax,RESOLVE
        cmp     eax,RECEIVING-RESOLVE
        ja      .done
        mov     r8d,33
        cmp     byte [has_length],0
        je      .stage
        mov     rcx,[expected]
        test    rcx,rcx
        jz      .stage
        mov     rax,[total_read]
        cmp     rax,rcx
        cmova   rax,rcx
        mov     edx,100
        mul     rdx
        div     rcx
        mov     r8d,eax
.stage:
        cmp     byte [asset_mode],0
        jne     .image
        imul    eax,r8d,30
        jmp     .pixels
.image:
        mov     ecx,[asset_count]
        add     ecx,[sheet_remote_count]
        jz      .done
        mov     eax,[sheet_remote_started]
        add     eax,[asset_next]
        test    eax,eax
        jz      .done
        cmp     eax,ecx
        cmova   eax,ecx
        dec     eax
        imul    eax,100
        add     eax,r8d
        imul    eax,70
        xor     edx,edx
        div     ecx
        add     eax,3000
.pixels:
        imul    eax,CLIENT_W-208
        mov     ecx,10000
        xor     edx,edx
        div     ecx
        test    eax,eax
        jnz     .bar
        inc     eax
.bar:
        canvas_box 119,33,eax,2,0x72b7eb
.done:
        ret
