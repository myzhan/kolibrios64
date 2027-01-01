; SDK BUILD/OPJLUTS.RSP compiled by tools/gen-ktcc.py.
use64
org 0x100400000
include '../common/process.inc'
include '../common/volumes.inc'
include '../common/clipboard.inc'
KTCC_CMD_CLIENT = 1
include 'startup.inc'
include 'opjluts.inc'
assert $-program = kt_source+kt_count
