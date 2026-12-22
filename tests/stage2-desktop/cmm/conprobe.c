#include "../lib/obj/console.h"
#include "../lib/list_box.h"
#include "../lib/fs.h"
#include "../lib/strings.h"
llist rows,copy;
char line[32],output[2048];
void main() {
    if (param[0]) {
        con_init stdcall (-1,-1,-1,-1,"Child");
        con_set_flags stdcall (0x1f);
        if (con_get_flags()!=0x1f || !con_gets(#line,sizeof(line))) return;
        con_printf stdcall ("%s %04X %d %% ",#param,0xbe,-90);
        con_write_asciiz stdcall (#line);
        for (int i=0;i<1200;i++) output[i]='x';
        con_write_string stdcall (#output,1200);
        con_exit stdcall (0);
        return;
    }
    rows.SetFont(8,16,0x90);
    rows.count=13;
    rows.SetSizes(10,20,100,60,20);
    if (rows.visible!=3 || rows.text_y!=2 || !rows.ProcessMouse(25,67) || rows.cur_y!=2) return;
    if (!rows.ProcessKey(SCAN_CODE_DOWN) || rows.cur_y!=3 || rows.first!=1) return;
    if (!rows.ProcessKey(SCAN_CODE_END) || rows.cur_y!=12 || rows.first!=10) return;
    if (!rows.MouseScroll(-1) || rows.first!=7) return;
    llist_copy(#copy,#rows);
    rows.ClearList();
    if (copy.count!=13 || !copy.KeyHome() || copy.first || copy.cur_y) return;
    long pid=cmm_call(10,10,(addr)"/PROGRAMS/CONPROBE.BIN",(addr)"child",0);
    if (pid<=0 || cmm_call(14,1,(addr)"ab\b\xd0\xaf\n",6,0)!=6) return;
    dword n=0;
    while (n<sizeof(output)) {
        long got=cmm_call(14,0,#output+n,sizeof(output)-n,0);
        if (got<=0) break;
        n+=(dword)got;
    }
    if (cmm_call(10,11,pid,0,0)<0) return;
    char prefix[]="\033[38;2;255;255;255;48;2;000;000;128mab\b\xd0\xaf\r\nchild 00BE -90 % a\xd0\xaf\n";
    dword start=sizeof(prefix)-1;
    if (n!=start+1204 || strncmp(#output,#prefix,start)) return;
    for (dword i=0;i<1200;i++) if (output[start+i]!='x') return;
    if (strncmp(#output+start+1200,"\033[0m",4)) return;
    CreateFile(2,"OK","/CON.OK");
}
