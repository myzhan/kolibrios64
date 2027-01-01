#ifndef KOLIBRI_MSGBOX_H
#define KOLIBRI_MSGBOX_H
#include <stdarg.h>
#include <sys/dll.h>

/* Original record prefix. The kernel allocates the worker stack. */
typedef void (*msgbox_callback)(void);
typedef struct {
    unsigned char retval, reserv;
    char texts[2048];
    /* Legacy clients pass &top_stack to mb_create. Native workers use
       a kernel stack, independent of this compatibility storage. */
    char msgbox_stack[1024];
    unsigned top_stack;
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

/* The original KTCC sample omits the final NULL. Supply it for ordinary
   calls, including calls that already have an explicit terminator. */
#define kolibri_new_msgbox(...) kolibri_new_msgbox(__VA_ARGS__,NULL)

/* Thread entry must reside in the application image. The module passes
   its state in RDI with a pointer to its worker in the first word. */
static void k64_msgbox_entry(void *state)
{
    __asm__ volatile("andq $-16, %%rsp; call *(%%rdi); mov $3, %%edi;"
                     "mov $10, %%eax; syscall; ud2" : : "D"(state) : "memory");
}

static int k64_msgbox_join(long tid)
{
    if (tid<=0 || tid==k64_call(10,33,0,0,0)) return -1;
    long owner;
    while ((owner=k64_call(10,36,tid,0,0))>=0) k64_call(10,4,1,0,0);
    return owner==-3 ? 0 : -1;
}

#ifdef K64_MSGBOX_DIRECT
/* Define before including this header and link with -lmsgbox. Pass a
   writable record (two status bytes followed by NUL-separated strings
   and a final empty string), its byte length and k64_msgbox_entry.
   Keep both records live through k64_msgbox_join(tid) after reinit.
   Launch the client as a GUI process. Workers in console-attached
   processes cannot attach an independent window. */
extern long mb_create(unsigned char *record, void (*entry)(void *), unsigned bytes);
extern int mb_reinit(unsigned char *record, unsigned bytes);
extern int mb_setfunctions(const msgbox_callback *actions, unsigned count);
#else
/* MSGBOX.K64 owns one dialog. Keep one binding across all translation
   units, including calls to mb_setfunctions which has no handle argument. */
typedef struct {
    msgbox *owner, *record;
    long tid;
    int registered;
} k64_msgbox_state;
__attribute__((weak)) k64_msgbox_state __k64_msgbox;

/* The upstream sample returns from main immediately. Its heap record
   remains live, but the normal process exit would kill the worker. */
static void k64_msgbox_exit(void)
{
    k64_msgbox_join(__k64_msgbox.tid);
}

static inline int kolibri_wait_msgbox(msgbox *box)
{
    k64_msgbox_state *s=&__k64_msgbox;
    if (!box || (box!=s->owner && box!=s->record) || k64_msgbox_join(s->tid)) return -1;
    int result=s->record->retval;
    int rc=_ksys_dlclose(s->owner->module);
    s->owner->module=NULL;
    s->owner->tid=s->tid=0;
    s->owner=s->record=NULL;
    return rc<0 ? -1 : result;
}

static inline unsigned k64_msgbox_count(msgbox_callback cb[],unsigned buttons,size_t bytes)
{
    /* MsgBox indexes by button number, so a NULL action may precede a
       non-NULL action. Keep these holes when the array bound is known.
       For a pointer only, follow the original header's terminator rule. */
    size_t slots=bytes/sizeof(msgbox_callback);
    if (slots>1) return slots>8 ? 8 : slots;
    unsigned n=0;
    if (!buttons || buttons>8) buttons=8;
    if (cb) while (n<buttons && cb[n]) n++;
    return n;
}

static inline long k64_msgbox_start(msgbox *box,msgbox_callback cb[],size_t bytes)
{
    k64_msgbox_state *s=&__k64_msgbox;
    if (!box) return -1;
    if (s->tid && (k64_call(10,36,s->tid,0,0)!=-3 || kolibri_wait_msgbox(s->owner)<0))
        return -1;
    if (!s->registered) {
        if (atexit(k64_msgbox_exit)) return -1;
        s->registered=1;
    }
    ksys_dll_t *lib=_ksys_dlopen("/LIB/MSGBOX.K64");
    if (!lib) return -1;
    unsigned size=2+sizeof(box->texts);
    long tid=-1;
    if (cb) {
        /* Install callbacks under the module's lock before the first event. */
        typedef long (*create_fn)(void *,void (*)(void *),unsigned,const msgbox_callback *,unsigned);
        create_fn create=(create_fn)_ksys_dlsym(lib,"mb_create_with_callbacks");
        if (create) tid=create(box,k64_msgbox_entry,size,cb,k64_msgbox_count(cb,box->buttons,bytes));
    } else {
        typedef long (*create_fn)(void *,void (*)(void *),unsigned);
        create_fn create=(create_fn)_ksys_dlsym(lib,"mb_create");
        if (create) tid=create(box,k64_msgbox_entry,size);
    }
    if (tid<=0) {
        _ksys_dlclose(lib);
        return -1;
    }
    s->record=s->owner=box;
    box->module=lib;
    box->tid=s->tid=tid;
    return tid;
}

static inline long kolibri_start_msgbox(msgbox *box,msgbox_callback cb[])
{
    return k64_msgbox_start(box,cb,0);
}
#define kolibri_start_msgbox(box,cb) k64_msgbox_start((box),(cb),sizeof(cb))

/* The 32-bit API passes a stack address and zero-terminated callback list.
   Adapt them to the native worker entry, bounded record and callback count. */
static inline void mb_create(msgbox *box,void *thread)
{
    (void)thread;
    kolibri_start_msgbox(box,NULL);
}

static inline void k64_msgbox_set(msgbox_callback *cb,size_t bytes)
{
    msgbox *owner=__k64_msgbox.owner;
    if (!owner) return;
    typedef int (*set_fn)(const msgbox_callback *,unsigned);
    set_fn set=(set_fn)_ksys_dlsym(owner->module,"mb_setfunctions");
    if (set) set(cb,k64_msgbox_count(cb,0,bytes));
}

static inline void mb_setfunctions(msgbox_callback *cb)
{
    k64_msgbox_set(cb,0);
}
#define mb_setfunctions(cb) k64_msgbox_set((cb),sizeof(cb))

static inline void mb_reinit(msgbox *box)
{
    msgbox *owner=__k64_msgbox.owner;
    if (!owner || !box) return;
    typedef int (*reinit_fn)(void *,unsigned);
    reinit_fn reinit=(reinit_fn)_ksys_dlsym(owner->module,"mb_reinit");
    if (reinit && !reinit(box,2+sizeof(box->texts))) __k64_msgbox.record=box;
}
#endif /* K64_MSGBOX_DIRECT */
#endif
