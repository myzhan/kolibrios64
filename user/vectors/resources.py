"""Extract the original five outlines and CP866 keyboard legend."""
from pathlib import Path

here = Path(__file__).resolve().parent
upstream = here.parents[2] / 'kolibrios/programs/develop/libraries/vector/example_logo.asm'
source = upstream.read_text(encoding='cp866')
data = source[source.index('arr1v:'):source.index('align 4\nstart:')]
# The old eye has a count of seven followed by an unused eighth point.
# Write the explicit terminator instead of relying on 778.0's low word.
data = data.replace('292.0,88.0, 778.0,51.0', '292.0,88.0')
legend = source[source.index('txtInfo1 db'):source.index('sc system_colors')]
output = '; From programs/develop/libraries/vector/example_logo.asm. See resources.py.\n'
for line in data.splitlines():
    output += line.partition(';')[0].rstrip() + '\n'
output += 'logo_end:\n'
for line in legend.splitlines():
    name, payload = line.split(' db ')
    raw = []
    for i, part in enumerate(payload.split("'")):
        if i % 2:
            raw.extend(part.encode('cp866'))
        else:
            raw.extend(int(n) for n in part.split(',') if n)
    output += name + ' db ' + ','.join(map(str, raw)) + '\n'
(here / 'logo.inc').write_text(output)
