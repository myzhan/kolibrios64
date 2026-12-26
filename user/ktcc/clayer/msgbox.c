#include <clayer/msgbox.h>

int main(void)
{
    msgbox *msg1 = kolibri_new_msgbox("Title", "Text in window", 0, "Ok", NULL);
    if (!msg1) return 1;
    if (kolibri_start_msgbox(msg1, NULL) < 0) {
        free(msg1);
        return 2;
    }
    if (kolibri_wait_msgbox(msg1) < 0) return 3;
    free(msg1);
    return 0;
}
