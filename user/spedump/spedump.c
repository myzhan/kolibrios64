/* Inspect the Stripped PE layout defined in the original KolibriOS pe.inc. */
typedef unsigned char byte;
typedef unsigned int u32;
typedef __SIZE_TYPE__ size_t;

extern int spe_write(const char *text, size_t count);

enum { HEADER_BYTES = 36, DIRECTORY_BYTES = 8, SECTION_BYTES = 28 };
enum { IMPORT_BYTES = 20, EXPORT_BYTES = 40 };

struct span {
    const byte *data;
    size_t size;
};

struct image {
    const byte *data;
    const byte *sections;
    u32 header_size;
    u32 section_count;
    u32 directory_count;
};

struct field {
    const char *label;
    byte offset;
    byte size;
};

static const struct field header_fields[] = {
    {"Signature", 0, 2}, {"Characteristics", 2, 2},
    {"AddressOfEntryPoint", 4, 4}, {"ImageBase", 8, 4},
    {"SectionAlignmentLog", 12, 1}, {"FileAlignmentLog", 13, 1},
    {"MajorOSVersion", 14, 1}, {"MinorOSVersion", 15, 1},
    {"SizeOfImage", 16, 4}, {"SizeOfStackReserve", 20, 4},
    {"SizeOfHeapReserve", 24, 4}, {"SizeOfHeaders", 28, 4},
    {"Subsystem", 32, 1}, {"NumberOfRvaAndSizes", 33, 1},
    {"NumberOfSections", 34, 2},
};

static const struct field section_fields[] = {
    {"VirtualSize", 8, 4}, {"VirtualAddress", 12, 4},
    {"SizeOfRawData", 16, 4}, {"PointerToRawData", 20, 4},
    {"Flags", 24, 4},
};

static const struct field export_fields[] = {
    {"Characteristics", 0, 4}, {"TimeDateStamp", 4, 4},
    {"MajorVersion", 8, 2}, {"MinorVersion", 10, 2},
    {"Base", 16, 4}, {"NumberOfFunctions", 20, 4}, {"NumberOfNames", 24, 4},
    {"AddressOfFunctions", 28, 4}, {"AddressOfNames", 32, 4},
    {"AddressOfNameOrdinals", 36, 4},
};

static u32 little_endian(const byte *data, size_t size)
{
    u32 value = 0;
    for (size_t i = 0; i < size; ++i)
        value |= (u32)data[i] << (i * 8);
    return value;
}

static u32 spe_word(const byte *data)
{
    return little_endian(data, 2);
}

static u32 spe_dword(const byte *data)
{
    return little_endian(data, 4);
}

static size_t string_length(const char *value)
{
    size_t length = 0;
    while (value[length])
        ++length;
    return length;
}

static void text(const char *value)
{
    spe_write(value, string_length(value));
}

static void hex(u32 value)
{
    static const char digits[] = "0123456789ABCDEF";
    char buffer[8];
    size_t start = sizeof(buffer);
    do {
        buffer[--start] = digits[value & 15];
        value >>= 4;
    } while (value);
    spe_write(buffer + start, sizeof(buffer) - start);
}

static void field(const char *label, u32 value)
{
    text("  ");
    text(label);
    text(" = ");
    hex(value);
    text("\n");
}

static void fields(const byte *data, const struct field *list, size_t count)
{
    for (size_t i = 0; i < count; ++i)
        field(list[i].label, little_endian(data + list[i].offset, list[i].size));
}

#define ARRAY_LEN(a) (sizeof(a) / sizeof((a)[0]))

static void display_name(const byte *name, size_t length)
{
    char chunk[64];
    while (length) {
        size_t count = length < sizeof(chunk) ? length : sizeof(chunk);
        for (size_t i = 0; i < count; ++i)
            chunk[i] = name[i] >= 32 && name[i] < 127 ? (char)name[i] : '?';
        spe_write(chunk, count);
        name += count;
        length -= count;
    }
}

void spe_show_path(const char *path)
{
    text("\nDump of \"");
    display_name((const byte *)path, string_length(path));
    text("\"\n");
}

static int validate(struct image *image, const byte *data, size_t size)
{
    if (size < HEADER_BYTES || spe_word(data) != 0x4503)
        return 0;
    size_t sections_offset = HEADER_BYTES + data[33] * DIRECTORY_BYTES;
    u32 section_count = spe_word(data + 34);
    u32 header_size = spe_dword(data + 28);
    if (sections_offset + (size_t)section_count * SECTION_BYTES > header_size ||
        header_size > size)
        return 0;
    image->data = data;
    image->sections = data + sections_offset;
    image->header_size = header_size;
    image->section_count = section_count;
    image->directory_count = data[33];
    for (u32 i = 0; i < section_count; ++i) {
        const byte *entry = image->sections + i * SECTION_BYTES;
        u32 bytes = spe_dword(entry + 16);
        u32 offset = spe_dword(entry + 20);
        if (bytes && (offset > size || bytes > size - offset))
            return 0;
    }
    return 1;
}

static struct span rva_span(const struct image *image, u32 rva)
{
    if (rva < image->header_size)
        return (struct span){image->data + rva, image->header_size - rva};
    for (u32 i = 0; i < image->section_count; ++i) {
        const byte *entry = image->sections + i * SECTION_BYTES;
        u32 start = spe_dword(entry + 12);
        u32 bytes = spe_dword(entry + 16);
        if (rva >= start && rva - start < bytes) {
            u32 within = rva - start;
            size_t offset = (size_t)spe_dword(entry + 20) + within;
            return (struct span){image->data + offset, bytes - within};
        }
    }
    return (struct span){0, 0};
}

static int image_name(const struct image *image, u32 rva, size_t skip)
{
    if (!rva)
        return 0;
    struct span name = rva_span(image, rva);
    for (size_t i = skip; i < name.size; ++i) {
        if (!name.data[i]) {
            display_name(name.data + skip, i - skip);
            text("\n");
            return 1;
        }
    }
    return 0;
}

static int import_symbols(const struct image *image, u32 rva)
{
    if (!rva)
        return 0;
    struct span thunks = rva_span(image, rva);
    while (thunks.size >= 4) {
        u32 value = spe_dword(thunks.data);
        if (!value)
            return 1;
        text("    ");
        if (value & 0x80000000u) {
            text("Ordinal ");
            hex(value & 0xffffu);
            text("\n");
        } else if (!image_name(image, value, 2)) {
            return 0;
        }
        thunks.data += 4;
        thunks.size -= 4;
    }
    return 0;
}

static int imports(const struct image *image, struct span directory)
{
    text("\nImports\n-------\n");
    while (directory.size >= IMPORT_BYTES) {
        const byte *entry = directory.data;
        u32 name = spe_dword(entry + 12);
        if (!name)
            return 1;
        u32 lookup = spe_dword(entry);
        u32 first = spe_dword(entry + 16);
        field("OriginalFirstThunk", lookup);
        field("TimeDateStamp", spe_dword(entry + 4));
        field("ForwarderChain", spe_dword(entry + 8));
        text("  Name = ");
        if (!image_name(image, name, 0))
            return 0;
        field("FirstThunk", first);
        if (!import_symbols(image, lookup ? lookup : first))
            return 0;
        directory.data += IMPORT_BYTES;
        directory.size -= IMPORT_BYTES;
    }
    return 0;
}

static int exports(const struct image *image, struct span directory)
{
    if (directory.size < EXPORT_BYTES)
        return 0;
    const byte *entry = directory.data;
    text("\nExports\n-------\n");
    text("  Name = ");
    if (!image_name(image, spe_dword(entry + 12), 0))
        return 0;
    fields(entry, export_fields, ARRAY_LEN(export_fields));
    u32 count = spe_dword(entry + 24);
    if (!count)
        return 1;
    u32 names_rva = spe_dword(entry + 32);
    struct span names = rva_span(image, names_rva);
    if (!names_rva || count > names.size / 4)
        return 0;
    for (u32 i = 0; i < count; ++i) {
        text("    ");
        if (!image_name(image, spe_dword(names.data + (size_t)i * 4), 0))
            return 0;
    }
    return 1;
}

int spe_dump(const byte *data, size_t size)
{
    struct image image;
    if (!validate(&image, data, size))
        return 1;
    text("\nFile header\n-----------\n");
    fields(data, header_fields, ARRAY_LEN(header_fields));
    for (u32 i = 0; i < image.section_count; ++i) {
        const byte *entry = image.sections + i * SECTION_BYTES;
        size_t length = 0;
        while (length < 8 && entry[length])
            ++length;
        text("\nSection #");
        hex(i + 1);
        text("\n-----------\n  Name = ");
        display_name(entry, length);
        text("\n");
        fields(entry, section_fields, ARRAY_LEN(section_fields));
    }
    for (u32 i = 0; i < image.directory_count && i < 2; ++i) {
        const byte *entry = data + HEADER_BYTES + i * DIRECTORY_BYTES;
        u32 rva = spe_dword(entry);
        if (!rva)
            continue;
        struct span directory = rva_span(&image, rva);
        u32 bytes = spe_dword(entry + 4);
        if (bytes && directory.size > bytes)
            directory.size = bytes;
        if (!(i ? exports(&image, directory) : imports(&image, directory)))
            return 1;
    }
    return 0;
}
