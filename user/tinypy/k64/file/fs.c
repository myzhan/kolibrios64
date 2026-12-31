/* Native KTCC implementation of TinyPy's KolibriOS std_modules/file/fs.c.
 * TinyPy copyright (c) 2008 Phil Hassey. See the original LICENSE.txt.
 * Keep pointers in TP_DATA, never in a TinyPy number or a 32-bit request. */
#include "tinypy.h"
#include <limits.h>

typedef struct {
    FILE *stream;
    char mode;
} tp_file_handle;
enum { TP_FILE_MAGIC = 0x46494c45 };

static void tp_file_release(TP, tp_obj data) {
    tp_file_handle *file = data.data.val;
    if (file->stream) fclose(file->stream);
    tp_free(tp, file);
}

static tp_file_handle *tp_file_get(TP, tp_obj self) {
    tp_obj data = tp_get(tp, self, tp_string("_file"));
    if (data.type != TP_DATA || data.data.magic != TP_FILE_MAGIC)
        tp_raise(NULL, tp_string("IOError: invalid file"));
    return data.data.val;
}

static tp_obj kolibri_close(TP) {
    tp_obj self = TP_TYPE(TP_DICT);
    tp_file_handle *file = tp_file_get(tp, self);
    int failed = file->stream && fclose(file->stream);
    file->stream = NULL;
    tp_set(tp, self, tp_string("closed"), tp_True);
    if (failed) tp_raise(tp_None, tp_string("IOError: close failed"));
    return tp_None;
}

/* 'pos' is a public seek position. A TinyPy number can represent every
 * integer through 2^53 exactly. Check before converting to a native long. */
static long tp_file_position(TP, tp_obj self) {
    tp_obj pos = tp_get(tp, self, tp_string("pos"));
    if (pos.type != TP_NUMBER || !(pos.number.val >= 0 && pos.number.val < 0x1p53)
        || (long)pos.number.val != pos.number.val)
        tp_raise(-1, tp_string("IOError: invalid file position"));
    return (long)pos.number.val;
}

static tp_obj kolibri_read(TP) {
    tp_obj self = TP_TYPE(TP_DICT);
    tp_file_handle *file = tp_file_get(tp, self);
    FILE *stream = file->stream;
    if (!stream) tp_raise(tp_None, tp_string("IOError: file is closed"));
    if (file->mode != 'r') tp_raise(tp_None, tp_string("IOError: file not open for reading"));
    long pos = tp_file_position(tp, self);
    if (fseek(stream, 0, SEEK_END)) tp_raise(tp_None, tp_string("IOError: seek failed"));
    long size = ftell(stream);
    if (size < 0 || fseek(stream, pos, SEEK_SET))
        tp_raise(tp_None, tp_string("IOError: seek failed"));
    tp_set(tp, self, tp_string("size"), tp_number(size));
    if (pos >= size) return tp_string("");
    if (size - pos > INT_MAX) tp_raise(tp_None, tp_string("IOError: file too large"));

    /* Same allocation as tp_string_t, but check failure before touching
     * the object. Only publish a fully populated buffer to the collector. */
    int length = size - pos;
    _tp_string *storage = tp_malloc(tp, sizeof(*storage) + length);
    if (!storage) tp_raise(tp_None, tp_string("MemoryError: reading file"));
    size_t count = fread(storage->s, 1, length, stream);
    if (ferror(stream)) {
        tp_free(tp, storage);
        tp_raise(tp_None, tp_string("IOError: reading failed"));
    }
    storage->s[count] = 0;
    storage->len = count;
    tp_obj result = tp_string_n(storage->s, count);
    result.string.info = storage;
    tp_set(tp, self, tp_string("pos"), tp_number(pos + count));
    return tp_track(tp, result);
}

