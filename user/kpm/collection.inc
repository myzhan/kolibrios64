; Generated native x86-64 assembly.
load_collection_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call kpm_read_catalog
        mov rsi, qword[key_collection]
        mov rdi, rax
        call _ZN10XmlElement4findEPS_PKc
        test rax, rax
        je kpm_cpp_LBB0_1
        mov r14, rax
        push 24
        pop rdi
        call catalog_alloc
        test rax, rax
        je kpm_cpp_LBB0_1
        mov rbx, rax
        and qword[rax + 16], 0
        and dword[package_id], 0
        mov qword[rax], rax
        mov qword[rax + 8], rax
        mov rsi, qword[key_package]
        mov rdi, r14
        call _ZNK10XmlElement17FirstChildElementEPKc
        mov r15, rax
        push 104
        pop r14
kpm_cpp_LBB0_5:
        test r15, r15
        je kpm_cpp_LBB0_2
        mov rdi, r14
        call catalog_alloc
        test rax, rax
        je kpm_cpp_LBB0_1
        mov r13, rax
        add rax, 16
        mov qword[r13 + 16], rax
        mov qword[r13 + 24], rax
        mov eax, dword[package_id]
        lea ecx, [rax + 1]
        mov dword[package_id], ecx
        mov dword[r13 + 32], eax
        mov rsi, qword[key_name]
        mov rdi, r15
        call _ZNK10XmlElement9AttributeEPKc
        mov qword[r13 + 40], rax
        mov rsi, qword[key_version]
        mov rdi, r15
        call _ZNK10XmlElement9AttributeEPKc
        mov qword[r13 + 48], rax
        mov rsi, qword[key_group]
        mov rdi, r15
        call _ZNK10XmlElement9AttributeEPKc
        mov qword[r13 + 56], rax
        mov rsi, qword[key_description]
        mov rdi, r15
        call _ZNK10XmlElement17FirstChildElementEPKc
        test rax, rax
        je kpm_cpp_LBB0_1
        mov r12, rax
        mov rsi, qword[key_description]
        mov rdi, rax
        call _ZNK10XmlElement18NextSiblingElementEPKc
        test rax, rax
        jne kpm_cpp_LBB0_1
        mov rsi, qword[key_title]
        mov rdi, r12
        call _ZNK10XmlElement9AttributeEPKc
        mov qword[r13 + 72], rax
        mov rsi, qword[key_release]
        mov rdi, r15
        call _ZNK10XmlElement17FirstChildElementEPKc
        test rax, rax
        je kpm_cpp_LBB0_1
        mov r12, rax
        mov rsi, qword[key_release]
        mov rdi, rax
        call _ZNK10XmlElement18NextSiblingElementEPKc
        test rax, rax
        jne kpm_cpp_LBB0_1
        mov rsi, qword[key_file]
        mov rdi, r12
        call _ZNK10XmlElement9AttributeEPKc
        mov qword[r13 + 64], rax
        mov rdi, r12
        lea rsi, [kpm_cpp_L_str_9]
        call _ZNK10XmlElement9AttributeEPKc
        mov qword[r13 + 80], rax
        mov rdi, r12
        lea rsi, [kpm_cpp_L_str_10]
        call _ZNK10XmlElement9AttributeEPKc
        mov qword[r13 + 88], rax
        mov rdi, r12
        lea rsi, [kpm_cpp_L_str_11]
        call _ZNK10XmlElement9AttributeEPKc
        mov qword[r13 + 96], rax
        mov rax, qword[rbx + 8]
        mov qword[rbx + 8], r13
        mov qword[r13], rbx
        mov qword[r13 + 8], rax
        mov qword[rax], r13
        mov rsi, qword[key_package]
        mov rdi, r15
        call _ZNK10XmlElement18NextSiblingElementEPKc
        mov r15, rax
        jmp kpm_cpp_LBB0_5
kpm_cpp_LBB0_1:
        xor ebx, ebx
kpm_cpp_LBB0_2:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZNK10XmlElement17FirstChildElementEPKc:
        push rbp
        mov rbp, rsp
        mov rdi, qword[rdi + 32]
        pop rbp
        jmp _ZN10XmlElement4findEPS_PKc
        align 2, 0x90
