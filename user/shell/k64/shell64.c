/* Compile programs/system/shell/shell.c and all of its command and module
 * sources in the original single translation unit. This is the K64 side
 * of system/kolibri.c, which otherwise invokes i386 int 0x40. */
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <sys/ksys.h>
#include <conio.h>
#include <shell_api.h>
#undef con_printf
#undef NULL
#define getcwd sh_getcwd
#include "system/kolibri.h"

void kol_exit(void) { exit(0); }
void kol_sleep(unsigned d) { k64_call(10,4,d,0,0); }
unsigned kol_time_tick(void) { return _ksys_get_tick_count(); }
unsigned kol_system_mem(void) { return _ksys_get_full_ram(); }
unsigned kol_system_memfree(void) { return _ksys_get_ram_size(); }
unsigned kol_system_cpufreq(void) {
    unsigned hz = _ksys_get_cpu_clock();
    return hz < 100 ? 100 : hz;
}
unsigned kol_system_time_get(void) { return _ksys_get_time().val; }
unsigned kol_system_date_get(void) { return _ksys_get_date().val; }
unsigned kol_system_end(unsigned mode) { _ksys_shutdown(mode); return 1; }
void kol_get_kernel_ver(struct kernel_version *v) {
    memset(v,0,sizeof *v);
    _ksys_get_kernel_version((ksys_kernel_version_t *)v);
}
unsigned kol_key_control(void) { return _ksys_get_control_key_state(); }
void set_cwd(const char *dir) { _ksys_setcwd((char *)dir); }
int sh_getcwd(char *dir,unsigned n) { return _ksys_getcwd(dir,n); }
static int sh_mkdir(char *path) { return _ksys_mkdir(path); }
#define mkdir shell_mkdir
int (*shell_mkdir)(char *) = sh_mkdir;

int kol_process_kill_pid(unsigned pid) { return _ksys_kill_by_pid(pid); }
int kol_kill_process(unsigned slot) { _ksys_kill_by_slot(slot); return 0; }
unsigned kol_process_info(unsigned slot,char *buf) {
    /* ps, pkill and waitfor read these fields by offset, including the
     * state byte at +50. Never copy native thread records verbatim. */
    ksys_thread_t t;
    int last = _ksys_thread_info(&t,(int)slot);
    memset(buf,0,1024);
    buf[50] = KSYS_SLOT_STATE_FREE;
    if (last < 1) return slot;
    if (t.slot_state != KSYS_SLOT_STATE_FREE) {
        memcpy(buf,&t.cpu_usage,4);
        memcpy(buf+10,t.name,11);
        memcpy(buf+26,&t.memused,4);
        memcpy(buf+30,&t.pid,8);
        buf[50] = t.slot_state;
    }
    return last;
}

/* The packed 32-bit file request has two address slots. Keep full
 * pointers in the application, including module_program's argument
 * at word index two. Use the SDK's explicitly typed function 70 bridge. */
typedef struct {
    uintptr_t p00, p04, args, p12, p16;
    char p20;
    const char *p21;
} sh_request;
_Static_assert(offsetof(sh_request,args)==2*sizeof(uintptr_t),"program arguments");
_Static_assert(offsetof(kol_struct70,p21)==21,"original request prefix");
_Static_assert(offsetof(kol_struct_BDVK,p32)==32,"file size");
enum { sh_wire_bytes = offsetof(kol_struct70,p21)+sizeof(uint32_t) };
static int sh_remove_dir(const char *path) {
    long op = 15 | ((long)k64_file_encoding(path)<<33);
    return k64_call(11,op,(long)path,0,0)==0;
}

/* module_script checks the magic, queries the length, then reads the
 * entire script. Validate that one read before handing it to its fixed
 * command buffers. Binary copies, including copies of scripts, bypass
 * this path. */
static int script_info;
static const char *script_path;
static int valid_script(const char *p,size_t n) {
    if (n<4 || memcmp(p,"#SHS",4)) return 0;
    int line=0;
    for (size_t i=0;i<n;i++) {
        if (p[i]=='\n' || p[i]=='\r') line=0;
        else if (!p[i] || ++line>255) return 0;
    }
    return 1;
}

static int sh_file(sh_request *k) {
    ksys70_t req = {0};
    req.p00 = k->p00;
    req.p04 = k->p04;
    req.p12 = k->p12;
    req.p16 = k->p16;
    req.p21 = k->p21;
    if (k->p00 == 7) req.args = (const char *)k->args;
    if (k->p00 == 8) {
        ksys_bdfe_t info;
        if (!_ksys_file_get_info(k->p21,&info) && (info.attributes&16))
            return sh_remove_dir(k->p21) ? 0 : E_ACCESS;
    }
    if (k->p00 == 0 && k->p12 == 4) memset(req.buf16,0,4);
    ksys70_status_t r = _ksys70(&req);
    if (script_info) {
        script_info = 0;
        if (req.p00==5 && !r.status) script_path = req.p21;
    } else if (script_path) {
        int reading = req.p00==0 && req.p21==script_path;
        script_path = NULL;
        if (reading && !r.status && !valid_script(req.buf16,req.p12)) {
            printf("Invalid script or line longer than 255 bytes.\n\r");
            return E_PARAM;
        }
    }
    return r.status;
}

/* The original shell_api.h server protocol is distinct from the native
 * libshell client functions declared by the SDK header of the same name. */
