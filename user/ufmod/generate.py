"""Regenerate the native uFMOD library and both examples."""
from pathlib import Path
import re
import shutil
import sys
import tempfile

here=Path(__file__).resolve().parent
audio=here.parent/'ac97snd'
sys.path.insert(0,str(here.parents[1]/'tools'))
from native_fasm import compile_c,fasm_source

names=re.findall(r'\b(uFMOD_\w+)\(', (here/'ufmod.h').read_text())
assert len(names)==11
exports=['        dq LIBRARY_V2_MAGIC',
         f'        dd image_end-base,{2*len(names)},image_end-base,image_end-base+16384,0,code_start-base']
for prefix in ('','_'):
    exports.extend(f'        dd {n}-base,name_{prefix}{n}-base' for n in names)
for prefix in ('','_'):
    exports.extend(f"name_{prefix}{n} db '{prefix}{n}',0" for n in names)
exports.append('code_start:')
(here/'exports.inc').write_text('\n'.join(exports)+'\n')
imports=["        db 'K64APP01'",'        dd PROCESS_IMAGE_IMPORT_HEADER,entry-APP_BASE',
         '        dq PROCESS_IMAGE_IMPORTS or PROCESS_IMAGE_LONG_ARGUMENTS',
         f'        dd 1,{len(names)},import_end-APP_BASE,0',
         '        dd path_lib-APP_BASE']
imports.extend(f'        dd slot_{n}-APP_BASE,0,name_{n}-APP_BASE' for n in names)
imports.append("path_lib db '/LIB/UFMOD.K64',0")
imports.extend(f"name_{n} db '{n}',0" for n in names)
imports.extend(['import_end:','assert $-APP_BASE<=4096','align 8'])
imports.extend(f'slot_{n} dq 0' for n in names)
imports.extend(f'{n}: jmp qword [slot_{n}]' for n in names)
(here/'imports.inc').write_text('\n'.join(imports)+'\n')

for name,base in [('library','image_end'),('examples','example_bss')]:
    with tempfile.TemporaryDirectory() as tmp:
        src=Path(shutil.copy(here/(name+'.c'),tmp))
        header=(audio/'libxm/xm.h.in').read_text().replace('@XM_SAMPLE_TYPE@','int16_t')
        (src.parent/'xm.h').write_text(header)
        asm=compile_c(src,sys.argv[1] if len(sys.argv)>1 else 'clang',
                      extra_flags=('-std=c23','-fno-math-errno','-I',tmp,'-I',str(here),
                                   '-I',str(audio),'-I',str(audio/'freestanding')))
        if re.search(r'\.quad\s+[.a-zA-Z_]',asm):
            raise ValueError('absolute relocation')
        code=fasm_source(asm,'ufmod_'+name,base,read_only_tables=True)
        (here/(name+'.inc')).write_text(code.replace('end virtual',f'assert $-{base}<=16384\nend virtual'))
