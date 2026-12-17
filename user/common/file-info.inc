; SYS_MUTATE (11), operation in RDI, path in RSI, metadata buffer in RDX.
; For SET, R10 selects fields to update. GET returns all fields.
MUTATE_SET_FILE_INFO = 12
MUTATE_GET_FILE_INFO = 13
; RSI = link path, RDX = output, R10 = byte capacity. Neither operation
; follows the link. Nonempty buffers always receive a trailing NUL.
MUTATE_READ_LINK = 19        ; RAX = payload bytes (excluding NUL) or error
; Original 70.12/80.12. RAX status, RDX bytes copied including the NUL,
; or zero if capacity is zero or the operation fails. Supports path flags.
MUTATE_READ_SYMLINK = 40
; SYMBOLIC_LINK: RSI = new name, RDX = verbatim target string.
; HARD_LINK: RSI = existing name, RDX = new name on the same volume.
MUTATE_SYMBOLIC_LINK = 20
MUTATE_HARD_LINK = 21
FILE_INFO_ATTRIBUTES = 0
FILE_INFO_CREATED = 4              ; FAT date in high word, time in low word
FILE_INFO_ACCESSED = 8             ; FAT date word
FILE_INFO_CREATE_FRACTION = 10     ; hundredths of a second within the 2-second tick
FILE_INFO_RESERVED = 11
FILE_INFO_MODIFIED = 12            ; FAT date in high word, time in low word
FILE_INFO_SIZE = 16
FILE_INFO_SET_ATTRIBUTES = 1
FILE_INFO_SET_CREATED = 2
FILE_INFO_SET_ACCESSED = 4
FILE_INFO_SET_MODIFIED = 8
FILE_INFO_SET_ALL = 15
FILE_INFO_READ_ONLY = 1
FILE_INFO_HIDDEN = 2
FILE_INFO_SYSTEM = 4
FILE_INFO_DIRECTORY = 16
FILE_INFO_ARCHIVE = 32
FILE_INFO_EDITABLE = FILE_INFO_READ_ONLY or FILE_INFO_HIDDEN or FILE_INFO_SYSTEM or FILE_INFO_ARCHIVE
