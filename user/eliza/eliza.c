#include "rules.h"
extern long console_out(const char *, unsigned long);
extern long read_key(char *);

static void send(const char *s)
{
    unsigned n=0;
    while (s[n]) ++n;
    console_out(s,n);
}

static int eliza_match(const char *s, const char *key)
{
    int n=0;
    while (key[n] && s[n]==key[n]) ++n;
    return key[n] ? 0 : n;
}

static void reflect(const char *s)
{
    static const struct { char from[5], to[7]; } changes[] = {
        {"ARE","AM"}, {"WERE","WAS"}, {"YOUR","MY"}, {"YOU","I"},
        {"I'VE","YOU'VE"}, {"I'M","YOU'RE"}
    };
    while (*s) {
        unsigned i=0;
        for (;i<sizeof changes/sizeof *changes;i++) {
            int n=eliza_match(s,changes[i].from);
            if (n) {
                send(changes[i].to);
                s+=n;
                break;
            }
        }
        if (i==sizeof changes/sizeof *changes) console_out(s++,1);
    }
}

static int answer(char *s, int *page)
{
    for (char *p=s;*p;p++) if (*p>='a' && *p<='z') *p-='a'-'A';
    int group=29;
    for (; *s; s++) {
        for (unsigned i=0;i<sizeof rules/sizeof *rules;i++) {
            int n=eliza_match(s,rules[i].key);
            if (n) {
                group=rules[i].group;
                s+=n;
                goto found;
            }
        }
    }
found:
    if (!group) {
        send("Thanks for talking things over with Eliza, bye\n");
        return 0;
    }
    int index=pages[group-1][*page];
    if (index>0) {
        send(replies[index-1]);
        reflect(s);
    } else {
        send(replies[-index-1]);
        *page=(*page+1)%10;
    }
    send("\n");
    return 1;
}

int tool_main(const char *args)
{
    int page=0;
    char line[512];
    if (args && *args) {
        unsigned n=0;
        while (args[n] && n<sizeof line-1) { line[n]=args[n]; ++n; }
        line[n]=0;
        answer(line,&page);
        return 0;
    }
    send("--** Dr. Eliza **--\nType bye to leave.\nHI!  I'M ELIZA.  WHAT'S YOUR PROBLEM?\n");
    do {
        unsigned n=0;
        send("> ");
        for (;;) {
            char c;
            if (read_key(&c)!=1 || c==27) return 0;
            if (c=='\n' || c=='\r') break;
            if (c==8 && n) { --n; send("\b \b"); }
            if (c>=32 && n<sizeof line-1) {
                line[n++]=c;
                console_out(&c,1);
            }
        }
        line[n]=0;
        send("\n");
    } while (answer(line,&page));
    return 0;
}
