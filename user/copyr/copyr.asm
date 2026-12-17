use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,entry-APP_BASE
        include '../common/process.inc'
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/media-entry.inc'
caption db 'SYSTREE FILE COPIER'
.end:
include 'core.inc'
