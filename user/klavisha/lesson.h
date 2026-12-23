// Klavisha 0.95 uses 00 between lines, FE after lessons and FF at EOF.
typedef unsigned char Byte;
enum { LESSON_END=254, COURSE_END=255 };
static const Byte *course,*lesson,*line_start,*cursor,*lesson_end;
static unsigned current_line,total_lines,mistakes,typed,speed;
static unsigned long started;
static int complete;

static int valid_course(const Byte *bytes,long n) {
    if(n<2 || bytes[n-2]!=LESSON_END || bytes[n-1]!=COURSE_END) return 0;
    for(long i=0;i<n-1;i++) if(bytes[i]==COURSE_END) return 0;
    return 1;
}

static void begin_lesson(const Byte *p) {
    lesson=line_start=cursor=p;
    current_line=total_lines=1;
    while(*p!=LESSON_END) {
        if(!*p) total_lines++;
        p++;
    }
    lesson_end=p;
    complete=mistakes=typed=speed=started=0;
}

static void next_lesson(void) {
    const Byte *p=lesson_end+1;
    begin_lesson(*p==COURSE_END ? course : p);
}

static int type_key(int ch,unsigned long now) {
    if(complete || !ch) return 0;
    // The original displays the result on the keystroke after the last letter.
    if(cursor==lesson_end) {
        complete=1;
        return 1;
    }
    if(!typed && !mistakes) started=now;
    if(!*cursor && (ch==13 || ch==' ')) {
        line_start=++cursor;
        current_line++;
    } else if(ch==*cursor) {
        cursor++;
        if((cursor-line_start)*18+80>780) line_start=cursor-1;
    } else {
        mistakes++;
        return 1;
    }
    // Preserve the integer ticks-per-character calculation (100 Hz).
    unsigned long ticks=(now-started)/++typed;
    speed=6000/(ticks?ticks:1);
    return 1;
}
