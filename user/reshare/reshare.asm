; SPDX-License-Identifier: GPL-2.0-only
; Native Shared Resources viewer and background publisher.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 768
WINDOW_CLIENT_HEIGHT = 558
include '../common/window.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/process.inc'
include '../common/shared-memory.inc'

META_KEY = 'RESHMETA'
META_READY = 36
META_BYTES = 40
ICONS32_COUNT = 131
ICONS18_COUNT = 75
ICONS32_BYTES = 32 * 32 * ICONS32_COUNT * 4
ICONS18_BYTES = 18 * 18 * ICONS18_COUNT * 4
CHECKBOX_BYTES = 13 * 13 * 3
TAB_WIDTH = CLIENT_W / 4
GRID_COLUMNS = 16
CELL_WIDTH = CLIENT_W / GRID_COLUMNS
CELL_HEIGHT = 54
GRID_TOP = 48
SYS_PROCESS = 10

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
packed_ptr      rq 1
packed_end      rq 1
service_failed  db 1
active_tab      db 1
publisher_found db 1
number          rb 12
icon_x          rd 1
icon_y          rd 1
checkbox_pixels rd 13 * 13
inflate_storage
end virtual

start:
        cld
        cmp     dword [rdi], 'daem'
        je      daemon
        ; The original @RESHARE is the publisher on the first invocation.
        ; The native menu entry always opens the viewer, starting its own
        ; publisher on demand when needed. Use the unpainted frame as scratch.
        mov     edi, PROCESS_EXEC_PATH
        lea     rsi, [frame]
        mov     edx, PROCESS_PATH_BYTES
        call    process
        cmp     rax, original_size
        jl      .viewer
        lea     rsi, [frame]
        lea     rsi, [rsi+rax-original_size]
        lea     rdi, [original_path]
        mov     ecx, original_size
.match:
        lodsb
        cmp     al, 'A'
        jb      .compare
        cmp     al, 'Z'
        ja      .compare
        or      al, 0x20
.compare:
        scasb
        jne     .viewer
        loop    .match
        mov     rsi, META_KEY
        call    read_region
        test    rax, rax
        js      daemon
        mov     rsi, rax
        call    close_region
        mov     byte [publisher_found],1
.viewer:
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 128 or (80 shl 16)
        xor     r10d, r10d
        call    system
        test    rax, rax
        js      exit_error
        call    service_ready
        test    eax, eax
        jnz     .paint
        cmp     byte [publisher_found],0
        jne     .pending
        mov     edi, PROCESS_SPAWN_CHECKED
        lea     rsi, [service_path]
        lea     rdx, [daemon_arg]
        call    process
        test    rax, rax
        js      .failed
.pending:
        mov     ebx, 100
.wait_service:
        xor     edi, edi
        mov     esi, 5
        mov     eax, SYS_WAIT_EVENT
        syscall
        call    service_ready
        test    eax, eax
        jnz     .paint
        dec     ebx
        jnz     .wait_service
.failed:
        mov     byte [service_failed], 1
.paint:
        call    paint
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jz      .wait
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        mov     ecx, eax
        shr     ecx, 16
        sub     ecx, 8
        cmp     ecx, 28
        jae     .wait
        movzx   eax, ax
        cmp     eax, CLIENT_W
        jae     .wait
        xor     edx, edx
        mov     ecx, TAB_WIDTH
        div     ecx
        mov     [active_tab], al
        jmp     .paint
.key:
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      exit_ok
        cmp     edx, 15
        jne     .wait
        inc     byte [active_tab]
        and     byte [active_tab], 3
        jmp     .paint

