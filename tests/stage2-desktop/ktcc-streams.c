/* Executed in a fresh test VM. The host also verifies the resulting FAT32 bytes. */
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <stdint.h>
#include <string.h>
#define CHECK(cond) do { if (!(cond)) { printf("stream check %d failed\r\n",__LINE__); return 1; } } while(0)
static unsigned char data[65539];
int main(void) {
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
    CHECK(!fseek(f,-4,SEEK_END) && !feof(f));
    CHECK(fputs("XYZ",f)==0 && ftell(f)==13);
    CHECK(fseek(f,-15,SEEK_CUR)<0 && ftell(f)==13);
    CHECK(!fclose(f));
    f=fopen("/KSTREAM.TMP","ab+");
    CHECK(f && !fseek(f,0,SEEK_SET) && fputc(255,f)==255 && ftell(f)==15);
    CHECK(!fclose(f) && !rename("/KSTREAM.TMP","/KSTREAM.BIN"));
    f=fopen("/KSTREAM.BIN","rb");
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
    puts("stdio OK");
    return 0;
}
