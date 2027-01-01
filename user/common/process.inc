; Syscall 10, current native PID in RAX and thread index in RDX.
PROCESS_SELF = 1

; Syscall 10, RSI = native program path, RDX = optional argument string.
; Return the PID when the loader can enter user mode, or a signed error.
PROCESS_SPAWN_CHECKED = 26

; Syscall 10, RSI writable buffer, RDX capacity. Return the length in bytes
; excluding NUL. Pass zero in both registers for a size query. A short
; buffer returns EOVERFLOW without copying. The path is the launch path.
PROCESS_EXEC_PATH = 31
PROCESS_PATH_BYTES = 4096

; Original 30.1/4 and 30.2/5, per thread. New workers and child processes
; inherit a copy. The native desktop starts at /. See file-path.inc.
; SET: RSI path, RDX encoding (0 auto). Returns 0 for an existing directory.
; GET: RSI output, RDX byte capacity, R10 encoding (0 defaults to UTF-8).
; Returns byte count including NUL. Pass null/0 to query the required size.
; Short buffers return -10 without writing. CP866 uses '_' for unmappable
; scalars, UTF-16LE output can require up to 2*PROCESS_PATH_BYTES.
PROCESS_SET_CWD = 74
PROCESS_GET_CWD = 75
; Original 30.2/5 short-buffer behavior. Same inputs as GET_CWD, but
; R10=0 selects CP866. Return bytes written including the terminator,
; trimming to a complete character. If even the terminator does not
; fit, return zero and leave the destination untouched.
PROCESS_GET_CWD_BOUNDED = 78

; K64APP01 images with this flag at header offset 16 accept a whole argument
; page. Unflagged images accept 127 payload bytes plus the terminator.
PROCESS_IMAGE_LONG_ARGUMENTS = 1
PROCESS_ARGUMENT_BYTES = 4096

; K64APP01 import extension. The header size is 40 with this flag set.
; At +24 are four u32 fields: dependency count, import count, end of
; metadata RVA, and zero. Dependency path RVAs, import records (see
; library.inc), and terminated strings start at +40 in the first page.
; Each import patches an aligned, initialized zero qword beyond the
; metadata. Images keep their dependencies until process exit.
PROCESS_IMAGE_IMPORTS = 2
PROCESS_IMAGE_IMPORT_HEADER = 40

; Extended K64APP01 header. Keep +24..+39 for imports (zero without
; imports). At +40, +44 store u32 page-aligned RX bytes and total RW
; bytes including BSS. Entry and patch offsets are file-relative.
; The file tail after RX is immutable NX initialization data. The loader
; copies it into the zeroed writable region after resolving imports.
PROCESS_IMAGE_SEGMENTS = 4
PROCESS_IMAGE_SEGMENT_HEADER = 48
PROCESS_IMAGE_RX_BASE = 0x400000000
PROCESS_IMAGE_RW_BASE = 0x408000000

; Optional main stack. With bit 3, offset +36 is a page-aligned
; reservation in bytes (4 KiB through 128 MiB). Compact headers use
; 40 bytes, segmented headers 48. Without imports, +24..+35 are zero.
; RSP starts at TOP. Only accessed pages receive private RW/NX frames.
PROCESS_IMAGE_STACK = 8
PROCESS_IMAGE_STACK_TOP = 0x430000000
PROCESS_IMAGE_STACK_MAX = 128 shl 20

; Native thread mailboxes are independent of process operations 6 and 7.
; TIDs identify one lifetime, including when the same stack slot is reused.
; Slot 0 is the initial thread. Default stacks are private 16 KiB
; mappings. Only slots 0..3 reside in the original data segment.
PROCESS_THREAD_LIMIT = 16
PROCESS_THREAD_SELF = 33        ; RAX = caller TID, RDX = local index
PROCESS_THREAD_SEND = 34        ; RSI TID, RDX payload, R10 length (1..128)
PROCESS_THREAD_RECEIVE = 35     ; RSI destination, RDX capacity -> RAX size, RDX sender TID
PROCESS_THREAD_OWNER = 36       ; RSI TID -> RAX PID, RDX thread index, -3 if gone
PROCESS_THREAD_LOOKUP = 37      ; RSI PID, RDX index -> RAX TID, index -1 counts live workers
PROCESS_THREAD_TAG = 62         ; bit number in positive 64-bit TIDs

; Same inputs and loader validation as PROCESS_SPAWN_CHECKED.
; On success RAX = PID and RDX = initial TID, even for a child already gone.
PROCESS_SPAWN_IDENTIFIED = 38

