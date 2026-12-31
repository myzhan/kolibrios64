; SPDX-License-Identifier: GPL-3.0-or-later
; Same SysV K64 call stubs used by the guest-built main.c.
use64
org 0x100400000
include '../common/process.inc'
include '../common/volumes.inc'
include '../common/clipboard.inc'
KTCC_GUI_CLIENT = 1
kt_entry = __k64_start
kt_source = 0
kt_count = 0
include '../ktcc/startup.inc'
km_scalar_call = program.invoke
k64_call = program.invoke
k64_call6 = program.invoke6
include 'native.inc'
