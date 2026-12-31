#ifndef static_assert
#define static_assert _Static_assert
#endif

/* C permits changing NDEBUG between inclusions. */
#undef assert
#ifdef NDEBUG
#define assert(x) ((void)0)
#else
void __assert_fail(const char *, const char *, int, const char *);
#define assert(x) ((void)((x) || (__assert_fail(#x, __FILE__, __LINE__, __func__), 0)))
#endif
