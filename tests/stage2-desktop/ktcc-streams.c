/* Executed in a fresh test VM. The host also verifies the resulting FAT32 bytes. */
#include <stdio.h>
#include <time.h>
#include <conio.h>
#include <stdarg.h>
#include <sys/ksys.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <stdint.h>
#include <string.h>
#define CHECK(cond) do { if (!(cond)) { printf("stream check %d failed\r\n",__LINE__); return 1; } } while(0)
static unsigned char data[65539];
static int compare_long(const void *a,const void *b) {
    long x=*(const long *)a,y=*(const long *)b;
    return (x>y)-(x<y);
}
static int format_copy(char *out,const char *fmt,...) {
    va_list ap,copy;
    va_start(ap,fmt);
    va_copy(copy,ap);
    int len=vsnprintf(NULL,0,fmt,copy);
    va_end(copy);
    int actual=vsprintf(out,fmt,ap);
    va_end(ap);
    return len==actual?len:-1;
}
int main(void) {
    time_t stamp=-1,now;
    struct tm calendar;
    CHECK(gmtime_r(&stamp,&calendar)==&calendar && calendar.tm_year==69 && calendar.tm_mon==11 && calendar.tm_mday==31);
    CHECK(calendar.tm_wday==3 && calendar.tm_yday==364 && calendar.tm_sec==59 && calendar.tm_hour==23);
    char dates[27],exact[11];
    dates[26]='!';
    CHECK(ctime_r(&stamp,dates)==dates && dates[26]=='!');
    CHECK(!strcmp(dates,"Wed Dec 31 23:59:59 1969\n"));
    CHECK(!strcmp(asctime(&calendar),dates));
    CHECK(strftime(exact,11,"%F",&calendar)==10 && !strcmp(exact,"1969-12-31"));
    CHECK(!strftime(exact,10,"%F",&calendar) && !strftime(exact,0,"%A",&calendar));
    CHECK(strftime(dates,sizeof dates,"%G-W%V-%u",&calendar)==10 && !strcmp(dates,"1970-W01-3"));
    CHECK(CLOCKS_PER_SEC==100 && _ksys_get_ns_count()>0);
    clock_t before=clock();
    CHECK((unsigned)(_ksys_get_tick_count()-(unsigned)before)<100);
    stamp=951782400;
    CHECK(localtime_r(&stamp,&calendar)==&calendar && calendar.tm_mon==1 && calendar.tm_mday==29 && calendar.tm_yday==59);
    CHECK(mktime(&calendar)==stamp);
    CHECK(!strcmp(ctime(&stamp),"Tue Feb 29 00:00:00 2000\n"));
    CHECK(strftime(dates,sizeof dates,"%A %B %j",&calendar)==20 && !strcmp(dates,"Tuesday February 060"));
    calendar.tm_year=200;
    CHECK(mktime(&calendar)==4107542400L && calendar.tm_mon==2 && calendar.tm_mday==1);
    calendar.tm_mon=-1; calendar.tm_sec=-1;
    CHECK(mktime(&calendar)>0 && calendar.tm_year==199 && calendar.tm_mon==10 && calendar.tm_mday==30);
    CHECK(difftime(1,-1)==2 && !gmtime_r(&(time_t){INT64_MAX},&calendar));
    CHECK(time(&now)>0 && localtime(&now)->tm_year>=100);
    CHECK(_ksys_get_date().month>=1 && _ksys_get_date().month<=0x12);
    CHECK(_ksys_get_time().hour<=0x23);
    CHECK(sizeof(ksys_ioctl_t)==48 && offsetof(ksys_ioctl_t,out_data_ptr)==32);
    CHECK(!_ksys_load_driver("no_such_drv"));
    char name[10],tmp[48],ch;
    int val,used;
    long num;
    CHECK(sscanf("abc:0xff -4294967297 !","%3[a-z]:%i %ld %c%n",name,&val,&num,&ch,&used)==4);
    CHECK(!strcmp(name,"abc") && val==255 && num==-4294967297L && ch=='!' && used==22);
    CHECK(sscanf("42 abcdef","%*d %3s",name)==1 && !strcmp(name,"abc"));
    CHECK(sscanf("","%d",&val)==EOF);
    CHECK(format_copy(tmp,"%d%d%d%d%d%d%ld",1,2,3,4,5,6,num)==17);
    CHECK(!strcmp(tmp,"123456-4294967297"));
    CHECK(sprintf(tmp,"%04x",255)==4 && !strcmp(tmp,"00ff"));
    long v[]={9,-4,9,0,4294967297L,5,-7},key=5;
    qsort(v,7,sizeof(long),compare_long);
    CHECK(v[0]==-7 && v[1]==-4 && v[2]==0 && v[3]==5);
    CHECK(v[4]==9 && v[5]==9 && v[6]==4294967297L);
    CHECK(bsearch(&key,v,7,sizeof(long),compare_long)==v+3);
    key=6;
    CHECK(!bsearch(&key,v,7,sizeof(long),compare_long));
    CHECK(!bsearch(&key,v,0,sizeof(long),compare_long));
    char buf[64],*end;
    CHECK(isalpha('K') && !isdigit(255) && !isspace(EOF) && isspace('\t'));
    CHECK(toupper('z')=='Z' && tolower('A')=='a' && tolower(EOF)==EOF);
    CHECK(!calloc(SIZE_MAX,2));
    char *zero=calloc(64,1);
    CHECK(zero && !memcmp(zero,zero+1,63) && !zero[0]);
    free(zero);
    CHECK(!strcmp(strncat(strcpy(buf,"/SYS"),"/test1",5),"/SYS/test"));
    CHECK(strrchr(buf,'/')==buf+4 && strchr(buf,0)==buf+9);
    CHECK(strstr(buf,"test")==buf+5 && !strstr(buf,"tests"));
    CHECK(!strncmp(buf,"/SYS",4) && memchr(buf,'t',6)==buf+5);
    CHECK(memcmp("\xff","A",1)>0 && !memcmp(strncpy(buf,"a",4),"a\0\0",4));
    char *tokens=strdup(",17,,0xff;");
    CHECK(tokens && atoi(strtok(tokens,","))==17);
    CHECK(strtol(strtok(0,",;"),&end,0)==255 && !*end && !strtok(0,",;"));
    free(tokens);
    errno=0;
    CHECK(strtol(" -9223372036854775808!",&end,10)==-INT64_MAX-1 && *end=='!' && !errno);
    CHECK(strtoull("18446744073709551615",&end,10)==UINT64_MAX && !*end && !errno);
    CHECK(strtol("92233720368547758080z",&end,10)==INT64_MAX && *end=='z' && errno==ERANGE);
    CHECK(strtoul("18446744073709551616",0,10)==UINT64_MAX && errno==ERANGE);
    CHECK(!strtol("  +x",&end,10) && *end==' ');
    CHECK(strtol("077",0,0)==63 && strtol("-Z",0,36)==-35);
    CHECK(!strtol("10",0,1) && errno==EINVAL);
    srand(1);
    CHECK(rand()==0 && rand()==740882966);

    CHECK(!fopen("/KSTREAM.TMP","rb") && !fopen("/KSTREAM.TMP","q"));
    FILE *f=fopen("/KSTREAM.TMP","w+bx");
    CHECK(f && !fopen("/KSTREAM.TMP","wx"));
    CHECK(fprintf(f,"file %04d %s\n",-7,"abc")==14);
    CHECK(ftell(f)==14 && !fflush(f));
    rewind(f);
    CHECK(fgets(buf,sizeof(buf),f) && !strcmp(buf,"file -007 abc\n"));
    CHECK(fgetc(f)==EOF && feof(f) && !ferror(f));
    fpos_t saved;
    CHECK(!fgetpos(f,&saved) && saved==14);
    CHECK(ungetc(0,f)==0 && !feof(f) && ftell(f)==13);
    CHECK(ungetc(1,f)==EOF && fseek(f,-15,SEEK_CUR)<0 && fgetc(f)==0);
    CHECK(ungetc(255,f)==255 && !fsetpos(f,&saved) && fgetc(f)==EOF);
    rewind(f);
    CHECK(fgetc(f)=='f' && ungetc(255,f)==255);
    CHECK(fread(buf,2,2,f)==2 && (unsigned char)buf[0]==255 && !memcmp(buf+1,"ile",3));
    CHECK(!fseek(f,-4,SEEK_END) && !feof(f));
    CHECK(fputs("XYZ",f)==0 && ftell(f)==13);
    CHECK(fseek(f,-15,SEEK_CUR)<0 && ftell(f)==13);
    CHECK(!fclose(f));
    f=fopen("/KSTREAM.TMP","ab+");
    CHECK(f && !fseek(f,0,SEEK_SET) && fputc(255,f)==255 && ftell(f)==15);
    CHECK(!fclose(f) && !rename("/KSTREAM.TMP","/KSTREAM.BIN"));
    f=fopen("0:/KSTREAM.BIN","rb");
    CHECK(f && !fwrite("!",1,1,f) && ferror(f));
    clearerr(f);
    CHECK(!ferror(f) && !fread(buf,0,100,f));
    CHECK(fread(buf,4,5,f)==3 && ftell(f)==15 && feof(f));
    CHECK(!fseek(f,-1,SEEK_END) && getc(f)==255);
    CHECK(!fread(buf,SIZE_MAX,2,f) && ferror(f));
    CHECK(!fclose(f));
    CHECK(snprintf(buf,5,"%s:%02u","abc",15)==6 && !strcmp(buf,"abc:"));
    CHECK(snprintf(NULL,0,"%s %d","abc",123)==7);
    f=fopen("/KSTREAM.TMP","wb+");
    CHECK(f);
    for(unsigned i=0;i<sizeof(data);i++) data[i]=(unsigned char)(i*11+17);
    CHECK(fwrite(data,1,sizeof(data),f)==sizeof(data));
    rewind(f);
    memset(data,0,sizeof(data));
    CHECK(fread(data,1,sizeof(data),f)==sizeof(data));
    for(unsigned i=0;i<sizeof(data);i++) CHECK(data[i]==(unsigned char)(i*11+17));
    CHECK(!fclose(f));
    f=fopen("/KSTREAM.TMP","w");
    CHECK(f && !fseek(f,0,SEEK_END) && ftell(f)==0 && !fclose(f));
    CHECK(!remove("/KSTREAM.TMP") && !fopen("/KSTREAM.TMP","r"));
    CHECK(!con_init_console_dll());
    con_set_title("KTCC Console");
    con_write_string("input now!",9);
    con_printf("\n");
    CHECK(con_getch()=='7');
    CHECK(con_gets(buf,sizeof buf)==buf && !strcmp(buf,"ab\n"));
    con_write_asciiz("stdio OK\n");
    return 0;
}
