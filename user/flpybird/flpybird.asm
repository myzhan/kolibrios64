; SPDX-License-Identifier: GPL-2.0-only
; The same KTCC-compiled original C program as the one built in the guest.
use64
org 0x100400000
include '../common/process.inc'
include '../common/volumes.inc'
include '../common/clipboard.inc'
KTCC_GUI_CLIENT = 1
include '../ktcc/startup.inc'
assert $-program = 224
include 'core.inc'
assert $-program = kt_source+kt_count
