#include <assert.h>
#include <string.h>
#include "css-values-translated.h"

static void expand(const char *input,unsigned width,const char *expected) {
    const byte style[]="--gap: 12px; --cycle:var(--cycle);";
    Scope scope={.style={style,style+sizeof(style)-1}};
    byte buf[256];
    int n=wv_values((const byte *)input,strlen(input),buf,0,0,&scope,width);
    if (!expected) assert(n<0);
    else assert(n==(int)strlen(expected) && !strcmp((const char *)buf,expected));
}

int main(void) {
    expand("calc(50% - var(--gap))",320,"148px");
    expand("calc(50% - var(--gap))",0,0);
    expand("var(--missing, calc(8px * 3))",0,"24px");
    expand("calc(1px / 0)",0,0);
    expand("var(--cycle)",0,0);
    expand("'var(--gap)'",0,"'var(--gap)'");
}
