; 3D Studio mesh and binary STL import. Each 3DS mesh has its own index base.
; RSI = file start, ECX = file length. EAX = 1 iff a drawable mesh was read.
read_model:
        mov     dword [vertex_count], 0
        mov     dword [face_count], 0
        cmp     ecx, 6
        jb      .fail
        lea     rdi, [rsi+rcx]
        cmp     word [rsi], 0x4d4d
        jne     .other
        cmp     ecx, [rsi+2]
        jne     .fail
        mov     ebx, 0x3d3d
        add     rsi, 6
        call    chunk_list
        jmp     .check
.other:
        cmp     ecx, 84
        jb      .text
        mov     eax, [rsi+80]
        imul    rax, rax, 50
        add     rax, 84
        cmp     rax, rcx
        jne     .text
        call    binary_stl
        jmp     .check
.text:
        cmp     dword [rsi], 'soli'
        jne     .asc
        cmp     byte [rsi+4], 'd'
        jne     .asc
        call    ascii_stl
        jmp     .check
.asc:
        call    read_asc
.check:
        test    eax, eax
        jz      .fail
        cmp     dword [vertex_count], 0
        je      .fail
        cmp     dword [face_count], 0
        je      .fail
        mov     eax, 1
        ret
.fail:
        xor     eax, eax
        ret

; RSI..RDI is a list of sibling chunks. RBX identifies the allowed child.
; Recursion follows the three container types so arbitrary nesting is skipped.
chunk_list:
.next:
        cmp     rsi, rdi
        je      .ok
        lea     rax, [rsi+6]
        cmp     rax, rdi
        ja      .fail
        mov     ecx, [rsi+2]
        cmp     ecx, 6
        jb      .fail
        lea     rdx, [rsi+rcx]
        cmp     rdx, rdi
        ja      .fail
        movzx   eax, word [rsi]
        cmp     eax, ebx
        je      .child
        mov     rsi, rdx
        jmp     .next
.child:
        push    rdi
        push    rdx
        push    rbx
        mov     rdi, rdx
        add     rsi, 6
        cmp     ebx, 0x4100
        je      .mesh
        cmp     ebx, 0x4000
        je      .name
        mov     ebx, 0x4000
        jmp     .descend
.name:
        cmp     rsi, rdi
        jae     .bad_name
        lodsb
        test    al, al
        jnz     .name
        mov     ebx, 0x4100
.descend:
        call    chunk_list
        jmp     .resume
.mesh:
        call    mesh_chunks
        jmp     .resume
.bad_name:
        xor     eax, eax
.resume:
        pop     rbx
        pop     rsi
        pop     rdi
        test    eax, eax
        jnz     .next
.fail:
        xor     eax, eax
        ret
.ok:
        mov     eax, 1
        ret

; Locate the two mesh streams first, so face and vertex chunks may be reordered.
mesh_chunks:
        xor     r8d, r8d
        xor     r9d, r9d
.scan:
        cmp     rsi, rdi
        je      .import
        lea     rax, [rsi+6]
        cmp     rax, rdi
        ja      .fail
        mov     ecx, [rsi+2]
        cmp     ecx, 6
        jb      .fail
        lea     rdx, [rsi+rcx]
        cmp     rdx, rdi
        ja      .fail
        movzx   eax, word [rsi]
        cmp     eax, 0x4110
        je      .positions
        cmp     eax, 0x4120
        jne     .next
        test    r9, r9
        jnz     .fail
        lea     r9, [rsi+6]
        mov     r11, rdx
        jmp     .next
.positions:
        test    r8, r8
        jnz     .fail
        lea     r8, [rsi+6]
        mov     r10, rdx
.next:
        mov     rsi, rdx
        jmp     .scan
.import:
        test    r9, r9
        jz      .ok                  ; dummy/empty object
        test    r8, r8
        jz      .fail
        lea     rsi, [r8+2]
        cmp     rsi, r10
        ja      .fail
        movzx   ebp, word [r8]
        imul    eax, ebp, 12
        add     rax, rsi
        cmp     rax, r10
        ja      .fail
        mov     edx, [vertex_count]
        lea     eax, [rdx+rbp]
        cmp     eax, MAX_VERTICES
        ja      .fail
        mov     [vertex_count], eax
        mov     eax, edx
        shl     eax, 4
        lea     rdi, [vertices]
        add     rdi, rax
        mov     ecx, ebp
        jrcxz   .faces
.copy:
        movsq
        movsd
        add     rdi, 4
        loop    .copy
.faces:
        lea     rsi, [r9+2]
        cmp     rsi, r11
        ja      .fail
        movzx   ecx, word [r9]
        lea     rax, [rsi+rcx*8]
        cmp     rax, r11
        ja      .fail
        mov     eax, [face_count]
        lea     ebx, [rax+rcx]
        cmp     ebx, MAX_FACES
        ja      .fail
        mov     [face_count], ebx
        imul    eax, 12
        lea     rdi, [faces]
        add     rdi, rax
        jrcxz   .ok
.triangle:
        repeat 3
                movzx   eax, word [rsi]
                add     rsi, 2
                cmp     eax, ebp
                jae     .fail
                add     eax, edx
                stosd
        end repeat
        add     rsi, 2
        loop    .triangle
.ok:
        mov     eax, 1
        ret
.fail:
        xor     eax, eax
        ret

binary_stl:
        mov     ecx, [rsi+80]
        cmp     ecx, MAX_VERTICES/3
        ja      .fail
        mov     [face_count], ecx
        lea     eax, [rcx+rcx*2]
        mov     [vertex_count], eax
        add     rsi, 84
        lea     rdi, [vertices]
        lea     r8, [faces]
        xor     edx, edx
        test    ecx, ecx
        jz      .fail
.face:
        add     rsi, 12              ; normals are recomputed from geometry
        repeat 3
                movsq
                movsd
                add     rdi, 4
                mov     [r8], edx
                inc     edx
                add     r8, 4
        end repeat
        add     rsi, 2
        loop    .face
        mov     eax, 1
        ret
.fail:
        xor     eax, eax
        ret
