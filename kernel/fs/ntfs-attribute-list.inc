; Attribute list scratch for one file or directory operation.
; The MFT bootstrap has independent state.
NTFS_MAX_ATTRIBUTE_LIST = 256 * 1024

; The base file record is already loaded in fs_ntfs_record.
; RCX file reference, R8D nonzero for a data read rather than metadata.
; EAX status, RDX primary unnamed data attribute (zero when absent).
fs_ntfs_file_data:
        fs_enter
        mov     r12,rcx
        mov     [fs_ntfs_selected_ref],rcx
        mov     r13d,r8d
        mov     dword [fs_ntfs_list_bytes],0
        lea     rcx,[fs_ntfs_record]
        mov     edx,NTFS_DATA
        xor     r8d,r8d
        call    fs_ntfs_attribute
        test    eax,eax
        jnz     .out
        mov     rbx,rdx
        test    rbx,rbx
        jz      .list
        test    r13d,r13d
        jz      .local
        cmp     byte [rbx+8],0
        je      .local
.list:
        mov     rcx,r12
        lea     rdx,[fs_ntfs_record]
        call    fs_ntfs_load_attribute_list
        test    eax,eax
        jnz     .out
        cmp     dword [fs_ntfs_list_bytes],0
        je      .local
        xor     ecx,ecx
        lea     rdx,[fs_ntfs_data_first]
        mov     r8d,NTFS_DATA
        xor     r9d,r9d
        call    fs_ntfs_list_find
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jnz     .out
        ; A local data attribute must be named in its file's list.
        test    rbx,rbx
        jnz     .invalid
        jmp     .out
.local:
        mov     rdx,rbx
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
        xor     edx,edx
.out:
        fs_leave
        ret

; RCX reference, RDX checked base record. The ready list is optional.
fs_ntfs_load_attribute_list:
        fs_enter
        mov     r12,rcx
        mov     rdi,rdx
        mov     [fs_ntfs_list_record],rdx
        mov     dword [fs_ntfs_list_bytes],0
        mov     rcx,rdx
        mov     edx,NTFS_ATTRIBUTE_LIST
        xor     r8d,r8d
        call    fs_ntfs_attribute
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .out
        mov     rbp,rdx
        cmp     word [rbp+12],0
        jne     .invalid
        mov     rcx,rdx
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        cmp     rdx,26
        jb      .invalid
        cmp     rdx,NTFS_MAX_ATTRIBUTE_LIST
        ja      .unsupported
        cmp     byte [rbp+8],0
        je      .load
        cmp     [rbp+56],rdx
        jne     .invalid
.load:
        mov     r13,rdx
        mov     rcx,rbp
        lea     rdx,[fs_ntfs_attr_list]
        mov     r8,r13
        xor     r9d,r9d
        call    fs_ntfs_attr_read
        test    eax,eax
        jnz     .out
        shl     r12,16
        shr     r12,16
        movzx   eax,word [rdi+16]
        test    eax,eax
        jz      .invalid
        shl     rax,48
        or      r12,rax
        mov     [fs_ntfs_list_base],r12
        mov     [fs_ntfs_list_bytes],r13d
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        fs_leave
        ret

; RCX desired VCN, RDX scratch for an extension FILE record.
; R8D attribute type, R9D 0 for unnamed or 1 for $I30.
; Verify the selected instance, its extent and the extension's owner.
fs_ntfs_list_find:
        fs_enter
        sub     rsp,16
        mov     [rsp+32],r8d
        mov     [rsp+36],r9d
        mov     qword [rsp+40],-1       ; beginning of the next extent
        mov     r12,rcx
        mov     rdi,rdx
        lea     rsi,[fs_ntfs_attr_list]
        mov     eax,[fs_ntfs_list_bytes]
        lea     r13,[rsi+rax]
        xor     ebx,ebx                ; selected list entry
        mov     r14,-1                 ; previous matching LowestVcn
.next:
        cmp     rsi,r13
        je      .selected
        lea     rax,[rsi+4]
        cmp     rax,r13
        ja      .invalid
        cmp     dword [rsi],-1
        je      .terminator
        lea     rax,[rsi+26]
        cmp     rax,r13
        ja      .invalid
        movzx   ebp,word [rsi+4]
        cmp     ebp,26
        jb      .invalid
        test    ebp,7
        jnz     .invalid
        lea     rax,[rsi+rbp]
        cmp     rax,r13
        ja      .invalid
        movzx   eax,byte [rsi+6]
        test    eax,eax
        jz      .unnamed
        movzx   edx,byte [rsi+7]
        cmp     edx,26
        jb      .invalid
        lea     ecx,[rdx+rax*2]
        cmp     ecx,ebp
        ja      .invalid
        cmp     dword [rsp+36],NTFS_INDEX_NAME
        jne     .advance
        cmp     eax,4
        jne     .advance
        mov     rax,0x0030003300490024
        cmp     [rsi+rdx],rax
        jne     .advance
        jmp     .type
.unnamed:
        cmp     dword [rsp+36],0
        jne     .advance
.type:
        mov     edx,[rsp+32]
        cmp     [rsi],edx
        jne     .advance
        mov     rax,[rsi+8]
        test    rax,rax
        js      .invalid
        cmp     r14,-1
        je      .first
        cmp     rax,r14
        jbe     .invalid
        jmp     .candidate
.first:
        test    rax,rax
        jnz     .invalid
.candidate:
        mov     r14,rax
        cmp     rax,r12
        ja      .after
        mov     rbx,rsi
        jmp     .advance
.after:
        cmp     qword [rsp+40],-1
        jne     .advance
        mov     [rsp+40],rax
.advance:
        add     rsi,rbp
        jmp     .next
.terminator:
        ; Also accept a conventional $END followed by zero padding.
        cmp     rax,r13
        je      .selected
        cmp     byte [rax],0
        jne     .invalid
        inc     rax
        jmp     .terminator
.selected:
        xor     edx,edx
        xor     eax,eax
        test    rbx,rbx
        jz      .out
        mov     rcx,[rbx+16]
        mov     [fs_ntfs_selected_ref],rcx
        mov     rax,rcx
        shr     rax,48
        test    eax,eax
        jz      .invalid
        cmp     rcx,[fs_ntfs_list_base]
        jne     .extension
        mov     r15,[fs_ntfs_list_record]
        jmp     .attribute
.extension:
        mov     r15,rdi
        mov     rdx,rdi
        mov     r8,[fs_ntfs_list_base]
        call    fs_ntfs_get_record_checked
        test    eax,eax
        jnz     .invalid
.attribute:
        mov     rcx,r15
        mov     edx,[rsp+32]
        mov     r8d,[rsp+36]
        movzx   r9d,word [rbx+24]
        call    fs_ntfs_attribute_instance
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     rax,[rbx+8]
        cmp     byte [rdx+8],0
        je      .resident
        cmp     rax,[rdx+16]
        jne     .invalid
        cmp     r12,[rdx+24]
        ja      .invalid
        mov     rcx,[rsp+40]
        cmp     rcx,-1
        je      .ok
        dec     rcx
        cmp     [rdx+24],rcx
        jne     .invalid
        jmp     .ok
.resident:
        or      rax,r12
        jnz     .invalid
        cmp     qword [rsp+40],-1
        jne     .invalid
.ok:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
        xor     edx,edx
.out:
        add     rsp,16
        fs_leave
        ret
