/* Adapt newlib's ANSI wrappers and reentrancy hooks to the K64 CRT.
   When the caller omits mbstate_t, each API family owns a separate state.
   As with errno these defaults are process-wide. */
#define _DEFUN(name, args, params) name(params)
#define _AND ,
#define _CONST const
#define __restrict
#define _MB_CAPABLE 1
#define PREFER_SIZE_OVER_SPEED 1
#define EOF (-1)
#define MB_LEN_MAX 4
#define __locale_charset() "UTF-8"
#define __mbtowc __utf8_mbtowc
#define __wctomb __utf8_wctomb
#define _malloc_r(p,n) malloc(n)
#define _REENT_CHECK_MISC(p) ((void)0)
#define _REENT (&k64_wide)
#define _REENT_MBRLEN_STATE(p) ((p)->mbrlen)
#define _REENT_MBRTOWC_STATE(p) ((p)->mbrtowc)
#define _REENT_WCRTOMB_STATE(p) ((p)->wcrtomb)
#define _REENT_MBSRTOWCS_STATE(p) ((p)->mbsrtowcs)
#define _REENT_WCSRTOMBS_STATE(p) ((p)->wcsrtombs)
#define _REENT_MBLEN_STATE(p) ((p)->mblen)
#define _REENT_MBTOWC_STATE(p) ((p)->mbtowc)
#define _REENT_WCTOMB_STATE(p) ((p)->wctomb)
static struct _reent {
    mbstate_t mbrlen, mbrtowc, wcrtomb, mbsrtowcs, wcsrtombs;
    mbstate_t mblen, mbtowc, wctomb;
} k64_wide;
void *malloc(size_t);
void *memcpy(void *,const void *,size_t);
void *memmove(void *,const void *,size_t);
void *memset(void *,int,size_t);
