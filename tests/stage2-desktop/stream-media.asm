; Verify cross-medium operations from ring 3 on RAM (0:) and read-only USB (1:).
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start-APP_BASE
        dq 0
include '../../user/common/window.inc'
virtual at 0x100600000
frame   rd CLIENT_W*CLIENT_H
buf     rb 4099
end virtual

macro expect result
        inc     r15d
        cmp     rax, result
        jne     failed
end macro

start:
        cld
        xor     r15d, r15d
        mov     eax, 12
        syscall
        expect 2
        call    stat_usb
        expect 0
        lea     rsi, [copied]
        lea     rdx, [content]
        mov     r10d, 4
        xor     edi, edi
        call    mutate
        expect 0
        mov     edi, 4
        lea     rsi, [usb_file]
        lea     rdx, [copied_usb]
        call    mutate
        expect 0
        lea     rdi, [copied_usb]
        call    read_four
        expect 'USB!'
        mov     edi, 4
        lea     rsi, [usb_tree]
        lea     rdx, [ram_tree]
        call    mutate
        expect 0
        lea     rdi, [tree_file]
        lea     rsi, [buf]
        mov     edx, 4099
        call    load_bounded
        expect 4099
        lea     rsi, [buf]
        xor     ecx, ecx
.bytes:
        mov     eax, ecx
        shr     eax, 9
        add     eax, ecx
        cmp     al, [rsi+rcx]
        jne     failed
        inc     ecx
        cmp     ecx, 4099
        jb      .bytes
        mov     edi, 4
        lea     rsi, [copied]
        lea     rdx, [usb_new]
        call    mutate
        expect -5
        mov     edi, 3
        lea     rsi, [usb_file]
        lea     rdx, [ram_new]
        call    mutate
        expect -5
        mov     edi, 3
        lea     rsi, [copied]
        lea     rdx, [usb_new]
        call    mutate
        expect -5
        mov     edi, 6
        lea     rsi, [copied]
        mov     edx, 1
        call    mutate
        expect 0
        call    stat_usb
        expect 0
        mov     edi, 7
        lea     rsi, [staged]
        mov     edx, 4
        call    mutate
        expect 0
        call    stat_usb
        expect 0
        mov     edi, 8
        call    mutate
        expect -4
        mov     edi, 11
        lea     rsi, [usb_new]
        call    mutate
        expect -5
        mov     edi, 11
        lea     rsi, [ram_new]
        call    mutate
        expect 0
        lea     rdi, [ram_new]
        call    read_four
        expect 'TEMP'
        lea     rdi, [copied]
        call    read_four
        expect 'ORIG'
        lea     rdi, [usb_file]
        call    read_four
        expect 'USB!'
        mov     eax, 0x27915a
        jmp     paint_result
failed:
        mov     eax, 0xca0000
        or      eax, r15d
paint_result:
        lea     rdi, [frame]
        mov     ecx, CLIENT_W*CLIENT_H
        rep stosd
        call    present_canvas
.wait:
        mov     eax, SYS_POLL
        syscall
        jmp     .wait

stat_usb:
        lea     rdi, [usb_file]
        lea     rsi, [buf]
        mov     eax, 8
        syscall
        ret
mutate:
        mov     eax, 11
        syscall
        ret
read_four:
        lea     rsi, [buf]
        mov     edx, 4
        call    load_bounded
        cmp     rax, 4
        jne     .out
        mov     eax, dword [buf]
.out:
        ret

usb_tree db '1:/TREE',0
ram_tree db '/BACKUP',0
tree_file db '/BACKUP/SUB/BIG.BIN',0
copied db '/KEEP.TXT',0
copied_usb db '/COPY.TXT',0
usb_file db '1:/SRC.TXT',0
usb_new db '1:/NEW.TXT',0
ram_new db '/NEW.TXT',0
content db 'ORIG'
staged db 'TEMP'
include '../../user/common/fileio.inc'
include '../../user/common/canvas.inc'
