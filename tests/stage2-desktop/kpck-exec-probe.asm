; Native 70.7, including filtered branches into non-initial pages.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../../user/common/console.inc'
include '../../user/common/system.inc'
include '../../user/common/process.inc'
include '../../user/common/library.inc'
include '../../user/common/file-path.inc'

if defined CHILD_TEST
start:
        jmp     near verify
        rb      0x12000-($-APP_BASE)
verify:
        cmp     byte [rdi],'x'
        jne     fail
        ; A workspace request must start after the real code, even
        ; though the compressed file itself fits in a single page.
        mov     edi,SYSTEM_WORKSPACE
        mov     esi,4096
        mov     eax,SYS_SYSTEM
        syscall
        mov     rcx,APP_BASE+0x13000
        cmp     rax,rcx
        jne     fail
        mov     rdi,0x100600000
        mov     ecx,4096/8
        xor     eax,eax
        repe scasq
        jne     fail
        mov     edi,17
        jmp     exit
fail:
        mov     edi,2
else
virtual at 0x100600000
stage rb 1
end virtual
macro launch label,path,mode,expected,encoding=0,flags=0
        mov     byte [stage],label
        mov     rsi,path
        lea     rdx,[arg]
        mov     r10,encoding
        mov     r8,flags
        mov     edi,mode
        mov     eax,SYS_PROCESS
        syscall
        if expected < 0
                cmp     rax,expected
                jne     report
        else
                test    rax,rax
                jle     report
                if mode = PROCESS_SPAWN_ENCODED
                        bt      rdx,PROCESS_THREAD_TAG
                        jnc     report
                end if
                mov     rsi,rax
                if mode = PROCESS_SPAWN_SUSPENDED | flags = SPAWN_DEBUG
                        mov     edi,PROCESS_CHILD_CONTROL
                        mov     edx,CHILD_RESUME
                        mov     eax,SYS_PROCESS
                        syscall
                        test    rax,rax
                        jnz     report
                end if
                mov     edi,PROC_WAIT_BLOCK
                mov     eax,SYS_PROCESS
                syscall
                test    rax,rax
                jnz     report
                cmp     rdx,expected
                jne     report
        end if
end macro
macro library label,path,encoding,expected,op=PROCESS_LIBRARY_OPEN_ENCODED
        mov     byte [stage],label
        lea     rsi,[path]
        mov     rdx,encoding
        mov     edi,op
        mov     eax,SYS_PROCESS
        syscall
        if expected < 0
                cmp     rax,expected
                jne     report
        else
                test    rax,rax
                jle     report
                mov     rbx,rax
                mov     rsi,rax
                xor     edx,edx
                mov     edi,PROCESS_LIBRARY_RESOLVE
                mov     eax,SYS_PROCESS
                syscall
                test    rax,rax
                jle     report
                call    rax
                cmp     eax,expected
                jne     report
                mov     rsi,rbx
                mov     edi,PROCESS_LIBRARY_CLOSE
                mov     eax,SYS_PROCESS
                syscall
                test    rax,rax
                jnz     report
        end if
