; SPDX-License-Identifier: GPL-3.0-or-later
define tool_file 'OBJ2DEF'
include '../common/coff-entry.inc'
lib_open:
        mov     rsi,rdi
        mov     edi,PROCESS_LIBRARY_OPEN
        jmp     process_call
lib_name:
        mov     r10,rdx
        mov     rdx,rsi
        mov     rsi,rdi
        mov     r8d,LIBRARY_NAME_BYTES
        mov     edi,PROCESS_LIBRARY_EXPORT_NAME
        jmp     process_call
lib_close:
        mov     rsi,rdi
        mov     edi,PROCESS_LIBRARY_CLOSE
        jmp     process_call

include 'core.inc'
