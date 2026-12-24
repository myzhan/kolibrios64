#!/usr/bin/env python3
"""Run the default DL C-- controller with a synthetic 100 Hz clock, without QEMU."""
from pathlib import Path
import subprocess
import sys
import tempfile


ROOT = Path(__file__).resolve().parents[2]
PROBE = r'''
#include <assert.h>
#include <setjmp.h>
#include <string.h>

static jmp_buf exited;
static qword now, displayed;
static int reads, commits, releases;
byte silent, autoclose, speed_test, open_after, image_action, has_length;
dword phase, relay_kind, attempt;
qword total_read, start_ticks, speed_ticks, expected, relay_reader;
addr message;
char url[4096], explicit_path[4096], save_dir[4096], destination[4096], leaf_name[766];
char speed_url[1], proxy_address[1], downloading[1], speed_done[1], progress_text[1];
char proxy_label[1], open_button[1], dir_button[1], new_button[1], cancel_button[1];
char speed_button[1], start_button[1], speed_hint[1], speed_keys[1], save_label[1];
char check_text[1], auto_label[1];

qword dl_ticks(void) { return now; }
qword dl_refresh_deadline(void) { return now; }
qword dl_scale(qword v,qword f,qword d) { return (unsigned __int128)v*f/d; }
void dl_advance(void) { reads++; now++; total_read++; }
void dl_release(void) { releases++; }
void dl_exit(int status) { assert(status==1); longjmp(exited,1); }
long dl_mutate(dword op,const char *data,qword flags) {
    assert(op==DL_COMMIT);
    commits++;
    return 0;
}
long dl_stat(const char *p) { assert(0); }
dword dl_copy(char *dst,const char *src) { strcpy(dst,src); return strlen(src); }
int dl_relay_argument(const char *arg) { assert(0); }
void dl_relay_close(void) {}
void dl_relay_pump(void) { assert(0); }
void dl_unpack(void) { assert(0); }
void dl_open(void) { assert(0); }
void dl_view_image(void) { assert(0); }
int dl_scheme(void) { return 1; }
void dl_paint(void) { assert(0); }
void dl_present(void) { assert(0); }
void dl_box(int x,int y,int w,dword c,int h) {}
void dl_button(int x,const char *label) {}
void dl_path(const char *p) {}
void dl_text(int x,int y,dword c,addr text) {}
void dl_format_progress(qword rate,const char *prefix) { displayed=rate; }
const word clip_cp866_map[128]={[0]=0x410};
static DownloadNotice posted;
static int notices;
void dl_post_notice(const DownloadNotice *request) {
    assert(request->flags==4 && request->length<=137);
    memcpy(&posted,request,20+request->length);
    posted.text[posted.length]=0;
    notices++;
}

int main(void) {
    assert(!HandleParam("-i |file"));
    assert(HandleParam("-i http://host/file|file"));
    assert(silent && autoclose);
    phase=RECEIVING;
    start_ticks=~(qword)100;
    now=start_ticks+2499;
    // A busy socket can cross the absolute deadline inside a 32-read batch.
    if (!setjmp(exited)) {
        MonitorProgress();
        assert(0);
    }
    assert(reads==2 && releases==1 && now-start_ticks==2501);
    assert(OutputCommit()!=0 && !commits);
    assert(ChooseFreeName()!=0 && !attempt);
    now--;
    assert(!OutputCommit() && commits==1);
    silent=0;
    now+=5000;
    assert(!OutputCommit() && commits==2);

    ResetDownloadSpeed(now);
    total_read=(1UL<<32)+2048;
    now+=199;
    DrawStatus();
    assert(!displayed);
    now++;
    DrawStatus();
    assert(displayed==2097153);
    now+=300;
    total_read+=3072;
    DrawStatus();
    assert(displayed==1);
    now+=200;
    DrawStatus();
    assert(!displayed);
    ResetDownloadSpeed(now);
    total_read=2048;
    now+=200;
    DrawStatus();
    assert(displayed==1);

    phase=COMPLETE;
    speed_test=1;
    speed_ticks=start_ticks+400;
    total_read=32768;
    DrawStatus();
    assert(displayed==8);

    NotifyResult();
    assert(!notices);
    speed_test=0;
    strcpy(destination,"/Downloads/1_А中.txt");
    NotifyResult();
    assert(notices==1 && posted.icon==10);
    assert(!strcmp((char *)posted.text,"Download manager\nFile saved as /Downloads/1_\200?.txt"));
    memset(destination,'x',4000);
    strcpy(destination+4000,".zip");
    NotifyResult();
    assert(posted.length<256);
    phase=FAILED;
    message=(addr)"Disk full.";
    NotifyResult();
    assert(notices==2 && posted.icon==2);
    assert(!strcmp((char *)posted.text,"Download manager\nDisk full."));
    silent=1;
    NotifyResult();
    silent=0;
    relay_kind=1;
    NotifyResult();
    relay_kind=0;
    image_action='i';
    NotifyResult();
    assert(notices==2);
    return 0;
}
'''


def main():
    with tempfile.TemporaryDirectory() as tmp:
        source = Path(tmp) / 'dl.c'
        probe = Path(tmp) / 'probe'
        subprocess.run([sys.executable, '-B', ROOT / 'tools/cmm64.py',
                        ROOT / 'user/dl/dl.cmm', '--emit', 'c', '-o', source], check=True)
        with source.open('a') as out:
            out.write(PROBE)
        # Discard uncalled UI and kernel bindings in the translated app.
        strip = '-Wl,-dead_strip' if sys.platform == 'darwin' else '-Wl,--gc-sections'
        subprocess.run(['clang', '-O2', '-ffunction-sections', strip, source, '-o', probe],
                       check=True)
        subprocess.run([probe], check=True)
    print('PASS: DL hidden deadline, commit guard, rolling speed, final average and download notices')


if __name__ == '__main__':
    main()