end macro
start:
        launch '1',plain,PROCESS_SPAWN_CHECKED,17
        launch '2',one,PROCESS_SPAWN_CHECKED,17
        launch '3',jump,PROCESS_SPAWN_SUSPENDED,17
        launch '4',conditional,PROCESS_SPAWN_IDENTIFIED,17
        launch '5',shorter,PROCESS_SPAWN_CHECKED,17
        launch '6',legacy,PROCESS_SPAWN_CHECKED,-1
        launch 'n',linux_image,PROCESS_SPAWN_CHECKED,-1
        launch 'o',packed_elf,PROCESS_SPAWN_CHECKED,-1
        launch 'p',elf_object,PROCESS_SPAWN_CHECKED,-1
        launch '7',oversize,PROCESS_SPAWN_CHECKED,-1
        launch '8',broken,PROCESS_SPAWN_CHECKED,-9
        launch '9',bad_entry,PROCESS_SPAWN_CHECKED,-1
        launch 'A',bad_method,PROCESS_SPAWN_CHECKED,-6
        launch 'B',bad_filter,PROCESS_SPAWN_CHECKED,-9
        launch 'C',one,PROCESS_SPAWN_CHECKED,17
        library 'D',tagged,0,20
        library 'E',utf8,0x100000003,-1
        library 'F',bad_method,FILE_PATH_UTF8,-6
        library 'G',one,FILE_PATH_UTF8,-1       ; decoded size exceeds a library slot
        library 'H',legacy,FILE_PATH_UTF8,-1
        ; More failing dependency graphs than there are slots. A leak
        ; would prevent the following valid imports and calls.
        repeat 5
                library 'I',bad_dep,FILE_PATH_UTF8,-9
        end repeat
        library 'J',cp866,FILE_PATH_CP866,20
        library 'K',wide,FILE_PATH_UTF16LE,20
        library 'L',utf8,FILE_PATH_UTF8,20
        library 'M',tagged,-1,20,PROCESS_LIBRARY_OPEN
        ; Compressed bytes reside in the read-only probe image. Verify
        ; rejection before mapping, then recursive rollback and reuse.
        library 'a',big_stream,packed_module-big_stream,-1,PROCESS_LIBRARY_OPEN_MEMORY
        library 'b',packed_module,20,-9,PROCESS_LIBRARY_OPEN_MEMORY
        repeat 9
                library 'c',bad_graph,end_graph-bad_graph,-9,PROCESS_LIBRARY_OPEN_MEMORY
        end repeat
        library 'd',packed_module,bad_graph-packed_module,20,PROCESS_LIBRARY_OPEN_MEMORY
        library 'e',utf8,FILE_PATH_UTF8,20
        launch 'N',run_oem,PROCESS_SPAWN_ENCODED,17,FILE_PATH_CP866
        launch 'O',run_wide,PROCESS_SPAWN_ENCODED,17,FILE_PATH_UTF16LE,SPAWN_DEBUG
        launch 'P',run_utf8,PROCESS_SPAWN_ENCODED,17,FILE_PATH_UTF8
        launch 'Q',run_tagged,PROCESS_SPAWN_ENCODED,17
        launch 'R',run_utf8,PROCESS_SPAWN_ENCODED,-1,0x100000003
        launch 'S',run_utf8,PROCESS_SPAWN_ENCODED,-1,FILE_PATH_UTF8,2
        launch 'T',run_utf8,PROCESS_SPAWN_ENCODED,-1,FILE_PATH_UTF8,0x100000001
        launch 'U',fault_path,PROCESS_SPAWN_ENCODED,-11,FILE_PATH_UTF16LE
        launch 'V',broken,PROCESS_SPAWN_ENCODED,-9,FILE_PATH_UTF8,SPAWN_DEBUG
        launch 'W',run_utf8,PROCESS_SPAWN_CHECKED,17,-1,-1
        mov     byte [stage],'0'
report:
        lea     rsi,[marker]
        lea     rdx,[stage]
        mov     r10d,1
        xor     edi,edi
        mov     eax,11
        syscall
        xor     edi,edi
        jmp     exit
arg db 'x',0
marker db '/RESULT.TXT',0
plain db '/PLAIN.BIN',0
one db '/ONE.BIN',0
jump db '/JUMP.BIN',0
conditional db '/JCC.BIN',0
shorter db '/SHRINK.BIN',0
legacy db '/LEGACY.BIN',0
linux_image db '/LINUX.BIN',0
packed_elf db '/ELFPACK.BIN',0
elf_object db '/OBJECT.BIN',0
oversize db '/OVERSIZE.BIN',0
broken db '/BROKEN.BIN',0
bad_entry db '/ENTRY.BIN',0
bad_method db '/METHOD.BIN',0
bad_filter db '/FILTER.BIN',0
fault_path = 0x100800000-1
run_utf8 db '/Пуск.BIN',0
run_wide dw '/',0x41f,0x443,0x441,0x43a,'.','B','I','N',0
run_tagged db FILE_PATH_CP866
run_oem db '/',0x8f,0xe3,0xe1,0xaa,'.BIN',0
bad_dep db '/BADDEP.BIN',0
utf8 db '/Тест.BIN',0
wide dw '/',0x422,0x435,0x441,0x442,'.','B','I','N',0
tagged db FILE_PATH_CP866
cp866 db '/',0x92,0xa5,0xe1,0xe2,'.BIN',0
big_stream:
        db 'KPCK'
        dd LIBRARY_MAX_BYTES+1,1
        dq 0
packed_module:
        file 'packed-module.bin'
bad_graph:
        file 'packed-bad-dep.bin'
end_graph:
end if
exit:
        xor     eax,eax
        syscall
        ud2
