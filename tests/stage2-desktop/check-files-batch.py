"""Verify Files operations on a sorted, multi-page, writable selection."""
from pathlib import Path
import runpy
import sys
import tempfile
from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
h = runpy.run_path(str(here/'demo-session.py'))
root = h['ROOT']
long_name = 'Z last report.txt'
contents = bytes(range(256))*141+b'end'
if sys.argv[2] == '--prepare':
    build = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(build,root/'user/desktop-manifest.json')
    fixtures = {'/single/input.bin': contents, '/remove/sub/child.dat': b'child',
                '/utfedit/中文.txt': b'example', '/batch/'+long_name: contents, '/batch/sub/inside.dat': b'child',
                '/out/keep.txt': b'keep', '/clash/'+long_name: b'old',
                '/moved/keep.txt': b'keep', '/stale/a.txt': b'a', '/stale/b.txt': b'b',
                '/partial/first.txt': b'first', '/partial/locked/inside.txt': b'locked',
                '/partial/last.txt': b'last', '/dest/start.txt': b'start'}
    for i in range(12):
        fixtures[f'/batch/f{i:02}.dat'] = bytes([i])
    with tempfile.TemporaryDirectory() as tmp:
        for i,(name,raw) in enumerate(fixtures.items()):
            p = Path(tmp)/str(i)
            p.write_bytes(raw)
            files[name] = p
        Path(sys.argv[1]).write_bytes(build['build_image'](manifest=files,writable_paths=set(fixtures)-{'/partial/locked/inside.txt'})[0])
    sys.exit()

ui = h['Desktop'](Path(sys.argv[1]))
disk = Path(sys.argv[2])
fat = runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))['Fat32']
dialog = runpy.run_path(str(here/'check-runod.py'))
run = dialog['AC97SND']['run_command']


def volume():
    return fat(disk.read_bytes(),long_names=True)


def names(folder):
    return {e.name.upper() for e in volume().readdir(folder)}-{'..','.'}


def line(value, y=263, x=12, ink='ade8f4', bg='182532'):
    matches = [dialog['text'](value,dx+x,dy+y,ink,bg) for dx,dy in ((192,224),(320,344))]
    ui.wait(value,lambda f: any(match(f) for match in matches))


def keys(*values):
    for value in values:
        ui.key(value)


def target(value):
    dialog['type_line'](ui,value)
    ui.key('ret')


run(ui,'files /batch')
ui.move(960,695)
keys('alt-f2','ret','insert','end','insert','f5')
line('Copy 2 marked items to an existing folder',44)
line(long_name,116,ink='e9edf2')
target('/clash')
line('Destination already exists. No files overwritten.')
assert names('/clash') == {long_name.upper()}
assert volume().read('/clash/'+long_name) == b'old'
ui.key('f5')
target('/out')
line('Copied 2 marked items.')
assert names('/out') == {'KEEP.TXT','SUB',long_name.upper()}
assert volume().read('/out/sub/inside.dat') == b'child'
assert volume().read('/out/'+long_name) == contents
keys('home','insert','end','insert','f2')
line('Move 2 marked items to an existing folder',44)
target('/moved')
line('Moved 2 marked items.')
assert names('/batch') == {f'F{i:02}.DAT' for i in range(12)}
assert volume().read('/moved/sub/inside.dat') == b'child'
assert volume().read('/moved/'+long_name) == contents
ui.key('esc')
run(ui,'files /moved')
keys('ctrl-a','delete')
line('Delete 3 marked items including folder contents?',44)
ui.key('esc')
line('Alt+F1 Disks')
assert names('/moved') == {'KEEP.TXT','SUB',long_name.upper()}
keys('delete','ret')
line('Deleted 3 marked items.')
assert not names('/moved')
ui.key('esc')

