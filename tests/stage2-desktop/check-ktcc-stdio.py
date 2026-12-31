#!/usr/bin/env python3
"""Compile in the guest, then independently check stdio side effects on FAT32."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))

CLIENT = r'''
#include <assert.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/dirent.h>

static FILE *at_exit;
static char input[4096];

static void finish(void)
{
    fputs(" callback", at_exit);
    puts("done");
}

/* Observe committed data through an independent stream. */
static void content(const char *path, const char *want)
{
    char text[80];
    FILE *r = fopen(path, "rb");
    assert(r);
    assert(fread(text, 1, sizeof(text), r) == strlen(want));
    assert(feof(r) && !ferror(r));
    assert(!memcmp(text, want, strlen(want)));
    assert(!fclose(r));
}

static void text_modes(void)
{
    FILE *f = fopen("/modes.txt", "wt+");
    assert(f && fwrite("a\r\n", 1, 3, f) == 3);
    assert(freopen(NULL, "a+t", f) == f);
    assert(!fseek(f, 0, SEEK_SET) && fputc('b', f) == 'b' && !fclose(f));
    assert(!fopen("/modes.txt", "wbt") && errno == EINVAL);
    assert(!fopen("/modes.txt", "wtt") && errno == EINVAL);
    int fd = open("/modes.txt", O_RDONLY);
    assert(fd >= 0 && !fdopen(fd, "rtb") && errno == EINVAL);
    f = fdopen(fd, "rt");
    char buf[4];
    assert(f && fread(buf, 1, 4, f) == 4 && !memcmp(buf, "a\r\nb", 4));
    assert(!fclose(f));
}

static void buffers(void)
{
    char buf[BUFSIZ];
    FILE *f = fopen("/full.txt", "w+b");
    assert(f);
    assert(setvbuf(f, buf, 17, 4) && errno == EINVAL);
    assert(setvbuf(f, buf, _IOFBF, 0));
    assert(!setvbuf(f, buf, _IOFBF, 4));
    assert(fwrite("abc", 1, 3, f) == 3 && ftell(f) == 3);
    assert(!memcmp(buf, "abc", 3));
    content("/full.txt", "");
    assert(fwrite("def", 1, 3, f) == 3);
    content("/full.txt", "abcd");
    fpos_t where;
    assert(!fgetpos(f, &where) && where == 6);
    assert(!fseek(f, -5, SEEK_CUR));
    content("/full.txt", "abcdef");
    assert(fgetc(f) == 'b' && ftell(f) == 2);
    assert(ungetc('X', f) == 'X' && ftell(f) == 1);
    assert(fgetc(f) == 'X' && fgetc(f) == 'c' && !feof(f));
    assert(!fseek(f, 0, SEEK_CUR) && fputc('D', f) == 'D');
    assert(!fsetpos(f, &where) && fgetc(f) == EOF && feof(f));
    rewind(f);
    assert(fread(input, 1, 6, f) == 6 && !feof(f) && !memcmp(input, "abcDef", 6));
    assert(!fseek(f, -1, SEEK_END) && getc(f) == 'f' && !feof(f));
    assert(getc(f) == EOF && feof(f));
    assert(freopen(NULL, "a+", f) == f && !feof(f) && !ferror(f));
    assert(!setvbuf(f, NULL, _IOFBF, 8));
    assert(!fseek(f, 0, SEEK_SET));
    assert(!fputs("G", f) && ftell(f) == 7);
    content("/full.txt", "abcDef");
    assert(!fclose(f));
    content("/full.txt", "abcDefG");

    f = fopen("/line.txt", "w");
    assert(f && !setvbuf(f, NULL, _IOLBF, 32));
    assert(!fputs("line1\nline2\ntail", f));
    content("/line.txt", "line1\nline2\n");
    FILE *g = fopen("/other.txt", "w");
    assert(g);
    setbuf(g, buf);
    assert(!fputs("all", g));
    content("/other.txt", "");
    assert(!fflush(NULL));
    content("/other.txt", "all");
    content("/line.txt", "line1\nline2\ntail");
    setbuf(g, NULL);
    assert(fputc('!', g) == '!');
    content("/other.txt", "all!");
    assert(freopen("/none.txt", "w", f) == f);
    assert(!setvbuf(f, NULL, _IONBF, 0));
    assert(fputs("now", f) == 0);
    content("/none.txt", "now");
    assert(!fclose(f) && !fclose(g));
}

/* This test image boots without the optional RAM disk. */
static int temporary_count(void)
{
    DIR *dir = opendir("/");
    struct dirent *e;
    int count = 0;
    assert(dir);
    while ((e = readdir(dir))) {
        const char *ext = strrchr(e->d_name, '.');
        if (ext && (!strcmp(ext, ".TMP") || !strcmp(ext, ".tmp"))) ++count;
    }
    assert(!closedir(dir));
    return count;
}

static void temporary(void)
{
    char name[L_tmpnam];
    assert(TMP_MAX >= 25 && FOPEN_MAX >= 8);
    assert(tmpnam(name) == name && !fopen(name, "r") && errno == ENOENT);
    char *internal = tmpnam(NULL);
    assert(internal && strcmp(name, internal) && !fopen(internal, "r"));
    FILE *kept = fopen(name, "wx");
    assert(kept && !fputs("safe", kept) && !fclose(kept));
    assert(!fopen(name, "wx") && errno == EEXIST);
    FILE *a = tmpfile(), *b = tmpfile();
    assert(a && b && temporary_count() == 3);
    assert(!setvbuf(a, NULL, _IOFBF, 16));
    assert(fwrite("\0a\xff", 1, 3, a) == 3);
    assert(freopen(NULL, "r", a) == a);
    assert(fgetc(a) == 0 && fgetc(a) == 'a' && fgetc(a) == 255);
    assert(!fclose(a) && temporary_count() == 2);
    assert(freopen("/kept.txt", "w", b) == b && temporary_count() == 1);
    assert(!fputs("reopened", b) && !fclose(b));
    content(name, "safe");
    assert(!remove(name) && temporary_count() == 0);
    a = tmpfile();
    assert(a && !fputs("delete at exit", a));
}

static void errors(void)
{
    FILE *good = fopen("/good.txt", "w");
    FILE *bad = fopen("/bad.txt", "w");
    assert(good && bad);
    assert(!setvbuf(good, NULL, _IOFBF, 16) && !setvbuf(bad, NULL, _IOFBF, 16));
    /* FAT32 cannot represent an offset past UINT32_MAX. */
    assert(!fseek(bad, 0x100000000L, SEEK_SET));
    assert(fputc('X', bad) == 'X' && !ferror(bad));
    assert(fputs("survives", good) == 0);
    assert(fflush(NULL) == EOF && ferror(bad) && errno == EOVERFLOW);
    content("/good.txt", "survives");
    clearerr(bad);
    assert(!ferror(bad) && fclose(bad) == EOF);
    assert(!fputs(" close", good));
    assert(!freopen("/missing", "r", good) && errno == ENOENT);
    content("/good.txt", "survives close");
}

int main(int argc, char **argv)
{
    if (argc == 1) {
        text_modes();
        buffers();
        puts("buffer modes and seek OK");
        errors();
        puts("flush errors OK");
        temporary();
        puts("temporary files OK");
        assert(freopen("/read.txt", "rt", stdin) == stdin);
        assert(!setvbuf(stdin, NULL, _IOFBF, 5));
        assert(getchar() == 'a' && gets(input) == input && !strcmp(input, "bc"));
        int v = 0;
        assert(scanf("%d", &v) == 1 && v == 42);
        assert(getchar() == EOF && feof(stdin));
        assert(freopen(NULL, "r", stdin) == stdin && !feof(stdin) && getchar() == 'a');
        puts("redirected stdin OK");
    } else {
        assert(tmpfile());
        puts("explicit exit OK");
    }
    at_exit = fopen(argc == 1 ? "/normal.txt" : "/exit.txt", "w");
    assert(at_exit && !setvbuf(at_exit, NULL, _IOFBF, BUFSIZ));
    assert(!fputs("main", at_exit) && !atexit(finish));
    assert(freopen("/out.txt", "a", stdout) == stdout);
    assert(!setvbuf(stdout, NULL, _IOFBF, 32));
    assert(putchar('>') == '>' && printf("%d ", argc) == 2 && !puts("hello"));
    assert(freopen("/err.txt", "a", stderr) == stderr);
    errno = ENOENT;
    perror("open");
    assert(errno == ENOENT);
    if (argc != 1) exit(7);
    return 0;
}
'''


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    apps = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in apps}
    (work / 'stdio.c').write_text(CLIENT)
    (work / 'read.txt').write_bytes(b'abc\n42')
    manifest.update({'/STDIO.C': work / 'stdio.c', '/READ.TXT': work / 'read.txt'})
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](work / 'vm', disk)
        run('tcc -Werror /stdio.c -o /stdio.bin')
        line('TCC: /stdio.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        for i, end in enumerate(('NORMAL', 'EXIT'), 1):
            run('term --exec /stdio.bin' + ('' if i == 1 else ' explicit'))
            if i == 1:
                for s in ('buffer modes and seek OK', 'flush errors OK', 'temporary files OK',
                          'redirected stdin OK'):
                    line(s)
            else:
                line('explicit exit OK')
            line('[Program exited] Status ' + ('0' if i == 1 else '7'))
            ui.key('esc')
            volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
            assert volume.read(f'/{end}.TXT') == b'main callback'
            assert volume.read('/OUT.TXT') == b''.join(f'>{n} hello\ndone\n'.encode() for n in range(1, i+1))
            assert volume.read('/ERR.TXT') == b'open: File not found\n' * i
            assert volume.read('/KEPT.TXT') == b'reopened'
            assert not any(e.name.upper().endswith('.TMP') for e in volume.root())
    print('PASS KTCC buffering, seek, flush failures, freopen, tmpfile, tmpnam, return and exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-stdio.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
