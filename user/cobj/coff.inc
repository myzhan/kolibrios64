; Original programs/develop/cObj walks an EXPORTS table returned by
; syscall 68.19. For cross-built libraries, resolve the name pointers
; in the file itself. No object code is mapped for execution.
coff_load:
        mov     edi,PROCESS_LOAD_FILE     ; also decodes legacy KPCK files
        lea     rsi,[argument]
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     library_error
        mov     r12,rax
        mov     r13,rdx
        mov     qword [coff_scratch],0
        call    coff_read
        mov     ebx,eax
        mov     rsi,[coff_scratch]
        test    rsi,rsi
        jz      .release
        mov     edi,PROCESS_BLOCK_FREE
        mov     eax,SYS_PROCESS
        syscall
.release:
        mov     rsi,r12
        mov     edi,PROCESS_BLOCK_FREE
        mov     eax,SYS_PROCESS
        syscall
        test    ebx,ebx
        js      library_error
        jz      .ok
        lea     rsi,[coff_error]
        mov     edx,coff_error_end-coff_error
        jmp     report_error
.ok:
        xor     edi,edi
        jmp     exit

; R12 = file base, R13 = decoded length, R14 = section headers,
; R15 = symbols. Keep all file-range arithmetic in 64-bit registers.
coff_read:
        cmp     r13,4
        jb      .other
        cmp     dword [r12],0xffff0000
        je      .big
        movzx   eax,word [r12]
        cmp     eax,14ch
        je      .standard
        cmp     eax,8664h
        jne     .other
.standard:
        cmp     r13,20
        jb      .invalid
        cmp     word [r12+16],0           ; no PE optional header
        jne     .invalid
        mov     dword [coff_stride],18
        movzx   ecx,word [r12+2]
        mov     edx,[r12+8]
        mov     r8d,[r12+12]
        mov     r9d,20
        jmp     .headers
.big:
        cmp     r13,56
        jb      .invalid
        cmp     word [r12+4],2
        jne     .invalid
        lea     rsi,[r12+12]
        lea     rdi,[coff_uuid]
        mov     ecx,16
        repe    cmpsb
        jne     .invalid
        mov     rax,[r12+28]
        or      rax,[r12+36]             ; unsupported optional metadata
        jnz     .invalid
        movzx   eax,word [r12+6]
        mov     dword [coff_stride],20
        mov     ecx,[r12+44]
        mov     edx,[r12+48]
        mov     r8d,[r12+52]
        mov     r9d,56
.headers:
        mov     dword [coff_width],4
        mov     dword [coff_kind],6      ; IMAGE_REL_I386_DIR32
        cmp     eax,14ch
        je      .layout
        cmp     eax,8664h
        jne     .invalid
        mov     dword [coff_width],8
        mov     dword [coff_kind],1      ; IMAGE_REL_AMD64_ADDR64
.layout:
        lea     r14,[r12+r9]
        mov     [coff_nsec],ecx
        mov     [coff_nsym],r8d
        imul    rcx,rcx,40
        add     rcx,r9
        cmp     rdx,rcx
        jb      .invalid
        mov     [coff_head],ecx
        lea     r15,[r12+rdx]
        mov     eax,[coff_stride]
        imul    rax,r8
        add     rdx,rax
        lea     rcx,[rdx+4]
        cmp     rcx,r13
        ja      .invalid
        lea     rbp,[r12+rdx]            ; COFF string table
        mov     eax,[rbp]
        cmp     eax,4
        jb      .invalid
        add     rdx,rax
        cmp     rdx,r13
        ja      .invalid
        cmp     eax,4
        je      .reserve
        cmp     byte [rbp+rax-1],0
        jne     .invalid
