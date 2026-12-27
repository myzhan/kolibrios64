#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#define CHECK(x) do { if(!(x)) { printf("wide failure %d\n",__LINE__); return 1; } } while(0)
#define HAN "\xe4\xb8\xad"
#define FACE "\xf0\x9f\x99\x82"
#define MU "\xce\xbc"
#define LAMBDA "\xce\xbb"
#define NU "\xce\xbd"

int main(void) {
    wchar_t s[8]={0}, c=0;
    int n=0;
    char out[32], buf[2], tail;
    CHECK(sizeof(wchar_t)==4);
    CHECK(sscanf(" \t" HAN FACE MU, "%2ls%n%lc",s,&n,&c)==2);
    CHECK(n==9 && s[0]==0x4e2d && s[1]==0x1f642 && !s[2] && c==0x3bc);
    CHECK(snprintf(out,sizeof(out),"%ls%lc",s,c)==9 && !strcmp(out,HAN FACE MU));
    s[2]=123;
    CHECK(sscanf(FACE " " MU "!", "%2lc%*C%C",s,&c)==2);
    CHECK(s[0]==0x1f642 && s[1]==' ' && s[2]==123 && c=='!');
    CHECK(sscanf(" " MU " x", "%S%lc",s,&c)==2 && s[0]==0x3bc && !s[1] && c==' ');
    CHECK(sscanf(MU NU FACE, "%l[" LAMBDA "-" NU "]%n%lc",s,&n,&c)==2);
    CHECK(n==4 && s[0]==0x3bc && s[1]==0x3bd && !s[2] && c==0x1f642);
    CHECK(sscanf("]-" HAN FACE, "%*l[]-]%l[^" FACE "]%n%lc",s,&n,&c)==2);
    CHECK(n==5 && s[0]==0x4e2d && !s[1] && c==0x1f642);
    CHECK(sscanf("x","%2lc",s)==EOF);
    CHECK(sscanf(HAN,"%l[abc]",s)==0);
    CHECK(sscanf("\xf4\x8f\xbf\xbf","%lc",&c)==1 && c==0x10ffff);
    const char *bad[]={"\xc0\xaf","\xe0\x80\x80","\xed\xa0\x80","\xf4\x90\x80\x80",
                       "\x80","\xc2!","\xf0\x9f\x99","\xf0\x80\x80\x80"};
    for(unsigned i=0;i<sizeof(bad)/sizeof(bad[0]);++i) {
        errno=0;
        CHECK(sscanf(bad[i],"%lc",&c)==EOF && errno==EILSEQ);
    }
    FILE *f=tmpfile();
    CHECK(f && !setvbuf(f,buf,_IOFBF,sizeof buf));
    const char bytes[]=HAN FACE "!\0\xc2?\xe2\x82";
    CHECK(fwrite(bytes,1,sizeof(bytes)-1,f)==sizeof(bytes)-1);
    rewind(f);
    CHECK(fscanf(f,"%l[" HAN "]%n",s,&n)==1 && n==3 && s[0]==0x4e2d && !s[1]);
    CHECK(ftell(f)==3 && fscanf(f,"%l[a-z]",s)==0 && ftell(f)==3);
    CHECK(fscanf(f,"%d",&n)==0 && ftell(f)==3);
    CHECK(fgetc(f)==0xf0 && fread(out,1,3,f)==3 && !memcmp(out,FACE+1,3) && ftell(f)==7);
    CHECK(!fseek(f,0,SEEK_SET) && fscanf(f,"%*lc%lc%n",&c,&n)==1 && c==0x1f642 && n==7);
    CHECK(fscanf(f,"%c%lc%lc",&tail,&c,s)==2 && tail=='!' && c==0);
    CHECK(ferror(f) && errno==EILSEQ);
    clearerr(f);
    CHECK(fgetc(f)=='?' && !ferror(f));
    errno=0;
    CHECK(fscanf(f,"%lc",&c)==EOF && ferror(f) && feof(f) && errno==EILSEQ);
    CHECK(!fclose(f));
    puts("wide scan OK");
    return 0;
}
