/* SysV AMD64 exports from /LIB/EXIF.K64. Directories and thumbnail bytes
 * borrow the caller's immutable JPEG buffer. Keep it alive while in use. */
#ifndef K64_EXIF_H
#define K64_EXIF_H
typedef struct {
    const unsigned char *p;
    unsigned n;
    int big;
} ExifSpan;
typedef struct {
    ExifSpan bytes;
    unsigned offset, count, next, group;
} ExifDirectory;

/* Resolve these symbols with PROCESS_LIBRARY_RESOLVE_NAME in a K64 client. */
#ifdef EXIF_CLIENT
#define EXIF_FN(name) static int (*name)
#else
#define EXIF_FN(name) int name
#endif
/* The added third argument bounds all TIFF reads. Returns -1 for a non-JPEG,
 * 0 for missing/malformed metadata and 1 for a usable root directory. */
EXIF_FN(exif_get_app1)(const unsigned char *, ExifDirectory *, unsigned long size);
/* Manufacturer-specific MakerNote and nested IFDs. Input may alias output.
 * Return 1 if found, otherwise 0 and an empty directory. */
EXIF_FN(exif_get_app2)(const ExifDirectory *, ExifDirectory *);
EXIF_FN(exif_get_child)(const ExifDirectory *, ExifDirectory *, unsigned tag);
/* Write a NUL-terminated description. The capacity includes the terminator.
 * Return the length written, or 0 and an empty string for a missing tag. */
EXIF_FN(exif_get_tag)(const ExifDirectory *, unsigned one_based, char *, unsigned capacity);
EXIF_FN(exif_get_tag_id)(const ExifDirectory *, unsigned tag, char *, unsigned capacity);
/* Safely interpret the 0x0201 offset and 0x0202 length together. */
EXIF_FN(exif_get_thumbnail)(const ExifDirectory *, ExifSpan *);
#undef EXIF_FN
#endif
