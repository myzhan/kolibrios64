"""Translate WebView style modules for both the guest and host probes."""
from pathlib import Path
import re

from cmm64 import read_source, translate


def css_source(name):
    source = read_source(Path(__file__).with_name(name + '.cmm'))
    # The scanner and the color helpers have their own pointer annotations.
    # Keep their generated headers in place, outside the C-- binding resolver.
    parts = re.split(r'(?m)^(#include "(?:cmm_strings|(?:tag-scan|keywords|colors)-translated)\.h")$',
                     source)
    parts[::2] = [translate(chunk) for chunk in parts[::2]]
    return ('typedef unsigned char byte; typedef unsigned short word; '
            'typedef unsigned dword; typedef unsigned long addr, qword;\n'
            + ''.join(parts))