; Native equivalents of thread functions 51.3 and 51.4. RSI = live TID
; or -1 for the calling thread. SET takes RDX = 0..255 and returns the
; previous priority. 0 (the default) and 1 take every runnable turn.
; A larger value N selects every Nth runnable turn.
PROCESS_THREAD_GET_PRIORITY = 39
PROCESS_THREAD_SET_PRIORITY = 40

; Native queued IPC (original function 60). REGISTER takes RSI = 8-byte
; aligned private data, heap or block address, RDX = capacity (25..65536).
; Both zero unregister. Registering resets the queue only on success.
; Overlap with another queue or a live stack returns -12. SEND takes RSI =
; target TID, RDX = data, R10 = byte length. It appends a packed record,
; returning 0, -3 (unknown TID), -7 (unregistered), -10 (full) or -12
; (locked). The receiver uses an atomic exchange to take the lock, reads
; records from offset 8 to USED, resets USED to 8, then clears the lock.
; EVENT_IPC is level triggered. Removing or moving any page in the
; receive area unregisters the queue, including during heap shrink.
PROCESS_IPC_REGISTER = 43
PROCESS_IPC_SEND = 44
; Alternative record layout for source ports using a process ID.
; Same 64-bit queue pointer, lock, USED word, target TID and SEND operation.
; Each record contains u32 process ID, u32 length, then the payload.
PROCESS_IPC_REGISTER_PID = 87
; Main thread only. RSI and RDX specify a TID-format queue as for REGISTER.
; R10=0 returns the oldest live peer TID with an identical loaded RX image
; that opted in via JOIN, leaving the caller's queue unchanged. With no
; peer (or R10=1), register the caller as a receiver and return zero.
; R10=2 behaves like 0 except that a child launched by a matching
; receiver registers independently, preserving the full argument page.
; Unregister or replace via REGISTER to stop accepting new launches.
PROCESS_IPC_JOIN = 88
IPC_JOIN_INDEPENDENT = 1
IPC_JOIN_EXTERNAL = 2
IPC_PID_DATA = 8
IPC_LOCK = 0                    ; u32, zero when available
IPC_USED = 4                    ; u32 including queue header
IPC_HEADER = 8
IPC_SENDER = 0                  ; u64 sender TID
IPC_LENGTH = 8                  ; u64 payload length
IPC_DATA = 16
IPC_MAX_BYTES = 65536

; Double-mapped private memory (original function 68.29). ALLOC takes
; RSI = nonzero byte size N, a multiple of 4096. On success RAX is the
; RW/NX base. The next N bytes at base + N alias the first N. FREE takes
; RSI = original base and removes both mappings. Errors are negative.
PROCESS_RING_ALLOC = 45
PROCESS_RING_FREE = 46
PROCESS_RING_MAX_BYTES = 64 * 1024 * 1024

; Page-granular private blocks (original 68.11/12/13/20). The arena is
; available at launch. INIT returns its total byte capacity, independent
; of SYSTEM_HEAP_RESIZE. ALLOC and RESIZE return a page-aligned RW/NX
; base or a negative error. Failed growth retains the old allocation.
PROCESS_HEAP_INIT = 47
; Reserve a private range without backing frames. Data access or a
; syscall buffer touch commits zero pages. FREE and RESIZE use the same
; exact base as ALLOC. A later fault can fail under memory pressure.
PROCESS_BLOCK_RESERVE = 92      ; RSI = nonzero bytes
; Aligned blocks have ordinary allocation heads, no hidden prefix.
; RSI = nonzero bytes, RDX = power-of-two byte alignment, R10 = 0 for
; committed or 1 for first touch. The prefix remains available to others.
PROCESS_BLOCK_ALIGNED = 94
; RSI = exact live base. Returns a page-rounded 64-bit byte count,
; including any reserved or decommitted pages, or a negative error.
PROCESS_BLOCK_SIZE = 95
PROCESS_BLOCK_ALLOC = 48        ; RSI = nonzero bytes
PROCESS_BLOCK_FREE = 49         ; RSI = exact block base, returns 0 on success
; Original 68.26. RSI = block base, RDX = offset rounded down to a page,
; R10 = positive byte count rounded up separately. Keeps the virtual range,
; returns 0 on success. Subsequent data access supplies a fresh zero page.
PROCESS_BLOCK_DECOMMIT = 60
PROCESS_BLOCK_RESIZE = 50       ; RSI = base (0 allocates), RDX = bytes (0 frees)

