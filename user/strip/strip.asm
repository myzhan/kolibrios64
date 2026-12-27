; SPDX-License-Identifier: GPL-3.0-or-later
define tool_file 'STRIP'
include '../common/coff-entry.inc'
tool_main:
        mov     esi,1
        jmp     object_main
include '../objcopy/entry.inc'
