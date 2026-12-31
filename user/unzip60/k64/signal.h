/* Info-ZIP includes signal.h even in its NO_EXCEPT_SIGNALS build. */
#ifndef NO_EXCEPT_SIGNALS
#error This target does not install POSIX signal handlers
#endif