_ZNK10XmlElement9AttributeEPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15, rsi
        mov r14, rdi
        push -1
        pop r12
        xor ebx, ebx
        xor ecx, ecx
kpm_cpp_LBB2_1:
        movsxd rax, dword[r14 + 24]
        inc r12
        cmp r12, rax
        jge kpm_cpp_LBB2_4
        lea r13, [rcx + 24]
        mov rax, qword[r14 + 16]
        mov rdi, qword[rax + rcx]
        mov esi, dword[rax + rcx + 8]
        mov rdx, r15
        call _ZN10XmlElement7matchesE4WordPKc
        mov rcx, r13
        test al, al
        je kpm_cpp_LBB2_1
        mov rax, qword[r14 + 16]
        mov rbx, qword[rax + r13 - 8]
kpm_cpp_LBB2_4:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZNK10XmlElement18NextSiblingElementEPKc:
        push rbp
        mov rbp, rsp
        mov rdi, qword[rdi + 40]
        pop rbp
        jmp _ZN10XmlElement4findEPS_PKc
        align 2, 0x90
_ZN10XmlElement4findEPS_PKc:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rsi
        mov rbx, rdi
kpm_cpp_LBB4_1:
        test rbx, rbx
        je kpm_cpp_LBB4_4
        mov rdi, qword[rbx]
        mov esi, dword[rbx + 8]
        mov rdx, r14
        call _ZN10XmlElement7matchesE4WordPKc
        test al, al
        jne kpm_cpp_LBB4_4
        mov rbx, qword[rbx + 40]
        jmp kpm_cpp_LBB4_1
kpm_cpp_LBB4_4:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN10XmlElement7matchesE4WordPKc:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test esi, esi
        mov ecx, 0
        cmovg ecx, esi
kpm_cpp_LBB5_1:
        cmp rcx, rax
        je kpm_cpp_LBB5_4
        mov r8b, byte[rdi + rax]
        lea r9, [rax + 1]
        cmp r8b, byte[rdx + rax]
        mov rax, r9
        je kpm_cpp_LBB5_1
        xor eax, eax
        jmp kpm_cpp_LBB5_5
kpm_cpp_LBB5_4:
        movsxd rax, esi
        cmp byte[rdx + rax], 0
        sete al
kpm_cpp_LBB5_5:
        pop rbp
        ret
kpm_cpp_L_str:
        db 99,111,108,108,101,99,116,105,111,110,0
        align 8
key_collection:
        dq kpm_cpp_L_str
kpm_cpp_L_str_1:
        db 112,97,99,107,97,103,101,0
        align 8
key_package:
        dq kpm_cpp_L_str_1
kpm_cpp_L_str_2:
        db 110,97,109,101,0
        align 8
key_name:
        dq kpm_cpp_L_str_2
kpm_cpp_L_str_3:
        db 118,101,114,115,105,111,110,0
        align 8
key_version:
        dq kpm_cpp_L_str_3
kpm_cpp_L_str_4:
        db 103,114,111,117,112,0
        align 8
key_group:
        dq kpm_cpp_L_str_4
kpm_cpp_L_str_5:
        db 100,101,115,99,114,105,112,116,105,111,110,0
        align 8
key_description:
        dq kpm_cpp_L_str_5
kpm_cpp_L_str_6:
        db 116,105,116,108,101,0
        align 8
key_title:
        dq kpm_cpp_L_str_6
kpm_cpp_L_str_7:
        db 114,101,108,101,97,115,101,0
        align 8
key_release:
        dq kpm_cpp_L_str_7
kpm_cpp_L_str_8:
        db 102,105,108,101,0
        align 8
key_file:
        dq kpm_cpp_L_str_8
kpm_cpp_L_str_9:
        db 112,97,116,104,0
kpm_cpp_L_str_10:
        db 115,105,122,101,0
kpm_cpp_L_str_11:
        db 99,114,99,51,50,0
virtual at kpm_cpp_bss
        align 4
package_id:
        dd 0
assert $-kpm_bss <= 262144
end virtual
