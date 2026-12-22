#include "../lib/ipc.h"
#include "../lib/fs.h"

void main(char *param) {
    if (param && *param) {
        dword pid=0;
        while (*param) pid=pid*10+*param++-'0';
        byte msg[4077];
        for (int i=0;i<4077;i++) msg[i]=(byte)i;
        if (!SendIpcMessage(pid,#msg,4077)) SendIpcMessage(pid,"done",4);
        return;
    }

    dword self=(dword)cmm_call(10,1,0,0,0);
    addr block=malloc(131072);
    if (!block) return;
    addr p=(block+4095)&~4095UL;
    if (SendIpcMessage(self,"a",1)!=1 || SendIpcMessage(0x7fffffff,"a",1)!=4) return;
    if (IpcSetArea(p,17) || !IpcSetArea(p+1,40) || !cmm_call(10,43,p,24,0)) return;
    DSDWORD[p]=1;
    if (SendIpcMessage(self,"a",1)!=2) return;
    DSDWORD[p]=0;
    if (SendIpcMessage(self,"a",1) || SendIpcMessage(self,"b",1)!=3) return;
    SetEventMask(EVM_IPC);
    if (@WaitEventTimeout(2)!=evIPC || @WaitEventTimeout(2)!=evIPC) return;
    if (DSDWORD[p+4]!=17 || DSDWORD[p+8]!=self || ESDWORD[p+12]!=1 || DSBYTE[p+16]!='a') return;
    DSDWORD[p+4]=8;
    if (@WaitEventTimeout(1)!=0) return;

    if (IpcSetArea(p,65536) || SendIpcMessage(self,p+16,65521)!=3) return;
    for (int i=0;i<65520;i++) DSBYTE[p+16+i]=(byte)i;
    if (SendIpcMessage(self,p+16,65520) || DSDWORD[p+4]!=65536 || DSDWORD[p+12]!=65520) return;
    for (int i=0;i<65520;i++) if (DSBYTE[p+16+i]!=(byte)i) return;

    // Switching the same receiver back to the native TID layout.
    if (cmm_call(10,43,p,65536,0) || SendIpcMessage(self,"b",1)) return;
    if (DSDWORD[p+4]!=25 || DSQWORD[p+8]!=(qword)cmm_call(10,33,0,0,0) ||
        DSQWORD[p+16]!=1 || DSBYTE[p+24]!='b') return;
    if (IpcSetArea(0,0) || SendIpcMessage(self,"a",1)!=1 || IpcSetArea(p,65536)) return;

    int child=RunProgram("/PROGRAMS/IPCMM.BIN",itoa((int)self));
    if (child<=0) return;
    cmm_call(10,11,child,0,0);
    if (@WaitEventTimeout(200)!=evIPC || DSDWORD[p+4]!=4105) return;
    if (DSDWORD[p+8]!=(dword)child || DSDWORD[p+12]!=4077) return;
    for (int i=0;i<4077;i++) if (DSBYTE[p+16+i]!=(byte)i) return;
    // The second sender field straddles the page boundary.
    if (DSDWORD[p+4093]!=(dword)child || DSDWORD[p+4097]!=4 || DSDWORD[p+4101]!=0x656e6f64) return;
    free(block);
    if (SendIpcMessage(self,"a",1)!=1) return;
    SetEventMask(EVM_REDRAW);
    if (@WaitEventTimeout(1)==evReDraw) CreateFile(2,"OK","/IPC.OK");
}
