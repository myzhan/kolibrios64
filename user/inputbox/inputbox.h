// Native interface for develop/libraries/InputBox. Strings are UTF-8.
// The eighth argument is the application-image stub in thread-entry.inc.
// Keep the library open and the entry address valid until InputBox returns.
enum { IBF_STRING=0, IBF_NUMBER=1, IBF_MOUSE_REL=0, IBF_SCREEN_REL=8, IBF_PARENT_REL=16 };
enum { IBE_NO_ERROR, IBE_NUMBER_OVERFLOW, IBE_RESULT_TOO_LONG, IBE_UNAVAILABLE };
typedef void (*RedrawProc)(void);
typedef void (*ThreadEntry)(void *);
typedef unsigned (*InputBoxProc)(void *,const char *,const char *,const char *,
                                 unsigned,unsigned,RedrawProc,ThreadEntry);
extern __attribute__((visibility("hidden"))) void inputbox_entry(void *);
