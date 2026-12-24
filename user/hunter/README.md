# Hunter

K64 port of Trans's Hunter 1.2. Click Start, aim with the mouse and fire
with the left button. Space pauses or resumes. Esc closes the window.
Five misses cost a life. Clear both layers of targets to start another wave.

The 320×200 scene uses the original BGR sprites, doubled to 640×400.
`python3 -B user/hunter/generate.py --import` reads the original sprite
tables in the sibling KolibriOS checkout. Omit `--import` for code changes.
Run `python3 -B user/hunter/check.py` for the game logic and
`python3 -B tests/stage2-desktop/check-hunter.py` for desktop interaction.