.reserve:
        ; A zeroed DWORD per possible export cell and a byte per
        ; symbol. Only pages used by the table get physical backing.
        lea     rsi,[r13+r8]
        mov     edi,PROCESS_BLOCK_RESERVE
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     .invalid
        mov     [coff_scratch],rax
        mov     rbx,rax
        lea     rdi,[rbx+r13]
        mov     [coff_primary],rdi
        xor     eax,eax
        mov     [coff_exports],rax
        mov     [coff_alt],rax
        mov     rsi,r15
        mov     r9d,[coff_stride]
        xor     ecx,ecx
.symbol:
        cmp     ecx,[coff_nsym]
        jae     .table
        mov     byte [rdi+rcx],1
        movzx   eax,byte [rsi+r9-1]
        inc     eax
        add     ecx,eax
        cmp     ecx,[coff_nsym]
        ja      .invalid
        imul    rax,r9
        lea     r8,[rsi+rax]             ; skip auxiliary records
        mov     eax,[rsi+12]
        cmp     r9d,20
        je      .index
        movzx   eax,ax
.index:
        test    eax,eax
        jz      .advance
        mov     rax,[rsi]
        test    eax,eax
        jnz     .match
        shr     rax,32
        cmp     eax,4
        jb      .invalid
        mov     edx,[rbp]
        sub     edx,eax
        jbe     .invalid
        cmp     edx,8
        jb      .advance
        mov     r10,[rbp+rax]
        mov     r11,'_EXPORTS'
        cmp     r10,r11
        jne     .long
        cmp     edx,9
        jb      .advance
        cmp     byte [rbp+rax+8],0
        jne     .advance
.long:
        mov     rax,r10
.match:
        mov     rdx,'EXPORTS'
        cmp     rax,rdx
        jne     .alt
        cmp     qword [coff_exports],0
        jne     .invalid
        mov     [coff_exports],rsi
        jmp     .advance
.alt:
        mov     rdx,'_EXPORTS'
        cmp     rax,rdx
        jne     .advance
        cmp     qword [coff_alt],0
        jne     .invalid
        mov     [coff_alt],rsi
.advance:
        mov     rsi,r8
        jmp     .symbol
.table:
        ; The original kernel tries EXPORTS before _EXPORTS.
        mov     rsi,[coff_exports]
        test    rsi,rsi
        cmovz   rsi,[coff_alt]
        test    rsi,rsi
        jz      .invalid
        call    coff_section
        jc      .invalid
        mov     [coff_first],r9d
        add     rdx,r9
        lea     rbp,[r12+rdx]
        sub     ecx,r9d
        shr     ecx,2
        cmp     dword [coff_width],4
        je      .slots
        shr     ecx,1
.slots:
        mov     [coff_slots],ecx
        mov     esi,[r10+24]             ; section's relocation table
        movzx   ecx,word [r10+32]
        test    dword [r10+36],01000000h
        jz      .range
        cmp     ecx,65535
        jne     .invalid
        cmp     esi,[coff_head]
        jb      .invalid
        lea     rax,[rsi+10]
        cmp     rax,r13
        ja      .invalid
        cmp     dword [r12+rsi+4],0
        jne     .invalid
        cmp     word [r12+rsi+8],0
        jne     .invalid
        mov     ecx,[r12+rsi]
        cmp     ecx,65536
        jb      .invalid
        dec     ecx
        add     rsi,10
.range:
        test    ecx,ecx
        jz      .rows
        cmp     esi,[coff_head]
        jb      .invalid
        imul    rax,rcx,10
        add     rax,rsi
        cmp     rax,r13
        ja      .invalid
        add     rsi,r12
        mov     rdi,[coff_primary]
        ; Index unsorted relocations in one pass. Mark conflicts in
        ; individual cells, as unrelated data can follow the sentinel.
.reloc:
        mov     eax,[rsi]
        sub     eax,[coff_first]
        jb      .next
        mov     edx,eax
        shr     eax,2
        mov     r8d,[coff_width]
        cmp     r8d,4
        je      .cell
        shr     eax,1
