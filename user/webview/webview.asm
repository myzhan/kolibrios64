; Native WebView document browser. Layout conventions and toolbar geometry
; follow the upstream C-- WebView engine and the English distribution.
use64
APP_BASE = 0x100400000
include '../common/process.inc'
include '../common/console.inc'
org APP_BASE
        db 'K64APP01'
        dd PROCESS_IMAGE_IMPORT_HEADER, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS or PROCESS_IMAGE_IMPORTS
        dd 1, 1, unicode_metadata_end - APP_BASE, 0
        dd unicode_path - APP_BASE
        dd unicode_validate - APP_BASE, 0, unicode_symbol - APP_BASE
unicode_path db '/LIB/UNICODE.K64', 0
unicode_symbol db 'utf8.validate', 0
unicode_metadata_end:
        align 8
unicode_validate dq 0
WINDOW_CLIENT_WIDTH = 748
WINDOW_CLIENT_HEIGHT = 536
include '../common/window.inc'
include '../common/events.inc'
include '../common/clipboard.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/network.inc'
HTTP_CAPTURE_CONTENT_TYPE = 1
include '../common/http-api.inc'
TEXT_UNICODE_UTF8 = 1
TEXT_UNICODE_EXTRA = webview_extra_glyph
TOP_Y = 65
LINK_MENU_W = 184
LINK_MENU_ROW = 22
LINK_MENU_ROWS = 4
LINK_MENU_H = LINK_MENU_ROW*LINK_MENU_ROWS+2
BOTTOM_Y = CLIENT_H-17
ENCODING_COUNT = 8
ENCODING_X = CLIENT_W-116
ENCODING_TOP = BOTTOM_Y-ENCODING_COUNT*20
VIEW_HEIGHT = BOTTOM_Y-TOP_Y
RIGHT_X = CLIENT_W-16
RAW_MAX = 256*1024
RECORD_MAX = 50000
RECORD_SIZE = 20
LINK_MAX = 512
ICON_BYTES = 75*18*18*4
TAB_MAX = 4
HISTORY_MAX = 8
STYLE_BOLD = 1
STYLE_ITALIC = 2
STYLE_UNDERLINE = 4
STYLE_PRE = 8
STYLE_BIG = 16
STYLE_MEDIUM = 32
STYLE_STRIKE = 64
STYLE_ENTRY_BYTES = 28
TABLE_CELL_CAP = 64
TABLE_MIN_CELL = 18
HTML_LIST_LIMIT = 16
HTML_RULE_GLYPH = 0xf100
include '../common/image-record.inc'
MAX_DIMENSION = 2048
SYS_READ = 5
SYS_SEEK = 7
INFLATE_ZLIB = 1
WIRE_BYTES = 1024*1024
DATA_IMAGE_BYTES = RAW_MAX*3/4
WEBVIEW_HEAP_BYTES = 3*1024*1024+DATA_IMAGE_BYTES
GIF_STILL_IMAGE = 1
PNG_MEMORY_SOURCE = 1
IMAGE_CAPACITY = (WEBVIEW_HEAP_BYTES-WIRE_BYTES-DATA_IMAGE_BYTES-RAW_MAX-8-RECORD_MAX*RECORD_SIZE-ICON_BYTES)/4
IMAGE_LIMIT = 32
virtual at 0
jpeg_heap rq 1
jpeg_pixels rq 1
jpeg_w rd 1
jpeg_h rd 1
jpeg_bits rd 1
        align 8
jpeg_original_w rd 1
jpeg_original_h rd 1
JPEG_THUMB_BYTES = $
end virtual
virtual at 0
img_pointer rq 1
img_x rd 1
img_y rd 1
img_w rd 1
img_h rd 1
img_view_w rd 1
img_view_h rd 1
img_tag rd 1
img_original_w rd 1
img_original_h rd 1
img_link rd 1
        align 8
IMG_BYTES = $
end virtual
virtual at 0
hist_url rb HISTORY_MAX*(URL_MAX+1)
hist_pos rd HISTORY_MAX
hist_encoding rb HISTORY_MAX
hist_source rb HISTORY_MAX
tab_count rd 1
tab_at rd 1
tab_title rb 64
TAB_BYTES = $
end virtual
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
http_client_storage
tab_store rb TAB_MAX*TAB_BYTES
active_tab rq 1
tab_index rd 1
tab_total rd 1
address rb URL_MAX+1
address_view rb 76
input_len rd 1
cursor rd 1
first_col rd 1
select_all db 1
editing db 1
control_down db 1
alt_down db 1
shift_down rd 1
popup db 1
link_menu_x rd 1
link_menu_y rd 1
link_menu_selection rd 1
link_menu_length rd 1
link_menu_target rb URL_MAX+1
link_spawn_target rb URL_MAX+1
link_menu_http db 1
paint_bitmap rq 1
raw rq 1
records rq 1
icons rq 1
image_pixels rq 1
wire rq 1
data_image rq 1
img_memory rq 1
wire_size rd 1
asset_mode db 1
assets_paused db 1
asset_count rd 1
asset_next rd 1
asset_list rb IMAGE_LIMIT*8          ; HTML offset/length of each external src
doc_url rb URL_MAX+1
img_key rd 1
images rb IMAGE_LIMIT*IMG_BYTES
img_count rd 1
img_used rd 1
img_temp rb IMAGE_RECORD_BYTES
jpeg_thumb rb JPEG_THUMB_BYTES
img_path rb 128
img_stat rb 64
file_header:
img_sig rq 1
        rb 5
