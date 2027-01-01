/* The file itself is UTF-8. Test raw source, escaped scalars and exact bytes. */
#include <wctype.h>
#include <wchar.h>
#include <inttypes.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include <locale.h>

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

static int classes(void) {
    const char *classes[]={"alpha","alnum","blank","cntrl","digit","graph",
        "lower","print","punct","space","upper","xdigit"};
    const wint_t samples[]={L'汉',L'Я',L'\t',L'\n',L'3',L'漢',L'ω',L'中',L'!',0x3000,L'Ё',L'd'};
    for (int i=0;i<12;++i) {
        wctype_t tag=wctype(classes[i]);
        CHECK(tag && iswctype(samples[i],tag) && !iswctype(WEOF,tag));
    }
    CHECK(iswalpha(0x20000) && iswalnum('1') && !iswalpha('3'));
    CHECK(iswspace(0x3000) && iswblank(0x3000) && !iswblank('\n'));
    CHECK(iswcntrl(0x7f) && iswdigit('9') && !iswdigit('a'));
    CHECK(iswgraph(L'中') && iswprint(L'中') && !iswprint(0x7f));
    CHECK(iswpunct('!') && iswxdigit('F') && !iswxdigit('G'));
    CHECK(iswlower(L'я') && iswupper(L'Я') && !iswupper(L'中'));
    CHECK(towlower(L'É')==L'é' && towupper(L'ё')==L'Ё');
    CHECK(towlower(0x10400)==0x10428 && towupper(0x10428)==0x10400);
    CHECK(towupper(WEOF)==WEOF && towlower(WEOF)==WEOF);
    CHECK(towctrans(L'Ä', wctrans("tolower"))==L'ä');
    CHECK(towctrans(L'ω', wctrans("toupper"))==L'Ω');
    errno=0;
    CHECK(!wctype("invalid") && errno==EINVAL);
    errno=0;
    CHECK(!wctrans("invalid") && errno==EINVAL);
    errno=0;
    CHECK(towctrans('x',0)=='x' && errno==EINVAL && !iswctype('x',0));
    CHECK(!wcscasecmp(L"КНИГА中文",L"книга中文") && wcscasecmp(L"a",L"B")<0);
    CHECK(!wcsncasecmp(L"ΩX",L"ωY",1) && wcsncasecmp(L"ΩX",L"ωY",2)<0);
    CHECK(wcwidth(0)==0 && wcwidth('\t')==-1 && wcwidth('A')==1 && wcwidth(L'中')==2);
    CHECK(wcwidth(0x0301)==0 && wcwidth(0x20000)==2 && wcwidth(0x110000)==-1);
    CHECK(wcwidth(-1)==-1 && wcwidth(0xd800)==-1 && wcwidth(0x00a1)==1);
    CHECK(wcswidth(L"A中e\u0301",10)==4 && wcswidth(L"A中e\u0301",2)==3);
    CHECK(wcswidth(L"A\n",2)==-1 && !wcswidth(L"abc",0));
    return 0;
}

static int numbers(void) {
    wchar_t *end;
    const wchar_t *bad=L"　-x", *prefix=L"0x!", *invalid=L"99";
    errno=0;
    CHECK(wcstol(L"　-9223372036854775808中",&end,10)==LONG_MIN && *end==L'中' && !errno);
    CHECK(wcstoll(L"+0x100000001尾",&end,0)==4294967297LL && *end==L'尾');
    CHECK(wcstoul(L"01777777777777777777777Z",&end,0)==ULONG_MAX && *end=='Z');
    CHECK(wcstoull(L"18446744073709551615",&end,10)==ULLONG_MAX && !*end && !errno);
    CHECK(wcstoimax(L"-100000000",NULL,16)==-4294967296L);
    CHECK(wcstoumax(L"-1",NULL,10)==UINTMAX_MAX);
    CHECK(wcstoul(L"zZ中",&end,36)==1295 && *end==L'中');
    CHECK(wcstol(bad,&end,10)==0 && end==bad);
    CHECK(wcstoul(prefix,&end,0)==0 && end==prefix+1);
    CHECK(wcstoll(invalid,&end,1)==0 && end==invalid && errno==EINVAL);
    errno=0;
    CHECK(wcstoull(invalid,&end,37)==0 && end==invalid && errno==EINVAL);
    errno=0;
    CHECK(wcstol(L"9223372036854775808999!",&end,10)==LONG_MAX && *end=='!' && errno==ERANGE);
    errno=0;
    CHECK(wcstoll(L"-9223372036854775809",&end,10)==LLONG_MIN && errno==ERANGE);
    errno=0;
    CHECK(wcstoul(L"18446744073709551616?", &end,10)==ULONG_MAX && *end=='?' && errno==ERANGE);
    errno=0;
    CHECK(wcstoull(L"-18446744073709551616",&end,0)==ULLONG_MAX && errno==ERANGE);
    errno=0;
    CHECK(wcstod(L"　-1.25e2元",&end)==-125 && *end==L'元');
    CHECK(wcstof(L"+0x1.8p2K",&end)==6.0f && *end=='K');
    CHECK(wcstold(L"0x1.0000000000000002p0!",&end)>1.0L && *end=='!');
    CHECK(wcstod(bad,&end)==0 && end==bad && !errno);
    CHECK(wcstold(L"1e99999",NULL)>1e100L && errno==ERANGE);
    return 0;
}

static int streams(void) {
    wchar_t line[12], longline[344], bad[]={0xd800,0};
    char buf[2];
    FILE *f=fopen("/words","w+");
    CHECK(f && !setvbuf(f,buf,_IOFBF,sizeof(buf)) && !fwide(f,0));
    CHECK(fputws(text,f)>=0 && fwide(f,0)>0 && fwide(f,-1)>0 && ftell(f)==10);
    CHECK(putwc(0,f)==0 && fputwc(L'尾',f)==L'尾' && putwc(L'\n',f)==L'\n');
    CHECK(fputws(L"末",f)>=0 && !fflush(f) && ftell(f)==18);
    CHECK(fputc('!',f)==EOF && ferror(f) && errno==EINVAL);
    rewind(f);
    CHECK(fwide(f,0)>0 && !ferror(f) && fgetws(line,1,f)==line && !line[0] && !ftell(f));
    CHECK(fgetws(line,0,f)==NULL && errno==EINVAL && !ftell(f));
    CHECK(fgetws(line,4,f)==line && !wcscmp(line,L"Aé中") && ftell(f)==6);
    CHECK(getwc(f)==L'🚀' && ftell(f)==10 && ungetwc(L'🚀',f)==L'🚀' && ftell(f)==6);
    CHECK(ungetwc(L'Z',f)==WEOF && fgetwc(f)==L'🚀');
    CHECK(fgetws(line,12,f)==line && !wmemcmp(line,L"\0尾\n",4) && ftell(f)==15);
    CHECK(fgetws(line,12,f)==line && !wcscmp(line,L"末") && feof(f) && !ferror(f));
    CHECK(fgetws(line,12,f)==NULL && ungetwc(WEOF,f)==WEOF && feof(f));
    CHECK(ungetwc(L'字',f)==L'字' && !feof(f) && ungetwc('x',f)==WEOF && getwc(f)==L'字');
    CHECK(!fseek(f,0,SEEK_SET) && fwide(f,0)>0 && fgetc(f)==EOF && ferror(f));
    CHECK(freopen(NULL,"r",f)==f && fwide(f,0)==0);
    CHECK(fgetc(f)=='A' && fwide(f,1)<0 && getwc(f)==WEOF && ferror(f) && errno==EINVAL);
    CHECK(!fclose(f));

    f=fopen("/badutf","w+");
    CHECK(f && fwide(f,-42)<0 && fwrite("\xed\xa0\x80\xf0\x9f",1,5,f)==5);
    CHECK(freopen(NULL,"r",f)==f && !setvbuf(f,buf,_IOFBF,1));
    errno=0;
    CHECK(fgetwc(f)==WEOF && ferror(f) && errno==EILSEQ);
    clearerr(f);
    errno=0;
    CHECK(!fseek(f,3,SEEK_SET) && !fgetws(line,12,f) && ferror(f) && errno==EILSEQ);
    CHECK(!fclose(f));

    f=fopen("/longutf","w");
    CHECK(f && fputwc(0x110000,f)==WEOF && ferror(f) && errno==EILSEQ);
    clearerr(f);
    CHECK(fputws(bad,f)<0 && ferror(f) && errno==EILSEQ);
    clearerr(f);
    wmemset(longline,L'字',341);
    longline[341]=L'🚀'; longline[342]=0;
    CHECK(fputws(longline,f)>=0 && ftell(f)==1027 && !fclose(f));
    CHECK(freopen("/words","r",stdin)==stdin && getwchar()==L'A' && getwchar()==L'é');
    return 0;
}

