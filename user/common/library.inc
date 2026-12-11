; Native SYS_PROCESS (10) operations.
PROCESS_LIBRARY_OPEN = 23       ; RSI = path, RAX = opaque handle or error
PROCESS_LIBRARY_RESOLVE = 24    ; RSI = handle, RDX = zero-based ordinal, RAX = symbol VA
PROCESS_LIBRARY_CLOSE = 25      ; RSI = handle
PROCESS_LIBRARY_RESOLVE_NAME = 29 ; RSI = handle, RDX = NUL-terminated name

; Native position-independent module, all integers little endian:
; magic[8], file size u32, export count u32, then export offsets u32.
; Each offset is relative to the image start and points beyond the table.
; Code and constants are mapped read-only and executable in this process.
; The caller keeps the handle open while any thread may use the module.
LIBRARY_MAGIC = 'K64LIB01'
LIBRARY_HEADER_BYTES = 16
LIBRARY_MAX_EXPORTS = 256
LIBRARY_MAX_BYTES = 16384

; K64LIB02 adds a page-separated writable data/BSS tail. The on-disk
; little-endian fields after the original 16 bytes are:
;   +16 RW start RVA (4 KiB aligned), +20 total memory bytes,
;   +24 relocation count, +28 end of metadata RVA.
; At +32 each export is two u32 RVAs, entry and optional name (0 anonymous).
; The u32 relocation locations follow in increasing order, then NUL-terminated
; names, then code. Names are byte strings of at most 63 bytes.
; Each relocation is an aligned initialized qword containing an RVA to
; replace with base + RVA. Bytes after file size are zero-filled.
; Header, tables and code are RX. The initialized data and BSS pages are RW/NX.
LIBRARY_V2_MAGIC = 'K64LIB02'
LIBRARY_V2_HEADER_BYTES = 32
LIBRARY_V2_EXPORT_BYTES = 8
LIBRARY_NAME_BYTES = 64
LIBRARY_MAX_RELOCATIONS = LIBRARY_MAX_BYTES / 8

; K64LIB03 extends the K64LIB02 header with dependency count at +32
; and import count at +36. Exports start at +40; relocations, dependency
; path RVAs (u32), and imports (three u32s) follow in that order.
; An import records the patch RVA, dependency index and symbol-name RVA.
; The aligned patch qword must be initialized to zero in the file.
; The bounded string table holds absolute native paths and export names.
; Export addresses may designate code, initialized data or BSS.
LIBRARY_V3_MAGIC = 'K64LIB03'
LIBRARY_V3_HEADER_BYTES = 40
LIBRARY_DEPENDENCY_BYTES = 4
LIBRARY_IMPORT_BYTES = 12
LIBRARY_MAX_IMPORTS = 256
