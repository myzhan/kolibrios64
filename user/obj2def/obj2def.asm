; SPDX-License-Identifier: GPL-3.0-or-later
define tool_file 'OBJ2DEF'
include '../common/coff-entry.inc'
; The file block and decoded size return in RAX and RDX (SysV Loaded).
object_load:
        mov     rsi,rdi
        mov     edi,PROCESS_LOAD_FILE
        jmp     process_call
object_reserve:
        mov     esi,edi
        mov     edi,PROCESS_BLOCK_RESERVE
        jmp     process_call
object_free:
        mov     rsi,rdi
        mov     edi,PROCESS_BLOCK_FREE
        jmp     process_call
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
assert $ < 0x100600000
