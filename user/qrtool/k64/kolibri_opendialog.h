#ifndef QR_KOLIBRI_OPENDIALOG_H
#define QR_KOLIBRI_OPENDIALOG_H
#include <clayer/dialog.h>
#include <limits.h>

/* Native ProcLib is loaded on demand by the picker. */
#define kolibri_proclib_init() ((void)0)

static open_dialog *qr_new_dialog(int mode,int x,int y,int w,int h)
{
    open_dialog *d=kolibri_new_open_dialog(mode,x,y,w,h);
    if (!d) exit(1);
    return d;
}
#define kolibri_new_open_dialog qr_new_dialog

static void qr_open(open_dialog *d)
{
    if (qr_file) {
        const char *file=qr_file;
        qr_file=NULL;
        if (strlen(file)>=sizeof(d->openfile_path)) {
            qr_error("FILE NAME TOO LONG");
            d->status=NOT_SUCCESS;
            return;
        }
        strcpy(d->openfile_path,file);
        d->status=SUCCESS;
    } else {
        if (!*d->dir_default_path) d->dir_default_path="/";
        if (OpenDialog_start(d)!=SUCCESS) return;
    }
    /* The stock loader stores the file length in a signed int and exits
       on read errors. Reject a missing file or bad size before loading. */
    ksys_bdfe_t info;
    if (_ksys_file_info(d->openfile_path,&info) || (info.attributes&16) ||
        !info.size || info.size>INT_MAX) {
        d->status=NOT_SUCCESS;
        qr_error("CANNOT OPEN IMAGE");
    }
}
#undef OpenDialog_start
#define OpenDialog_start qr_open
#endif
