# ELIZA

Run `/SYS/ELIZA` for a conversation in Terminal. Press Enter to send a line,
Backspace to edit, and Escape or type `bye` to leave. A sentence passed as
a command argument gets one reply. Interactive input accepts 511 ASCII bytes.

The native x86-64 port uses the original keyword order, 29 reply groups and
ten reply pages from `programs/games/eliza/eliza.asm`. It preserves substring
matching, including the original first-match precedence of YOU over the
duplicate YOU entry, and advances the page only after a fixed reply.
The native terminal replaces the original color and cursor routines and
opens straight into the conversation.

Run `python3 -B user/eliza/generate.py` from the repository root to rebuild
the checked-in rules and assembly with the adjacent KolibriOS checkout.
Run `python3 user/eliza/check.py` for the host conversation tests.

Run `python3 -B tests/stage2-desktop/check-eliza.py` after building the
desktop. The QEMU test launches ELIZA from Run, checks the rendered terminal
responses, edits a line with Backspace and checks the exit status after
`bye`. It then launches `eliza hello` and checks the single reply and exit.
