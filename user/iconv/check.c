// Append to the adapted library source via generate.py --check.
int main(void) {
    const char *names[]={"CP866","CP1251","CP1252","KOI8-RU","ISO-8859-5","KOI8-R","ISO-8859-1"};
    for(int i=0;i<7;i++) {
        int f=iconv_open("UTF-8",names[i]),t=iconv_open(names[i],"UTF-8");
        if(f<0||t<0) return i+1;
        for(int j=0;j<256;j++) {
            char byte=j,result=0,utf[4],*dst=utf;
            const char *src=&byte;
            size_t left=1,room=4;
            long r=iconv_strict(f,&src,&left,&dst,&room);
            if(r==-10) continue;
            if(r||left||dst==utf) return 20+i;
            src=utf;left=dst-utf;room=1;dst=&result;
            if(iconv_strict(t,&src,&left,&dst,&room)||left||room||byte!=result) return 30+i;
        }
    }
    int cd=iconv_open("UTF-16LE","UTF-8");
    const char *bad[]={"\xed\xa0\x80","\xf4\x90\x80\x80","\xf8\x82\x80\x80\x80"};
    for(int i=0;i<3;i++) {
        char data[8],*out=data;
        const char *in=bad[i];
        size_t left=3+i,room=8;
        if(iconv_strict(cd,&in,&left,&out,&room)!=-10 || in!=bad[i] || room!=8) return 50+i;
    }
    return 0;
}
