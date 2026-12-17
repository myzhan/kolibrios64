SYS_VOLUMES = 12
; RDI = VOLUMES_SNAPSHOT reads the current state without probing media.
; RAX = assigned physical slots, RDX = removable disk slot mask, R8 =
; available slot mask, R9 = media generation. Other selectors retain the count API.
VOLUMES_SNAPSHOT = 0x324c4f56
; Resolve the same UTF-8 path prefixes as OPEN, including device aliases.
; RSI = path, RAX = volume index or negative error. The leaf need not exist.
VOLUMES_PATH = 0x32504d56
VOLUMES_MEDIUM = 0x32444d56      ; RSI physical volume, RAX disk index or error

; Optional RDI flag for SYS_MUTATE. Supply the snapshot generation in R8.
; The kernel rejects the mutation if removable media changed between calls.
MUTATE_CHECK_MEDIA_BIT = 32
