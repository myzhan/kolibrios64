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

static int read_line(void) {
    unsigned n=0;
    for(;;) {
        unsigned char c;
        if(read_key(&c)!=1 || c==27 || c==4) return 0;
        if(c=='\r'||c=='\n') {
            line[n]=0;
            city_write("\n");
            return 1;
        }
        if(c==8 && n) {
            n=previous(n);
            city_write("\b \b");
        } else if(c>=32 && c!=127 && n<sizeof(line)-1) {
            line[n++]=c;
            console_out((const char *)&c,1);
        }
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
    city_write("mCities - игра в города. Версия 0.1.\nАвтор: Александр Богомаз aka Albom\n\n"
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
