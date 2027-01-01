; Native x86-64 builds use KTCC. Explicit legacy formats use the original
; SPHINX C++ compiler, linked for the same 64-bit process ABI.
CMM_FRONTEND = 1
define TOOL_IMAGE_PREFIX '../cmm_compiler/sphinx-start.inc'
include '../ktcc/ktcc.asm'
