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
    Clipboard__CopyText("http://10.0.2.2:PORT/cancel.bin");
    CreateFile(2,"OK","/DLTEST.OK");
}
