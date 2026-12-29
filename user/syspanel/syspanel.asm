; Native System Panel using the stock software_widget configuration.
use64
APP_BASE = 0x100400000
include '../common/process.inc'
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

WINDOW_CLIENT_WIDTH = 750
WINDOW_CLIENT_HEIGHT = 320
include '../common/window.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/events.inc'
include '../common/console.inc'

VIEW_TOP = 32
VIEW_BOTTOM = 300
VIEW_HEIGHT = VIEW_BOTTOM - VIEW_TOP
virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
icons rb games.TILE_BYTES
align 8
text_aa_state rq 2
align 16
CMM_DATA = $
end virtual

start:
        cld
        and     rsp,-16
        mov     r12,rdi
        lea     rsi,[cmm_initial]
        lea     rdi,[cmm_rw]
        mov     ecx,cmm_initial_end-cmm_initial
        rep     movsb
        mov     rdi,r12
        call    cmm_entry
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

cmm_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        xor     r9d,r9d
        syscall
        ret

panel_load_font:
        mov     rsi,rdi
        mov     edi,PROCESS_LOAD_FILE
        mov     eax,SYS_PROCESS
        syscall
        ret

read_scan:
        mov     eax,SYS_READ_KEY
        syscall
        mov     eax,edx
        ret

read_click:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jnz     .done
        mov     eax,-1
.done:
        ret

autorun_path:
        lea     rdx,[autorun_argument]
        call    resolve_autorun_path
        mov     rax,rdx
        ret

; Convert SysV color/height argument order for the canvas primitive.
panel_box:
        xchg    ecx,r8d
        jmp     fill_box

; Pack each row when the configured width is narrower than the canvas.
panel_present:
        cmp     edi,CLIENT_W
        je      present_canvas
        mov     r10d,edi
        mov     r8d,esi
        mov     r9d,esi
        lea     rsi, [frame]
        mov     rdi, rsi
.pack:
        mov     ecx,r10d
        rep movsd
        mov     eax,CLIENT_W
        sub     eax,r10d
        lea     rsi,[rsi+rax*4]
        dec     r9d
        jnz     .pack
        lea     rdi, [frame]
        mov     esi, CLIENT_X
        mov     edx, CLIENT_Y
        mov     eax, SYS_BLIT
        syscall
        ret

; 32x32 BGRX tile. Clip rows to the scrolling viewport.
draw_tile:
        mov     r8d, esi
        mov     r9d, edi
        mov     r10, rdx
        mov     r11d, 32
.row:
        cmp     r8d, VIEW_BOTTOM
        jge     .out
        cmp     r8d, VIEW_TOP
        jl      .next
        imul    edi, r8d, STRIDE
        lea     rsi, [frame]
        add     rdi, rsi
        lea     rdi, [rdi + r9 * 4]
        mov     rsi, r10
        mov     ecx, 32
        rep     movsd
.next:
        add     r10, 32 * 4
        inc     r8d
        dec     r11d
        jnz     .row
.out:
        ret

; SysV x, y, color, label, cell width.
panel_label:
        push    r13
        mov     r13d,edx
        call    draw_label
        pop     r13
        ret
draw_label:
        cmp     esi, VIEW_TOP
        jl      .out
        cmp     esi, VIEW_BOTTOM - 9
        jg      .out
        xor     eax, eax
.length:
        cmp     byte [rcx + rax], 0
        je      .center
        inc     eax
        jmp     .length
.center:
        test    eax, eax
        jz      .out
        imul    eax, -3
        mov     edx,r8d
        shr     edx,1
        add     edi,edx
        add     edi,eax
        imul    esi, STRIDE
        lea     r9, [frame]
        add     r9, rsi
        lea     r9, [r9 + rdi * 4]
        mov     r10, rcx
.glyph:
        movzx   eax, byte [r10]
        test    al, al
        jz      .out
        imul    eax, 9
        lea     rsi, [classic_font]
        add     rsi, rax
        mov     r8, r9
        mov     r11d, 9
.row:
        lodsb
        mov     rdi, r8
        mov     ecx, 5
.pixel:
        shr     al, 1
        jnc     .skip
        mov     [rdi], r13d
.skip:
        add     rdi, 4
        loop    .pixel
        add     r8, STRIDE
        dec     r11d
        jnz     .row
        add     r9, 24
        inc     r10
        jmp     .glyph
.out:
        ret

icons_path    db '/SYSTEM/PANELICO.RAW', 0
classic_font  file '../../kernel/desktop/assets/classic-font.raw'
namespace games
include 'games.inc'
end namespace
include 'catalog.inc'
game_icons db '/SYSTEM/GAMEICO.RAW', 0

game_offsets = games.icon_offsets
game_targets = games.native_targets
game_icon_count dd games.ICON_COUNT
align 8
system_view:
        dq catalog, sections, heading, icons_path
        dd CATALOG_COUNT, SECTION_COUNT, CONTENT_BOTTOM, TILE_BYTES
games_view:
        dq games.catalog, games.sections, games.heading, game_icons
        dd games.CATALOG_COUNT, games.SECTION_COUNT, games.CONTENT_BOTTOM, games.TILE_BYTES

include '../common/fileio.inc'
include '../common/canvas.inc'
include '../common/autorun-path.inc'
include 'core.inc'
