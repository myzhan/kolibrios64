#include "cities.h"
extern long console_out(const char *, unsigned long);
extern long read_key(char *);
static char used[CITY_COUNT], line[256];
static unsigned player;
static unsigned last;
static unsigned length(const char *s){unsigned n=0;while(s[n])n++;return n;}
static void out(const char *s){console_out(s,length(s));}
static int eq(const char *a,const char *b){while(*a&&*a==*b){a++;b++;}return *a==*b;}
static int utf8_lower(char *s){
 /* Normalize ASCII and Cyrillic uppercase while retaining two-byte UTF-8. */
 for(unsigned i=0;s[i];i++) {
  if(s[i]>='A'&&s[i]<='Z') { s[i]+=32; continue; }
  unsigned char a=(unsigned char)s[i], b=(unsigned char)s[i+1];
  if(a==0xd0 && b>=0x90 && b<=0xaf) { s[i+1]=(char)(b+0x20); i++; continue; }
  if(a==0xd0 && b==0x81) { s[i]=0xd1; s[i+1]=0x91; i++; continue; }
  if(a==0xd1 && b>=0x80 && b<=0x8f) { s[i]=0xd1; s[i+1]=(char)(b+0x20); i++; }
 }
 return 0;
}
static void trim(char *s){unsigned n=length(s),a=0;while(s[a]==' '||s[a]=='\t'||s[a]=='\r'||s[a]=='\n')a++;while(n>a&&(s[n-1]==' '||s[n-1]=='\t'||s[n-1]=='\r'||s[n-1]=='\n'))n--;unsigned i=0;for(;a<n;i++,a++)s[i]=s[a];s[i]=0;}
static int find(const char *s){for(unsigned i=0;i<CITY_COUNT;i++)if(eq(s,cities[i]))return (int)i;return -1;}
static unsigned first_utf8(const char *s){return s[0]&0x80?((unsigned)(unsigned char)s[0]<<8)|(unsigned char)s[1]:(unsigned char)s[0];}
static unsigned last_utf8(const char *s){unsigned n=length(s);while(n&&((s[n-1]&0xc0)==0x80))n--;return first_utf8(s+n);}
static void reset(void){for(unsigned i=0;i<CITY_COUNT;i++)used[i]=0;player=0;last=0;}
static unsigned readline(void){unsigned n=0;for(;;){char c;if(read_key(&c)!=1)return 0;if(c==27)return 0;if(c=='\r'||c=='\n'){line[n]=0;out("\n");return 1;}if(c==8){if(n){n--;out("\b \b");}continue;}if(c>=32&&n<sizeof(line)-4){line[n++]=c;console_out(&c,1);}}}
int tool_main(const char *args){reset();out("-- mCities 0.1 --\nИгра в города. * новая игра, ! список городов.\n");if(args&&*args){unsigned n=0;while(args[n]&&n<sizeof(line)-1){line[n]=args[n];n++;}line[n]=0;}
 for(;;){char prompt[32]="Игрок 1 > ";prompt[7]=(char)('1'+player);out(prompt);if(!(args&&*args)){if(!readline())return 0;}else{args=0;out(line);out("\n");}
 trim(line);if(!line[0])return 0;if(eq(line,"*")){reset();out("Новая игра.\n");continue;}if(eq(line,"!")){for(unsigned i=0;i<CITY_COUNT;i++)if(used[i]){out(cities[i]);out("  ");}out("\n");continue;}utf8_lower(line);int id=find(line);if(last&&first_utf8(line)!=last){out("Нужно назвать город на нужную букву!\n");continue;}if(id<0){out("Не знаю такого города!\n");continue;}if(used[id]){out("Этот город уже назывался!\n");continue;}used[id]=1;unsigned e=last_utf8(line);/* ы/ь in UTF-8 are D1 8B/D1 8C */
 unsigned n=length(line);if(n>=2&&line[n-2]=='\xd1'&&(line[n-1]=='\x8b'||line[n-1]=='\x8c')){n-=2;while(n&&((line[n-1]&0xc0)==0x80))n--;e=first_utf8(line+n);}last=(unsigned char)e;player^=1;}
}
