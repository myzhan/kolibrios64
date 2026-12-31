#ifndef QR_KOLIBRI_LIBIMG_H
#define QR_KOLIBRI_LIBIMG_H
#include <clayer/libimg.h>

/* LibImg is linked as a static archive and loads its converters by
   signature. The stock Open handler dereferences both decodes immediately.
   If a converter rejects the file, release any first decode and return
   to the normal redraw path with an empty preview and an editable error. */
#define kolibri_libimg_init() ((void)0)
#define img_destroy(p) (img_destroy(p),(p)=NULL)
#define img_decode(data,size,flags) ({                                      \
    Image *image=img_decode(data,size,flags);                               \
    if (!image) {                                                            \
        free(data);                                                          \
        img_destroy(img1);                                                   \
        img_destroy(img1_grayscale);                                         \
        qr_error("IMAGE DECODE FAILED");                                     \
        return;                                                              \
    }                                                                        \
    image;                                                                   \
})

/* set_os_keyb_mode() is the only inline interrupt in qr_tool.c. */
#define __asm__
#define __volatile__(...) _ksys_set_key_input_mode(mode)
#endif
