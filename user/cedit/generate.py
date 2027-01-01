#!/usr/bin/env python3
"""Compile CEdit's relocatable document operations in OB07 and verify fasm2 output."""
import argparse
import os
from pathlib import Path
import re
import runpy
import struct
import subprocess
import sys
import tempfile

HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
TESTS=ROOT/'tests/stage2-desktop'
SDK='/KOLIBRIOS/DEVELOP/OBERON07/'
leaf=runpy.run_path(str(HERE/'generate-blocks.py'))


def prepare_codec(proc):
    """Bind the original buffered RW procedures to caller-owned K64 spans."""
    source=(HERE/'upstream/Encodings.ob07').read_text()
    constants=source[source.index('CP866*'):source.index('TYPE')].replace('* =',' =')
    constants+='\n    BOM = 0FEFFX;'
    # Adapt the original pointer-based file record to a stack-local cursor.
    def rw(name):
        code=proc('RW',name).replace(name+'* (',name+' (',1).replace('E.','')
        for arg in ('text: tInput','file: tInput','file: tOutput'):
            code=code.replace('('+arg, '(VAR '+arg)
        return code
    # Keep the original scalar reader, extended to four-byte UTF-8 with
    # explicit short-form, surrogate, and out-of-range rejection.
    read=rw('getCharUTF8').replace('code, n: INTEGER;', 'code, n, width: INTEGER;')
    start=read.index('    ELSE\n',read.index('n := 2'))
    end=read.index('    WHILE n > 0 DO',start)
    read=read[:start]+'''    ELSIF (0F0H <= b) & (b <= 0F4H) THEN
        DEC(b,0F0H);
        n := 3
    ELSE n := -1 END;
    width := n;
    code := b;
'''+read[end:]
    read=read.replace('IF n = -1 THEN','''IF (n = -1) OR ((width = 1) & (code < 80H)) OR
       ((width = 2) & (code < 800H)) OR ((width = 3) & (code < 10000H)) OR
       ((code >= 0D800H) & (code <= 0DFFFH)) OR (code > 10FFFFH) THEN''')
    # Start with RW's UTF-8 test and legacy byte votes. The overlapping
    # E0..F1 range alone is inconclusive. Require both lowercase text
    # and evidence outside that range before preferring Windows-1251.
    detect=rw('detectEncoding').replace('res := CP866','res := UTF8',1)
    detect=detect.replace('cp866, cp1251: INTEGER;', 'cp866, cp1251, letters: INTEGER; outside, defined: BOOLEAN;')
    detect=detect.replace('cp1251 := 0;', 'cp1251 := 0; letters := 0; outside := FALSE; defined := TRUE;')
    detect=detect.replace('IF b > 127 THEN', """IF b = 98H THEN defined := FALSE END;
                IF b >= 0E0H THEN INC(letters) END;
                IF ((b >= 0C0H) & (b < 0E0H)) OR (b > 0F1H) THEN outside := TRUE END;
                IF b > 127 THEN""")
    detect=detect.replace('IF cp1251 > cp866 THEN',
                           'IF defined & outside & (letters >= 2) & (cp1251 > cp866) THEN')
    eol=rw('detectEOL').replace('text.getChar(text)','getByte(text)')
    eol=eol.replace('IF res = -1 THEN\n\t\tres := EOL_CRLF','IF res = -1 THEN\n\t\tres := EOL_LF')
    windows=rw('getCharCP1251').replace('tInput)', 'tInput; VAR cp1251: CP)')
    oem=rw('getCharCP866').replace('tInput)', 'tInput; VAR cp866: CP)')
    write=rw('putCharUTF8').replace('    ELSE\n', '''    ELSIF (10000H <= code) & (code <= 10FFFFH) THEN
        putByte(file, code DIV 40000H + 0F0H);
        putByte(file, (code DIV 4096) MOD 64 + 080H);
        putByte(file, (code DIV 64) MOD 64 + 080H);
        putByte(file, code MOD 64 + 080H)
    ELSE
''').replace('putByte(file, UNDEF)','file.error := -3')
    newline=rw('newLine').replace('file.putChar(file,', 'putByte(file,')
    codec=(HERE/'Codec.ob07.in').read_text()
    # K64 stages bytes until the filesystem transaction begins. SPACE
    # and TAB have the same one-byte codes on all supported pages, and
    # neither can be a UTF-8 continuation or a synthetic TAB1 cell.
    trim=proc('Lines','trimLength')
    trim=trim.replace('trimLength* (line:', 'trimLength (VAR line:')
    trim=trim.replace('getChar(line, i)', 'WCHR(Byte(line.data+i))')
    save=proc('Text','save')
    limit=save[save.index('IF trimSpace THEN'):save.index('RW.putString(')].strip()
    limit=limit.replace('Lines.trimLength(line)','trimLength(line)')
    if 'WCHR(Byte(line.data+i))' not in trim or 'Len := trimLength(line)' not in limit:
        raise ValueError('unexpected original Lines.trimLength or Text.save')
    codec=codec.replace('(* Lines.trimLength *)',trim).replace('(* Text.save *)',limit)
    cp='\n\n'.join(proc('Encodings',name) for name in ('InitCP','Init8','InitCP866'))
    codec=codec.replace('(* Encodings.InitCP866 *)',cp)
    codec=codec.replace('(* Encodings.InitCP1251 *)',proc('Encodings','InitCP1251'))
    codec=codec.replace('(* RW.input *)','\n\n'.join((rw('getByte'),rw('peakByte'),read,oem,windows,detect,eol)))
    codec=codec.replace('(* RW.output *)',write+'\n\n'+newline)
    return constants, codec


