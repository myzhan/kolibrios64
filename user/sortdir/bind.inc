; Bind the comparison function once, keeping the library mapped for the
; lifetime of the process. Older SORT images lack the long-name extension.
include '../common/library.inc'
bind_sort_utf8:
        push    rdi
        mov     edi,PROCESS_LIBRARY_OPEN
        lea     rsi,[sort_module]
        mov     eax,10
        syscall
        test    rax,rax
        js      .local
        push    rax
        mov     rsi,rax
        mov     edi,PROCESS_LIBRARY_RESOLVE_NAME
        lea     rdx,[sort_export]
        mov     eax,10
        syscall
        pop     rsi
        test    rax,rax
        jg      .done
        mov     edi,PROCESS_LIBRARY_CLOSE
        mov     eax,10
        syscall
.local:
        xor     eax,eax
.done:
        pop     rdi
        ret
sort_module db '/LIB/SORT.K64',0
sort_export db 'CompareUTF8',0
