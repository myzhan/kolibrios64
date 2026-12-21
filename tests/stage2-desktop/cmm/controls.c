#include "../lib/io.h"
#include "../lib/gui/checkbox.h"
#include "../lib/window.h"

window win=0;
checkbox mode;
checkbox locked;
void main() {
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
