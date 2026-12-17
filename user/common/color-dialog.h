#ifndef K64_COLOR_DIALOG_H
#define K64_COLOR_DIALOG_H

/* Native ColorDialog handshake over an optional shared page and child result. */
enum { COLOR_DIALOG_ACCEPTED = 0x1000000, COLOR_DIALOG_HISTORY = 10 };
#define COLOR_DIALOG_KEY 0x434f4c5200000000UL
#define COLOR_DIALOG_EXEC "/SYS/COLRDIAL"

struct ColorDialogState {
    unsigned initial_rgb;
    unsigned count;
    unsigned recent[COLOR_DIALOG_HISTORY];
};

#endif