def click_tolerance(proc):
    mouse=proc('CEdit','MouseEvent')
    tolerance=next(line for line in mouse.splitlines() if 'x - firstClickX' in line)
    return tolerance.strip().removeprefix('IF ').removesuffix(' THEN').replace('U.between','between')


def context_rows():
    source=(HERE/'upstream/CEdit.ob07').read_text()
    body=source[source.index('PROCEDURE CreateContextMenu'):source.index('END CreateContextMenu;')]
    rows=re.findall(r'Menu.AddMenuItem\(menu, (\w+),\s*"([^"]+)"\);',body)
    if len(rows)!=7 or any(not s.isascii() or len(s)>=24 or "'" in s for _,s in rows):
        raise ValueError('unexpected CEdit context menu layout')
    return rows


def context_items():
    rows=context_rows()
    return ('; Generated from CEdit.CreateContextMenu by generate.py.\n'
            '; SPDX-License-Identifier: GPL-3.0-or-later\n'
            'context_items:\n'+''.join(f"        db '{s}',{24-len(s)} dup (0)\n" for _,s in rows))


def prepare_context(proc):
    menu=(HERE/'upstream/Menu.ob07').read_text()
    editor=(HERE/'upstream/CEdit.ob07').read_text()
    constants=editor[editor.index('menuCut ='):editor.index('menuCurLine =')].strip()
    code=(HERE/'Context.ob07.in').read_text()
    sizes=' '.join(next(line.strip() for line in menu.splitlines() if line.strip().startswith(k+' ='))
                   for k in ('itemHeight','fontWidth','LEFT','RIGHT','TOP'))
    code=code.replace('(* Menu.dimensions *)',sizes)
    create=proc('CEdit','CreateContextMenu')
    create=create[create.index('Menu.AddMenuItem'):create.index('RETURN Menu.create')]
    for _,caption in context_rows():
        create=create.replace('"'+caption+'"',str(len(caption)))
    code=code.replace('(* CEdit.CreateContextMenu *)',create.strip().replace('Menu.',''))
    dims='\n    '.join(s.strip() for s in menu.splitlines() if s.strip().startswith(('m.width  :=','m.height :=')))
    dims=dims.replace('m.','menu.').replace('maxLength','menu.maxLength').replace('items.count','menu.count')
    code=code.replace('(* Menu.create *)',dims)
    show=proc('CEdit','ShowMenu')
    enabled=show[show.index('Menu.setEnabled(menu, menuUndo'):show.index('IF menu = context THEN',show.index('menuUndo'))]
    enabled=enabled.replace('Menu.','').replace('~ChangeLog.isFirstGuard(text.edition)','Get(tab+Undo) > 0')
    enabled=enabled.replace('~ChangeLog.isLastGuard(text.edition)','Get(tab+Undo) < Get(tab+Redo)')
    enabled=enabled.replace('CB.available()','available')
    code=code.replace('(* CEdit.ShowMenu enabled *)',enabled.strip())
    pos=show[show.index('IF y + menu.height'):show.index('CanvasToScreen(x, y)')]
    pos=pos.replace('canvas.height','BarY').replace('canvas.width','BarX')
    code=code.replace('(* CEdit.ShowMenu position *)',pos.strip())
    click=proc('CEdit','ClickMenu')
    edit=click[click.index('|menuCut:'):click.index('|menuNew:')].strip()
    edit=edit.replace('T.key(text,','result := ContextKey(tab,')
    history=click[click.index('|menuUndo:'):click.index('|menuFind:')].strip()
    history=history.replace('T.undo(text);','result := 1+Replay(tab,FALSE)').replace('T.redo(text);','result := 1+Replay(tab,TRUE)')
    code=code.replace('(* CEdit.ClickMenu *)',edit+'\n    '+history.replace('\n        repaint',''))
    window=menu[menu.index('PROCEDURE [stdcall] window'):menu.index('END window;')]
    keys=window[window.index('|72:'):window.index('|28:')].strip()
    keys=keys.replace('m.selItem','sel').replace(':= (sel',':= WrapItem(sel').replace(' MOD m.items.count','')
    return constants,code.replace('(* Menu.window keys *)',keys)


