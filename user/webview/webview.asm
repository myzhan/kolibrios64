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
include '../common/keyboard-layout.inc'
include '../common/screen.inc'
include '../common/network.inc'
FILE_DIALOG_LONG = 1
HTTP_CAPTURE_CONTENT_TYPE = 1
WEBVIEW_HANDOFF = 1
include '../common/http-api.inc'
include '../common/webview-download.inc'
TEXT_UNICODE_UTF8 = 1
TEXT_UNICODE_EXTRA = webview_extra_glyph
TOP_Y = 65
TAB_Y = 45
TAB_DEFAULT_WIDTH = 220
TAB_HEIGHT = TOP_Y-TAB_Y
TAB_CLOSE_SIZE = 13
LINK_MENU_W = 184
LINK_MENU_ROW = 22
LINK_MENU_ROWS = 4
CONTEXT_LINK = 0
CONTEXT_IMAGE = 1
CONTEXT_PAGE = 2
BOTTOM_Y = CLIENT_H-17
FIND_TOP = CLIENT_H-27
FIND_BOX_X = 82
FIND_BOX_W = 240
FIND_TEXT_X = FIND_BOX_X+5
FIND_TEXT_Y = FIND_TOP+6
FIND_CELLS = (FIND_BOX_W-10)/8
FIND_PREV_X = FIND_BOX_X+FIND_BOX_W+8
FIND_NEXT_X = FIND_PREV_X+23
ENCODING_COUNT = 8
ENCODING_X = CLIENT_W-116
ENCODING_TOP = BOTTOM_Y-ENCODING_COUNT*20
VIEW_HEIGHT = BOTTOM_Y-TOP_Y
RIGHT_X = CLIENT_W-16
RAW_MAX = 256*1024
; Internal history can expand each URL twice while escaping HTML.
; Keep external document limits and the image cache independent of this.
RAW_STORAGE = 352*1024
RECORD_MAX = 50000
RECORD_SIZE = 20
LINK_MAX = 512
ICON_BYTES = 75*18*18*4
TAB_MAX = 5
HISTORY_ROWS = 7
STYLE_BOLD = 1
STYLE_ITALIC = 2
STYLE_UNDERLINE = 4
include 'space-state.inc'
STYLE_BIG = 16
STYLE_MEDIUM = 32
STYLE_STRIKE = 64
STYLE_SMALL = 128
include 'vertical-style.inc'
STYLE_ENTRY_BYTES = 48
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
VIEW_BYTES = 3*1024*1024+DATA_IMAGE_BYTES+(RAW_STORAGE-RAW_MAX)
include 'cache-state.inc'
CJK16_HEAP = 1
WEBVIEW_HEAP_BYTES = IMAGE_LIMIT*(URL_MAX+1)+SHEET_TREE_BYTES+VIEW_BYTES+TAB_MAX*TAB_BYTES+CACHE_BYTES+TABLE_STACK_BYTES+TABLE_BOX_BYTES+CJK16_BYTES+(TAB_MAX-1)*(RAW_STORAGE+8)
GIF_STILL_IMAGE = 1
PNG_MEMORY_SOURCE = 1
IMAGE_CAPACITY = (VIEW_BYTES-WIRE_BYTES-DATA_IMAGE_BYTES-RAW_STORAGE-8-RECORD_MAX*RECORD_SIZE-ICON_BYTES)/4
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
include 'image-state.inc'
include 'table-box-state.inc'
include 'tab-state.inc'
include 'cookie-state.inc'
include 'form-state.inc'
include 'sheet-state.inc'
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
http_client_storage
tab_store rq 1
active_tab rq 1
tab_index rd 1
tab_total rd 1
tab_width rd 1
webview_download_header
transfer_writer rq 1
transfer_arg rb 32
launch_queue rq 1
launch_prefix rd 1
address rb URL_MAX+1
address_view rb 70*4+1
address_column rd 1
paste_buffer rb COMMAND_PASTE_BYTES
paste_scratch rb COMMAND_PASTE_BYTES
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
context_kind db 1
link_menu_rows rd 1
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
image_converter rb 256
asset_sizes rq IMAGE_LIMIT
assets_paused db 1
asset_count rd 1
asset_next rd 1
asset_list rb IMAGE_LIMIT*8          ; HTML offset/length of each external src
doc_url rb URL_MAX+1
page_base rb URL_MAX+1
page_network db 1
base_changed db 1
base_host rb 254
base_seen db 1
refresh_ref rq 1
refresh_delay db 1
refresh_hops db 1
refresh_text rb URL_MAX+1
img_key rd 1
img_src_length rd 1
images rb IMAGE_LIMIT*IMG_BYTES
img_count rd 1
img_used rd 1
img_temp rb IMAGE_RECORD_BYTES
jpeg_thumb rb JPEG_THUMB_BYTES
img_path rb PROCESS_PATH_BYTES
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
css_hidden db 1
image_box_width rd 1
image_box_height rd 1
image_box_limit rd 1
inline_image_storage
image_fit_storage
search_engine rb 256
source_pid rq 1
source_sequence rd 1
source_copy_path rb 128
docx_args rb PROCESS_ARGUMENT_BYTES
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
bg_page rb TB_BYTES
scroll_y rd 1
restore_y rd 1
paper_color rd 1
first_visible rd 1
dialog_pid rq 1
dialog_arg rb 32
dialog_reader rq 1
dialog_path rb PROCESS_PIPE_BYTES
doc_title rb 64
page_path rb PROCESS_PATH_BYTES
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
body_link_active rd 1
hover_point rd 1
hover_link rd 1
hover_hand db 1
cursor_finger rq 1
hit_metrics rb 64
hit_sample rb RECORD_SIZE
include 'list-state.inc'
links rb LINK_MAX*8
history_listing db 1
history_link_slots rd HISTORY_ROWS+2
link_count rd 1
anchor_count rd 1
anchors rb 256*12
focus_link rd 1
overflowed db 1
title_mode db 1
title_len rd 1
title_columns db 1
include 'table-state.inc'
page_view_h rd 1
page_bottom rd 1
find_first rd 1
find_column rd 1
find_text rb 128
find_len rd 1
find_cursor rd 1
find_selected db 1
find_visible db 1
find_counter rb 16
FIND_LIMIT = 500
find_query rw 128
find_size rd 1
find_count rd 1
find_at rd 1
find_hits rq FIND_LIMIT
find_current rq 1
find_end rq 1
select_begin rq 1
select_end rq 1
select_anchor rq 1
select_link rd 1
DRAG_SELECTION = 1
DRAG_SCROLL = 2
DRAG_BOX = 3
drag_x rd 1
drag_y rd 1
drag_kind db 1
selection_x rd 1
selection_y rd 1
cookie_storage
response_cache_storage
font_compact db 1
compact_rows rb 9
cjk16_state db 1
align 8
cjk16_data rq 1
wide_rows rw 16
sheet_storage
form_storage
align 8
scroll_grab rd 1
address_anchor rd 1
find_anchor rd 1
box_replace rb URL_MAX+1
if $ > 0x1007ef000
        err 'WebView data overlaps stack'
