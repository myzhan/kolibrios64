#!/usr/bin/env python3
"""Run the native interactive shell and check both console directions."""

import argparse
from pathlib import Path
import runpy
import tempfile
import time

REPO = Path(__file__).resolve().parents[2]
runtime = runpy.run_path(str(REPO / 'tests/stage2-desktop/check-runtime.py'))
native = runpy.run_path(str(REPO / 'tests/stage2-desktop/check-native.py'))
builder = runpy.run_path(str(REPO / 'tools/build-fat32-image.py'))
monitor = runtime['monitor']
crop = runtime['crop']
CONSOLE_BG = b'\x10\x17\x1f'
TEXT = b'\xe9\xed\xf2'
APPEND_PREFIX = bytes(range(256))*4+b'old-tail'


def prepare(disk):
    manifest = builder['load_manifest'](REPO / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as directory:
        large = Path(directory) / 'large.txt'
        lines = ['BEGIN OF LARGE FILE\n']
        lines.extend(f'LINE {index:02} ' + '0123456789' * 5 + '\n' for index in range(1, 37))
        lines.append('END OF LARGE FILE\n')
        large.write_text(''.join(lines), encoding='ascii')
        manifest['/LARGE.TXT'] = str(large)
        unicode_text = Path(directory) / 'utf8.txt'
        unicode_text.write_text('a'*511+'Жabcdef\nПривет из Shell\n', encoding='utf-8')
        manifest['/UTF8.TXT'] = str(unicode_text)
        colored = Path(directory) / 'color.txt'
        colored.write_bytes(b' '*510 + b'\n\x1b[1;31;44mR\x1b[0mN\x1b[7mI\x1b[0m\n' +
                            b'color scroll line\n'*25 + b'COLOR END\n')
        manifest['/COLOR.TXT'] = str(colored)
        append_file = Path(directory)/'append.txt'
        append_file.write_bytes(APPEND_PREFIX)
        manifest['/APPEND.TXT'] = str(append_file)
        sample = Path(directory) / 'sample.txt'
        sample.write_text('long-path-contents\n', encoding='ascii')
        manifest['/NAMES/Report with spaces.txt'] = str(sample)
        manifest['/NAMES/Журнал.txt'] = str(sample)
        manifest['/COLUMNS/A.TXT'] = str(sample)
        manifest['/COLUMNS/BETA.TXT'] = str(sample)
        manifest['/RD/1/SHADOW.TXT'] = str(sample)
        scripts = {
            '/SETTINGS/.shell': b'#SHS\necho profile-start\nalias fromprofile=echo alias-from-profile\n',
            '/JOBS/OUTER.SHS': (b'\xef\xbb\xbf#SHS\r\n'
                 + b'  # '+b'a'*535+b'\r\necho script-enter\ncd /jobs\r'
                 + b'inner.shs\r\nmkdir made\necho batch-line > batch.txt\necho script-finished'),
            '/JOBS/INNER.SHS': b'#SHS\necho nested-script\n',
            '/JOBS/LOOP.SHS': b'#SHS\nloop.shs\n',
            '/JOBS/BOOT.SHS': b'#SHS\necho launched-from-command-line\n',
            '/JOBS/BAD.SHS': b'#SHS\nmkdir rejected\x00\necho invalid',
            '/JOBS/FILES.SHS': (
                b'#SHS\nmkdir /tree\\one/two\nmkdir /tree/one/two\n'
                b'touch "/tree/one/two/New Name.txt"\n'
                b'ren "/tree/one/two/New Name.txt" "Renamed Name.txt"\n'
                b'ren "/tree/one/two/Renamed Name.txt" ../misplaced.txt\n'
                b'rmdir /tree/one/two\n'
                b'rmdir "/tree/one/two/Renamed Name.txt"\n'
                b'mkdir /readme.txt/invalid\n'
                b'mkdir /tree/empty\nrmdir /tree/empty/.\n'
                b'mkdir /tree/remove\nrmdir /tree/remove\n'
                b'touch /readme.txt\necho file-commands-done\n'
            ),
            '/JOBS/WAIT.SHS': (
                b'#SHS\n/programs/calendar.bin\nwaitfor\necho wait-complete\n'
            ),
            '/JOBS/PROCS.SHS': (
                b'#SHS\nrun -b /programs/calendar.bin\nrun -b /programs/calendar.bin\n'
                b'pkill cAlEnDaR.BiN\nwaitfor\npkill calendar.bin\n'
                b'waitfor 18446744073709551615\nkill 18446744073709551616\n'
                b'echo process-commands-done\n'
            ),
            '/JOBS/ALIAS.SHS': (
                b'#SHS\nalias one = echo original-value\nalias one=echo replacement-value\n'
                b'alias two=one\ntwo\nalias words here=echo multiword-alias\n'
                b'  words here  \nalias pwd=echo overwritten-builtin\n'
                b'alias cyclea=cycleb\nalias cycleb=cyclea\ncyclea\n'
                b'alias\nfromprofile\necho aliases-done\n'
            ),
            '/JOBS/NORD.SHS': b'#SHS\ncd /rd\ncat /rd/1/shadow.txt\necho no-ramdisk\n',
        }
        for index,(target,content) in enumerate(scripts.items()):
            script = Path(directory)/f'batch{index}'
            script.write_bytes(content)
            manifest[target] = str(script)
        # Copy preserves FAT attributes, so the source of a later rename
        # must be writable in this fixture.
        image, _ = builder['build_image'](manifest=manifest,writable_paths=('/README.TXT','/APPEND.TXT'))
    disk.write_bytes(image)


def check(art, disk):
    wallpaper = (REPO/'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    probes = ((10,200),(500,300),(16,747))
    deadline = time.monotonic() + 30
    while time.monotonic() < deadline:
        try:
            frame = runtime['logical_capture'](art, 'console-boot.ppm')
            if all(crop(frame,x,y,1,1)==wallpaper[4*(1024*y+x):4*(1024*y+x)+3][::-1]
                   for x,y in probes):
                break
        except (OSError, ValueError):
            pass
        time.sleep(.2)
    else:
        raise ValueError('desktop did not reach the expected output size and wallpaper')

    mouse_x, mouse_y = 517, 387

    def click(x, y, wait=.12):
        nonlocal mouse_x, mouse_y
        while (mouse_x, mouse_y) != (x, y):
            dx = min(127, max(-127, x - mouse_x))
            dy = min(127, max(-127, y - mouse_y))
            monitor(art, f'mouse_move {dx} {dy}')
            mouse_x += dx
            mouse_y += dy
            time.sleep(.05)
        for state in (1, 0):
            monitor(art, f'mouse_button {state}')
            time.sleep(wait)

    def key(name):
        reply = monitor(art, f'sendkey {name} 25')
        if 'invalid parameter' in reply.lower():
            raise ValueError(f'QEMU rejected {name}')
        time.sleep(.10)

    def command(line):
        for ch in line:
            key({' ': 'spc', '/': 'slash', '.': 'dot', ':': 'shift-semicolon', '-': 'minus', '>': 'shift-dot',
                 '"': 'shift-apostrophe'}.get(ch, 'shift-'+ch.lower() if ch.isupper() else ch))
        key('ret')

    def wait_frame(name, check_frame):
        deadline = time.monotonic() + 12
        while time.monotonic() < deadline:
            frame = runtime['logical_capture'](art, f'console-{name}.ppm')
            if check_frame(frame):
                return frame
            time.sleep(.15)
        raise ValueError(f'console output did not appear in {name}')

    def text_at(frame, text, x, y, fg=TEXT, bg=CONSOLE_BG):
        return crop(frame, x, y, len(text) * 8, 16) == runtime['glyph_line'](text, fg, bg)

    def terminal_text(name, text):
        return wait_frame(name, lambda frame: any(text_at(frame, text, 204, 234 + 16 * row)
                                                    for row in range(17)))

    def processes():
        click(32, 754)
        click(100, 492)
        click(300, 622)

    click(854, 160)
    click(854, 160)
    terminal_text('prompt', '0:/> ')
    terminal_text('startup-profile', 'profile-start')
    command('mkdir box')
    command('cd box')
    command('pwd')
    terminal_text('cwd', '/box')
    command('cp /readme.txt copy.txt')
    command('mv copy.txt kept.txt')
    command('ls')
    terminal_text('listing', 'KEPT.TXT')
    command('cd ..')
    terminal_text('parent', '0:/> ')
    volume = native['Fat32'](disk.read_bytes())
    if volume.read('/BOX/KEPT.TXT') != volume.read('/README.TXT'):
        raise ValueError('Shell copy or rename modified file contents')
    print('PASS: working-directory resolution, mkdir, listing, copy and rename')

    original = volume.resolve('/README.TXT')
    command('/jobs/files.shs')
    terminal_text('file-commands', 'file-commands-done')
    volume = native['Fat32'](disk.read_bytes(), long_names=True)
    assert {entry.name.lower() for entry in volume.readdir('/tree')} - {'.', '..'} == {'one', 'empty'}
    assert {entry.name for entry in volume.readdir('/tree/one/two')} - {'.', '..'} == {'Renamed Name.txt'}
    assert volume.read('/tree/one/two/Renamed Name.txt') == b''
    created = volume.resolve('/tree/one/two/Renamed Name.txt')
    assert created.created == created.modified and created.accessed == created.modified >> 16
    updated = volume.resolve('/README.TXT')
    assert updated.modified != original.modified and updated.accessed == updated.modified >> 16
    assert (updated.created, updated.cluster, updated.attr) == (original.created, original.cluster, original.attr)
    assert volume.read('/README.TXT') == volume.read('/BOX/KEPT.TXT')
    print('PASS: recursive mkdir, touch timestamps without data changes, ren, and directory-only rmdir')

    command('clear')
    command('/jobs/nord.shs')
    frame = terminal_text('missing-ramdisk-script-end','no-ramdisk')
    assert sum(text_at(frame,'Operation failed.',204,234+16*row) for row in range(17)) == 2
    print('PASS: /rd and /rd/1 are unavailable on a VirtIO system without a RAM disk')

    command('echo "literal > output"')
    terminal_text('quoted-operator','literal > output')
    command('echo "one > sample" > "/quoted output.txt"')
    command('echo two >> "/quoted output.txt"')
    command('echo tail >> /append.txt')
    command('echo >> /empty.txt')
    command('echo invalid > /reject.txt extra')
    terminal_text('redirect-syntax','Invalid or missing arguments.')
    command('echo refused >> /utf8.txt')
    terminal_text('readonly-append','Operation failed.')
    volume = native['Fat32'](disk.read_bytes(),long_names=True)
    assert volume.read('/quoted output.txt') == b'one > sample\n\rtwo\n\r'
    assert volume.read('/APPEND.TXT') == APPEND_PREFIX+b'tail\n\r'
    assert volume.read('/EMPTY.TXT') == b'\n\r'
    assert volume.read('/UTF8.TXT').startswith(b'a'*511)
    assert all(entry.name != 'REJECT.TXT' for entry in volume.readdir('/'))
    command('echo replaced > "/quoted output.txt"')
    command('echo redirect-complete')
    terminal_text('redirect-complete','redirect-complete')
    volume = native['Fat32'](disk.read_bytes(),long_names=True)
    assert volume.read('/quoted output.txt') == b'replaced\n\r'
    print('PASS: quoted echo syntax, create, replace, append across sectors, and read-only rejection')

    command('clear')
    command('more /large.txt')
    terminal_text('end', 'END OF LARGE FILE')
    key('pgup')
    terminal_text('earlier-output', 'LINE 14 ')
    key('pgup')
    terminal_text('start', 'BEGIN OF LARGE FILE')
    key('pgdn')
    key('pgdn')
    terminal_text('tail-again', 'END OF LARGE FILE')
    print('PASS: output larger than the console channel, Page Up and Page Down')

    command('clear')
    command('cat /utf8.txt')
    font = (REPO/'user/charsets/fonts/Unicode-8x16.raw').read_bytes()
    def unicode_at(frame, text, x, y):
        glyphs = b''.join(TEXT if font[ord(char)*16+row] & (1 << column)
                          else CONSOLE_BG for row in range(16)
                          for char in text for column in range(8))
        return crop(frame,x,y,len(text)*8,16)==glyphs
    wait_frame('utf8-split-read',
               lambda frame:any(unicode_at(frame,'Жabcdef',204+67*8,234+16*row)
                                and unicode_at(frame,'Привет из Shell',204,250+16*row)
                                for row in range(16)))
    print('PASS: UTF-8 glyph split between console writes and wrapped Unicode text')

    command('clear')
    command('ls -1 /names')
    terminal_text('spaced-lfn', 'Report with spaces.txt')
    wait_frame('cyrillic-lfn',lambda f:any(unicode_at(f,'Журнал.txt',204,234+16*row)
                                           for row in range(17)))
    command('cat "/names/Report with spaces.txt"')
    terminal_text('quoted-lfn-open', 'long-path-contents')
    command('ls /columns')
    terminal_text('directory-columns','A.TXT     BETA.TXT')
    print('PASS: UTF-8 long filenames, quoted paths, and single or multiple columns')

    command('clear')
    command('echo history-one')
    command('echo history-two')
    key('up')
    key('up')
    wait_frame('recall-older',lambda f:sum(text_at(f,'0:/> echo history-one',204,234+16*row)
                                          for row in range(17)) >= 2)
    key('down')
    command('x')
    terminal_text('recall-and-edit','history-twox')
    command('history')
    terminal_text('history-entry','echo history-two')
    print('PASS: command recall in both directions, editing, and the history listing')

    command('clear')
    command('date')
    terminal_text('calendar-date','Date [dd.mm.yyyy]: ')
    terminal_text('clock-time','Time [hh:mm:ss]: ')
    command('uptime')
    terminal_text('monotonic-uptime','Uptime: 0 day(s), ')
    command('free')
    terminal_text('memory-total','Total [KiB / MiB / %]: ')
    terminal_text('memory-free','Free  [KiB / MiB / %]: ')
    terminal_text('memory-used','Used  [KiB / MiB / %]: ')
    command('ps shell.bin')
    terminal_text('process-heading','PID       NAME')
    wait_frame('process-details',lambda f:any(
        text_at(f,'SHELL.BIN',204+10*8,234+16*row) for row in range(17)))
    command('sleep 1')
    command('sleep -1')
    terminal_text('invalid-sleep','Invalid or missing arguments.')
    print('PASS: Shell RTC date, uptime, memory, process filter and sleep')

    command('clear')
    command('about')
    terminal_text('shell-about','KolibriOS64 Shell')
    command('ver cpu')
    terminal_text('shell-cpu-vendor','AuthenticAMD')
    command('ver kernel')
    terminal_text('shell-kernel-abi','KolibriOS64, native ABI K64APP01')
    command('kfetch')
    for label, value in [('OS', 'KolibriOS64'), ('Kernel', 'K64APP01'),
                         ('Uptime', ''), ('Resolution', '2048 x 1536'),
                         ('CPU', 'AuthenticAMD'), ('Memory', '')]:
        wait_frame('kfetch-' + label.lower(), lambda frame: any(
            text_at(frame, label, 204 + 8*46, 234 + 16*row, fg=b'\x00\xaa\xaa') and
            text_at(frame, ': ' + value, 204 + 8*(46+len(label)), 234 + 16*row)
            for row in range(17)))
    command('reboot kernel')
    terminal_text('unsupported-kernel-restart','Kernel-only restart is unavailable.')
    print('PASS: Shell About, kernel ABI, CPU vendor and kfetch')

    command('clear')
    command('help')
    wait_frame('builtin-list', lambda frame: any(
        text_at(frame, 'commands available:', 228, 234+16*row) for row in range(17)))
    command('help echo')
    terminal_text('echo-help', 'echo TEXT [> FILE | >> FILE]')
    command('help nonexistent')
    terminal_text('unknown-help', "Command 'nonexistent' not found.")
    print('PASS: Shell command list, specific help and unknown help topic')

    command('clear')
    command('cat /color.txt')
    terminal_text('ansi-output-end', 'COLOR END')
    key('pgup')
    wait_frame('ansi-scrollback', lambda frame: any(
        text_at(frame, 'R', 204, 234+16*row, fg=b'\xff\x55\x55', bg=b'\x00\x00\xaa') and
        text_at(frame, 'N', 212, 234+16*row) and
        text_at(frame, 'I', 220, 234+16*row, fg=CONSOLE_BG, bg=TEXT) for row in range(17)))
    print('PASS: Terminal UTF-8 console preserves SGR colors and inverse through scrollback')

    command('clear')
    command('/jobs/outer.shs')
    terminal_text('started-script','script-enter')
    terminal_text('nested-script','nested-script')
    terminal_text('script-eof-line','script-finished')
    terminal_text('script-shared-cwd','0:/jobs> ')
    command('run loop.shs')
    terminal_text('script-nesting-limit','Shell script nesting limit reached.')
    command('bad.shs')
    terminal_text('malformed-script','Cannot read script line.')
    volume = native['Fat32'](disk.read_bytes())
    assert volume.resolve('/JOBS/MADE').is_dir
    assert volume.read('/JOBS/BATCH.TXT') == b'batch-line\n\r'
    if any(entry.name=='REJECTED' for entry in volume.readdir('/JOBS')):
        raise ValueError('invalid script line was executed')
    command('run /programs/shell.bin /jobs/boot.shs')
    wait_frame('script-launch-argument',lambda f:any(
        text_at(f,'launched-from-command-line',x,y+16*row)
        for x,y in ((204,234),(332,354)) for row in range(17)))
    key('esc')
    terminal_text('parent-shell-resumed','0:/jobs> ')
    print('PASS: #SHS startup, mixed line endings, nested scripts, EOF, malformed lines and launch argument')

    command('clear')
    command('wait.shs')
    background = wait_frame('background-and-wait', lambda f: any(
        text_at(f,'Waiting for PID: ',204,234+16*row) for row in range(17))
        and text_at(f,'calendar.bin',328,324,b'\xff\xff\xff',b'\x34\x46\x5a'))
    assert not any(text_at(background,'wait-complete',204,234+16*row) for row in range(17))
    key('esc')
    terminal_text('wait-complete','wait-complete')
    command('clear')
    command('procs.shs')
    terminal_text('process-script-end','process-commands-done')
    frame = terminal_text('process-kill-no-match','No matching process.')
    assert sum(text_at(frame,'Termination requested for PID: ',204,234+16*row)
               for row in range(17)) == 2
    terminal_text('pid-overflow','Invalid or missing arguments.')
    print('PASS: background launch, waiting for the last PID, case-insensitive termination and PID bounds')

    command('clear')
    command('alias.shs')
    frame = terminal_text('aliases-done','aliases-done')
    for expected in ('original-value', 'multiword-alias', 'Alias expansion loop.',
                     'one=echo original-value', 'alias-from-profile'):
        assert any(text_at(frame,expected,204,234+16*row) for row in range(17)), expected
    assert sum(text_at(frame,'Alias name already in use.',204,234+16*row)
               for row in range(17)) == 2
    print('PASS: alias list, chaining, full-line matching, cycle handling and profile definitions')

    command('clear')
    command('run /programs/calendar.bin')
    wait_frame('child-window', lambda frame: text_at(frame, 'calendar.bin', 328, 324,
                                                      b'\xff\xff\xff', b'\x34\x46\x5a'))
    key('esc')
    terminal_text('child-exit', 'Exit status: 0')
    command('exit 7')
    terminal_text('shell-exit', '[Shell exited] Status 7')
    key('ret')
    terminal_text('restart', '0:/> ')
    processes()
    wait_frame('console-task', lambda frame: text_at(frame, 'Console', 855, 439,
                                                      TEXT, b'\x18\x25\x32'))
    key('esc')
    key('esc')                         # close while Shell is blocked in read
    processes()
    wait_frame('closed', lambda image: text_at(image, 'Processes', 372, 283,
                                                         TEXT, b'\x36\x56\x72')
                       and crop(image, 372, 301, 220, 16) == b'\x18\x25\x32' * (220 * 16))
    print('PASS: blocking child wait, exit status, session restart and cleanup of a blocked shell')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('disk', type=Path)
    action = parser.add_mutually_exclusive_group(required=True)
    action.add_argument('--prepare', action='store_true')
    action.add_argument('--art-dir', type=Path)
    args = parser.parse_args()
    try:
        if args.prepare:
            prepare(args.disk)
        else:
            check(args.art_dir.resolve(), args.disk.resolve())
    except (OSError, ValueError, native['Fat32Error']) as error:
        parser.exit(1, f'FAIL: {error}\n')
