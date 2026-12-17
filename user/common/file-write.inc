; SYS_MUTATE (11) file writes. RSI = path, RDX = bytes, R10 = length.
MUTATE_WRITE_FILE = 0
MUTATE_APPEND_FILE = 14
MUTATE_RMDIR = 15                 ; RSI = path to an empty directory
MUTATE_TOUCH = 16                 ; RSI = path, EDX = packed FAT date/time
; RSI = existing file path, RDX = new byte length (up to 0xffffffff).
; New bytes read as zero. If the volume runs out of clusters, the file
; grows as far as possible and returns -2. Open files remain pinned.
MUTATE_RESIZE_FILE = 17
; RSI = existing file path, RDX = source, R10 = byte count, R9 = offset.
; RAX = status; RDX = bytes committed, including on a short write.
; A zero-length write updates access and modification times.
MUTATE_WRITE_AT = 18
; RSI = source, RDX = destination. Copy may replace a writable FAT32 or NTFS
; file. Cross-volume file moves between these formats may also replace it.
MUTATE_COPY_REPLACE = 22
MUTATE_MOVE_REPLACE = 23
; Commit a create-only stream as a copy. RSI = source path, RDX =
; (packed FAT modification timestamp << 8) | source attributes.
; Size must match the staged chain. FAT sources also supply entry metadata.
MUTATE_COMMIT_COPY = 24
; Same stamp as COMMIT_COPY. R10 = open FAT32 source fd at EOF on a
; different volume. Negative status leaves fd open. Publication consumes
; both stream and fd. Status 1 means published but source cleanup failed.
MUTATE_COMMIT_MOVE = 25
; Cooperative FAT32 directory copy. BEGIN takes RSI source, RDX destination.
; BEGIN and STEP return total staged file bytes + 1 while pending, zero on
; publication, or a negative error. Only the originating task may step/abort.
MUTATE_TREE_BEGIN = 26
MUTATE_TREE_STEP = 27
MUTATE_TREE_ABORT = 28
; MOVE stages a cross-volume FAT32 directory, REMOVE checks the source
; tree before unlinking. Both continue with TREE_STEP and TREE_ABORT.
; -14 means the target was published but source cleanup failed, -15 means
; the source was unlinked but freeing its storage failed.
MUTATE_TREE_MOVE = 29
MUTATE_TREE_REMOVE = 30
TREE_MOVE_PARTIAL = -14
TREE_REMOVE_PARTIAL = -15
; BEGIN/MOVE/REMOVE returned before allocating any chains. Another
; task has a conflicting medium. Retry the request or cancel locally.
TREE_WAIT = -16

; SYS_MUTATE, path-based read (original function 70.0). RSI = path,
; RDX = destination, R10 = byte count, R9 = unsigned 64-bit offset.
; RAX = 0 if complete, READ_AT_EOF if short, or a negative error.
; RDX always returns bytes delivered. Leaves all open descriptors alone.
MUTATE_READ_AT = 31
READ_AT_EOF = 1

; Original 70.2 create/rewrite. RSI = path, RDX = source, R10 = length
; (0..0xffffffff). RAX = status, RDX = bytes committed. FAT32 reuses
; existing clusters and commits the available prefix on disk full (-2).
; Use MUTATE_WRITE_FILE for atomic replacement instead.
MUTATE_REWRITE_FILE = 36

; Original 70.10. RSI = source path, RDX = destination on the same
; partition. A relative destination starts at the source parent, '/' at
; the partition root. Both paths support independent encoding tags.
; No replacement or volume qualifiers. Operation 3 keeps global paths.
MUTATE_RENAME_LOCAL = 37
