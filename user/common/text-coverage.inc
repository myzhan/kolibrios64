; Optional per-process 4-bit glyph coverage. Two pointers in zeroed BSS
; cache either a validated private file block or -1 after a failed load.
; EAX = tile index, EDX = width (8 or 16). CF set for bitmap fallback.
text_coverage:
        push    rbx
        push    rbp
        push    r12
        push    r15
        push    rax
        mov     r12d,edx
        lea     rbp,[text_aa_state]
        cmp     edx,8
        je      .lookup
        add     rbp,8
.lookup:
        mov     rsi,[rbp]
        test    rsi,rsi
        jnz     .cached
        lea     rsi,[.latin]
        mov     r15d,4+95*64
        cmp     r12d,8
        je      .load
        lea     rsi,[.wide]
        mov     r15d,4+0x7000*128
.load:
        mov     edi,51                  ; PROCESS_LOAD_FILE
        mov     eax,10                  ; SYS_PROCESS
        syscall
        test    rax,rax
        jg      .validate
        ; Explicit /FONTS maps take priority at any resolution. For a
        ; native 4K desktop use the bundled maps, independently per width.
        mov     edi,9                   ; SYSTEM_SCREEN_INFO
        mov     eax,13                  ; SYS_SYSTEM
        syscall
        test    rax,rax
        jle     .unavailable
        cmp     ax,3840
        jb      .unavailable
        shr     eax,16
        cmp     eax,2160
        jb      .unavailable
        lea     rsi,[.uhd_latin]
        cmp     r12d,8
        je      .uhd
        lea     rsi,[.uhd_wide]
.uhd:
        mov     edi,51
        mov     eax,10
        syscall
        test    rax,rax
        jle     .unavailable
.validate:
        mov     rsi,rax
        cmp     rdx,r15
        jne     .release
        cmp     dword [rsi],'K4A1'
        jne     .release
        mov     [rbp],rsi
.cached:
        cmp     rsi,-1
        je      .missing
        mov     eax,[rsp]
        imul    eax,r12d
        lea     rsi,[rsi+rax*8+4]
        cmp     r12d,8
        je      .draw
        cmp     qword [rsi],-1          ; no outline for this code point
        je      .missing
.draw:
        mov     rdi,r13
if defined TEXT_DYNAMIC_STRIDE
        mov     ebp,[frame_w]
        shl     ebp,2
else
        mov     ebp,STRIDE
end if
        lea     eax,[r12*4]
        sub     ebp,eax
        mov     r15d,16
.row:
        mov     ecx,r12d
.pair:
        lodsb
        movzx   ebx,al
.pixel:
        mov     edx,ebx
        and     edx,15
        jz      .skip
        cmp     edx,15
        je      .opaque
        ; Round 0..15 to 0..16. Two independent lanes for red and blue.
        mov     eax,edx
        shr     eax,3
        add     edx,eax
        mov     r8d,[rdi]
        mov     r9d,r8d
        and     r8d,0xff00ff
        and     r9d,0xff00
        mov     eax,r14d
        and     eax,0xff00ff
        imul    eax,edx
        mov     r10d,r14d
        and     r10d,0xff00
        imul    r10d,edx
        neg     edx
        add     edx,16
        imul    r8d,edx
        imul    r9d,edx
        lea     eax,[rax+r8+0x80008]
        lea     r10d,[r10+r9+0x800]
        shr     eax,4
        shr     r10d,4
        and     eax,0xff00ff
        and     r10d,0xff00
        or      eax,r10d
        mov     [rdi],eax
        jmp     .skip
.opaque:
        mov     [rdi],r14d
.skip:
        add     rdi,4
        shr     ebx,4
        dec     ecx
        jz      .next
        test    cl,1
        jnz     .pixel
        jmp     .pair
.next:
        add     rdi,rbp
        dec     r15d
        jnz     .row
        clc
        jmp     .out
.release:
        mov     edi,49                  ; PROCESS_BLOCK_FREE
        mov     eax,10
        syscall
.unavailable:
        mov     qword [rbp],-1
.missing:
        stc
.out:
        pop     rax
        pop     r15
        pop     r12
        pop     rbp
        pop     rbx
        ret
.latin db '/FONTS/UI8.A4',0
.wide  db '/FONTS/UI16.A4',0
.uhd_latin db '/FONTS/UHD/UI8.A4',0
.uhd_wide  db '/FONTS/UHD/UI16.A4',0

if defined TEXT_CELL_ATTRIBUTES
; Paint the complete styled cell before blending, including blank glyphs.
; EDX = cell width in pixels. The caller advances the style pointer.
text_cell_base:
        test    rbx,rbx
        jz      .done
        push    rax
        mov     r14d,[rbx]
        mov     eax,[rbx+4]
        mov     rdi,r13
        mov     r8d,16
.row:
        mov     ecx,edx
        rep     stosd
        mov     ecx,edx
        neg     rcx
if defined TEXT_DYNAMIC_STRIDE
        add     ecx,[frame_w]
else
        add     rcx,STRIDE/4
end if
        lea     rdi,[rdi+rcx*4]
        dec     r8d
        jnz     .row
        pop     rax
.done:
        ret
end if
