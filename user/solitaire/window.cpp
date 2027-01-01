// Native input and presentation for the original console Solitaire.
// The linked lists in rules.h own the game state. No second board is kept.
#include <stddef.h>

extern "C" {
long native_call(long,long,long,long,long);
int key_event();
int click_event();
void present(int,int);
const unsigned char *glyphs();
extern unsigned frame[] __attribute__((visibility("hidden")));
extern const char original_deal[] __attribute__((visibility("hidden")));
}

static const char *status;
static const char suits[]="SHDC";
static const char ranks[]="A23456789TJQK";

static int index_of(const char *s,char symbol) {
    for (int i=0;s[i];++i) if (s[i]==symbol) return i;
    return -1;
}

static int numeric_rank(const char *s) {
    return *s=='1'?10:*s-'0';
}

static bool spaces(char c) {
    return c==' ' || c=='\n' || c=='\t' || c=='\r';
}

static char take(const char *&p) {
    while (spaces(*p)) ++p;
    if (!*p) return 0;
    char c=*p++;
    return c>='a' && c<='z'?c-32:c;
}

static int read_rank(const char *&p,char rank[3]) {
    rank[0]=take(p);
    rank[1]=rank[2]=0;
    if (rank[0]=='1' && *p=='0') { rank[1]=*p++; return 10; }
    return index_of(ranks,rank[0])+1;
}

struct DealCard {
    char color,suit,rank[3];
    bool up;
};

struct Deck {
    DealCard items[52+7];
    int count,pos;

    // Validate all eight groups and the 52 distinct cards before the
    // upstream deal routines receive any nodes from the fixed pools.
    bool parse(const char *p) {
        count=0;
        unsigned long long seen=0;
        for (int group=0;group<=7;group++) {
            if (group) {
                for (int j=0;j<6;++j) if (take(p)!='*') return false;
                items[count++].color='*';
            }
            int size=group?group:24;
            for (int i=0;i<size;++i) {
                DealCard &c=items[count++];
                c.color=take(p);
                c.suit=take(p);
                int suit=index_of(suits,c.suit);
                int rank=read_rank(p,c.rank);
                if (suit<0 || !rank || c.color!="BRRB"[suit]) return false;
                unsigned long long bit=1ULL<<(13*suit+rank-1);
                if (seen&bit) return false;
                seen|=bit;
                c.up=group==0 || i==size-1;
                for (const char *q=c.up?"UP":"DOWN";*q;++q)
                    if (take(p)!=*q) return false;
            }
        }
        return !take(p);
    }
};
static Deck deck;

#include "rules.h"

static bool load_file(const char *arg) {
    static char file[4097],path[4096];
    int len=0;
    while (spaces(*arg)) ++arg;
    bool quoted=*arg=='"';
    if (quoted) ++arg;
    while (*arg && (quoted?*arg!='"':!spaces(*arg))) {
        if (len==4095) return false;
        path[len++]=*arg++;
    }
    if (quoted && *arg++!='"') return false;
    if (!len || take(arg)) return false;
    path[len]=0;
    long fd=native_call(4,(long)path,0,0,0);
    if (fd<0) return false;
    long n=0;
    while (n<4097) {
        long got=native_call(5,fd,(long)(file+n),4097-n,0);
        if (got<0) { n=-1; break; }
        if (!got) break;
        n+=got;
    }
    native_call(6,fd,0,0,0);
    if (n<=0 || n>4096) return false;
    for (int i=0;i<n;++i) if (!file[i]) return false;
    file[n]=0;
    return deck.parse(file);
}

static Card_Node *held,*focus;
static int source,selected,score;
static bool won;
static char operation,command[32];
static int typed;

static List_Node *column(int n) {
    List_Node *p=islem.board_head;
    while (--n) p=p->next;
    return p;
}
static Card_Node *last(Card_Node *p) {
    if (p) while (p->next) p=p->next;
    return p;
}
static void select_column(int n) {
    if (n<1 || n>7) return;
    selected=n;
    focus=last(column(n)->cards);
}
static void restart() {
    islem.create();
    select_column(1);
    score=0;
    won=false;
    held=NULL;
    operation=0;
    status="Choose any top card or a face-up run on the board.";
}

static void check_win() {
    islem.istopempty=!islem.top_head;
    islem.isboardempty=true;
    for (List_Node *p=islem.board_head;p;p=p->next)
        if (p->cards) islem.isboardempty=false;
    won=islem.istopempty && islem.isboardempty;
    if (won) status="YOU WIN!   Press R to play again.";
}

