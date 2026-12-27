; The final successful pass contributes 0xADDRESS qualified.name CRLF.
; The map lives outside the assembler's 32-bit offset space. Grow the
; private block between complete records and reuse it on later passes.
DBG_LIMIT = 64*1024*1024

; ESI points to the numeric value, ECX includes metadata. Preserve the
; assembler's inputs while extracting plain, non-relocatable addresses.
collect_label:
        cmp dword [debug_path],0
        je .return
        cmp dword [debug_size],DBG_LIMIT
        ja .return
        push rax
        push rbx
        push rcx
        push rdx
        push rsi
        push rdi
        push r8
        push r9
        push r10
        push r11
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
        mov r8,rdx                     ; absolute value
        mov r9d,[debug_size]
        add r9,20                      ; 0x, up to 16 digits and CRLF
.parent:
        test ebx,ebx
        jz .done
        cmp byte [r15+rbx+SymbolTree_Foliage.name_kind],NAME_CASEINSENSITIVE
        ja .done
        mov eax,[r15+rbx+SymbolTree_Foliage.name_length]
        test eax,eax
        jz .done
        lea r9,[r9+rax+1]              ; each part has a space or dot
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
        cmp r9,DBG_LIMIT
        ja .overflow
        mov edx,[debug_capacity]
        cmp r9d,edx
        jbe .ready
        test edx,edx
        jnz .grow
        mov edx,32768
.grow:
        add edx,edx
        cmp edx,r9d
        jb .grow
        mov rsi,[debug_area]
        mov edi,PROCESS_BLOCK_RESIZE
        mov eax,10
        push rdx
        syscall
        pop rdx
        test rax,rax
        jle .overflow
        mov [debug_area],rax
        mov [debug_capacity],edx
.ready:
        mov edi,[debug_size]
        add rdi,[debug_area]
        mov rdx,r8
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
        mov esi,[r15+rbx+SymbolTree_Foliage.name_data]
        add rsi,r15
        rep movsb
        mov al,'.'
        cmp rsp,rbp
        jne .name
        mov ax,0a0dh
        stosw
        sub rdi,[debug_area]
        mov [debug_size],edi
        jmp .done
.overflow:
        mov dword [debug_size],-1
.done:
        mov rsp,rbp
        pop rbp
        pop r11
        pop r10
        pop r9
        pop r8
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
        cmp dword [debug_size],DBG_LIMIT
        ja .failed
        mov edx,[debug_path]
        call create
        jc .failed
        ; The normal engine writer accepts an offset from R15. Here
        ; use the native pointer and the same staged file transaction.
        mov rsi,[debug_area]
        mov edx,[debug_size]
        test edx,edx
        jz .commit
        mov edi,7
        mov eax,11
        syscall
        test rax,rax
        jns .commit
        mov dword [staging],-1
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
