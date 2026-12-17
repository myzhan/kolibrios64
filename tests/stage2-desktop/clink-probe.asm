format MS64 COFF
if defined PROVIDER
        public external_function
        public external_name
        section '.data' data readable writeable
        db 42
        section '.rdata' data readable
        db 0
external_name db 'linked',0
        section '.text' code readable executable
        nop
external_function:
        ret
else
        extrn external_function
        extrn external_name
        public _EXPORTS
        section '.data' data readable writeable align 16
_EXPORTS:
        dq external_name,external_function
        dq 0,0
        section '.rdata' data readable
        db 42
        section '.text' code readable executable
        call external_function
end if
