/* AVRA serializes the AVR Studio COFF structs with fwrite. Keep native
 * types for the C runtime and for all records shared across modules. */
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "args.h"

/* The original external records use 32-bit long fields. The unused
 * _n_nptr[2] overlay of an 8-byte name is two i386 pointers. Use one
 * pointer to that array to keep exactly eight bytes on LP64. */
#pragma pack(push,1)
#define long int
#define _n_nptr (*_n_nptr)
#include "coff.c"
#undef _n_nptr
#undef long
#pragma pack(pop)

_Static_assert(sizeof(struct external_filehdr)==20, "AVR COFF file");
_Static_assert(sizeof(struct external_scnhdr)==40, "AVR COFF section");
_Static_assert(sizeof(struct lineno)==LINESZ, "AVR COFF line");
_Static_assert(sizeof(struct syment)==SYMESZ, "AVR COFF symbol");
_Static_assert(sizeof(union auxent)==SYMESZ, "AVR COFF auxiliary entry");