daemon:
        mov     edi, SYSTEM_WINDOW_VISIBLE
        xor     esi, esi
        call    system
        mov     rsi, META_KEY
        mov     r10d, META_BYTES
        call    create_region
        cmp     rax, -4
        je      exit_ok
        test    rax, rax
        js      exit_error
        mov     rbp, rax

        mov     rsi, 'ICONS32'
        mov     r10d, ICONS32_BYTES
        call    create_region
        test    rax, rax
        js      exit_error
        mov     r14, rax
        mov     r15d, ICONS32_BYTES
        lea     rax, [icons32_packed]
        lea     rdx, [icons32_packed_end]
        call    unpack_icons
        test    eax, eax
        jnz     exit_error

        mov     rsi, 'ICONS18'
        mov     r10d, ICONS18_BYTES
        call    create_region
        test    rax, rax
        js      exit_error
        mov     r14, rax
        mov     r13, rax
        mov     r15d, ICONS18_BYTES
        lea     rax, [icons18_packed]
        lea     rdx, [icons18_packed_end]
        call    unpack_icons
        test    eax, eax
        jnz     exit_error

        mov     rsi, 'ICONS18W'
        mov     r10d, ICONS18_BYTES
        call    create_region
        test    rax, rax
        js      exit_error
        mov     rdi, rax
        mov     rsi, r13
        mov     ecx, ICONS18_BYTES / 4
.shade:
        lodsd
        mov     edx, 0xff000000 or COLOR_BACK
        cmp     eax, 0xffffffff
        cmove   eax, edx
        mov     edx, 0xff000000 or COLOR_PANEL
        cmp     eax, 0xffcacbd6
        cmove   eax, edx
        stosd
        dec     ecx
        jnz     .shade

        mov     rsi, 'CHECKBOX'
        mov     r10d, CHECKBOX_BYTES
        call    create_region
        test    rax, rax
        js      exit_error
        mov     rdi, rax
        lea     rsi, [checkbox_asset]
        mov     ecx, CHECKBOX_BYTES
        rep movsb
        mov     rdi, rbp
        lea     rsi, [meta_template]
        mov     ecx, META_BYTES / 4
        rep movsd
.idle:
        xor     edi, edi
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        jmp     .idle

; RAX/RDX = compressed span, R14/R15D = destination pointer and byte count.
unpack_icons:
        mov     [packed_ptr], rax
        mov     [packed_end], rdx
        call    inflate_start
        test    eax, eax
        jnz     .bad
.next:
        call    inflate_next
        test    eax, eax
        js      .bad
        mov     [r14], al
        inc     r14
        dec     r15d
        jnz     .next
        call    inflate_next
        cmp     eax, -2
        jne     .bad
        xor     eax, eax
        ret
.bad:
        mov     eax, -1
        ret

inflate_source_byte:
        mov     rdx, [packed_ptr]
        cmp     rdx, [packed_end]
        jae     .end
        movzx   eax, byte [rdx]
        inc     rdx
        mov     [packed_ptr], rdx
        ret
.end:
        mov     eax, -1
        ret

service_ready:
        mov     rsi, META_KEY
        call    read_region
        test    rax, rax
        js      .missing
        mov     rsi, rax
        cmp     edx, META_BYTES
        jne     .not_ready
        mov     eax, [rax + META_READY]
        push    rax
        call    close_region
        pop     rax
        ret
.not_ready:
        call    close_region
.missing:
        xor     eax, eax
        ret

create_region:
        mov     edx, PROCESS_REGION_CREATE or PROCESS_REGION_WRITE
        jmp     open_region
read_region:
        xor     edx, edx
        xor     r10d, r10d
open_region:
        mov     edi, PROCESS_REGION_OPEN
        jmp     process
close_region:
        mov     edi, PROCESS_REGION_CLOSE
        jmp     process
system:
        mov     eax, SYS_SYSTEM
        syscall
        ret
process:
        mov     eax, SYS_PROCESS
        syscall
        ret
exit_error:
        mov     edi, 1
        jmp     exit
exit_ok:
        xor     edi, edi
exit:
        mov     eax, SYS_EXIT
        syscall
        ud2

include 'view.inc'
INFLATE_ZLIB = 1
include '../common/inflate.inc'
include '../common/canvas.inc'

original_path db '/sys/@reshare'
original_size = $-original_path
service_path db '/PROGRAMS/RESHARE.BIN', 0
daemon_arg   db 'daemon', 0
meta_template:
        dd ICONS32_COUNT, 32, ICONS18_COUNT, 18, ICONS18_COUNT, 18
        dd 13, 13, CHECKBOX_BYTES, 1
icons32_packed:
        file 'assets/icons32.bgra.z'
icons32_packed_end:
icons18_packed:
        file 'assets/icons18.bgra.z'
icons18_packed_end:
checkbox_asset:
        file 'assets/checkbox.bgr'
