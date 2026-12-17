#!/usr/bin/env python3
"""Open the stock Guide through APP+ and follow its local links."""
from pathlib import Path
import runpy
import sys

web = runpy.run_path(str(Path(__file__).with_name('check-webview.py')))
h = web['h']
d = h['Desktop'](Path(sys.argv[1]))
h['open_additional_panel'](d)
h['launch_additional_app'](d, 'Guide')
d.move(950, 695)


def page(title):
    # WebView append_title_scalar retains the first 20 Unicode characters.
    d.wait(title, lambda f: web['tab_label'](f, 0, title[:20], count=1))


def follow(index):
    for _ in range(index):
        d.key('tab')
    d.key('ret')


page('Справочник Kolibri')
for index, title in enumerate(('Решение проблем и часто задаваемые вопросы', 'Поддержка оборудования'), 1):
    follow(index)
    page(title)
    follow(1)
    page('Справочник Kolibri')


def link_rows(frame):
    # The first seven anchors start at the same left edge. Follow their
    # actual underlines even if CSS text scaling changes line heights.
    line = bytes.fromhex('5551ff') * 16
    rows = []
    for y in range(web['TOP'], web['BOTTOM']):
        offset = (1024*y + web['X']+9)*3
        if frame[offset:offset+len(line)] == line and (not rows or rows[-1]+2 < y):
            rows.append(y)
    if len(rows) == 7:
        return rows


rows = d.wait('Guide local links', link_rows)
for y, name in zip(rows[2:], ('SYSFUNCS.TXT', 'MTDBG.TXT', 'fasm.txt', 'INI.TXT', 'OPENDIAL.TXT')):
    d.click(web['X']+19, y-4)
    d.move(950, 695)
    d.wait(name, lambda f: web['ui'](f, 158, 150, name), timeout=15)
    if name == 'fasm.txt':
        d.key('ctrl-end')
        count = (h['ROOT'] / 'user/webview/guide/fasm.txt').read_bytes().count(b'\n') + 1
        d.wait('end of FASM manual', lambda f: web['ui'](f, 199, 648, str(count), bg='eaeaea'))
    d.click(793, 74)
    page('Справочник Kolibri')
print('PASS Guide APP+, Russian pages, DocPack and complete FASM manual')