end if
end virtual
start:
        cld
        mov     dword [hover_point],-1
        call    load_http_proxy
        call    load_browser_settings
        call    browser_launch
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
        lea     rcx, [rax+VIEW_BYTES]
        mov     [tab_store], rcx
        add     rcx,TAB_MAX*TAB_BYTES
        mov     [cache_base],rcx
        add     rcx,CACHE_BYTES
        mov     [table_stack],rcx
        add     rcx,TABLE_STACK_BYTES
        mov     [table_boxes],rcx
        add     rcx,TABLE_BOX_BYTES
        mov     [bg_names],rcx
        add     rcx,IMAGE_LIMIT*(URL_MAX+1)
        mov     [sheet_tree],rcx
        add     rcx,SHEET_TREE_BYTES
        mov     [cjk16_data],rcx
        add     rcx,CJK16_BYTES
        call    initialize_tab_buffers
        call    cache_clear
        add     rax, RAW_STORAGE+8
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
        mov     rax, [tab_store]
        mov     [active_tab], rax
        mov     dword [tab_total], 1
        mov     rdi,rax
        call    history_prepare
        test    eax,eax
        jz      quit
        mov     edi,4                  ; sweep orphaned cache files on tmp0
        call    disk_cache
        test    r13b,r13b
        jnz     .long_url
        lea     rsi,[address]
        movzx   edx,byte [source_mode]
        call    navigate_with_mode
        jmp     main_loop
.long_url:
        lea     rsi,[home_uri]
        call    navigate
        lea     rax,[address_limit]
        mov     [message],rax
main_loop:
        cmp     byte [drag_kind],0
        jne     .draw
        call    pump_images
.draw:
        call    refresh_hover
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
        mov     edi, EVENT_MASK or EVENT_SCROLL or EVENT_AUX_POINTER or EVENT_EXT_BUTTONS or EVENT_POINTER_MOVE or EVENT_FOCUS_LOST
        mov     rsi, EVENT_FOREVER
        cmp     byte [drag_kind],0
        jne     .poll
        cmp     qword [dialog_pid], 0
        jne     .poll
        ; Delay forwarded URLs until a pending main response can be
        ; saved without replaying a POST. Assets may be restarted.
        mov     eax,[phase]
        sub     eax,RESOLVE
        cmp     eax,RECEIVING-RESOLVE
        ja      .ready
        cmp     byte [asset_mode],0
        je      .poll
        mov     esi,2
.ready:
        cmp     qword [launch_queue],0
        je      .sleep
        or      edi,EVENT_IPC
        jmp     .sleep
.poll:
        mov     esi, 2
.sleep:
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    rax,rax
        jns     .event
        ; A detached queue wakes a waiter with ENOTREADY. Never treat a
        ; signed syscall error as a mask of user input events.
        mov     qword [launch_queue],0
        jmp     .tick
