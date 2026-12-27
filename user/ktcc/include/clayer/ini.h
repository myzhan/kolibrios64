/* SPDX-License-Identifier: LGPL-2.1-or-later
   KTCC bindings to /LIB/LIBINI.K64. Link the client with -lini. */
#ifndef KOLIBRI_INI_H
#define KOLIBRI_INI_H

/* Callback strings are borrowed for the duration of the call.
   Return zero to stop enumeration, nonzero to continue. */
typedef int (*ini_section_callback)(const char *path, const char *section);
typedef int (*ini_key_callback)(const char *path, const char *section,
                                const char *key, const char *value);
int ini_enum_sections(const char *path, ini_section_callback callback);
int ini_enum_keys(const char *path, const char *section, ini_key_callback callback);

/* Size includes the terminator. A present key returns zero even if truncated.
   A missing key returns -1 and copies the default (NULL means empty). */
int ini_get_str(const char *path, const char *section, const char *key,
                char *buffer, unsigned size, const char *fallback);
int ini_get_int(const char *path, const char *section, const char *key, int fallback);
int ini_get_color(const char *path, const char *section, const char *key, int fallback);

/* Length excludes the terminator. Colors use 0xRRGGBB. */
int ini_set_str(const char *path, const char *section, const char *key,
                const char *text, unsigned length);
int ini_set_int(const char *path, const char *section, const char *key, int number);
int ini_set_color(const char *path, const char *section, const char *key, int rgb);

/* Return a scan code. The optional output receives Shift, Ctrl and Alt
   nibbles (low to high) only on success. Each is 0 none, 1 either side,
   2 both sides, 3 left or 4 right, as in KolibriOS function 66.4. */
int ini_get_shortcut(const char *path, const char *section, const char *key,
                     int fallback, unsigned *modifiers);
/* Return 0 when removed, 1 if absent and -1 on file error. */
int ini_del_section(const char *path, const char *section);

#endif