enum { SHELL_OK, SHELL_EXIT, SHELL_PUTC, SHELL_PUTS, SHELL_GETC,
       SHELL_GETS, SHELL_CLS, SHELL_PID, SHELL_PING };
struct shell_shm_buffer {
    volatile uint8_t cmd;
    char data[16384-1-2*sizeof(uintptr_t)];
    struct { size_t written_bytes; char *str; } return_value;
};
static int sh_open(char *name,int mode,int n,struct shell_shm_buffer **out) {
    char *area;
    int size = _ksys_shm_open(name,mode,n,&area);
    if (area && size != sizeof **out) {
        _ksys_shm_close(name);
        area = NULL;
    }
    *out = (struct shell_shm_buffer *)area;
    return area ? sizeof (*out)->data : 0;
}

/* lsmod's pair of raw service list syscalls walked kernel pointers.
 * Native driver enumeration provides names, classes and instance counts. */
static int sh_drivers(void) {
    struct { uint32_t kind, count; char name[32]; } rows[40];
    long n = k64_call(13,104,(long)rows,sizeof rows,0);
    if (n < 0 || n > 40) return 0;
    printf("Name                             Class Instances\n\r");
    for (long i=0;i<n;i++) {
        rows[i].name[31] = 0;
        printf("%-32s %5u %u\n\r",rows[i].name,rows[i].kind,rows[i].count);
    }
    return 1;
}

/* The command editor's clipboard header initializes only the low bytes.
 * Publish full fields and keep the paste within its 255-byte limit. */
static int sh_copy(int n,char *slot) {
    uint32_t header[3] = {n, KSYS_CLIP_TEXT, KSYS_CLIP_CP866};
    memcpy(slot,header,sizeof header);
    return _ksys_clip_set(n,slot);
}
static char *sh_paste(int i,size_t room) {
    static char text[268];
    char *raw = _ksys_clip_get(i);
    text[0] = 0;
    if ((long)raw > 1) {
        uint32_t *header = (uint32_t *)raw;
        if (header[0]>12 && header[1]==KSYS_CLIP_TEXT && header[2]==KSYS_CLIP_CP866) {
            size_t n = strnlen(raw+12,room);
            memcpy(text,raw,12+n);
            text[0] = 1;
            text[12+n] = 0;
        }
        _ksys_free(raw);
    }
    return text;
}

extern char script_sign[];
static int sh_compare(const char *a,const char *b) {
    /* module_script reads four bytes into char buf[4] without a NUL. */
    if (b != script_sign) return strcmp(a,b);
    int result = memcmp(a,b,4);
    script_info = result == 0;
    return result;
}
static int con_printf(const char *fmt,...) {
    va_list ap;
    va_start(ap,fmt);
    int result = vprintf(fmt,ap);
    va_end(ap);
    return result;
}

int cmd_rmdir(char *);
#define cmd_rmdir(arg) sh_original_rmdir(arg)
int cmd_echo(char *);
#define cmd_echo(arg) sh_original_echo(arg)
#define strcmp sh_compare
#define _ksys_clip_set sh_copy
#define _ksys_clip_get(i) sh_paste(i,255-cmdLen)
#define kol_buffer_open sh_open
#define kol_file_70 sh_file
#define kol_struct70 sh_request
/* The startup check describes the on-wire i386 struct, never passed
 * directly to K64. Keep all other sizeof expressions native. */
#define sizeof(t) (__builtin_types_compatible_p(__typeof__(t),sh_request) ? sh_wire_bytes : sizeof(t))
/* The upstream code casts its buffer addresses to unsigned before
 * assignment. Widen unsigned in this KTCC translation unit only, after
 * defining all disk and system records at their ABI widths. KTCC folds
 * repeated long specifiers in existing unsigned long long declarations. */
#define unsigned unsigned long
_Static_assert(sizeof(unsigned)==sizeof(void *),"no address truncation");
#undef asm_inline
#define asm_inline(...) return sh_drivers()
#define AUTOBUILD 1
#ifndef LANG_RUS
#define LANG_ENG 1
#endif
#define main sh_main
#include "shell.c"
#undef main
#undef unsigned
#undef sizeof
#undef cmd_echo
#undef cmd_rmdir
#undef printf

/* The original absolute-path branch passes uninitialized temporary
 * storage to dir_check. Relative paths still use cmd_rmdir directly. */
int cmd_rmdir(char *path) {
    if (path && *path=='/') return sh_remove_dir(path);
    return sh_original_rmdir(path);
}

/* In cmd_echo, filename is uninitialized until an unquoted redirection
 * is found. Leave both file operations to the original command. */
int cmd_echo(char *text) {
    int quoted = 0;
    for (char *p=text;*p;p++) {
        if (*p=='"') quoted = !quoted;
        if (!quoted && *p=='>') {
            if (p==text || !p[1] || (p[1]=='>' && !p[2])) return FALSE;
            return sh_original_echo(text);
        }
    }
    size_t n = strlen(text);
    if (n>=2 && text[0]=='"' && text[n-1]=='"') {
        text[n-1] = 0;
        text++;
    }
    printf("%s\n\r",text);
    return TRUE;
}

int main(int argc,char **argv) {
    size_t n = 0;
    for (int i=1;i<argc;i++) n += strlen(argv[i])+(i>1);
    if (n>=sizeof cmdline || !argc || !argv[0] || !strchr(argv[0],'/')) return 1;
    return sh_main(argc,argv);
}
