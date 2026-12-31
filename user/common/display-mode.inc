; SYS_SYSTEM, RSI = display operation. Sizes are width | height << 16.
; Original 61.1/2/3, sampled together. Unlike DISPLAY_QUERY, the packed
; result is width<<16 | height. RDX bits per pixel, R8 bytes per scanline
; including padding, R9 channel order. This does not map either surface.
SYSTEM_GRAPHICS_INFO = 175
GRAPHICS_DESKTOP = 0           ; RSI logical desktop backing
GRAPHICS_OUTPUT = 1            ; RSI current physical GOP / virtio scanout
GRAPHICS_RGBX = 0              ; low address first
GRAPHICS_BGRX = 1

SYSTEM_DISPLAY_MODE = 94
DISPLAY_QUERY = 0              ; RAX scanout, RDX backend and flags, R8 host size, R9 ticks left
DISPLAY_PREVIEW = 1            ; RDX requested size, zero selects the host's preferred size
DISPLAY_KEEP = 2
DISPLAY_REVERT = 3
; Physical output bounds anchored at (0,0). GET returns active bounds in
; RAX and full scanout size in RDX. SET takes packed dimensions in RDX.
; Each axis can be zero (follow output) or 0xffff (leave unchanged).
DISPLAY_LIMIT_GET = 4
DISPLAY_LIMIT_SET = 5
; Logical desktop with on-demand backing up to DISPLAY_MAX_WIDTH/HEIGHT. Zero restores the native
; axis, 0xffff preserves it. Read the result with SYSTEM_SCREEN_INFO.
DISPLAY_LOGICAL_SET = 6
DISPLAY_LOGICAL_FOLLOW = 7     ; RDX zero, follow effective scanout until next SET
; Coffee Lake SST. RAX millihertz, RDX bytes port/lanes/bpc/pipe,
; RDX bytes 4..7: last DPCD probe AUX channel (1=B), fault, hardware
; retries, format (1, zero if absent). Fault: 0 none, 1 no route, 2 busy,
; 3 hardware timeout, 4 receive error, 5 DEFER limit, 6 rejected,
; 7 malformed response, 8 controller did not finish.
; R8 symbol clock kHz, R9 bytes link flags/rev/max rate/max lanes
; and live frame counter in bits 63:32. Link flags 1 caps, 2 matching
; rate and lane count, 4 all lanes locked and aligned. Bits 3..5 are
; 0 monitoring, 1 unplugged, 2 checking, 3 clock recovery, 4 channel
; equalization, 5 verification, 6 error. Bit 6 indicates retraining success.
DISPLAY_DP_LINK = 8
; RDX writable snapshot, R10 exact size. Header: count, period (cycles),
; deferred passes, cycles/sec. Entries: submission TSC, composition cycles,
; output cycles, motion-to-submit cycles, native compare bytes, flags.
; Low two bits: 0 software / 1 pipe / 2 watchdog / 3 forced. Bit 2 partial.
; Bit 3 selects transfer bytes instead of comparison bytes. Bit 4 means
; the transfer was submitted to BCS. Time to live then includes GPU work.
; Bit 7 indicates bits 5..6 contain the peak number of APs working on
; one client during composition. Bits 8..15 count APs doing scanout
; or GPU source writeback independently. Bits 16..63 hold cycles
; from CPU submission to first observed PLANE_SURFLIVE, zero if unknown.
DISPLAY_FRAME_STATS = 11
DISPLAY_FLIP_SET = 12         ; foreground only, RDX 1 request, 0 return to GOP
DISPLAY_FLIP_WANTED = 0x80000
DISPLAY_FLIP_LIVE = 0x100000  ; PLANE_SURFLIVE confirmed at least one flip
DISPLAY_FLIP_FAULT = 0x200000
DISPLAY_BLT_SET = 13           ; foreground opt-in on the F12 private plane
DISPLAY_BLT_WANTED = 0x400000
DISPLAY_BLT_LIVE = 0x800000    ; full trial verified after GPU completion
DISPLAY_BLT_FAULT = 0x1000000
DISPLAY_BLT_PAIR = 0x2000000   ; two verified private GPU destinations
DISPLAY_CPU_FLIP_ONLY = 0x4000000 ; BCS cannot copy this pixel order or pitch
FRAME_SAMPLE_COUNT = 64
FRAME_SAMPLE_BYTES = 48
FRAME_STATS_BYTES = 32 + FRAME_SAMPLE_COUNT*FRAME_SAMPLE_BYTES
; Same snapshot as 11, followed by four u64s for the most recent title
; move gesture: tiled client paints, paints skipping at least one tile,
; candidate bytes and skipped bytes. Not limited to the last 64 frames.
DISPLAY_DRAG_STATS = 14
DRAG_STATS_BYTES = FRAME_STATS_BYTES + 32
; Same prefix as 14. Independent u64 upload sequence and a circular
; array of successful, non-empty BLIT / BLITTER submissions. Each has
; five u64s: end TSC, validation, worker and damage cycles, next frame
; sequence. Four u32s: input bytes, backing bytes stored, dense KiB and
; helper CPUs that claimed rows. The next GOP submission can be unrelated.
DISPLAY_UPLOAD_STATS = 15
UPLOAD_SAMPLE_BYTES = 56
UPLOAD_STATS_BYTES = DRAG_STATS_BYTES + 8 + FRAME_SAMPLE_COUNT*UPLOAD_SAMPLE_BYTES
; Same prefix as 15, then one bit per frame ring slot. Set if at least
; one native scanout worker actually processed an AVX2 span in that frame.
DISPLAY_VECTOR_STATS = 16
; Native GOP only. RDX = visible height in pixels (0 restores all rows,
; 0xffff reads the active height). Does not scale or crop the framebuffer.
DISPLAY_BOTTOM = 17
VECTOR_STATS_BYTES = UPLOAD_STATS_BYTES + 8
; Original 18.24. Set logical desktop and visible output bounds together.
; Both axes must fit the current physical mode and desktop canvas range.
DISPLAY_DRAW_LIMITS = 9
DISPLAY_VIEWPORT_SET = 10      ; foreground GOP only, RDX 0 Fit, 1 Fill, 2 Safe, 3 Inset panel
DISPLAY_INSET_PANEL = 0x10000  ; QUERY flag, mode 3 available
DISPLAY_VIEWPORT = 0x2000      ; QUERY flag, RDX bits 14..15 hold the current mode
DISPLAY_GOP_WC = 0x40000      ; QUERY, PAT write combining on framebuffer pages
DISPLAY_INTEL_CURSOR = 0x20000 ; QUERY, live base confirms the hardware pointer
DISPLAY_INTEL_DP = 0x1000
DISPLAY_FOLLOWING = 0x800
DISPLAY_LOGICAL_MIN_WIDTH = 800
DISPLAY_LOGICAL_MIN_HEIGHT = 480
DISPLAY_VIRTIO = 1
DISPLAY_GOP = 2
DISPLAY_MANUAL = 0x100
DISPLAY_PENDING = 0x200
DISPLAY_OWN_PREVIEW = 0x400
DISPLAY_MIN_WIDTH = 320
DISPLAY_MIN_HEIGHT = 240
DISPLAY_MAX_WIDTH = 4096
DISPLAY_MAX_HEIGHT = 3072
