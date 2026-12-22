#include "../lib/clipboard.h"
#include "../lib/fs.h"
void run_download(const char *args) {
    int pid=RunProgram("/PROGRAMS/DLCMM.BIN",args);
    if (pid<=0 || cmm_call(10,11,pid,0,0)<0) ExitProcess();
}
void main() {
    // An explicit empty output path must fail before opening a connection.
    run_download("-i http://10.0.2.2:PORT/invalid|");
    run_download("-i http://10.0.2.2:PORT/chunk.bin|/FIXED.BIN");
    run_download("-i http://10.0.2.2:PORT/short.bin|/FIXED.BIN");
    run_download("-i http://10.0.2.2:PORT/missing|/FIXED.BIN");
    run_download("-i http://10.0.2.2:PORT/dir/jump.bin");
    run_download("-e http://10.0.2.2:PORT/raw.bin");
    run_download("-i http://10.0.2.2:PORT/named");
    char path[]="/Downloads/1_taken.bin";
    CreateFile(3,"old","/Downloads/taken.bin");
    for (int i=1;i<=9;i++) {
        path[11]='0'+i;
        CreateFile(3,"old",#path);
    }
    run_download("-i http://10.0.2.2:PORT/ten");
    run_download("-es http://10.0.2.2:PORT/image-zip");
    run_download("-i http://10.0.2.2:PORT/archive");
    Clipboard__CopyText("http://10.0.2.2:PORT/cancel.bin");
    CreateFile(2,"OK","/DLTEST.OK");
}
