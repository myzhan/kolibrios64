#ifndef KOLIBRI_MSGBOX_H
#define KOLIBRI_MSGBOX_H
#include <stdarg.h>
#include <sys/dll.h>

/* Original record prefix. The kernel allocates the worker stack. */
typedef void (*msgbox_callback)(void);
typedef struct {
    unsigned char retval, reserv;
    char texts[2048];
    unsigned buttons;
    long tid;
    ksys_dll_t *module;
} msgbox;

static inline msgbox *kolibri_new_msgbox(char *title,char *text,int def_but,...)
{
    if (!title || !text || def_but<0 || def_but>8) return NULL;
    msgbox *box = calloc(1,sizeof(*box));
    if (!box) return NULL;
    box->retval = def_but;
    size_t left = sizeof(box->texts);
    char *p = box->texts;
    va_list vl;
    va_start(vl,def_but);
    for (int i=0; ; i++) {
        char *s = i==0 ? title : i==1 ? text : va_arg(vl,char *);
        if (!s) break;
        if (i>=2 && (!*s || ++box->buttons>8)) goto bad;
        size_t len = strnlen(s,left);
        if (len+1>=left) goto bad;
        memcpy(p,s,len+1);
        p+=len+1;
        left-=len+1;
    }
    if (!box->buttons || def_but>box->buttons) goto bad;
    va_end(vl);
    return box;
bad:
    va_end(vl);
    free(box);
    return NULL;
}

/* Thread entry must reside in the application image. The module passes
   its state in RDI with a pointer to its worker in the first word. */
static void k64_msgbox_entry(void *state)
{
    __asm__ volatile("andq $-16, %%rsp; call *(%%rdi); mov $3, %%edi;"
                     "mov $10, %%eax; syscall; ud2" : : "D"(state) : "memory");
}

/* Buttons and callbacks have a NULL terminator. Keep the record and the
   application alive until kolibri_wait_msgbox has reaped the worker. */
static inline long kolibri_start_msgbox(msgbox *box,msgbox_callback cb[])
{
    if (!box || box->module) return -1;
    unsigned n=0;
    if (cb) while (n<box->buttons && cb[n]) n++;
    ksys_dll_t *lib = _ksys_dlopen("/LIB/MSGBOX.K64");
    if (!lib) return -1;
    typedef long (*create_fn)(void *,void (*)(void *),unsigned,const msgbox_callback *,unsigned);
    create_fn create = (create_fn)_ksys_dlsym(lib,"mb_create_with_callbacks");
    long tid = create ? create(box,k64_msgbox_entry,2+sizeof(box->texts),cb,n) : -1;
    if (tid<=0) {
        _ksys_dlclose(lib);
        return -1;
    }
    box->module=lib;
    box->tid=tid;
    return tid;
}

static inline int kolibri_wait_msgbox(msgbox *box)
{
    if (!box || !box->module || box->tid==k64_call(10,33,0,0,0)) return -1;
    long owner;
    while ((owner=k64_call(10,36,box->tid,0,0))>=0) k64_call(10,4,1,0,0);
    if (owner!=-3) return -1;
    int rc=_ksys_dlclose(box->module);
    box->module=NULL;
    box->tid=0;
    return rc<0 ? -1 : box->retval;
}
#endif
