#include "../lib/fs.h"
#include "../lib/strings.h"
#include "../lib/collection.h"
#include "../lib/random.h"

// TAG_SOURCE

bool parse_test(char *source,bool expected) {
    addr pos=(addr)source, end=pos+strlen(source);
    if (tag.parse(#pos,end)!=expected) return false;
    return pos==(expected ? end-1 : end);
}
void main() {
    char src[]="IMG SrC=./img?a=1&b=2 CHECKED DatA = ' Next>> ' />";
    if (!parse_test(src,true) || !tag.selfclosed || !tag.opened || !streq(tag.name,"img")) return;
    if (tag.attributes.count!=3 || tag.values.count!=3 ||
        !streq(tag.attributes.get(0),"data") || !streq(tag.values.get(0),"Next>>") ||
        !streq(tag.attributes.get(1),"checked") || !streq(tag.values.get(1),"") ||
        !streq(tag.attributes.get(2),"src") || !streq(tag.values.get(2),"./img?a=1&b=2")) return;
    char link[]="a href=https://site/>";
    if (!parse_test(link,true) || tag.selfclosed || !streq(tag.values.get(0),"https://site/")) return;
    char last[]="/DIV>", broken[]="IMG src='unclosed>";
    if (!parse_test(last,true) || tag.opened || tag.attributes.count || !streq(tag.name,"div")) return;
    if (!parse_test(broken,false)) return;
    char blank[]=" \t\r\n", words[]=" \tfoo bar \n";
    strtrim(#blank);
    strltrim(#words);
    if (*blank || !streq(words,"foo bar \n") || chrlnum(#words,' ',7)!=1) return;
    byte buf[18]={};
    int indexes[2]={1,9};
    int i=0;
    DSQWORD[#buf+indexes[0]]=0x123456789abcdef0UL;
    DSBYTE[#buf]=1;
    ESQWORD[#buf+indexes[i++]] >< DSQWORD[#buf+indexes[DSBYTE[#buf]]];
    if (i!=1 || DSQWORD[#buf+1] || DSQWORD[#buf+9]!=0x123456789abcdef0UL) return;
    randomize();
    if (random(0) || random(1) || GetScreenWidth()!=1023 || GetScreenHeight()!=767) return;
    for (i=0;i<256;i++) if (random(300)>=300) return;
    CreateFile(2,"OK","/TAG.OK");
}
