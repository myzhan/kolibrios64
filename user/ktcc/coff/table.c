/* Each native export consists of two 64-bit pointers. */
typedef unsigned long (*Function)(unsigned long);
extern unsigned long wide_add(unsigned long);
struct Export { const char *name; Function address; };
const struct Export EXPORTS[] = {{"wide_add", wide_add}, {0, 0}};
