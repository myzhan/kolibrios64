#include "../lib/io.h"
#include "../lib/gui/checkbox.h"
#include "../lib/window.h"

window win=0;
checkbox mode;
checkbox locked;
bool io_ok;
bool check_io() {
    char file_name[]="U8TEST/中文.txt",partial[4];
    if (io.dir.make("U8TEST") || io.write(#file_name,"hello")) return false;
    if (io.file.write(2,2,"XY",#file_name) || io.file.read(1,3,#partial,#file_name)) return false;
    partial[3]=0;
    if (!streq(#partial,"eXY") || !streq(io.path.file(#file_name),"中文.txt")) return false;
    if (io.write("U8TEST/EMPTY","") || io.count("U8TEST")<2) return false;
    if (!io.dir.load("U8TEST",DIR_ONLYREAL,DIR_UTF8) || io.dir.count!=2) return false;
    int i=streq(io.dir.position(0),"中文.txt") ? 0 : 1;
    if (!streq(io.dir.position(i),"中文.txt") || !streq(io.dir.position(1-i),"EMPTY")) return false;
    if (io.dir.load("U8TEST/MISSING",DIR_ONLYREAL) || io.dir.count!=2 ||
        !streq(io.dir.position(i),"中文.txt") || io.dir.position(2)) return false;
    if (io.size("U8TEST")!=5 || io.count_files!=2 || io.count_dirs ||
        !streq(io.convert_size(),"5 B") || !streq(io.dir.position(i),"中文.txt")) return false;
    if (!io.set(#file_name,ATR_HIDDEN) || !(io.attributes(io.path.path(#file_name))&2) ||
        !io.set(#file_name,ATR_NOHIDDEN) || (io.attributes(io.path.path(#file_name))&2)) return false;
    io.FILES_SIZE=5UL<<30;
    if (!streq(io.convert_size(),"5 GB")) return false;
    io.dir.drop();
    addr buf=io.read(#file_name);
    if (!buf || buf!=io.buffer_data || io.FILES_SIZE!=5 || !streq(buf,"heXYo")) return false;
    free(buf);
    buf=io.read("U8TEST/EMPTY");
    if (!buf || io.FILES_SIZE || DSBYTE[buf]) return false;
    free(buf);
    if (io.write("U8TEST/BAD","KPCK") || io.readKPACK("U8TEST/BAD") ||
        io.FILES_SIZE || io.buffer_data) return false;
    if (io.dir.make("U8COPY") || !io.copy(#file_name,"U8COPY") ||
        !io.move("U8TEST/EMPTY","U8COPY")) return false;
    buf=io.read("U8COPY/中文.txt");
    if (!buf || !streq(buf,"heXYo")) return false;
    free(buf);
    if (io.read("U8TEST/EMPTY") || io.file.del("U8COPY/EMPTY")) return false;
    if (!io.copy("U8TEST","U8COPY") || io.size("U8COPY")!=14 ||
        io.count_files!=3 || io.count_dirs!=1 || !io.del("U8TEST") ||
        !io.move("U8COPY/U8TEST","/PROGRAMS")) return false;
    return io.del("U8COPY") && io.del("U8TEST");
}
void main() {
    io_ok=check_io();
    sc.get();
    mode.text="Enabled";
    locked.text="Disabled";
    locked.disabled=true;
    win.left=80;
    win.top=70;
    win.background=sc.work;
    win.onbutton=#button;
    win.ondraw=#paint;
    win.create();
}
void paint() {
    if (io_ok) DrawBar(20,160,20,10,0x315ac8);
    mode.draw(20,20);
    locked.draw(20,50);
    DrawCaptButton(20,80,120,25,42,0xcccccc,0,"Go");
    if (io.dir.load("SAMPLE",DIR_ONLYREAL) && io.dir.count==1)
        WriteText(20,130,0x90,0,io.dir.position(0));
}
void button(word id) {
    if (mode.click(id)) return;
    if (locked.click(id)) return;
    if (id==42 && mode.checked && !locked.checked) {
        io.run("/SYS/@RESHARE","daemon");
        DrawBar(180,30,80,40,0x123456);
    }
}
