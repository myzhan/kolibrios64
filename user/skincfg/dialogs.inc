; Files uses a pipe for full paths. ColorDialog returns an RGB value in
; the child exit status and shares its recent colors with this process.
FILE_DIALOG_LONG = 1
FILE_DIALOG_FILTERED = 1
include '../common/open-dialog.inc'
include '../common/picker-filter.inc'

PICK_SKIN = 1
PICK_DTP = 2
SAVE_DTP = 3
PICK_RGB = 4

virtual at RGB_DIALOG_BASE
dialog_pid rq 1
dialog_reader rq 1
dialog_kind rd 1
dialog_arg rb 32+PICKER_FILTER_MAX+1
dialog_filter rb PICKER_FILTER_MAX+1
dialog_path rb PROCESS_PIPE_BYTES
incoming rb SKIN_MAX_BYTES
skin_file_workspace = $
end virtual
include '../common/skin-file.inc'

browse_skin:
        mov     [dialog_kind],PICK_SKIN
        mov     dword [dialog_filter],'skn'
        jmp     browse
browse_colors:
        cmp     qword [palette],0
        je      invalid
        mov     [dialog_kind],PICK_DTP
        mov     dword [dialog_filter],'dtp'
browse:
        call    open_file_dialog
        jmp     started
save_colors_as:
        cmp     qword [palette],0
        je      invalid
        mov     [dialog_kind],SAVE_DTP
        call    open_save_dialog
started:
        test    eax,eax
        jz      wait_event
dialog_error:
        lea     rax,[unable]
        jmp     report

dialog_result:
        cmp     [dialog_kind],PICK_SKIN
        jne     .colors
        lea     rdi,[dialog_path]
        jmp     load_skin
.colors:
        cmp     [dialog_kind],SAVE_DTP
        je      save_palette
        lea     rdi,[dialog_path]
        jmp     load_palette
open_dtp_argument:
        mov     rdi,[dtp_argument]
        mov     qword [dtp_argument],0
load_palette:
        mov     rbx,rdi
        lea     rsi,[incoming]
        mov     edx,SC_BASE_SIZE
        call    load_bounded
        cmp     rax,SC_BASE_SIZE
        jne     .bad
        lea     rsi,[incoming]
        mov     rdi,[palette]
        mov     ecx,SC_BASE_SIZE/4
        rep     movsd
        mov     rsi,rbx
        lea     rdi,[dtp_path]
        mov     ecx,PROCESS_PATH_BYTES-1
        call    copy_bounded_text
        mov     byte [changed],1
        mov     dword [digits],0
        lea     rax,[imported]
        jmp     report
.bad:
        lea     rax,[bad_dtp]
        jmp     report
save_palette:
        lea     rsi,[dialog_path]
        mov     rdx,[palette]
        mov     r10d,SC_BASE_SIZE
        call    write
        js      failed
        lea     rax,[saved_dtp]
        jmp     report

choose_rgb:
        cmp     qword [palette],0
        je      invalid
        mov     edi,PROCESS_SELF
        mov     eax,10
        syscall
        mov     rbx,0x434f4c5200000000
        xor     rbx,rax
        mov     rsi,rbx
        mov     edx,1
        mov     edi,14                  ; PROCESS_SHARED_OPEN, create
        mov     eax,10
        syscall
        test    rax,rax
        jle     dialog_error
        mov     rsi,[palette]
        mov     edx,[selected]
        mov     edx,[rsi+rdx*4]
        mov     [rax],edx
        lea     rdi,[dialog_arg]
        mov     al,'@'
        stosb
        lea     rsi,[alphabet]
        mov     ecx,16
.key:
        rol     rbx,4
        mov     eax,ebx
        and     eax,15
        mov     al,[rsi+rax]
        stosb
        loop    .key
        mov     byte [rdi],0
        mov     eax,10
        mov     edi,PROCESS_SPAWN_CHECKED
        lea     rsi,[color_program]
        lea     rdx,[dialog_arg]
        syscall
        test    rax,rax
        jle     dialog_error
        mov     [dialog_pid],rax
        mov     [dialog_kind],PICK_RGB
        jmp     wait_event

poll_rgb:
        mov     rsi,[dialog_pid]
        mov     eax,10
        mov     edi,5                   ; PROC_WAIT
        syscall
        cmp     rax,PROCESS_PIPE_AGAIN
        je      wait_input
        mov     qword [dialog_pid],0
        test    rax,rax
        jnz     dialog_error
        sub     rdx,0x1000000           ; COLOR_DIALOG_ACCEPTED
        cmp     rdx,0xffffff
        ja      paint
        mov     rsi,[palette]
        mov     eax,[selected]
        mov     [rsi+rax*4],edx
        mov     byte [changed],1
        mov     dword [digits],0
        lea     rax,[hint]
        jmp     report

color_program db '/SYS/COLRDIAL',0
unable db 'Could not open the dialog.',0
imported db 'Colors loaded. Press Enter to apply.',0
bad_dtp db 'Expected a 40-byte DTP color table.',0
saved_dtp db 'Colors saved.',0
