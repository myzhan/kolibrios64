; The low style byte selects the face. While a line is open the next
; byte holds vertical alignment. After placement bit 0 marks search hits
; and bits 1..6 hold the pixel offset from the logical line origin. Bit 7
; marks lowered glyphs so their hit area cannot spill into the next line.
STYLE_SUPER = 1 shl 9
STYLE_SUB = 1 shl 10
STYLE_VERTICAL = STYLE_SUPER or STYLE_SUB
; Only needed while a line is open. Retain the text for search and copy.
STYLE_INDENT_HIDDEN = 1 shl 11
