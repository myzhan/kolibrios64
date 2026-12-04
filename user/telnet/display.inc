paint:
        call    paint_console_cells
        jmp     present_canvas

include '../common/ansi-console.inc'
include '../common/canvas.inc'
