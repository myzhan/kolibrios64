; Native port of programs/develop/libraries/sorter/sort.asm.
; The heap lives in the supplied CP866 records, avoiding a mutable global
; pointer table in a process that may sort several directories concurrently.
use64
include '../common/library.inc'
include '../common/dirent.inc'
org 0
        dq LIBRARY_V2_MAGIC
        dd image_end,5,image_end,image_end,0,code_start
        dd start,szStart
        dd version,szVersion
        dd sort_dir,szSortDir
        dd strcmpi,szStrcmpi
        dd sort_compare_utf8,szCompareUTF8
szCompareUTF8 db 'CompareUTF8',0
szStart db 'START',0
szVersion db 'version',0
szSortDir db 'SortDir',0
szStrcmpi db 'strcmpi',0
code_start:
start:  xor     eax,eax
        ret
version dd 0x00010001

; Compile the original START case-folding table into the read-only image.
tolower_table:
repeat 256
        letter = %-1
        if (letter >= 'A' & letter <= 'Z') | (letter >= 0x80 & letter <= 0x8f)
                db letter+0x20
        else if letter >= 0x90 & letter <= 0x9f
                db letter+0x50
        else if letter = 0xf0
                db 0xf1
        else
                db letter
        end if
end repeat

; System V strcmpi(RDI, RSI), NUL-terminated CP866. EAX is the difference
; of the first unequal folded bytes. CF and ZF also match the old export.
strcmpi:
        lea     r8,[rip+tolower_table-.next]
.next:
        movzx   eax,byte [rdi]
        movzx   edx,byte [rsi]
        movzx   eax,byte [r8+rax]
        movzx   edx,byte [r8+rdx]
        inc     rdi
        inc     rsi
        cmp     eax,edx
        jne     .done
        test    eax,eax
        jnz     .next
.done:
        sub     eax,edx
        ret

; int SortDir(BDFE *entries, unsigned count, unsigned mode)
; Mode pairs 0/2/4/6/10/12 and the reverse orders have the original
; meanings. Modes 8 and 9 are the two no-op slots in compare_fns.
sort_dir:
        cmp     edx,13
        ja      .error
        mov     eax,edx
        and     eax,-2
        cmp     eax,8
        je      .ok
        test    esi,esi
        jz      .ok
        test    rdi,rdi
        jz      .error
        mov     r8,rdi
        mov     r9d,esi
        xor     eax,eax
        cld
.validate:
        cmp     dword [r8+BDFE_ENCODING],BDFE_CP866
        ja      .error
        lea     rdi,[r8+BDFE_NAME]
        mov     ecx,BDFE_OEM_SIZE-BDFE_NAME
        repne scasb
        jne     .error
        add     r8,BDFE_OEM_SIZE
        dec     r9d
        jnz     .validate
        push    rbx
        push    rbp
        push    r12
        push    r13
        push    r14
        push    r15
        mov     r14d,esi
        imul    rax,r14,BDFE_OEM_SIZE
        sub     r8,rax
        mov     r12,r8
        mov     r13d,edx
        mov     r15d,esi
        shr     r15d,1
.build:
        test    r15d,r15d
        jz      .drain
        dec     r15d
        mov     ebx,r15d
        call    .restore
        jmp     .build
.drain:
        dec     r14d
        jz      .done
        xor     ebx,ebx
        mov     ebp,r14d
        call    .exchange
        call    .restore
        jmp     .drain
.done:
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbp
        pop     rbx
.ok:    xor     eax,eax
        ret
.error: mov     eax,1
        ret

; Original .restore and .exchange, zero-based. Swap whole records in
; place. r14d is the active heap count. ebx and ebp hold array indices.
.restore:
        mov     eax,r14d
        shr     eax,1
        cmp     ebx,eax
        jae     .return
        lea     ebp,[rbx+rbx+1]
        lea     edi,[rbp+1]
        cmp     edi,r14d
        jae     .chosen
        mov     esi,ebp
        call    .compare
        test    eax,eax
        jle     .chosen
        inc     ebp
.chosen:
        mov     edi,ebp
        mov     esi,ebx
        call    .compare
        test    eax,eax
        jle     .return
        call    .exchange
        mov     ebx,ebp
        jmp     .restore
.return:
        ret
.exchange:
        imul    rdi,rbp,BDFE_OEM_SIZE
        imul    rsi,rbx,BDFE_OEM_SIZE
        add     rdi,r12
        add     rsi,r12
        mov     ecx,BDFE_OEM_SIZE/8
.swap:
        mov     rax,[rdi]
        mov     rdx,[rsi]
        mov     [rdi],rdx
        mov     [rsi],rax
        add     rdi,8
        add     rsi,8
        loop    .swap
        ret

.compare:
        imul    rdi,rdi,BDFE_OEM_SIZE
        imul    rsi,rsi,BDFE_OEM_SIZE
        add     rdi,r12
        add     rsi,r12
        mov     eax,[rsi+BDFE_ATTRIBUTES]
        mov     edx,[rdi+BDFE_ATTRIBUTES]
        and     eax,0x10
        and     edx,0x10
        sub     eax,edx
        jnz     .return               ; directories first in both directions
        mov     ecx,r13d
        and     ecx,-2
        test    r13b,1
        jz      .order
        xchg    rdi,rsi
.order:
        cmp     ecx,2
        jb      .names
        je      .extensions
        mov     edx,BDFE_MODIFIED
        cmp     ecx,4
        je      .descending
        mov     edx,BDFE_SIZE
        cmp     ecx,6
        je      .descending
        mov     edx,BDFE_CREATED
        cmp     ecx,10
        je      .descending
        mov     edx,BDFE_ACCESSED
.descending:
        mov     rax,[rsi+rdx]
        cmp     rax,[rdi+rdx]         ; newest or largest first
        je      .names
        sbb     eax,eax
        or      eax,1
        ret
.extensions:
        add     rdi,BDFE_NAME
        add     rsi,BDFE_NAME
        push    rdi
        push    rsi
        call    .seek_ext
        xchg    rdi,rsi
        call    .seek_ext
        xchg    rdi,rsi
        call    strcmpi
        pop     rsi
        pop     rdi
        test    eax,eax
        jnz     .return
        jmp     strcmpi
.names:
        add     rdi,BDFE_NAME
        add     rsi,BDFE_NAME
        jmp     strcmpi
.seek_ext:
        xor     eax,eax
.l:
        inc     rdi
        cmp     byte [rdi-1],'.'
        jne     @f
        mov     rax,rdi
@@:
        cmp     byte [rdi-1],0
        jne     .l
        test    rax,rax
        jnz     @f
        lea     rax,[rdi-1]
@@:
        mov     rdi,rax
        ret
include 'utf8.inc'
times 4096-$ db 0
image_end:
