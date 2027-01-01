/* Original newlib wide character API for K64 Unicode scalars. */
#ifndef K64_WCTYPE_H
#define K64_WCTYPE_H
#include <wchar.h>

#ifndef _WCTYPE_T
#define _WCTYPE_T
typedef int wctype_t;
#endif

#ifndef _WCTRANS_T
#define _WCTRANS_T
typedef int wctrans_t;
#endif

int	iswalpha(wint_t);
int	iswalnum(wint_t);
int	iswblank(wint_t);
int	iswcntrl(wint_t);
int	iswctype(wint_t, wctype_t);
int	iswdigit(wint_t);
int	iswgraph(wint_t);
int	iswlower(wint_t);
int	iswprint(wint_t);
int	iswpunct(wint_t);
int	iswspace(wint_t);
int	iswupper(wint_t);
int	iswxdigit(wint_t);
wint_t	towctrans(wint_t, wctrans_t);
wint_t	towupper(wint_t);
wint_t	towlower(wint_t);
wctrans_t wctrans(const char *);
wctype_t wctype(const char *);

#endif
