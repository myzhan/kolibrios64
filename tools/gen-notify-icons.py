#!/usr/bin/env python3
"""Convert the eleven stock Notify 3 icons to packed BGRX on the notification background."""
from pathlib import Path
from PIL import Image

root=Path(__file__).resolve().parents[1]
with Image.open(root.parent/'kolibrios/data/common/notify3.png') as source:
    assert source.size==(24,11*24)
    icons=source.convert('RGBA')
    field=Image.new('RGBA',source.size,(34,34,34,255))
    field.alpha_composite(icons)
    (root/'kernel/desktop/assets/notify-icons.bgrx').write_bytes(field.convert('RGB').tobytes('raw','BGRX'))
