format ELF64
section '.text' executable
public setjmp
public longjmp
; An explicit SETJMP.O can follow -lc. Its strong definitions take priority.
if defined K64_ARCHIVE_CONTEXT
        namespace ELF
                repeat 2
                        store STT_FUNC + STB_WEAK shl 4 at symbol_table : Elf64_Sym.st_info + (SYMBOL_INDEX - %) * sizeof Elf64_Sym
                end repeat
        end namespace
end if
include 'setjmp.inc'
