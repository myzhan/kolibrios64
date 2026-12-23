"""Import O. Bogomaz's C game and AZ3/AZ4 glyphs and compile to x86-64."""
from pathlib import Path
import re
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1]/'tools'))
from native_fasm import compile_c, fasm_source

original = here.parents[2]/'kolibrios/programs/games/piton'
source = (original/'c_code.c').read_bytes().decode('latin1').replace('\r','')

# Both strips have transparent black and white pixels. Store the 14 visible
# rows per glyph, indexed by the original CP1251 byte.
glyphs = bytearray(256*14)
for name,base,width in [('az3.h',32,744),('az4.h',192,512)]:
    raw = bytes(int(v,16) for v in re.findall(r'0x(..)',(original/name).read_text()))
    assert len(raw)==width*15*3 and raw[::3]==raw[1::3]==raw[2::3]
    for y in range(14):
        for x in range(width):
            if raw[((y+1)*width+x)*3]:
                glyphs[(base+x//8)*14+y] |= 1<<(x%8)
with (here/'glyphs.h').open('w') as out:
    out.write('static const unsigned char glyphs[256][14] = {\n')
    for pos in range(0,len(glyphs),14):
        out.write('    {'+', '.join(map(str,glyphs[pos:pos+14]))+'},\n')
    out.write('};\n')

def segment(start, end):
    return source[source.index(start):source.index(end)]

# Preserve original assignments, board orientation, drawing coordinates and
# keyboard branches. The native loop supplies timers and handles presentation.
body = segment('void az_puts','void wnd_draw') + segment('int piton_move','void kol_main')
body = body.replace('unsigned char *s','const char *s').replace('az_puti(int','void az_puti(int')
body = body.replace('gb_bar(&screen, ', 'bar(').replace('rand()%29','piton_rand()%29')
body = body.replace('rabbit_new();\nput_r();\nput_z();','put_z();\nrabbit_new();\nput_r();')
body = body.replace('kol_sleep(30);','')
body = body.replace('for (;;)', 'for (int tries=0; tries<1024; tries++)',1)
body = body.replace('if (0 == M[r.x][r.y])\n\t\treturn;\n\t}', '''if (0 == M[r.x][r.y])
        return;
    }
    // Near a full board search all remaining cells, including row/column 30.
    for (int i=1; i<=30; i++)
        for (int j=1; j<=30; j++)
            if (!M[i][j]) { r.x=i; r.y=j; return; }
    mode=3;''')
body = body.replace('int i;\n\nfor (i = len-1;', 'int i;\np_point tail = z[len-1];\n\nfor (i = len-1;')
body = body.replace('rabbit_new();\n\treturn 1;', '''z[len++] = tail;
    clear();
    put_z();
    rabbit_new();
    if (mode==1) put_r();
    return 1;''')
body = re.sub(r'(?m)^\s*(?:kol_.*?;|mode = 0;)\s*$', '', body)
body += 'void key_event(int key)\n{\n'+segment('switch (mode)','\n\t\t\tbreak;\n\n\t\tcase 3:')+'\n}\n'
body = re.sub(r'[\x80-\xff]', lambda m: '\\%03o'%ord(m[0]), body)
body = re.sub(r'\n{3,}', '\n\n',body.replace('//=====================================',''))
body = '\n'.join(line.rstrip() for line in body.splitlines())
assert 'tail;' in body and 'tries' in body and 'mode=3;' in body
(here/'game.h').write_text('/* Adapted from programs/games/piton/c_code.c. Regenerate with generate.py. */\n'+body+'\n')
with tempfile.TemporaryDirectory() as tmp:
    src = Path(tmp)/'piton.c'
    src.write_bytes((here/'piton.c').read_bytes())
    asm = compile_c(src,'clang',extra_flags=('-I',str(here)))
    (here/'core.inc').write_text(fasm_source(asm,'piton','RGB_DATA_END'))
