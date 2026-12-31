#ifndef K64_IMPDEF_WINDOWS_H
#define K64_IMPDEF_WINDOWS_H
/* Private PE file layout for the original tiny_impdef. No Win32 process
 * API is needed. Use the K64 path limit with room to append ".def". */
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define MAX_PATH (PATH_MAX + 5)
#define IMAGE_DIRECTORY_ENTRY_EXPORT 0
typedef uint32_t DWORD;

typedef struct {
    uint8_t dos[60];
    DWORD e_lfanew;
} IMAGE_DOS_HEADER;

typedef struct {
    uint16_t Machine, NumberOfSections;
    DWORD TimeDateStamp, PointerToSymbolTable, NumberOfSymbols;
    uint16_t SizeOfOptionalHeader, Characteristics;
} IMAGE_FILE_HEADER;

typedef struct {
    DWORD VirtualAddress, Size;
} IMAGE_DATA_DIRECTORY;

typedef struct {
    uint8_t prefix[92];
    DWORD NumberOfRvaAndSizes;
    IMAGE_DATA_DIRECTORY DataDirectory[16];
} IMAGE_OPTIONAL_HEADER32;

typedef struct {
    uint8_t prefix[108];
    DWORD NumberOfRvaAndSizes;
    IMAGE_DATA_DIRECTORY DataDirectory[16];
} IMAGE_OPTIONAL_HEADER64;

typedef struct {
    uint8_t Name[8];
    DWORD VirtualSize, VirtualAddress, SizeOfRawData, PointerToRawData;
    DWORD PointerToRelocations, PointerToLinenumbers;
    uint16_t NumberOfRelocations, NumberOfLinenumbers;
    DWORD Characteristics;
} IMAGE_SECTION_HEADER;

typedef struct {
    DWORD Characteristics, TimeDateStamp;
    uint16_t MajorVersion, MinorVersion;
    DWORD Name, Base, NumberOfFunctions, NumberOfNames;
    DWORD AddressOfFunctions, AddressOfNames, AddressOfNameOrdinals;
} IMAGE_EXPORT_DIRECTORY;

_Static_assert(sizeof(IMAGE_DOS_HEADER)==64, "DOS header");
_Static_assert(sizeof(IMAGE_FILE_HEADER)==20, "COFF header");
_Static_assert(sizeof(IMAGE_OPTIONAL_HEADER32)==224, "PE32 optional header");
_Static_assert(sizeof(IMAGE_OPTIONAL_HEADER64)==240, "PE32+ optional header");
_Static_assert(sizeof(IMAGE_SECTION_HEADER)==40, "section header");
_Static_assert(sizeof(IMAGE_EXPORT_DIRECTORY)==40, "export directory");
_Static_assert(offsetof(IMAGE_EXPORT_DIRECTORY,AddressOfNames)==32, "name table RVA");
#endif
