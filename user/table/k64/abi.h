#pragma once

// SysV entry points provided by table.asm and native-calls.inc.
extern "C" {
    long native_call(long syscall, long operation, long a, long b, long c);
    unsigned char *glyphs();
    int key_event();
    int click_event();
    unsigned long table_pointer();
    int table_modifiers();
    unsigned long clock_ticks();
    void present(int width, int height);
    double table_math(unsigned operation, double value);

    void table_main(const char *argument);
    extern unsigned int frame[];
    void *memset(void *dst, int value, unsigned long size);
    void *memcpy(void *dst, const void *src, unsigned long size);
}
