/* Runtime bridge for the unchanged E80 frontend and Z80 interpreter. */
#include <stdio.h>
#include <clayer/msgbox.h>
#include "system/kolibri.h"

extern void kol_main(void);
char KOL_PATH[256], (*e80_param)[256];

void kol_screen_get_size(unsigned *width, unsigned *height)
{
    ksys_pos_t last = _ksys_screen_size();
    *width = last.x + 1;
    *height = last.y + 1;
}

void kol_wnd_define(unsigned x, unsigned y, unsigned w, unsigned h,
                    unsigned style, unsigned bg, char *title)
{
    /* The legacy height includes the title bar. */
    _ksys_create_window(x,y,w,h-kol_skin_height(),title,bg & 0xffffff,style >> 24);
}

/* The old msgbox.c builds the same packed text prefix as MSGBOX.K64.
   Give the native worker its own complete record, wait for it to close,
   and return the selected button through the original one-byte slot. */
static int create_box(char *record, char *legacy_stack)
{
    msgbox native = {0};
    memcpy(native.texts,record+2,1022);
    native.retval = 1;
    int choice = 0;
    if (kolibri_start_msgbox(&native,NULL) > 0)
        choice = kolibri_wait_msgbox(&native);
    record[0] = choice > 0 ? choice : 0;
    return choice;
}

static kol_struct_import message_exports[] = {{"mb_create",create_box},{NULL,NULL}};

kol_struct_import *kol_cofflib_load(const char *name)
{
    return !strcmp(name,"/sys/lib/Msgbox.obj") ? message_exports : NULL;
}

void *kol_cofflib_procload(kol_struct_import *lib, const char *name)
{
    return _ksys_dlsym(lib,name);
}

enum { HEADER=27, RAM=49152, SCR=6912 };
static unsigned char snapshot[HEADER+RAM];

static int report(const char *error)
{
    msgbox *box = kolibri_new_msgbox("e80", (char *)error, 1, "OK");
    if (box && kolibri_start_msgbox(box,NULL)>0) kolibri_wait_msgbox(box);
    free(box);
    return 0;
}

static int read_sna(const char *path)
{
    FILE *f = fopen(path,"rb");
    if (!f) return 0;
    int ok = fread(snapshot,1,sizeof(snapshot),f)==sizeof(snapshot) && fgetc(f)==EOF && !ferror(f);
    fclose(f);
    unsigned sp = snapshot[23] | (snapshot[24]<<8);
    return ok && sp>=0x4000 && sp<=0xfffe && snapshot[25]<=2 && snapshot[26]<=7;
}

static int save(const char *path, const void *data, size_t size)
{
    FILE *f = fopen(path,"wb");
    if (f) {
        size_t bytes = fwrite(data,1,size,f);
        if (!fclose(f) && bytes==size) return 1;
    }
    return report("Unable to write file");
}

int e80_transfer(const kol_struct70 *f, Z80Regs *regs, char *header, size_t capacity)
{
    /* Validate and stage a complete 48K snapshot before the first register
       changes. Likewise coalesce the original header + append when saving. */
    unsigned op=f->p00, length=f->p12;
    unsigned char *ram=regs->RAM+0x4000;
    if (length==HEADER && capacity==HEADER && !f->p04) {
        if (op==0) {
            if (!read_sna(f->p21)) return report("Invalid 48K SNA snapshot");
            memcpy(header,snapshot,HEADER);
        } else if (op==2) {
            memcpy(snapshot,header,HEADER);
        } else return 0;
        return 1;
    }
    if (length==RAM && capacity==HEADER && f->p04==HEADER) {
        if (op==0) {
            memcpy(ram,snapshot+HEADER,RAM);
            return 1;
        }
        if (op==3) {
            memcpy(snapshot+HEADER,ram,RAM);
            return save(f->p21,snapshot,sizeof(snapshot));
        }
    }
    /* E80 uses the display's memory address as p04 on create. A SCR file
       begins at offset zero and contains exactly the bitmap and attributes. */
    if (op==2 && length==SCR && f->p04==0x4000) return save(f->p21,ram,SCR);
    if (op==2 && !f->p04 && length==65536) return save(f->p21,regs->RAM,length);
    if (op==2 && !f->p04 && length==sizeof(*regs)) return save(f->p21,regs,length);
    return 0;
}

int main(int argc, char **argv)
{
    char param[256];
    /* kol_main appends "backup.sna" and "screen.scr" to this directory. */
    const char *slash = argc ? strrchr(argv[0],'/') : NULL;
    size_t prefix = slash ? slash-argv[0]+1 : 0;
    if (prefix+sizeof("backup.sna")>sizeof(KOL_PATH)) return 1;
    if (prefix) memcpy(KOL_PATH,argv[0],prefix);
    if (argc>1) {
        if (strlen(argv[1])>=sizeof(param)) return 1;
        strcpy(param,argv[1]);
        e80_param = &param;
    }
    kol_main();
    return 0;
}