static tp_obj tp_file_write(TP, int lines) {
    tp_obj self = TP_TYPE(TP_DICT);
    tp_file_handle *file = tp_file_get(tp, self);
    FILE *stream = file->stream;
    if (!stream) tp_raise(tp_None, tp_string("IOError: file is closed"));
    if (file->mode == 'r') tp_raise(tp_None, tp_string("IOError: file not open for writing"));
    tp_obj arg = TP_OBJ();
    if (lines && arg.type != TP_LIST)
        tp_raise(tp_None, tp_string("TypeError: writelines expects a list"));
    if (file->mode == 'w' && fseek(stream, tp_file_position(tp, self), SEEK_SET))
        tp_raise(tp_None, tp_string("IOError: seek failed"));

    int n = lines ? arg.list.val->len : 1;
    for (int i = 0; i < n; ++i) {
        tp_obj s = tp_str(tp, lines ? arg.list.val->items[i] : arg);
        int len = s.string.len;
        if (len < 0 || (len && fwrite(s.string.val, 1, len, stream) != (size_t)len))
            tp_raise(tp_None, tp_string("IOError: writing failed"));
    }
    if (fflush(stream)) tp_raise(tp_None, tp_string("IOError: writing failed"));
    long pos = ftell(stream);
    if (pos < 0) tp_raise(tp_None, tp_string("IOError: seek failed"));
    tp_set(tp, self, tp_string("pos"), tp_number(pos));
    tp_obj size = tp_get(tp, self, tp_string("size"));
    if (size.type != TP_NUMBER || pos > size.number.val)
        tp_set(tp, self, tp_string("size"), tp_number(pos));
    return tp_True;
}

static tp_obj kolibri_write(TP) { return tp_file_write(tp, 0); }
static tp_obj kolibri_writelines(TP) { return tp_file_write(tp, 1); }

tp_obj kolibri_open(TP) {
    tp_obj name = TP_STR();
    tp_obj mode = TP_DEFAULT(tp_None);
    if (mode.type == TP_NONE) mode = tp_string("r");
    if (mode.type != TP_STRING)
        tp_raise(tp_None, tp_string("ValueError: bad file access mode"));
    char access = mode.string.len > 0 ? mode.string.val[0] : 0;
    if (access != 'r' && access != 'w' && access != 'a')
        tp_raise(tp_None, tp_string("ValueError: mode string must begin with 'r', 'w', or 'a'"));

    /* A slice need not have a NUL immediately after its last byte. */
    char path[4096];
    int len = name.string.len;
    if (len <= 0 || len >= (int)sizeof(path) || memchr(name.string.val, 0, len))
        tp_raise(tp_None, tp_string("IOError: invalid path"));
    memcpy(path, name.string.val, len);
    path[len] = 0;
    tp_file_handle *file = tp_malloc(tp, sizeof(*file));
    if (!file) tp_raise(tp_None, tp_string("MemoryError: opening file"));
    file->mode = access;
    file->stream = fopen(path, access == 'w' ? "wb" : access == 'a' ? "ab" : "rb");
    if (!file->stream) {
        tp_free(tp, file);
        tp_raise(tp_None, tp_string("IOError: cannot open file"));
    }
    long size = fseek(file->stream, 0, SEEK_END) ? -1 : ftell(file->stream);
    if (size < 0) {
        fclose(file->stream);
        tp_free(tp, file);
        tp_raise(tp_None, tp_string("IOError: cannot determine file size"));
    }
    tp_obj data = tp_data(tp, TP_FILE_MAGIC, file);
    data.data.info->free = tp_file_release;
    tp_obj obj = tp_dict(tp);
    tp_set(tp, obj, tp_string("_file"), data);
    tp_set(tp, obj, tp_string("name"), name);
    tp_set(tp, obj, tp_string("mode"), mode);
    tp_set(tp, obj, tp_string("size"), tp_number(size));
    tp_set(tp, obj, tp_string("pos"), tp_number(access == 'a' ? size : 0));
    tp_set(tp, obj, tp_string("closed"), tp_False);
    tp_set(tp, obj, tp_string("close"), tp_method(tp, obj, kolibri_close));
    tp_set(tp, obj, tp_string("read"), tp_method(tp, obj, kolibri_read));
    tp_set(tp, obj, tp_string("write"), tp_method(tp, obj, kolibri_write));
    tp_set(tp, obj, tp_string("writelines"), tp_method(tp, obj, kolibri_writelines));
    return obj;
}