scanline rb MAX_DIMENSION*8+1
cache_y rd 1
png_storage
inflate_storage
gif_storage
gif_lzw_storage
has_icons db 1
raw_size rd 1
document_ready db 1
images_hidden db 1
source_pid rq 1
source_sequence rd 1
source_copy_path rb 128
docx_args rb 256
docx_entry_path rb 128
document_docx db 1
docx_prefix rb 24
docx_prefix_len db 1
docx_root db 1
docx_body db 1
docx_text db 1
docx_run db 1
docx_run_properties db 1
docx_paragraph_properties db 1
docx_attr_name rb 28
docx_grid_open db 1
docx_grid_count rd 1
docx_grid rd TABLE_CELL_CAP
docx_spans rb TABLE_CELL_CAP
docx_probe_cell rd 1
docx_row_merges rb TABLE_CELL_CAP
docx_cell_columns rb TABLE_CELL_CAP
docx_merge_spans rb TABLE_CELL_CAP
docx_merge_bottom rd TABLE_CELL_CAP
docx_cell_merge db 1
docx_cell_column db 1
docx_skip_tables rd 1
document_plain db 1
source_mode db 1
plain_render db 1
document_encoding db 1
http_encoding db 1
encoding_override db 1
encoding_probe db 1
document_bom db 1
total_glyphs rd 1
page_height rd 1
scroll_y rd 1
restore_y rd 1
paper_color rd 1
first_visible rd 1
dialog_pid rq 1
dialog_arg rb 32
dialog_path rb 128
doc_title rb 64
page_path rb 128
shortcut_hops db 1
reference rb URL_MAX+1
tag_name rb 24
tag_start rq 1
tag_end rq 1
attrs rq 1
close_tag db 1
skip_tag rd 1
html_cursor rq 1
html_end rq 1
layout_x rd 1
layout_y rd 1
layout_align rd 1
margin rd 1
right_margin rd 1
line_height rd 1
line_start rd 1
word_start rd 1
wrap_word db 1
need_space db 1
style rd 1
foreground rd 1
background rd 1
link_id rd 1
depth rd 1
style_stack rb 64*STYLE_ENTRY_BYTES
link_color rd 1
list_depth rd 1
list_types rb HTML_LIST_LIMIT
list_numbers rd HTML_LIST_LIMIT
list_label rb 16
links rb LINK_MAX*8
history_listing db 1
history_link_slots rb HISTORY_MAX
link_count rd 1
anchor_count rd 1
anchors rb 256*12
focus_link rd 1
overflowed db 1
title_mode db 1
title_len rd 1
title_columns db 1
table_depth rd 1
table_row rd 1
table_bottom rd 1
table_left rd 1
table_right rd 1
table_parent_left rd 1
table_parent_right rd 1
table_parent_align rd 1
table_column rd 1
table_cell_index rd 1
table_cell_count rd 1
table_cell_limit rd 1
table_widths rd TABLE_CELL_CAP
table_cell_style rd 4
table_cell_depth rd 1
table_cell_list_depth rd 1
table_scan_depth rd 1
table_row_open db 1
table_cell_open db 1
table_probe db 1
table_probe_done db 1
find_text rb 64
find_len rd 1
find_from rd 1
if $ > 0x1007fc000
        err 'WebView data overlaps stack'
end if
end virtual
start:
        cld
        mov     rsi, rdi
        cmp     dword [rsi], '-sou'
        jne     .default
        cmp     dword [rsi+4], 'rce '
        jne     .default
        add     rsi,8
        mov     byte [source_mode],1
.default:
        cmp     byte [rsi],0
        jne     .argument
        lea     rsi,[home_uri]