.event:
        test    eax, EVENT_FOCUS_LOST
        jz      .input
        mov     dword [hover_point],-1
        mov     byte [drag_kind],0
        cmp     byte [popup],0
        je      .lost_hover
        mov     byte [popup],0
        jmp     main_loop
.lost_hover:
        call    clear_hover
        jne     main_loop
        jmp     .tick
.input:
        test    eax,EVENT_IPC
        jz      .keyboard
        call    receive_launch
        jmp     main_loop
.keyboard:
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_EXT_BUTTONS
        jnz     .side
        test    eax, EVENT_SCROLL
        jnz     .wheel
        test    eax, EVENT_POINTER or EVENT_AUX_POINTER or EVENT_POINTER_MOVE
        jnz     .pointer
        cmp     byte [drag_kind],0
        je      .tick
.pointer:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        mov     ecx,[hover_point]
        mov     [hover_point],eax
        test    edx, POLL_PRESS or POLL_RIGHT_PRESS or POLL_MIDDLE_PRESS
        jnz     .press
        cmp     byte [drag_kind],0
        jne     .dragging
        cmp     byte [popup],3
        jne     .document_hover
        cmp     eax,ecx
        je      .tick
        call    context_hover
        jmp     .hover_result
.document_hover:
        call    refresh_hover
.hover_result:
        je      .tick
        call    paint
        jmp     .tick
.dragging:
        cmp     byte [drag_kind],DRAG_BOX
        je      .box_drag
        cmp     byte [drag_kind],DRAG_SCROLL
        je      .scroll_drag
        test    dl,1
        jz      .drag
        cmp     ax,word [drag_x]
        jne     .drag
        mov     ecx,eax
        shr     ecx,16
        cmp     ecx,[drag_y]
        jne     .drag
        cmp     ecx,TOP_Y
        jb      .drag
        cmp     ecx,[page_bottom]
        jb      .wait
.drag:
        call    selection_poll
        jmp     main_loop
.box_drag:
        call    box_drag
        jc      .wait
        jmp     main_loop
.scroll_drag:
        call    scrollbar_poll
        jc      .wait
        jmp     main_loop
.press:
        mov     byte [drag_kind],0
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
.side:
        mov     edi,SYSTEM_POINTER_EXT
        mov     eax,SYS_SYSTEM
        syscall
        and     eax,edx
        and     eax,POINTER_BUTTON_SIDE or POINTER_BUTTON_EXTRA
        cmp     eax,POINTER_BUTTON_SIDE
        je      .back
        cmp     eax,POINTER_BUTTON_EXTRA
        jne     .wait
        call    history_forward
        jmp     main_loop
.back:
        call    history_back
        jmp     main_loop
.wheel:
        mov     edi,SYSTEM_POINTER_SCROLL
        mov     eax,SYS_SYSTEM
        syscall
        shr     edx,16
        sub     edx,TOP_Y
        cmp     edx,[page_view_h]
        jae     .wait
        mov     byte [popup],0
        imul    eax,48
        add     eax,[scroll_y]
        call    set_scroll
        jmp     main_loop
.key:
        mov     dword [hover_point],-1
        mov     edi, SYSTEM_READ_KEY_EVENT
        mov     eax, SYS_SYSTEM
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

include 'launch.inc'
include 'local-path.inc'
include 'navigation.inc'
include 'guide.inc'
include 'history-page.inc'
include 'history.inc'

; PROCESS_BLOCK_RESIZE preserves the old block if growth fails.
asset_resize:
        mov     rdi,[rdi]
history_resize:
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,PROCESS_BLOCK_RESIZE
        mov     eax,10
        syscall
        ret
include 'docx.inc'
include 'docx-format.inc'
include 'docx-table.inc'
include 'docx-merge.inc'
include 'html.inc'
include 'form-layout.inc'
include 'form-view.inc'
include 'form-input.inc'
include 'form-submit.inc'
include 'cookies.inc'
include 'disk-io.inc'
include 'response-cache.inc'
cache_clock:
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        ret

include 'encoding.inc'
include 'styles.inc'
include 'tables.inc'
include 'images.inc'
include 'image-data.inc'
TEXT_CJK16 = 1
include 'field-text.inc'
include 'wide-bitmap.inc'
include 'paint.inc'
include 'omnibox.inc'
include 'font-settings.inc'
include 'text-records.inc'
include 'selection.inc'
include 'find.inc'
include 'input.inc'
include 'hover.inc'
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
include 'transfer.inc'
LINE_EDIT_UTF8 = 1
include '../common/line-edit.inc'
include '../common/line-paste.inc'
include '../common/clipboard-snapshot.inc'
include '../common/clipboard-text.inc'
include '../common/utf8.inc'
include '../common/fileio.inc'
include '../common/ini.inc'
include '../common/ini-edit.inc'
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

address_limit db 'Address exceeds the URL limit.',0
