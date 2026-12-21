CHIP-8 for KolibriOS64
Based on the KolibriOS emulator by rgimad (2021), GNU GPL v2.

Open a .CH8 file in Files or enter one of these commands in Run.

  chip8 /roms/ibm.ch8
  chip8 /roms/tetris1.ch8

Launching CHIP8 without an argument shows the IBM logo. Press Enter
to start the second bundled ROM. Press Esc to close the emulator.

Keys 0-9 and A-F control the CHIP-8 keypad. The arrow keys also map
to 4 (Up), 5 (Left), 6 (Right) and 7 (Down).

The emulator loads 2 to 3584 bytes at address 0x200. It implements
the 64 by 32 display. Delay and sound timers run at 60 Hz.
The sound timer requests a 440 Hz tone on the PC speaker when free.
