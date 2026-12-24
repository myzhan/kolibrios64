// Based on programs/games/whowtbam/wwtbam.cpp by Andrey Mikhailovich (Dron2004).
using Byte=unsigned char;
using U=unsigned;
extern "C" {
long native_call(long,long,long,long,long);
long load_bounded(const char *,void *,long);
unsigned long clock_ticks();
int key_event();
void present(int,int);
const Byte *glyphs();
U frame[175][610];
}

enum State { INTRO, ASK, CORRECT, WON, FRIEND, AUDIENCE, TAKE, WRONG, BAD_DATA };
struct Question {
    const char *text,*answer[4];
    int correct;
};
static char database[65536];
static Question questions[3][512];
static int count[3],stage,order[4],right,shown,advice,vote[4],available;
static Question *current;
static State state;
static U seed;

// Split on the original control bytes in place. Reject incomplete tiers
// before choosing questions so malformed files cannot trap the random draw.
static bool parse(int size) {
    for(int &n:count) n=0;
    int p=0;
    while(p<size && database[p]!=20) {
        if(p+2>size || database[p++]!=16) return false;
        unsigned tier=database[p++]-5;
        if(tier>=3 || count[tier]>=512) return false;
        Question &q=questions[tier][count[tier]++];
        for(int i=0;i<5;i++) {
            int begin=p;
            while(p<size && Byte(database[p])>=32) p++;
            if(p==begin || p==size || database[p]!=(i==4?8:i+1)) return false;
            database[p++]=0;
            if(i) q.answer[i-1]=database+begin;
            else q.text=database+begin;
        }
        if(p==size || database[p]<1 || database[p]>4) return false;
        q.correct=database[p++]-1;
    }
    return p<size && count[0]>=5 && count[1]>=5 && count[2]>=5;
}
static int random_index(int n) {
    seed=seed*1664525u+1013904223u;
    return (seed>>8)%n;
}
static void next_question() {
    int tier=stage/5;
    ++stage;
    int at=random_index(count[tier]);
    current=&questions[tier][--count[tier]];
    Question tmp=questions[tier][at];
    questions[tier][at]=*current;
    *current=tmp;
    for(int i=0;i<4;i++) {
        int j=random_index(i+1);
        order[i]=order[j];
        order[j]=i;
    }
    for(int i=0;i<4;i++) if(order[i]==current->correct) right=i;
    shown=15;
    state=ASK;
}
static void audience() {
    int best=0;
    for(int i=0;i<16-stage;i+=2) {
        best=random_index(101);
        if(best>50) break;
    }
    int rest=100-best,remaining=shown&~(1<<right);
    for(int &v:vote) v=0;
    vote[right]=best;
    for(int i=0;i<4;i++) if(remaining&(1<<i)) {
        remaining^=1<<i;
        vote[i]=remaining?random_index(rest+1):rest;
        rest-=vote[i];
    }
}
static int prize() {
    if(state==WRONG) return stage>10?10:stage>5?5:0;
    return state==WON?15:stage-1;
}
static void key(int c) {
    if(c==13) {
        if(state==INTRO) {available=7; next_question();}
        else if(state==CORRECT) {if(stage==15) state=WON; else next_question();}
        else if(state==AUDIENCE || state==FRIEND) state=ASK;
        return;
    }
    if(state!=ASK) return;
    if(c==8) {state=TAKE;return;}
    if(c>='7' && c<='9') {
        int mask=1<<(c-'7');
        if(!(mask&available)) return;
        available^=mask;
        if(c=='7') shown=(1<<right)|(1<<((right+1+random_index(3))%4));
        if(c=='8') {
            do {
                advice=random_index(10)>=3+2*((stage-1)/5)?right:random_index(4);
            } while(!(shown&(1<<advice)));
            state=FRIEND;
        }
        if(c=='9') {audience();state=AUDIENCE;}
        return;
    }
    if(c>='a' && c<='d') c-=32;
    if(c>='A' && c<='D') c+='1'-'A';
    if(c>='1' && c<='4' && (shown&(1<<(c-'1'))))
        state=c-'1'==right?CORRECT:WRONG;
}
#ifndef QUIZ_HOST
static void text(int x,int y,const char *s,U ink=0) {
    for(;*s && x<=604;x+=6,s++) {
        const Byte *g=glyphs()+9*Byte(*s);
        for(int j=0;j<9;j++) for(int i=0;i<6;i++)
            if(g[j]&(1<<i)) frame[y+j][x+i]=ink;
    }
}
static void answer(int i,int y) {
    char prefix[]={char('A'+i),'.',0};
    text(10,y,prefix);
    text(30,y,current->answer[order[i]]);
}
static void draw() {
    static const U colors[]={0xffffbb,0xeeeeff,0xddffdd,0x00ff00,0xaaffff,
                             0xaaffff,0xbbffbb,0xff8888,0xff8888};
    static const char sums[][8]={"0","100","200","300","500","1000","2000","4000",
        "8000","16000","32000","64000","125000","250000","500000","1000000"};
    for(auto &row:frame) for(U &p:row) p=colors[state];
    if(state==INTRO) {
        text(10,10,CP("Кто хочет быть миллионером?"));
        text(10,25,CP("Версия 0.2"));
        text(10,70,CP("<ENTER> - начать игру"),0x770000);
        text(10,85,CP("<ESC> - выход"),0x770000);
        text(10,150,CP("(C) 2008 Андрей Михайлович aka Dron2004"));
    } else if(state==ASK) {
        text(10,10,current->text);
        for(int i=0;i<4;i++) if(shown&(1<<i)) answer(i,40+20*i);
        if(available&1) text(30,150,CP("<7> 50 на 50"));
        if(available&2) text(150,150,CP("<8> Звонок другу"));
        if(available&4) text(280,150,CP("<9> Подсказка зала"));
        if(!available) text(30,150,CP("<BACKSPACE> - забрать деньги и уйти"));
        text(430,130,CP("Вопрос на")); text(500,130,sums[stage]);
        text(430,150,CP("У вас")); text(500,150,sums[stage-1]);
    } else {
        if(state==CORRECT) text(10,10,CP("Да, это правильный ответ!"));
        if(state==WON) text(10,10,CP("Вы выиграли миллион!!!"));
        if(state==FRIEND) {
            char letter[]={char('A'+advice),0};
            text(10,10,CP("Друг советует вам ответ")); text(165,10,letter);
        }
        if(state==AUDIENCE) {
            text(10,10,CP("Мнение аудитории распределилось так:"));
            for(int i=0;i<4;i++) if(shown&(1<<i)) {
                int y=30+i*15,n=vote[i];
                char label[]={char('A'+i),':',0};
                char num[]={char('0'+n/100),char('0'+n/10%10),char('0'+n%10),0};
                text(10,y,CP("Ответ")); text(46,y,label);text(60,y,num);text(80,y,"%");
            }
        }
        if(state==TAKE) {
            text(10,10,CP("Вы забрали деньги и ушли. Ваш выигрыш составил:"));
            text(10,20,sums[prize()]);
        }
        if(state==WRONG) {
            text(10,10,CP("К сожалению, вы ошиблись... Правильный ответ -"));
            answer(right,25);
            text(10,50,CP("В результате вы выиграли:"));text(220,50,sums[prize()]);
        }
        if(state==BAD_DATA) text(10,10,"Missing or invalid APPDATA.DAT");
        text(10,150,state==CORRECT || state==FRIEND || state==AUDIENCE?
            CP("<ENTER> - продолжить"):CP("<ESC> - выход"));
    }
    present(610,175);
}
extern "C" int quiz_main() {
    long n=load_bounded("/KOLIBRIOS/GAMES/WHOWTBAM/APPDATA.DAT",database,sizeof database);
    if(n<=0 || !parse(n)) state=BAD_DATA;
    seed=clock_ticks();
    if(native_call(13,31,610|(175<<16),10|(10<<16),0)<0) return 1;
    static const char title[]="Кто хочет быть миллионером";
    native_call(13,35,(long)title,sizeof title-1,0);
    native_call(13,72,1,0,0);
    for(;;) {
        draw();
        long event=native_call(15,1|16|2048,-1,0,0);
        if(event<0 || (event&16)) break;
        if(event&1) {
            int k=key_event();
            if(k&0x8000) continue;
            int scan=k>>8;
            if(scan==1) break;
            key(scan==28 || scan==0x11c?13:scan==14?8:k&255);
        }
    }
    return 0;
}
#endif
