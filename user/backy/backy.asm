; Backy, native port of JohnXenox's programs/develop/backy.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/process.inc'
include '../common/system.inc'
include '../common/console.inc'
SYS_MUTATE = 11
MUTATE_COPY_NEW = 4
SUFFIX_BYTES = 24                     ; _YYYY.MM.DD_HH.MM.SS.bak

virtual at 0x100600000
source rb PROCESS_PATH_BYTES
target rb PROCESS_PATH_BYTES
end virtual

start:
        cld
        test    rdi,rdi
        jz      usage
        mov     rsi,rdi
        lea     rdi,[source]
        call    read_path
        jc      usage
        mov     r12,rdi
        mov     r13,rdi
        lea     rdx,[source]
.find_name:
        cmp     r13,rdx
        jbe     usage
        dec     r13
        cmp     byte [r13],'/'
        jne     .find_name
        inc     r13
        cmp     r13,r12
        je      usage
        lea     rdi,[target]
        call    spaces
        cmp     byte [rsi],0
        je      .same_dir
        cmp     word [rsi],'-o'
        jne     usage
        add     rsi,2
        cmp     byte [rsi],' '
        je      .option
        cmp     byte [rsi],9
        jne     usage
.option:
        call    read_path
        jc      usage
        call    spaces
        cmp     byte [rsi],0
        jne     usage
        cmp     byte [rdi-1],'/'
        je      .basename
        mov     al,'/'
        stosb
.basename:
        mov     rsi,r13
        jmp     .copy
.same_dir:
        lea     rsi,[source]
.copy:
        mov     rcx,r12
        sub     rcx,rsi
        lea     rax,[rdi+rcx+SUFFIX_BYTES]
        lea     rdx,[target+PROCESS_PATH_BYTES]
        cmp     rax,rdx
        jae     usage
        rep movsb
        mov     rbx,rdi
        ; Reject an invalid clock and avoid mixing dates across midnight.
        mov     ebp,3
.clock:
        mov     edi,SYSTEM_DATE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     failed
        mov     r12d,eax
        mov     edi,SYSTEM_TIME
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      failed
        mov     r13d,eax
        mov     edi,SYSTEM_DATE
        mov     eax,SYS_SYSTEM
        syscall
        cmp     eax,r12d
        je      .timestamp
        dec     ebp
        jnz     .clock
        jmp     failed
.timestamp:
        mov     rdi,rbx
        mov     al,'_'
        stosb
        mov     eax,r12d
        shr     eax,16
        cmp     eax,9999
        ja      failed
        xor     edx,edx
        mov     ecx,100
        div     ecx
        mov     ebx,edx
        call    pair
        mov     eax,ebx
        call    pair
        mov     eax,r12d
        shr     eax,8
        call    dotted
        mov     eax,r12d
        call    dotted
        mov     al,'_'
        stosb
        mov     eax,r13d
        shr     eax,16
        call    pair
        mov     eax,r13d
        shr     eax,8
        call    dotted
        mov     eax,r13d
        call    dotted
        mov     eax,'.bak'
        stosd
        mov     byte [rdi],0
        lea     rsi,[source]
        lea     rdx,[target]
        mov     edi,MUTATE_COPY_NEW
        mov     eax,SYS_MUTATE
        syscall
        test    rax,rax
        jnz     failed
        xor     edi,edi
        xor     eax,eax
        syscall

dotted:
        mov     byte [rdi],'.'
        inc     rdi
pair:
        movzx   eax,al
        mov     cl,10
        div     cl
        add     ax,3030h
        stosw
        ret

spaces:
        cmp     byte [rsi],' '
        je      .next
        cmp     byte [rsi],9
        jne     .done
.next:
        inc     rsi
        jmp     spaces
.done:
        ret

; Read a quoted or plain path. Bare names resolve at the boot volume root.
; Return RDI at the terminator and RSI at the next separator.
read_path:
        call    spaces
        xor     edx,edx
        cmp     byte [rsi],'"'
        jne     .prefix
        inc     rsi
        inc     edx
.prefix:
        mov     ecx,PROCESS_PATH_BYTES-1
        cmp     byte [rsi],'/'
        je      .begin
        cmp     byte [rsi],0
        je      .bad
        cmp     byte [rsi+1],':'
        jne     .root
        cmp     byte [rsi+2],'/'
        jne     .bad
        jmp     .begin
.root:
        mov     al,'/'
        stosb
        dec     ecx
.begin:
        mov     r8,rdi
.next:
        mov     al,[rsi]
        test    al,al
        jz      .end
        cmp     al,'"'
        je      .quote
        test    edx,edx
        jnz     .save
        cmp     al,' '
        je      .end
        cmp     al,9
        je      .end
.save:
        test    ecx,ecx
        jz      .bad
        stosb
        inc     rsi
        dec     ecx
        jmp     .next
.quote:
        test    edx,edx
        jz      .bad
        inc     rsi
        xor     edx,edx
        cmp     byte [rsi],0
        je      .end
        cmp     byte [rsi],' '
        je      .end
        cmp     byte [rsi],9
        jne     .bad
.end:
        test    edx,edx
        jnz     .bad
        cmp     rdi,r8
        je      .bad
        mov     byte [rdi],0
        clc
        ret
.bad:
        stc
        ret
usage:
        lea     rsi,[help]
        mov     edx,help.end-help
        mov     ebx,1
        jmp     report
failed:
        lea     rsi,[error_msg]
        mov     edx,error_msg.end-error_msg
        mov     ebx,13
report:
        xor     r10d,r10d
        mov     edi,CONSOLE_WRITE
        mov     eax,SYS_CONSOLE
        syscall
        mov     edi,ebx
        xor     eax,eax
        syscall
help db 'Usage: backy file [-o directory]',10
.end:
error_msg db 'Could not create backup. Check paths, clock and existing copies.',10
.end:
