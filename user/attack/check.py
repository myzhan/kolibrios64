from pathlib import Path
s=Path(__file__).with_name('attack.asm').read_text()
assert "include '../cmd/client.inc'" in s
assert all(x in s for x in ('.attack:', '.shield:', '.done:'))
assert '[A]ttack [S]hield [Q]uit' in s
print('attack native state-loop contract: OK')
