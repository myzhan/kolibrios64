/* Match the original Z80WriteMem(word,...) on every read too.
   In op_dd_fd.c the signed IX/IY displacement promotes the whole
   address to int. The Z80 wraps at 16 bits, including for SP+1. */
#include <original/z80/macros.c>
#undef Z80ReadMem
#define Z80ReadMem(addr) (regs->RAM[(word)(addr)])