static int format_to(wchar_t *buf,size_t n,const wchar_t *fmt,...) {
    va_list ap;
    va_start(ap,fmt);
    int rc=vswprintf(buf,n,fmt,ap);
    va_end(ap);
    return rc;
}

static int format_file(FILE *file,const wchar_t *fmt,...) {
    va_list ap;
    va_start(ap,fmt);
    int rc=file ? vfwprintf(file,fmt,ap) : vwprintf(fmt,ap);
    va_end(ap);
    return rc;
}

static int formatted(void) {
    wchar_t buf[300], invalid[]={0xd800,0};
    int n=-1, r;
    long l=-1;
    signed char tiny=-1;
    const wchar_t *expected=L"前[  é中][🚀尾  ]/字/!/%";
    r=swprintf(buf,300,L"前[%*.*s][%-4.2ls]/%lc/%c/%%%n",4,2,"é中🚀",L"🚀尾X",L'字','!',&n);
    CHECK(r==(int)wcslen(expected) && n==r && !wcscmp(buf,expected));
    expected=L"-9223372036854775808|0x100000001|4294967301|-2|0|0042|+07";
    r=format_to(buf,300,L"%lld|%#jx|%zu|%hhd|%#.0o|%04u|%+03d%ln",LLONG_MIN,
                (uintmax_t)0x100000001UL,(size_t)4294967301UL,254,0,42,7,&l);
    CHECK(r==(int)wcslen(expected) && l==r && !wcscmp(buf,expected));
    expected=L"中:0001.25/+2.0/-3/0x1.8p+0!42";
    r=swprintf(buf,300,L"中:%07.2f/%+.1Lf/%g/%.1a!%d%hhn",1.25,2.0L,-3.0,1.5,42,&tiny);
    CHECK(r==(int)wcslen(expected) && r==tiny && !wcscmp(buf,expected));
    CHECK(format_to(buf,300,L"%200.1f",1.5)==200 && !wcscmp(buf+197,L"1.5"));
    CHECK(format_to(buf,300,L"%.18Lf",1.0L+0x1p-60L)==20 && !wcscmp(buf,L"1.000000000000000001"));
    CHECK(format_to(buf,300,L"%p",(void *)0x100000001UL)==11 && !wcscmp(buf,L"0x100000001"));
    CHECK(swprintf(buf,4,L"A%lc字",0)==3 && !wmemcmp(buf,L"A\0字",4));
    CHECK(swprintf(buf,1,L"")==0 && !*buf);
    buf[3]=12345;
    errno=0;
    CHECK(swprintf(buf,3,L"%ls",L"尾🚀X")<0 && errno==EOVERFLOW);
    CHECK(!wcscmp(buf,L"尾🚀") && buf[3]==12345);
    CHECK(swprintf(NULL,0,L"")<0 && errno==EOVERFLOW);
    CHECK(swprintf(buf,3,L"%2147483648d",0)<0 && errno==EOVERFLOW);
    CHECK(swprintf(buf,3,L"%*d",INT_MIN,0)<0 && errno==EOVERFLOW);
    CHECK(swprintf(buf,3,L"%.1s","中\xff")==1 && buf[0]==L'中');
    errno=0;
    CHECK(swprintf(buf,3,L"%s","\xed\xa0\x80")<0 && errno==EILSEQ);
    errno=0;
    CHECK(swprintf(buf,3,L"%s","\xf0\x9f")<0 && errno==EILSEQ);
    CHECK(swprintf(buf,3,L"%ls",invalid)<0 && errno==EILSEQ);
    char large[501];
    memset(large,'z',500); large[500]=0;
    CHECK(swprintf(buf,300,L"%.250s",large)==250 && buf[249]=='z' && !buf[250]);
    FILE *f=fopen("/fmtutf","w+");
    CHECK(f && fwprintf(f,L"%s%lc%n","你好",L'🚀',&n)==3 && n==3 && ftell(f)==10 && fwide(f,0)>0);
    CHECK(format_file(f,L"%.1f%lc%ls%s\n",1.5,0,L"尾",large)==506 && ftell(f)==518);
    CHECK(fwprintf(f,L"%lc",0xd800)<0 && errno==EILSEQ && ferror(f));
    CHECK(freopen(NULL,"r",f)==f && fgetc(f)==0xe4);
    CHECK(fwprintf(f,L"x")<0 && ferror(f) && errno==EINVAL && !fclose(f));
    return 0;
}

static int read_string(const wchar_t *str,const wchar_t *fmt,...) {
    va_list ap;
    va_start(ap,fmt);
    int rc=vswscanf(str,fmt,ap);
    va_end(ap);
    return rc;
}

static int read_stream(FILE *file,const wchar_t *fmt,...) {
    va_list ap;
    va_start(ap,fmt);
    int rc=file ? vfwscanf(file,fmt,ap) : vwscanf(fmt,ap);
    va_end(ap);
    return rc;
}

static int scanned(void) {
    wchar_t word[16], last, large[2050], invalid[]={0xd800,0};
    char bytes[32], small;
    int n=-1, d;
    long off;
    short sh;
    long long ll;
    uintmax_t j;
    size_t z;
    void *p;
    CHECK(swscanf(L"　前中文🚀 42%",L" 前%2ls%lc %d%%%n",word,&last,&d,&n)==3);
    CHECK(!wcscmp(word,L"中文") && last==L'🚀' && d==42 && n==9);
    CHECK(read_string(L"中🚀!x",L"%2s%lc%ln",bytes,&last,&off)==2);
    CHECK(!strcmp(bytes,"中🚀") && last=='!' && off==3);
    memset(bytes,33,sizeof(bytes));
    CHECK(swscanf(L"🚀字",L"%c%lc%hhn",bytes,&last,&small)==2);
    CHECK(!memcmp(bytes,"🚀",4) && bytes[4]=='!' && last==L'字' && small==2);
    CHECK(swscanf(L"10子😀🚀",L"%*[0-9]%l[一-龥]%[😀-🙏]%lc%n",word,bytes,&last,&n)==3);
    CHECK(!wcscmp(word,L"子") && !strcmp(bytes,"😀") && last==L'🚀' && n==5);
    CHECK(swscanf(L"]-字:9",L"%l[]-]%[^:]%*c%hd",word,bytes,&sh)==3);
    CHECK(!wcscmp(word,L"]-") && !strcmp(bytes,"字") && sh==9);
    CHECK(swscanf(L"Z",L"%l[abc]",word)==0 && swscanf(L"中",L"文")==0);
    CHECK(swscanf(L"",L"%d",&d)==EOF && swscanf(L"1",L"%d%d",&n,&d)==1 && n==1);
    CHECK(swscanf(L"1",L"%2lc",word)==EOF);
    errno=0;
    CHECK(swscanf(L"xx",L"%l[xy",word)==0 && errno==EINVAL);
    CHECK(swscanf(invalid,L"%lc",&last)==EOF && errno==EILSEQ);
    CHECK(read_string(L"-9223372036854775808 0xffffffffffffffff 4294967297 017 -128 0x100000001",
        L"%lld %jx %zu %i %hhd %p",&ll,&j,&z,&d,&small,&p)==6);
    CHECK(ll==LLONG_MIN && j==UINTMAX_MAX && z==4294967297UL && d==15 && small==-128);
    CHECK((uintptr_t)p==0x100000001UL);
    wmemset(large,'0',2046);
    wcscpy(large+2046,L"42!");
    CHECK(swscanf(large,L"%d%n%lc",&d,&n,&last)==2 && d==42 && n==2048 && last=='!');
    errno=0;
    CHECK(swscanf(L"18446744073709551616",L"%zu",&z)==1 && z==ULONG_MAX && errno==ERANGE);
    errno=0;
    CHECK(swscanf(L"5",L"%18446744073709551616d",&n)==0 && errno==EOVERFLOW);
    float a;
    double b;
    long double x;
    CHECK(swscanf(L"0x1.8p1 -2.5e2 0x1.0000000000000002p0元",L"%a %le %Lf%lc",&a,&b,&x,&last)==4);
    CHECK(a==3 && b==-250 && x>1.0L && last==L'元');
    CHECK(swscanf(L"INF nan",L"%f %lf",&a,&b)==2 && a>1e100 && b!=b);

    char buf[2];
    FILE *f=fopen("/scanutf","w+");
    CHECK(f && fputws(L"中文🚀 0x100000001| -1.25尾",f)>=0 && !fputwc(0,f));
    CHECK(freopen(NULL,"r",f)==f && !setvbuf(f,buf,_IOFBF,2));
    CHECK(fwscanf(f,L"%l[一-龥]%n",word,&n)==1 && n==2 && !wcscmp(word,L"中文"));
    CHECK(ftell(f)==6 && fwide(f,0)>0);
    CHECK(fwscanf(f,L"%d",&d)==0 && ftell(f)==6 && fgetwc(f)==L'🚀');
    CHECK(read_stream(f,L"%zi%n",&off,&n)==1 && off==4294967297L && n==12);
    CHECK(fwscanf(f,L"| %lf",&b)==1 && b==-1.25);
    CHECK(read_stream(f,L"%2lc%n",word,&n)==1 && word[0]==L'尾' && word[1]==0 && n==2);
    CHECK(fwscanf(f,L"%lc",&last)==EOF && feof(f) && !ferror(f));
    CHECK(freopen("/badutf","r",f)==f);
    errno=0;
    CHECK(fwscanf(f,L"%lc",&last)==EOF && ferror(f) && errno==EILSEQ);
    CHECK(freopen("/words","r",f)==f && fgetc(f)=='A');
    CHECK(fwscanf(f,L"%lc",&last)==EOF && ferror(f) && errno==EINVAL && !fclose(f));
    CHECK(freopen("/words","r",stdin)==stdin && wscanf(L"%2lc",word)==1);
    CHECK(word[0]=='A' && word[1]==L'é' && read_stream(NULL,L"%2c",bytes)==1);
    CHECK(!memcmp(bytes,"中🚀",7));
    return 0;
}

