#!/usr/bin/env python3
"""Load stock T_EDIT syntax tables and inspect KTCC BoxLib colors and F1 strings."""
import argparse
import hashlib
from pathlib import Path
import re
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
TCC = '/KOLIBRIOS/DEVELOP/TCC/'
STOCK = ROOT.parent / 'kolibrios/programs/other/t_edit/info'
TABLES = ('asm', 'cpp_kol_cla', 'cpp_kol_dar', 'cpp_kol_def', 'default',
          'html', 'ini_files', 'voc_eng_rus', 'win_const')


def cp866(value):
    return ''.join(f'\\x{byte:02x}' for byte in value.encode('cp866'))


CLIENT = r'''
#include <clayer/t_edit.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>

static tedit editor;
static tedit *t = &editor;

static void load(const char *name)
{
    FILE *f = fopen(name, "rb");
    assert(f && !fseek(f, 0, SEEK_END));
    long n = ftell(f);
    assert(n >= 36 && n <= t->syntax_capacity);
    rewind(f);
    t->syntax_file_size = n;
    assert(fread(t->syntax_file, 1, n, f) == n);
    assert(!fclose(f));
    assert(ted_init_syntax_file(t));
    assert(t->text_colors[0] == t->color_wnd_text);
    assert(t->scr_w->bckg_col == t->color_wnd_work);
    assert(t->scr_h->line_col == t->color_wnd_bord);
    assert(!ted_help_word(t) && !ted_help_text(t));
}

static void document(const char *source)
{
    ted_clear(t, 1);
    assert(ted_text_add(t, source, strlen(source), TED_CHANGE_TIME | TED_MOVE_CURSOR));
    assert(!strcmp(t->tex, source));
    ted_text_colored(t);
    assert(t->tim_co == t->tim_ch - t->tim_undo);
}

static unsigned position(const char *part)
{
    char *p = strstr(t->tex, part);
    assert(p);
    return p - t->tex;
}

static void color(const char *part, unsigned index)
{
    unsigned start = position(part);
    for (unsigned i = 0; part[i]; ++i) {
        unsigned actual = t->colors[start+i];
        if (actual != index) printf("%s at %u: %u expected %u\n", part, i, actual, index);
        assert(actual == index);
    }
}

static void help(const char *part, unsigned inside, const char *word, const char *text)
{
    unsigned row, col;
    ted_coords(t, position(part) + inside, &row, &col);
    t->scr_w->position = row / 2;
    t->scr_h->position = col / 2;
    t->cur_y = row - t->scr_w->position;
    t->cur_x = col - t->scr_h->position;
    assert(ted_show_help_f1(t) == (word != NULL));
    if (word) {
        assert(t->help_id < t->key_words_count);
        assert(!strcmp(ted_help_word(t), word));
    } else {
        assert(t->help_id == ~0u && !ted_help_word(t));
    }
    if (text) assert(ted_help_text(t) && !strcmp(ted_help_text(t), text));
    else assert(!ted_help_text(t));
    t->scr_w->position = t->scr_h->position = 0;
}

static void reject(void)
{
    assert(!ted_init_syntax_file(t));
    assert(!t->key_words_data && !t->help_text_f1 && !t->key_words_count);
    assert(!ted_show_help_f1(t) && !ted_help_word(t) && !ted_help_text(t));
    for (unsigned i = 0; i < t->length; ++i) assert(!t->colors[i]);
}

int main(void)
{
    t->syntax_file_size = 512 * 1024;
    t->max_chars = 1024;
    t->wnd_w = 320;
    t->wnd_h = 160;
    t->mode_color = 1;
    assert(ted_init(t));
    for (char c = '0'; c <= '8'; ++c) {
        char path[] = "/s0.syn";
        path[2] = c;
        load(path);
    }
    puts("nine stock tables OK");

    load("/s0.syn");
    assert(t->colors_text_count == 10 && t->key_words_count == 737);
    assert(t->color_cursor == 0xffd000 && t->color_wnd_text == 0xd0d080);
    assert(t->text_colors[2] == 0x00ff00);
    document("mov eax, 12 ; mov eax\rmovsd eax_more\rfoo_mov mov2 MOV\r"
             ".data? temp\rSF_SYS_MISC SF_SYSTEM SF_SYSTEM_GET");
    color("mov", 1);
    color("eax", 2);
    color("12", 3);
    color("; mov eax\r", 4);
    color("movsd", 1);
    color("eax_more", 0);
    color("foo_mov mov2 MOV", 0);
    color(".data?", 1);
    color("SF_SYS_MISC", 5);
    color("SF_SYSTEM_GET", 5);
    help("mov", 1, "mov", "@MOV@");
    help(".data?", 4, ".data?", "@DATA@");
    help("movsd", 2, "movsd", NULL);
    help("foo_mov", 5, NULL, NULL);
    puts("ASM keywords and F1 OK");

    load("/s2.syn");
    document("int xint42 n_7 42\r#define X 12\r"
             "\"a\\\"if\" // return 42\rifx if == != /* hello */ return\r\"unfinished");
    color("int", 1);
    /* Digits test only the immediately adjacent bytes for letters and '_'. */
    color("xint4", 0);
    assert(t->colors[position("xint42") + 5] == 5);
    color("n_7", 0);
    unsigned n = position(" 42\r") + 1;
    assert(t->colors[n] == 5 && t->colors[n+1] == 5);
    color("#define X 12\r", 2);
    color("\"a\\\"if\"", 3);
    color("// return 42\r", 4);
    color("ifx", 0);
    color("==", 1);
    color("!=", 1);
    color("/* hello */", 4);
    color("\"unfinished", 3);
    help("a\\\"if", 3, "\"", "@QUOTE@");
    help("if ==", 1, "if", "@IF@");
    help("!=", 1, "!=", "@NE@");
    help("ifx", 1, NULL, NULL);
    document("\xe0\xf1");
    color("\xe0\xf1", 7);
    puts("escapes and range rules OK");

    load("/s7.syn");
    assert(t->key_words_count == 3921);
    document("application Addis Ababa\rAfrica language");
    color("application", 1);
    color("Addis Ababa", 1);
    color("language", 1);
    help("Addis Ababa", 8, "Addis Ababa", "@ADDIS@");
    puts("dictionary lookup OK");

    load("/s0.syn");
    unsigned original = t->syntax_file_size;
    t->syntax_file_size = 35;
    reject();
    t->syntax_file_size = t->syntax_capacity + 1;
    reject();
    t->syntax_file_size = original;
    unsigned *header = (unsigned *)t->syntax_file;
    unsigned count = header[1];
    header[1] = ~0u;
    reject();
    header[1] = count;
    assert(ted_init_syntax_file(t));
    unsigned char *key = t->key_words_data;
    key[47] = header[0];
    reject();
    key[47] = 1;
    memset(key+40, 0xff, 4);
    reject();
    memset(key+40, 0, 4);
    memset(key, 'X', 40);
    reject();

    /* NUL in a sized document must not match padding in duplicate keys. */
    header[1] = 10;
    memset(key, 0, 10 * 48);
    for (unsigned i = 0; i < 10; ++i) {
        key[i*48] = 'S';
        key[i*48+47] = 1;
    }
    assert(ted_init_syntax_file(t));
    ted_clear(t, 1);
    assert(ted_text_add(t, "S\0\0S", 4, TED_CHANGE_TIME));
    ted_text_colored(t);
    assert(!memcmp(t->colors, "\1\0\0\1", 4));
    load("/s0.syn");
    document("mov");
    color("mov", 1);
    ted_delete(t);
    puts("malformed syntax recovery OK");
    return 0;
}
'''
for marker, phrase in [('MOV', 'поместить значение второго операнда в первый'),
                       ('DATA', 'неинициализированные данные'), ('QUOTE', 'строковая константа'),
                       ('IF', 'условный оператор'), ('NE', 'не равно'), ('ADDIS', 'Аддис-Абеба')]:
    CLIENT = CLIENT.replace('@' + marker + '@', cp866(phrase))


