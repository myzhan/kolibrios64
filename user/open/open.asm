; Native Open dispatcher. A leading ~ requests the Open with chooser.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

include '../common/system.inc'
include '../common/screen.inc'
include '../common/file-association-state.inc'

virtual at 0x100600000
association_storage
chooser      db 1
path         rb ASSOC_DOCUMENT_BYTES
record       rb 64
header       dq ?
force_dialog db 1
end virtual

start:
        cld
        mov     rbx,rdi
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
        mov     rsi,rbx
        call    skip_spacing
        cmp     byte [rsi],0
        je      done
        cmp     byte [rsi],'~'
        jne     .path
        inc     rsi
        mov     byte [force_dialog],1
        call    skip_spacing
.path:
        call    copy_path
        jc      failed
        lea     rdi,[path]
        lea     rsi,[record]
        mov     eax,8                   ; SYS_STAT
        syscall
        test    eax,eax
        jnz     failed
        test    byte [record+8],0x10    ; directory
        jnz     .browse
        cmp     byte [force_dialog],0
        jne     .choose
        call    is_program
        jnc     .execute
        lea     rsi,[path]
        call    association_resolve
        call    open_handlers
        test    rax,rax
        jns     done
.choose:
        mov     byte [chooser],'~'
        lea     rdx,[chooser]
        jmp     .files
.browse:
        mov     word [assoc_ext],'/'
        call    association_configured
        call    open_handlers
        test    rax,rax
        jns     done
        lea     rdx,[path]
.files:
        lea     rsi,[files_path]
        jmp     .launch
.execute:
        lea     rsi,[path]
        xor     edx,edx
.launch:
        call    association_spawn
        test    rax,rax
        js      failed
done:
        xor     edi,edi
        jmp     exit
failed:
        mov     edi,SYSTEM_NOTIFY
        lea     rsi,[open_error]
        mov     edx,open_error_bytes
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,1
exit:
        xor     eax,eax
        syscall
        ud2

skip_spacing:
        cmp     byte [rsi],' '
        je      .next
        cmp     byte [rsi],9
        jne     .done
.next:
        inc     rsi
        jmp     skip_spacing
.done:
        ret

; Accept one path with optional outer quotes, retaining spaces inside it.
copy_path:
        xor     r8d,r8d
        cmp     byte [rsi],34
        jne     .root
        mov     r8b,34
        inc     rsi
.root:
        cmp     byte [rsi],0
        je      .invalid
        lea     rdi,[path]
        lea     r9,[path+ASSOC_DOCUMENT_BYTES-1]
        mov     r10,rdi
        mov     rdx,rdi
.next:
        lodsb
        test    al,al
        jz      .unquoted_end
        cmp     al,r8b
        je      .quoted_end
        cmp     rdi,r9
        jae     .invalid
        stosb
        cmp     al,' '
        je      .next
        cmp     al,9
        je      .next
        mov     r10,rdi
        jmp     .next
.quoted_end:
        call    skip_spacing
        cmp     byte [rsi],0
        jne     .invalid
        jmp     .terminate
.unquoted_end:
        test    r8b,r8b
        jnz     .invalid
        mov     rdi,r10
.terminate:
        cmp     rdi,rdx
        jbe     .invalid
        mov     byte [rdi],0
        cmp     byte [path],'/'
        je      .absolute
        cmp     word [path+1],':/'
        jne     resolve_relative
.absolute:
        clc
        ret
.invalid:
        stc
        ret

; Programs launched from a project inherit its working directory. Supply
; the editor or chooser with a full path, including for ../include/file.h.
; assoc_ref is free until association lookup begins.
resolve_relative:
        mov     edi,PROCESS_GET_CWD
        lea     rsi,[assoc_ref]
        mov     edx,ASSOC_PATH_BYTES
        xor     r10d,r10d
        mov     eax,10
        syscall
        cmp     rax,2
        jl      .invalid
        lea     rdi,[assoc_ref]
        lea     r9,[rdi+ASSOC_PATH_BYTES-1]
        lea     r8,[rdi+1]
        cmp     byte [rdi+1],':'
        jne     .root
        add     r8,2
.root:
        lea     rdi,[rdi+rax-1]
        lea     rsi,[path]
.component:
        lodsb
        test    al,al
        jz      .done
        cmp     al,'/'
        je      .component
        cmp     al,'.'
        jne     .append
        cmp     byte [rsi],0
        je      .done
        cmp     byte [rsi],'/'
        je      .component
        cmp     byte [rsi],'.'
        jne     .append
        cmp     byte [rsi+1],0
        je      .parent
        cmp     byte [rsi+1],'/'
        jne     .append
.parent:
        inc     rsi
        cmp     rdi,r8
        jbe     .invalid
.rewind:
        dec     rdi
        cmp     rdi,r8
        je      .component
        cmp     byte [rdi],'/'
        jne     .rewind
        jmp     .component
.append:
        cmp     rdi,r8
        je      .copy
        cmp     rdi,r9
        jae     .invalid
        mov     byte [rdi],'/'
        inc     rdi
.copy:
        cmp     rdi,r9
        jae     .invalid
        stosb
        lodsb
        cmp     al,'/'
        je      .component
        test    al,al
        jnz     .copy
.done:
        mov     byte [rdi],0
        lea     rsi,[assoc_ref]
        lea     rdi,[path]
        mov     ecx,ASSOC_DOCUMENT_BYTES-1
        call    copy_bounded_text
        clc
        ret
.invalid:
        stc
        ret

; The shared resolver maps original ASSOC.INI names to native aliases.
; A distribution containing only the installed paths must still try each
; application in its original position in the exec/next chain.
open_handlers:
        lea     r12,[assoc_entries]
        mov     ebx,[assoc_count]
.next:
        test    ebx,ebx
        jz      .launch
        lea     r13,[assoc_legacy]
.lookup:
        cmp     qword [r13],0
        je      .advance
        mov     rsi,r12
        mov     rdi,[r13+8]
        call    association_equal
        je      .mapped
        add     r13,16
        jmp     .lookup
.mapped:
        mov     rdi,r12
        lea     rsi,[record]
        mov     eax,8
        syscall
        cmp     rax,-3
        jne     .advance
        mov     rsi,[r13]
        mov     rdi,r12
        mov     ecx,ASSOC_PATH_BYTES-1
        call    copy_bounded_text
.advance:
        add     r12,ASSOC_PATH_BYTES
        dec     ebx
        jmp     .next
.launch:
        lea     rsi,[path]
        jmp     association_try_handlers

is_program:
        lea     rdi,[path]
        xor     esi,esi
        mov     eax,4                   ; SYS_OPEN
        syscall
        test    rax,rax
        js      .no
        mov     ebx,eax
        mov     edi,eax
        lea     rsi,[header]
        mov     edx,8
        mov     eax,5                   ; SYS_READ
        syscall
        mov     r15,rax
        mov     edi,ebx
        mov     eax,6                   ; SYS_CLOSE
        syscall
        cmp     r15,8
        jne     .no
        mov     rax,'K64APP01'
        cmp     [header],rax
        jne     .no
        clc
        ret
.no:
        stc
        ret

include '../common/file-association.inc'
include '../common/file-association-config.inc'
include '../common/fileio.inc'

files_path db '/PROGRAMS/FILES.BIN',0
open_error db 'Open could not start this path.'
open_error_bytes = $-open_error
