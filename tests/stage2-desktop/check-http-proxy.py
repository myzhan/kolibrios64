#!/usr/bin/env python3
"""Exercise the shared HTTP request builder and URI resolver without a server."""
import argparse
import os
import re
import sys
from pathlib import Path
import platform
import subprocess
from urllib.parse import quote as url_quote, quote_plus
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[2]
WRAPPER = """use64
org 0x100400000
include 'user/common/process.inc'
include 'user/common/network.inc'
HTTP_CAPTURE_CONTENT_TYPE=1
RAW_MAX=256*1024
WIRE_BYTES=1024*1024
include 'user/common/http-api.inc'
include 'user/webview/cookie-state.inc'
include 'user/common/events.inc'
include 'user/webview/cache-state.inc'
include 'user/webview/form-state.inc'
include 'user/webview/sheet-state.inc'
include 'user/webview/image-state.inc'
include 'user/webview/table-box-state.inc'
virtual at rbp
cookie_storage
response_cache_storage
cache_ticks rq 1
sheet_storage
depth rd 1
style rd 1
foreground rd 1
background rd 1
link_id rd 1
layout_align rd 1
css_test db 1
wire rq 1
css_replies rq 1
wire_size rd 1
asset_next rd 1
asset_count rd 1
scroll_y rd 1
img_path rb PROCESS_PATH_BYTES
images rb IMG_BYTES
img_count rd 1
image_fit_storage
IMAGE_LIMIT=1
RECORD_SIZE=20
RECORD_MAX=256
HTML_RULE_GLYPH=0xf100
HTML_LIST_LIMIT=16
STYLE_ENTRY_BYTES=48
inline_image_storage
include 'user/webview/list-state.inc'
style_stack rb 64*STYLE_ENTRY_BYTES
TABLE_CELL_CAP=64
TABLE_MIN_CELL=18
include 'user/webview/table-state.inc'
line_start rd 1
records rq 1
overflowed db 1
image_box_limit rd 1
image_box_width rd 1
image_box_height rd 1
form_storage
DISCLOSURE_MAX=64
tab_toggles=0
active_tab rq 1
test_toggles rd DISCLOSURE_MAX
doc_url rb URL_MAX+1
page_base rb URL_MAX+1
page_path rb PROCESS_PATH_BYTES
page_network db 1
base_changed db 1
base_host rb 254
base_seen db 1
refresh_ref rq 1
refresh_delay db 1
refresh_hops db 1
refresh_text rb URL_MAX+1
history_listing db 1
document_plain db 1
http_encoding db 1
source_mode db 1
raw rq 1
raw_size rd 1
reference rb URL_MAX+1
html_cursor rq 1
html_end rq 1
attrs rq 1
tag_end rq 1
close_tag db 1
tag_name rb 24
encoding_probe db 1
document_docx db 1
docx_root db 1
docx_body db 1
docx_prefix rb 24
docx_prefix_len db 1
docx_attr_name rb 28
docx_run db 1
docx_run_properties db 1
docx_paragraph_properties db 1
docx_text db 1
skip_tag rd 1
right_margin rd 1
margin rd 1
layout_x rd 1
layout_y rd 1
line_height rd 1
total_glyphs rd 1
word_start rd 1
need_space db 1
http_client_storage
address rb URL_MAX+1
search_engine rb 256
image_converter rb 256
asset_mode db 1
images_hidden db 1
font_compact db 1
css_hidden db 1
control_down db 1
popup db 1
assert $-rbp <= 327680
host_tree rb SHEET_TREE_BYTES
host_cache rb CACHE_BYTES
host_assets rb 1024*1024
host_wire rb WIRE_BYTES
host_raw rb RAW_MAX
test_records rb RECORD_MAX*RECORD_SIZE
test_table_frames rb TABLE_STACK_BYTES
test_table_boxes rb TABLE_BOX_BYTES
anchor_count rd 1
anchors rb 256*12
page_bottom rd 1
host_navigation rq 1
frame rd 16*14
test_pixels rd 8*4
assert $-rbp <= 7*1024*1024
end virtual
        push rbp
        push rbx
        push r12
        push r13
        push r14
        push r15
        mov rbp,rdi
        mov dword [page_bottom],BOTTOM_Y
        mov rbx,r8
        lea rax,[test_toggles]
        mov [active_tab],rax
        lea rax,[test_table_frames]
        mov [table_stack],rax
        lea rax,[test_table_boxes]
        mov [table_boxes],rax
        lea rax,[host_tree]
        mov [sheet_tree],rax
        lea rax,[host_cache]
        mov [cache_base],rax
        lea rax,[host_wire]
        mov [wire],rax
        lea rax,[host_raw]
        mov [raw],rax
        push rcx
        push rdx
        mov rdi,rsi
        xor eax,eax
        mov ecx,8192
        repne scasb
        sub rdi,rsi
        lea ecx,[rdi-1]
        push rsi
        push rcx
        lea rdi,[request]
        rep movsb
        mov eax,[rsp]
        call load_browser_settings
        pop rcx
        pop rdi
        lea rsi,[proxy_section]
        lea rdx,[proxy_key]
        call ini_value
        jc .base
        call set_http_proxy
.base:
        pop rsi
        lea rdi,[url]
        mov ecx,URL_MAX
        call copy_bounded_text
        pop rsi
        cmp dword [rbx+48],88
        je .form
        cmp byte [rsi],'^'
        je .image
        cmp byte [rsi],'!'
        je .session
        cmp byte [rsi],'<'
        je .form
        cmp byte [rsi],'@'
        je .omnibox
        cmp byte [rsi],0
        je .parse
        call resolve_http_reference
        jc .bad
        lea rdi,[url]
        lea rsi,[next_url]
        mov ecx,URL_MAX
        call copy_bounded_text
.parse:
        call parse_url
        jc .bad
.report:
        lea rax,[url]
        mov [rbx],rax
        lea rax,[suggested_path]
        mov [rbx+8],rax
        lea rax,[hostname]
        mov [rbx+16],rax
        lea rax,[request]
        mov [rbx+24],rax
        mov eax,[req_len]
        mov [rbx+32],eax
        mov eax,[remote_port]
        mov [rbx+36],eax
        jmp .bad
.image:
        xor r12d,r12d
        xor r13d,r13d
        cmp byte [rsi+1],'w'
        jne .height
        mov r12d,432
.height:
        cmp byte [rsi+2],'h'
        jne .build
        mov r13d,71
.build:
        lea rsi,[url]
        mov rdi,rsi
        mov ecx,URL_MAX+1
        xor eax,eax
        repne scasb
        sub rdi,rsi
        lea ecx,[rdi-1]
        lea rdi,[next_url]
        mov eax,URL_MAX
        call decode_attribute_text
        test eax,eax
        jle .bad
        call image_request_url
        jc .bad
        jmp .parse
.session:
        push rsi
        call parse_url
        pop rsi
        jc .bad
        push rbx
        lea r12,[rsi+1]
        cmp dword [rbx+48],90
        je .lookup
        cmp dword [rbx+48],91
        jne .fragment
        mov byte [asset_mode],ASSET_SHEET
.lookup:
        call cache_lookup
        mov rdi,[rbx+40]
        cmp byte [rdi],'p'
        jne .fragment
        call cache_clear
.fragment:
        lea r13,[r12+1]
        call consume_response
        cmp byte [r12],0
        jne .fragment
        pop rbx
        cmp dword [rbx+48],0
        je .session_redirect
        cmp dword [body_state],H_DONE
        jne .bad
        mov rdi,[rbx+40]
        cmp byte [rdi],'r'
        sete byte [redirects]
        call http_output_commit
        mov rdi,[rbx+40]
        mov al,[rdi]
        cmp al,'c'
        jne .age
        call cache_clear
.age:
        cmp al,'e'
        sete dl
        movzx edx,dl
        add edx,199
        mov [cache_ticks],rdx
        cmp al,'i'
        jne .key
        mov byte [asset_mode],1
.key:
        cmp al,'k'
        jne .retry
        inc byte [url+9]
.retry:
        cmp al,'b'
        sete [cache_refresh]
        jne .fragment_key
        call cache_lookup
        jc .bad
        mov byte [cache_refresh],0
        jmp .reset
.fragment_key:
        cmp al,'f'
        jne .reset
        lea rdi,[url]
        xor eax,eax
        mov ecx,URL_MAX
        repne scasb
        mov byte [rdi-2],'x'
.reset:
        mov dword [raw_size],0
        mov dword [host_raw],0
        mov byte [document_plain],0
        mov byte [http_encoding],0
        mov dword [wire_size],0
        mov dword [host_wire],0
        call cache_lookup
        jnc .bad
        cmp dword [rbx+48],90
        jne .asset_result
        cmp byte [document_plain],1
        jne .bad
        cmp byte [http_encoding],6
        jne .bad
        lea rax,[host_raw]
        mov [rbx+24],rax
        mov eax,[raw_size]
        mov [rbx+32],eax
        jmp .bad
.asset_result:
        lea rax,[host_wire]
        mov [rbx+24],rax
        mov eax,[wire_size]
        mov [rbx+32],eax
        jmp .bad
.session_redirect:
        cmp dword [body_state],H_REDIRECT
        jne .bad
        lea rsi,[location]
        lea rdi,[url]
        mov ecx,URL_MAX
        call copy_bounded_text
        jmp .parse
.form:
        mov [raw],rsi
        mov rdi,rsi
        xor eax,eax
        mov ecx,65536
        repne scasb
        dec rdi
        mov [html_end],rdi
        sub rdi,rsi
        mov [raw_size],edi
        mov dword [right_margin],720
        lea rax,[test_records]
        mov [records],rax
        call reset_line_height
        lea rdi,[doc_url]
        lea rsi,[url]
        mov ecx,URL_MAX
        call copy_bounded_text
        cmp dword [rbx+48],96
        sete [source_mode]
        push rbx
        call select_page_base
        pop rbx
        cmp dword [rbx+48],93
        jne .sheet_test
        cmp dword [sheet_links],0
        je .bad
        xor eax,eax
        call sheet_target
        jc .bad
        jmp .resolved
.sheet_test:
        cmp dword [rbx+48],92
        jne .single
        mov rax,[rbx+40]
        mov [css_replies],rax
        jmp .multiple
.single:
        cmp dword [rbx+48],94
        jne .ordinary
.multiple:
        mov byte [css_test],1
        mov rdi,[rbx+40]
        mov [wire],rdi
        xor eax,eax
        mov ecx,65536
        repne scasb
        sub rdi,[wire]
        dec edi
        mov [wire_size],edi
        push rbx
        call prepare_sheets
.fetch:
        call start_sheet
        jnc .fetched
        mov rsi,[css_replies]
        test rsi,rsi
        jz .deliver
        mov [wire],rsi
.response:
        cmp byte [rsi],0
        je .tail
        cmp byte [rsi],30
        je .another
        inc rsi
        jmp .response
.another:
        lea rax,[rsi+1]
        mov [css_replies],rax
        jmp .size
.tail:
        mov [css_replies],rsi
.size:
        ; A fixture may prefix the payload with the effective URL and a
        ; unit separator, simulating a completed HTTP redirect.
        mov rdi,[wire]
        mov rcx,rsi
        sub rcx,rdi
        jz .length
        mov al,31
        repne scasb
        jne .length
        push rsi
        mov rsi,[wire]
        mov [wire],rdi
        lea rcx,[rdi-1]
        sub rcx,rsi
        mov eax,URL_MAX
        cmp rcx,rax
        cmova rcx,rax
        lea rdi,[url]
        rep movsb
        mov byte [rdi],0
        pop rsi
.length:
        sub rsi,[wire]
        mov [wire_size],esi
.deliver:
        call finish_sheet
        mov byte [asset_mode],0
        jmp .fetch
.fetched:
        pop rbx
        lea rax,[url]
        mov [rbx],rax
        mov eax,[sheet_remote_started]
        mov [rbx+32],eax
        jmp .layout
.ordinary:
        cmp dword [rbx+48],87
        jne .html_test
        mov byte [document_docx],1
        mov dword [style],STYLE_PRE
        jmp .records
.html_test:
        cmp dword [rbx+48],85
        je .records
        cmp dword [rbx+48],86
        je .records
        cmp dword [rbx+48],88
        jne .pixels
.records:
        mov byte [css_test],2
        jmp .layout
.pixels:
        cmp dword [rbx+48],89
        jne .other
        mov byte [css_test],1
        mov dword [right_margin],14
        jmp .layout
.other:
        cmp dword [rbx+48],95
        sete [css_test]
        cmp dword [rbx+48],99
        je .link
        cmp dword [rbx+48],96
        jb .layout
        cmp dword [rbx+48],98
        ja .layout
        cmp dword [rbx+48],97
        jne .refresh
        mov byte [refresh_hops],5
.refresh:
        call refresh_target
        jc .bad
        jmp .resolved
.link:
        mov rsi,[rbx+40]
        lea rdi,[reference]
        mov ecx,URL_MAX
        call copy_bounded_text
        lea rsi,[reference]
        call resolve_link_target
        jc .bad
.resolved:
        lea rdi,[url]
        mov ecx,URL_MAX
        call copy_bounded_text
        jmp .report
.layout:
        cmp dword [rbx+48],88
        jne .layout_ready
        mov rsi,[rbx+40]
        cmp byte [rsi],'1'
        jne .layout_ready
        mov eax,8
        call disclosure_toggle_key
.layout_ready:
        mov rsi,[raw]
        mov [html_cursor],rsi
        push rbx
.tag:
        mov rsi,[html_cursor]
        cmp rsi,[html_end]
        jae .enter
        lodsb
        mov [html_cursor],rsi
        cmp al,'<'
        je .read
        cmp byte [css_test],2
        jne .tag
        cmp dword [disclosure_hidden],0
        jne .tag
        cmp dword [sheet_hidden_depth],0
        jne .tag
        cmp dword [skip_tag],0
        jne .tag
        cmp byte [document_docx],0
        je .scalar
        cmp byte [docx_text],0
        je .tag
.scalar:
        movzx eax,al
        cmp al,'&'
        jne .utf8
        call read_entity
        jmp .emit
.utf8:
        cmp al,128
        jb .emit
        call decode_document_byte
.emit:
        call emit_document_scalar
        jmp .tag
.read:
        call read_tag
        jmp .tag
.enter:
        cmp byte [css_test],0
        je .submit
        pop rbx
        cmp byte [css_test],2
        jne .css_result
        push rbx
        call bind_form_controls
        call table_finish_document
        mov eax,[layout_x]
        mov ecx,[total_glyphs]
        call align_line
        call block_finish_document
        pop rbx
        cmp dword [rbx+48],85
        jne .table_pixels
        mov rax,qword [form_labels+fl_target]
        test rax,rax
        jz .bad
        lea rax,[rax+fc_name]
        mov [rbx+24],rax
        mov dword [rbx+32],256
        jmp .bad
.table_pixels:
        cmp dword [rbx+48],86
        jne .text_result
        mov rsi,[rbx+40]
        movzx eax,byte [rsi]
        sub eax,'0'
        mov [scroll_y],eax
        push rbx
        call paint_table_boxes
        pop rbx
        lea rax,[frame]
        mov [rbx+24],rax
        mov dword [rbx+32],16*14*4
        jmp .bad
.text_result:
        mov rax,[records]
        mov [rbx+24],rax
        imul eax,[total_glyphs],RECORD_SIZE
        mov [rbx+32],eax
        jmp .bad
.css_result:
        cmp dword [rbx+48],89
        je .paint
        ; The result ABI exposes alignment after the two colours.
        mov eax,[layout_align]
        mov [link_id],eax
        lea rax,[style]
        mov [rbx+24],rax
        jmp .bad
.paint:
        ; The natural image is 200x100 and the decoder sampled it to 8x4.
        ; A second fixture keeps the same pixels at their natural size.
        lea rdi,[test_pixels]
        mov qword [images+img_pointer],rdi
        mov eax,1
.number:
        stosd
        inc eax
        cmp eax,33
        jb .number
        mov dword [img_count],1
        mov dword [images+img_w],8
        mov dword [images+img_h],4
        mov dword [images+img_x],1
        mov rdi,[rbx+40]
        cmp byte [rdi],'n'
        jne .scroll
        mov dword [images+img_original_w],8
        mov dword [images+img_original_h],4
.scroll:
        movzx eax,byte [rdi+1]
        sub eax,'0'
        mov [scroll_y],eax
        push rbx
        call paint_images
        pop rbx
        lea rax,[frame]
        mov [rbx+24],rax
        mov dword [rbx+32],16*14*4
        jmp .bad
.submit:
        call bind_form_controls
        lea r12,[form_slots]
        call form_submit
        pop rbx
        cmp dword [req_len],0
        je .bad
        mov rsi,[rbx+40]
        test rsi,rsi
        jz .report
        mov eax,[rbx+48]
        mov [status_code],eax
        lea rdi,[url]
        mov ecx,URL_MAX
        call copy_bounded_text
        call form_redirect
        jc .bad
        jmp .report
.omnibox:
        push rsi
        lea rsi,[url]
        lea rdi,[address]
        mov ecx,URL_MAX
        call copy_bounded_text
        pop rsi
        cmp byte [rsi+1],'s'
        jne .auto
        call EventSearchWeb
        jmp .result
.auto:
        call EventSubmitOmnibox
.result:
        mov rax,[host_navigation]
        mov [rbx],rax
        movzx eax,byte [images_hidden]
        mov [rbx+32],eax
        movzx eax,byte [css_hidden]
        movzx edx,byte [font_compact]
        lea eax,[rax+rdx*2]
        mov [rbx+36],eax
        lea rax,[address]
        mov [rbx+8],rax
.bad:
        pop r15
        pop r14
        pop r13
        pop r12
        pop rbx
        pop rbp
        ret
navigate:
        cmp dword [form_count],0
        je .address
        lea rdi,[url]
        mov ecx,URL_MAX
        call copy_bounded_text
        call parse_url
        jc .bad
        cmp byte [form_pending],0
        jne form_make_post
        ret
.bad:
        mov dword [req_len],0
        ret
.address:
        mov [rbx],rsi
        ret
include 'user/webview/page-base.inc'
decode_document_byte:
        jmp read_scalar
probe_xml_encoding:
probe_meta_encoding:
        ud2
opening_tag:
        cmp r14d,T_A
        jne .nonlink
        call link_left_margin
        add [layout_x],eax
.nonlink:
        cmp r14d,T_TABLE
        je layout_table_open
        cmp r14d,T_ROW
        je layout_table_row
        cmp r14d,T_CELL
        je layout_table_cell
        cmp r14d,T_TABLE_HEADER
        je layout_table_cell
        cmp r14d,T_OL
        je layout_list_open
        cmp r14d,T_UL
        je layout_list_open
        cmp r14d,T_LI
        je layout_list_item
        cmp r14d,T_BR
        je newline
        cmp byte [css_test],0
        je tag_done
        cmp r14d,T_IMG
        jne .scope
        lea r15,[images]
        mov dword [r15+img_original_w],200
        mov dword [r15+img_original_h],100
        call image_dimensions
        mov eax,[r15+img_view_w]
        mov [foreground],eax
        mov eax,[r15+img_view_h]
        mov [background],eax
        movzx eax,byte [image_box_align]
        mov [layout_align],eax
        movzx eax,byte [image_box_block]
        movzx edx,byte [image_box_float]
        lea eax,[rax+rdx*2]
        mov [style],eax
        call read_float_clear
        shl eax,3
        or [style],eax
        cmp byte [image_box_float],0
        je .image_done
        mov eax,[float_margin]
        shl eax,8
        or eax,[float_margin+4]
        mov [foreground],eax
        mov eax,[float_margin+8]
        shl eax,8
        or eax,[float_margin+12]
        mov [background],eax
.image_done:
        ret
.scope:
        cmp word [tag_name],'w:'
        jne .html
        mov word [docx_prefix],'w:'
        mov byte [docx_prefix_len],2
        lea r8,[tag_name+2]
        jmp docx_apply_run_property
.html:
        cmp byte [css_test],2
        jne .font
        call push_style
        jc tag_done
        jmp apply_inline_style
.font:
        cmp r14d,T_SMALL
        jb .normal
        cmp r14d,T_SUB
        ja .normal
        call inline_script_style
.normal:
        cmp r14d,T_BODY
        je .node
        cmp dword [depth],64
        jae tag_done
        inc dword [depth]
.node:
        call sheet_save_node
        jmp apply_inline_style
closing_tag:
        cmp r14d,T_TABLE
        je layout_table_close
        cmp r14d,T_ROW
        je layout_table_end_row
        cmp r14d,T_CELL
        je layout_table_end_cell
        cmp r14d,T_TABLE_HEADER
        je layout_table_end_cell
        cmp r14d,T_LI
        je layout_list_end_item
        cmp r14d,T_OL
        je layout_list_close
        cmp r14d,T_UL
        je layout_list_close
        cmp byte [css_test],2
        je restore_style
record_tag_anchor:
tag_done:
        ret
source_editor_program:
address_limit:
launch_webview_tool:
download_file_error:
download_write_error:
download_http_error:
close_http_connection:
http_url_changed:
start_http_request:
        ud2
background_fetch:
        ret
attr_src db 'src',0
include 'user/webview/image-source.inc'
include 'user/webview/image-converter.inc'
include 'user/webview/omnibox.inc'
; Host equivalent of the two WebView calls used by the address field.
wv_encode_search:
        jmp encode_search
wv_navigate_with_mode:
        mov [host_navigation],rdi
        ret
; CMM_HANDLERS
RIGHT_X=732
VIEW_HEIGHT=454
STYLE_BOLD=1
STYLE_ITALIC=2
STYLE_UNDERLINE=4
include 'user/webview/space-state.inc'
STYLE_STRIKE=64
STYLE_BIG=16
STYLE_MEDIUM=32
STYLE_SMALL=128
include 'user/webview/vertical-style.inc'
ready_text:
layout_document:
set_scroll:
begin_download:
        ret
local_file_path:
        stc
        ret
include 'user/webview/response-body.inc'
; Use a known non-default charset index to test metadata restoration.
; The desktop peer exercises the actual charset parser.
charset_parameter:
        mov eax,6
        ret
cache_clock:
        mov rdx,[cache_ticks]
        ret
disk_cache:
        xor eax,eax
        ret
asset_resize:
        ; The wrapper only stores one tiny HTTP body. Address the buffer
        ; relative to Assets because the compiled code owns RBP.
        lea rax,[rdi+host_assets-asset_cache]
        cmp esi,1024*1024
        jbe .ok
        mov rax,-1
.ok:
        ret
include 'user/webview/response-cache.inc'
include 'user/webview/sheet-loader.inc'
include 'user/webview/css.inc'
include 'user/webview/docx-format.inc'
include 'user/webview/docx-layout.inc'
include 'user/webview/docx-table.inc'
include 'user/webview/docx-merge.inc'
include 'user/webview/image-size.inc'
CLIENT_W=16
TOP_Y=1
BOTTOM_Y=13
include 'user/webview/image-paint.inc'
include 'user/webview/html-token.inc'
include 'user/webview/style-stack.inc'
include 'user/webview/page-font.inc'
include 'user/webview/line-layout.inc'
include 'user/webview/document-scalar.inc'
include 'user/webview/list-layout.inc'
include 'user/webview/tables.inc'
include 'user/webview/bmp.inc'
include 'user/webview/form-layout.inc'
include 'user/webview/form-submit.inc'
include 'user/webview/cookies.inc'
include 'user/common/decimal.inc'
include 'user/common/http-url.inc'
include 'user/common/http-proxy.inc'
include 'user/common/http-response.inc'
include 'user/common/http-redirect.inc'
include 'user/common/utf8.inc'
include 'user/common/ini.inc'
include 'user/common/fileio.inc'
"""
DRIVER = r"""
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct result { char *url, *name, *host, *request; unsigned length, port; char *redirect; unsigned status; };
extern void build(void *, char *, char *, char *, struct result *);
int main(int argc, char **argv) {
    static char storage[7*1024*1024] = {0};
    struct result r = {0};
    if (argc == 6) {
        r.redirect = argv[4];
        r.status = atoi(argv[5]);
    } else if (argc != 4) return 1;
    build(storage, argv[1], argv[2], argv[3], &r);
    if (r.status == 85 || r.status == 86 || r.status == 87 || r.status == 88 || r.status == 91 || r.status == 90 || r.status == 89) {
        if (r.length) fwrite(r.request, 1, r.length, stdout);
        return 0;
    }
    if (r.status == 92 || r.status == 94 || r.status == 95) {
        if (r.status == 92) printf("%u %s ",r.length,r.url);
        if (r.status == 94) printf("%u ",r.length);
        unsigned data[4];
        memcpy(data,r.request,sizeof data);
        printf("%u %06x %06x %u",data[0],data[1],data[2],data[3]);
        return 0;
    }
    if (argv[3][0] == '@') {
        if (!r.name || strcmp(r.name, argv[2])) return 2;
        printf("%u%u%s", r.length, r.port, r.url ? r.url : "");
        return 0;
    }
    if (!r.url) return 0;
    printf("%s\n%s\n%s:%u\n", r.url, r.name, r.host, r.port);
    fwrite(r.request, 1, r.length, stdout);
}
"""


