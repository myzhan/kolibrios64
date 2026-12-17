#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../../user/dicty/lexicon.h"
#include "../../user/speech/marat.h"

static Lexicon lex;
static Byte bank[BANK_CAP];
static Voice player;

static int read_data(const char *path,Byte *buffer,int capacity) {
    FILE *f=fopen(path,"rb");
    assert(f);
    int n=(int)fread(buffer,1,capacity,f);
    assert(n>0 && feof(f) && !ferror(f));
    fclose(f);
    return n;
}

static void inspect(const char *file,int distinct) {
    int n=read_data(file,lex.data,DICT_CAP);
    assert(lex_index(&lex,n)==distinct);
    int entries=0;
    for(int i=0;i<SLOTS;i++) if(lex.slots[i]) {
        Byte key[QUERY+1];
        const Byte *word=lex.data+lex.slots[i]-1;
        int j=0;
        while(word[j]) {key[j]=cp_lower(word[j]);j++;}
        key[j]=0;
        const Byte *v=definition(&lex,key);
        assert(v && *v && v>word+j && v<lex.data+n && v[-1]=='"');
        assert(strlen((const char *)v)<RESULT);
        entries++;
    }
    assert(entries==distinct);
}
int main(void) {
    inspect("user/dicty/eng_rus.dict",58015);
    assert(!definition(&lex,(const Byte *)"HELLOZ"));
    inspect("user/dicty/rus_eng.dict",55846);
    const char fixture[]="\r\nTEST\r\n\"ONE\"\r\ntest\r\n\"TWO\"\r\nBAD\r\n\"truncated";
    memcpy(lex.data,fixture,sizeof fixture);
    assert(lex_index(&lex,sizeof fixture-1)==1);
    assert(!strcmp((const char *)definition(&lex,(const Byte *)"tEsT"),"ONE"));
    int n=read_data("user/speech/marat.smp",bank,sizeof bank);
    int count=0;
    for(U i=0;little(bank+i);i+=8) {
        for(U j=little(bank+i+4);little(bank+j);j+=8) {
            const Byte *word=bank+little(bank+j);
            U offset=little(bank+j+4);
            assert(voice_start(&player,bank,n,word));
            assert(player.samples==bank+offset+46);
            U frames=player.frames,bytes=0;
            int len;
            while((len=voice_fill(&player))>0) bytes+=len;
            assert(!len && bytes==2*((frames*320+146)/147));
            assert(!voice_start(&player,bank,offset+46,word));
            count++;
        }
    }
    assert(count==314);
    memset(bank,0xff,8);
    assert(!voice_start(&player,bank,n,(const Byte *)"A"));
    puts("PASS Dicty 113861 headwords and 314 Marat syllables, duplicate and truncated records");
}
