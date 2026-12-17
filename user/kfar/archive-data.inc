; Member layout and streaming buffers shared with user/unz/unz.asm.
SYS_OPEN = 4
SYS_READ = 5
SYS_CLOSE = 6
SYS_SEEK = 7
SYS_STAT = 8
SYS_MUTATE = 11
PATH_BYTES = 4096
CHUNK_BYTES = 4096
MEMBER_LIMIT = 2048
TAIL_BYTES = 65535 + 22
ZIP_PASSWORD = 1
include '../common/file-info.inc'
include '../unz/member.inc'
assert MEMBER_BYTES = 8232 & member_path = 4129
macro zip_storage
password     rq 1
key0         rd 1
key1         rd 1
key2         rd 1
members      rq 1
tail         rb TAIL_BYTES
header       rb 46
zip64_record rb 56
zip_extra    rb 65535
zip_extra_len rd 1
local_name   rb PATH_BYTES
zip_input    rb CHUNK_BYTES
zip_output   rb CHUNK_BYTES
archive_path rb PATH_BYTES
output_path  rb PATH_BYTES
target       rb PATH_BYTES
stat_buffer  rb 64
member_ceiling rd 1
archive_fd   rd 1
dir_begin    rd 1
dir_end      rd 1
entry_count  rd 1
selection    rd 1
first_entry  rd 1
message      rq 1
stream_at    rd 1
stream_end   rd 1
buffer_at    rd 1
buffer_end   rd 1
bytes_left   rd 1
output_crc   rd 1
output_explicit db 1
zip_generation rq 1
inflate_storage
end macro
