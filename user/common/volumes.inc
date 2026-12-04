SYS_VOLUMES = 12
; RDI = VOLUMES_SNAPSHOT reads the current state without probing media.
; RAX = assigned physical slots, RDX = SD slot mask, R8 = available slot
; mask, R9 = SD media generation. Other selectors retain the count API.
VOLUMES_SNAPSHOT = 0x324c4f56

; Optional RDI flag for SYS_MUTATE. Supply the snapshot generation in R8.
; The kernel rejects the mutation if SD media changed between calls.
MUTATE_CHECK_MEDIA_BIT = 32
