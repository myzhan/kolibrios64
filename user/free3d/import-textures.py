"""Rebuild the indexed Free3D 0.6 atlas from the upstream PNG using Pillow."""
from pathlib import Path
import sys
from PIL import Image

here = Path(__file__).resolve().parent
source = (Path(sys.argv[1]) if len(sys.argv) > 1 else
          here.parents[2] / 'kolibrios/programs/demos/free3d/texture_24b.png')
with Image.open(source) as im:
    assert im.size == (128, 8 * 128) and im.mode == 'P'
    colors = im.getpalette()
    assert len(colors) == 768
    palette = b''.join(bytes(colors[i:i+3][::-1]) + b'\0' for i in range(0, 768, 3))
    (here / 'textures.idx').write_bytes(palette + im.tobytes())
