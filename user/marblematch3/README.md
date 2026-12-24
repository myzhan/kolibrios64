# Marble Match 3

Native x86-64 C-- core for the original Marble Match 3 game. It keeps an 8×8
colored-gem board, arrow-key swaps, horizontal and vertical triple matching,
refill, score tracking, and `R` to restart. Esc or the close button exits.

The board is drawn with rectangle primitives while the 32-bit image library is
being replaced. The source remains outside the image manifest until fasm2 is
available for a clean assembly.
