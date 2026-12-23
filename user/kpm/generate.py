"""Generate KPM code and a reproducible inventory from the desktop manifest."""
import argparse
import json
from pathlib import Path
import shutil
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


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--catalog-only',type=Path,metavar='OUTPUT_PATH')
    parser.add_argument('clang',nargs='?',default='clang')
    args=parser.parse_args()
    if args.catalog_only:
        args.catalog_only.parent.mkdir(parents=True,exist_ok=True)
        args.catalog_only.write_bytes(catalog(json.loads((here.parent/'desktop-manifest.json').read_text())))
        sys.exit(0)
    with tempfile.TemporaryDirectory() as tmp:
        src=Path(shutil.copy(here/'kpm.c',tmp))
        assembly=compile_c(src,args.clang,
                           extra_flags=('-I',str(here),'-Wall','-Wno-unused-function'))
        code=fasm_source(assembly,'kpm','kpm_bss',read_only_tables=True)
        (here/'kpm.inc').write_text(code.replace('end virtual','assert $-kpm_bss <= 262144\nend virtual'))
