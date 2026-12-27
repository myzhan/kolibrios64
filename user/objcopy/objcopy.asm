; SPDX-License-Identifier: GPL-3.0-or-later
define tool_file 'OBJCOPY'
include '../common/coff-entry.inc'
tool_main:
        xor     esi,esi
        jmp     object_main
include 'entry.inc'
