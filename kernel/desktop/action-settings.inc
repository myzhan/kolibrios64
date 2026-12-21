; Desktop settings have a fixed header followed by entries with
; an optional fixed prefix and two NUL-terminated fields (path, argument).
; Copy only live strings. Never truncate a target or turn a malformed
; unterminated v1 field into a valid path by adding zero padding.
; RSI source, RDI destination in kernel storage. Both buffers are distinct.
macro desktop_action_copy proc_name, src_magic, dst_magic, src_width, dst_width, prefix_size, max_items, header_size:16
proc_name:
        cmp     dword [rsi],src_magic
        jne     .invalid
if header_size = 8
        mov     r9d,[rsi+ICONS_COUNT]
        cmp     r9d,max_items
        ja      .invalid
else if prefix_size
        mov     r9d,[rsi+DOCK_COUNT]
        lea     eax,[r9d-1]
        cmp     eax,max_items-1
        ja      .invalid
else
        mov     r9d,max_items
end if
        mov     r8,rdi
        mov     ecx,(header_size+max_items*(prefix_size+2*dst_width))/8
        xor     eax,eax
        rep     stosq
        mov     rdi,r8
        mov     ecx,header_size/8
        rep     movsq
        mov     dword [r8],dst_magic
        test    r9d,r9d
        jz      .done
.item:
if prefix_size
        mov     ecx,prefix_size
        rep     movsb
end if
        mov     r10d,2
.field:
        xor     ecx,ecx
.copy:
        mov     al,[rsi+rcx]
        mov     [rdi+rcx],al
        test    al,al
        jz      .next
        inc     ecx
if src_width < dst_width
        cmp     ecx,src_width
        jb      .copy
else
        cmp     ecx,dst_width
        jb      .copy
        mov     eax,FS_EOVERFLOW
        ret
end if
.invalid:
        mov     eax,APP_EINVAL
        ret
.next:
        add     rsi,src_width
        add     rdi,dst_width
        dec     r10d
        jnz     .field
        dec     r9d
        jnz     .item
.done:
        xor     eax,eax
        ret
end macro
