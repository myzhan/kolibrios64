"""Generate KPM code and a reproducible inventory from the desktop manifest."""
import argparse
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import zlib
from xml.etree import ElementTree as ET

here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]/'tools'))
from native_fasm import compile_c,fasm_source


def catalog(manifest):
    collection=ET.Element('collection')
    aliases={}
    for path,image in sorted(manifest.items()):
        if path.startswith(('/SYS/','/KOLIBRIOS/')):
            aliases.setdefault(image,[]).append(path)
    # Prefer the launch command. Some classic builds are available only
    # under their original installation paths and have no /PROGRAMS alias.
    selected={}
    for path,image in sorted(manifest.items()):
        if image.startswith('build/user-') and image.endswith('.bin'):
            if path.startswith('/PROGRAMS/') and path.endswith('.BIN'):
                selected.setdefault(image,path)
    for image,paths in aliases.items():
        if image.startswith('build/user-') and image.endswith('.bin'):
            selected.setdefault(image,paths[0])
    for image,path in sorted(selected.items(),key=lambda pair:pair[1]):
        filename=path.rsplit('/',1)[1]
        locations=aliases.get(image,[])
        location=next((p for p in locations if p.startswith('/SYS/')),next(iter(locations),path))
        group=location.split('/')[2].lower() if location.count('/')>2 else 'system'
        name=filename[:-4] if path.startswith('/PROGRAMS/') else path[1:].replace('/','-')
        node=ET.SubElement(collection,'package',name=name.lower(),version='K64APP01',group=group)
        ET.SubElement(node,'description',title=location)
        payload=(here.parents[1]/image).read_bytes()
        if not payload.startswith(b'K64APP01'):
            raise ValueError(f'{image} is not a native K64 application')
        ET.SubElement(node,'release',file=filename,path=path,
                      size=str(len(payload)),crc32=f'{zlib.crc32(payload):08x}')
    ET.indent(collection)
    return ET.tostring(collection,encoding='utf-8',xml_declaration=True)+b'\n'


UPSTREAM=('collection.cpp','package.h','list.h','kpm.c','utils.c','getopt.h')


def fragment(source, start, stop):
    text=(here/'upstream'/source).read_text()
    begin=text.index(start)
    return text[begin:text.index(stop,begin)]


def prepare(work,source):
    # Keep imported files byte-exact. Adapt normalized copies in the private
    # build directory only. No HTTP or install functions enter the binary.
    for name in UPSTREAM:
        path=here/'upstream'/name
        if source and path.read_bytes()!=(source/'contrib/other/kpm'/name).read_bytes():
            raise ValueError(f'KPM snapshot differs from upstream: {name}')
        if name.endswith(('.cpp','.h')):
            (work/name).write_text(path.read_text())
    shutil.copy(here/'kpm.c',work)
    (work/'options.h').write_text(fragment('kpm.c','#define OPTION_STD_BASE','static void show_usage'))
    (work/'server.h').write_text(fragment('utils.c','int build_server_list(','void print_pkg_list('))
    subprocess.run(['patch','-s','-f','-F','0','-p0'],input=(here/'k64.patch').read_bytes(),
                   check=True,cwd=work)


def generate(clang,source):
    with tempfile.TemporaryDirectory() as tmp:
        work=Path(tmp)
        prepare(work,source)
        flags=('-I',str(here),'-Wall','-Werror','-Wno-unused-function')
        code=fasm_source(compile_c(work/'kpm.c',clang,extra_flags=flags),
                         'kpm','kpm_bss',read_only_tables=True)
        cpp=fasm_source(compile_c(work/'collection.cpp',clang,extra_flags=flags),
                        'kpm_cpp','kpm_cpp_bss',read_only_tables=True)
    return {
        'kpm.inc':code.replace('end virtual','kpm_cpp_bss = $\nend virtual'),
        'collection.inc':cpp.replace('end virtual','assert $-kpm_bss <= 262144\nend virtual'),
    }


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--catalog-only',type=Path,metavar='OUTPUT_PATH')
    parser.add_argument('compiler',nargs='?',default='clang')
    parser.add_argument('--clang')
    parser.add_argument('--check',action='store_true')
    parser.add_argument('--source',type=Path,help="compare imported files to a KolibriOS tree")
    args=parser.parse_args()
    if args.catalog_only:
        args.catalog_only.parent.mkdir(parents=True,exist_ok=True)
        args.catalog_only.write_bytes(catalog(json.loads((here.parent/'desktop-manifest.json').read_text())))
        sys.exit(0)
    for name,code in generate(args.clang or args.compiler,args.source).items():
        dest=here/name
        if args.check:
            if dest.read_bytes()!=code.encode():
                sys.exit(f'KPM regenerated output differs: {name}')
        else:
            dest.write_text(code)
