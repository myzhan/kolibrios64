; Stock generator, using the timestamp counter and its evolving seed.
random_below:
        rdtsc
        xor     eax, edx
        not     eax
        mov     edx, [seed]
        ror     edx, 3
        xor     edx, 0xdeadbeef
        add     edx, eax
        mov     [seed], edx
        add     eax, edx
        xor     edx, edx
        div     ecx
        mov     eax, edx
        ret
