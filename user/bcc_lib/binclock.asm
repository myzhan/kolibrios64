; programs/develop/libraries/newlib_example/main.c compiled by tools/gen-ktcc.py.
use64
org 0x100400000
include '../common/process.inc'
include '../common/volumes.inc'
include '../common/clipboard.inc'
KTCC_GUI_CLIENT = 1
include '../ktcc/startup.inc'
include 'binclock.inc'
