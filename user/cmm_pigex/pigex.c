// examples/pigex.c. The archive is supplied by the distribution volume.
// Only launch a native executable. The original i386 game is not bundled.
#include "../lib/kolibri.h"
#include "../lib/fs.h"

void main() {
    // Native temporary disks can also expose their root directly.
    bool partition=dir_exists("/tmp0/1");
    const char *dest=partition ? "/tmp0/1/pig" : "/tmp0/pig";
    const char *program=partition ? "/tmp0/1/pig/pig" : "/tmp0/pig/pig";
    if (!file_exists(program)) {
        if (!file_exists("/kolibrios/games/pig/pig.zip")) {
            notify("'Missing /kolibrios/games/pig/pig.zip' -E");
            return;
        }
        if (!partition && !dir_exists("/tmp0/")) {
            notify("'Create /tmp0 with TmpDisk first' -E");
            return;
        }
        if (!dir_exists(dest) && CreateDir(dest)) {
            notify("'Cannot create the PIG directory' -E");
            return;
        }
        long pid=RunProgram("/sys/UNZ",partition ?
            "-o /tmp0/1/pig -h /kolibrios/games/pig/pig.zip" :
            "-o /tmp0/pig -h /kolibrios/games/pig/pig.zip");
        if (pid<=0 || WaitProcess(pid)!=0) {
            notify("'Could not extract pig.zip' -E");
            return;
        }
    }
    char signature[8];
    if (ReadFile(0,8,#signature,program) ||
        strncmp(#signature,"K64APP01",8) || RunProgram(program,NULL)<0)
        notify("'PIG requires a native K64APP01 executable' -E");
}