def check_asset_cache(assembler,folder,arch,mac):
    sys.path.insert(0,str(ROOT/'tools'))
    from cmm64 import read_source, translate
    (folder/'disk-cache.h').write_text(translate(read_source(ROOT/'user/webview/disk-cache.cmm')))
    disk=folder/'disk-cache'
    subprocess.run(['cc','-I',folder,Path(__file__).with_name('webview-disk-cache.c'),
                    '-o',disk],check=True)
    subprocess.run([disk],check=True)
    src,blob=folder/'cache.asm',folder/'cache.bin'
    src.write_text("""use64
org 0x100400000
ASSET_SHEET=4
WIRE_BYTES=1048576
URL_MAX=4095
        jmp asset_lookup
        align 16
        jmp asset_store
        align 16
        jmp page_lookup
        align 16
        jmp page_store
asset_resize:
        jmp qword [rdi+16]
include 'user/webview/asset-cache.inc'
""")
    subprocess.run([assembler,"-iInclude 'fasm2.inc'",src,blob],cwd=ROOT,check=True)
    prefix='_' if mac else ''
    stub,exe=folder/'cache.S',folder/'cache'
    stub.write_text(f""".text
.globl {prefix}lookup
.globl {prefix}store
{prefix}lookup:
.incbin "{blob}",0,16
{prefix}store:
.incbin "{blob}",16,16
.globl {prefix}page_lookup
{prefix}page_lookup:
.incbin "{blob}",32,16
.globl {prefix}page_store
{prefix}page_store:
.incbin "{blob}",48
""")
    subprocess.run(['cc',*arch,stub,Path(__file__).with_name('webview-cache.c'),'-o',exe],check=True)
    subprocess.run([exe],check=True)


def handler_code(folder, name):
    # Use the application's translated handlers and the same native URL encoder.
    # The host harness keeps WebView's writable data relative to RBP.
    sys.path.insert(0, str(ROOT/'tools'))
    import cmm64
    app = ROOT/'user/webview'
    source = cmm64.read_source(app/(name+'.cmm'))
    if name == 'omnibox':
        source = cmm64.read_source(app/'bindings.cmm') + '\n' + source
    path = folder/(name+'.c')
    path.write_text('typedef unsigned char byte; typedef unsigned dword; '
                    'typedef unsigned long addr, qword;\n' + cmm64.translate(source))
    asm = cmm64.compile_c(path, os.getenv('CLANG','clang'), extra_flags=('-fomit-frame-pointer',))
    code = cmm64.fasm_source(asm, name, '0')
    if name == 'cookies':
        # All session state is passed explicitly via the SysV ABI.
        return code
    # Relocate compiler temporaries to an unused SysV callee-saved register.
    # Keep RBP intact even when the compiler selects BPL for an 8-bit value.
    for reg in ('r15', 'r14', 'r13', 'r12'):
        if not re.search(r'\b'+reg+r'[bdw]?\b', code):
            aliases = {'rbp': reg, 'ebp': reg+'d', 'bp': reg+'w', 'bpl': reg+'b'}
            return re.sub(r'\b(?:rbp|ebp|bp|bpl)\b', lambda m: aliases[m[0]], code)
    raise ValueError('no spare register for the omnibox fixture')


