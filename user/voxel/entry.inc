include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
FILE_DIALOG_LONG = 1
FILE_DIALOG_FILTERED = 1
virtual at 0x100600000
FRAME_POINTER = 1
dialog_pid rq 1
dialog_reader rq 1
dialog_path rb 4096
dialog_arg rb 288
align 16
demo_bss = $
end virtual
entry:
        cld
        fninit
        and     rsp,-16
        mov     rbx,rdi
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,INITIAL_CLIENT
        mov     edx,INITIAL_POSITION
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      quit
        set_native_caption caption
        lea     rsi,[demo_initial]
        lea     rdi,[demo_rw]
        mov     ecx,demo_initial_end-demo_initial
        rep movsb
        mov     rdi,rbx
        call    voxel_main
quit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
block_pointer:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        mov     eax,eax
        shl     rdx,32
        or      rax,rdx
        ret
choose_model:
        push    rbx
        xor     ebx,ebx
        test    edi,edi
        jnz     .save
        call    open_file_dialog
        jmp     .started
.save:
        call    open_save_dialog
.started:
        test    rax,rax
        js      .done
.poll:
        call    poll_file_dialog
        test    eax,eax
        jz      .wait
        lea     rbx,[dialog_path]
.wait:
        cmp     qword [dialog_pid],0
        je      .done
        xor     edi,edi
        mov     esi,2
        mov     eax,SYS_WAIT_EVENT
        syscall
        jmp     .poll
.done:
        mov     rax,rbx
        pop     rbx
        ret
include '../common/native-calls.inc'
include '../common/decimal.inc'
include '../common/open-dialog.inc'
include '../common/fileio.inc'
include '../common/ini.inc'
include '../common/ini-c.inc'
