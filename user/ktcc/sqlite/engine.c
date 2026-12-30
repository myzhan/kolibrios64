/* Keep the KolibriOS 3.36.0 amalgamation unmodified. These switches mirror
   contrib/sdk/sources/sqlite3/Tupfile.lua for the native C runtime. */
#define SQLITE_OS_OTHER 1
#define SQLITE_THREADSAFE 0
#define SQLITE_TEMP_STORE 3
#define SQLITE_ENABLE_MATH_FUNCTIONS 1
#define SQLITE_ENABLE_FTS4 1
#define SQLITE_ENABLE_FTS5 1
#define SQLITE_ENABLE_JSON1 1
#define SQLITE_ENABLE_RTREE 1
#define SQLITE_ENABLE_GEOPOLY 1
#define HAVE_LOCALTIME_R 1
#define HAVE_GMTIME_R 1
#define SQLITE_OMIT_LOAD_EXTENSION 1
#include "sqlite3.c"
