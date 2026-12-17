// Native SysV AMD64 /LIB/CHARSET.K64, Alexander Bogomaz's charset.h.
// For all three functions, supply strlen(input)+1 output bytes. Input
// and output may be the same pointer. Conversion stops at the first NUL.
int version(void);
void dos2win(const char *input,char *output); // CP866 -> CP1251
void win2dos(const char *input,char *output); // CP1251 -> CP866
void koi2dos(const char *input,char *output); // KOI8-R -> CP866