// Source 0 denotes the top list. Destination 0 selects a foundation.
// Dispatch only to the original operations, including their undo on failure.
static void move(Card_Node *card,int from,int to) {
    if (!card || !card->isup || (from==to && from!=0)) {
        status="Pick a face-up card and a different destination.";
        return;
    }
    if (!to && from && card->next) {
        status="Only the last board card can go to a foundation.";
        return;
    }
    List_Node *target;
    if (to) target=column(to);
    else {
        target=islem.foundation_head;
        for (int i=index_of(suits,card->suit);i>0;--i) target=target->next;
    }
    status="Wrong Movement!";
    if (from) {
        if (to) islem.BoardToBoard(from,to,card->color,card->suit,card->value);
        else islem.BoardToFoundation(from);
    } else {
        if (to) islem.TopToBoard(to,card->color,card->suit,card->value);
        else islem.TopToFoundation(card->color,card->suit,card->value);
    }
    for (Card_Node *p=target->cards;p;p=p->next) if (p==card) {
        score+=to?5:10;
        held=NULL;
        select_column(to?to:selected);
        check_win();
        return;
    }
}

static void collect() {
    if (held) move(held,source,0);
    else move(last(column(selected)->cards),selected,0);
}
static void pick(Card_Node *card,int from) {
    if (!card || !card->isup) return;
    held=card;
    source=from;
    status="Space places the selection. F collects a single card. Tab cancels.";
}
static void place() {
    if (!held) pick(focus,selected);
    else if (source==selected) { held=NULL; status="Selection cancelled."; }
    else move(held,source,selected);
}
static void select_run(bool up) {
    if (held || !focus) return;
    if (!up) {
        if (focus->next) focus=focus->next;
        return;
    }
    Card_Node *p=column(selected)->cards;
    while (p && p->next!=focus) p=p->next;
    if (p && p->isup) focus=p;
}

// Original choices 1..4 accept a single line in the original field order.
static void submit() {
    const char *p=command;
    int from=operation>='3'?take(p)-'0':0;
    int to=operation=='3'?take(p)-'0':0;
    status="Check the card and column numbers.";
    if (operation>='3' && (from<1 || from>7)) return;
    Card_Node *card=from?column(from)->cards:islem.top_head;
    if (operation=='4') card=last(card);
    else {
        char color=take(p),suit=take(p),rank[3];
        int value=read_rank(p,rank);
        while (card && (color!=card->color || suit!=card->suit || value!=card->value))
            card=card->next;
        if (operation=='2') to=take(p)-'0';
    }
    if ((operation=='2' || operation=='3') && (to<1 || to>7)) return;
    if (!card || take(p)) return;
    operation=0;
    move(card,from,to);
}

static bool key(int event) {
    int scan=(event>>8)&255;
    char c=(char)event;
    if (scan==1) return false;
    if (scan==15) { operation=0; held=NULL; status="Selection cancelled."; return true; }
    if (operation) {
        if (scan==28) submit();
        else if (scan==14 && typed) command[--typed]=0;
        else if (c>=32 && c<=126 && typed<31) {
            command[typed++]=c;
            command[typed]=0;
        }
        return true;
    }
    if (scan==10) return false;
    if (scan==19) restart();
    else if (!won) {
        if (scan==75) select_column(selected-1);
        if (scan==77) select_column(selected+1);
        if (scan==72 || scan==80) select_run(scan==72);
        if (scan==57) place();
        if (scan==31 && islem.top_head)
            pick(held && !source && held->next?held->next:islem.top_head,0);
        if (scan==33) collect();
        if (scan>=2 && scan<=5) {
            held=NULL;
            operation='0'+scan-1;
            typed=0;
            command[0]=0;
            status="Type the fields, then Enter. Tab cancels.";
        }
    }
    return true;
}

static constexpr int W=660,H=466,table=126,footer=392;
static constexpr unsigned white=0xfaffef,gold=0xffdd78,mint=0xbbe7ce;
static int spacing(Card_Node *p) {
    int n=0;
    while (p) { ++n; p=p->next; }
    return n<=9?24:192/(n-1);
}

static void click(int xy) {
    if (xy<0 || won || operation) return;
    int x=xy&65535,y=xy>>16;
    if (y>=30 && y<90 && x>=14 && x<434) {
        int n=(x-14)/35+12*((y-30)/30);
        Card_Node *p=islem.top_head;
        while (n-- && p) p=p->next;
        if (p) pick(p,0);
    } else if (y>=30 && y<90 && x>=450 && x<646) collect();
    else if (x>=15 && x<645 && y>=105 && y<footer) {
        select_column((x-15)/90+1);
        if (held) place();
        else if (y>=table) {
            Card_Node *p=column(selected)->cards;
            if (!p) return;
            int step=spacing(p),top=table;
            while (p->next && y>=top+step) { top+=step; p=p->next; }
            if (y<top+64 && p->isup) { focus=p; pick(p,selected); }
        }
    }
}

