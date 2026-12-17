#define OS(n, a, b, c, d) native_call(n, (long)(a), (long)(b), (long)(c), (long)(d))

enum { SYS_OPEN = 4, SYS_READ = 5, SYS_CLOSE = 6, SYS_PROCESS = 10, SYS_MUTATE = 11, SYS_VOLUMES = 12,
       SYS_SYSTEM = 13, SYS_WAIT = 15 };
enum { MAKE_DIR = 1, DELETE_FILE = 2, MOVE = 3, COPY = 4, CREATE_FILE = 5, DELETE_TREE = 10 };
enum { DIRECTORY = 0x10, FILE_EXISTS = -4, VOLUMES_PATH = 0x32504d56 };
