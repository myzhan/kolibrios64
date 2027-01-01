; The original MiniUnz C dispatch and its K64 adapter are in driver.inc.
; Share the bounded ZIP/ZIP64 reader, name conversion, DEFLATE and staged
; extraction with Unz. Interactive options are private to this executable.
MINIUNZ = 1
include '../unz/unz.asm'
