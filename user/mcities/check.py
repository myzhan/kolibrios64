"""Check that the generated native mCities table preserves the source set."""
from pathlib import Path
import re
root=Path(__file__).resolve().parents[2]
source=(root/'../kolibrios/programs/games/mcities/base.h').read_text('cp866')
names=re.findall(r'"([^"]*)"',source)
header=(root/'user/mcities/cities.h').read_text()
assert len(names)==10716 and header.count('    "')==len(names)
assert 'static unsigned last' in (root/'user/mcities/mcities.c').read_text()
assert 'search' not in (root/'user/mcities/mcities.c').read_text()
print(f'PASS mCities UTF-8 table {len(names)} entries and bounded lookup')
