; Native System Panel using the stock software_widget configuration.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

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
CELL = 84
SCROLL_W = 12
PANEL_BACK = 0xf0f0f0
TOP_BACK = 0xdce0e7
RULE = 0xa2a8b4
INK = 0x121212
DISABLED = 0x666666
SELECT_BORDER = 0x0080ff

virtual at 0x100600000
frame      rd CLIENT_W * CLIENT_H
icons      rb games.TILE_BYTES
panel_desc rq 1
item_base  rq 1
group_base rq 1
panel_name rq 1
item_count rd 1
group_count rd 1
thumb_height rd 1
scroll_range rd 1
bar_x rd 1
heading_x rd 1
scroll     rd 1
selection  rd 1
have_icons db ?
align 8
game_rows rb 96*40
game_groups rb 16*16
game_ini rb 8193
game_labels rb 96*32
ini_heading rq 1
ini_default rd 1
ini_group rd 1
ini_count rd 1
ini_group_start rd 1
ini_y rd 1
config_file rq 1
panel_width rd 1
extra_mode rd 1
argument_stat rb 64
cell_width rd 1
cell_height rd 1
columns rd 1
align 8
status     rq 1
end virtual

start:
        cld
        mov     dword [selection], -1
        lea     rbx, [system_view]
        mov     dword [panel_width],700
        mov     dword [cell_width],CELL
        mov     dword [cell_height],CELL
        mov     dword [columns],8
        mov     r9,rdi
        mov     rcx,r9
        lea     rdx,[game_argument]
        call    game_string_equal
        je      .config
        mov     rcx,r9
        lea     rdx,[extra_argument]
        call    game_string_equal
        jne     .setup
        mov     dword [extra_mode],1
.config:
        mov     [config_file],r9
        lea     rbx,[games_view]
        mov     dword [panel_width],CLIENT_W
