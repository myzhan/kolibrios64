# Arcanoid

Self-contained x86-64 C-- port of the original Arkanoid game loop. It keeps
the paddle, ball, brick, score, life, and level-reset rules without depending
on the 32-bit graphics library. The current source uses rectangle primitives
for the board and is kept as a source-only port until the native assembler is
available for rebuilding the binary.

Use the arrow keys to move, Space to launch, and Esc or the close button to
exit. Regenerate `core.inc` with `tools/cmm64.py` before assembly.