def prepare_layout(proc):
    """Use the upstream tab layout to create clickable K64 rectangles."""
    layout=(HERE/'TabLayout.ob07.in').read_text()
    for name in ('setArea','DblClicked','scroll'):
        source=proc('Tabs',name).replace('* (t:', ' (VAR t:').replace('U.between','between')
        layout=layout.replace('(* Tabs.'+name+' *)',source.replace('t.strings.count','t.count'))
    # K64 counts UTF-8 glyph cells instead of measuring the raw bytes.
    pixels=proc('Tabs','tabWidth').replace('tab: tItem','cells: INTEGER')
    pixels=pixels.replace('LENGTH(tab.val)','cells').replace('K.fontWidth','8')
    layout=layout.replace('(* Tabs.tabWidth *)',pixels)
    width=proc('Tabs','Width').replace('Width','TabStripWidth',1).replace('END Width;', 'END TabStripWidth;')
    width=width.replace('(t: tTabs;', '(VAR t: tTabs;').replace('item: List.tItem;', '')
    width=width.replace('item := List.getItem(t.strings, i);','').replace('(item # NIL)','(i < t.count)')
    width=width.replace('tabWidth(item(tItem))','Get(t.texts[i]+TabPixels)').replace('item := item.next;', '')
    layout=layout.replace('(* Tabs.Width *)',width)
    # Tabs.draw computes the latest first tab, then places only whole
    # titles. Replace the platform draw calls with cached coordinates.
    draw=proc('Tabs','draw')
    draw=draw[draw.index('PROCEDURE draw* '):]
    draw=draw.replace('draw* (t:', 'draw (VAR t:').replace('t.strings.count','t.count')
    draw=draw.replace('Width(t,','TabStripWidth(t,').replace('scroll :=','t.arrows :=')
    draw=draw.replace('item: List.tItem;','').replace('scroll: BOOLEAN;','')
    draw=draw.replace('x, y, xmax, n, width, i:', 'x, xmax, n, width:').replace('y := t.y;', '')
    draw=draw[:draw.index('FOR i := 0 TO n DO')]+draw[draw.index('WHILE (n >= 0)'):]
    draw=draw.replace('WHILE (item # NIL)', 'WHILE (n < t.count)')
    draw=draw.replace('tabWidth(item(tItem))','Get(t.texts[n]+TabPixels)')
    draw=draw.replace('item := item.next','').replace('item := NIL','xmax := -1')
    draw=draw.replace('t.freeX := x','t.freeX := x; t.limit := n')
    draw='\n'.join('            drawTab(t.texts[n],x,width);' if s.strip().startswith('drawTab(') else s
                   for s in draw.splitlines() if not s.strip().startswith(('K.','item := List.')))
    layout=layout.replace('(* Tabs.draw *)',draw)
    return layout.replace('(* CEdit.MouseEvent *)',click_tolerance(proc))


def prepare_input(proc):
    code=(HERE/'Input.ob07.in').read_text()
    for name,flag in (('toggleIndents','autoIndents'),('toggleBrackets','autoBrackets'),
                      ('toggleTrimSpace','trimSpace'),('toggleNumbers','lineNumbers')):
        body=proc('Text',name).replace(name+'*;',name+'(VAR '+flag+': BOOLEAN);')
        code=code.replace('(* Text.'+name+' *)',body)
    typed=proc('Text','input')
    pair=typed[typed.index('IF autoBrackets THEN'):typed.index('Lines.modify(curLine);',typed.index('IF autoBrackets THEN'))]
    pair=pair.replace('Lines.insert(curLine, text.cursor.X + 1, WCHR(code))',
                      '''pair[0] := Byte(buffer); pair[1] := code;
                buffer := SYSTEM.ADR(pair); n := 2''')
    code=code.replace('(* Text.input *)',pair.strip())
    # Use a byte boundary following the previous scalar instead of the
    # original index of that scalar in a WCHAR row.
    case=proc('Text','changeCase')
    letters=case[case.index('i := text.cursor.X - 1;'):case.index('IF upper THEN')]
    letters=letters.replace('text.cursor.X - 1','cursor').replace('i >= 0','i > 0')
    letters=letters.replace('U.isLetter(Lines.getChar(line, i))','isLetter(getChar(line,Previous(line,i)))')
    letters=letters.replace('DEC(i)','i := Previous(line,i)')
    code=code.replace('(* Text.changeCase *)',letters.strip())
    count=proc('Text','getSelCnt')
    scalars=count[count.index('res := 0;'):count.index('RETURN res')]
    scalars=scalars.replace('Lines.getChar(line, i) # TAB1','Byte(line.data+i) DIV 64 # 2')
    return code.replace('(* Text.getSelCnt charCnt *)',scalars.strip())


def prepare_mouse(proc):
    event=proc('CEdit','MouseEvent')
    delay=next(line.strip() for line in event.splitlines() if line.strip().startswith('DELAY ='))
    code=(HERE/'Mouse.ob07.in').read_text()
    code=code.replace('(* CEdit.MouseEvent delay *)',delay)
    code=code.replace('(* CEdit.MouseEvent tolerance *)',click_tolerance(proc))
    click=proc('CEdit','click')
    click=click[click.index('IF ~shift THEN'):click.index('T.mouse(text, x, y)')+len('T.mouse(text, x, y)')]
    click=click.replace('T.resetSelect(text)','text.extend := FALSE').replace('T.mouse','mouse')
    return code.replace('(* CEdit.click *)',click.replace('\n','\n    '))