; Whole-file load (original 68.27). RSI = UTF-8 path or tagged path.
; RAX = private block, RDX = file bytes. Free with PROCESS_BLOCK_FREE.
; Empty files return a freeable block with size zero. KPCK methods 1, 65
; and 129 return the unpacked bytes. Both packed and unpacked blocks must
; fit during decoding, each at most KPCK_FILE_MAX. All errors return
; RAX < 0 and RDX = 0.
KPCK_FILE_MAX = 256 * 1024 * 1024
PROCESS_LOAD_FILE = 51
; Original 68.28. Same result and ownership. RDX = 0 for default path
; tags or FILE_PATH_CP866, FILE_PATH_UTF16LE, FILE_PATH_UTF8 from
; file-path.inc to decode starting at the very first byte.
PROCESS_LOAD_FILE_ENCODED = 73

; Original 18.18. RSI = live lifetime TID, not a reusable thread index.
; Stops a worker before returning 0. Targeting the caller worker exits
; it. An external main TID requests process close like SYSTEM_TERMINATE.
; Returns -3 if gone, -5 for own main, -12 if an AP has not stopped.
PROCESS_THREAD_TERMINATE = 52

; Original 66.4/5. RSI = Set 1 code (bit 7 break, bit 8 E0, 0 modifier
; transition). RDX = 0xACS for Alt/Ctrl/Shift. Each nibble selects none
; (0), exactly one (1), both (2), left only (3) or right only (4).
; Registering twice is idempotent. Removal affects only the caller.
; A match wakes EVENT_KEY even without focus. SYS_READ_KEY returns
; RAX = 2, RDX = scan code, R8 = modifier snapshot (LS,RS,LC,RC,LA,RA).
; The per-process FIFO retains the last 120 events across focus changes.
PROCESS_HOTKEY_REGISTER = 53
PROCESS_HOTKEY_UNREGISTER = 54
PROCESS_HOTKEY_LIMIT = 256
PROCESS_HOTKEY_QUEUE = 120

; Thread creation (original 51.1). RSI = executable entry, RDX = argument.
; CREATE returns a thread slot and uses the built-in stack. IDENTIFIED
; returns RAX = lifetime TID and RDX = slot, with R10 = private block
; base, R8 = initial RSP (zero uses block end). Both zero use the built-in
; stack. R10 = -1 resolves the block containing R8-1 from the exclusive
; stack top supplied by a C program. A custom stack needs at least one page below its 8-byte-aligned
; RSP. Its contents are preserved. The block remains caller-owned, and
; cannot be resized, freed or registered for IPC until the thread exits.
; At entry RDI = argument, RSI = PID, RDX = slot. Exit with THREAD_EXIT.
PROCESS_THREAD_CREATE = 2
PROCESS_THREAD_EXIT = 3
PROCESS_THREAD_CREATE_IDENTIFIED = 55

; Original 68.14 / SendEvent. A signal is a code and five data dwords.
; The kernel clears the reserved priority byte at offset 2. Signals are
; independent of the thread mailbox and queued IPC. EVENT_SIGNAL remains
; set until the FIFO is drained. Failed copies do not remove the record.
PROCESS_SIGNAL_SEND = 56        ; RSI live TID, RDX signal pointer -> 0, -12 if full
PROCESS_SIGNAL_WAIT = 57        ; RSI output, RDX timeout ticks (0 poll, -1 forever)
; WAIT returns RAX = 24 and RDX = sender TID (zero for kernel signals),
; RAX = 0 on timeout or a signed error.
PROCESS_SIGNAL_BYTES = 24
PROCESS_SIGNAL_CAPACITY = 16

; Original 68.24/25, per thread. HANDLER takes RSI = image entry or
; zero to remove, RDX = vector bit mask, R10 = optional fallback stack
; top. Returns the previous handler, effective mask and fallback top in
; RAX, RDX and R8. STATE takes RSI = vector, RDX = 0 or 1 and returns
; the previous bit. Unsupported vectors are ignored during registration.
PROCESS_EXCEPTION_HANDLER = 58
PROCESS_EXCEPTION_STATE = 59
PROCESS_EXCEPTION_VECTORS = 0x000b7c7b ; DE DB BP OF BR UD TS NP SS GP PF MF AC XM
; Handler runs in user mode with original GPRs and the following stack
; frame. Exception delivery clears its mask bit before entry. Use RET 32
; to resume at the saved instruction (or edit EXCEPTION_IP first). If the
; interrupted stack cannot take a frame, RET 32 leaves RSP on the fallback
; stack. The handler may switch stacks itself using EXCEPTION_OLD_SP.
EXCEPTION_IP = 0
EXCEPTION_VECTOR = 8
EXCEPTION_ERROR = 16
EXCEPTION_ADDRESS = 24         ; page fault VA, otherwise zero
EXCEPTION_OLD_SP = 32
EXCEPTION_FRAME_BYTES = 40

