#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <limits.h>

static long double initial = -1.25L;

int main(void) {
    char *tail, text[24];
    float f=17;
    double d=0;
    long double x=0;
    int n=-1;
    assert(initial==-1.25L && sizeof(initial)==16);
    assert(sscanf(" -12.5e+2 99 .625 7E-1!", "%f %*f %lf %LE%n",&f,&d,&x,&n)==3);
    assert(f==-1250 && d==.625 && x>.699L && x<.701L && n==22);
    assert(sscanf("3e+7", "%3f%n",&f,&n)==1 && n==1 && f==3);
    assert(sscanf("-.","%F",&f)==0 && f==3);
    assert(sscanf("  ","%g",&f)==EOF);
    assert(strtod("\n-.0625e+2x",&tail)==-6.25 && *tail=='x');
    assert(strtod("1e-9999999999999999!",&tail)==0 && *tail=='!');
    assert(strtod("0e9999999999999999!",&tail)==0 && *tail=='!');
    char field[3]={'1','.','5'};
    assert(strntold(field,&tail,3)==1.5L && tail==field+3);
    itoa(INT_MIN,text);
    assert(atoi(text)==INT_MIN);
    ldiv_t pair=ldiv(-4294967297L,2);
    assert(pair.quot==-2147483648L && pair.rem==-1);
    puts("scan OK");
    return 0;
}
