// TERM is a byte stream. Give the Lua prompt line editing and local echo,
// while leaving ordinary files on the guest runtime's positioned I/O path.
int fgetc(FILE *f) {
    if(f->pushed) {int c=f->pushed-1;f->pushed=0;return c;}
    return raw_getc(f);
}
static int ungetc(int c,FILE *f) {
    if(c<0) return EOF;
    if(f->flags&CON) {if(f->pushed) return EOF;f->pushed=(unsigned char)c+1;f->eof=0;}
    else if(fseek(f,-1,SEEK_CUR)) return EOF;
    return c;
}
static char *lua_getline(char *s,int cap,FILE *f) {
    if(f!=stdin) return fgets(s,cap,f);
    int i=0;
    while(i<cap-1) {
        int c=fgetc(f);
        if(c<0 || c==4 || c==26 || c==27) {if(!i)return NULL;break;}
        if(c==8 || c==127) {
            if(i) { --i; k64_write("\b \b",3); }
            continue;
        }
        if(c=='\r') c='\n';
        s[i++]=c;
        k64_write(s+i-1,1);
        if(c=='\n') break;
    }
    s[i]=0;
    return s;
}
