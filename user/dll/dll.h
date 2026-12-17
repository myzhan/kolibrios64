// SPDX-License-Identifier: GPL-2.0-or-later
// SysV AMD64 replacements for programs/develop/libraries/dll/dll.inc.
// Terminate each table with a zero record. Keep the names and addresses
// separate so the same table can be released and loaded again.
#pragma once
enum { ERROR_LIBRARY_NOT_LOAD=0x100, ERROR_ENTRY_NOT_FOUND=0x101 };
typedef struct { const char *name; void *address; } DllImport;
typedef struct { DllImport *imports; const char *path; long handle; } DllModule;

// A bare name maps to /LIB/NAME.K64. Absolute paths are passed verbatim.
// Returns zero on error. Only load trusted modules: the first export, if
// named lib_init, runs automatically. Keep the handle until the last use.
long dll_loadlib(const char *name);
void *dll_sym(long handle,const char *name);
int dll_link(long handle,DllImport *imports);
long dll_close(long handle);

// Pass zeroed handle/address fields. A failed load rolls back all modules
// acquired in this call. Successful loads require a matching dll_unload.
int dll_load(DllModule *table);
void dll_unload(DllModule *table);
