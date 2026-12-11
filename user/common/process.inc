; Syscall 10, current native PID in RAX and thread index in RDX.
PROCESS_SELF = 1

; Syscall 10, RSI = native program path, RDX = optional argument string.
; Return the PID when the loader can enter user mode, or a signed error.
PROCESS_SPAWN_CHECKED = 26

; K64APP01 images with this flag at header offset 16 accept a whole argument
; page. Unflagged images accept 127 payload bytes plus the terminator.
PROCESS_IMAGE_LONG_ARGUMENTS = 1
PROCESS_ARGUMENT_BYTES = 4096

; K64APP01 import extension. The header size is 40 with this flag set.
; At +24 are four u32 fields: dependency count, import count, end of
; metadata RVA, and zero. Dependency path RVAs, import records (see
; library.inc), and terminated strings start at +40 in the first page.
; Each import patches an aligned, initialized zero qword beyond the
; metadata. Images keep their dependencies until process exit.
PROCESS_IMAGE_IMPORTS = 2
PROCESS_IMAGE_IMPORT_HEADER = 40
