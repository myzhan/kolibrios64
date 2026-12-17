// Native SysV port of programs/develop/libraries/libs_v2/array.c.
// Start with Array *a=0, and pass &a to every operation: growth can move it.
// String and binary keys are borrowed and must remain live and immutable
// until array_free. Values are opaque full-width pointers. The caller
// owns the keys and values and must serialize mutations of the same table.
typedef unsigned dword;
typedef unsigned char byte;
typedef struct Array Array;
dword hash_binary(const void *data,dword size);
dword hash_string(const char *s);
dword hash_integer(dword dec);
Array *key_integer_set(Array **a,dword key,void *data);
Array *key_string_set(Array **a,const char *key,void *data);
Array *key_binary_set(Array **a,const void *key,void *data,dword size);
void *key_integer_get(Array **a,dword key);
void *key_string_get(Array **a,const char *key);
void *key_binary_get(Array **a,const void *key,dword size);
dword array_count(Array **a);
void array_free(Array **a);
