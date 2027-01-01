/* Public spelling for C sources which expect <dirent.h>. Keep the
 * original KTCC snapshot layout and DOS entry types in <sys/dirent.h>. */
#ifndef K64_DIRENT_H
#define K64_DIRENT_H
#include <sys/dirent.h>
#define DT_REG IS_FILE
#define DT_DIR IS_FOLDER
#endif
