#define QUIZ_HOST
#include "quiz.cpp"
#include <cassert>
#include <cstdio>
#include <cstring>

static char original[sizeof database];
static int length;

static void start(unsigned s) {
    memcpy(database,original,length);
    assert(parse(length));
    assert(count[0]==5 && count[1]==5 && count[2]==8);
    state=INTRO;
    stage=0;
    seed=s;
    key(13);
}
int main() {
    FILE *f=fopen("appdata.dat","rb");
    assert(f);
    length=fread(original,1,sizeof original,f);
    assert(feof(f));
    fclose(f);
    auto marker=static_cast<char *>(memchr(original,20,length));
    assert(marker);
    int end=marker-original;
    auto corrupt=[](int pos,char value) {
        memcpy(database,original,length);
        database[pos]=value;
        assert(!parse(length));
    };
    corrupt(1,7); // Only four easy questions remain.
    corrupt(1,8); // Unknown difficulty.
    corrupt(2,1); // Empty question.
    auto first=[](char c) {
        auto field=static_cast<char *>(memchr(original,c,length));
        assert(field);
        return int(field-original);
    };
    corrupt(first(1)+1,2);
    corrupt(first(3),4);
    corrupt(first(8)+1,0);
    corrupt(first(8)+1,5);
    for(int n=0;n<=end;n++) {
        memcpy(database,original,n);
        assert(!parse(n));
    }
    for(int s=0;s<512;s++) {
        start(s);
        const char *seen[15];
        for(int i=0;i<15;i++) {
            assert(state==ASK && stage==i+1 && prize()==i && shown==15);
            for(int j=0;j<i;j++) assert(seen[j]!=current->text);
            seen[i]=current->text;
            assert(current->text[-1]==5+i/5);
            assert(order[right]==current->correct);
            int mask=0;
            for(int x:order) mask|=1<<x;
            assert(mask==15);
            if(i==s%15) {
                key('7');
                assert(__builtin_popcount(shown)==2 && (shown&(1<<right)));
                for(int x=0;x<4;x++) if(!(shown&(1<<x))) key('1'+x);
                assert(state==ASK);
                key('8');
                assert(state==FRIEND && (shown&(1<<advice)));
                key(13);key('9');
                assert(state==AUDIENCE && !available);
                int sum=0;
                for(int x=0;x<4;x++) {
                    assert((shown&(1<<x)) || !vote[x]);
                    sum+=vote[x];
                }
                assert(sum==100);
                key(13);key('7');key('8');key('9');
                assert(state==ASK);
            }
            key((s%2?'A':'1')+right);
            assert(state==CORRECT);
            key(13);
        }
        assert(state==WON && prize()==15);
    }
    for(int i=1;i<=15;i++) {
        start(i);
        while(stage<i) {key('a'+right);key(13);}
        key('1'+(right+1)%4);
        assert(state==WRONG && prize()==(i-1)/5*5);
        state=ASK; key(8);
        assert(state==TAKE && prize()==i-1);
    }
    puts("PASS original quiz bank, truncations, 512 full games, lifelines, payouts and walk-away");
}
