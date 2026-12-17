#include <assert.h>
#include <stdio.h>
#include "../../user/common/file-scroll.h"
#include "../../user/kfm/icons.h"

static void check_icons(void) {
    char buf[8192];
    FILE *file=fopen("user/kfm/KFM.INI","rb");
    assert(file);
    size_t bytes=fread(buf,1,sizeof buf-1,file);
    assert(!ferror(file) && feof(file));
    fclose(file);
    buf[bytes]=0;
    parse_icons(buf);
    assert(file_icon("Read.Me.TXT")==3 && file_icon("Image.JpEg")==6);
    assert(file_icon("app.kex")==16 && file_icon("abc.skn")==17);
    assert(file_icon("txt")==2 && file_icon("foo.")==2 && file_icon("b.unknown")==2);
    char config[]="start\r\n<>icons_associations\r\n\r\ntxt 0018\r\nlog 12345\r\nbad 0A03\r\n"
                  "bin 000\r\nPNG\t0012\r\n<>end\r\npng 0001\r\n";
    parse_icons(config);
    assert(icon_count==1 && file_icon("picture.png")==12 && file_icon("doc.txt")==2);
    char truncated[]="<>icons_associations\nexe 0011\n";
    parse_icons(truncated);
    assert(file_icon("app.exe")==2);
}

int main(void) {
    check_icons();
    for(int rows=9;rows<=64;rows++) {
        for(int count=0;count<=2048;count+=7) {
            int h=rows*19;
            FileScroll s=file_scroll(h,rows,count,0);
            assert(s.length>=9 && s.travel+s.length==h && s.offset==0);
            assert(file_scroll_drag(s,-1)==0);
            assert(file_scroll_drag(s,h)==(count>rows?count-rows:0));
            int last=0;
            for(int i=0;i<=s.travel;i++) {
                int top=file_scroll_drag(s,i);
                assert(last<=top && top<=s.limit);
                last=top;
            }
            assert(file_scroll(h,rows,count,last).offset==s.travel);
        }
    }
    puts("PASS: KFM stock icon rules and file manager scroll limits");
}