def check(assembler):
    with TemporaryDirectory() as tmp:
        folder = Path(tmp)
        src, blob = folder/'build.asm', folder/'build.bin'
        handlers = '\n'.join(handler_code(folder, name) for name in ('omnibox', 'cookies'))
        src.write_text(WRAPPER.replace("; CMM_HANDLERS", handlers))
        subprocess.run([assembler, "-iInclude 'fasm2.inc'", src, blob], cwd=ROOT, check=True)
        mac = platform.system() == 'Darwin'
        symbol = '_build' if mac else 'build'
        stub, driver, exe = folder/'build.S', folder/'main.c', folder/'build'
        stub.write_text(f'.text\n.globl {symbol}\n{symbol}:\n.incbin "{blob}"\n')
        driver.write_text(DRIVER)
        arch = ['-arch', 'x86_64'] if mac else []
        check_asset_cache(assembler,folder,arch,mac)
        subprocess.run(['cc', *arch, stub, driver, '-o', exe], check=True)
        ini = '[Notes]\r\nWinX=10\r\n[WebView]\r\nproxy_address = '
        proxy = 'http://relay.test:8081/get?site='
        origin = 'https://example.test/a/b%20c.txt?q=1&b=2+c#frag'

        def run(base, ref='', config=ini+proxy, redirect=()):
            return subprocess.check_output([exe, config, base, ref, *redirect], timeout=5)

        for config in ('', '[Other]\nproxy_address='+proxy, ini+'https://relay/?site=',
                       ini+proxy+'#', ini+proxy+' '*2+'bad=', ini+'http://x/'+('a'*250)+'?q=',
                       ini+'http://relay:65536/?site=', ini+'http://relay/'):
            assert not run(origin, config=config), config
        for bad in ('https:///a', 'https://host:0/', 'https://a b/', 'https://host/\r\nX:1',
                    'https://user:pass@host/'):
            assert not run(bad), bad
        for ref, target, name in (
                ('', origin, 'b c.txt'),
                ('../out', 'https://example.test/out', 'out'),
                ('//cdn.test/a/../p.png', 'https://cdn.test/p.png', 'p.png'),
                ('?new', 'https://example.test/a/b%20c.txt?new', 'b c.txt'),
                ('#here', origin.split('#')[0]+'#here', 'b c.txt'),
                ('HTTPS://h.test', 'HTTPS://h.test', 'index.html'),
                ('https://b/a/../../c', 'https://b/c', 'c'),
                ('https://x/'+'%'*4085, 'https://x/'+'%'*4085, 'index.html')):
            escaped = target.split('#')[0].replace('%','%25').replace('&','%26').replace('+','%2B')
            expected = (f'{target}\n/{name}\nrelay.test:8081\nGET /get?site={escaped} HTTP/1.1\r\n'
                        'Host: relay.test:8081\r\nConnection: close\r\n\r\n').encode()
            assert run(origin, ref) == expected, ref[:50]
        direct = 'http://host.test/test?k=1&v=+'
        expected = (f'{direct}\n/test\nhost.test:80\nGET /test?k=1&v=+ HTTP/1.1\r\n'
                    'Host: host.test\r\nConnection: close\r\n\r\n').encode()
        assert run(direct) == run(origin, direct) == expected
        for leaf in ('报告 1.txt', 'a😀.bin', 'файл', '中'*1350):
            resource = '/目录/'+leaf+'?q=文%20&x=+#frag'
            wire = url_quote(resource.split('#')[0], safe='/%?=&+')
            name = leaf if len(leaf) <= 255 else 'index.html'
            base = 'http://host.test'+resource
            assert run(base) == (f'{base}\n/{name}\nhost.test:80\nGET {wire} HTTP/1.1\r\n'
                                 'Host: host.test\r\nConnection: close\r\n\r\n').encode()
            base = 'https://x'+resource
            relay = wire.replace('%','%25').replace('&','%26').replace('+','%2B')
            assert run(base) == (f'{base}\n/{name}\nrelay.test:8081\nGET /get?site=https://x{relay} HTTP/1.1\r\n'
                                 'Host: relay.test:8081\r\nConnection: close\r\n\r\n').encode()
        assert run(direct, origin) == run(origin)
        assert not run(direct, origin, config='')
        def cached(policy='public, MAX-AGE=2', extra='', action='', source=direct, mode='91'):
            reply = ('!HTTP/1.1 200 OK\r\nCaChe-Control: '+policy+'\r\n'+extra+
                     'Content-Length: 4\r\n\r\nbody')
            return run(source, reply, '', (action,mode))
        assert cached() == cached('max-age=2') == b'body'
        for action in ('expire','clear','bypass','redirect','image','key'):
            assert not cached(action=action),action
        for policy in ('no-store','private, max-age=2','max-age=2, no-cache','max-age=0',
                       'max-age=2junk','max-age=2,max-age=3','max-age=-2','public'):
            assert not cached(policy),policy
        for header in ('Set-Cookie: id=', 'Vary: Accept', 'Pragma: no-cache',
                       'Cache-Control: no-store', 'Age: 1'):
            assert not cached(extra=header+'\r\n'),header
        print('PASS WebView asset reuse, expiry, reload, policy vetoes and key isolation')
        def page(action='', url='http://host.test/test#one', policy='max-age=2'):
            return cached(policy,'Content-Type: text/plain; charset=ISO-8859-5\r\n',action,url,'90')
        assert page() == page('fragment') == page(url='http://host.test/test#?anchor') == b'body'
        for action in ('expire','clear','bypass','redirect','image','key','post'):
            assert not page(action),action
        assert not page(url=direct) and not page(policy='no-store')
        print('PASS WebView page body, text mode, charset, fragment reuse, POST and query exclusion')
        def session(*values, source=direct, target=direct):
            reply = ('!HTTP/1.1 103 Early Hints\r\nSet-Cookie: early=no\r\n\r\n'
                     'HTTP/1.1 302 Found\r\nLocation: '+target+'\r\n')
            reply += ''.join('SeT-CoOkIe: '+v+'\r\n' for v in values)
            return run(source, reply+'\r\n')
        def cookies(value):
            return expected.replace(b'Connection:', b'Cookie: '+value+b'\r\nConnection:')
        assert session('a=one; Path=/', 'A=2', 'a=3=4', 'b=x', 'b=') == cookies(b'A=2; a=3=4')
        assert session('id=1', 'id2=2', 'id=') == cookies(b'id2=2')
        for age in ('0', '000', '-1', '-99999999999999999999'):
            assert session('sid=first', 'sid=gone; Path=/; MaX-AgE = '+age, 'a=b') == cookies(b'a=b')
        for age in ('', '-', '+0', '0x', '12345678901234567890'):
            assert session('sid=first', 'sid=next; Max-Age='+age) == cookies(b'sid=next')
        assert session('sid=first', 'sid=; Secure', 'sid=gone; Max-Age=0; Secure') == cookies(b'sid=first')
        assert session('a=x',source='http://HOST.TEST:80/') == cookies(b'a=x')
        for source in ('http://host.test:81/', 'http://sub.host.test/', origin):
            assert session('id=x',source=source) == expected
        assert session('id=x',target=origin) == run(origin)
        assert session('id=x',source=origin,target='http://relay.test:8081/') == run('http://relay.test:8081/')
        assert session('=x','broken','a@b=x','x y=z','sid=x; sEcUrE; Path=/','x=a\tb') == expected
        assert session('a='+'x'*4084, 'b=1') == cookies(b'a='+b'x'*4084)
        assert session('a='+'x'*4085, 'b=1') == cookies(b'b=1')
        # host.test + NUL and two words add 14 bytes to each pair.
        fill = [str(i)+'='+'x'*4080 for i in range(4)]
        assert session(*fill,'0='+'z'*4084) == cookies(fill[0].encode())
        assert session(*fill,'0=','1=','2=','3=','a=ok') == cookies(b'a=ok')
        print('PASS WebView session cookies, fragmented headers, origin isolation and limits')
        converter = 'http://images.test:8080/convert?url='
        def image(src, dims='wh', endpoint=converter):
            result = run(src, '^'+dims, '[WebView]\nimage_converter='+endpoint)
            return result.split(b'\n',1)[0].decode()
        icon = 'https://origin.test/icons/a.SvG?x=y+1&z=%25#private'
        escaped = converter+'https://origin.test/icons/a.SvG%3Fx%3Dy%2B1%26z%3D%2525'
        assert image(icon.replace('&z','&amp;z'),'--') == escaped+'&output=png'
        assert not image('https://a.test/i.svg?a=&#0;')
        for dims,tail in [('wh','&w=432&h=71&fit=inside'),('w-','&w=432'),('-h','&h=71'),('--','')]:
            assert image(icon,dims) == escaped+'&output=png'+tail
        for ext,fmt in [('SVGZ','png'), ('webP','jpg')]:
            src = 'http://a.test/part.'+ext
            assert image(src,'w-') == converter+src+'&output='+fmt+'&w=432'
        photo = 'http://a.test/photo.webp'
        assert image(photo) == converter+photo+'&output=jpg&w=432'
        assert image(photo,'-h') == converter+photo+'&output=jpg&h=71'
        assert image('http://a.test/photo.jpeg.WeBp?k=1') == 'http://a.test/photo.jpeg?k=1'
        for plain in ('http://a.test/p.png?x=.svg','http://photo.webp/','http://a.test/p.svg.png'):
            assert image(plain) == plain
        for invalid in ('','https://images.test/?url=','http://bad host/?url=',converter+'#'):
            assert not image(icon,endpoint=invalid)
        assert not image('http://user:password@origin.test/a.svg')
        assert not image('file:///private/test.svg')
        small = 'http://a.test/.svg'
        room = 4095-len(image(small))
        assert len(image(small.replace('.svg','x'*room+'.svg'))) == 4095
        assert not image(small.replace('.svg','x'*(room+1)+'.svg'))
        print('PASS optional SVG, SVGZ and WebP conversion, sizing, escaping and URL bounds')
        engine = 'http://search.test/?q='
        settings = '[WebView]\nshow_images=0\nshow_css=0\nsearch_engine='+engine
        def search(query, force=False, config=settings):
            return run(query, '@search' if force else '@auto', config).decode()
        assert search('hi',config=settings+'\nSmall_Font = 1\r\n') == '13'+engine+'hi'
        for invalid in ('0','11','-1','','true'):
            assert search('hi',config=settings+'\nsmall_font='+invalid) == '11'+engine+'hi'
        for query in ('hello', 'a.b c', '中文 +&%#', 'q=x', 'a+b', 'C++', 'A _~.!'):
            assert search(query) == '11'+engine+quote_plus(query), query
        for value in ('/word 1.docx', 'D:/long dir/abc', 'file:///file name', 'about:home',
                      'http://host/path', 'https://x?a=b&c=d'):
            assert search(value) == '11'+value, value
        for value in ('localhost', 'host:8080/path', '10.0.2.2:8888', 'a.b'):
            assert search(value) == '11http://'+value, value
            assert search(value, True) == '11'+engine+quote_plus(value), value
        assert search('abc', config='') == '00https://lite.duckduckgo.com/lite/?q=abc'
        for bad in ('', 'file:///', 'x'*256, 'https://x/#q='):
            assert search('abc', config='[WebView]\nsearch_engine='+bad) == '00'
        exact = 'x'*(4095-len(engine)-3)+'+'
        assert search(exact) == '11'+engine+quote_plus(exact)
        assert search(exact+'x') == search('字'*1365) == '11'
        base = 'http://host.test/path/start?old=1'
        def link(html, ref, document=base):
            return run(document, html, redirect=(ref,'99')).split(b'\n',1)[0].decode()
        header = ('<!-- <base href="/bad/"> --><script>"<base href=/bad/>"</script>'
                  '<style><base href="/bad/"></style><title><base href="/bad/"></title>'
                  '<textarea><base href="/bad/"></textarea><iframe><base href="/bad/"></iframe>'
                  '<img src="before"><BaSe HrEf=" ../stuff/dir/?a=1&amp;b=2 "><base href="/ignored/">')
        assert link(header, 'next') == 'http://host.test/stuff/dir/next'
        assert link(header, '#anchor') == 'http://host.test/stuff/dir/?a=1&b=2#anchor'
        assert link(header, '../file') == 'http://host.test/stuff/file'
        assert link('<base href="//cdn.test/root/">','photo',origin) == 'https://cdn.test/root/photo'
        assert link('<base href="assets/">','file','file:///docs/start.htm') == '/docs/assets/file'
        assert link('<base href="assets/">','file','D:/docs/start.htm') == 'D:/docs/assets/file'
        assert link('<base href="http://host.test/docs/">','/p','/docs/start.htm') == 'http://host.test/p'
        for invalid in ('','javascript:x','file:///root/','http:///','http://x:0/a','http://x:65536/','http://x:8abc/',
                        'http://bad name/','http://user@host/','x'*4096):
            assert link('<base href="'+invalid+'"><base href="/bad/">','ok') == 'http://host.test/path/ok',invalid
        assert link('<base href="javascript:x/">','photo','/docs/start.htm') == '/docs/photo'
        assert link('<base href="/files/index?a#old">','?b','/docs/start.htm') == '/files/index?b'
        assert not link('<base href="/dir/">','x'*4095)
        form = '<form action="submit"><input name=q value=ok></form><base href="/files/">'
        assert run(base,form).startswith(b'http://host.test/files/submit?q=ok\n')
        assert run(base,form.replace('submit','')).startswith(b'http://host.test/path/start?q=ok\n')
        print('PASS HTML base, remote and local resolution, form actions and invalid origins')
        def refresh(content, mode=98, suffix=''):
            html = f'<META http-equiv="ReFrEsH" content="{content}">'+suffix
            return run(base,html,redirect=('',str(mode))).split(b'\n',1)[0].decode()
        assert refresh(" 10; URL= 'next?a=1&amp;b=2' ",suffix='<base href="/new/">') == 'http://host.test/new/next?a=1&b=2'
        assert refresh('0;url=//other.test/p') == 'http://other.test/p'
        assert refresh('0; url=../other') == 'http://host.test/other'
        for value in ('11;url=other', '4294967296;url=other', '0;url=', '0;url='+base,
                      '0;url=file:///page', '0;url=javascript:stop', '10', '0;url=&#0;'):
            assert not refresh(value),value
        for mode in (96,97):
            assert not refresh('0;url=other',mode)
        print('PASS HTML refresh, late base, source mode, self and chain limits')
        def sheet_url(html, document=base, config=''):
            return run(document,html,config,('', '93')).split(b'\n',1)[0].decode()
        external = '<LINK rel="preload StyleSheet" href=" theme.css?x=1&amp;y=2 " media=SCREEN>'
        assert sheet_url(external+'<base href="/assets/">') == 'http://host.test/assets/theme.css?x=1&y=2'
        assert sheet_url(external,'file:///docs/page.htm') == '/docs/theme.css?x=1&y=2'
        assert sheet_url(external,'D:/docs/page.htm') == 'D:/docs/theme.css?x=1&y=2'
        assert not sheet_url(external,config='[WebView]\nshow_css=0')
        assert not sheet_url('<link rel=stylesheet href="file:///private.css">')
        for attrs in ('disabled', 'media=print','type=text/html'):
            assert not sheet_url('<link rel=stylesheet href=one.css '+attrs+'>')
        for rel in ('alternate stylesheet','icon','notstylesheet'):
            assert not sheet_url(f'<link rel="{rel}" href="one.css">')
        def linked(html, payload='span{color:red}'):
            return run(base,html+'<span class="title">','',(payload,'94')).decode()
        internal = '<style>span{color:blue}</style>'
        assert linked(external+internal) == '1 0 0000ff 000000 0'
        assert linked(internal+external) == '1 0 ff0000 000000 0'
        assert linked(external+internal+external) == '1 0 ff0000 000000 0'
        assert linked(external+internal,'\ufeff.title{color:green}') == '1 0 008000 000000 0'
        assert linked(external+internal,'span{color:red!important}') == '1 0 ff0000 000000 0'
        assert linked(external+internal,'span{color:red') == '1 0 0000ff 000000 0'
        assert linked(external+'<link rel=stylesheet href=second.css>') == '2 0 ff0000 000000 0'
        assert linked(''.join(f'<link rel=stylesheet href="{i}.css">' for i in range(20))) == '16 0 ff0000 000000 0'
        print('PASS linked CSS references, deduplication, response order, cascade and limits')
        def imports(root, *replies):
            output = run(base,root+'<span>','',('\x1e'.join(replies),'92')).decode()
            count,last,flags,fg,bg,align = output.split()
            return int(count),last,fg,bg
        root = '<link rel=stylesheet href="css/root.css">'
        late = '<style>/* head */ @IMPORT url("sub/x.css?a=1;b=2") screen; span{color:red}</style><base href="/new/">'
        assert imports(late, 'span{background:blue;color:navy}') == (
            1,'http://host.test/new/sub/x.css?a=1;b=2','ff0000','0000ff')
        assert sheet_url('<style>@import "inner.css";</style>','file:///docs/local.htm') == '/docs/inner.css'
        assert sheet_url('<style>@import url( i.css );</style>','D:/docs/start.htm') == 'D:/docs/i.css'
        assert imports(root, '@charset "utf-8"; @import "sub/a.css"; span{color:green}',
                       "@import url( '../b.css' );span{color:blue}",'span{background:red}') == (
                        3,'http://host.test/path/css/b.css','008000','ff0000')
        assert imports(root, '@import "first.css"; @import "second.css";',
                       '@import "third.css";span{color:red}', 'span{color:blue}', 'span{color:lime}') == (
                        4,'http://host.test/path/css/third.css','0000ff','000000')
        assert imports(root, '@import "foo.css";', '@import "./root.css#cycle";span{color:navy}') == (
                        2,'http://host.test/path/css/foo.css','000080','000000')
        assert imports(root,'@import "a.css" print; @import url(a.css) (min-width:900px);span{color:red}')[0] == 1
        assert imports(root,'@import "a.css"; @import "./a.css";','span{color:red}')[0] == 2
        assert imports(root,'@import "file:///private.css";span{color:red}')[0] == 1
        assert imports(root,'span{color:red} @import "late.css";')[0] == 1
        assert imports(root,*[f'@import "{i}.css";' for i in range(10)])[0] == 7
        assert imports(root,'@import "a.css";span{color:red}', 'span{color:navy !important}')[2] == '000080'
        moved = 'http://cdn.test/assets/theme.css\x1f@import "sub/child.css";span{color:blue}'
        nested = '@import "../theme.css#again";span{color:red;background:navy}'
        assert imports(root+internal+root, moved, nested) == (
            2,'http://cdn.test/assets/sub/child.css','0000ff','000080')
        assert imports(root,'@import "a.css"; @import "b.css";', 'span{color:red}', 'span{color:lime}') == (
            3,'http://host.test/path/css/b.css','00ff00','000000')
        print('PASS CSS imports, effective paths, nested order, cycles, media and depth')
        from struct import iter_unpack
        def listing(html, mode='88'):
            raw = run(base,html,'',('', mode))
            return [(chr(c),x,y,ink,style) for x,c,y,ink,_,style,_,_ in iter_unpack('<HHIIIBBH',raw)]
        from html.entities import html5
        names = ('quot amp lt gt middot nbsp emsp copy laquo reg raquo lsaquo rsaquo '
                 'hellip trade bdquo minus ndash mdash rsquo apos sect ensp emsp13 '
                 'emsp14 numsp puncsp thinsp ldquo rdquo uarr darr rarr larr bull '
                 'percnt times lowast').split()
        encoded = ''.join('&'+name+';' for name in names)
        expected = ''.join(html5[name+';'] for name in names)
        assert ''.join(r[0] for r in listing(encoded)) == expected
        for literal in ('&', '&copy', '&unknown;', '&#;', '&#x;', '&#xG;', '&#65536;', '&#x10000;'):
            assert ''.join(r[0] for r in listing(literal)) == literal, literal
        assert ''.join(r[0] for r in listing('&#X2190;&#8594;')) == '←→'
        def positioned(html, expected):
            actual=[r[:3] for r in listing(html)]
            assert actual==expected,(html,actual)
        positioned('<div style="position:relative;width:240px;padding:6px">'
                   '<div style="position:absolute;top:40px;left:8px;width:80px">A</div>'
                   '<div>B</div></div>X',[('A',8,40),('B',6,6),('X',0,31)])
        positioned('<div style="position:relative;width:200px">A'
                   '<span style="position:absolute;right:1px">ZZ</span>B</div>X',
                   [('A',0,0),('Z',183,0),('Z',191,0),('B',8,0),('X',0,19)])
        positioned('<div style="position:relative;width:200px">'
                   '<div style="position:absolute;bottom:4px;right:1px">ZZ</div>'
                   '<div style="height:80px">A</div></div>X',
                   [('Z',183,57),('Z',191,57),('A',0,0),('X',0,80)])
        positioned('<div style="position:relative;top:10px;left:20px">A</div>B',
                   [('A',20,10),('B',0,19)])
        positioned('<div style="position:relative;width:240px;height:120px">'
                   '<div style="position:absolute;top:50%;left:50%;width:40px;'
                   'height:30px;transform:translate(-50%,-50%)">A</div></div>X',
                   [('A',100,45),('X',0,120)])
        positioned('<div style="display:flex;position:relative;width:240px;gap:10px">'
                   '<div>A</div><div style="position:absolute;right:0;top:12px">Hi</div>'
                   '<div>B</div></div>X',
                   [('A',0,0),('H',224,12),('i',232,12),('B',26,0),('X',0,19)])
        positioned('<div style="width:240px"><div style="position:relative;'
                   'width:calc(100% - 64px);height:80px"><div style="position:absolute;'
                   'right:0;bottom:0">AB</div></div></div>X',
                   [('A',160,61),('B',168,61),('X',0,80)])
        print('PASS CSS absolute and relative positioning, delayed bottom, translate and flow')
        table_css=('<style>.t{display:table;width:240px}.r{display:table-row}'
                   '.c{display:table-cell;width:50%}.g{display:table-row-group}</style>')
        cells='<div class=c>A</div><div class=c>B</div>'
        pair=[('A',0,0),('B',120,0),('X',0,19)]
        positioned('<div style="display:table;width:240px">'
                   '<div style="display:table-cell;width:50%">A</div>'
                   '<div style="display:table-cell;width:50%">B</div></div>X',pair)
        positioned('<style>:root{--layout:table;--unit:table-cell}</style>'
                   '<div style="display:var(--layout);width:240px">'
                   '<div style="display:var(--unit);width:50%">A</div>'
                   '<div style="display:var(--unit);width:50%">B</div></div>X',pair)
        positioned(table_css+'<div class=t><div class=c>A</div>'
                   '<div class=c style="display:none">Y</div><div class=c>B</div></div>X',pair)
        positioned(table_css+'<div>'*70+'Z'+'</div>'*70+'X',[('Z',0,0),('X',0,19)])
        positioned(table_css+'<div class=t>'+cells+'</div>X',pair)
        positioned(table_css+'<div class=t><div class=g><div class=r>'+cells+
                   '</div><div class=r>'+cells+'</div></div></div>X',
                   pair[:2]+[('A',0,19),('B',120,19),('X',0,38)])
        positioned(table_css+'<div class=t><div class=c><div class=t>'+cells+
                   '</div></div><div class=c>C</div></div>X',
                   [('A',0,0),('B',60,0),('C',120,0),('X',0,19)])
        positioned(table_css+'<div class=t><p>A</p></div>X',[('A',0,19),('X',0,57)])
        positioned(table_css+'<div class=t><div class=c style="display:block">A</div>'
                   '<div class=c style="display:block">B</div></div>X',
                   [('A',0,0),('B',0,19),('X',0,38)])
        for spec,shown,bottom in [('max-height:0;overflow:hidden',0,0),
                                  ('max-height:40px;overflow:hidden',2,40),
                                  ('height:20px;overflow:hidden',1,20),
                                  ('max-height:30px',4,76)]:
            positioned('<div style="'+spec+'">A<br>B<br>C<br>D</div>X',
                       [(ch,0 if n<shown else 65535,n*19) for n,ch in enumerate('ABCD')]
                       +[('X',0,bottom)])
        def grid(columns,children,expected,tag='div'):
            html=('<'+tag+' style="display:grid;width:240px;padding:0;margin:0;'
                  'grid-template-columns:'+columns+'">'+children+'</'+tag+'>X')
            actual=[r[:3] for r in listing(html)]
            assert actual==expected,(html,actual)
        def cells(text):
            return ''.join('<div>'+c+'</div>' for c in text)
        grid('80px 2fr 1fr;gap:10px',cells('ABCD'),
             [('A',0,0),('B',90,0),('C',193,0),('D',0,29),('X',0,48)])
        grid('repeat(2, 1fr);gap:6px',cells('AB')+
             '<div style="grid-column:1/-1">C</div>'+cells('D'),
             [('A',0,0),('B',123,0),('C',0,25),('D',0,50),('X',0,69)])
        grid('repeat(auto-fill,minmax(100px,1fr));gap:8px',cells('ABC'),
             [('A',0,0),('B',124,0),('C',0,27),('X',0,46)])
        grid('auto 1fr auto','<div style="display:contents"><div>AAA</div><div>B</div>'
             '<div>CCC</div></div>'+cells('D'),[('A',0,0),('A',8,0),('A',16,0),
             ('B',24,0),('C',216,0),('C',224,0),('C',232,0),('D',0,19),('X',0,38)])
        grid('repeat(6,1fr);gap:8px',''.join('<li><div style="display:contents">'
             '<div style="width:110px">'+c+'</div></div></li>' for c in 'ABC'),
             [('A',0,0),('B',124,0),('C',0,27),('X',0,46)],'ul')
        grid('1fr 1fr','<div><div style="display:grid;grid-template-columns:1fr 1fr">'+
             cells('ABC')+'</div></div>'+cells('DE'),[('A',0,0),('B',60,0),('C',0,19),
             ('D',120,0),('E',0,38),('X',0,57)])
        grid('25% 1fr;gap:1rem',cells('ABC'),
             [('A',0,0),('B',76,0),('C',0,35),('X',0,54)])
        grid('1fr 1fr;gap:2px','<div style="grid-column-start:2">A</div>'+cells('BC'),
             [('A',121,0),('B',0,21),('C',121,21),('X',0,40)])
        for quote in ('"',"'"):
            areas='<style>.outer{display:grid;width:240px;grid-template:auto auto / 60px 1fr;'
            areas+=('grid-template-areas:~a b~ ~a c~;gap:6px}'.replace('~',quote)+
                    '.a{grid-area:a;height:70px}.b{grid-area:b}.c{grid-area:c}</style>')
            rows=listing(areas+'<div class="outer"><div class="c">C</div>'
                         '<div class="b">B</div><div class="a">A</div></div>X')
            assert [x[:3] for x in rows]==[('C',66,25),('B',66,0),('A',0,0),('X',0,70)],rows
        rows=listing('<style>li{margin:0 1vw}</style><div style="display:flex;width:240px;'
                     'justify-content:space-between"><span>A</span><ul style="display:flex;'
                     'list-style:none;margin:0;padding:0"><li>Home</li><li>News</li></ul></div>X')
        assert [r[:3] for r in rows if r[0].isupper()]==[
            ('A',0,0),('H',155,0),('N',201,0),('X',0,19)],rows
        rows=listing('<div style="height:100px"><div style="height:50%">A</div>B</div>X')
        assert [r[:3] for r in rows]==[('A',0,0),('B',0,50),('X',0,100)],rows
        rows=listing('<style>.bar{display:grid;grid-template-columns:repeat(2,1fr);height:5vh}'
                     '.bar div{background:rgb(240,240,240)}</style>'
                     '<div class="bar"><div>A</div><div>B</div></div>X')
        assert [r[:3] for r in rows]==[('A',0,0),('B',360,0),('X',0,22)],rows
        print('PASS CSS grid tracks, spans, areas, contents, intrinsic card widths and nesting')
        def flex(options, children, expected):
            html='<div style="display:flex;width:240px;'+options+'">'+children+'</div>X'
            actual=[r[:3] for r in listing(html)]
            assert actual==expected,(html,actual)
        pair='<div>A</div><div>B</div>'
        flex('justify-content:space-between',pair,[('A',0,0),('B',224,0),('X',0,19)])
        flex('justify-content:center',pair,[('A',104,0),('B',120,0),('X',0,19)])
        flex('flex-direction:row-reverse;gap:8px',pair,[('A',224,0),('B',200,0),('X',0,19)])
        flex('gap:8px',''.join('<div style="flex:1">'+c+'</div>' for c in 'ABC'),
             [('A',0,0),('B',82,0),('C',165,0),('X',0,19)])
        wide='<div style="width:128px">A</div><div style="width:128px">B</div>'
        flex('',wide,[('A',0,0),('B',120,0),('X',0,19)])
        flex('flex-wrap:wrap;gap:6px 4px',wide,[('A',0,0),('B',0,25),('X',0,44)])
        flex('','<div style="flex:0 0 25%">A</div><div>B</div>',
             [('A',0,0),('B',60,0),('X',0,19)])
        flex('align-items:center','<div style="height:60px">A</div><div>B</div>',
             [('A',0,0),('B',16,20),('X',0,60)])
        flex('','<span>A</span><nav style="margin-left:auto"><a href="#" style="margin-left:12px">B</a></nav>',
             [('A',0,0),('B',232,0),('X',0,19)])
        flex('','<div style="display:flex;gap:20px">'+pair+'</div><div>C</div>',
             [('A',0,0),('B',36,0),('C',52,0),('X',0,19)])
        ordered=('<div style="order:+2">A</div><div style="order:-1">B</div>'
                 '<div style="order:-1">C</div>')
        flex('justify-content:center',ordered,[('A',128,0),('B',96,0),('C',112,0),('X',0,19)])
        # A later source item determines the height of the first visual row.
        ordered=ordered.replace('order:', 'width:110px;order:').replace('order:-1','height:44px;order:-1',1)
        flex('flex-flow:wrap row;gap:5px',ordered,[('A',0,49),('B',0,0),('C',115,0),('X',0,68)])
        grid('1fr 1fr;gap:4px',ordered,[('A',0,48),('B',0,0),('C',122,0),('X',0,67)])
        flex('justify-content:center','<div style="flex:1;max-width:80px">A</div><div>B</div>',
             [('A',72,0),('B',152,0),('X',0,19)])
        dot='<input type=radio style="appearance:none;width:8px;height:8px;margin:0 8px">'
        flex('justify-content:center',dot+'<span>B</span>'+dot,[('B',112,0),('X',0,19)])
        flex('justify-content:center',dot*3,[('X',0,8)])
        flex('justify-content:center','<input size=4><div>B</div>',[('B',134,0),('X',0,22)])
        flex('justify-content:center','<div hidden>A</div><input type=hidden>'
             '<span style="grid-template-rows:0fr">B</span><div>C</div>',[('C',112,0),('X',0,19)])
        print('PASS stable CSS order, deferred row heights, flex-flow, max-width and form items')
        print('PASS flex sizing, gaps, wrap, alignment, nested rows and link margins')
        rows=listing('<div style="text-indent:-9999px;text-align:center">A<b>B</b>'
                     '<span style="text-indent:0">C</span></div>D')
        assert [r[0] for r in rows]==list('ABCD'),rows
        assert rows[0][1]==rows[1][1]==65535 and 0<rows[2][1]<720 and rows[3][1]==0,rows
        for indent,x in [('999px',0),('-999px',0),('1000px',65535),('-80em',65535)]:
            rows=listing('<span style="text-indent:'+indent+'">A</span>B')
            assert [r[1] for r in rows]==[x,8],(indent,rows)
        def disclosure(html, toggle=False):
            raw = run(base,html,'',('1' if toggle else '', '88'))
            return ''.join(chr(c) for _,c,*_ in iter_unpack('<HHIIIBBH',raw))
        def siblings(rule,content):
            return disclosure('<style>'+rule+'{display:none}</style>'+content)
        sibs='<div><b>A</b><!--ignore--> <i>B</i><em>C</em><span>D</span></div>'
        assert siblings('div > b + i',sibs).replace(' ','')=='ACD'
        assert siblings('b+i+em',sibs).replace(' ','')=='ABD'
        assert siblings(':is(b,em) ~ span',sibs).replace(' ','')=='ABC'
        assert siblings('b+span',sibs).replace(' ','')=='ABCD'
        assert siblings('b~span','<div><b>A</b></div><span>B</span>')=='AB'
        assert siblings('b + div > i','<b>A</b><div><i>B</i>C</div>')=='AC'
        assert siblings('input:checked ~ div','<input checked type=checkbox><i>A</i><div>B</div>')=='A'
        assert siblings('b:empty + i','<b><!--only comment--></b><i>A</i>B')=='B'
        assert siblings('b:empty + i','<b>X</b><i>A</i>B')=='XAB'
        assert siblings('b:empty + i','<b><span></span></b><i>A</i>B')=='AB'
        controls='<fieldset disabled><input><i>A</i></fieldset><input><i>B</i>'
        assert siblings('input:disabled + i',controls)=='B'
        assert siblings('input:enabled + i',controls)=='A'
        assert siblings('i:disabled','<i disabled>A</i>')=='A'
        languages=('<div lang="pt-BR"><i>A</i><i lang="ptx">B</i>'
                   '<i lang="">C</i><b xml:lang="ru"><i>D</i></b></div>')
        assert siblings('i:lang(PT)',languages)=='BCD'
        assert siblings('i:lang( "ru" )',languages)=='ABC'
        assert siblings('i:not(:lang(pt-br))',languages)=='A'
        assert siblings('i:lang(pt) + i',languages)=='ACD'
        assert siblings('i:lang()',languages)=='ABCD'
        for zero in ('0','0fr','0px'):
            assert disclosure('<style>#box{grid-template-rows:'+zero+'}</style>'
                              '<div id=box>A</div>B')=='B'
        print('PASS CSS adjacent and general siblings, checked controls and folded grid rows')
        section = ('<details><summary><b>Title</b></summary>Body'
                   '<details><summary>Nested</summary>Secret</details></details>End')
        assert disclosure(section) == 'TitleEnd'
        assert disclosure(section,True) == 'TitleBodyNestedEnd'
        opened = section.replace('<details>', '<details open>',1)
        assert disclosure(opened) == 'TitleBodyNestedEnd'
        assert disclosure(opened,True) == 'TitleEnd'
        assert disclosure('<details hidden><summary>A</summary>B</details>C') == 'C'
        assert disclosure('<details><summary>A</summary><script>"</details>"</script>B</details>C') == 'AC'
        assert disclosure('<details><summary hidden>Hidden</summary>Body</details>C') == 'C'
        assert disclosure('<details><summary>Head</summary>1 < 2</details>C') == 'HeadC'
        print('PASS disclosure defaults, toggle, nested summaries, CSS visibility and raw script')
        for value,step,offset in (('normal',19,0),('1.5',24,2),('1.5em',24,2),('150%',24,2),
                                  ('18pt',24,2),('31px',31,6),('5px',16,-1),('0',19,0),
                                  ('900px',200,90),('8',80,30),('1.2.3',19,0)):
            rows = listing('A<br><span style="color:red;line-height:'+value+'">B<br><br>C</span><br>D')
            assert [y for c,x,y,*_ in rows]==[0,19+offset,19+2*step+offset,19+3*step],(value,rows)
            assert [ink for c,x,y,ink,_ in rows]==[0,0xff0000,0xff0000,0],rows
        rows = listing('<span style="line-height:2">A<span style="font-size:xx-large">B</span>'
                       '<br><span style="line-height:normal">C</span><br>D</span>')
        assert [y for c,x,y,*_ in rows]==[13,13,58,83],rows
        rows = listing('A'*87+' <span style="line-height:41px">WORD</span><br>Z')
        assert [(x,y) for c,x,y,*_ in rows[-5:]]==[(0,30),(8,30),(16,30),(24,30),(0,60)],rows[-5:]
        rows = listing('<table cellspacing=0 cellpadding=0><tr><td>A<br>B<td>C</table>D'
                       '<style>tr{line-height:31px}</style>')
        assert [y for c,x,y,*_ in rows]==[6,37,21,62],rows
        print('PASS CSS line-height units, inherited faces, empty breaks, wrapped runs and table rows')
        rows = listing('<blockquote>A<dl><dt>B<dd>C<dd>D<dt>E</dl>F</blockquote>G')
        assert [(x,y) for c,x,y,*_ in rows]==[
            (48,19),(48,57),(88,76),(88,95),(48,114),(48,152),(0,190)],rows
        rows = listing('<dl style="margin:0"><dt>A<dd>B<dl><dt>C<dd>D</dl>E<dt>F</dl>G'
                       '<style>dl > dd{color:red;margin-inline-start:32px}</style>')
        assert [(x,ink) for c,x,y,ink,_ in rows]==[
            (0,0),(32,0xff0000),(32,0xff0000),(64,0xff0000),(32,0xff0000),(0,0),(0,0)],rows
        rows = listing('<blockquote style="margin:2px 10% 4px 6px;padding-block:3px 5px;'
                       'padding-inline-start:2px;text-align:right">A</blockquote>B')
        assert [(x,y) for c,x,y,*_ in rows]==[(640,5),(0,33)],rows
        # Expressions from browser/tests/calc.htm, measured after layout.
        for expr, x in [('1.25em - 1px',16),('10px + 2 * 5px',20),('-5px + 45px',40),
                        ('100px / 2',50),('20px*3',60),('2EM + 2PX',30),
                        ('40px / (2560 / 1920)',30),('100% - 20px',7),
                        ('10px / 0',7),('1000000 * 1000000',7),('1px junk',7)]:
            rows = listing('<blockquote style="margin:0;padding-left:7px;padding:0 0 0 CALC('
                           +expr+')">A</blockquote>B')
            assert [r[1] for r in rows]==[x,0],(expr,rows)
        rows = listing('<style>:root{--fg:red;--FG:green;--gap:2rem;--bad:var(--bad)}'
                       ':root{--fg:blue}blockquote{margin:0;color:var(--fg);'
                       'padding-left:calc(var(--gap) - 3px)}'
                       'span{color:var(--missing,var(--FG));color:var(--bad)}</style>'
                       '<blockquote>A<span>B</span></blockquote>C')
        assert [(r[1],r[3]) for r in rows[:2]]==[(25,255),(33,0x008000)],rows
        print('PASS WebView CSS calc arithmetic, root variables, fallback and invalid values')
        rows = listing('<blockquote style="margin:0;padding-left:20px">A<br>B</blockquote>C')
        assert [(x,y) for c,x,y,*_ in rows]==[(20,0),(20,19),(0,38)],rows
        rows = listing('<span style="color:red">A </span><span style="font-size:xx-large;color:blue">B</span>')
        assert [(x,ink) for c,x,y,ink,_ in rows]==[(0,0xff0000),(8,0xff0000),(16,255)],rows
        print('PASS HTML block quotes, nested description lists, implicit item closure and logical insets')
        rows = listing('<div style="padding-inline:6px 9px;margin-block:3px 5px">'
                       '<p style="margin:0">A<p style="margin:0;text-align:right">B</p></div>C')
        assert [(x,y) for c,x,y,*_ in rows]==[(6,3),(703,22),(0,46)],rows
        rows = listing('<ol style="padding-inline-start:60px;margin-block:4px 6px"><li>A<br>B</ol>C')
        assert [(x,y) for c,x,y,*_ in rows if c.isalpha()]==[(60,4),(60,23),(0,48)],rows
        rows = listing('<ul style="margin:0;padding:0;list-style:none"><li>A<li>B</ul>C')
        assert [(x,y) for c,x,y,*_ in rows]==[(0,0),(0,19),(0,38)],rows
        rows = listing('<h1 style="margin:0;line-height:40px">A</h1><p>B</p>C')
        assert [y for c,x,y,*_ in rows]==[4,59,97],rows
        rows = listing('<pre style="margin:0;padding:2px 3px">A  B</pre>C')
        assert [(x,y) for c,x,y,*_ in rows if c!=' ']==[(3,2),(27,2),(0,23)],rows
        for rule,x in (('width:200px;margin:0 auto',260),
                       ('width:200px;margin-inline:auto 20px',500),
                       ('width:200px;margin-inline:20px auto',20),
                       ('width:25%;margin-left:auto',540),
                       ('max-width:200px;margin:auto',260),
                       ('width:100px;min-width:50%;max-width:160px;margin:auto',180),
                       ('min-width:2000px;margin:auto',0),
                       ('width:100px;margin:auto;padding:5px;border:2px solid red',310),
                       ('width:100px;margin:auto;padding:5px;border:2px solid red;box-sizing:border-box',317),
                       ('width:200px;margin:0 auto;margin-inline-start:4px!important',4),
                       ('width:200px;margin-left:auto;margin:0',0)):
            rows = listing('<div style="'+rule+'">A</div>B')
            assert [r[1] for r in rows]==[x,0],(rule,rows)
        rows = listing('<div style="width:50%;margin:auto"><div style="width:25%;margin-left:auto">'
                       'A</div>B</div>C')
        assert [(x,y) for c,x,y,*_ in rows]==[(450,0),(180,19),(0,38)],rows
        rows = listing('<div style="width:24px;min-height:60px;border:2px solid blue;padding:3px;margin:4px">'
                       'ABCD</div>E')
        assert [(x,y) for c,x,y,*_ in rows]==[(9,9),(17,9),(25,9),(9,28),(0,68)],rows
        rows = listing('<table width=120 cellspacing=0 cellpadding=0><td height=55 valign=top style="border:2px solid">'
                       '<div style="width:50%;margin:auto;border:1px solid;padding:1px">A</div></td></table>B')
        assert [(x,y) for c,x,y,*_ in rows]==[(31,4),(0,55)],rows
        for first,second,gap in ((12,8,12),(0,10,10),(-4,10,6),(12,-5,7),(-2,-5,-5)):
            rows = listing(f'<div style="margin-bottom:{first}px">A</div>'
                           f'<div style="margin:{second}px 0 0">B</div>C')
            assert [y for c,x,y,*_ in rows]==[0,19+gap,38+gap],(first,second,rows)
        rows = listing('<p>A</p><p>B</p>C')
        assert [y for c,x,y,*_ in rows]==[19,57,95],rows
        rows = listing('<div style="margin:10px 0"><div style="margin:15px 0">A</div></div>B')
        assert [y for c,x,y,*_ in rows]==[15,49],rows
        rows = listing('<div style="margin:10px 0;padding:2px 0"><div style="margin:15px 0">A</div></div>B')
        assert [y for c,x,y,*_ in rows]==[27,73],rows
        rows = listing('<div style="margin-top:-100px">A</div><div style="margin-bottom:10px">B</div>'
                       'C<div style="margin-top:4px">D</div>')
        assert [y for c,x,y,*_ in rows]==[0,19,48,71],rows
        print('PASS adjoining vertical margins, signs, parent edges and intervening text')
        def floating(css,body='A'):
            return '<div style="float:'+css+'">'+body+'</div>'
        rows = listing(floating('left;width:80px;height:38px')+'B<br>C<br>D')
        assert [(x,y) for c,x,y,*_ in rows]==[(0,0),(80,0),(80,19),(0,38)],rows
        rows = listing(floating('right;width:20%;height:60px','R')+
                       floating('left;width:64px;height:40px','L')+
                       'B<br clear=left>C<br style="clear:right">D')
        assert [(x,y) for c,x,y,*_ in rows]==[(576,0),(0,0),(64,0),(0,40),(0,60)],rows
        rows = listing(floating('left;width:100px;margin:2px 4px 5px 6px;padding:3px;border:2px solid')+
                       'B<br clear=all>C')
        assert [(x,y) for c,x,y,*_ in rows]==[(11,7),(120,0),(0,36)],rows
        rows = listing(floating('left;width:400px;height:42px')+floating('right;width:350px','B')+'C')
        assert [(x,y) for c,x,y,*_ in rows]==[(0,0),(370,42),(0,42)],rows
        rows = listing(floating('left;width:150px',floating('right;width:50px;height:50px','A')+'B')+
                       'C<br clear=both>D')
        assert [(x,y) for c,x,y,*_ in rows]==[(100,0),(0,0),(150,0),(0,50)],rows
        rows = listing(floating('right;width:50px;height:100px','R')+
                       floating('left;width:80px',floating('left;width:32px;height:40px')+'B<br clear=both>C')+
                       'D<br clear=both>E')
        assert [(x,y) for c,x,y,*_ in rows]==[(670,0),(0,0),(32,0),(0,40),(80,0),(0,100)],rows
        rows = listing(floating('left;padding:2px','ABC<br><span style="font-size:xx-large">DE</span>'
                                '<span hidden>ignored</span><script>ignored</script>')+'Z')
        assert [(x,y) for c,x,y,*_ in rows if c in 'ADZ']==[(2,2),(2,21),(36,0)],rows
        rows = listing(floating('left','ABC')*33+'Z')
        assert rows[-1][1:3]==(72,19),rows[-5:]
        rows = listing(floating('left;width:16px','A')*33+'Z')
        assert rows[-1][1:3]==(16,19),rows[-5:]
        rows = listing('<table cellspacing=0 cellpadding=0 width=200 style="table-layout:fixed"><td>'+
                       floating('left;width:40px;height:60px')+'B<td>C</table>D')
        assert [(x,y) for c,x,y,*_ in rows]==[(0,0),(40,0),(100,20),(0,60)],rows
        rows = listing('<table align=left cellspacing=0 cellpadding=0><td>ABC<td>DEF</table>G<br>H')
        assert [(x,y) for c,x,y,*_ in rows if c in 'ADGH']==[(0,0),(24,0),(48,0),(0,19)],rows
        rows = listing(floating('right;width:60px;height:50px','R')+
                       '<table width=100 align=left cellspacing=0 cellpadding=0 style="float:right;margin:3px 4px 6px 8px">'
                       '<td>A<td>B</table>C<br clear=right>D')
        assert [(x,y) for c,x,y,*_ in rows]==[(660,0),(556,3),(606,3),(0,0),(0,50)],rows
        rows = listing('<table align=left width=80 border=2 style="margin:5px 7px 6px 4px"><td>A</table>B<br clear=both>C')
        assert [(x,y) for c,x,y,*_ in rows]==[(10,11),(91,0),(0,42)],rows
        rows = listing('<table align=left width=80 cellspacing=0 cellpadding=0 style="float:none"><td>A</table>B')
        assert [(x,y) for c,x,y,*_ in rows]==[(0,0),(0,19)],rows
        rows = listing(floating('left;width:520px;height:45px')+
                       '<table align=right width=300 cellspacing=0 cellpadding=0><td>B<td>C</table>D')
        assert [(x,y) for c,x,y,*_ in rows]==[(0,0),(420,45),(570,45),(0,45)],rows
        rows = listing('<table width=200 cellspacing=0 cellpadding=0 style="table-layout:fixed"><td>'
                       '<div style="float:left;width:32px;height:46px">A<td>B</table>C')
        assert [(x,y) for c,x,y,*_ in rows]==[(0,0),(100,13),(0,46)],rows
        rows = listing(floating('left;width:120px','<table align=right width=40 cellspacing=0 cellpadding=0>'
                                '<td>W</table>X')+'Y<br clear=both>Z')
        assert [(x,y) for c,x,y,*_ in rows]==[(80,0),(0,0),(120,0),(0,19)],rows
        print('PASS floating HTML tables, intrinsic column edges, margins and CSS overrides')
        print('PASS HTML block floats, intrinsic sizing, opposing sides, nesting, clear and cell isolation')
        print('PASS block widths, auto margins, box sizing, nesting, wraps and table-cell isolation')
        rows = listing('<ol><li>A<br>B<li>C<ul><li>D</ul><li>E</ol>F')
        assert ''.join(r[0] for r in rows) == '1. AB2. C• D3. EF', rows
        assert [(x,y) for c,x,y,*_ in rows if c.isalpha()] == [
            (40,19),(40,38),(40,57),(80,76),(40,95),(0,133)], rows
        assert rows[0][1]==20 and rows[9][1]==68, rows
        rows = listing('<ul><li>A<li class="plain">B<li>C</ul>D'
                       '<style>ul{list-style:outside decimal;color:blue}'
                       'ul > li.plain{list-style-type:none;color:red}</style>')
        assert ''.join(r[0] for r in rows)=='1. AB3. CD', rows
        assert [ink for c,x,y,ink,_ in rows if c.isalpha()]==[255,0xff0000,255,0], rows
        for tag in ('dir','menu','ul'):
            rows = listing('<'+tag+' style="list-style:none"><li>A<li style="list-style:circle">B')
            assert ''.join(r[0] for r in rows)=='A• B', rows
        rows = listing('<ol><li>'+('x'*86)+'<li style="text-decoration:underline">Y</ol>Z')
        assert rows[88][1:3]==(40,38) and rows[89][1:3]==(20,57), rows[-7:]
        assert rows[89][4]==0 and rows[-2][4]==4 and rows[-1][4]==0, rows[-7:]
        rows = listing('<ol><li><li>X</ol>')
        assert rows[0][2]==19 and rows[3][2]==38, rows
        print('PASS native list gutters, nested markers, implicit LI closure and CSS inheritance')
        for mode in ('pre','PRE-WRAP','pre-line'):
            rows = listing('<span style="white-space:'+mode+'">A  B\r\nC\tD\rE</span>  F')
            assert ''.join(r[0] for r in rows)=='A  BC   DE F',rows
            assert [(x,y) for c,x,y,*_ in rows if c.isalpha()]==[
                (0,0),(24,0),(0,19),(32,19),(0,38),(16,38)],rows
        rows = listing('<span style="white-space:nowrap">'+'x'*90+'  A B<br>C</span>')
        assert all(r[1:3]==(65535,0) for r in rows[90:94]) and rows[-1][1:3]==(0,19),rows[-6:]
        assert ''.join(r[0] for r in rows[-5:])==' A BC'
        for overflow in ('overflow-x:auto','overflow:scroll'):
            rows = listing('<span style="'+overflow+';white-space:nowrap">'+'x'*91+'</span>')
            assert rows[-1][1:3]==(0,19),rows[-3:]
        for reset in ('initial','normal'):
            rows = listing('<span style="white-space:nowrap">'+'x'*90+
                           '<span style="white-space:'+reset+'">Y</span></span>')
            assert rows[-1][1:3]==(0,19),rows[-3:]
        print('PASS whitespace preservation, CRLF, tabs, clipped nowrap and scroll fallback')
        for attr in ('',' nowrap'):
            table = '<table cellspacing=0 cellpadding=0><tr><td'+attr+'>{}<td>Z</table>'
            latin = listing(table.format('ABCD'))
            wide = listing(table.format('&#x4e2d;&#x6587;'))
            assert ''.join(c for c,*_ in wide)=='中文Z',wide
            assert wide[1][1]-wide[0][1]==16 and wide[2][1:3]==latin[4][1:3],(latin,wide)
        print('PASS two-cell HTML table measurement and layout')
        rows = listing('<table cellspacing=0 cellpadding=0 width=301><tr><td colspan=2>A<td>B<tr><td>C<td>D<td>E'
                       '</table><table cellspacing=0 cellpadding=0 width=301><tr><td width=25%>F<td colspan=2>G<td>H</table>I')
        assert [(x,y) for c,x,y,*_ in rows]==[
            (0,0),(201,0),(0,19),(101,19),(201,19),(0,38),(75,38),(226,38),(0,57)],rows
        rows = listing('<table cellspacing=0 cellpadding=0 width=90><td colspan=999>A<td>B<td>C</table>')
        assert [x for c,x,*_ in rows]==[0,54,72],rows
        rows = listing('<table cellspacing=0 cellpadding=0 width=90><tr><td colspan=0>A<td colspan=bogus>B<td>C</tr></table>')
        assert [x for c,x,*_ in rows]==[0,30,60],rows
        def auto_cells(attrs, first='ABCDEFGHI'):
            return listing('<table cellspacing=0 cellpadding=0 '+attrs+'><td>'+first+'<td>XYZ</table>')
        for attrs, start, second in (('width=180',0,135),('width=72',0,51),
                                     ('align=center',312,384),('align=right',624,696),
                                     ('width=180 style="table-layout:fixed"',0,90)):
            rows = auto_cells(attrs)
            assert (rows[0][1],rows[-3][1])==(start,second),(attrs,rows)
        rows = auto_cells('width=100','ABC DEF GHI')
        assert rows[-3][1]==76 and rows[-4][2]==19,rows
        for first, width in (('ABC    DEF',56),('ABC<br>DEFG',32),('A&amp;BC',32),('A&copy;&trade;B',32),
                             ('ABC<span hidden>invisible</span>D',32),('<img width=80>',80)):
            rows = auto_cells('', first)
            assert rows[-3][1]==width,(first,rows)
        for first,second in (('ABCDEFGHIJ',80),('ABCDEFGHIJKLMNOP',95)):
            span = '<tr><td colspan=2>'+first+'</td></tr>'
            cells = '<tr><td>ABCDEFGHIJ<td>Z</tr>'
            for body in (span+cells,cells+span):
                rows = listing('<table cellspacing=0 cellpadding=0>'+body+'</table>')
                assert [x for c,x,*_ in rows if c=='Z']==[second],rows
        for body,width in (('A<small>BC</small>D',28),
                           ('A<span style="font-size:xx-large">BC<small>D</small>E</span>F',70),
                           ('A<span style="font-size:xx-large">BC',40),
                           ('<div>ABC</div><div>DEFG</div>',32),
                           ('<span style="white-space:pre">AB\tC</span>',40),
                           ('<table cellspacing=0 cellpadding=0><td>ABCDE<td>XYZ</table>',64),
                           ('<table cellspacing=2 cellpadding=1><td>ABCDE<td>XYZ</table>',74),
                           ('<table cellspacing=0 cellpadding=0 width=90><td>A</table>',90),
                           ('<table cellspacing=0 cellpadding=0 width=100%><td width=50%>ABCD<td>XYZ</table>',56)):
            rows = auto_cells('',body)
            assert rows[-3][1]==width and rows[-2][1]==width+8,(body,rows)
        for attrs,x in (('width=200 style="width:25%"',135),
                        ('width=200 style="max-width:120px"',90),
                        ('width=200 style="width:auto"',72),
                        ('style="max-width:180px"',72)):
            rows = auto_cells(attrs)
            assert rows[-3][1]==x,(attrs,rows)
        for attrs,body,x in (('style="width:30%"','A',60),
                             ('width=75 style="width:90px"','A',90),
                             ('width=75 style="max-width:55px"','A',55)):
            rows = listing('<table width=200 cellspacing=0 cellpadding=0><td '+attrs+'>'+body+'<td>Z</table>')
            assert rows[-1][1]==x,(attrs,rows)
        rows = listing('<table cellspacing=0 cellpadding=0><td class=s>ABC DEF GHI<td>Z</table>'
                       '<style>td.s{max-width:48px!important}</style>')
        assert rows[-1][1]==48,rows
        for span in (2,3,7,15,32,39):
            body = '<table cellspacing=0 cellpadding=0><td>A<td colspan='+str(span)+'>'
            body += 'X'*(span*3)+'</tr><tr><td>B'+'<td>C'*span+'</table>'
            rows = listing(body)
            assert rows[-1][1]==(18+24*(span-1) if span<=29 else 720-702//span),rows[-3:]
        rows = auto_cells('', 'AA<table hidden><td>invisible</table>BB')
        assert rows[-3][1]==32,rows
        print('PASS HTML intrinsic widths, interpolation, alignment, fixed layout and inline content')
        rows = listing('<table cellspacing=0 cellpadding=0 width=160 style="table-layout:fixed"><tr><td nowrap>1234567890CUT</td><td>Safe</td></tr></table>End')
        assert rows[10][1]==65535 and rows[13][1:3]==(80,0) and rows[17][1:3]==(0,19),rows
        rows = listing('<table cellspacing=0 cellpadding=0 width=160 style="table-layout:fixed"><td nowrap style="white-space:normal">1234567890Y<td>Z</table>')
        assert rows[10][1:3]==(0,19) and rows[11][1:3]==(80,9),rows
        rows = listing('<table cellspacing=0 cellpadding=0 width=300><tr><td>A<td>B<td>C<tr><td width=60>D<td width=40%>E<td>F</table>')
        assert [x for c,x,*_ in rows]==[0,60,180,0,60,180],rows
        rows = listing('<table cellspacing=0 cellpadding=0 width=300><tr><td rowspan=2 colspan=2>A<br>B<br>C<td>D'
                       '<tr><td>E<tr><td>F<td>G<td>H</table>I')
        assert [(x,y) for c,x,y,*_ in rows]==[
            (0,0),(0,19),(0,38),(200,0),(200,28),(0,57),(100,57),(200,57),(0,76)],rows
        rows = listing('<table cellspacing=0 cellpadding=0 width=240><td>A<td rowspan=3>B<td>C</tr>'
                       '<tr><td rowspan=2>D<td>E</tr><tr><td>F</tr><tr><td colspan=2>G<td>H</table>')
        assert [(x,y) for c,x,y,*_ in rows]==[
            (0,0),(80,19),(160,0),(0,28),(160,19),(160,38),(0,57),(160,57)],rows
        rows = listing('<table cellspacing=0 cellpadding=0 width=200><tr><td rowspan=999>A<br>B<br>C<td>D</table>'
                       '<table cellspacing=0 cellpadding=0 width=200><tr><td>E<td>F</table>G')
        assert [(x,y) for c,x,y,*_ in rows[-3:]]==[(0,57),(100,57),(0,76)],rows
        rows = listing('<table cellspacing=0 cellpadding=0 width=300><tr><td>A<table cellspacing=0 cellpadding=0><tr><td width=10>B<td>C</tr></table>'
                       '<td>D<tr><td width=120>E<td>F</table>')
        assert [(c,x) for c,x,*_ in rows if c in "DF"]==[('D',120),('F',120)],rows
        rows = listing('<table cellspacing=0 cellpadding=0 width=200><tr hidden><td rowspan=3>H</td></tr>'
                       '<tr><td>A</td><td style="display:none" width=180>X</td><td>B</td></tr>'
                       '<tr><td>C</td><td>D</td></tr></table>')
        assert [(c,x,y) for c,x,y,*_ in rows]==[
            ('A',0,0),('B',100,0),('C',0,19),('D',100,19)],rows
        rows = listing('<table cellspacing=0 cellpadding=0 width=300><tr><td>A<td>B<script>"<td width=1>"</script>'
                       '<tr><td width=90>C<td>D</table>')
        assert [(c,x) for c,x,*_ in rows]==[('A',0),('B',90),('C',0),('D',90)],rows
        rows = listing('<table cellspacing=0 cellpadding=0 width=400 style="table-layout:fixed;color:blue"><tr><td rowspan=2>A'
                       '<table cellspacing=0 cellpadding=0 width=80% align=right style="color:red"><tr><td rowspan=2>B<br>C<br>D<td>E'
                       '<tr><td>F<tr><td width=60>G<td>H</table>I<td>J<tr><td>K'
                       '<tr><td>L<td>M</table>N')
        assert [(c,x,y) for c,x,y,*_ in rows]==[
            ('A',0,0),('B',40,19),('C',40,38),('D',40,57),('E',100,19),('F',100,47),
            ('G',40,76),('H',100,76),('I',0,19),('J',200,0),('K',200,47),
            ('L',0,95),('M',200,95),('N',0,114)],rows
        assert [ink for c,x,y,ink,_ in rows]==[255]+[0xff0000]*7+[255]*5+[0],rows
        rows = listing('<table cellspacing=0 cellpadding=0 width=300 style="table-layout:fixed"><td><table cellspacing=0 cellpadding=0 width=120><td>A<td>B</table><td>C</table>'
                       '<style>table td table td{color:green}</style>')
        assert [(c,x,ink) for c,x,y,ink,_ in rows]==[('A',0,32768),('B',60,32768),('C',150,0)],rows
        for count in (1,4,15,16,20):
            rows = listing('<table cellspacing=0 cellpadding=0 width=300><td>'+'<table cellspacing=0 cellpadding=0><td>'*count+'A'+'</table>'*count+
                           'B<td>C</table>D')
            assert [(c,x,y) for c,x,y,*_ in rows]==[
                ('A',0,0),('B',0,19),('C',150,9),('D',0,38)],(count,rows)
        rows = listing('<table cellspacing=0 cellpadding=0 width=200><td>A<td><table cellspacing=0 cellpadding=0><td>B<td>C')
        assert [(c,x) for c,x,*_ in rows]==[('A',0),('B',67),('C',85)],rows
        print('PASS nested HTML grids, rowspans, style scopes, nesting limit and truncated tables')
        def para(text):
            return '<w:p><w:r><w:t>'+text+'</w:t></w:r></w:p>'
        def word_table(contents):
            return '<w:document xmlns:w="urn:word"><w:body>'+contents+'</w:body></w:document>'
        child = ('<w:tbl><w:tblGrid><w:gridCol w:w="1"/><w:gridCol w:w="2"/></w:tblGrid>'
                 '<w:tr><w:tc>'+para('B')+'</w:tc><w:tc>'+para('C')+'</w:tc></w:tr></w:tbl>')
        rows = listing(word_table('<w:tbl><w:tr><w:tc><w:tcPr><w:vMerge w:val="restart"/></w:tcPr>'+
                       para('A')+child+para('D')+'</w:tc><w:tc>'+para('E')+'</w:tc></w:tr>'
                       '<w:tr><w:tc><w:tcPr><w:vMerge/></w:tcPr>'+child+para('X')+
                       '</w:tc><w:tc>'+para('F')+'</w:tc></w:tr></w:tbl>'+para('G')),'87')
        assert [(c,x,y) for c,x,y,*_ in rows]==[
            ('A',0,0),('B',0,19),('C',126,19),('D',0,38),
            ('E',360,0),('F',360,19),('G',0,57)],rows
        print('PASS native DOCX nested grid sizing, merge continuation suppression and parent height')
        rows = listing('<table width=200><tr><td>A<td>B<tr><td colspan=2>C</table>D')
        assert [(x,y) for c,x,y,*_ in rows]==[(3,3),(102,3),(3,26),(0,48)],rows
        rows = listing('<table cellspacing=4 cellpadding=3 width=240><td rowspan=2>A<br>B<br>C<td>D'
                       '<tr><td>E</table>F')
        assert [(x,y) for c,x,y,*_ in rows]==[
            (7,7),(7,26),(7,45),(125,7),(125,40),(0,71)],rows
        rows = listing('<table width=40 cellspacing=1000 cellpadding=500><td>A<td>B</table>C')
        assert [(x,y) for c,x,y,*_ in rows]==[(1,100),(21,100),(0,219)],rows
        rows = listing('<table width=200><td><table cellspacing=0 cellpadding=0><td>A<td>B</table>'
                       '<td>C</table>D')
        assert [(x,y) for c,x,y,*_ in rows]==[(3,3),(21,3),(133,3),(0,25)],rows
        rows = listing('<table cellspacing=0 cellpadding=0 width=240><tr valign=bottom>'
                       '<td>A<br>B<br>C<td>D<td valign=top>E<td style="vertical-align:middle">F</table>')
        assert [y for c,x,y,*_ in rows]==[0,19,38,38,0,19],rows
        rows = listing('<table cellspacing=0 cellpadding=0 width=200><td>A<br>B<br>C'
                       '<td valign=bottom><table cellspacing=0 cellpadding=0><td>D<td>E</table></table>')
        assert [y for c,x,y,*_ in rows]==[0,19,38,38,38],rows
        for style,left,top,end in (
                ('padding:5px',5,5,29),
                ('padding:1px 7px',7,1,21),
                ('padding:1px 7px 3px',7,1,23),
                ('padding:1px 7px 3px 9px',9,1,23),
                ('padding:5%;padding-left:10%',10,5,29),
                ('padding-inline:15% 4px;padding-block:1px 3px',15,1,23),
                ('padding-block:4px;padding-inline:8px;padding-inline-start:6px',6,4,27),
                ('padding:2px;padding-block-end:8px;padding-inline:1px 2px 3px',2,2,29),
                ('padding:1px 7px; padding:0 auto; padding-bottom:3px',7,1,23),
                ('padding:0;padding-left:9px!important;padding:3px',9,3,25)):
            rows = listing('<table width=100 cellspacing=0 cellpadding=2><td style="'+style+'">A</table>B')
            assert [(x,y) for c,x,y,*_ in rows]==[(left,top),(0,end)],(style,rows)
        rows = listing('<table cellspacing=0 cellpadding=0><td style="padding:1px 5px 3px 7px">ABC<td>D</table>E')
        assert [(x,y) for c,x,y,*_ in rows if c in "ADE"]==[(7,1),(36,2),(0,23)],rows
        rows = listing('<table cellspacing=0 cellpadding=0 width=30><td style="padding:0 10px 0 30px">A</table>')
        assert rows[0][1]==9,rows
        for attrs,h in (('height=51',51),('height=51 style="height:auto"',19),
                        ('height=51 style="min-height:80px;max-height:60px"',60),
                        ('style="height:40px;max-height:3px"',19),
                        ('style="height:50%"',19)):
            rows = listing('<table cellspacing=0 cellpadding=0><td valign=bottom '+attrs+'>A<td>B</table>C')
            assert [y for c,x,y,*_ in rows]==[h-19,(h-19)//2,h],(attrs,rows)
        rows = listing('<table cellspacing=0 cellpadding=0 height=96><tr style="height:40px">'
                       '<td rowspan=2 height=80 valign=bottom>A<td>B<tr><td valign=bottom>C</table>D')
        assert [y for c,x,y,*_ in rows]==[61,10,61,96],rows
        rows = listing('<table cellspacing=0 cellpadding=0><td style="padding:3px 0 5px;height:60px" valign=bottom>'
                       '<table cellspacing=0 cellpadding=0><td style="padding:1px">A</table></table>B')
        assert [y for c,x,y,*_ in rows]==[35,60],rows
        rows = listing('<table cellspacing=0 cellpadding=0><tr class=s><td>A<td>B<tr><td>C<td>D</table>E'
                       '<style>table > tr.s{color:red}tr.s > td{padding-left:7px}tr > td.drop{display:none}</style>')
        assert [(x,y,ink) for c,x,y,ink,_ in rows]==[
            (7,0,0xff0000),(32,0,0xff0000),(0,19,0),(25,19,0),(0,38,0)],rows
        rows = listing('<table cellspacing=0 cellpadding=0><tr class=s><td>A<td class=drop>X</td><td>B</tr>'
                       '<tr><td>C<td>D</table><style>tr.s > td.drop{display:none}tr.s > td{color:blue}</style>')
        assert [(c,x,ink) for c,x,y,ink,_ in rows]==[('A',0,255),('B',18,255),('C',0,0),('D',18,0)],rows
        rows = listing('<table cellspacing=0 cellpadding=0><thead><tr><td>A<td>B'
                       '<tbody hidden><tr><td>skip</td></tr></tbody>'
                       '<tbody class=data><tr><td>C<td>D<tfoot><tr><td>E<td>F</table>G'
                       '<style>thead{color:red}table > tbody.data > tr > td{padding-left:6px;color:blue}'
                       'tfoot{color:green}</style>')
        assert [(c,x,y,ink) for c,x,y,ink,_ in rows]==[
            ('A',0,0,0xff0000),('B',24,0,0xff0000),('C',6,19,255),('D',30,19,255),
            ('E',0,38,32768),('F',24,38,32768),('G',0,57,0)],rows
        rows = listing('<table cellspacing=0 cellpadding=0><tbody valign=bottom><tr><td>A<br>B<td>C</tr>'
                       '</tbody><tbody><tr><td>D<br>E<td>F</tbody></table>')
        assert [y for c,x,y,*_ in rows]==[0,19,19,38,57,47],rows
        rows = listing('<table width=200 cellspacing=0 cellpadding=0 style="table-layout:fixed">'
                       '<thead hidden><tr><td>Skip</td></tr></thead>'
                       '<tbody class=band valign=bottom bgcolor=lime><tr height=42><td>L<td>R</tbody>'
                       '</table>X<style>tbody.band > tr > td{padding-inline:4px;padding-block:2px;color:blue}</style>')
        assert [(c,x,y,ink) for c,x,y,ink,_ in rows]==[
            ('L',4,21,255),('R',104,21,255),('X',0,42,0)],rows
        print('PASS CSS cell padding, proportional clamping, height floors, row spans and nested alignment')
        def table_pixels(html, scroll=0):
            data = run(base,html,'',(chr(48+scroll),'86'))
            return [v for v, in iter_unpack('<I',data)]
        # The original engine represents a gradient with its first substantial
        # stop. A fully transparent stop leaves the underlying fill visible.
        for prop,expected in [
                ('background:linear-gradient(90deg, #003300, #004900)',0x003300),
                ('background:#fff linear-gradient(#77c1f6 0, #e8f2f8 1px, #fff 100%) no-repeat',0xe8f2f8),
                ('background-image:radial-gradient(circle, darkgreen, pink 2px, red)',0xffc0cb),
                ('background-image:linear-gradient(to right, orange, white 3px)',0xffa500),
                ('background-image:linear-gradient(rgb(10, 20, 30), cyan)',0x0a141e),
                ('background-image:linear-gradient(rgba(167,215,249,0) 0, #a7d7f9 100%)',0x112233),
                ('background:#abcdef linear-gradient(#0000, lightgrey)',0xabcdef),
                ('background-image:linear-gradient(white, transparent)',0x112233),
                ('background:rgba(255, 0, 0, 50%)',0xff8080)]:
            pixels=table_pixels('<div style="height:6px;background-color:#123;'+prop+'"></div>')
            assert pixels[16:32]==[expected]*16,(prop,hex(pixels[16]))
        pixels=table_pixels('<div style="height:9px;background:#000">'
                            '<div style="background:rgba(255,255,255,.1);height:3px"></div>'
                            '<div style="background:#00ff0080;height:3px"></div></div>')
        assert pixels[16]==0x191919 and pixels[64]==0x008000,pixels[::16]
        pixels=table_pixels('<div style="height:8px;border:2px solid rgb(4, 5, 6)"></div>')
        assert pixels[16:48]==[0x040506]*32,pixels[16:48]
        print('PASS CSS gradient fallback, transparent stops, inherited alpha and functional borders')
        for tail in ('','</div></div>'):
            pixels = table_pixels('<div style="border:2px solid red;background:blue;padding:1px;height:10px">'
                                  '<div style="background:lime;height:4px">'+tail)
            assert pixels[16:48]==[0xff0000]*32,pixels[16:48]
            assert pixels[48:64]==[0xff0000]*2+[255]*14,pixels[48:64]
            assert pixels[64:80]==[0xff0000]*2+[255]+[0xff00]*13,pixels[64:80]
            assert pixels[16*9:16*11]==[0xff0000]*32,pixels[16*9:16*11]
            assert pixels[16*11:16*12]==[0]*16,pixels[16*11:16*12]
        pixels = table_pixels('<div style="float:left;width:20px;height:6px;background:blue"></div>'
                              '<table align=left width=710 height=8 cellspacing=0 cellpadding=0 bgcolor=red>'
                              '<td></td></table>')
        assert pixels[16:16*7]==[255]*(16*6) and pixels[16*7:16*13]==[0xff0000]*(16*6),pixels[::16]
        print('PASS nested block backgrounds, borders, empty height and EOF closure')
        pixels = table_pixels('<table width=80 cellspacing=2 cellpadding=0 bgcolor=red>'
                              '<tr bgcolor=blue style="height:24px"></tr><tr><td>X<td>Y</table>')
        assert pixels[16*4:16*5]==[0xff0000]*2+[255]*14,pixels[16*4:16*5]
        html = ('<table width=60 border=2 bgcolor=red><tr bgcolor=blue>'
                '<td bgcolor=yellow style="background-color:lime">A<td>B</table>')
        for scroll in (0,3,8):
            pixels = table_pixels(html,scroll)
            for y in range(14):
                for x in range(16):
                    sy = y+scroll-1
                    expected = (0 if y in (0,13) else 0x777777 if sy<2 or x<2 else
                                0xff0000 if sy<4 or x<4 else 0x999999 if sy==4 or x==4 else 0xff00)
                    assert pixels[16*y+x]==expected,(scroll,x,y,hex(pixels[16*y+x]),hex(expected))
        pixels = table_pixels(html,24)
        assert [pixels[16*y+7] for y in range(1,11)]==[
            0xff00,0xff00,0x999999,0xff0000,0xff0000,0x777777,0x777777,0,0,0]
        nested = ('<table cellspacing=0 cellpadding=0 width=100 style="background:red">'
                  '<tr bgcolor=blue><td valign=bottom><table cellspacing=0 cellpadding=0 bgcolor=lime>'
                  '<td>X</table><td>A<br>B</table>')
        assert table_pixels(nested)[16+4]==255
        assert table_pixels(nested,19)[16+4]==0xff00
        data = run(base,nested,'',('', '88'))
        assert all(r[4]==0xffffffff for r in iter_unpack('<HHIIIBBH',data))
        asymmetric = ('<table cellspacing=0 cellpadding=0 width=100 style="table-layout:fixed;border:solid 2px red;'
                      'border-width:2px 3px 4px 5px;border-color:blue red lime #abc">'
                      '<td style="border:0 solid black;border-left:3px dashed #123456;'
                      'border-bottom:solid 1px #456">A<td style="border:none">B</table>C')
        rows = listing(asymmetric)
        assert [(x,y) for c,x,y,*_ in rows]==[(8,2),(51,2),(0,26)],rows
        pixels = table_pixels(asymmetric)
        assert pixels[16:48]==[255]*32
        assert pixels[48:64]==[0xaabbcc]*5+[0x123456]*3+[0]*8
        pixels = table_pixels(asymmetric,21)
        assert pixels[16+8]==0x445566 and pixels[32:96]==[0xff00]*64
        for reset in ('border:none','border:0px solid black','border-style:hidden',
                      'border-width:0;border-style:solid'):
            rows = listing('<table border=2 cellspacing=0 cellpadding=0 style="'+reset+'"><td>A</table>B')
            assert [(x,y) for c,x,y,*_ in rows]==[(0,0),(0,19)],(reset,rows)
        rows = listing('<table cellspacing=0 cellpadding=0><td style="border:1px solid red">A</table>'
                       '<style>td{border-top-width:99px!important;border-left:4px solid blue!important}</style>')
        assert rows[0][1:3]==(4,8),rows
        rows = listing('<table cellspacing=0 cellpadding=0 width=40 style="table-layout:fixed"><td style="border:8px solid">A<td>B</table>')
        assert [x for c,x,*_ in rows]==[2,20],rows
        print('PASS CSS directional table borders, shorthand, resets, priority, clipping and narrow cells')
        print('PASS HTML cell vertical alignment, nested shifts, table borders, backgrounds and scroll clipping')
        print('PASS table spacing, padding, span height, narrow-cell clamping and nested defaults')
        print('PASS shared HTML columns, nested grid isolation, row spans, delayed height and table reset')
        print('PASS HTML table colspan, explicit widths, rounding, narrow cells and nowrap')
        def css(rules, element='<span class="hot main" id="test">', config=''):
            return run(base, element+'<style>'+rules+'</style>',config,('', '95')).decode()
        for size, expected in [('small',128),('XX-SMALL',128),('medium',0),('x-large',32),
                               ('xx-large',16),('15px',0),('16px',32),('21px',32),('22PX',16),
                               ('12pt',32),('1.5em',32),('1.6rem',16),('160%',16),('.5em',0)]:
            rules = 'span{font-weight:bold;font-size:large;font-size:'+size+'}'
            assert int(css(rules).split()[0]) == expected+1,size
        for invalid in ('-1px','1.2.3em','0','99999999999px','15pc','smallish'):
            assert css('span{font-size:small;font-size:'+invalid+'}').startswith('128 '),invalid
        assert css('span{font-size:small!important}', '<span style="font-size:22px">').startswith('128 ')
        for tag, bits in (('small',128), ('sup',640), ('sub',1152)):
            assert int(css('', '<'+tag+'>').split()[0]) == bits,tag
        assert css('sup{vertical-align:baseline}', '<sup>').startswith('128 ')
        assert css('span{font-size:xx-large}', '<span><sup>').startswith('544 ')
        assert css('', '<w:vertAlign w:val="superscript"/>').startswith('640 ')
        assert css('', '<w:vertAlign w:val="subscript"/>').startswith('1152 ')
        assert css('', '<w:vertAlign w:val="baseline"/>').startswith('0 ')
        assert css('span{vertical-align:Super;font-size:small}').startswith('640 ')
        assert css('span{vertical-align:sub!important}', '<span style="vertical-align:baseline">').startswith('1024 ')
        assert css('span{vertical-align:super;vertical-align:baseline}').startswith('0 ')
        assert css('span{vertical-align:sub;vertical-align:unknown}').startswith('1024 ')
        for color,expected in [('orange','ffa500'),('LightGreen','90ee90'),('darkgrey','a9a9a9'),
                               ('rgb(1, 2, 3)','010203'),('rgb(0 255 0 / 50%)','80ff80'),
                               ('rgba(0,0,0,.06)','f0f0f0'),('#0f08','77ff77'),('#00000080','7f7f7f')]:
            assert css('span{color:'+color+'}').split()[1]==expected,color
        for color in ('#xyz0','rgba(10, 20, 30, 0)','rgb(1, 2)','rgb(1,2,3,4,5)','rgba(1,2,3,)'):
            assert css('span{color:red;color:'+color+'}').split()[1]=='ff0000',color
        assert css('span { color:red }') == '0 ff0000 000000 0'
        assert css('SPAN.hot.main#test { color: #abc; background:navy; font-weight:bold }') == '1 aabbcc 000080 0'
        assert css('#test {color:blue} .hot{color:red} span {color:lime}') == '0 0000ff 000000 0'
        assert css('.hot{color:blue}.main {color:red}') == '0 ff0000 000000 0'
        assert css('x, .hot, y { /* note */ color:green; text-align:right}') == '0 008000 000000 2'
        # Adapted from the sixteen rows of browser/tests/iswhere.htm.
        for selector,tree in [
                (':is(h3, h4) span', '<h3><span>'),
                (':is(h3, h4) span', '<h4><span>'),
                ('.box :where(.a, .b)', '<div class=box><p class=a>'),
                ('.box :where(.a, .b)', '<div class=box><p class=b>'),
                ('li:is(.x .y)', '<ul class=x><li class=y>'),
                ('.list > :where(*)', '<div class=list><p>'),
                ('.n p:not(:where(.skip, .other *))', '<div class=n><p>'),
                (':is(ul, ol) :is(.deep)', '<ol><li><span class=deep>'),
                ('.c:is(p)', '<p class=c>'),
                (':where(.m1,.m2):first-child', '<div><!--note-->text<p class=m1>'),
                (':IS(.up)', '<p class=up>'),
                ('.k:not(:where(b,i,u,s,q,em,tt,kbd,var,dfn,abbr,cite,code,span))','<p class=k>'),
                ('[data-a="a,b > c" i]', '<span data-a="A,B > C">'),
                ('[class~=f][lang|=en][title^=lo][title$=ng][title*=on]', '<span class="e f" lang=en-US title=long>'),
                (':matches([title]):not([hidden])', '<span title="ok">'),
                ('[data-side="r=1"]', "<span alt=it's DATA-SIDE=r=1 src=BANDS.PNG>"),
                ('[title="First"][disabled]', '<span title="First" TITLE=Second disabled>'),
                ('[alt=" x "]', '<!-- x > --><span alt = " x ">'),
                ('div > .a span','<div><b class=a><i><b class=a><span>')]:
            assert css(selector+'{color:red}',tree).split()[1]=='ff0000',(selector,tree)
        for selector,tree in [
                ('div:is(p).never','<p class=never>'),
                ('.n p:not(:where(.skip,.other *))','<div class=n><p class=skip>'),
                ('.n p:not(:where(.skip,.other *))','<div class="other n"><p>'),
                ('span:first-child','<div><br><span>'),
                ('[data-a*=a]','<span data-a="A">'),
                ('[class~=oo]','<span class=foo>'),
                (':not(:unknown)', '<p>'),
                (':is('*7+'p'+')'*7,'<p>')]:
            assert css(selector+'{color:red}',tree).split()[1]=='000000',(selector,tree)
        assert css('p.w{color:lime}:where(#w1){color:red}', '<p class=w id=w1>').split()[1]=='00ff00'
        assert css('.pw p{color:lime}.pw :where(p){color:red}', '<div class=pw><p>').split()[1]=='00ff00'
        assert css(':unknown(p,span),:is(div,span){color:red}').split()[1]=='ff0000'
        assert css(':is(#missing,span){color:red}.hot{color:blue}').split()[1]=='ff0000'
        def inks(html):
            return {ch:ink for ch,x,y,ink,sty in listing(html) if 'A'<=ch<='Z'}
        assert inks('<style>li:first-child{color:red}li:last-child{color:blue}</style>'
                    '<ul><li>A</li><li>B</li><li>C</li></ul>')=={'A':0xff0000,'B':0,'C':255}
        assert inks('<style>span:nth-child(2n+1){color:red}span:nth-last-child(-n + 2){color:blue}'
                    '</style><div><span>A</span><!--skip--><span>B</span><span>C</span>'
                    '<span>D</span><span>E</span></div>')=={'A':0xff0000,'B':0,'C':0xff0000,'D':255,'E':255}
        assert inks('<style>span:only-child{color:red}span:nth-child(even){color:blue}</style>'
                    '<p><span>A</span></p><p><br><span>B</span></p>')=={'A':0xff0000,'B':255}
        assert inks('<style>a:link{color:red}</style><a href="#x">A</a><a>B</a>')=={'A':0xff0000,'B':0}
        assert inks('<style>span:first-of-type{color:red}span:nth-of-type(2){color:lime}'
                    'span:nth-last-of-type(2){color:blue}span:last-of-type{color:red}'
                    'i:only-of-type{color:purple}</style>'
                    '<div><br><SPAN>A</SPAN><i>B</i><span>C</span><b>D</b>'
                    '<span>E</span><span>F</span><br></div>')=={
                        'A':0xff0000,'B':0x800080,'C':0x00ff00,'D':0,'E':255,'F':0xff0000}
        print('PASS CSS selector lists, nested negation, ancestry, attributes and specificity')
        tree = '<body><div class="a"><b><span id=t style="background:blue">'
        assert css('body .a b > span#t {color:red} div > span {color:blue}',tree) == '0 ff0000 0000ff 0'
        assert css('div > b > span {font-style:italic} body span{background:yellow !IMPORTANT}',tree) == '2 000000 ffff00 0'
        assert css('#t{color:red!important}', '<span id=t style="color:blue ! important">') == '0 0000ff 000000 0'
        assert css('span{color:red}',config='[WebView]\nshow_css=0') == '0 000000 000000 0'
        assert css('.ho, #tes, .HOT, span:hover {color:red}') == '0 000000 000000 0'
        assert css('@media print { span {color:red} } span{color:purple}') == '0 800080 000000 0'
        assert css('span{color:red}', '<span><style media=print>span{background:blue}</style>') == '0 ff0000 000000 0'
        assert css('span{color:red}'*256+'span{color:blue}') == '0 ff0000 000000 0'
        assert css('.hot{color:red;display:none}') == '0 000000 000000 0'
        assert css('.hot{color:red;display:none}', '<span class=hot style="display:block">') == '0 ff0000 000000 0'
        assert css('.hot{display:none !important}', '<span class=hot style="display:block;color:red">') == '0 000000 000000 0'
        assert css('div{display:none} span{color:red} b{color:navy}', '<div><div></div><span></span></div><b>') == '0 000080 000000 0'
        assert css('span{color:red}', '<span hidden>') == '0 000000 000000 0'
        invisible = '<form><div hidden><input name=token value=yes></div></form>'
        assert run(base,invisible).startswith(b'http://host.test/path/start?token=yes\n')
        for query in ('screen and (min-width:732px)', '(width < 733px)', '(width>=45rem)',
                      '(max-height:454px)', '(min-height:28em)', 'only SCREEN and (height = 454px)',
                      '(prefers-color-scheme:light)', 'print, screen', 'not print', 'not all and (width>732px)'):
            rule = '@media '+query+' {span{color:navy}}'
            assert css(rule) == '0 000080 000000 0',query
            assert linked('<link href=x.css rel=stylesheet media="'+query+'">') == '1 0 ff0000 000000 0',query
        for query in ('print','(width<732px)','(width > 732px)','(min-width:46rem)',
                      '(height>=455px)','(max-height:453px)','screen and (pointer:fine)',
                      'not screen','(prefers-color-scheme:dark)','(min-width:bogus)'):
            assert css('@media '+query+' {span{color:red}}') == '0 000000 000000 0',query
            assert not sheet_url('<link href=x.css rel=stylesheet media="'+query+'">'),query
        assert css('@media screen {@media (width>=700px){.hot{color:red}}} span{color:blue}') == '0 ff0000 000000 0'
        assert css('@media screen {'*9+'span{color:red}'+'}'*9+'span{color:teal}') == '0 008080 000000 0'
        assert linked(external, '@media screen and (height<500px){span{color:lime}}') == '1 0 00ff00 000000 0'
        print('PASS CSS media lists, viewport dimensions, color scheme, nested and external rules')
        def box(rules, attrs=''):
            values = css(rules,'<div><img class=icon width=192 height=96 '+attrs+'>').split()
            return tuple(int(v,16) for v in values[1:3])
        sizing = ':root{--w:40px}img{width:calc(var(--w) * 2);height:auto}.icon{--w:48px}'
        assert box('img{max-height:60px}') == (120,60)
        assert box('img{width:calc(50% - 10px);height:auto}') == (350,175)
        assert box(sizing) == (96,48)
        assert box(sizing, 'style="--w:60px"') == (120,60)
        assert box('img{width:var(--width, calc(10px * 8));height:auto}') == (80,40)
        assert box('div > img.icon {max-width:96px}') == (96,48)
        assert box('img {max-width:50px} .icon {max-width: 120px}') == (120,60)
        assert box('img {max-width:50px}', 'style="max-width:none"') == (192,96)
        assert box('.icon {width:25%;height:auto}') == (180,90)
        assert box('.icon {width:150px !important}', 'style="width:90px;height:60px"') == (150,60)
        def image_flow(rules,attrs=''):
            result = css(rules,'<img align=top '+attrs+'>').split()
            return int(result[0]),int(result[3])
        assert image_flow('') == (0,1)
        assert image_flow('img{vertical-align:middle;display:block}') == (1,2)
        assert image_flow('img{display:block;vertical-align:bottom!important}',
                          'style="display:inline-block;vertical-align:top"') == (0,3)
        assert image_flow('img{vertical-align:baseline}') == (0,0)
        assert css('', '<img align=left>').startswith('2 ')
        assert css('img{float:right;clear:left}', '<img align=left>').startswith('12 ')
        assert css('img{float:none!important;clear:both}', '<img align=left style="float:right">').startswith('24 ')
        assert css('img{float:left;clear:right}', '<img clear=all>').startswith('18 ')
        def margins(value):
            row = css('img{float:left;margin:'+value+'}', '<img>').split()
            a,b = (int(v,16) for v in row[1:3])
            return a>>8,a&255,b>>8,b&255
        assert margins('7px') == (7,7,7,7)
        assert margins('2px 10%') == (2,72,2,72)
        assert margins('2px 3px 4px') == (2,3,4,3)
        assert margins('1px 2px 3px 4px;margin-left:8px') == (1,2,3,8)
        assert margins('3px;margin:1px broken') == (3,3,3,3)
        assert margins('0;margin-inline:10% 6px;margin-block:4px') == (4,6,4,72)
        assert margins('5px;margin-inline-end:9px;margin-block-start:2px') == (2,9,5,5)
        assert box('img {display:none}') == (0,0)
        def painted(size, rules, target, pos=(50,50), natural=False, scroll=0, inline=''):
            width,height = size
            elem = f'<img width={width} height={height} style="{inline}"><style>img{{{rules}}}</style>'
            raw = run(base,elem,'',(('n' if natural else 's')+str(scroll),'89'))
            assert len(raw) == 16*14*4
            # Include the untouched border and the first row past the viewport.
            sw,sh = target
            def origin(box, extent, percent):
                delta = box-extent
                return (1 if delta>=0 else -1)*(abs(delta)*percent//100)
            left,top = origin(width,sw,pos[0]),origin(height,sh,pos[1])
            for y in range(14):
                for x in range(16):
                    bx,by = x-1,y-1+scroll
                    sx,sy = bx-left,by-top
                    value = 0
                    if (1<=y<13 and 0<=bx<width and 0<=by<height and 0<=sx<sw and 0<=sy<sh):
                        value = 1+(sy*4//sh)*8+sx*8//sw
                    at = 4*(16*y+x)
                    got = int.from_bytes(raw[at:at+4],'little')
                    assert got == value,(size,rules,x,y,got,value)
        painted((9,9),'',(9,9))
        painted((9,9),'object-fit:fill',(9,9))
        painted((8,8),'object-fit:contain',(8,4))
        painted((8,8),'object-fit:contain;object-position:bottom right',(8,4),(100,100))
        painted((8,8),'object-fit:cover;object-position:right',(16,8),(100,50))
        painted((8,8),'object-fit:cover;object-position:25.75% center',(16,8),(25,50))
        painted((12,3),'object-fit:cover;object-position:top',(12,6),(50,0))
        painted((12,3),'object-fit:cover;object-position:bottom',(12,6),(50,100))
        painted((8,8),'object-fit:contain;object-position:top!important',(8,4),(50,0),
                inline='object-position:bottom')
        painted((8,8),'object-fit:cover;object-position:left',(16,8),(0,50),
                inline='object-position:right left;object-fit:invalid')
        painted((8,8),'object-fit:cover;object-position:bottom LEFT',(16,8),(0,100),scroll=3)
        painted((14,10),'object-fit:scale-down',(8,4),natural=True)
        painted((10,10),'object-fit:scale-down',(10,5))
        painted((6,6),'object-fit:none;object-position:100% 0%',(8,4),(100,0),natural=True)
        painted((14,1),'object-fit:contain',(2,1))
        painted((1,65535),'object-fit:cover;object-position:100% 50%',(131070,65535),(100,50),scroll=9)
        print('PASS WebView object fit, position, sampled pixels, scroll and viewport clipping')
        assert css('span{color:navy}/*'+'x'*33000+'*/span{color:red}') == '0 ff0000 000000 0'
        assert css('span{color:navy}'+' '*33000+'span{color:red}') == '0 000080 000000 0'
        print('PASS WebView embedded CSS, selector matching, specificity, inline styles and limits')
        form = '<form action="/query"><input name=q value="&copy;&rarr;&hellip;"></form>'
        assert run(base,form).splitlines()[0].endswith(('/query?q='+quote_plus('©→…')).encode())
        fields = ('<input name=q value="中文 &amp; text+"><input disabled name=skip value=x>'
                  '<input type=checkbox name=flag checked><input type=checkbox name=off>'
                  '<input type=radio name=r value=A><input type=radio name=r value=B checked>'
                  '<input type=hidden name=id value=42><select name=lang><option>RU</option>'
                  '<option value=en selected>English</option></select>'
                  '<textarea name=m>Hi</textarea><button name=send value=ok>Go</button>')
        body = 'q='+quote_plus('中文 & text+')+'&flag=on&r=B&id=42&lang=en&m=Hi&send=ok'
        get = '<form action="../find?old=1#frag">'+fields+'</form><form><input name=other></form>'
        target = '/find?'+body
        assert run(base, get) == (f'http://host.test{target}\n/find\nhost.test:80\n'
                                  f'GET {target} HTTP/1.1\r\nHost: host.test\r\nConnection: close\r\n\r\n').encode()
        disabled=('<form action="/states"><fieldset disabled><span></span>'
                  '<legend><input name=a value=1></legend><input name=b value=2>'
                  '<legend><input name=c value=3></legend><fieldset disabled>'
                  '<legend><input name=d value=4></legend></fieldset></fieldset>'
                  '<select name=e><optgroup disabled><option selected>X</option></optgroup>'
                  '<option>Y</option></select><input name=f value=6></form>')
        assert b'GET /states?a=1&e=Y&f=6 HTTP/1.1' in run(base,disabled)
        def labelled(html):
            return run(base,html,'',('', '85')).rstrip(b'\0')
        assert labelled('<label for=a>Text</label><input id=A name=no><input id=a name=yes>') == b'yes'
        assert labelled('<input id=a name=before><label for=a>Text</label>') == b'before'
        assert labelled('<label><b>Box</b><input name=wrapped type=checkbox></label>') == b'wrapped'
        assert not labelled('<label for=missing><input name=wrong></label>')
        assert not labelled('<label for=a>Text</label><input id=a name=secret type=hidden>')
        broken = ('<table><form action="/row"></form><tr><td><input name=q value=in></td>'
                  '<td><input name=x value=two></td></tr></table><input name=outside>')
        assert b'GET /row?q=in&x=two HTTP/1.1' in run(base,broken)
        cell = ('<table><tr><td><form action="/cell"><input name=q value=in>'
                '<td><input name=x value=out></td></tr></table><input name=outside>')
        assert b'GET /cell?q=in HTTP/1.1' in run(base,cell)
        assert b'GET /outer?q=in&after=ok HTTP/1.1' in run(base,
            '<form action="/outer"><table><tr><td><input name=q value=in></td></tr></table>'
            '<input name=after value=ok></form>')
        assert b'GET /save?q=ok HTTP/1.1' in run(base,
            '<form action="/save"><details><summary>Options</summary>'
            '<input name=q value=ok></details></form>')
        external = ('<input form="A&amp;B" name=q value=before>'
                    '<form id="a&amp;b" action="/wrong"><input name=other></form>'
                    '<form id="A&amp;B" action="/right"><input name=middle value=yes></form>'
                    '<input form="missing" name=bad><input form="A&#38;B" name=end value=after>')
        assert b'GET /right?q=before&middle=yes&end=after HTTP/1.1' in run(base,external)
        assert not run(base,'<input name=q form=missing><form id=other></form>')
        post = '<form method=POST action="save?keep=1#frag">'+fields+'</form>'
        assert run(base, post) == ('http://host.test/path/save?keep=1\n/save\nhost.test:80\n'
                                   'POST /path/save?keep=1 HTTP/1.1\r\nHost: host.test\r\nConnection: close\r\n'
                                   'Content-Type: application/x-www-form-urlencoded\r\n'
                                   f'Content-Length: {len(body)}\r\n\r\n{body}').encode()
        override = '<form method=post><input name=x><button formaction="/b" formmethod=get>Go</button>'
        assert run(base, override).startswith(b'http://host.test/b?x=\n')
        secret = '<input type=password name=p value=test>'
        assert not run(base, '<form>'+secret)
        encoded_secret = '<input type="PaSs&#119;orD" name=p value=test>'
        assert not run(base, '<form>'+encoded_secret)
        assert not run(base, '<form method="P&#x4f;ST" action="https://site.test/">'+encoded_secret)
        encoded = ('<form method="P&#x4f;sT"><input name=q value=first>'
                   '<input type="check&#98;ox" name=off><input type="r&#97;dio" name=r checked>'
                   '<input type="f&#105;le" name=skip><button type="bu&#116;ton" name=wrong>'
                   'No</button><button type="Sub&#109;it" name=go value=yes>Go</button></form>')
        sent = run(base,encoded)
        assert b'POST ' in sent and sent.endswith(b'q=first&r=on&go=yes'),sent
        assert run(base,encoded.replace('name=go','formmethod="g&#101;t" name=go')).splitlines()[0].endswith(b'?q=first&r=on&go=yes')
        for kind in ('password','checkbox','submitx','submit'+'z'*20):
            doc = '<form><input name=a><button type="'+kind+'" formaction="/wrong">X</button><button formaction="/ok">Y</button>'
            assert run(base,doc).startswith(b'http://host.test/ok?a='),kind
        assert not run(base, '<form method=post action="https://site.test/">'+secret)
        assert not run(base, '<form><input name=q value="'+'x'*256+'">')
        assert not run(base, '<form>'+'<input name=x>'*33)
        for status in ('307', '308'):
            replay = run(base, post, redirect=('http://HOST.test:80/new', status))
            assert b'POST /new HTTP/1.1' in replay and replay.endswith(body.encode())
            for other in ('http://else.test/', 'https://host.test/', 'http://host.test:81/'):
                assert not run(base, post, redirect=(other, status))
        for status in ('301', '302', '303'):
            result = run(base, post, redirect=('http://host.test/done', status))
            assert b'GET /done HTTP/1.1' in result and body.encode() not in result
        print('PASS native WebView forms, GET, POST and submit overrides')
        print('PASS native WebView preferences, address classification and encoded search')
        print('PASS native HTTP request, proxy settings, escaping, filename and redirect cases')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('assembler', type=Path)
    check(parser.parse_args().assembler.resolve())
