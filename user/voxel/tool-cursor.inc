; Shared by VoxelEditor and LogEl. Load each original 32x32 image once.
virtual at demo_rw + (demo_initial_end - demo_initial)
align 8
tool_handles rq 4
assert $ <= 0x1007fc000
end virtual
tool_cursor:
        xor     esi,esi
        cmp     edi,4
        jae     .apply
        lea     rax,[tool_handles]
        mov     ecx,edi
        lea     r10,[rax+rcx*8]
        mov     rsi,[r10]
        test    rsi,rsi
        jnz     .apply
        shl     ecx,12
        lea     rsi,[cursors]
        add     rsi,rcx
        mov     edx,0x09090000 or CURSOR_LOAD_INDIRECT
        cmp     edi,2
        jne     .load
        mov     edx,0x0f090000 or CURSOR_LOAD_INDIRECT
.load:
        mov     edi,SYSTEM_CURSOR_LOAD
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .out
        mov     [r10],rax
        mov     rsi,rax
.apply:
        mov     edi,SYSTEM_CURSOR_SELECT
        mov     eax,SYS_SYSTEM
        syscall
.out:
        ret
