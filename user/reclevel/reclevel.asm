; C application compiled by tools/gen-ktcc.py and packaged with fasm2.
use64
org 0x100400000
include '../common/process.inc'
include '../common/volumes.inc'
include '../common/clipboard.inc'
KTCC_CMD_CLIENT = 1
include '../ktcc/startup.inc'
include 'core.inc'
