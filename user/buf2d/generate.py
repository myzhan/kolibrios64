"""Translate the original Buf2D export order and native C to fasm2."""
from pathlib import Path
import re
import shutil
import sys
import tempfile

here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]/'tools'))
from native_fasm import compile_c,fasm_source

names=[]
for header in ('buf2d.h','voxel.h'):
    names.extend(re.findall(r'\b(lib_init|buf2d_\w+)\(', (here/header).read_text()))
assert len(names)==len(set(names))==41 and names[-1]=='buf2d_vox_obj_draw_3g_shadows'
exports=['        dq LIBRARY_V2_MAGIC',
         f'        dd image_end-base,{len(names)},image_end-base,image_end-base+4096,0,code_start-base']
exports.extend(f'        dd {n}-base,name_{n}-base' for n in names)
exports.extend(f"name_{n} db '{n}',0" for n in names)
exports.append('code_start:')
(here/'exports.inc').write_text('\n'.join(exports)+'\n')
imports=["        db 'K64APP01'",'        dd PROCESS_IMAGE_IMPORT_HEADER,entry-APP_BASE',
         '        dq PROCESS_IMAGE_IMPORTS',
         f'        dd 3,{len(names)+2},import_end-APP_BASE,0',
         '        dd path_buf-APP_BASE,path_png-APP_BASE,path_jpg-APP_BASE']
links=[(n,0,n) for n in names]+[('png_decode',1,'START'),('jpg_decode',2,'START')]
imports.extend(f'        dd slot_{n}-APP_BASE,{module},name_{n}-APP_BASE' for n,module,_ in links)
imports.extend(["path_buf db '/LIB/BUF2D.K64',0","path_png db '/LIB/CNV_PNG.K64',0",
                "path_jpg db '/LIB/CNV_JPEG.K64',0"])
imports.extend(f"name_{n} db '{name}',0" for n,_,name in links)
imports.extend(['import_end:','assert $-APP_BASE<=4096','align 8'])
imports.extend(f'slot_{n} dq 0' for n,_,_ in links)
imports.extend(f'{n}: jmp qword [slot_{n}]' for n,_,_ in links)
(here/'imports.inc').write_text('\n'.join(imports)+'\n')

for name,base in [('library','image_end'),('examples','example_bss')]:
    with tempfile.TemporaryDirectory() as tmp:
        src=Path(shutil.copy(here/(name+'.c'),tmp))
        asm=compile_c(src,sys.argv[1] if len(sys.argv)>1 else 'clang',
                      extra_flags=('-I',str(here),'-I',str(here.parent/'ac97snd/freestanding'),
                                   '-Wall','-Werror'))
        if re.search(r'\.quad\s+[.a-zA-Z_]',asm):
            raise ValueError('absolute relocation')
        code=fasm_source(asm,'buf2d_'+name,base,read_only_tables=True)
        (here/(name+'.inc')).write_text(code.replace('end virtual',f'assert $-{base}<=4096\nend virtual'))
