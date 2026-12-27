/* Exercise the KTCC seven-argument API and the native dialog worker. */
#include <assert.h>
#include <clayer/inputbox.h>
#include <sys/ksys.h>

static unsigned redraws;

static void repaint(void)
{
    _ksys_draw_bar(6, 6, 16, 8, 0xe2970f);
    ++redraws;
}

int main(void)
{
    char text[32], long_default[1001];
    memset(long_default, 'x', 1000);
    long_default[1000] = 0;
    assert(InputBox(NULL, "", "", "", 0, 1, NULL) == IBE_UNAVAILABLE);
    assert(InputBox(text, "", "", "", 0, 0, NULL) == IBE_RESULT_TOO_LONG);
    assert(InputBox(text, "", "", "", 0, 0x100000001UL, NULL) == IBE_RESULT_TOO_LONG);
    assert(InputBox(text, "", "", long_default, 0, sizeof(text), NULL) == IBE_RESULT_TOO_LONG);

    _ksys_start_draw();
    _ksys_create_window(100, 70, 315, 176, "KTCC parent", 0xffffff, 0x34);
    _ksys_end_draw();
    /* WINDOW_REQUEST_REDRAW queues an event for the caller's modal loop. */
    assert(k64_call(13, 99, 16, 0, 0) == 0);
    assert(InputBox(text, "Edit", "Enter text", "Replace me", IBF_PARENT_REL,
                    sizeof(text), repaint) == IBE_NO_ERROR);
    assert(redraws && strcmp(text, "axb") == 0);

    /* Cancel restores the initial value. Truncation may not split a UTF-8
       code point, even when the following byte is inside the destination. */
    memset(text, '!', sizeof(text));
    assert(InputBox(text, "Cancel", "Restore default", "a\xc3\xa9z", IBF_SCREEN_REL,
                    3, NULL) == IBE_RESULT_TOO_LONG);
    assert(!strcmp(text, "a") && text[2] == '!' && text[3] == '!');

    unsigned numeric = IBF_NUMBER | IBF_SCREEN_REL;
    uint64_t number = 0;
    assert(InputBox(&number, "Maximum", "Unsigned 64", "18446744073709551615",
                    numeric, sizeof(number), NULL) == IBE_NO_ERROR);
    assert(number == UINT64_MAX);
    number = 42;
    assert(InputBox(&number, "Overflow", "Too large", "18446744073709551616",
                    numeric, sizeof(number), NULL) == IBE_NUMBER_OVERFLOW);
    assert(number == 42);

    unsigned char bytes[] = { 0, 0xaa };
    assert(InputBox(bytes, "Byte", "Low byte", "257", numeric, 1, NULL) == IBE_RESULT_TOO_LONG);
    assert(bytes[0] == 1 && bytes[1] == 0xaa);
    _ksys_set_window_title("InputBox OK");
    while (_ksys_get_event() != KSYS_EVENT_BUTTON) {}
    return 0;
}