static int locales(void) {
    struct lconv *l=localeconv();
    CHECK(l && sizeof(*l)==96 && !strcmp(l->decimal_point,"."));
    CHECK(!*l->thousands_sep && !*l->grouping && !*l->int_curr_symbol && !*l->currency_symbol);
    CHECK(!*l->mon_decimal_point && !*l->mon_thousands_sep && !*l->mon_grouping);
    CHECK(!*l->positive_sign && !*l->negative_sign);
    CHECK(l->int_frac_digits==CHAR_MAX && l->frac_digits==CHAR_MAX);
    CHECK(l->p_cs_precedes==CHAR_MAX && l->p_sep_by_space==CHAR_MAX && l->p_sign_posn==CHAR_MAX);
    CHECK(l->n_cs_precedes==CHAR_MAX && l->n_sep_by_space==CHAR_MAX && l->n_sign_posn==CHAR_MAX);
    CHECK(l->int_p_cs_precedes==CHAR_MAX && l->int_p_sep_by_space==CHAR_MAX && l->int_p_sign_posn==CHAR_MAX);
    CHECK(l->int_n_cs_precedes==CHAR_MAX && l->int_n_sep_by_space==CHAR_MAX && l->int_n_sign_posn==CHAR_MAX);
    CHECK(!strcmp(setlocale(LC_ALL,NULL),"C"));
    CHECK(!strcmp(setlocale(LC_CTYPE,"C.utf8"),"C.UTF-8"));
    CHECK(!strcmp(setlocale(LC_TIME,""),"C.UTF-8"));
    char saved[128];
    strcpy(saved,setlocale(LC_ALL,NULL));
    CHECK(!strcmp(saved,"C/C.UTF-8/C/C/C.UTF-8/C"));
    CHECK(!strcmp(setlocale(LC_ALL,"POSIX"),"C"));
    CHECK(!strcmp(setlocale(LC_ALL,saved),saved));
    CHECK(!strcmp(setlocale(LC_NUMERIC,NULL),"C"));
    strcpy(saved,setlocale(LC_ALL,NULL));
    const char *invalid[]={"C.UTF-8/C/C/unsupported/C/C","/C","C//C","C/C/","C/C/C/C/C/C/C",
                           "C/0123456789012345678901234567890123"};
    for (int i=0;i<6;++i) {
        errno=0;
        CHECK(!setlocale(LC_ALL,invalid[i]) && errno==EINVAL);
        CHECK(!strcmp(setlocale(LC_ALL,NULL),saved));
    }
    CHECK(!setlocale(-1,"C") && !setlocale(LC_MESSAGES+1,NULL));
    CHECK(!strcmp(setlocale(LC_ALL,""),"C.UTF-8"));
    CHECK(!strcmp(setlocale(LC_MESSAGES,NULL),"C.UTF-8"));
    CHECK(!strcmp(setlocale(LC_ALL,"C"),"C"));
    CHECK(MB_CUR_MAX==4 && mblen("中",3)==3 && localeconv()==l);
    return 0;
}

