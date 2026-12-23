# ATTACK native console game

This is a native x86-64 K64 console adaptation of `programs/games/attack`.
Press `A` to attack, `S` to spend one of three shields, and `Q` to quit.
Unknown keys show help. The loop retains the original attack and shield state
transitions while replacing the old 32-bit window and bitmap ABI with the K64
console client ABI.

Build output is `build/user-attack/attack.bin`, installed at `/PROGRAMS/ATTACK.BIN`
and `/SYS/ATTACK`.
