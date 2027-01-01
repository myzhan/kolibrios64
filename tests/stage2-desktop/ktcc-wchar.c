/* The file itself is UTF-8. Test raw source, escaped scalars and exact bytes. */
#include <wchar.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>

#define CHECK(x) do { if (!(x)) { printf("wide failure %d\n",__LINE__); return 1; } } while (0)
static const wchar_t text[] = L"Aé中🚀";
static const char utf8[] = "A\xc3\xa9\xe4\xb8\xad\xf0\x9f\x9a\x80";

static int strings(void) {
    wchar_t a[32], b[32], *save, *copy;
    CHECK(sizeof(void *)==8 && sizeof(wchar_t)==4 && sizeof(text)==20);
    CHECK(L'中'==0x4e2d && L'🚀'==0x1f680 && L'\U0001f680'==L'🚀');
    CHECK(!strcmp("A\u00e9\u4e2d\U0001f680",utf8));
    CHECK(!strcmp("\u4e2dAF","中AF") && !wcscmp(L"\u4e2dAF", L"中AF"));
    CHECK(wcslen(text)==4 && wcsnlen(text,2)==2 && wcsnlen(text,0)==0);
    CHECK(!wcscmp(text,L"A\u00e9\u4e2d\U0001f680") && !wcsncmp(text,L"Aé",2));
    CHECK(wcscmp(L"中",L"🚀")<0 && wcsncmp(L"🚀",L"中",1)>0);
    CHECK(wcscpy(a,text)==a && wcsncpy(b,text,6)==b && !b[5]);
    CHECK(wcscat(a,L"中")==a && wcsncat(a,L"AB",1)==a && !wcscmp(a,L"Aé中🚀中A"));
    CHECK(wcschr(a,L'中')==a+2 && wcsrchr(a,L'中')==a+4 && !wcsrchr(a,L'x'));
    CHECK(wcspbrk(a,L"X🚀")==a+3 && wcsstr(a,L"中🚀")==a+2);
    CHECK(wcsspn(a,L"Aé中")==3 && wcscspn(a,L"🚀")==3);
    CHECK(!wcscmp(wcstok(a,L"中",&save),L"Aé"));
    CHECK(!wcscmp(wcstok(NULL,L"中",&save),L"🚀"));
    CHECK(!wcscmp(wcstok(NULL,L"中",&save),L"A") && !wcstok(NULL,L"中",&save));
    CHECK(wcslcpy(a,text,3)==4 && !wcscmp(a,L"Aé"));
    CHECK(wcslcat(a,text,5)==6 && !wcscmp(a,L"AéAé"));
    CHECK(wcsxfrm(b,text,32)==4 && !wcscoll(b,text));
    CHECK(wmemset(a,L'中',10)==a && a[9]==L'中');
    CHECK(wmemcpy(a,text,5)==a && wmemmove(a+1,a,5)==a+1 && !wmemcmp(a+1,text,5));
    CHECK(wmemchr(a+1,0,5)==a+5);
    copy=wcsdup(text);
    CHECK(copy && copy!=text && !wcscmp(copy,text));
    free(copy);
    return 0;
}

static int convert(void) {
    mbstate_t state={0}, other={0};
    const char *src=utf8;
    const wchar_t *wide=text;
    char out[32];
    wchar_t dst[8], w;
    int i;
    CHECK(MB_CUR_MAX==4 && MB_LEN_MAX>=4 && mbsinit(NULL));
    CHECK(btowc('a')=='a' && btowc(0xc3)==WEOF && wctob(L'中')==EOF && wctob('z')=='z');
    CHECK(mblen(utf8+3,3)==3 && mbtowc(&w,utf8+1,2)==2 && w==L'é');
    CHECK(wctomb(out,L'中')==3 && !memcmp(out,utf8+3,3));
    CHECK(mbstowcs(NULL,utf8,0)==4 && mbstowcs(dst,utf8,8)==4 && !wcscmp(dst,text));
    memset(out,'!',sizeof out);
    CHECK(wcstombs(NULL,text,0)==10 && wcstombs(out,text,9)==6 && out[6]=='!');
    CHECK(wcstombs(out,text,11)==10 && !strcmp(out,utf8));
    CHECK(mbrtowc(&w,utf8+6,0,&state)==(size_t)-2 && mbsinit(&state));
    for(i=6;i<9;++i) CHECK(mbrtowc(&w,utf8+i,1,&state)==(size_t)-2 && !mbsinit(&state));
    CHECK(mbrlen(utf8+1,1,&other)==(size_t)-2 && !mbsinit(&other));
    CHECK(mbrtowc(&w,utf8+9,1,&state)==1 && w==L'🚀' && mbsinit(&state));
    CHECK(mbrlen(utf8+2,1,&other)==1 && mbsinit(&other));
    CHECK(mbrtowc(&w,"",1,NULL)==0 && !w && mbrlen(NULL,0,NULL)==0);
    CHECK(wcrtomb(NULL,L'x',&state)==1 && wcrtomb(out,L'🚀',&state)==4 && !memcmp(out,utf8+6,4));
    CHECK(mbsrtowcs(NULL,&src,0,&state)==4 && src==utf8);
    CHECK(mbsnrtowcs(dst,&src,5,8,&state)==2 && src==utf8+5 && !mbsinit(&state));
    CHECK(mbsrtowcs(dst+2,&src,6,&state)==2 && !src && !wcscmp(dst,text));
    CHECK(wcsrtombs(NULL,&wide,0,&state)==10 && wide==text);
    memset(out,'!',sizeof out);
    CHECK(wcsnrtombs(out,&wide,4,8,&state)==6 && wide==text+3 && out[6]=='!');
    CHECK(wcsrtombs(out+6,&wide,5,&state)==4 && !wide && !strcmp(out,utf8));
    CHECK(sprintf(out,"%ls",text)==10 && !strcmp(out,utf8));
    return 0;
}

static int errors(void) {
    const char *bad[]={"\xc0","\x80","\xe0\x80\x80","\xed\xa0\x80","\xf4\x90\x80\x80","\xf5"};
    wchar_t w;
    char out[4];
    int i;
    mbstate_t state={0};
    for(i=0;i<6;++i) {
        errno=0;
        CHECK(mbrtowc(&w,bad[i],strlen(bad[i]),&state)==(size_t)-1 && errno==EILSEQ && mbsinit(&state));
    }
    CHECK(mbrtowc(NULL,"\xe4",1,&state)==(size_t)-2);
    CHECK(mbrtowc(NULL,NULL,0,&state)==(size_t)-1 && mbsinit(&state));
    errno=0;
    CHECK(wcrtomb(out,0xd800,&state)==(size_t)-1 && errno==EILSEQ);
    CHECK(wcrtomb(out,0x110000,&state)==(size_t)-1 && wcrtomb(out,-1,&state)==(size_t)-1);
    CHECK(wcrtomb(out,0x10ffff,&state)==4 && mbrtowc(&w,out,4,&state)==4 && w==0x10ffff);
    return 0;
}

int main(void) {
    if (strings() || convert() || errors()) return 1;
    puts("wide UTF-8 OK");
    return 0;
}
