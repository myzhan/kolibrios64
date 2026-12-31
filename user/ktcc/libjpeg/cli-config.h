/* Use IJG's two-file command line for binary output in Terminal.
 * This directory precedes the SDK headers only in tool builds. */
#include "../include/jconfig.h"
#ifdef JPEG_CJPEG_DJPEG
#define TWO_FILE_COMMANDLINE
#endif
