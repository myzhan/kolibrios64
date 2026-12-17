; Native viewer for iadn's md2.cfg format and the bundled MD2 models.
include '../tinygl/header.inc'
include 'imports.inc'
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
virtual at 0x100600000
frame rd 480*400
demo_bss = $
end virtual
entry:
        cld
        fninit
        and     rsp,-16
        mov     rbx,rdi
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,480 or (400 shl 16)
        mov     edx,100 or (100 shl 16)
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
        call    md2_main
quit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
include '../common/fullscreen-c.inc'
upload_band:
        mov     r8d,edx
        mov     r10d,esi
        mov     rdx,rdi
        mov     esi,FULLSCREEN_UPLOAD
        mov     edi,SYSTEM_FULLSCREEN
        mov     eax,SYS_SYSTEM
        syscall
        ret
memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep movsb
        ret
include '../common/native-calls.inc'
include 'core.inc'
assert demo_end <= 0x1007fc000
caption db 'md2View v0.01'
.end:
font file '../charsets/fonts/cp866-6x9.raw'
