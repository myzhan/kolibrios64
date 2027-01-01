/* Direct native imports. The default clayer wrappers use dynamic lookup. */
#define K64_DIALOG_DIRECT
#define K64_MSGBOX_DIRECT
#include <clayer/dialog.h>
#include <clayer/msgbox.h>
#include <stdio.h>
#include <string.h>

static const char *events[64];
static unsigned used;
static volatile int callback;
static void right(void) { callback++; }
static void mark(const char *event) {
    if (used < sizeof(events)/sizeof(events[0])) events[used++] = event;
}
#define CALL(fn,...) (mark("CALL " #fn),fn(__VA_ARGS__))
#define DATA(name) (mark("DATA " #name),name)
static int failed(unsigned line) {
    FILE *out = fopen("/failed.log","wb");
    if (out) { fprintf(out,"failed line %u\n",line); fclose(out); }
    return 1;
}
#define CHECK(test) do { if (!(test)) return failed(__LINE__); } while (0)

static open_dialog file;
static color_dialog color;
static struct { unsigned size; char data[4]; } filter = {4,"TXT"};
static unsigned char first[] = "\1\0Original\0Pick\0OK\0";
static unsigned char replacement[] = "\1\0Replacement\0One\rTwo\0Left\0Right\0";
static msgbox_callback actions[] = {NULL, right};

int main(void) {
    CHECK(sizeof(Version_OpenDialog)==4 && sizeof(Version_ColorDialog)==4);
    CHECK(DATA(Version_OpenDialog)==0x10001 && DATA(Version_ColorDialog)==0x10001);

    file.mode = SELECT + 1;
    file.dir_default_path = "/test";
    CALL(OpenDialog_init,&file);
    CHECK(file.status==NOT_SUCCESS && !file.filename_area[0]);
    CHECK(CALL(OpenDialog_start,&file)==UNAVAILABLE && file.status==UNAVAILABLE);
    file.mode = OPEN;
    file.filter_area = (const od_filter *)&filter;
    filter.size = 3; /* missing terminator */
    CHECK(CALL(OpenDialog_start,&file)==UNAVAILABLE);
    filter.size = 4;
    CHECK(CALL(OpenDialog_start,&file)==SUCCESS && file.status==SUCCESS);
    CHECK(!strcmp(file.openfile_path,"/test/Example File.txt"));
    CHECK(!strcmp(file.filename_area,"Example File.txt") && !strcmp(file.opendir_path,"/test/"));

    color.history.count = 3;
    color.color_type = 1;
    CALL(ColorDialog_init,&color);
    CHECK(color.status==NOT_SUCCESS && !color.history.count);
    CHECK(CALL(ColorDialog_start,&color)==UNAVAILABLE && color.status==UNAVAILABLE);
    color.color_type = 0;
    color.history.count = 1;
    color.history.recent[0] = 0x445566;
    CHECK(CALL(ColorDialog_start,&color)==SUCCESS && color.status==SUCCESS);
    CHECK(color.color==0x12abff && color.history.count==2 &&
          color.history.recent[0]==color.color && color.history.recent[1]==0x445566);

    file.mode = SAVE;
    CHECK(CALL(OpenDialog_set_file_name,&file,"plain"));
    CHECK(!CALL(OpenDialog_set_file_ext,&file,"txt") && !strcmp(file.filename_area,"plain"));
    CHECK(CALL(OpenDialog_set_file_name,&file,"draft.old.dat"));
    CHECK(!CALL(OpenDialog_set_file_name,&file,"bad/name"));
    CHECK(!CALL(OpenDialog_set_file_ext,&file,"bad\\ext"));
    CHECK(!strcmp(file.filename_area,"draft.old.dat"));
    CHECK(CALL(OpenDialog_set_file_ext,&file,".txt") && !strcmp(file.filename_area,"draft.old.txt"));
    CHECK(CALL(OpenDialog_start,&file)==SUCCESS && !strcmp(file.openfile_path,"/test/draft.old.txt"));

    CHECK(CALL(ColorDialog_start,&color)==NOT_SUCCESS && color.status==NOT_SUCCESS);
    CHECK(color.color==0x12abff && color.history.count==2 &&
          color.history.recent[0]==color.color && color.history.recent[1]==0x445566);
    file.mode = SELECT;
    CHECK(CALL(OpenDialog_start,&file)==SUCCESS && !strcmp(file.openfile_path,"/test"));
    file.mode = OPEN;
    CHECK(CALL(OpenDialog_start,&file)==NOT_SUCCESS && !strcmp(file.openfile_path,"/test"));

    CHECK(CALL(mb_reinit,first,sizeof(first))==-1);
    CHECK(CALL(mb_setfunctions,actions,2)==-1);
    CHECK(CALL(mb_create,first,NULL,sizeof(first))==-1);
    CHECK(CALL(mb_create,first,k64_msgbox_entry,sizeof(first)-1)==-1);
    long tid = CALL(mb_create,first,k64_msgbox_entry,sizeof(first));
    CHECK(tid>0);
    CHECK(CALL(mb_create,first,k64_msgbox_entry,sizeof(first))==-1);
    CHECK(!CALL(mb_setfunctions,actions,2));
    CHECK(CALL(mb_setfunctions,NULL,2)==-1 && CALL(mb_setfunctions,actions,9)==-1);
    CHECK(!CALL(mb_reinit,replacement,sizeof(replacement)));
    CHECK(CALL(mb_reinit,first,2)==-1);
    CHECK(!k64_msgbox_join(tid) && callback==1 && replacement[0]==2 && first[0]==1);

    /* Creation resets the previous action list. Select the same button
       again with the keyboard, then close a third dialog with Esc. */
    replacement[0] = 2;
    memcpy(replacement+2,"Second pick",11);
    tid = CALL(mb_create,replacement,k64_msgbox_entry,sizeof(replacement));
    CHECK(tid>0 && !k64_msgbox_join(tid) && callback==1 && replacement[0]==2);
    tid = CALL(mb_create,first,k64_msgbox_entry,sizeof(first));
    CHECK(tid>0 && !k64_msgbox_join(tid) && !first[0] && callback==1);
    CHECK(CALL(mb_setfunctions,NULL,0)==-1);

    FILE *log = fopen("/calls.log","wb");
    CHECK(log);
    for (unsigned i=0;i<used;i++) CHECK(fprintf(log,"%s\n",events[i])>=0);
    CHECK(!fclose(log));
    return 0;
}
