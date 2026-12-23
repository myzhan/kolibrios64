; The final successful pass contributes 0xADDRESS qualified.name CRLF.
; The UI has finished growing before this scratch area, below engine state.
DBG_CAPACITY = 0x80000
virtual at 0x6b8000
debug_text rb DBG_CAPACITY
assert $ <= 0x738000
end virtual

; ESI points to the numeric value, ECX includes metadata. Preserve the
; assembler's inputs while extracting plain, non-relocatable addresses.
collect_label:
        cmp dword [debug_path],0
        je .return
        cmp dword [debug_size],DBG_CAPACITY
        ja .return
        push rax
        push rbx
        push rcx
        push rdx
        push rsi
        push rdi
        push rbp
        mov rbp,rsp
        mov esi,esi
        add rsi,r15
        mov eax,[rsi]
        lea edx,[rax+8]
        cmp ecx,edx
        jb .done
        cmp eax,9
        ja .done
        cmp dword [rsi+4+rax],0
        jne .done
        test eax,eax
        jz .zero
        test byte [rsi+3+rax],80h
        jnz .done
        cmp eax,9
        jb .read
        cmp byte [rsi+12],0
        jne .done
        dec eax
.read:
        xor edx,edx
.byte:
        shl rdx,8
        mov dl,[rsi+3+rax]
        dec eax
        jnz .byte
        jmp .branch
.zero:
        xor edx,edx
.branch:
        mov ebx,[label_leaf]
        test ebx,ebx
        jz .done
        mov ebx,[r15+rbx+SymbolTree_Leaf.branch]
        mov ecx,128
        mov edi,[debug_size]
        lea rdi,[r15+rdi+debug_text]
        lea r8,[r15+debug_text+DBG_CAPACITY]
        lea rax,[rdi+21]
        cmp rax,r8
        ja .overflow
.parent:
        test ebx,ebx
        jz .done
        cmp byte [r15+rbx+SymbolTree_Foliage.name_kind],NAME_CASEINSENSITIVE
        ja .done
        mov eax,[r15+rbx+SymbolTree_Foliage.name_length]
        test eax,eax
        jz .done
        push rbx
        mov ebx,[r15+rbx+SymbolTree_Foliage.root]
        cmp ebx,[root_namespace]
        je .address
        test ebx,ebx
        jz .done
        test byte [r15+rbx+SymbolTree_Root.attributes],SYMTREE_LOCAL
        jnz .done
        mov ebx,[r15+rbx+SymbolTree_Root.parent_branch]
        dec ecx
        jnz .parent
        jmp .overflow
.address:
        mov ax,'0x'
        stosw
        bsr rcx,rdx
        jnz .digits
        xor ecx,ecx
.digits:
        and ecx,-4
        lea rsi,[hex_digits]
.hex:
        mov rax,rdx
        shr rax,cl
        and eax,15
        mov al,[rsi+rax]
        stosb
        sub ecx,4
        jns .hex
        mov al,' '
.name:
        stosb
        pop rbx
        mov ecx,[r15+rbx+SymbolTree_Foliage.name_length]
        lea rax,[rdi+rcx+2]
        cmp rax,r8
        ja .overflow
        mov esi,[r15+rbx+SymbolTree_Foliage.name_data]
        add rsi,r15
        rep movsb
        mov al,'.'
        cmp rsp,rbp
        jne .name
        mov ax,0a0dh
        stosw
        sub edi,debug_text
        mov [debug_size],edi
        jmp .done
.overflow:
        mov dword [debug_size],-1
.done:
        mov rsp,rbp
        pop rbp
        pop rdi
        pop rsi
        pop rdx
        pop rcx
        pop rbx
        pop rax
.return:
        ret
hex_digits db '0123456789ABCDEF'

; Reuse the engine's staged file writer. A failed sidecar never replaces
; the previous map with a truncated one.
save_labels:
        cmp dword [debug_size],DBG_CAPACITY
        ja .failed
        mov edx,[debug_path]
        call create
        jc .failed
        mov ecx,[debug_size]
        test ecx,ecx
        jz .commit
        mov edx,debug_text
        call write
.commit:
        mov ebx,0x7ffffffe
        call close
        cmp [output_failures],0
        jne .failed
        clc
        ret
.failed:
        stc
        ret
