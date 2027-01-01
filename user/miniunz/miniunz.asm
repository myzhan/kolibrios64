; Native MiniUnz. Only archive I/O, the byte codecs and their ABI are
; shared with the graphical Unz. driver.c owns the extraction policy.
use64
APP_BASE = 0x100400000
include '../common/process.inc'
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/window.inc'
include '../common/system.inc'
include '../common/file-info.inc'

MINIUNZ = 1
ZIP_PASSWORD = 1
SYS_OPEN = 4
SYS_READ = 5
SYS_CLOSE = 6
SYS_SEEK = 7
SYS_STAT = 8
SYS_MUTATE = 11
PATH_BYTES = PROCESS_PATH_BYTES
CHUNK_BYTES = 4096
MEMBER_LIMIT = 2048
TAIL_BYTES = 65535 + 22
include '../unz/member.inc'

virtual at 0x100600000
password     rq 1
members      rq 1
cli_filters  rq 1                   ; the CLI accepts one selector
key0         rd 1
key1         rd 1
key2         rd 1
filter_count rd 1
archive_fd   rd 1
dir_begin    rd 1
entry_count  rd 1
zip_extra_len rd 1
stream_at    rd 1
stream_end   rd 1
buffer_at    rd 1
buffer_end   rd 1
zip_input    rb CHUNK_BYTES
zip_output   rb CHUNK_BYTES
archive_path rb PATH_BYTES
output_path  rb PATH_BYTES
target       rb PATH_BYTES
local_name   rb PATH_BYTES
cli_text     rb PROCESS_ARGUMENT_BYTES
tail         rb TAIL_BYTES
header       rb 46
zip_extra    rb 65535
list_only    db ?
flatten      db ?
overwrite    db ?
inflate_storage
ZIP_CLI_BSS = $
assert $ <= 0x1007ef000
end virtual

include 'main.inc'
include '../unz/zip.inc'
include 'crypt.inc'
include '../common/utf8.inc'
INFLATE_ZLIB = 0
include '../common/inflate.inc'
include '../common/crc32-table.inc'
