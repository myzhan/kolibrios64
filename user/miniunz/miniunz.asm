; Native command-line port of programs/fs/minizip/miniunz.c.
; Share the bounded ZIP/ZIP64 reader, name conversion, DEFLATE and staged
; extraction with Unz. Interactive options are private to this executable.
MINIUNZ = 1
include '../unz/unz.asm'