static int dates(void) {
    wchar_t buf[128], small[16];
    struct tm t;
    time_t stamp=1609502706L;
    CHECK(gmtime_r(&stamp,&t)==&t);
    const wchar_t *expected=L"2021年01月01日 🚀 Fri Friday Jan January Jan 20 21 001";
    CHECK(wcsftime(buf,128,L"%Y年%m月%d日 🚀 %a %A %b %B %h %C %y %j",&t)==wcslen(expected));
    CHECK(!wcscmp(buf,expected));
    expected=L"2020-W53-5 20 00 00 5 %\n\t";
    CHECK(wcsftime(buf,128,L"%G-W%V-%u %g %U %W %w %%%n%t",&t)==wcslen(expected));
    CHECK(!wcscmp(buf,expected));
    expected=L"Fri Jan  1 12:05:06 2021|01/01/21|01/01/21|12:05:06|12:05:06 PM|pm|12:05";
    CHECK(wcsftime(buf,128,L"%c|%x|%D|%X|%r|%P|%R",&t)==wcslen(expected));
    CHECK(!wcscmp(buf,expected));
    CHECK(wcsftime(buf,128,L"%EC %Ey %Od %Om %Ou %OY",&t)==18 && !wcscmp(buf,L"20 21 01 01 5 2021"));
    CHECK(wcsftime(buf,128,L"%06Y %+6G %F",&t)==24 && !wcscmp(buf,L"002021 002020 2021-01-01"));
    CHECK(wcsftime(buf,128,L"%z %Z %s",&t)==20 && !wcscmp(buf,L"+0000 UTC 1609502706"));
    t.tm_isdst=-1;
    CHECK(wcsftime(buf,128,L"[%z%Z]",&t)==2 && !wcscmp(buf,L"[]"));
    CHECK(t.tm_isdst==-1);
    for (int n=0;n<=12;++n) {
        wmemset(small,L'尾',16);
        size_t r=wcsftime(small,n,L"🚀%F",&t);
        CHECK(small[n]==L'尾' && r==(n==12 ? 11 : 0));
        if (!n) CHECK(small[0]==L'尾');
        if (r) CHECK(!wcscmp(small,L"🚀2021-01-01"));
    }
    CHECK(!wcsftime(buf,1,L"",&t) && !buf[0]);
    CHECK(!wcsftime(buf,128,L"%999999999999999999999999Y",&t));
    t.tm_mon=12;
    CHECK(!wcsftime(buf,128,L"%B",&t));
    t.tm_wday=-1;
    CHECK(!wcsftime(buf,128,L"%a",&t));
    stamp=-1;
    CHECK(gmtime_r(&stamp,&t)==&t && wcsftime(buf,128,L"%F %T %s",&t)==22);
    CHECK(!wcscmp(buf,L"1969-12-31 23:59:59 -1"));
    stamp=4107542400L;
    CHECK(gmtime_r(&stamp,&t)==&t && wcsftime(buf,128,L"%F %j %s",&t)==25);
    CHECK(!wcscmp(buf,L"2100-03-01 060 4107542400"));
    stamp=1546214400L;
    CHECK(gmtime_r(&stamp,&t)==&t && wcsftime(buf,128,L"%F %G-W%V",&t)==19);
    CHECK(!wcscmp(buf,L"2018-12-31 2019-W01"));
    t.tm_year=INT_MAX;
    CHECK(wcsftime(buf,128,L"%Y %G",&t)==21 && !wcscmp(buf,L"2147485547 2147485548"));
    return 0;
}

int main(void) {
    if (locales() || dates() || strings() || convert() || errors() || classes() || numbers() || streams() || formatted() || scanned()) return 1;
    puts("wide UTF-8 OK");
    if (freopen("/oututf","w",stdout)!=stdout || putwchar(L'🚀')!=L'🚀' ||
        wprintf(L"%ls%d",L"结果",42)!=4 || format_file(NULL,L" %s","中")!=2 ||
        fflush(stdout)) return 2;
    return 0;
}
