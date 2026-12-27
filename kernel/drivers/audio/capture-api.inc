; SYSTEM_PCM_CAPTURE (197), active HDA capture owner only.
; GET and SET return left | right << 8. Each byte is gain step | mute << 7.
PCM_CAPTURE_GAIN_GET  = 3
PCM_CAPTURE_GAIN_SET  = 4       ; RDX left byte, R10 right byte
PCM_CAPTURE_GAIN_CAPS = 5       ; offset | max << 8 | step code << 16 | mute capable << 24
