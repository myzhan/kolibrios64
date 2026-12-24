# KFar 0.65

The native client ports the panel colors, function keys, sort selection and mask matching from [programs/fs/kfar/kfar.asm](../../../kolibrios/programs/fs/kfar/kfar.asm). The [original key list](../docpack/kfar_keys.txt) also describes features still missing here.

Run `python3 -B user/kfar/generate.py` from the repository root after changes to the client or the shared [KFM](../kfm/kfm.c) file engine. The generator combines KFM's static directory reader, volume picker, file jobs and event loop with the KFar front end. It checks the source fragments used to add disk order and change panel geometry. The build assembles the resulting `core.inc` with `kfar.asm`.

Run `python3 -B tests/stage2-desktop/check-kfar.py` for the host fixture.

- Left Ctrl+1 and Left Ctrl+2 show three or two columns of names. Left Ctrl+3 shows size, date and time. Left Ctrl+4 shows names and sizes. Alt+F9 maximizes or restores the window.
- Shift+F5 copies the cursor item under a new name in the same directory. Existing destinations are preserved. F5 continues to use the other panel.
- Tab switches panels. Alt+F1 and Alt+F2 choose volumes. Ctrl+F3 through Ctrl+F9 select name, extension, modification time, size, disk order, creation time or access date. Creation time uses the FAT fractional field to break ties. Missing timestamps sort as zero. Repeat a key to reverse the order.
- Insert marks one item. Keypad + and - accept masks such as `*.asm,*.inc|test[0-9].asm`. Keypad * inverts selection.
- F3 opens the paged viewer. F2 toggles wrapping and F4 switches between text and hex. Long text rows are split after about 4096 bytes even with wrapping disabled.
- In the panels F4 opens the built-in text editor. F5 copies, F6 moves, F7 creates a directory, F8 deletes and F10 exits.

## Settings and file actions

KFar uses the native LibINI library and [KFAR.INI](KFAR.INI) in /SETTINGS. Both panels default to two columns sorted by name. On exit, KFar saves the view and sort keys that changed during this session. Updates are separate writes. A read-only disk or a change in media generation can prevent persistence.

Right Ctrl+0 through Right Ctrl+9 open the absolute paths named Shortcut0 through Shortcut9 in [FolderShortcuts]. The original /rd/1 prefix selects the boot volume.

Enter tries the program in [Associations] before the system's file associations. For example, `gif=/PROGRAMS/KIV.BIN; MenuKiv,MenuAnimage` opens KIV and lists two commands from [Menu]. Press Menu or Shift+F10 to choose one with the arrows and Enter, its marked letter, or a click. The dialog accepts up to 64 entries of 1023 bytes each. Built-in ZIP browsing takes priority.

## Screens

Press F12 on the panels, in a viewer or editor, or in a stopped search. Select a screen with the arrows and Enter, click it or use 0–9 and A–Z. Screen 0 contains the panels. Ctrl+Tab and Ctrl+Shift+Tab cycle in either direction. Finish a modal prompt or stop an active search before switching.

An asterisk marks a modified editor. F10 on the panels and the title bar close button ask about each unsaved buffer. Esc cancels closing. A suspended editor retains its contents and the original bytes used for save checks even after a volume change. Inactive screens share the panel name heap. When space runs out, KFar keeps the active screen open.

## Find files

Alt+F7 searches the active directory and its descendants. Enter one or more masks, then press Tab for an optional text filter. F2 toggles case sensitivity, F3 toggles whole words and F8 cycles through automatic detection, CP866, CP1251 and KOI8-R. Auto reads UTF-8 and UTF-16 with a byte order mark.

Enter starts the search. In the results, Enter selects a file in its directory and F3 previews it. Esc stops an active search or closes a completed list. Preview stops the scan and returns to the list when closed. F7 starts a new query. The list shows “partial” when the 1 MiB workspace fills, a path exceeds the limit or an entry cannot be read.

## Editor

The [original editor](../../../kolibrios/programs/fs/kfar/editor.inc) supplies the keyboard model and save/exit behavior. The native port splits the private 1 MiB file-transfer workspace between a 512 KiB gap buffer and the original bytes. F3 can view larger files and files containing NUL bytes.

- Use arrows, Home, End, Page Up and Page Down to navigate. Insert toggles overwrite mode. Backspace and Delete treat each UTF-8 character or CRLF pair as one unit. Enter and paste use EOLStyle in [Editor]. The supplied configuration uses Unix (LF). DOS selects CRLF and Mac selects CR. Without a recognized setting, KFar uses the first line ending in the file or CRLF for a single line.
- Shift extends a selection with the navigation keys or a click. Ctrl+Left and Ctrl+Right move by word. Ctrl+A selects all. Ctrl+C, Ctrl+X and Ctrl+V copy, cut and paste. Ctrl+Insert, Shift+Delete and Shift+Insert are aliases.
- F7 finds the next literal match. F2 and F3 toggle case sensitivity and whole words. Shift+F7 repeats the search.
- F2 saves, Shift+F10 saves and closes, and Shift+F2 saves to a new path without replacing an existing file. Esc and F10 ask whether to save modified text. Press Y to save, N to discard or Esc to continue editing.

Before replacing the original, the editor compares its current bytes with the saved snapshot. This check is separate from the write, so another writer can still race it. The kernel also checks the media generation at write time. A failed save leaves the buffer open. After hotplug or an external change use Shift+F2 to keep a separate copy.

## ZIP browser

Select a ZIP and press Enter to browse it in the active panel. The opposite panel is the extraction destination. Enter opens a folder, Backspace returns to the parent with the folder highlighted, and Esc closes the archive. Insert marks one row, Ctrl+A marks all rows in the current folder and keypad * inverts marks. Keypad + and - apply the regular panel masks to names in this folder, including implicit subdirectories. F5 shows the extraction destination. Confirm with Enter. Folder selection includes all descendants, with paths preserved from the archive root.

This ports the ZIP browsing and extraction workflow from [KFar_Arc](../../../kolibrios/programs/fs/kfar/kfar_arc/kfar_arc.asm) using [Unz](../unz/unz.asm) for stored and DEFLATE members. The limits are 2048 entries and 32-bit archive offsets and sizes, including ZIP64 records. Extraction keeps existing files and verifies each new file's size and CRC before publishing it. Esc stops between members. Completed files and created directories stay on disk. Closing the ZIP refreshes the destination panel.

Run `python3 -B tests/stage2-desktop/check-kfar-zip.py <assembler>` with the same fasm2 include path as the application build. This probe runs the native ZIP code on an x86-64 host or under Rosetta and substitutes a file-service fixture for the kernel.

F5 prompts once for traditional ZipCrypto entries. KFar checks all selected encrypted headers before writing, then checks each file’s CRC and attempts to restore its modification time. A header match alone cannot verify a password.

AES-encrypted ZIPs, ZIP editing and 7z remain unported.