.setup:
        cld
        mov     [panel_desc], rbx
        mov     rsi, rbx
        lea     rdi, [item_base]
        mov     ecx, 3*2+6            ; 3 pointers followed by 6 dwords
        rep movsd
        mov     rdi, [rbx + 48]
        lea     rsi, [icons]
        mov     edx, [rbx + 56]
        call    load_bounded
        cmp     eax, [rbx + 56]
        sete    [have_icons]
        lea     rax, [games_view]
        cmp     rax, [panel_desc]
        je      .games_setup
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,700 or (CLIENT_H shl 16)
        mov     edx,162 or (200 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        jmp     .paint
.games_setup:
        call    load_game_catalog
        test    eax,eax
        jnz     .caption
        cmp     dword [extra_mode],0
        jne     .exit
        mov     dword [panel_width],CLIENT_W
        mov     dword [cell_width],CELL
        mov     dword [cell_height],CELL
.caption:
        mov     eax,[panel_width]
        mov     ecx,eax
        sub     eax,28
        mov     [bar_x],eax
        mov     rsi,[panel_name]
        xor     eax,eax
.title_length:
        cmp     byte [rsi+rax],0
        je      .title
        inc     eax
        jmp     .title_length
.title:
        mov     edx,eax
        mov     edi,SYSTEM_WINDOW_TITLE
        mov     eax,SYS_SYSTEM
        syscall
        mov     ecx,[panel_width]
        imul    edx,8
        sub     ecx,edx
        sar     ecx,1
        xor     eax,eax
        test    ecx,ecx
        cmovs   ecx,eax
        mov     [heading_x],ecx
        mov     esi,[panel_width]
        or      esi,CLIENT_H shl 16
        mov     edx,137 or (192 shl 16)
        mov     edi,SYSTEM_WINDOW_PLACE
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
.paint:
        call    paint
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key

        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   r8d, ax
        shr     eax, 16
        cmp     eax, VIEW_TOP
        jb      .wait
        cmp     eax, VIEW_BOTTOM
        jae     .wait
        cmp     r8d, [bar_x]
        jb      .hit
        sub     eax, VIEW_TOP
        imul    eax, [scroll_range]
        xor     edx, edx
        mov     ecx, VIEW_HEIGHT - 1
        div     ecx
        jmp     .set_scroll
.hit:
        add     eax, [scroll]
        mov     rsi, [item_base]
        xor     ebx, ebx
.item:
        mov     ecx, eax
        sub     ecx, [rsi + 4]
        cmp     ecx, [cell_height]
        jae     .advance
        mov     ecx, r8d
        sub     ecx, [rsi]
        cmp     ecx, [cell_width]
        jb      .clicked
.advance:
        add     rsi, 40
        inc     ebx
        cmp     ebx, [item_count]
        jb      .item
        jmp     .wait
.clicked:
        mov     [selection], ebx
        jmp     .launch

.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        cmp     edx, 1
        je      .exit
        cmp     edx, 0x1c
        je      .launch
        mov     eax, [selection]
        cmp     edx, 0x147             ; Home
        je      .first
        cmp     edx, 0x14f             ; End
        je      .last
        cmp     edx, 0x149             ; Page Up
        je      .page_up
        cmp     edx, 0x151             ; Page Down
        je      .page_down
        cmp     edx, 0x148
        je      .previous
        cmp     edx, 0x14b
        je      .previous
        cmp     edx, 0x150
        je      .next
        cmp     edx, 0x14d
        jne     .wait
.next:
        inc     eax
        jmp     .select
.previous:
        dec     eax
        jmp     .select
.first:
        xor     eax, eax
        jmp     .select
.last:
        mov     eax, [item_count]
        dec     eax
.select:
        xor     ecx, ecx
        test    eax, eax
        cmovs   eax, ecx
        mov     ecx, [item_count]
        dec     ecx
        cmp     eax, ecx
        cmova   eax, ecx
        mov     [selection], eax
        imul    eax, 40
        mov     rsi, [item_base]
        mov     eax, [rsi + rax + 4]
        mov     edx, [scroll]
        lea     ecx, [rax - VIEW_TOP]
        cmp     edx, ecx
        ja      .move_scroll
        lea     ecx, [rax - VIEW_BOTTOM]
        add     ecx,[cell_height]
        cmp     edx, ecx
        jge     .paint
.move_scroll:
        mov     eax, ecx
        jmp     .set_scroll
.page_up:
        mov     eax, [scroll]
        sub     eax,VIEW_HEIGHT
        add     eax,[cell_height]
        jmp     .set_scroll
.page_down:
        mov     eax, [scroll]
        add     eax,VIEW_HEIGHT
        sub     eax,[cell_height]
.set_scroll:
        xor     ecx, ecx
        test    eax, eax
        cmovs   eax, ecx
        mov     ecx, [scroll_range]
        cmp     eax, ecx
        cmova   eax, ecx
        mov     [scroll], eax
        jmp     .paint

.launch:
        mov     eax, [selection]
        cmp     eax, [item_count]
        jae     .wait
        imul    eax, 40
        mov     rsi, [item_base]
        lea     rsi, [rsi + rax]
        mov     edx, [rsi + 12]
        test    edx, edx
        jz      .no_argument
        lea     rax, [game_ini]
        lea     rcx, [catalog]
        cmp     [item_base],rcx
        cmove   rax,rcx
        add     rdx, rax
.no_argument:
        mov     rsi, [rsi + 32]
        test    rsi, rsi
        jz      .unported
        lea     rax,[autorun_argument]       ; stock Autorun editor entry
        cmp     rdx,rax
        jne     .spawn
        call    resolve_autorun_path
.spawn:
        xor     edi, edi
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        js      .launch_failed
        xor     eax, eax
        jmp     .show_status
.unported:
        lea     rax, [not_installed]
        jmp     .show_status
.launch_failed:
        cmp     rax,-2                    ; APP_ENOMEM
        lea     rax,[launch_failed]
        lea     rcx,[no_capacity]
        cmove   rax,rcx
.show_status:
        mov     [status], rax
        jmp     .paint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

paint:
        canvas_box 0, 0, CLIENT_W, CLIENT_H, PANEL_BACK
        canvas_box 0, 0, CLIENT_W, VIEW_TOP - 1, TOP_BACK
        canvas_box 0, VIEW_TOP - 1, CLIENT_W, 1, RULE
        mov     rcx, [panel_name]
        mov     edi, [heading_x]
        mov     esi, 5
        mov     edx, INK
        call    draw_text

        mov     r12, [group_base]
        mov     r13d, [group_count]
.section:
        mov     r14d, [r12]
        sub     r14d, [scroll]
        lea     esi, [r14 + 8]
        cmp     esi, VIEW_TOP
        jl      .section_next
        cmp     esi, VIEW_BOTTOM - 16
        jg      .section_next
        mov     edi, 10
        mov     edx, INK
        mov     rcx, [r12 + 8]
        call    draw_text
        mov     edi, [r12 + 4]
        lea     edi, [rdi * 8 + 20]
        mov     edx, [bar_x]
        sub     edx, 8
        sub     edx, edi
        jle     .section_next
        lea     esi, [r14 + 18]
        mov     r8d, 2
        mov     ecx, RULE
        call    fill_box
.section_next:
        add     r12, 16
        dec     r13d
        jnz     .section

        mov     r12, [item_base]
        xor     r15d, r15d
.tile:
        mov     r14d, [r12 + 4]
        sub     r14d, [scroll]
        cmp     r14d, VIEW_BOTTOM
        jge     .scrollbar
        cmp     r14d, VIEW_TOP - CELL
        jle     .tile_next

        cmp     byte [have_icons], 0
        je      .label
        mov     edi, [r12]
        mov     eax,[cell_width]
        shr     eax,1
        lea     edi,[rdi+rax-17]
        lea     esi, [r14 + 5]
        lea     rdx, [icons]
        mov     eax, [r12 + 8]
        add     rdx, rax
        call    draw_tile
        cmp     r15d, [selection]
        jne     .label
        cmp     r14d, VIEW_TOP
        jl      .label
        cmp     r14d, VIEW_BOTTOM - 39
        jg      .label
        mov     edi, [r12]
        mov     eax,[cell_width]
        shr     eax,1
        lea     edi,[rdi+rax-19]
        lea     esi, [r14 + 3]
        call    draw_selection
.label:
        mov     r13d, INK
        mov     eax, DISABLED
        cmp     qword [r12 + 32], 0
        cmove   r13d, eax
        mov     edi, [r12]
        lea     esi, [r14 + 45]
        mov     rcx, [r12 + 16]
        call    draw_label
        mov     edi, [r12]
        lea     esi, [r14 + 56]
        mov     rcx, [r12 + 24]
        call    draw_label
.tile_next:
        add     r12, 40
        inc     r15d
        cmp     r15d, [item_count]
        jb      .tile

.scrollbar:
        canvas_box [bar_x], VIEW_TOP, SCROLL_W, VIEW_HEIGHT, TOP_BACK
        mov     eax, [scroll]
        mov     ecx, VIEW_HEIGHT
        sub     ecx, [thumb_height]
        imul    eax, ecx
        xor     edx, edx
        mov     ecx, [scroll_range]
        test    ecx, ecx
        jz      .thumb_top
        div     ecx
.thumb_top:
        lea     esi, [rax + VIEW_TOP]
        mov     edi, [bar_x]
        add     edi, 2
        canvas_box edi, esi, SCROLL_W - 4, [thumb_height], RULE
        mov     rcx, [status]
        test    rcx, rcx
        jz      .present
        mov     edi, 10
        mov     esi, VIEW_BOTTOM + 2
        mov     edx, INK
        call    draw_text
.present:
        cmp     dword [panel_width],CLIENT_W
        je      present_canvas
        ; Preserve the original System Panel's 700-pixel surface.
        lea     rsi, [frame]
        mov     rdi, rsi
        mov     ebx, CLIENT_H
.pack:
        mov     ecx,[panel_width]
        rep movsd
        mov     eax,CLIENT_W
        sub     eax,[panel_width]
        lea     rsi,[rsi+rax*4]
        dec     ebx
        jnz     .pack
        lea     rdi, [frame]
        mov     esi, CLIENT_X
        mov     edx, CLIENT_Y
        mov     r10d,[panel_width]
        mov     r8d, CLIENT_H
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

draw_selection:
        push    rbx
        push    rbp
        mov     ebx, edi
        mov     ebp, esi
        canvas_box ebx, ebp, 36, 2, SELECT_BORDER
        lea     esi, [rbp + 34]
        canvas_box ebx, esi, 36, 2, SELECT_BORDER
        canvas_box ebx, ebp, 2, 36, SELECT_BORDER
        lea     edi, [rbx + 34]
        canvas_box edi, ebp, 2, 36, SELECT_BORDER
        pop     rbp
        pop     rbx
        ret

; Center a stock 6x9 bitmap label in its 84-pixel cell.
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
        mov     edx,[cell_width]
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
not_installed db 'This tool has not been ported yet.', 0
no_capacity   db 'Not enough memory or no free process slot.', 0
launch_failed db 'Could not start this tool.', 0
classic_font  file '../../kernel/desktop/assets/classic-font.raw'
namespace games
include 'games.inc'
end namespace
include 'catalog.inc'
game_icons db '/SYSTEM/GAMEICO.RAW', 0
game_argument db '/settings/games.ini', 0
extra_argument db '/settings/app_plus.ini',0
align 8
system_view:
        dq catalog, sections, heading
        dd CATALOG_COUNT, SECTION_COUNT, VIEW_HEIGHT*VIEW_HEIGHT/(CONTENT_BOTTOM - VIEW_TOP)
        dd CONTENT_BOTTOM - VIEW_BOTTOM, 672, 262
        dq icons_path, TILE_BYTES
games_view:
        dq games.catalog, games.sections, games.heading
        dd games.CATALOG_COUNT, games.SECTION_COUNT, VIEW_HEIGHT*VIEW_HEIGHT/(games.CONTENT_BOTTOM - VIEW_TOP)
        dd games.CONTENT_BOTTOM - VIEW_BOTTOM, CLIENT_W - 28, (CLIENT_W - 20*8)/2
        dq game_icons, games.TILE_BYTES
include 'game-config.inc'
include '../common/fileio.inc'
include '../common/canvas.inc'
include '../common/autorun-path.inc'