def prepare_select_word(proc):
    # The left iterator is the boundary just after the preceding scalar.
    # It can coincide with the start of the row, even on a blank line.
    word=proc('Text','selectWord')
    body=word[word.index('    x1 := cursorX'):word.index('    IF x1 < x2 THEN')]
    body=body.replace('cursorX - 1','cursorX').replace('x1 + 1','x1').replace('    INC(x1);','')
    body=body.replace('(x1 >= 0)','(x1 > 0) & (Byte(line.data+x1-1) # 10)')
    body=body.replace('U.isWordChar','isWordChar').replace('Lines.getChar','getChar')
    body=body.replace('getChar(line, x1)','getChar(line, Previous(line,x1))')
    body=body.replace('DEC(x1)','x1 := Previous(line,x1)').replace('INC(x2)','x2 := Advance(line,x2)')
    return '''PROCEDURE selectWord(tab: INTEGER; VAR line: tLine; cursorX: INTEGER);
VAR x1,x2: INTEGER;
BEGIN
    SYSTEM.PUT32(tab+Anchor,cursorX);
'''+body+'''    IF x1 < x2 THEN
        SYSTEM.PUT32(tab+Anchor,x1); SYSTEM.PUT32(tab+Caret,x2)
    END
END selectWord;'''


def prepare_tabs(proc):
    """Bind the original text array to demand-backed K64 workspace slices."""
    tabs=(HERE/'Tabs.ob07.in').read_text()
    tabs=tabs.replace('(* TabLayout.ob07.in *)',prepare_layout(proc))
    switch=proc('Tabs','switch').replace('switch* (t:', 'switch (VAR t:')
    switch=switch.replace('t.strings.count','t.count').replace('Width(t,','TabStripWidth(t,')
    tabs=tabs.replace('(* Tabs.switch *)',switch)

    def adapt(body):
        return (body.replace('texts[','tabs.texts[').replace('textsCount','tabs.count')
                    .replace('curText','tabs.current'))

    # The title is derived directly from the current name by the painter.
    insert=proc('CEdit','insert')
    insert=insert[insert.index('FOR i :='):insert.index('curText := pos;')]
    tabs=tabs.replace('(* CEdit.insert *)','''PROCEDURE insert(VAR tabs: tTabs; pos, txt: INTEGER);
VAR i: INTEGER;
BEGIN
    '''+adapt(insert)+'''switch(tabs,pos)
END insert;''')
    # The original close policy keeps the active text when closing a
    # background tab and selects its left neighbor at the right edge.
    close=proc('CEdit','closeFile')
    close=close[close.index('FOR i :='):close.index('IF curText >= 0')]
    tabs=tabs.replace('(* CEdit.closeFile *)','''PROCEDURE closeFile(VAR tabs: tTabs; n: INTEGER);
VAR i: INTEGER;
BEGIN
        SYSTEM.PUT8(tabs.texts[n]+Used,0);
        '''+adapt(close)+'''IF tabs.current >= 0 THEN switch(tabs,tabs.current) END
END closeFile;''')
    lookup=proc('CEdit','getFileNum')
    lookup=lookup[lookup.index('i := 0;',lookup.index('END nameEq;')):]
    lookup=lookup.replace('texts[i].fileName','texts[i]+Name')
    return tabs.replace('(* CEdit.getFileNum *)','''PROCEDURE getFileNum(VAR tabs: tTabs; fileName: INTEGER): INTEGER;
VAR i: INTEGER;
BEGIN
    '''+adapt(lookup))


def prepare_scroll(proc,editor):
    """Bind Scroll.ob07 to the event loop instead of a synchronous polling loop."""
    template=(HERE/'Scroll.ob07.in').read_text()
    original=(HERE/'upstream/Scroll.ob07').read_text()
    fields=original[original.index('tScroll* = RECORD'):original.index('END;',original.index('tScroll* = RECORD'))+4]
    fields=fields.replace('tScroll*','tScroll').replace('*,',',').replace('*:',':')
    fields=fields.replace('canvas: G.tCanvas;', 'started: INTEGER;').replace('change: tProcedure;', '')
    delay=next(s.strip() for s in original.splitlines() if s.strip().startswith('DELAY ='))
    for name in ('MouseUp','setValue','ceil','setPos','MouseMove','MouseDown'):
        body=proc('Scroll',name).replace(name+'* (',name+' (',1).replace('U.between','between')
        body=body.replace('draw(scroll)','')
        body=body.replace('(maxPos + 1) DIV maxVal','Quotient(maxPos + 1,maxVal)')
        body=body.replace('(maxPos + 1) MOD maxVal','maxPos + 1 - n*maxVal')
        body=body.replace('p DIV q + ORD(p MOD q # 0)','Quotient(p+q-1,q)')
        body=body.replace('FLOOR(FLT(value)*FLT(maxPos + 1)/FLT(maxVal))',
                          'Quotient(value*(maxPos+1),maxVal)')
        body=body.replace('FLOOR(FLT(maxVal)*FLT(pos)/FLT(maxPos + 1))',
                          'Quotient(maxVal*pos,maxPos+1)')
        template=template.replace('(* Scroll.'+name+' *)',body)
    button=proc('Scroll','button')
    step=next(s.strip() for s in button.splitlines() if 'setValue(scroll,' in s)
    template=template.replace('(* Scroll.button *)',step.replace('+ btn','+ scroll.btn'))
    draw=proc('CEdit','DrawScroll').replace('Scroll.tScroll','tScroll')
    draw=draw.replace('Scroll.setValue','setValue').replace('Scroll.draw(scroll)','')
    template=template.replace('(* CEdit.DrawScroll *)',draw)
    template=template.replace('(* Text.getScroll *)',editor('getScroll'))
    template=template.replace('(* Text.scroll *)',editor('scroll').replace('scroll (','scrollText (').replace('END scroll;', 'END scrollText;'))
    mouse=proc('CEdit','MouseEvent')
    wheel=mouse[mouse.index('IF shift THEN',mouse.index('scroll := K.Scroll();')):mouse.index('repaint',mouse.index('scroll := K.Scroll();'))]
    sync=mouse[mouse.index('IF (hScroll.value # scrollX)'):mouse.index('repaint',mouse.index('IF (hScroll.value # scrollX)'))]
    template=template.replace('(* CEdit.MouseEvent wheel *)',wheel.strip().replace('T.scroll','scrollText').replace('scroll*3','wheel*3'))
    template=template.replace('(* CEdit.MouseEvent sync *)',sync.strip().replace('T.scroll','scrollText')+' END')
    return template,fields,delay