.cell:
        cmp     eax,[coff_slots]
        jae     .next
        dec     r8d
        test    edx,r8d
        jnz     .bad_cell
        movzx   edx,word [rsi+8]
        cmp     edx,[coff_kind]
        jne     .bad_cell
        mov     edx,[rsi+4]
        cmp     edx,[coff_nsym]
        jae     .bad_cell
        cmp     byte [rdi+rdx],0
        je      .bad_cell
        cmp     dword [rbx+rax*4],0
        jne     .bad_cell
        inc     edx                      ; zero means no relocation
        mov     [rbx+rax*4],edx
        jmp     .next
.bad_cell:
        mov     dword [rbx+rax*4],-1
.next:
        add     rsi,10
        dec     ecx
        jnz     .reloc
.rows:
        xor     r11d,r11d                ; cell index, even for names
        mov     edi,KPCK_FILE_MAX        ; bound repeated aliases
.row:
        cmp     r11d,[coff_slots]
        jae     .invalid
        mov     eax,[rbx+r11*4]
        cmp     dword [coff_width],4
        jne     .wide
        movsxd  r8,dword [rbp+r11*4]
        jmp     .pointer
.wide:
        mov     r8,[rbp+r11*8]
.pointer:
        test    eax,eax
        jnz     .name
        test    r8,r8                    ; only the name must be zero
        jnz     .invalid
        jmp     .output
.name:
        js      .invalid
        lea     edx,[r11+1]
        cmp     edx,[coff_slots]
        jae     .invalid
        cmp     dword [rbx+rdx*4],-1
        je      .invalid
        dec     eax
        imul    eax,[coff_stride]
        lea     rsi,[r15+rax]
        call    coff_section
        jc      .invalid
        add     r9,r8                    ; signed inline addend
        cmp     r9,rcx
        jae     .invalid
        sub     ecx,r9d
        add     rdx,r9
        mov     [rbx+r11*4],edx          ; replace refs with offset,length
        lea     rsi,[r12+rdx]
        xor     edx,edx
.scan:
        test    edi,edi
        jz      .invalid
        dec     edi
        mov     al,[rsi+rdx]
        test    al,al
        jz      .found
        cmp     al,32
        jb      .invalid
        cmp     al,127
        je      .invalid
        inc     edx
        cmp     edx,ecx
        jb      .scan
        jmp     .invalid
.found:
        test    edx,edx
        jz      .invalid
        mov     [rbx+r11*4+4],edx
        add     r11d,2
        jmp     .row
.output:
        ; Validate the entire table before emitting a single name.
        mov     r14d,r11d
        xor     ebp,ebp
.write:
        cmp     ebp,r14d
        jae     .done
        mov     esi,[rbx+rbp*4]
        add     rsi,r12
        mov     edx,[rbx+rbp*4+4]
        call    print
        lea     rsi,[newline]
        mov     edx,1
        call    print
        add     ebp,2
        jmp     .write
.done:
        xor     eax,eax
        ret
.other:
        mov     eax,-1
        ret
.invalid:
        mov     eax,1
        ret

; RSI points to a primary symbol. Return R10 = section, RDX = raw
; offset, RCX = contiguous bytes and R9 = section-relative value.
coff_section:
        mov     eax,[rsi+12]
        cmp     dword [coff_stride],20
        je      .index
        movzx   eax,ax
.index:
        dec     eax
        cmp     eax,[coff_nsec]
        jae     .bad
        imul    rax,rax,40
        lea     r10,[r14+rax]
        mov     edx,[r10+20]
        cmp     edx,[coff_head]
        jb      .bad
        mov     ecx,[r10+16]
        lea     rax,[rcx+rdx]
        cmp     rax,r13
        ja      .bad
        mov     r9d,[rsi+8]
        cmp     r9,rcx
        ja      .bad
        clc
        ret
.bad:
        stc
        ret

coff_uuid db 0c7h,0a1h,0bah,0d1h,0eeh,0bah,0a9h,04bh
          db 0afh,020h,0fah,0f6h,06ah,0a4h,0dch,0b8h
coff_error db 'cObj: invalid COFF library or missing EXPORTS table.',10
coff_error_end:
