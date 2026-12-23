#!/usr/bin/env python3
"""Compile a source subset of Kolibri C-- to native K64APP01 via Clang and fasm2."""
import argparse
import os
from pathlib import Path
import re
import subprocess
import tempfile

from native_fasm import compile_c, fasm_source

ROOT = Path(__file__).resolve().parents[1]
RUNTIME = ROOT / 'tools/cmm64/runtime.h'
# Shield strings, character literals and comments before translating C-- operators.
LEX = re.compile(r'''//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*' ''', re.S | re.X)
TYPES = ('byte', 'word', 'dword', 'qword', 'int', 'char', 'addr')
KEYWORDS = {k.upper(): k for k in ('if','else','while','return','break','continue','switch','case','for')}


def conditions(src):
    # C-- allows IF (a) && (b) and IF (a) || (b) without outer parentheses.
    edits = []
    for match in re.finditer(r'\b(?:if|while)\s*\(', src):
        first = start = match.end()-1
        while True:
            depth = 1
            end = start+1
            while end<len(src) and depth:
                depth += (src[end]=='(') - (src[end]==')')
                end += 1
            if depth:
                raise ValueError('unclosed condition')
            # C-- tests an assignment's result, including "! p = find()".
            # Insert inside the matched operand so chained conditions keep
            # their original short-circuit order.
            assign = re.match(r'\s*!?\s*(\w+)\s*=(?!=)', src[start+1:end-1])
            if assign:
                edits.append((start+1+assign.start(1),'('))
                edits.append((end-1,')'))
            more = re.match(r'\s*(?:&&|\|\|)\s*\(', src[end:])
            if not more:
                break
            start = end+more.end()-1
        if start!=first:
            edits.append((first,'('))
            edits.append((end,')'))
    # Insert from right to left. The outer parentheses and an inner
    # assignment can share a condition but have distinct endpoints.
    for at,token in sorted(edits, reverse=True):
        src = src[:at]+token+src[at:]
    return src


def translate(source, addresses=(), pointers=(), *, bindings=None):
    literals = []
    def protect(m):
        if m[0].startswith('/'):
            return ' ' + '\n'*m[0].count('\n')
        # C-- permits literal line breaks in menu tables and help strings.
        value=m[0]
        if value.startswith('"'):
            value=value.replace('\r\n','\n').replace('\n','\\n')
        literals.append(value)
        return f'__CMM_LITERAL_{len(literals)-1}__'

    if '__CMM_LITERAL_' in source:
        raise ValueError('reserved literal placeholder in input')
    src = LEX.sub(protect, source)
    patterns = []

    def binding(match):
        header = literals[int(match[1])][1:-1].replace('\\','/')
        if bindings is not None:
            bindings.add(header)
        if header == '../lib/patterns/simple_open_dialog.h':
            # Keep the initializer after the application's filter/default_dir.
            return (RUNTIME.parent/'patterns/simple_open_dialog.h').read_text()
        if header == '../lib/gui/checkbox.h':
            for part in ('../lib/patterns/rgb.h',header):
                if part not in patterns:
                    patterns.append(part)
            return ''
        if header in ('../lib/patterns/rgb.h', '../lib/patterns/history.h', '../lib/list_box.h'):
            if header not in patterns:
                patterns.append(header)
            return ''
        if header not in ('../lib/keyboard.h','../lib/cursor.h','../lib/obj/libimg.h','../lib/kolibri.h','../lib/gui/reshare.h','../lib/obj/console.h','../lib/window.h','../lib/random.h','../lib/timers.h','../lib/fs.h','../lib/gui.h',
                          '../lib/array.h','../lib/collection.h','../lib/io.h','../lib/obj/libini.h','../lib/dll.h',
                          '../lib/gui/menu.h','../lib/mouse.h','../lib/ipc.h','../lib/strings.h','../lib/obj/proc_lib.h','../lib/obj/http.h','../lib/obj/iconv.h','../lib/obj/box_lib.h','../lib/clipboard.h'):
            raise ValueError(f'no native C-- binding for {header}')
        return ''

    src = re.sub(r'(?m)^[ \t]*#include[ \t]+__CMM_LITERAL_(\d+)__[ \t]*$', binding, src)
    if re.search(r'\b_rgb\b',src) and '../lib/gui.h' in (bindings or ()) and '../lib/patterns/rgb.h' not in patterns:
        patterns.append('../lib/patterns/rgb.h')
    # Resolve logical dimensions afresh on each redraw after a screen change.
    src = re.sub(r'\bscreen\s*\.\s*w\b', '(GetScreenWidth()+1)',src)
    src = re.sub(r'\bscreen\s*\.\s*h\b', '(GetScreenHeight()+1)',src)
    src = re.sub(r'\bskin_h\b', 'GetSkinHeight()',src)
    src = re.sub(r'\bsc\s*\.\s*(button_text|button|dark|light|line)\b',
                 lambda m:'sc.work_'+('graph' if m[1]=='line' else m[1]),src)
    bad = re.search(r'(?m)^[ \t]*#\s*(?:include|pragma|error)\b.*$|\$[a-zA-Z]+', src)
    if bad:
        raise ValueError('unsupported C-- directive or assembly: '+bad[0].strip())
    if set(addresses) & set(pointers):
        raise ValueError('an identifier cannot have both --pointer and --address')
    src = re.sub(r'\b([01]+)[bB]\b', r'0b\1', src)
    src = re.sub(r'\b[A-Z]+\b', lambda m: KEYWORDS.get(m[0], m[0]), src)
    src = conditions(src)
    src = re.sub(r'\bcalc(?=\s*\()', '', src)
    src = re.sub(r'\bloop\s*\(\s*\)', 'for (;;)', src)
    src = re.sub(r'\bTimer\s*\.\s*revise\b', 'cmm_revise', src)
    src = re.sub(r'\b(sc|mouse)\s*\.\s*get(?=\s*\()', r'cmm_\1_get', src)
    src = re.sub(r'\b(window|_http|collection_int|collection|Array|Dictionary)\s+(\w+)\s*=\s*0\s*;', r'\1 \2={};', src)
    src = re.sub(r'\bvoid\s+main\s*\(', 'void cmm_entry(', src)
    src = re.sub(r'\binline\s+', 'static inline ', src)
    src = re.sub(r':dword\s+(\w+)\s*=\s*(__CMM_LITERAL_\d+__)', r'static const char \1[]=\2', src)

    # C-- also permits local declarations between the signature and opening brace.
    src = re.sub(r'(\b\w+\s+\w+\s*\([^(){};]*\))\s*((?:\w+\s+\w+\s*(?:=\s*\{\}|=\s*\w+)?\s*;\s*)+)\{',
                 r'\1 {\n\2', src)
    src = re.sub(r'(?m)^([ \t]*):(?=struct\b|\w+\s+\w+\s*(?:::|\())', r'\1', src)
    src = re.sub(r'(\.(?:ondraw|onkey|onbutton)\s*=\s*)#(\w+)', r'\1&\2', src)

    def signature(m):
        # C-- carries the last explicit type through a parameter list.
        params, kind = [], None
        for item in m[2].split(','):
            parts = item.split()
            if len(parts)==2 and parts[0] in TYPES:
                kind, name = parts
            elif len(parts)==1 and kind:
                name = parts[0]
            else:
                return m[0]
            params.append(('addr' if name in addresses else kind)+' '+name)
        return m[1]+', '.join(params)+')'
    src = re.sub(r'(\b(?:void|bool|byte|word|dword|qword|int|char)\s+(?:\w+::)?\w+\s*\()([^()]+)\)(?=\s*[{;])', signature, src)
    # C-- functions may return the last explicit EAX computation. Limit
    # this to straight-line bodies: no implicit incoming register state.
    def accumulator(m):
        body = m[2]
        if not re.search(r'\bEAX\s*=(?!=)',body) or re.search(r'\breturn\b',body):
            return m[0]
        if not re.fullmatch(r'(?:\s*EAX\s*(?:[+*/&|^-]|<<|>>)?=[^;]+;)+\s*',body):
            return m[0]
        if not re.match(r'\s*EAX\s*=(?!=)',body):
            return m[0]
        return m[1]+'dword EAX;'+body+'return EAX;}'
    src = re.sub(r'(\bdword\s+(?:\w+::)?\w+\s*\([^()]*\)\s*\{)([^{}]*)\}', accumulator, src)
    # Preserve the widths of siblings in "dword data, size;".
    if addresses or pointers:
        src = re.sub(r'\bdword\s+(\w+(?:\s*,\s*\w+)+)\s*;',
                     lambda m: ''.join('dword '+v.strip()+';' for v in m[1].split(',')), src)
    # Keep output references typed: a stale dword must never receive a pointer.
    src = re.sub(r'\bread_file\s*\(([^,;]+),\s*#(\w+)\s*,\s*#(\w+)\s*\)',
                 r'cmm_read_file(\1, \2, \3)', src)
    for name in addresses:
        if not re.fullmatch(r'[A-Za-z_]\w*', name):
            raise ValueError('invalid address identifier: '+name)
        src = re.sub(r'\bdword\s+((?:\w+::)?)'+name+r'\b', r'addr \g<1>'+name, src)
    for name in pointers:
        if not re.fullmatch(r'[A-Za-z_]\w*', name):
            raise ValueError('invalid pointer identifier: '+name)
        src = re.sub(r'\bdword\s+'+name+r'\b', 'char *'+name, src)
    src = re.sub(r'\bGetIni\s*\(\s*#(\w+)\s*,', r'cmm_get_ini(\1,', src)
    src = re.sub(r'\bload_dll\s*\(\s*libimg\s*,\s*#libimg_init\s*,', 'cmm_load_img(', src)
    # The i386 encoder returns a pointer in EAX and a byte count in ECX.
    # Bind both destinations in one call without exposing register state.
    src = re.sub(r'\bimg_encode\s+stdcall\s*\(([^;]+?)\)\s*;\s*(\w+)\s*=\s*EAX\s*;\s*(\w+)\s*=\s*ECX\s*;',
                 r'\2 = img_encode(\1, \3);', src)
    # A captured image pointer is an address, even when the i386 source
    # transfers the return value through EAX in a separate statement.
    src = re.sub(r'\b(img_(?:create|from_file|decode|convert|scale))\s+stdcall\s*(\([^;]+?\))\s*;\s*(\w+(?:\.\w+)*)\s*=\s*EAX\s*;',
                 r'\3 = \1\2;',src)
    src = re.sub(r'\bload_dll\s*\(\s*boxlib\s*,\s*#box_lib_init\s*,', 'cmm_load_box(', src)
    src = re.sub(r'\bload_dll\s*\(\s*libHTTP\s*,\s*#http_lib_init\s*,', 'cmm_load_http(', src)
    src = re.sub(r'\bload_dll\s*\(\s*libini\s*,\s*#lib_init\s*,', 'cmm_load_ini(', src)
    src = re.sub(r'\bini_enum_(keys|sections)\s+(?:stdcall\s*)?\(([^();]+),\s*#(\w+)\s*\)',
                 r'cmm_enum_\1<\3>(\2)', src)
    src = re.sub(r'\bload_dll\s*\(\s*Proc_lib\s*,\s*#(?:OpenDialog|ColorDialog)_init\s*,', 'cmm_load_proc(', src)
    src = re.sub(r'\bload_dll\s*\(\s*libConsole\s*,\s*#con_init\s*,', 'cmm_load_console(', src)
    # Original zero-argument main() programs use a writable global array.
    # Keep #param pointing at its first byte, not a pointer variable.
    if re.search(r'\b(?:param|I_Param)\b',src) and re.search(r'\bvoid cmm_entry\s*\(\s*(?:void)?\s*\)\s*\{',src):
        src = re.sub(r'\bvoid cmm_entry\s*\(\s*(?:void)?\s*\)\s*\{',
            '''void cmm_entry(char *cmm_args) {
    if (cmm_args) {
        unsigned n=0;
        while (n+1<sizeof(param) && cmm_args[n]) { param[n]=cmm_args[n]; ++n; }
        param[n]=0;
    }''', src)
        src='static char param[4096];\n#define I_Param ((addr)param)\n'+src
    # Retain the sizes of the caller-owned arrays for the three outputs.
    # Folder-only users can omit both directory and leaf buffers.
    def dialog_init(m):
        fields = [v.strip() for v in m[2].split(',')]
        if len(fields)<12:
            raise ValueError('incomplete C-- opendialog initializer')
        for index in (4,9,10):
            value = fields[index]
            if value in ('0','NULL'):
                fields[index] = '{0,0}'
            elif re.fullmatch(r'#\w+',value):
                fields[index] = '{'+value+',cmm_dialog_capacity('+value[1:]+')}'
            else:
                raise ValueError('opendialog outputs must be named byte arrays')
        return m[1]+', '.join(fields)+'}'
    src = re.sub(r'(\bopendialog\s+\w+\s*=\s*\{)([^{}]+)\}',dialog_init,src)
    # PathShow's original fields end with the source length. Retain
    # the size of the named scratch array after widening both pointers.
    def path_init(m):
        fields=[v.strip() for v in m[2].split(',')]
        if len(fields) in (11,12):
            if not re.fullmatch(r'#\w+',fields[10]):
                raise ValueError('PathShow output must be a named byte array')
            if len(fields)==11:
                fields.append('0')
            fields.append('cmm_path_capacity('+fields[10][1:]+')')
        return m[1]+', '.join(fields)+'}'
    src = re.sub(r'(\bPathShow_data\s+\w+\s*=\s*\{)([^{}]+)\}',path_init,src)
    # Keep the destination array type for checked writes, including when
    # the source is itself an address expression such as #url + offset.
    def string_output(m):
        offset = ','+m[3] if m[3] else ''
        return f'{m[1]}(CmmOutput({m[2]}{offset}),'
    src = re.sub(r'\b(strcpy|strcat|strncpy|strncat|chrcat)\s*\(\s*#(\w+)\s*(?:\+\s*(\w+)\s*)?,',
                 string_output, src)
    # Use byte addresses throughout, even for #array + offset.
    src = re.sub(r'#(?!define\b|undef\b|if\b|ifdef\b|ifndef\b|endif\b|else\b)(\w+)', r'((addr)&\1)', src)
    src = re.sub(r'@(\w+)(?=\s*\()', r'\1', src)
    src = re.sub(r'\b(\w+)\s+stdcall\s*\(', r'\1(', src)
    # Exchange is a statement, including after an unbraced IF. Keep each
    # operand intact until the runtime takes its address exactly once.
    if '><' in src:
        # Hide complete index expressions while retaining source offsets.
        masked=list(src)
        depth=0
        for i,ch in enumerate(src):
            if ch==']': depth-=1
            if depth: masked[i]=' '
            if ch=='[': depth+=1
        lvalue = r'\b[a-zA-Z_]\w*(?:\s*\.\s*\w+|\s*\[ *\])*'
        exchanges=re.finditer('('+lvalue+r')\s*><\s*('+lvalue+r')\s*;', ''.join(masked))
        for m in reversed(list(exchanges)):
            lhs,rhs=(src[m.start(k):m.end(k)] for k in (1,2))
            src=src[:m.start()]+f'CMM_EXCHANGE({lhs},{rhs});'+src[m.end():]
        if '><' in src:
            raise ValueError('unsupported exchange operands')
    # Ordinary array indexes and DS/ES addresses can nest inside each other.
    parts, stack, last = [], [], 0
    for m in re.finditer(r'\b(?:DS|ES)(BYTE|WORD|DWORD|QWORD)\s*\[|\[|\]',src):
        parts.append(src[last:m.start()])
        if m[1]:
            kind=m[1].lower()
            if bindings is not None and kind!='byte':
                kind='cmm_packed_'+kind
            parts.append('(*('+kind+' *)(addr)(')
            stack.append('))')
        elif m[0]=='[':
            parts.append('[')
            stack.append(']')
        else:
            if not stack:
                raise ValueError('unmatched closing bracket')
            parts.append(stack.pop())
        last=m.end()
    if stack:
        raise ValueError('unclosed array or memory access')
    src=''.join(parts)+src[last:]
    body = re.sub(r'__CMM_LITERAL_(\d+)__', lambda m: literals[int(m[1])], src)
    return '\n'.join([*(pattern_source(Path(h).name) for h in patterns), body])


def resolve_method_declarations(body, masked):
    # Namespace-qualified definitions supply argument types omitted from
    # C-- class declarations. Keep forward calls (including #callbacks) valid.
    methods = {}
    for m in re.finditer(r'\b(\w+)::(\w+)\s*\(([^()]*)\)\s*\{', masked):
        methods[m[1],m[2]] = body[m.start(3):m.end(3)]
    edits = []
    for cls in re.finditer(r'\bstruct\s+(\w+)\s*\{([^{}]*)\}', masked):
        for decl in re.finditer(r'\b(\w+)\s*\(\s*\)\s*;', cls[2]):
            params = methods.get((cls[1],decl[1]))
            if params:
                at = cls.start(2)+decl.start()+decl[0].index('(')+1
                edits.append((at, params))
    for at, params in reversed(edits):
        body = body[:at]+params+body[at:]
    return body


def pattern_source(name):
    source = (RUNTIME.parent/'patterns'/name).read_text()
    if name == 'checkbox.h':
        source = source.replace('dword text;', 'const char *text;')
        source = source.replace('static dword checkbox_flag;', 'static addr checkbox_flag;')
        source = source.replace('memopen("CHECKBOX", NULL, SHM_READ)', 'cmm_checkbox_image()')
        source = source.replace('strlen(text)', 'cmm_length(text)')
        source += '\n#undef SIZE\n'
    if name == 'history.h':
        # The 32-bit source stores both input and result pointers in dwords.
        # Reclaim the abandoned forward branch before appending another URL.
        source = source.replace('dword in)', 'const char *in)')
        source = source.replace('dword current()', 'char *current()')
        source = source.replace('dword _history::current()', 'char *_history::current()')
        source = source.replace('strcmp(', 'cmm_compare(')
        source = source.replace('items.count = active;', 'items.truncate(active);')
        source = source.replace('active==1', 'active<=1')
    body = translate(source)
    return resolve_method_declarations(body, LEX.sub(lambda m: " "*len(m[0]), body))


def iconv_binding():
    # The native C-- text and drawing interfaces consume CP866.
    def table(chars):
        return ','.join(str(b) for b in chars.encode('cp866','replace'))
    pages = [table(bytes(range(128,256)).decode(name,'replace'))
             for name in ('koi8_r','cp1251','cp1252','iso8859_5')]
    return (RUNTIME.with_name('iconv.hpp').read_text()
            .replace('CMM_PAGE_TABLES', ',\n'.join('{'+page+'}' for page in pages))
            .replace('CMM_OEM_UNICODE', ','.join(str(ord(c)) for c in
                     bytes(range(128,256)).decode('cp866'))))


def translation_unit(source, addresses, pointers):
    bindings = set()
    body = translate(source, addresses, pointers, bindings=bindings)
    runtime = RUNTIME.read_text()
    masked = LEX.sub(lambda m: ' '*len(m[0]), body)
    if re.search(r'\bEnableWindowResize\s*\(', masked):
        runtime = '#define CMM_RESIZE 1\n'+runtime
    uses_background = re.search(r'\b(?:SetBackgroundImage|BG_\w+|DRAW_DESKTOP_BG_\w+)\b',masked)
    uses_img = '../lib/obj/libimg.h' in bindings
    if uses_img or '../lib/gui/reshare.h' in bindings or re.search(
            r'\b(?:GetClientTop|GetClientHeight|GetSkinHeight|GetPixelColorFromScreen|GetScreenPick|cmm_screen_png|CopyScreen|ShadowImage|PutPixel|DrawWideRectangle|DefineUnDragableWindow|PutImage|PutPaletteImage|draw_icon_\w+)\s*\(',masked):
        runtime += '\n'+RUNTIME.with_name('screen.h').read_text()
        runtime += '\n'+RUNTIME.with_name('graphics.h').read_text()
    uses_utf8_text = re.search(r'\b(?:WriteTextUTF8|DrawPathUTF8|PATHSHOW_UTF8|PathShow_data|ed_utf8)\b',masked)
    uses_io = '../lib/io.h' in bindings or re.search(r'\bio\s*\.',masked)
    uses_console = '../lib/obj/console.h' in bindings
    if '../lib/random.h' in bindings:
        runtime += '\n'+RUNTIME.with_name('random.h').read_text()
    if re.search(r'\bmouse\s*\.\s*vert\b', masked):
        runtime = '#define CMM_VERTICAL_SCROLL 1\n'+runtime
    if '../lib/mouse.h' in bindings or re.search(
            r'\bmouse\s*\.\s*(?:key|lkm|mkm|pkm|down|up|move|drag|click|dblclick|hor)\b', masked):
        runtime = '#define CMM_MOUSE 1\n'+runtime
    if re.search(r'\bmouse\s*\.\s*move\b', masked):
        runtime = '#define CMM_MOUSE_MOVE 1\n'+runtime
    if '../lib/gui/menu.h' in bindings or re.search(r'\bopen_lmenu\s*\(', masked):
        runtime = '#define CMM_MENU 1\n'+runtime.replace(
            '// CMM_MENU_BINDING', RUNTIME.with_name('menu.h').read_text().replace(
                '// CMM_MENU_LAUNCH', RUNTIME.with_name('menu-launch.h').read_text()))
    uses_ipc = '../lib/ipc.h' in bindings
    if uses_ipc:
        runtime = '#define CMM_IPC 1\n'+runtime
    uses_proc = bool(bindings & {'../lib/obj/proc_lib.h','../lib/patterns/simple_open_dialog.h'})
    uses_iconv = '../lib/obj/iconv.h' in bindings
    uses_box = '../lib/obj/box_lib.h' in bindings or re.search(r'\b(?:edit_box|progress_bar|scroll_bar|PathShow_data|DrawPathUTF8|cmm_load_box)\b', masked)
    uses_clip = uses_box or '../lib/clipboard.h' in bindings or re.search(r'\bClipboard__\w+\s*\(', masked)
    uses_http = '../lib/obj/http.h' in bindings or re.search(r'\b(?:_http|cmm_load_http)\b', masked)
    uses_ini = re.search(r'\b(?:_ini|cmm_load_ini|cmm_enum_keys|cmm_enum_sections)\b', masked)
    uses_fs = uses_img or re.search(r'\b(?:cmm_get_ini|cmm_read_file|file_exists|dir_exists|real_dir_exists|get_file_size|GetFileInfo|ReadDir|ReadFile|CreateFile|WriteFile|CreateDir|DeleteFile|RunProgram|WaitProcess|notify|cmm_notice)\s*\(', masked)
    uses_strings = '../lib/strings.h' in bindings or re.search(
        r'\b(?:strlwr|strtrim|strltrim|strrtrim|strchrw|chrlnum|__isWhite|strnlen|strncmp|strcmpi|strchr|strrchr|strstr|strstri|replace_char|strcpy|strcat|strncpy|strncat|chrcat)\s*\(', masked)
    uses_objects = re.search(
        r'::|\b(?:collection_int|collection|Array|Dictionary)\b|(?:\.\s*\w+|\bmalloc|\bfree)\s*\(', masked)
    if not any(('../lib/cursor.h' in bindings, uses_background, uses_console, uses_io, uses_utf8_text, '../lib/list_box.h' in bindings, uses_objects, uses_strings,
                uses_ipc, uses_proc, uses_iconv, uses_clip, uses_http, uses_ini, uses_fs)):
        return 'c', runtime+'\n'+body
    body = resolve_method_declarations(body, masked)
    forwards = []
    for m in re.finditer(r'(?m)^[ \t]*(?:static\s+inline\s+)?(?:void|int|dword|byte|word|qword|addr|bool)\s+\w+\s*\([^(){};]*\)(?=\s*\{)', masked):
        forwards.append(m[0]+';')
    objects = RUNTIME.with_name('objects.hpp').read_text()
    if uses_io:
        dirent = (ROOT/'user/common/dirent.h').read_text().replace('#pragma once','')
        objects += '\nnamespace CmmDisk {\n'+dirent+'\n}\n'+RUNTIME.with_name('io.hpp').read_text()
    if uses_utf8_text:
        objects += '\n#define CMM_UTF8_TEXT 1\n'+(ROOT/'user/common/utf8-cell.h').read_text()
        objects += '\n'+RUNTIME.with_name('utf8.hpp').read_text()
    if '../lib/cursor.h' in bindings:
        objects += '\n'+RUNTIME.with_name('cursor.hpp').read_text()
    if uses_background:
        objects += '\n'+RUNTIME.with_name('background.hpp').read_text()
    if uses_console:
        console = RUNTIME.with_name('console.hpp').read_text()
        objects += '\n'+console.replace('CMM_CONSOLE_MAP', ','.join(
            str(ord(c)) for c in bytes(range(128,256)).decode('cp866')))
    if uses_proc:
        abi = (ROOT/'user/proc_lib/dialog.h').read_text().replace('#pragma once','')
        abi = abi.replace('#include "color-dialog.h"',(ROOT/'user/common/color-dialog.h').read_text())
        objects += '\nnamespace NativeProc {\n'+abi+'\n}\n'+RUNTIME.with_name('proc.hpp').read_text()
    if uses_iconv:
        objects += '\n'+iconv_binding()
    if uses_fs:
        objects += '\n'+RUNTIME.with_name('fs.hpp').read_text()
    if uses_img:
        abi = (ROOT/'user/common/zsea-raw.h').read_text().replace('#pragma once','')
        objects += '\nnamespace NativeRaster {\n'+abi+'\n}\n'
        objects += RUNTIME.with_name('libimg.hpp').read_text()
        # Compile the viewer decoders directly against resident input. Keep
        # --emit cpp self-contained and isolate the C files' private names.
        kiv = ROOT/'user/kiv'
        objects += '\n#define K64_MEMORY_RASTER 1\n'
        for decoder in ('tiff', 'xbm', 'xcf'):
            code = (kiv/(decoder+'.c')).read_text()
            if decoder == 'tiff':
                code = code.replace('#include "tiff-ccitt.h"', (kiv/'tiff-ccitt.h').read_text())
            objects += 'namespace kiv_'+decoder+' {\n'+code+'\n}\n'
        objects += '#undef K64_MEMORY_RASTER\n'+RUNTIME.with_name('img-viewer.hpp').read_text()
        objects += '\n'+RUNTIME.with_name('img-raster.hpp').read_text()
        objects += '\n'+RUNTIME.with_name('img-plugins.hpp').read_text()
        if re.search(r'\b(?:img_encode|save_image)\s*\(',masked):
            objects += '\n'+RUNTIME.with_name('img-encode.hpp').read_text()
    if uses_ini:
        abi = (ROOT/'user/libini/libini.h').read_text()
        objects += '\nnamespace NativeIni {\n'+abi+'\n}\n'+RUNTIME.with_name('ini.hpp').read_text()
    if uses_http:
        abi = (ROOT/'user/libhttp/http.h').read_text()
        objects += '\nnamespace NativeHttp {\n'+abi+'\n}\n'+RUNTIME.with_name('http.hpp').read_text()
    if uses_clip:
        objects += '\n'+RUNTIME.with_name('clipboard.hpp').read_text().replace(
            '/* K64_CLIP_SLOTS */', RUNTIME.with_name('clipboard-slots.h').read_text())
    if uses_box:
        abi = (ROOT/'user/boxlib/box.h').read_text()
        objects += '\nnamespace NativeBox {\n'+abi+'\n}\n'+RUNTIME.with_name('box.hpp').read_text()
    if uses_strings:
        objects += '\n'+RUNTIME.with_name('cmm_strings.h').read_text()
        objects += '\n'+RUNTIME.with_name('string_output.hpp').read_text()
    entry = 'void cmm_entry(char *);' if re.search(r'\bcmm_entry\s*\(\s*char\s*\*', masked) else 'void cmm_entry();'
    unit = ['extern "C" {', runtime, entry, '}', objects, *forwards, body]
    return 'cpp', '\n'.join(unit)


def generate(source, addresses, clang, pointers=()):
    ext, body = translation_unit(source, addresses, pointers)
    with tempfile.TemporaryDirectory() as folder:
        path = Path(folder)/('app.'+ext)
        path.write_bytes(body.encode('latin1'))
        assembly = compile_c(path, clang, extra_flags=('-mno-sse','-mno-sse2','-Werror',
            '-Werror=pointer-to-int-cast','-Werror=int-to-pointer-cast','-Wshorten-64-to-32'))
    result = fasm_source(assembly, 'cmm', 'CMM_DATA', initialized_data=True)
    if 'cmm_entry:' not in result:
        raise ValueError('missing void main() entry')
    return result.replace('end virtual\n', 'assert $ <= 0x1007ef000\nend virtual\n')


def read_source(path, stack=()):
    # Local .cmm fragments live beside the program. Keep library includes
    # for binding() and never treat strings or comments as directives.
    path = path.resolve()
    if path in stack:
        raise ValueError('recursive C-- include: '+str(path))
    source = path.read_text(encoding='latin1')
    def expand(m):
        if m[2]:
            # FROM exposes a binary address, not a 32-bit integer.
            asset = (path.parent/m[4].replace('\\','/')).resolve()
            if path.parent not in asset.parents:
                raise ValueError('C-- asset outside program directory')
            if m[3] and (path.parent/m[3].replace('\\','/')).resolve()!=asset:
                raise ValueError('sizeof(file) must refer to the FROM asset')
            data = asset.read_bytes()
            if not data:
                raise ValueError('empty C-- asset: '+str(asset))
            return 'static const byte '+m[2]+'[]={'+','.join(map(str,data))+'};'
        if not m[1]:
            return m[0]
        child = (path.parent/m[1]).resolve()
        if child.parent != path.parent:
            raise ValueError('C-- include outside program directory')
        return read_source(child,stack+(path,))+'\n'
    return re.sub(LEX.pattern+r'|^[ \t]*\#include[ \t]+"([\w.-]+\.cmm)"[ \t]*$'
                  r'|^[ \t]*(?:dword|byte)[ \t]+(\w+)[ \t]*'
                  r'(?:\[\s*(?:sizeof\s*\(\s*file\s+"([^"\r\n]+)"\s*\)\s*)?\][ \t]*)?'
                  r'=[ \t]*FROM[ \t]+"([^"\r\n]+)"[ \t]*;',
                  expand, source, flags=re.M|re.S|re.X)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('source', type=Path)
    ap.add_argument('-o','--output', required=True, type=Path)
    ap.add_argument('--emit', choices=('bin','asm','c','cpp'), default='bin')
    ap.add_argument('--address', action='append', default=[], help='dword holding a byte address')
    ap.add_argument('--pointer', action='append', default=[], help='dword used as char *')
    ap.add_argument('--clang', default=os.getenv('CLANG','clang'))
    ap.add_argument('--fasm2', type=Path, default=os.getenv('FASM2_DIR', ROOT.parent/'fasm2'))
    ap.add_argument('--host', type=Path, default=os.getenv('FASMG'))
    args = ap.parse_args()
    try:
        source = read_source(args.source)
        if args.emit in ('c','cpp'):
            ext, body = translation_unit(source, args.address, args.pointer)
            if args.emit=='c' and ext=='cpp':
                raise ValueError('object methods require --emit cpp')
            args.output.write_bytes(body.encode('latin1'))
            return
        code = generate(source, args.address, args.clang, args.pointer)
        if args.emit=='asm':
            args.output.write_text(code)
            return
        host = args.host or args.fasm2/'build/fasm2-bootstrap/fasmg-macos-x64'
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder)/'program.asm'
            path.write_text("include '"+str(ROOT/'user/common/cmm64.inc')+"'\n"+code)
            subprocess.run([host, "-iInclude 'fasm2.inc'", path, args.output],
                           check=True,env=dict(os.environ,INCLUDE=str(args.fasm2/'include')))
    except (OSError, ValueError, subprocess.CalledProcessError) as exc:
        ap.error(str(exc))


if __name__ == '__main__':
    main()
