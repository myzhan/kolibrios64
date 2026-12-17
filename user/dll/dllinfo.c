// Query exports and check explicit run-time imports through DLL.K64.
#include "coff-tools.h"
#include "dll.h"
extern long native_call(long,long,long,long,long);
extern long export_name(long,unsigned,char *);
#define PROC(op,a,b) native_call(10,op,(long)(a),(long)(b),0)
#define IMPORT(fn) __typeof__(&fn) fn=(void*)PROC(29,h,#fn); if((long)fn<=0) return 1
enum { MAX_GROUPS=16, MAX_NAMES=256 };
static DllModule modules[MAX_GROUPS+1];
static DllImport entries[MAX_NAMES+MAX_GROUPS];

static int usage(void) {
    print("dllinfo MODULE [SYMBOL ...] [-l MODULE [SYMBOL ...]] ...\n"
          "Lists exports or checks required symbols. Load trusted libraries only.\n"
          "Example: dllinfo charset version -l utils random\n");
    return 1;
}
static unsigned parse(const char *args) {
    int n=split_args(args);
    unsigned groups=0,used=0;
    for(int i=0;i<n;) {
        if(groups==MAX_GROUPS || same(paths[i],"-l") || paths[i][0]=='-') return 0;
        modules[groups].path=paths[i++];
        modules[groups++].imports=entries+used;
        while(i<n && !same(paths[i],"-l")) {
            if(used-(groups-1)>=MAX_NAMES) return 0;
            entries[used++].name=paths[i++];
        }
        used++;
        if(i<n && ++i==n) return 0;
    }
    return groups;
}
static int inspect(long h,unsigned groups) {
    IMPORT(dll_loadlib);
    IMPORT(dll_sym);
    IMPORT(dll_close);
    IMPORT(dll_load);
    IMPORT(dll_unload);
    int single=groups==1 && !entries[0].name;
    int rc=0;
    if(single) {
        modules[0].handle=dll_loadlib(modules[0].path);
        if(!modules[0].handle) rc=ERROR_LIBRARY_NOT_LOAD;
    } else rc=dll_load(modules);
    if(rc) {
        for(unsigned m=0;m<groups;m++) {
            if(modules[m].handle) return 1;
            for(DllImport *p=modules[m].imports;p->name;p++)
                if(p->address) return 1;
        }
        print(rc==ERROR_ENTRY_NOT_FOUND?"Missing export (0x101)\n":"Cannot load module (0x100)\n");
        return 1;
    }
    for(unsigned m=0;m<groups;m++) {
        long handle=modules[m].handle;
        print("Module "); print(modules[m].path); print("\n");
        DllImport *p=modules[m].imports;
        if(p->name) {
            for(;p->name;p++) {
                if(!p->address || p->address!=dll_sym(handle,p->name)) goto failed;
                print("Linked "); print(p->name); print("\n");
            }
        } else {
            for(unsigned i=0;i<MAX_NAMES;i++) {
                char name[64];
                long len=export_name(handle,i,name);
                if(len==-3) break;
                long address=PROC(24,handle,i);
                if(len<0 || address<=0 || (len && dll_sym(handle,name)!=(void*)address)) goto failed;
                char label[6]={'#','0'+i/100,'0'+i/10%10,'0'+i%10,' ',0};
                print(label); print(len?name:"(anonymous)"); print("\n");
            }
        }
    }
    goto done;
failed:
    print("Export verification failed\n");
    rc=1;
done:
    if(single) return dll_close(modules[0].handle)<0 || rc;
    dll_unload(modules);
    for(unsigned m=0;m<groups;m++) {
        if(modules[m].handle) return 1;
        for(DllImport *p=modules[m].imports;p->name;p++) if(p->address) return 1;
    }
    return rc;
}
int tool_main(const char *args) {
    unsigned groups=parse(args);
    if(!groups) return usage();
    long h=PROC(23,"/LIB/DLL.K64",0);
    if(h<=0) { print("Cannot load DLL.K64\n"); return 1; }
    int status=inspect(h,groups);
    PROC(25,h,0);
    return status;
}
