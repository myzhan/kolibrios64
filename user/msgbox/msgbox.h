// Native SysV port of develop/libraries/msgbox. Each writable record is
// [initial/result button, reserved, caption\0, message\0, button\0..., \0].
// The caption is UTF-8, body and buttons CP866. CR separates lines.
// The original stack argument is now the application thread entry. Pass
// record length / callback count explicitly to bound the native parser.
// Keep records, callback code and module live until the returned TID exits.
typedef unsigned char Byte;
typedef void (*Action)(void);
typedef void (*Entry)(void *);
typedef long (*Create)(Byte *,Entry,unsigned);
typedef int (*Reinit)(Byte *,unsigned);
typedef int (*SetFunctions)(const Action *,unsigned);
extern __attribute__((visibility("hidden"))) void inputbox_entry(void *);
enum { MB_MAX_BUT=8, MB_BUT_HEIGHT=20, CHAR_WIDTH=6, MB_TEXT_OFFSET=2 };
