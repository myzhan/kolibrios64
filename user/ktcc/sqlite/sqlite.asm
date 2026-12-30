; Reuse the shared fasm2 command entry so CMD launches SQLite in the foreground.
use64
org 0x100400000
include '../../common/process.inc'
include '../../common/volumes.inc'
include '../../common/clipboard.inc'
include '../../../build/user-ktcc/sqlite/meta.inc'
KTCC_CMD_CLIENT = 1
include '../startup.inc'
assert $-program = 224
file '../../../build/user-ktcc/sqlite/cli.img':224
assert $-program = kt_source+kt_count
