#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "mcities.c"

static char data[256*1024], transcript[16384];
static size_t written;
static const unsigned char *input;

const char *city_table(void) { return data; }
long read_key(unsigned char *c) {
    if (!*input) return 0;
    *c=*input++;
    return 1;
}
long console_out(const char *s,unsigned long n) {
    if(n>3) n=3;
    assert(written+n<sizeof(transcript));
    memcpy(transcript+written,s,n);
    written+=n;
    transcript[written]=0;
    return n;
}
static void run(const char *arg,const char *keys) {
    written=0;
    input=(const unsigned char *)keys;
    assert(tool_main(arg)==0);
}
int main(void) {
    FILE *f=fopen("cities.dat","rb");
    assert(f);
    size_t n=fread(data,1,sizeof(data),f);
    assert(feof(f) && n && !data[n-1]);
    fclose(f);
    unsigned count=0;
    for(size_t i=0;i<n;i++) if(!data[i]) {
        assert(i && data[i-1]);
        count++;
    }
    assert(count==CITY_COUNT);
    run(NULL," МОСКВЯ\bА \rБерлин\rАаааааааа\rАбакан\rНовосибирск\rКазань\r!\r\rignored");
    assert(!strcmp((const char *)input,"ignored"));
    assert(strstr(transcript,"Игрок 2 > Берлин\nНужно назвать город на букву 'а'!\n"));
    assert(strstr(transcript,"Не знаю такого города!\nИгрок 2 > Абакан\nИгрок 1 > Новосибирск\nИгрок 2 > Казань\nИгрок 1 > !\n"));
    assert(!player && required_letter==0xd0bd);
    const char *list=strstr(transcript,"!\nабакан  ");
    assert(list && strstr(list,"казань  ") && strstr(list,"москва  ") && strstr(list,"новосибирск  "));
    run("Яя","яя\n*\nЯЯ\n\033");
    assert(strstr(transcript,"Этот город уже назывался!\nИгрок 2 > *"));
    assert(strstr(transcript,"Игрок 1 > ЯЯ\nИгрок 2 > "));
    run("ОрЁл","\004");
    assert(player==1 && required_letter==0xd0bb);
    run("Шахты","\n");
    assert(player==1 && required_letter==0xd182);
    run(NULL,"Яя\033мохквя\001\002\b\006\006\177с\005\006\177\bа\002\nАбакан\004");
    assert(!*input && player==1 && required_letter==0xd0b0);
    assert(strstr(transcript,"мо\033[7mх\033[0mквя"));
    assert(strstr(transcript,"москва\nИгрок 2 > Абакан"));
    run(NULL,"М🗺осква\001\006\177\n");
    assert(player==1 && required_letter==0xd0b0);
    run(NULL,"\xd0М\x80о\xed\xa0\x80сква\n");
    assert(player==1 && required_letter==0xd0b0);
    run(NULL,"123456789012345678901234567890Яю\004");
    assert(!strcmp(line,"123456789012345678901234567890Я"));
    puts("PASS mCities dictionary, UTF-8 editing, city chain, repeats, list, reset and short writes");
}
