#!/usr/bin/env python3
"""Compile SQLite 3.36.0 inside K64, reopen the database and read its FAT bytes on the host."""
import argparse
import lzma
import os
from pathlib import Path
import runpy
import sqlite3
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
ARCHIVE = SDK+'SQLITE.ZIP'
SOURCE = '/SQLITE/'
REFERENCE = Path(os.environ.get('K64_SQLITE_REFERENCE',
                                 suite['REFERENCE'].parents[2]/'contrib/sdk/sources/sqlite3'))
INIT = """CREATE TABLE inventory(id INTEGER PRIMARY KEY, name TEXT UNIQUE, data BLOB);
BEGIN;
INSERT INTO inventory VALUES
 (1, 'alpha', x'0001FF'), (4294967297, '中文', zeroblob(9000));
COMMIT;
BEGIN;
DELETE FROM inventory;
ROLLBACK;
SELECT id,name,length(data) FROM inventory ORDER BY id;
PRAGMA integrity_check;
"""
EXTRA = """SELECT sqlite_version(),trunc(-1.9),sqrt(9),json_extract('{"n":42}','$.n');
CREATE VIRTUAL TABLE docs USING fts5(body);
INSERT INTO docs VALUES('guest database');
SELECT count(*) FROM docs WHERE docs MATCH 'guest';
CREATE VIRTUAL TABLE bounds USING rtree(id, x1,x2);
INSERT INTO bounds VALUES(17, 2,5);
SELECT id FROM bounds WHERE x1<=4 AND x2>=4;
"""


def check(work, bin_dir, require_upstream):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {path: files[path] for path in ('/PROGRAMS/SQLITE.BIN', '/KOLIBRIOS/DEVELOP/SQLITE3/SQLITE3', SDK+'LIB/LIBC.A')}
    extra['/CRT.O'] = files[SDK+'LIB/CRT0.O']
    extra[ARCHIVE] = files[ARCHIVE]
    extra['/PROGRAMS/UNZ.BIN'] = files['/PROGRAMS/UNZ.BIN']
    extra['/PROBE.C'] = HERE/'ktcc-sqlite.c'
    for name, script in (('INIT.SQL', INIT), ('EXTRA.SQL', EXTRA)):
        (work/name).write_text(script)
        extra['/'+name] = work/name

    cli = '!/programs/sqlite.bin'
    src = SOURCE.lower()
    cases = [
        ('!/programs/unz.bin -h -o / '+ARCHIVE.lower(), 0, ''),
        ('!/kolibrios/develop/sqlite3/sqlite3 --version', 0, '3.36.0'),
        (cli+' /data.db -read /init.sql', 0, '1|alpha|3\n4294967297|中文|9000\nok'),
        (cli+' /data.db "SELECT count(*) FROM inventory;"', 0, '2'),
        (cli+' /data.db "INSERT INTO inventory(id) VALUES(1);"', 1, 'UNIQUE constraint failed'),
        (f'-Werror -c {src}engine.c -o /sql.o', 0, 'TCC: /sql.o'),
        (f'-Werror /sql.o {src}vfs.c {src}cli.c -lm -o /new.bin', 0, 'TCC: /new.bin'),
        ('!/new.bin /data.db "UPDATE inventory SET name=\'beta\' WHERE id=1; SELECT changes();"', 0, '1'),
        ('!/new.bin :memory: -read /extra.sql', 0, '3.36.0|-1.0|3.0|42\n1\n17'),
        (f'-Werror -nostdlib /crt.o /sql.o {src}vfs.c {src}cli.c -lm -ltcc1 -lc -o /static.bin', 0, 'TCC: /static.bin'),
        ('!/static.bin /data.db "SELECT name,hex(data) FROM inventory WHERE id=1;"', 0, 'beta|0001FF'),
        (f'-Werror -I{src} /sql.o {src}vfs.c /probe.c -lm -o /p.bin', 0, 'TCC: /p.bin'),
        ('!/p.bin', 0, 'PASS SQLite C bindings and truncation'),
        (cli+' /data.db', 0, 'inventory'),
        (cli+' /data.db "PRAGMA integrity_check;"', 0, 'ok'),
        (cli+' -readonly /data.db "SELECT name FROM inventory WHERE id=1;"', 0, 'beta'),
        (cli+' --readonly /data.db "DELETE FROM inventory;"', 1, 'SQL error 8:'),
        (cli+' -readonly /missing.db "SELECT 1;"', 1, 'Cannot open /missing.db'),
    ]
    commands = [case[0] for case in cases]
    interaction = b'.tables\n.schema\nSELECT count(*)\nFROM inventory;\n.quit\n\x04'
    streams = [interaction if cmd == cli+' /data.db' else b'' for cmd in commands]
    results = suite['run_batch'](work, bin_dir, extra, commands, stdin=streams, memory=384, disk_mib=64)
    for (cmd, status, expected), (actual, output) in zip(cases, results, strict=True):
        if actual!=status or expected.encode() not in output.replace(b'\r',b''):
            raise AssertionError((cmd, actual, output[:1024]))
        if cmd == '!/p.bin':
            assert b'PASS SQLite transactions and hot journal recovery' in output, output
        if cmd == cli+' /data.db':
            assert b'CREATE TABLE inventory' in output and b'2\n' in output.replace(b'\r',b''), output
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    for filename in ('sqlite3.c','sqlite3.h','engine.c','vfs.c','cli.c'):
        reference = REFERENCE/filename if filename.startswith('sqlite3.') else ROOT/'user/ktcc/sqlite'/filename
        if require_upstream or reference.is_file():
            assert disk.read(SOURCE+filename.upper()) == reference.read_bytes(), filename
    assert disk.read('/SQL.O').startswith(b'\x7fELF\x02\x01')
    rebuilt = disk.read('/NEW.BIN')
    shipped = disk.read('/PROGRAMS/SQLITE.BIN')
    assert shipped[24:32]==b'CMDIPC64' and shipped[224:]==rebuilt[224:]
    assert rebuilt==lzma.decompress((ROOT/'user/ktcc/sqlite/cli.img.xz').read_bytes())
    assert not any(e.name.upper().endswith('-JOURNAL') for e in disk.readdir('/'))
    assert not any(e.name.upper() in ('MISSING.DB', 'TRUNCATE.JRN') for e in disk.readdir('/'))
    database = work/'data.db'
    database.write_bytes(disk.read('/DATA.DB'))
    assert database.read_bytes().startswith(b'SQLite format 3\x00')
    with sqlite3.connect(database.as_uri()+'?mode=ro',uri=True) as db:
        assert db.execute('PRAGMA integrity_check').fetchone() == ('ok',)
        assert db.execute('SELECT * FROM inventory ORDER BY id').fetchall() == [
            (1, 'beta', b'\0\x01\xff'), (4294967297, '中文', bytes(9000))]
    print('PASS KTCC guest SQLite build, CLI, two link modes, transactions, hot journal recovery and host database integrity')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-upstream', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='ktcc-sql-', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.require_upstream)
