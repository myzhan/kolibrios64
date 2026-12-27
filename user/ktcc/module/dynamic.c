/* Build counter.c as /counter.k64 first. This client resolves its function
   and writable counter at runtime without linking against counter.def. */
#include <tcclib.h>

typedef unsigned long (*AddText)(const char *);

static int count_text(void *module)
{
    AddText add = dlsym(module, "add_text");
    unsigned long *total = dlsym(module, "count");
    if (!add || !total) {
        puts(dlerror());
        return 1;
    }

    if (*total || add("Hello") != 5) return 2;
    void *again = dlopen("/./COUNTER.K64", RTLD_NOW);
    if (!again) {
        puts(dlerror());
        return 3;
    }
    int shared = dlsym(again, "count") == total;
    if (dlclose(again) || !shared) return 4;
    if (add("\xe4\xb8\x96\xe7\x95\x8c") != 7 || *total != 7) return 5;
    return 0;
}

int main(void)
{
    /* The second load starts with fresh BSS after the last close. */
    for (int pass = 0; pass < 2; ++pass) {
        void *module = dlopen("/counter.k64", RTLD_NOW);
        if (!module) {
            puts(dlerror());
            return 6;
        }
        int result = count_text(module);
        if (dlclose(module)) return 7;
        if (result) return result;
    }
    puts("Dynamic counter reloaded OK");
    return 0;
}
