; driver.inc contains the original MiniUnz dispatch and central reader
; with the K64 C adapter. Reuse Unz's name decoder and member extraction.
MINIUNZ = 1
include '../unz/unz.asm'
