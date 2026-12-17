; Render the actual active title texture without installing the skin.
; All offsets below are disk offsets. The fallback is the DTP grab color.
preview_title:
        lea     rsi,[skin]
        mov     r8d,[length]
        mov     edx,[rsi+16]
.find:
        lea     rax,[rdx+8]
        cmp     rax,r8
        ja      .done
        mov     eax,[rsi+rdx]
        test    eax,eax
        jz      .done
        cmp     eax,0x10003             ; base, active
        je      .bitmap
        add     edx,8
        jmp     .find
.bitmap:
        mov     edx,[rsi+rdx+4]
        lea     rax,[rdx+8]
        cmp     rax,r8
        ja      .done
        mov     r9d,[rsi+rdx]
        mov     r10d,[rsi+rdx+4]
        lea     eax,[r9-1]
        cmp     eax,1023
        ja      .done
        lea     eax,[r10-1]
        cmp     eax,255
        ja      .done
        mov     eax,r9d
        imul    eax,r10d
        lea     eax,[rax+rax*2+8]
        add     rax,rdx
        cmp     rax,r8
        ja      .done
        lea     rsi,[rsi+rdx+8]
        lea     rdi,[frame+79*STRIDE+296*4]
        xor     r11d,r11d
.row:
        mov     eax,r11d
        imul    eax,r10d
        xor     edx,edx
        mov     ecx,24
        div     ecx
        imul    eax,r9d
        lea     eax,[rax+rax*2]
        lea     r8,[rsi+rax]
        xor     edx,edx
        mov     ecx,198
.pixel:
        lea     eax,[rdx+rdx*2]
        movzx   ebp,byte [r8+rax+2]
        shl     ebp,16
        mov     bp,[r8+rax]
        mov     eax,ebp
        stosd
        inc     edx
        cmp     edx,r9d
        jb      .next
        xor     edx,edx
.next:
        loop    .pixel
        add     rdi,STRIDE-198*4
        inc     r11d
        cmp     r11d,24
        jb      .row
.done:
        ret
