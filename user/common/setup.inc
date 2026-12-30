; SYS_SYSTEM. GET packs language, mute, height, smoothing, legacy LBA
; and PCI in successive bytes of RAX, starting at bit 0.
; APPLY takes the same packed value in RDX and a nonzero field mask in R10.
SYSTEM_SETUP = 115
SETUP_GET = 0
SETUP_APPLY = 1
SETUP_RELOAD = 2              ; restore persisted system settings
SETUP_LANGUAGE = 1
SETUP_SPEAKER = 2
SETUP_FONT_HEIGHT = 4
SETUP_FONT_SMOOTH = 8
SETUP_LBA = 16
SETUP_PCI = 32
SETUP_ALL = SETUP_LANGUAGE or SETUP_SPEAKER or SETUP_FONT_HEIGHT or SETUP_FONT_SMOOTH or SETUP_LBA or SETUP_PCI
SETUP_FONT_MIN = 9
SETUP_FONT_MAX = 24
SETUP_LANGUAGE_COUNT = 8
SETUP_INI_CAP = 64 * 1024