def prepare(path,reference):
    for source in ('Utils.ob07','Text.ob07','Search.ob07','Lines.ob07','RW.ob07','Encodings.ob07',
                   'Tabs.ob07','CEdit.ob07','Scroll.ob07','Menu.ob07'):
        local=HERE/'upstream'/source
        if reference and local.read_bytes()!=(reference/'programs/develop/cedit/SRC'/source).read_bytes():
            raise ValueError(f'Source differs from KolibriOS: {source}')
    def proc(module,name):
        text=(HERE/'upstream'/(module+'.ob07')).read_text()
        begin=text.index('PROCEDURE '+name)
        end='END '+name+';'
        return text[begin:text.index(end,begin)+len(end)]
    utils='\n\n'.join(proc('Utils',name).replace(name+'*',name,1)
                      for name in ('isDigit','isLetter','upper','lower','isWordChar','streq','between'))
    # The K64 line uses byte offsets. Stop at LF and advance by whole
    # scalars when an original line operation requests the next WCHAR.
    word=proc('Text','getWordPos').replace('line: tLine','VAR line: tLine')
    word=word.replace('Lines.','').replace('U.isWordChar','isWordChar')
    word=word.replace('INC(pos)','pos := Advance(line,pos)')
    word=word.replace('(pos < line.length) &','(pos < line.length) & (Byte(line.data+pos) # 10) &')
    spaces=proc('Text','leadingSpaces').replace('line: tLine','VAR line: tLine').replace('Lines.','')
    # Search.find consumes one bucket in ascending order. Use 32-bit
    # offsets for the bounded K64 tab, not host-sized INTEGERs. Compact
    # results in place and explicitly bound the original WCHAR compare.
    find=proc('Search','find')
    find=find.replace('find* (text: tBuffer; s: ARRAY OF WCHAR; whole: BOOLEAN; list: List.tList;',
                      'find (VAR text: tBuffer; VAR s: tString; n: INTEGER; whole: BOOLEAN; VAR list: tList;')
    find=find.replace('k, pos, n, i, x,','k, pos, i, x,').replace('Utils.','')
    find=find.replace('ASSERT(table # NIL);\n\tn := LENGTH(s);','')
    find=find.replace('k := table.data[ORD(s[0]), 1];','k := list.cnt; list.cnt := 0;')
    find=find.replace('pos := table.data[ORD(s[0]), 0];','pos := list.data;')
    find=find.replace('SYSTEM.GET(pos, x);','x := Get(pos);')
    find=find.replace('IF streq(', 'IF (x + n <= text.length) & streq(')
    find=find.replace('INC(pos, SYSTEM.SIZE(INTEGER))','INC(pos, 4)')
    if 'IF (x + n <= text.length) & streq(' not in find or 'INC(pos, 4)' not in find:
        raise ValueError('unexpected original Search.find, cannot adapt index bounds')
    # Text.findNext locates the next/previous position and wraps at the
    # ends. Keep that loop. Selection and scrolling use the native view.
    original=proc('Text','findNext')
    choose=original[original.index('num := 1;'):original.index('res := pos # -1;')]
    choose=choose.replace('p := text.foundList.first(Search.tPos);','')
    choose=choose.replace('Search.next(p, i)','next(list, i)')
    choose=choose.replace('(pos <= cursorPos)','(Get(text.map+4*pos) <= cursorPos)')
    choose='''PROCEDURE findNext(VAR list: tList; VAR text: tBuffer; cursorPos: INTEGER; prev: BOOLEAN; VAR num: INTEGER): INTEGER;
VAR pos, i, pos0, first, last, cnt: INTEGER;
BEGIN
    cnt := list.cnt;
    first := Get(list.data);
    last := Get(list.data+4*(cnt-1));
    pos0 := -1;
    '''+choose+'''RETURN pos
END findNext;'''
    search=(HERE/'Search.ob07.in').read_text()
    search=search.replace('(* Search.find *)',find).replace('(* Text.findNext *)',choose)
    # Text.wordSel checks the complete selected identifier, not only its
    # neighbors. The K64 span uses byte offsets in the normalized buffer.
    wordsel=proc('Text','wordSel')
    test=wordsel[wordsel.index('i := 0;'):wordsel.index('IF text.searchText')].strip()
    test=test[:test.rindex('END;')].strip()
    test=test.replace('U.isWordChar','isWordChar').replace('Lines.getChar','getChar')
    test=test.replace('curLine, x1 - 1','curLine, Previous(curLine,x1)')
    test=test.replace('str := ""','n := 0')
    if 'Previous(curLine,x1)' not in test or 'n := 0' not in test:
        raise ValueError('unexpected original Text.wordSel')
    search=search.replace('(* Text.wordSel *)',test)
    # Languages.isCS uses CEDIT.INI. Pack stock case-sensitive extensions
    # in the same order as the lowercased bytes in WordCase.
    sensitive=('ini','json','ob07','c','h','cpp','lua','zator')
    conditions=['(ext = '+str(int.from_bytes(name.encode(),'big'))+')' for name in sensitive]
    search=search.replace('(* Languages.isCS *)',' OR '.join(conditions))
    # Map the stock panel's edit-box references to K64 prompt modes.
    keys=proc('CEdit','KeyDown')
    for field in ('FindEdit','ReplaceEdit','GotoEdit'):
        branch=keys[keys.index('EditBox_Focus('+field+') THEN'):]
        start=branch.index('IF shift THEN')
        tab=branch[start:branch.index('END',start)+3]
        tab=tab.replace('SetFocus(', 'focus := ').replace(', TRUE)','')
        if tab.count('focus := ')!=2 or not tab.endswith('END'):
            raise ValueError('unexpected Tab focus transitions for '+field)
        search=search.replace('(* CEdit.KeyDown '+field+' *)',tab)
    f3=keys[keys.index('IF shift THEN',keys.index('(* F3 *)')):keys.index('ELSIF keyCode = 60')].strip()
    f3=f3[:f3.index('END')+3].replace('notFound := ~T.findNext(text, ','prev := ').replace('BKW.value)','value')
    if f3.count('prev := ')!=2:
        raise ValueError('unexpected original F3 direction')
    search=search.replace('(* CEdit.KeyDown F3 *)',f3)
    # The original vector stores a tLine pointer. K64 stores a bounded
    # byte offset in a 32-bit field, with a 64-bit pointer to the vector.
    line_ops=[]
    for name in ('setVectorItem','getVectorItem'):
        op=proc('Lines',name).replace(name+'* (vector:',name+' (VAR vector:')
        op=op.replace('ASSERT(vector # NIL);','').replace('SYSTEM.SIZE(tVectorItem)','4')
        op=op.replace('SYSTEM.PUT(','SYSTEM.PUT32(').replace('SYSTEM.GET(','res := 0; SYSTEM.GET32(')
        # ASSERT calls the OB07 runtime. Keep bounds checks inside the
        # freestanding component, with no access outside the vector.
        op=op.replace('ASSERT((0 <= idx) & (idx < vector.size));','IF (0 <= idx) & (idx < vector.size) THEN')
        op=op.replace('4, item)', '4, item) END').replace('4, res)', '4, res) ELSE res := -1 END')
        line_ops.append(op)
    vector=(HERE/'Vector.ob07.in').read_text().replace('(* Lines.ob07 *)','\n\n'.join(line_ops))
    # Reuse navigation policy verbatim where possible. Bind the global
    # text size to the current canvas, and use a local tText descriptor.
    def editor(name):
        body=proc('Text',name).replace(name+'* (',name+' (',1)
        return body.replace('(text: tText;', '(VAR text: tText;').replace('textsize.', 'text.textsize.')
    get_line=editor('getLine2').replace(': tLine;',': tVectorItem;').replace('Lines.','')
    get_line=get_line.replace('item := NIL','item := -1')
    set_pos=editor('SetPos')
    visible=set_pos[set_pos.index('IF text.scroll.Y'):set_pos.index('IF (text.select.Y')]
    visible='PROCEDURE Visible(VAR text: tText);\nBEGIN\n    '+visible.replace('cursor.', 'text.cursor.')+'END Visible;'
    goto=editor('goto').replace('resetSelect(text);','text.extend := FALSE;')
    # The caller subtracts the client gutter and the top toolbar. The
    # 8x18 grid comes from the same UI that renders these rows.
    mouse=editor('mouse').replace('DEC(x, padding.left);','').replace('DEC(y, padding.top);','')
    mouse=mouse.replace('charWidth','8').replace('y DIV charHeight','GridOffset(y,18)')
    scroll=editor('searchScroll').replace('2 * text.textsize.Y DIV 3','GridOffset(2*text.textsize.Y,3)')
    scroll=scroll.replace('text.textsize.Y DIV 3','GridOffset(text.textsize.Y,3)')
    keys=editor('key')
    home=keys[keys.index('|33:'):keys.index('|37:')]
    home=home.replace('text.last(tLine).length','4*Capacity').replace('text.curLine.length','4*Capacity')
    home=home.replace('leadingSpaces(text.curLine)','Indentation(text)')
    key='''PROCEDURE key(VAR text: tText; code: INTEGER; ctrl: BOOLEAN);
VAR n: INTEGER;
BEGIN
    IF code = 38 THEN UpDown(text,-1)
    ELSIF code = 40 THEN UpDown(text,1)
    ELSE
        CASE code OF
        '''+home+'''    ELSE
        END
    END
END key;'''
    navigation=(HERE/'Navigation.ob07.in').read_text()
    for name,body in [('getLine2',get_line),('visible',visible),('UpDown',editor('UpDown')),
                      ('searchScroll',scroll),('goto',goto),('mouse',mouse),('key',key)]:
        navigation=navigation.replace('(* Text.'+name+' *)',body)
    navigation=navigation.replace('(* Mouse.ob07.in *)',prepare_mouse(proc))
    labels=(HERE/'Labels.ob07.in').read_text()
    toggle=proc('Text','toggleLabel')
    invert=toggle[toggle.index('text.curLine.label'):toggle.index('END toggleLabel;')].strip()
    labels=labels.replace('(* Text.toggleLabel *)',invert.replace('text.curLine.label','label')+';')
    # Preserve Text.gotoLabel's initial step and wrap in both directions.
    # The sparse lookup uses -1 for NIL and returns the stored byte offset.
    jump=editor('gotoLabel')
    jump=jump[:jump.index('line: tLine;')]+'line, n: INTEGER;\nBEGIN\n    '+jump[jump.index('n := text.cursor.Y;'):]
    for item in ('line := text.curLine;', 'NextLine(line);', 'PrevLine(line);',
                 'line := text.first(tLine)', 'line := text.last(tLine)'):
        jump=jump.replace(item,'')
    jump=jump.replace('search(line,','searchLabel(text,line,').replace('NIL','-1')
    jump=jump.replace('IF goto(text, n + 1) THEN END','''IF goto(text, n + 1) THEN
            SYSTEM.PUT32(text.tab+Caret,line);
            SYSTEM.PUT32(text.tab+Anchor,line);
            Locate(text);
            Visible(text)
        END''')
    labels=labels.replace('(* Text.gotoLabel *)',jump)
    navigation=navigation.replace('(* Labels.ob07.in *)',labels)
    text=(HERE/'Document.ob07.in').read_text().replace('(* Text.leadingSpaces *)',spaces)
    text=text.replace('(* Text.selectWord *)',prepare_select_word(proc))
    text=text.replace('(* Input.ob07.in *)',prepare_input(proc))
    text=text.replace('(* Search.ob07.in *)',search)
    text=text.replace('(* Vector.ob07.in *)',vector).replace('(* Navigation.ob07.in *)',navigation)
    constants,codec=prepare_codec(proc)
    text=text.replace('(* Encodings.constants *)',constants).replace('(* Codec.ob07.in *)',codec)
    orig=(HERE/'upstream/Tabs.ob07').read_text()
    constants=orig[orig.index('btnID*'):orig.index('TYPE')].replace('* =',' =')
    constants+=next(s.strip() for s in orig.splitlines() if s.strip().startswith('btnCloseSize ='))+'\n'
    max_texts=next(s.strip() for s in (HERE/'upstream/CEdit.ob07').read_text().splitlines()
                   if s.strip().startswith('maxTexts ='))
    text=text.replace('(* Tabs.constants *)',constants+max_texts.replace('maxTexts','MaxTexts'))
    text=text.replace('(* Tabs.ob07.in *)',prepare_tabs(proc))
    ids,context=prepare_context(proc)
    text=text.replace('(* CEdit.context IDs *)',ids).replace('(* Context.ob07.in *)',context)
    scrollbar,fields,delay=prepare_scroll(proc,editor)
    text=text.replace('(* Scroll.ob07.in *)',scrollbar)
    text=text.replace('(* Scroll.tScroll *)',fields).replace('(* Scroll.delay *)',delay)
    text=text.replace('(* BlockCommit.ob07.in *)',(HERE/'BlockCommit.ob07.in').read_text())
    path.write_text(text.replace('(* Utils.ob07 *)',utils).replace('(* Text.getWordPos *)',word))


