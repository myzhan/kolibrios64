/* This port has no environment block. Supply the default search path
 * directly to loadlib so relative files work without a Unix prefix. */
char *getenv(const char *);
int system(const char *);
