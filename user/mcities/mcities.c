// Native terminal adaptation of games/mcities by Alexander Bogomaz.
extern long console_out(const char *, unsigned long);
extern long read_key(unsigned char *);
extern const char *city_table(void);
enum { CITY_COUNT=10716 };
static unsigned char used[CITY_COUNT];
static char line[256];
static unsigned player, required_letter;

static unsigned city_length(const char *s) {
    unsigned n=0;
    while(s[n]) ++n;
    return n;
}

static void city_write(const char *s) {
    unsigned n=city_length(s);
    while(n) {
        long wrote=console_out(s,n);
        if(wrote<=0 || (unsigned long)wrote>n) return;
        n-=wrote;
        s+=wrote;
    }
}

static void normalize(unsigned char *s) {
    while(*s) {
        if(*s>='A' && *s<='Z') *s+='a'-'A';
        if((*s==0xd0 && s[1]==0x81) || (*s==0xd1 && s[1]==0x91)) {
            *s=0xd0; s[1]=0xb5; // ё and Ё count as е in the original game
        } else if(*s==0xd0 && s[1]>=0x90 && s[1]<=0xaf) {
            if(s[1]<0xa0) s[1]+=32;
            else { *s=0xd1; s[1]-=32; }
        }
        ++s;
    }
}

static unsigned letter(const char *s) {
    unsigned a=(unsigned char)*s;
    return a<128 ? a : a*256+(unsigned char)s[1];
}

static unsigned previous(unsigned n) {
    if(n) --n;
    while(n && (line[n]&0xc0)==0x80) --n;
    return n;
}

static unsigned following(unsigned pos) {
    ++pos;
    while((line[pos]&0xc0)==0x80) ++pos;
    return pos;
}

enum { MAX_INPUT=31 }; // con_gets(name,32) counted CP866 characters.

// TERM erases one complete scalar per backspace. Highlight the character
// under the insertion point while editing away from the end of the line.
static void repaint(unsigned old_count,unsigned pos) {
    char out[MAX_INPUT*5+9];
    unsigned i=0;
    while(i<old_count) out[i++]='\b';
    for(unsigned j=0;line[j];) {
        if(j==pos) {
            out[i++]=27; out[i++]='['; out[i++]='7'; out[i++]='m';
            unsigned end=following(pos);
            while(j<end) out[i++]=line[j++];
            out[i++]=27; out[i++]='['; out[i++]='0'; out[i++]='m';
        } else out[i++]=line[j++];
    }
    out[i]=0;
    city_write(out);
}

static int read_line(void) {
    unsigned n=0,pos=0,count=0,have=0,need=0;
    unsigned char key[4];
    line[0]=0;
    for(;;) {
        unsigned char c;
        if(read_key(&c)!=1 || c==4) return 0;
        unsigned old_count=count;
        if((c&0xc0)!=0x80) have=0;
        if(c=='\r'||c=='\n') {
            if(pos!=n) repaint(count,n);
            city_write("\n");
            return 1;
        }
        if(c==27) {
            n=pos=count=0;
            line[0]=0;
        } else if(c==1) pos=0;
        else if(c==2) pos=previous(pos);
        else if(c==5) pos=n;
        else if(c==6 && pos<n) pos=following(pos);
        else if(c==8 || c==127) {
            if(c==8) {
                if(!pos) continue;
                pos=previous(pos);
            } else if(pos==n) continue;
            unsigned end=following(pos);
            for(unsigned i=end;i<=n;i++) line[pos+i-end]=line[i];
            n-=end-pos;
            --count;
        } else if(c>=32 && count<MAX_INPUT) {
            if(!have) {
                if(c>=128 && (c<0xc2 || c>0xf4)) continue;
                need=c<128?1:c<0xe0?2:c<0xf0?3:4;
            } else if(have==1 && ((key[0]==0xe0 && c<0xa0) ||
                                  (key[0]==0xed && c>=0xa0) ||
                                  (key[0]==0xf0 && c<0x90) ||
                                  (key[0]==0xf4 && c>=0x90))) {
                have=0;
                continue;
            }
            key[have++]=c;
            if(have<need) continue;
            have=0;
            for(unsigned i=n+1;i>pos;i--) line[i+need-1]=line[i-1];
            for(unsigned i=0;i<need;i++) line[pos+i]=key[i];
            n+=need;
            pos+=need;
            ++count;
            if(pos==n) {
                city_write(line+pos-need);
                continue;
            }
        } else continue;
        repaint(old_count,pos);
    }
}

static void new_game(void) {
    for(unsigned i=0;i<CITY_COUNT;i++) used[i]=0;
    player=required_letter=0;
}

static void play(void) {
    char *s=line;
    while(*s==' ' || *s=='\t') ++s;
    unsigned n=city_length(s);
    while(n && (s[n-1]==' ' || s[n-1]=='\t')) --n;
    for(unsigned i=0;i<n;i++) line[i]=s[i];
    line[n]=0;
    if(!n) return;
    if(n==1 && line[0]=='*') { new_game(); city_write("\n\n"); return; }
    int list=n==1 && line[0]=='!';
    normalize((unsigned char *)line);
    if(!list && required_letter && letter(line)!=required_letter) {
        char expected[3]={(char)(required_letter>>8),(char)required_letter,0};
        city_write("Нужно назвать город на букву '");
        city_write(expected+(required_letter<256));
        city_write("'!\n");
        return;
    }
    const char *city=city_table();
    for(unsigned i=0;i<CITY_COUNT;i++) {
        unsigned len=city_length(city);
        if(list) {
            if(used[i]) {city_write(city); city_write("  ");}
        } else if(len==n) {
            unsigned j=0;
            while(j<n && line[j]==city[j]) ++j;
            if(j==n) {
                if(used[i]) {city_write("Этот город уже назывался!\n"); return;}
                used[i]=1;
                unsigned pos=previous(n);
                required_letter=letter(line+pos);
                if(pos && (required_letter==0xd18b || required_letter==0xd18c))
                    required_letter=letter(line+previous(pos));
                player^=1;
                return;
            }
        }
        city+=len+1;
    }
    city_write(list?"\n":"Не знаю такого города!\n");
}

int tool_main(const char *args) {
    new_game();
    city_write("mCities - игра в города. Версия 0.1.\nАвтор: Александр Богомаз aka Albom (albom85@yandex.ru)\n\n"
               "Управление:\nкоманда * - новая игра\nкоманда ! - список названных городов\n\n");
    for(;;) {
        city_write(player?"Игрок 2 > ":"Игрок 1 > ");
        if(args && *args) {
            unsigned n=city_length(args);
            if(n>=sizeof(line)) return 1;
            for(unsigned i=0;i<=n;i++) line[i]=args[i];
            args=0;
            city_write(line);
            city_write("\n");
        } else if(!read_line() || !line[0]) return 0;
        play();
    }
}
