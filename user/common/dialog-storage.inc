; Include in private writable storage. A decimal writer handle follows
; the six-byte prefix. Filtered requests append a space and extensions.
FILE_DIALOG_LONG = 1
dialog_pid rq 1
dialog_reader rq 1
dialog_arg rb 32
if defined FILE_DIALOG_FILTERED
        rb 256
end if
dialog_path rb 4096