def guest(work,source,bin_dir):
    sys.path.insert(0,str(TESTS))
    batch=runpy.run_path(str(TESTS/'check-ktcc-upstream.py'))
    files=batch['fixture_manifest'](batch['builder'],ROOT/'user/desktop-manifest.json')
    compiler=SDK+'COMPILER.KEX'
    inputs={p:f for p,f in files.items()
            if p in (compiler,SDK+'LIB') or p.upper().startswith(SDK+'LIB/LINUX/')}
    inputs['/DOCUMENT.OB07']=source
    inputs['/BLOCKS.OB07']=HERE/'Blocks.ob07'
    commands=[f'!{compiler} /{unit}.ob07 linux64so -out /{unit}.so -upper -nochk a'
              for unit in ('Document','Blocks')]
    for status,log in batch['run_batch'](work,bin_dir.resolve(),inputs,commands):
        print(log.decode(errors='replace'))
        if status:
            raise SystemExit(f'OB07 exited with {status}')
    fs=batch['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    return fs.read('/DOCUMENT.SO'),fs.read('/BLOCKS.SO')


def generate(work,args):
    source=work/'Document.ob07'
    prepare(source,args.source)
    if args.compiler:
        runner=[args.runner.resolve()] if args.runner else []
        def compile_unit(path):
            output=work/path.with_suffix('.so').name
            subprocess.run([*runner,args.compiler.resolve(),path,'linux64so','-out',output,
                            '-upper','-nochk','a'],check=True)
            return output.read_bytes()
        data,blocks=compile_unit(source),compile_unit(HERE/'Blocks.ob07')
    else:
        data,blocks=guest(work,source,args.bin_dir)
    block_code=leaf['extract'](blocks)
    exports={b'EditDocument':'cedit_document', b'SearchDocument':'cedit_search',
             b'NavigateDocument':'cedit_navigate',b'CodecDocument':'cedit_codec',
             b'TabDocument':'cedit_tabs',b'ScrollDocument':'cedit_scroll',
             b'ContextDocument':'cedit_context'}
    entries=dict.fromkeys(exports)
    code=leaf['extract'](data,b'SelectSpan',b'EndDocument',entries)
    # CI can verify a checked-in include by assembling it directly. The
    # trailing dwords are private to this check, outside the app.
    text=(HERE/'document-core.inc').read_text() if args.verify else leaf['render'](code,entries,exports)
    asm=work/'core.asm'
    binary=work/'core.bin'
    labels=['cedit_span',*exports.values()]
    markers=struct.Struct('<'+'I'*len(labels))
    asm.write_text('use64\norg 0\n'+text+'\n'+(HERE/'blocks.inc').read_text()+'\ndd '+','.join(labels)+'\n')
    fork=Path(os.environ.get('FASM2_DIR',ROOT.parent/'fasm2')).resolve()
    fasm=os.environ.get('FASMG',fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    subprocess.run([fasm,"-iInclude 'fasm2.inc'",asm,binary],
                   env=dict(os.environ,INCLUDE=str(fork/'include')),check=True)
    assembled=binary.read_bytes()
    if assembled[:-markers.size]!=code+block_code:
        raise ValueError('fasm2 did not reproduce both OB07 components. Check blocks.inc with generate-blocks.py')
    offsets=markers.unpack_from(assembled,-markers.size)
    if offsets!=(0,*entries.values()):
        raise ValueError('fasm2 and OB07 disagree on the document entry offsets')
    if args.image:
        image=args.image.read_bytes()
        if image[:8]!=b'K64APP01' or image.count(code)!=1 or image.count(block_code)!=1:
            raise ValueError('The assembled CEdit image does not contain both OB07 components')
        # PageMap indexes the two consecutive 128-entry WCHAR tables.
        # CP1251 byte 98h is unassigned and must keep its zero sentinel.
        pages=b''.join(struct.pack('<H',ord(bytes([b]).decode(page,'ignore') or '\0'))
                       for page in ('cp866','cp1251') for b in range(128,256))
        if image.count(pages)!=1:
            raise ValueError('CEdit requires adjacent CP866 and CP1251 Unicode tables')
        captions=b''.join(s.encode().ljust(24,b'\0') for _,s in context_rows())
        if image.count(captions)!=1:
            raise ValueError('Missing original context menu captions')
        start=image.index(code)
        for entry in [start+offset for offset in offsets]+[image.index(block_code)]:
            if not any(image[pos]==0xe8 and pos+5+struct.unpack_from('<i',image,pos+1)[0]==entry
                       for pos in range(start+len(code),len(image)-4)):
                raise ValueError(f'No desktop call to OB07 entry {entry:#x}')
    print('PASS CEdit OB07 document core:',len(code),'bytes, entry offsets',offsets)
    print('PASS CEdit OB07 EditBlock:',len(block_code),'bytes')
    return text


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    parser.add_argument('--compiler',type=Path,help='use a host Linux OB07 cross compiler')
    parser.add_argument('--runner',type=Path)
    parser.add_argument('--source',type=Path,help='KolibriOS checkout to compare original sources')
    mode=parser.add_mutually_exclusive_group()
    mode.add_argument('--check',action='store_true',help='regenerate and compare the assembly text with ndisasm')
    mode.add_argument('--verify',action='store_true',help='compare code and entry offsets without ndisasm')
    parser.add_argument('--image',type=Path,help='verify the generated entry points in cedit.bin')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='cedit-ob07-') as tmp:
        text=generate(Path(tmp),args)
    target=HERE/'document-core.inc'
    if args.check:
        if target.read_text()!=text:
            sys.exit('stale document-core.inc')
    elif not args.verify:
        target.write_text(text)
    captions=HERE/'context-items.inc'
    if args.check or args.verify:
        if captions.read_text()!=context_items():
            sys.exit('stale context-items.inc')
    else:
        captions.write_text(context_items())