static void box(int x,int y,int w,int h,unsigned color) {
    for (int j=0;j<h;++j)
        for (int i=0;i<w;++i) frame[(y+j)*W+x+i]=color;
}
static void text(int x,int y,const char *s,unsigned ink,int scale=1) {
    const unsigned char *font=glyphs();
    for (;*s && x+6*scale<=W;++s,x+=6*scale) {
        const unsigned char *rows=font+(unsigned char)*s*9;
        for (int j=0;j<9;++j)
            for (int i=0;i<6;++i)
                if (rows[j]&(1<<i)) box(x+i*scale,y+j*scale,scale,scale,ink);
    }
}

static void face(int x,int y,int w,int h,Card_Node *p,bool selected) {
    unsigned edge=selected?gold:0x104637;
    box(x,y,w,h,edge);
    if (!p) { box(x+2,y+2,w-4,h-4,0x17503d); return; }
    if (!p->isup) {
        box(x+1,y+1,w-2,h-2,0x608aaa);
        for (int i=5;i<w-6;i+=7) box(x+i,y+5,3,3,0xb1d1e8);
        return;
    }
    unsigned ink=p->color=='R'?0xb6223e:0x192634;
    box(x+2,y+2,w-4,h-4,selected?0xffe8a3:white);
    char label[4]={ranks[p->value-1],p->suit,0,0};
    if (p->value==10) { label[0]='1'; label[1]='0'; label[2]=p->suit; }
    if (h<32) { text(x+7,y+8,label,ink); return; }
    text(x+6,y+2,label,ink);
    text(x+(w-(label[2]?36:24))/2,y+23,label,ink,2);
    if (h>=64) text(x+w-24,y+h-13,label,ink);
}

static void draw() {
    box(0,0,W,H,0x1a664e);
    box(0,0,W,99,0x104637);
    text(15,12,"TOP LIST    S to cycle, or click a card",mint);
    text(450,12,"FOUNDATIONS",mint);
    char number[12]={};
    int n=score,i=11;
    do { number[--i]='0'+n%10; n/=10; } while (n);
    text(566,12,"Score",mint);
    text(604,12,number+i,gold);
    i=0;
    for (Card_Node *p=islem.top_head;p;p=p->next,++i)
        face(14+35*(i%12),30+30*(i/12),32,27,p,p==held);
    i=0;
    for (List_Node *p=islem.foundation_head;p;p=p->next,++i) {
        int x=450+49*i;
        face(x,30,46,57,last(p->cards),false);
        if (!p->cards) {
            char suit[2]={suits[i],0};
            text(x+17,49,suit,mint,2);
        }
    }
    for (List_Node *pile=islem.board_head;pile;pile=pile->next) {
        int x=15+(pile->listno-1)*90,y=table;
        char label[2]={char('0'+pile->listno),0};
        bool active=selected==pile->listno;
        box(x,106,84,15,active?gold:0x16503f);
        text(x+39,109,label,active?0x104637:mint);
        int step=spacing(pile->cards);
        if (!pile->cards) face(x,y,84,64,NULL,active);
        bool highlight=false;
        for (Card_Node *p=pile->cards;p;p=p->next,y+=step) {
            if (p==(held?held:focus)) highlight=true;
            face(x,y,84,64,p,highlight);
        }
    }
    box(0,footer,W,H-footer,0x0d392e);
    text(15,403,status,won?gold:white);
    if (operation) {
        const char *hint=operation=='1'?"1  Top to foundation:  color suit rank":
            operation=='2'?"2  Top to board:  color suit rank destination":
            operation=='3'?"3  Board to board:  source destination color suit rank":
            "4  Board to foundation:  source";
        text(15,423,hint,mint);
        text(15,442,">",gold);
        text(29,442,command,gold);
    } else {
        text(15,423,"Arrows select   Space pick/place   F collect   Tab cancel   R restart   Esc quit",mint);
        text(15,442,"1 Top to foundation   2 Top to board   3 Board to board   4 Board to foundation",mint);
    }
    present(W,H);
}

extern "C" void solitaire_main(const char *arg) {
    if (arg && *arg && !load_file(arg)) {
        box(0,0,W,H,0x104637);
        text(20,40,"Cannot open the deal or the cards are invalid.",white);
        text(20,65,"Press R for the original deal or Esc to quit.",gold);
        present(W,H);
        for (;;) {
            if (native_call(15,1,-1,0,0)<0) return;
            int scan=(key_event()>>8)&255;
            if (scan==1) return;
            if (scan==19) break;
        }
        arg=NULL;
    }
    if ((!arg || !*arg) && !deck.parse(original_deal)) return;
    restart();
    for (;;) {
        draw();
        long event=native_call(15,1|2|2048,-1,0,0);
        if (event<0 || ((event&1) && !key(key_event()))) return;
        if (event&2) click(click_event());
    }
}
