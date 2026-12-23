#include <assert.h>
#include <stdio.h>
#include "../../user/klavisha/lesson.h"

int main(void) {
    const Byte sample[]={'a',0,'b',254,'c',254,255};
    const Byte early[]={255,254,255};
    assert(!valid_course(sample,-1) && !valid_course(sample,1));
    assert(!valid_course(sample,sizeof sample-1) && !valid_course(early,sizeof early));
    assert(valid_course(sample,sizeof sample));
    course=sample;
    begin_lesson(course);
    assert(total_lines==2 && !type_key(0,50));
    type_key('x',100);
    assert(cursor==course && mistakes==1);
    type_key('a',125);
    type_key(' ',150);
    assert(current_line==2 && *line_start=='b');
    type_key('b',175);
    assert(speed==240 && !complete);
    type_key(13,180);
    assert(complete && !type_key('b',200) && mistakes==1);
    next_lesson();
    assert(*cursor=='c' && total_lines==1 && !complete && !mistakes && !speed);
    next_lesson();
    assert(cursor==course);
    type_key('a',200);
    type_key(13,200);
    assert(speed==6000 && current_line==2);
    Byte long_line[102]={0};
    for(int i=0;i<100;i++) long_line[i]='a';
    long_line[100]=254;
    long_line[101]=255;
    begin_lesson(long_line);
    for(int i=0;i<100;i++) {
        type_key('a',i);
        assert(cursor-line_start<40);
    }
    assert(typed==100 && cursor==lesson_end);
    puts("PASS Klavisha boundaries, wrap, line breaks, mistakes, speed and completion");
}
