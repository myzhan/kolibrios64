// SPDX-License-Identifier: LGPL-2.1-or-later
// Native SysV ABI for programs/develop/libraries/libs-dev/libini.
// Callback strings are valid until return. A zero callback result stops iteration.
typedef int (*Section)(const char *,const char *);
typedef int (*Key)(const char *,const char *,const char *,const char *);
int lib_init(void);
int version(void);
int ini_enum_sections(const char *,Section);
int ini_enum_keys(const char *,const char *,Key);
int ini_get_str(const char *,const char *,const char *,char *,unsigned,const char *);
int ini_get_int(const char *,const char *,const char *,int);
int ini_get_color(const char *,const char *,const char *,int);
int ini_set_str(const char *,const char *,const char *,const char *,unsigned);
int ini_set_int(const char *,const char *,const char *,int);
int ini_set_color(const char *,const char *,const char *,int);
int ini_get_shortcut(const char *,const char *,const char *,int,unsigned *);
int ini_del_section(const char *,const char *);