def stock_tables(files, source):
    """Check the installed tables against the original CP866 wo records."""
    tables = {}
    # The standalone CI checkout contains compiled .syn tables only.
    # Pin every byte of that corpus, including the CP866 descriptions.
    digest = hashlib.sha256()
    asm_inc = (source / 'asm.inc').read_bytes() if source else None
    for index, name in enumerate(TABLES):
        short = name.replace('_kol', '').replace('_files', '').upper()
        payload = files[f'/KOLIBRIOS/UTILS/TEDIT/INFO/{short}.SYN']
        data = (ROOT / payload).read_bytes()
        tables[f'/S{index}.SYN'] = payload
        digest.update(data)
        if source is None:
            continue
        asm = (source / (name + '_syn.asm')).read_bytes().replace(b"include 'asm.inc'", asm_inc)
        rows = re.findall(rb"(?m)^wo<(.+)>,([^,]*),(\d+),([^,]*),(\d+)", asm)
        colors, words = struct.unpack_from('<II', data)
        assert colors and words == len(rows) and 32 + 4 * colors + 48 * words <= len(data)
        for i, (text, help_ref, flags, stop, color) in enumerate(rows):
            record = struct.unpack_from('<40sIBHB', data, 32 + 4 * colors + 48 * i)
            expected = bytes([int(text)]) if text.isdigit() else text[1:-1]
            for byte in (39, 9, 13):
                expected = expected.replace(b"',%d,'" % byte, bytes([byte]))
            assert record[0].rstrip(b'\0') == expected, (name, i, text)
            assert bool(record[1]) == (help_ref not in (b'', b'0')), (name, i, text)
            escape, _, end = stop.partition(b' shl 8)+')
            terminator = (int(escape[1:]) << 8) + int(end) if end else int(stop or b'0')
            assert record[2:] == (int(flags), terminator, int(color)), (name, i, text)
    assert digest.hexdigest() == 'a3b42c4057fe7bf1645ad33d67247ceb1504011187307fc4f0d1f745c03bfd6d'
    return tables


def check(work, bin_dir, source):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = {'/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
             TCC + 'LIB/LIBBOX_LIB.A', '/LIB/BOXLIB.K64'}
    manifest = {p: f for p, f in files.items() if p in paths or p.startswith(TCC + 'INCLUDE/')}
    manifest.update(stock_tables(files, source))
    (work / 'test.c').write_text(CLIENT)
    manifest['/TEST.C'] = work / 'test.c'
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        run('tcc -Werror /test.c -lbox_lib -o /syntax.bin')
        line('TCC: /syntax.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        run('term --exec /syntax.bin')
        for text in ('nine stock tables OK', 'ASM keywords and F1 OK', 'escapes and range rules OK',
                     'dictionary lookup OK', 'malformed syntax recovery OK'):
            line(text)
        line('[Program exited] Status 0')
        ui.key('esc')
        print('PASS KTCC TextEditor stock syntax tables, colors, CP866 F1 and malformed reloads')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--source', type=Path, default=STOCK if STOCK.exists() else None)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-syntax.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.source.resolve() if args.source else None)
