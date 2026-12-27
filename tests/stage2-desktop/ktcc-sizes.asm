; Emit two ELF64 references. The host fixture changes their relocation
; kinds to SIZE32 / SIZE64 while keeping fasm2's real symbol indices.
format ELF64
section '.data' writeable align 8
public sizes
extrn payload
sizes:
        dd payload
        dd 0x10203040
        dq payload
