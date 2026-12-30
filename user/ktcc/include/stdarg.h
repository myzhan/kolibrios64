#ifndef _STDARG_H
#define _STDARG_H

//This should be in sync with the declaration on our lib/libtcc1.c
/* GCC compatible definition of va_list. */
#if defined(__TINYC__) && defined(__has_builtin)
#if __has_builtin(__builtin_va_arg)
#define __KTCC_VA_LIST
#endif
#endif
/* The SysV register save layout is independent of caller packing. */
#pragma pack(push,8)
typedef struct {
    unsigned int gp_offset;
    unsigned int fp_offset;
    union {
        unsigned int overflow_offset;
        char *overflow_arg_area;
    };
    char *reg_save_area;
} __ktcc_va_layout;
#pragma pack(pop)

#ifdef __KTCC_VA_LIST
typedef struct __va_list_tag __va_list_struct;
typedef __builtin_va_list va_list;
_Static_assert(sizeof(va_list) == sizeof(__ktcc_va_layout) &&
               __alignof__(va_list) == __alignof__(__ktcc_va_layout),
               "va_list does not match the SysV runtime");
#else
typedef __ktcc_va_layout __va_list_struct;
typedef __va_list_struct va_list[1];
#endif

void __va_start(__va_list_struct *ap, void *fp);
void *__va_arg(__va_list_struct *ap, int arg_type, int size, int align);

#define va_start(ap, last) __va_start(ap, __builtin_frame_address(0))
#ifdef __KTCC_VA_LIST
#undef __KTCC_VA_LIST
#define va_arg(ap, type) __builtin_va_arg(ap, type)
#else
#define va_arg(ap, type)                                                \
    (*(type *)(__va_arg(ap, __builtin_va_arg_types(type), sizeof(type), __alignof__(type))))
#endif
#define va_copy(dest, src) (*(dest) = *(src))
#define va_end(ap)

/* fix a buggy dependency on GCC in libio.h */
typedef va_list __gnuc_va_list;
#define _VA_LIST_DEFINED

#endif /* _STDARG_H */
