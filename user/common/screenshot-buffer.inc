SYS_MUTATE = 11
STREAM_BEGIN = 6
STREAM_APPEND = 7
STREAM_COMMIT = 8
STREAM_CANCEL = 9
; Each input buffer contains whole rows. Budget up to three BMP padding
; bytes per row, or one PNG filter byte plus the block and chunk headers.
MAX_BATCH_ROWS = SCREEN_READ_MAX_PIXELS / DISPLAY_LOGICAL_MIN_WIDTH
ENCODED_BYTES = SCREEN_READ_MAX_PIXELS * 3 + MAX_BATCH_ROWS * 3 + 32
assert DISPLAY_MAX_WIDTH <= SCREEN_READ_MAX_PIXELS
assert ENCODED_BYTES <= 65535

macro snapshot_storage
pixels       rd SCREEN_READ_MAX_PIXELS
encoded      rb ENCODED_BYTES
file_row     rd 1
shot_width   rd 1
shot_height  rd 1
batch_rows   rd 1
batch_count  rd 1
batch_bytes  rd 1
header_copy  rb 54
adler_a      rd 1
adler_b      rd 1
end macro
