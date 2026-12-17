format MS64 COFF
public _EXPORTS
section '.data' data readable writeable
        dq 0
_EXPORTS:
        dq first_name, entry_point
        dq second_name, 1
        dq 0, 0
section '.rdata' data readable
first_name db 'alpha',0
second_name db 'beta',0
section '.text' code readable executable
entry_point:
        ret
