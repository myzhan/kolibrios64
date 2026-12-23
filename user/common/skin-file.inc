; Keep the skin loader minimum sizes and ABI.
PACKED_FILE_CAPACITY = SKIN_MAX_BYTES
PACKED_FILE_MIN_DECODED = 20
PACKED_FILE_ALLOW_SHORT = 0
packed_file_workspace = skin_file_workspace
include 'packed-file.inc'
load_skin_bytes = load_packed_file