; Controlled page fault, original EXPT convention. Set EDI to this tag
; and RSI to a distinct user RX continuation around a memory access.
; On a page fault only RIP changes. No stack frame is pushed and the
; registered handler stays armed. Clear RDI after the guarded access.
; Invalid continuations follow normal exception dispatch.
PROCESS_EXCEPTION_CONTROL = 'EXPT'

; Start a supervised native process (original 70.7 debug flag). Same
; inputs and result as PROCESS_SPAWN_IDENTIFIED. A successful load parks
; the child before its first user instruction. Control is restricted to
; the launching parent. If it exits, attached children are terminated.
PROCESS_SPAWN_SUSPENDED = 61
; Original 80.7. RSI path, RDX optional NUL-terminated argument bytes.
; R10 = 0 (auto with path tags) or FILE_PATH_* in file-path.inc. R8 = 0
; or SPAWN_DEBUG to suspend before entry. Other flags are rejected.
; Success returns PID in RAX and the initial TID in RDX.
PROCESS_SPAWN_ENCODED = 77
SPAWN_DEBUG = 1
; RSI = child PID, RDX = operation from original 69. Returns 0, -1 for
; unknown operation, -3 for a missing, detached or unrelated process.
; Control applies to all its threads and preserves underlying waits.
PROCESS_CHILD_CONTROL = 62
CHILD_DETACH = 3                ; resume and relinquish control
CHILD_SUSPEND = 4
CHILD_RESUME = 5
CHILD_TERMINATE = 8             ; request exit even while suspended

; Read a stopped, supervised child's user registers (original 69.1).
; RSI = child PID, RDX = thread index, R10 = writable context buffer.
; A waiting thread reports its saved syscall entry, not kernel registers.
; Returns -3 for an unrelated, detached or missing target, -12 while busy.
PROCESS_CHILD_CONTEXT = 71
CHILD_CONTEXT_BYTES = 18*8
; Qwords: RIP RSP RFLAGS RAX RBX RCX RDX RSI RDI RBP R8 R9 R10 R11 R12 R13 R14 R15

; Write one user register of a stopped child (original 69.2).
; RSI = PID, RDX = thread slot, R10 = context qword index, R8 = value.
; A blocked syscall remains read-only (-12). RIP must be executable,
; RSP must have writable space below it. IF and bit 1 stay set.
PROCESS_CHILD_SET_REGISTER = 81
; Same PID and thread slot as STEP, R10 = executable user address.
; Stop before that instruction, including an immediate hit at current RIP.
PROCESS_CHILD_RUN_TO = 82

; RSI attached child PID, RDX thread index, R10 pointer to a fixed record:
; u32 address count (1..257), u32 instruction limit (zero = unlimited),
; 257 u64 executable addresses. Stop after at least one instruction when
; either condition matches. Reuse a breakpoint at the current RIP safely.
PROCESS_CHILD_RUN_UNTIL = 85
CHILD_TARGET_LIMIT = 257         ; 256 persistent plus one temporary
CHILD_TARGET_BYTES = 8 + 8 * CHILD_TARGET_LIMIT
; Check one candidate execution address in R10 without resuming the child.
PROCESS_CHILD_CHECK_TARGET = 86

; Read resident user bytes of the caller's stopped, supervised child.
; RSI = PID, RDX = child VA, R10 = writable CHILD_READ_BYTES buffer.
; RAX = bytes copied up to the first unmapped page, or a negative status.
PROCESS_CHILD_READ = 72
CHILD_READ_BYTES = 128

; KolDbg s [count]. Only the selected user thread can run while stepping.
; RSI = stopped child PID, RDX = thread index, R10 = count (1..2^32-1).
; Returns zero when armed. SYSCALL counts once on its return to user mode.
PROCESS_CHILD_STEP = 79
; RSI = child PID. Same ownership checks as PROCESS_CHILD_CONTROL.
PROCESS_CHILD_STATUS = 80
CHILD_STOPPED = 1
CHILD_RUNNING = 2
CHILD_STEPPING = 3

; SYS_PROCESS 91. RSI writable destination, RDX byte count 0..256.
; RAX count, -6 CPU lacks RDRAND, -7 retry limit, -1 size, -11 range.
PROCESS_RANDOM_BYTES = 91
