; Shared KTCC SysV startup and system calls for FoxHunt's original C source.
use64
org 0x100400000
include '../common/process.inc'
include '../common/volumes.inc'
include '../common/clipboard.inc'
KTCC_GUI_CLIENT = 1
kt_entry = main
kt_source = 0
kt_count = 0
include '../ktcc/startup.inc'
k64_call = program.invoke
k64_call6 = program.invoke6
include 'core.inc'
