"""Build the K64LIB02 codec and standalone player with freestanding Clang."""
from pathlib import Path
import re
import shutil
import sys
import tempfile

here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]/'tools'))
from native_fasm import compile_c, fasm_source

for name,base in [('library','image_end'),('player','player_bss')]:
    with tempfile.TemporaryDirectory() as tmp:
        src=Path(shutil.copy(here/(name+'.c'),tmp))
        assembly=compile_c(src,sys.argv[1] if len(sys.argv)>1 else 'clang',
                           extra_flags=('-I',str(here),'-I',str(here.parent/'ac97snd/freestanding')))
        if name=='library' and re.search(r'\.quad\s+[.a-zA-Z_]',assembly):
            raise ValueError('decoder must remain position independent')
        code=fasm_source(assembly,'minimp3_'+name,base,read_only_tables=True)
        limit=16380 if name=='library' else 256*1024
        code=code.replace('end virtual',f'assert $ - {base} <= {limit}\nend virtual')
        (here/(name+'.inc')).write_text(code)
