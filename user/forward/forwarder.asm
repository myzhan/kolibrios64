; Native equivalent of the forwarder.dll export table. No trampolines.
use64
org 0
include '../common/library.inc'
        dq LIBRARY_V3_MAGIC
        dd image_end,2,rw_start,image_end,0,metadata_end
        dd 1,2
        dd LIBRARY_EXPORT_FORWARD or 0,func1
        dd LIBRARY_EXPORT_FORWARD or 1,func2
        dd path
        dd by_name,0,target
        dd by_ordinal,0,LIBRARY_IMPORT_ORDINAL or 1   ; PE #2 is native index 1
func1 db 'func1',0
func2 db 'func2',0
path db '/PROGRAMS/FORWARDED.K64',0
target db 'forward_by_name',0
metadata_end:
        align 8
by_name dq 0
by_ordinal dq 0
        times 4096-$ db 0
rw_start:
image_end:
