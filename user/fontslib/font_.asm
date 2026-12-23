; Original fontslib/font_.asm by Alexey Teplov. See LICENSE.txt.
org 0
        db 'kf01'
        dd (8 shl 16)+16, font_8x16, -1
        db 'Kolibri standart font',0
        align 4
font_8x16:
        file 'font_8x16.fon'
assert $-font_8x16 = 4096
