; SPDX-License-Identifier: GPL-2.0-or-later
define DRIVER_INIT detect_amd
include '../service.inc'
include '../../user/common/amd-thermal.inc'
include '../../user/common/k10temp.inc'
service_name db 'k10temp',0

; SysV read_sensor(node, snapshot) -> system operation 89.
read_sensor:
        mov     edx,edi
        mov     edi,SYSTEM_AMD_THERMAL
        mov     eax,SYS_SYSTEM
        syscall
        ret

include 'k10temp.inc'