# Copy from Files, close the owner, then paste in Classic KFM.
run(ui,'files /out')
keys('ctrl-a','ctrl-c')
line('Copied file list. Ctrl+V to paste.')
ui.key('esc')
run(ui,'kfm /moved')
ui.move(960,695)
ui.key('ctrl-v')
ui.wait('KFM paste prompt',dialog['text']('Copy 3 clipboard items here?',240,300,'ade8f4','263b4c'))
ui.key('esc')
assert not names('/moved')
ui.key('ctrl-v')
ui.wait('KFM paste recheck',dialog['text']('Copy 3 clipboard items here?',240,300,'ade8f4','263b4c'))
ui.key('ret')
ui.wait('KFM paste complete',dialog['text']('Copied 3 items.',124,546,'ffd68c','182532'))
assert volume().read('/moved/sub/inside.dat')==b'child'
assert volume().read('/moved/'+long_name)==contents
assert volume().read('/out/'+long_name)==contents
keys('ctrl-a','ctrl-x')
ui.wait('KFM cut',dialog['text']('Cut selected items.',124,546,'ffd68c','182532'))
ui.key('f12')
run(ui,'files /clash')
ui.key('ctrl-v')
line('Destination already exists. No files overwritten.')
assert names('/clash')=={long_name.upper()}
assert volume().read('/clash/'+long_name)==b'old'
ui.key('esc')
run(ui,'files /dest')
ui.key('ctrl-v')
line('Move 3 clipboard items here?',44)
ui.key('esc')
assert names('/dest')=={'START.TXT'}
assert names('/moved')=={'SUB','KEEP.TXT',long_name.upper()}
keys('ctrl-v','ret')
line('Moved 3 items.')
assert not names('/moved')
assert volume().read('/dest/sub/inside.dat')==b'child'
assert volume().read('/dest/'+long_name)==contents
assert volume().read('/dest/keep.txt')==b'keep'
ui.key('esc')
print('PASS Files and KFM clipboard transfers, cancellation, conflicts and recursive content')

# A concurrent deletion must never shift the pending selection onto b.txt.
run(ui,'files /stale')
ui.key('insert')
line('a.txt',41,76,'ff6060')
run(ui,'shell')
for command in ('rm /stale/a.txt','exit'):
    target(command)
ui.wait('external removal', lambda _: names('/stale') == {'B.TXT'})
ui.key('esc')
keys('delete','ret')
line('Source changed. Refresh with Ctrl+R.')
assert volume().read('/stale/b.txt') == b'b'
ui.key('ctrl-r')
line('b.txt',41,76,'e9edf2','304b65')
ui.key('esc')
run(ui,'files /partial')
keys('ctrl-a','delete','ret')
line('Stopped after 1 of 3 at locked')
assert names('/partial') == {'LOCKED','LAST.TXT'}
assert volume().read('/partial/locked/inside.txt') == b'locked'
assert volume().read('/partial/last.txt') == b'last'
print('PASS Files sorted batch copy/move, conflicts, recursive delete, cancel and stale selection')


ui.key('esc')
run(ui,'files /single')
ui.key('f5')
target('/remove/sub/copy.bin')
ui.wait('single file staged and committed',lambda _: 'COPY.BIN' in names('/remove/sub'))
assert volume().read('/remove/sub/copy.bin') == contents
assert volume().read('/single/input.bin') == contents
ui.key('f5')
target('/remove/sub/copy.bin')
line('Destination already exists. No files overwritten.')
assert volume().read('/remove/sub/copy.bin') == contents
ui.key('esc')
run(ui,'files /remove')
keys('delete','ret')
ui.wait('single non-empty directory deleted',lambda _: not names('/remove'))
assert volume().read('/single/input.bin') == contents
print('PASS Files single-item stream, conflict and recursive deletion')
ui.key('esc')
run(ui,'files /utfedit')
keys('f2','ctrl-c','home','right','x','ret')
ui.wait('Files inserted a character between two Chinese characters',
        lambda _: names('/utfedit') == {'中X文.TXT'})
assert volume().read('/utfedit/中x文.txt') == b'example'
ui.key('f4')
target('body.txt')
line('File contents (one line)',44)
keys('ctrl-v','ret')
ui.wait('Files pasted the original UTF-8 basename as file contents',
        lambda _: 'BODY.TXT' in names('/utfedit'))
assert volume().read('/utfedit/body.txt') == '中文.txt'.encode()
print('PASS Files Unicode rename and text clipboard across prompts')
