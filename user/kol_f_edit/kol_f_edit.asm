; python3 -B tools/cmm64.py user/kol_f_edit/kol_f_edit.cmm --emit asm -o user/kol_f_edit/core.inc
include '../common/cmm64.inc'
include 'core.inc'
icons: file 'icon.bmp'
assert $ - icons = 54 + 16*560*3
