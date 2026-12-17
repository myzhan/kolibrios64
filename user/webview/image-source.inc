; Keep the selected span inside raw. Image records and queue entries use
; the byte offset of that span as a stable key across repeated layouts.
image_source:
        lea     rsi,[attr_data_large]
        call    .read
        jnc     .found
        lea     rsi,[attr_data_src]
        call    .read
        jnc     .found
        lea     rsi,[attr_lazy_src]
        call    .read
        jnc     .found
        lea     rsi,[attr_original]
        call    .read
        jnc     .found
        lea     rsi,[attr_src]
        call    .read
        jc      .sets
        cmp     ecx,5
        jb      .found
        mov     eax,[rsi]
        or      eax,0x20202020
        cmp     eax,'data'
        jne     .found
        cmp     byte [rsi+4],':'
        jne     .found
.sets:
        lea     rsi,[attr_srcset]
        call    .candidate
        jnc     .found
        lea     rsi,[attr_lazy_set]
        call    .candidate
        jnc     .found
        lea     rsi,[attr_src]
.read:
        call    attribute
        jc      .empty
        test    ecx,ecx
        jz      .empty
.found:
        clc
        ret
.empty:
        stc
        ret

; Use the first candidate. A comma inside a URL (including a data URL)
; belongs to the URL. Only discard trailing separators before a descriptor.
.candidate:
        call    .read
        jc      .empty
        lea     rdx,[rsi+rcx]
.skip:
        cmp     rsi,rdx
        jae     .empty
        cmp     byte [rsi],','
        je      .advance
        cmp     byte [rsi],32
        ja      .start
.advance:
        inc     rsi
        jmp     .skip
.start:
        mov     rdi,rsi
.next:
        inc     rdi
        cmp     rdi,rdx
        jae     .trim
        cmp     byte [rdi],32
        ja      .next
.trim:
        cmp     byte [rdi-1],','
        jne     .span
        dec     rdi
        jmp     .trim
.span:
        mov     rcx,rdi
        sub     rcx,rsi
        ret

attr_data_large db 'data-large-image',0
attr_data_src db 'data-src',0
attr_lazy_src db 'data-lazy-src',0
attr_original db 'data-original',0
attr_srcset db 'srcset',0
attr_lazy_set db 'data-srcset',0

; Some sites publish photo.jpg.webp alongside photo.jpg. Request the
; native format, preserving the query and fragment in the working copy.
image_webp_twin:
        mov     rdi,rsi
.scan:
        mov     al,[rdi]
        test    al,al
        jz      .suffix
        cmp     al,'?'
        je      .suffix
        cmp     al,'#'
        je      .suffix
        inc     rdi
        jmp     .scan
.suffix:
        mov     rcx,rdi
        sub     rcx,rsi
        cmp     ecx,10
        jb      .out
        cmp     byte [rdi-5],'.'
        jne     .out
        mov     eax,[rdi-4]
        or      eax,0x20202020
        cmp     eax,'webp'
        jne     .out
        mov     eax,[rdi-9]
        or      eax,0x20202020
        cmp     eax,'.jpg'
        je      .strip
        cmp     eax,'.png'
        je      .strip
        cmp     eax,'.gif'
        je      .strip
        cmp     eax,'jpeg'
        jne     .out
        cmp     byte [rdi-10],'.'
        jne     .out
.strip:
        sub     ecx,5
        push    rdi
.copy:
        mov     al,[rdi]
        mov     [rdi-5],al
        inc     rdi
        test    al,al
        jnz     .copy
        pop     rdi
        sub     rdi,5
.out:
        ret
