; A completed HTTP response replaces the selected destination atomically.
; Downloader supplies its own begin callback for collision-free output names.
if ~ defined HTTP_CUSTOM_FILE_BEGIN
http_output_begin:
        lea     rsi, [destination]
        xor     edx, edx
        mov     edi, 6
        mov     eax, 11
        syscall
        ret
end if

http_output_write:
        mov     edi, 7
        jmp     http_file_mutate
if ~ defined HTTP_CUSTOM_FILE_COMMIT
http_output_commit:
        mov     edi, 8
        jmp     http_file_mutate
end if
http_output_abort:
        mov     edi, 9
http_file_mutate:
        mov     eax, 11
        syscall
        ret
