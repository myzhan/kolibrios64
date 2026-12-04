#!/usr/bin/env python3
"""Extract CEdit's toolbar from the upstream Icons18 sheet and bundle DocPack texts."""
import argparse
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--upstream',type=Path,default=ROOT.parent/'kolibrios')
    source = parser.parse_args().upstream
    img = Image.open(source/'data/common/icons18.png').convert('RGB')
    assert img.width == 18
    colors = bytearray()
    for n in (2,0,5,49,37,36,54,53):
        colors.extend(img.crop((0,n*18,18,(n+1)*18)).tobytes('raw','BGR'))
    (ROOT/'user/cedit/toolbar.bgr').write_bytes(colors)
    docs = source/'data/en_US/docs'
    kernel = source/'kernel/trunk/docs'
    for original,name in [(docs/'Copying.txt','copying.txt'),(docs/'Hot_Keys.txt','hot_keys.txt'),
                          (docs/'KFAR_Keys.txt','kfar_keys.txt'),(docs/'Credits.txt','credits.txt'),
                          (docs/'Mtdbg.txt','mtdbg.txt'),(docs/'INI.txt','ini.txt'),
                          (docs/'OpenDial.txt','opendial.txt'),(kernel/'sysfuncs.txt','sysfuncs.txt'),
                          (kernel/'stack.txt','stack.txt')]:
        (ROOT/'user/docpack'/name).write_bytes(original.read_bytes())


if __name__ == '__main__':
    main()
