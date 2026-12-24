# Millioneer (WHOWTBAM)

The native x86-64 port adapts Dron2004's programs/games/whowtbam/wwtbam.cpp.
The Russian question bank is copied from data/ru_RU/games/appdata.dat.
Launch Millioneer from Game Center or run whowtbam.

Press Enter to start or continue. Answer with A–D or 1–4. Each lifeline
works once per game. Press 7 for 50/50, 8 to phone a friend or 9 to poll
the audience. Backspace takes the current winnings. Esc exits.

Each CP866 record starts with 0x10 and difficulty 5, 6 or 7. The question
is followed by four answers prefixed with bytes 1 through 4, then 0x08
and the one-based correct answer. Byte 0x14 ends the bank. Each tier must
contain at least five questions.

Run `python3 -B user/whowtbam/generate.py` after editing quiz.cpp and
assemble whowtbam.asm with fasm2. Run `python3 -B user/whowtbam/check.py`
for the host tests and `python3 -B tests/stage2-desktop/check-stock-games.py`
after building for the QEMU checks.
