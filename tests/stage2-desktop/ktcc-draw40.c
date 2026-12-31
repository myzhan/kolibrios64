/* The original fixed-register GCC ABI, with full-width string pointers. */
#include <sys/ksys.h>
static const char text[] = "A";
int main(void) {
    _ksys_create_window(100, 100, 180, 100, "Draw", 0x223344, 0x34);
    asm_inline("int $0x40" :: "a"(1), "b"(1), "c"(2), "d"(0xabcdef));
    asm_inline("int $0x40" :: "a"(13), "b"(10<<16|5), "c"(20<<16|3), "d"(0x77aabb));
    asm_inline("int $0x40" :: "a"(38), "b"(30<<16|40), "c"(30<<16|40), "d"(0x112233));
    asm_inline("int $0x40" :: "a"(4), "d"(text), "b"(50<<16|50), "S"(1), "c"(0xffffff) : "memory");
    for (;;) {
        unsigned event = _ksys_wait_event();
        if (event == KSYS_EVENT_BUTTON || (event == KSYS_EVENT_KEY && _ksys_get_key().code == 27)) break;
    }
    return 0;
}