.argument:
        lea     rdi, [address]
        mov     ecx, URL_MAX
        call    copy_bounded_text
        cmp     byte [rsi+rax],0
        setne   r13b
        set_native_caption caption
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 132 or (56 shl 16)
        xor     r10d, r10d
        syscall
        mov     edi, SYSTEM_HEAP_RESIZE
        mov     esi, WEBVIEW_HEAP_BYTES
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        js      quit
        mov     [raw], rax
        add     rax, RAW_MAX+8
        mov     [records], rax
        add     rax, RECORD_MAX*RECORD_SIZE
        mov     [icons], rax
        add     rax, ICON_BYTES
        mov     [image_pixels], rax
        add     rax, IMAGE_CAPACITY*4
        mov     [wire], rax
        add     rax,WIRE_BYTES
        mov     [data_image],rax
        lea     rdi, [icons_path]
        mov     rsi, [icons]
        mov     edx, ICON_BYTES
        call    load_bounded
        cmp     eax, ICON_BYTES
        sete    [has_icons]
        lea     rax, [tab_store]
        mov     [active_tab], rax
        mov     dword [tab_total], 1
        test    r13b,r13b
        jnz     .long_url
        lea     rsi,[address]
        movzx   edx,byte [source_mode]
        call    navigate_with_mode
        jmp     main_loop
.long_url:
        lea     rsi,[home_uri]
        call    navigate
        lea     rax,[startup_url_limit]
        mov     [message],rax
main_loop:
        call    pump_images
        call    paint
.wait:
        cmp     qword [dialog_pid], 0
        je      .events
        call    poll_file_dialog
        test    eax, eax
        jz      .events
        lea     rsi, [dialog_path]
        call    navigate
        jmp     main_loop
.events:
        mov     edi, EVENT_MASK or EVENT_SCROLL or EVENT_AUX_POINTER
        mov     rsi, EVENT_FOREVER
        cmp     qword [dialog_pid], 0
        jne     .poll
        mov     eax, [phase]
        sub     eax, RESOLVE
        cmp     eax, RECEIVING-RESOLVE
        ja      .sleep
.poll:
        mov     esi, 2
.sleep:
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_SCROLL
        jnz     .wheel
        test    eax, EVENT_POINTER or EVENT_AUX_POINTER
        jz      .tick
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS or POLL_RIGHT_PRESS or POLL_MIDDLE_PRESS
        jz      .tick
        movzx   edi, ax
        shr     eax, 16
        mov     esi, eax
        test    edx,POLL_PRESS
        jz      .auxiliary
        call    click_page
        jmp     main_loop
.auxiliary:
        call    auxiliary_click
        jmp     main_loop
.wheel:
        mov     edi,SYSTEM_POINTER_SCROLL
        mov     eax,SYS_SYSTEM
        syscall
        shr     edx,16
        sub     edx,TOP_Y
        cmp     edx,VIEW_HEIGHT
        jae     .wait
        imul    eax,48
        add     eax,[scroll_y]
        call    set_scroll
        jmp     main_loop
.key:
        mov     eax, SYS_READ_KEY
        syscall
        call    browser_key
        jmp     main_loop
.tick:
        mov     eax, [phase]
        sub     eax, RESOLVE
        cmp     eax, RECEIVING-RESOLVE
        ja      .wait
        call    advance_download
        cmp     dword [phase], COMPLETE
        jne     main_loop
        cmp     byte [asset_mode], 0
        jne     main_loop
        call    display_document
        jmp     main_loop
quit:
        call    release_download
        xor     edi, edi
        xor     eax, eax
        syscall

include 'navigation.inc'
include 'history-page.inc'
include 'docx.inc'
include 'docx-format.inc'
include 'docx-table.inc'
include 'docx-merge.inc'
include 'html.inc'
include 'encoding.inc'
include 'styles.inc'
include 'tables.inc'
include 'images.inc'
include 'image-data.inc'
include 'paint.inc'
include 'input.inc'
include 'source-editor.inc'
include 'link-menu.inc'
include '../kiv/png.inc'
include '../kiv/gif.inc'
include '../kiv/gif-lzw.inc'
include '../common/inflate.inc'
include '../common/http-client.inc'
include '../common/http-response.inc'
include '../common/dns-query.inc'
include '../common/parse-ipv4.inc'
include '../common/open-dialog.inc'
include '../common/line-edit.inc'
include '../common/fileio.inc'
include '../common/ini.inc'
include '../common/canvas.inc'
include '../common/jpeg/runtime.inc'
include '../common/jpeg/decoder.inc'

caption db 'WebView'
.end:
home_uri db 'about:home',0
home_path db '/SYS/HOME.HTM',0
icons_path db '/SYSTEM/ICONS18.RAW',0
downloads_path db '/Downloads',0
files_program db '/PROGRAMS/FILES.BIN',0
ready_text db 'Done',0
downloading db 'Loading page...',0
completed db 'Done',0
http_error db 'Cannot load HTTP page.',0
file_error db 'Cannot open document.',0
disk_full db 'Page exceeds 256 KiB.',0
dns_error db 'Host name lookup failed.',0
tls_error db 'HTTPS transport unavailable.',0
bad_scheme db 'Unsupported address.',0
layout_full db 'Page layout limit reached.',0

startup_url_limit db 'Startup address exceeds the URL limit.',0
