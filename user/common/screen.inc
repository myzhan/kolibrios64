; Logical desktop coordinates, independent of the guest scanout size.
; Original 37.7. The front window atomically drains both accumulated
; signed 16-bit axes, including reports outside its client. High word
; horizontal (+right), low vertical (+down). A focus change resets both.
; Other windows get zero. Does not drain the hit-tested client queues.
SYSTEM_POINTER_WHEEL = 182
SYSTEM_POINTER_SCROLL = 50     ; RAX = signed wheel steps, RDX = sampled client x | y<<16
SYSTEM_POINTER_HSCROLL = 102   ; same contract, positive steps move right
; Original 48.5 and 48.4. Coordinates are inclusive. A single snapshot
; returns the desktop excluding the taskbar and the native frame height.
SYSTEM_SCREEN_WORKAREA = 161   ; RAX = left<<16 | right, RDX = top<<16 | bottom
                               ; R8 = caption height, in logical pixels
; Original 48.6. RSI = left<<16 | right, RDX = top<<16 | bottom.
; Signed inclusive ends. A reversed or equal pair preserves that axis.
; Clipped to the area outside the panel, 0x7fff on both axes restores it.
; Returns -1 without changes if the result cannot fit a 128x25 frame.
; A new display or taskbar layout resets this desktop-wide setting.
SYSTEM_SET_WORKAREA = 183
SYSTEM_SCREEN_INFO = 9         ; RAX = width | height << 16
SYSTEM_SCREEN_READ = 10        ; RSI = BGRX output, RDX = x | y << 16,
                               ; R10 = width | height << 16, RAX = bytes
SYSTEM_SCREEN_READ_CLEAN = 112 ; same rectangle without the pointer overlay
; Original 18.15. Foreground window only, blocked during a menu or drag.
; RAX = status. On success RDX = previous position and R8 = new center,
; each packed x | y<<16. Does not generate button events or input activity.
SYSTEM_CENTER_POINTER = 165
; Original 34. RSI = X and RDX = Y. RAX = reusable thread slot,
; RDX = PID, R8 = packed position in the frame, R9 = window TID.
; Desktop returns zero owners with screen coordinates. Out of bounds
; returns zero in every field. Slot numbering matches PROCESS_THREAD_SLOT.
SYSTEM_SCREEN_OWNER = 166
; Original 35. RSI = y * logical width + x. RAX = 0x00RRGGBB from
; the composed screen without the cursor, or a negative error.
SYSTEM_SCREEN_PIXEL = 167
; Original 37.1, with the matching 37.0 and 37.2 sampled together.
; RAX = x<<16 | y in displayed client pixels, two signed words, zero
; extended to 64 bits even outside the client. Negative RAX means an
; unavailable client (including shaded). RDX buttons, R8 width | height<<16,
; R9 absolute x<<16 | y. Does not consume clicks or require focus.
SYSTEM_POINTER_CLIENT = 180
; Original 37.3. Non-consuming snapshot of the most recent pointer
; report. EAX bits 0..7 held, 8..10 pressed, 16..18 released, plus
; flags below. EDX/R8D/R9D are full held/pressed/released masks (32 buttons).
SYSTEM_POINTER_BUTTONS = 181
POINTER_VERTICAL_WHEEL = 1 shl 15
POINTER_HORIZONTAL_WHEEL = 1 shl 23
POINTER_DOUBLE_LEFT = 1 shl 24
SYSTEM_SCREEN_POINTER = 11     ; RAX = x | y << 16, RDX = mouse button mask
SYSTEM_POINTER_EXT = 133       ; pop client button edge, RAX changed bits 3..31 (zero if empty)
                               ; RDX full sampled chord, R8 low dword client xy, high dword tick
POINTER_BUTTON_SIDE = 8
POINTER_BUTTON_EXTRA = 16
SYSTEM_SCREEN_CAPTURE = 12     ; take a stable snapshot, RDX = width | height << 16
SYSTEM_SCREEN_CAPTURE_READ = 13 ; read the snapshot like SYSTEM_SCREEN_READ
SYSTEM_SCREEN_DROP = 14        ; release the caller's snapshot
SYSTEM_SCREEN_WINDOW = 15      ; RSI = 1 to minimize own window, 0 to raise
SYSTEM_WINDOW_PLACE = 31       ; RSI = width | height << 16, RDX = left | top << 16,
                               ; R10 = window flags. Frame (24px title included)
                               ; must fit max(current desktop, 1024x768) per axis.
                               ; A failed resize leaves the previous client intact.
WINDOW_LAYER_DESKTOP = -2
WINDOW_LAYER_BACK = -1
WINDOW_LAYER_NORMAL = 0
WINDOW_LAYER_TOP = 1
WINDOW_TOPMOST = WINDOW_LAYER_TOP
; RSI = operation, RDX = PID or live TID (0 for caller), R10 = signed
; layer for SET. PID selects the main window. TID selects the thread's current window.
; RAX = status. GET returns the signed layer in RDX on success.
SYSTEM_WINDOW_CONTROL = 99
WINDOW_GET_LAYER = 0
WINDOW_SET_LAYER = 1
WINDOW_MINIMIZE = 2
WINDOW_RESTORE = 3             ; keep the current keyboard focus
WINDOW_ACTIVATE = 4            ; restore and focus
WINDOW_ALLOW_SHADE = 5         ; add a shade button to the caller's title bar
WINDOW_TOGGLE_SHADE = 6        ; roll up or expand the caller's client
; Self only. Opt in after PLACE with R10 = minimum width | height << 16.
; When EVENT_WINDOW_RESIZE is ready, query the latest size with R10 = 0.
; Reserve the user buffer, then pass the returned packed size in R10 to
; commit. RAX = packed size or negative error (busy if the target changed).
WINDOW_ALLOW_RESIZE = 7
WINDOW_RESIZE = 8
WINDOW_DEACTIVATE = 9         ; move to the back without minimizing
; Global operations take RDX = 0. GET_ACTIVE returns the keyboard owner
; PID in RDX and window TID in R8 (both zero for desktop). Minimize returns
; the number changed in RDX. MINIMIZE_ALL skips @ utilities and the panel.
WINDOW_GET_ACTIVE = 10
WINDOW_MINIMIZE_ACTIVE = 11
WINDOW_MINIMIZE_ALL = 12
; Own window only. R10 contains four 16-bit fields, low to high:
; frame left, frame top, client width and height in pixels. 0xffff keeps
; a field. Same bounds as PLACE. Maximized windows ignore the request.
; Preserves layer/focus. Resize clears the client. Wait for EVENT_REDRAW.
WINDOW_CHANGE = 13
WINDOW_KEEP = 0xffff
; By default all threads use the main window. A worker can attach a
; separate top-level window (one of 15 system-wide worker slots) with RDX = R10 = 0.
; The worker now draws, reads input and receives EVENT_WINDOW_CLOSE for
; that window. DETACH with zero arguments releases it and resumes sharing.
; Thread exit and termination release an attached window automatically.
WINDOW_ATTACH = 14
WINDOW_DETACH = 15
; RDX = own PID (main), live TID (bound window), or zero (current).
; R10 = 0. Post EVENT_REDRAW to each thread sharing that window without
; activation. Repeated requests coalesce. Foreign windows return -5.
WINDOW_REQUEST_REDRAW = 16
; Caller window only, RDX = R10 = 0. Same geometry and resize event as
; the maximize/restore button. Hidden or minimized clients return busy.
WINDOW_TOGGLE_MAXIMIZE = 17
; RSI = bytes (0 outside, 1 inside), or null to clear; RDX = log2(tile side).
; Mask dimensions are the window's normal frame, including the title bar,
; divided by tile side. The kernel copies the mask. RAX = status.
SYSTEM_WINDOW_SHAPE = 100
WINDOW_SHAPE_MAX_SCALE = 10
; RSI = composition mode for the caller's client. The frame remains opaque.
SYSTEM_WINDOW_COMPOSITE = 107
WINDOW_COMPOSITE_OPAQUE = 0
WINDOW_COMPOSITE_OR = 1         ; display the backdrop OR the client's RGB pixels
; RAX = latest USB digitizer sample. Zero until a digitizer reports, and
; after removal. Bits 0..15 carry normalized pressure while in contact.
SYSTEM_DIGITIZER_SAMPLE = 108
DIGITIZER_PRESSURE_MASK = 0xffff
DIGITIZER_HAS_PRESSURE = 1 shl 16
DIGITIZER_CONTACT = 1 shl 17
DIGITIZER_ACTIVE = 1 shl 18
DIGITIZER_TOUCH = 1 shl 19
DIGITIZER_PRESENT = 1 shl 20
SYSTEM_POINTER_WINDOW = 32     ; RAX = screen x | y << 16, RDX = owner PID (0 for desktop),
                               ; R8 = coordinates relative to the owner's frame
SYSTEM_SCREEN_PICK = 33        ; RSI = packed BGRX buffer, R10 = odd square side (1..63)
                               ; RDX = previous left press token, -1 to ignore old presses
                               ; RAX = bytes, RDX = current token, R8 = sampled center
; Original 15.8. Drain this thread's accumulated background updates:
; RAX = left<<16 | right, RDX = top<<16 | bottom, R8 = 1 if available.
; Zero in all fields if empty. Waiting for EVENT_BACKGROUND consumes
; just the notification. Reading the rectangle consumes both.
SYSTEM_BACKGROUND_DAMAGE = 184
; Original 15.9. Request a background redraw. RSI/RDX packed as above,
; inclusive logical display coordinates. RAX = 0 or -1 for invalid bounds.
SYSTEM_BACKGROUND_REDRAW = 185
SYSTEM_BACKGROUND = 34         ; RSI = packed BGRX, RDX = width | height << 16, R10 = mode
BACKGROUND_DEFAULT = 0
BACKGROUND_TILE = 1             ; up to BACKGROUND_MAX_WIDTH by BACKGROUND_MAX_HEIGHT pixels
BACKGROUND_GRADIENT = 2         ; stretched 2x2 color corners
BACKGROUND_STRETCH = 3          ; scaled to fill the desktop
BACKGROUND_PERSIST = 0x100      ; save the current backdrop to the boot volume
; Original 15.1/5/3 in a single upload. Tiled or stretched images only.
BACKGROUND_BGR24 = 0x200       ; tightly packed BGR triples, no row padding
; Original 15.5. Patch a live raster in its original compact BGR order.
; RSI source, RDX byte offset, R10 nonzero byte count. Redraws on success.
; No persistence. Returns 0, -1 invalid range/mode, -11 bad user memory.
SYSTEM_BACKGROUND_WRITE = 171
; Original 15.2. RSI compact BGR byte offset, RDX low 24 bits of RGB.
; Like BACKGROUND_PIXEL the offset may fall between pixels. Requires a
; tiled or stretched raster. Returns 0 on success or -1 for invalid input.
SYSTEM_BACKGROUND_SET_PIXEL = 172
BACKGROUND_TILE_MAX = 256      ; conventional square tile used by native editors
BACKGROUND_MAX_WIDTH = 1024
BACKGROUND_MAX_HEIGHT = 768
; The raster modes also accept strips up to 4096 x 16.
BACKGROUND_STRIP_WIDTH = 4096
BACKGROUND_STRIP_HEIGHT = 16
SYSTEM_WINDOW_TITLE = 35       ; RSI = UTF-8 caption, RDX = bytes (0 resets), CP866 glyphs
SYSTEM_WINDOW_GEOMETRY = 40    ; RAX = displayed client left | top << 16, RDX = width | height << 16
                               ; a shaded window has zero client height
SYSTEM_INPUT_ACTIVITY = 41     ; RAX = input sequence, RDX = keyboard modifier bits (bits 0,1 = Shift)
; R8 = side-specific modifier bits, left then right for Shift, Ctrl, Alt and Win.
INPUT_SIDE_RCTRL = 8
INPUT_SIDE_LWIN = 64
INPUT_SIDE_RWIN = 128
INPUT_ACTIVITY_CTRL = 4       ; either Control key is held
INPUT_ACTIVITY_CAPS = 0x10    ; Caps Lock is on
INPUT_ACTIVITY_NUM = 0x20     ; Num Lock is on
INPUT_ACTIVITY_SCROLL = 0x40  ; Scroll Lock is on
INPUT_ACTIVITY_LOCKS = INPUT_ACTIVITY_CAPS or INPUT_ACTIVITY_NUM or INPUT_ACTIVITY_SCROLL
SYSTEM_WINDOW_CLOSE_EVENTS = 72 ; RSI = 1 to receive close requests, 0 for default close
SYSTEM_WINDOW_VISIBLE = 82     ; RSI = 0 withdraws own window and task button, 1 shows it
SYSTEM_WINDOW_CURSOR = 87      ; RSI = packed BGRA pixels (alpha zero is transparent), or zero to reset
                               ; RDX = width | height<<16 | hotspot_x<<32 | hotspot_y<<48
                               ; R10 = client x | y<<16 | width<<32 | height<<48, or zero for whole client
WINDOW_CURSOR_MAX = 64
; Original 37.4, 37.5 and 37.6. Handles are private to
; a process. Each window has its own selection. Zero selects the default.
; LOAD takes a source pointer in RSI and a mode in RDX. Returns a handle.
; CUR files use a 32x32 uncompressed DIB, 1/4/8/24/32 bpp, AND mask.
SYSTEM_CURSOR_LOAD = 177
SYSTEM_CURSOR_SELECT = 178      ; RSI handle, RAX previous handle (0 for direct upload)
SYSTEM_CURSOR_DELETE = 179      ; RSI handle, RAX 0, resets windows using it
CURSOR_LOAD_FILE = 0            ; NUL-terminated path, R10 FILE_PATH_* or 0
CURSOR_LOAD_MEMORY = 1          ; CUR data, R10 file length
CURSOR_LENGTH_FROM_CUR = -1     ; optional R10 for 37.4 callers without a length
CURSOR_LOAD_INDIRECT = 2        ; 32x32 BGRA, RDX = 0xXXYY0002
CURSOR_FILE_MAX = 16383
CURSOR_HANDLE_LIMIT = 8
CURSOR_BITMAP_BYTES = 32*32*4
WINDOW_TITLE_MAX = 63
; Use the application's caption when launched with its filename through Files or a panel.
macro set_native_caption label
        lea     rsi, [label]
        mov     edx, label.end - label
        mov     edi, SYSTEM_WINDOW_TITLE
        mov     eax, SYS_SYSTEM
        syscall
end macro
SCREEN_READ_MAX_PIXELS = 4096

; Full-screen access is exclusive to the foreground task. Upload complete
; logical scanlines in order, then present a frame and set cursor visibility.
SYSTEM_FULLSCREEN = 28
FULLSCREEN_ACQUIRE = 0
FULLSCREEN_UPLOAD = 1          ; RDX source, R10 first row, R8 row count
FULLSCREEN_PRESENT = 2         ; RDX = 1 to show the cursor, 0 to hide it
FULLSCREEN_RELEASE = 3
FULLSCREEN_CURSOR = 4          ; RDX = 1 to show the cursor, 0 to hide it
FULLSCREEN_UPLOAD_REVERSE = 5   ; same upload, starting at the last scanline batch
; Acquire the current logical size. RDX returns width | height << 16.
; Uploads use that packed BGRX row width until release, even on host resize.
FULLSCREEN_ACQUIRE_NATIVE = 6

; Native equivalents of style 48.3 and 48.2. RSI points at RDX bytes of
; the table prefix. Return bytes transferred or a negative status. Use
; SYSTEM_REFRESH_SCREEN after a batch of writes to notify other clients.
SYSTEM_GET_COLORS = 120
SYSTEM_SET_COLORS = 121
SC_FRAME = 0
SC_GRAB = 4
SC_WORK_DARK = 8
SC_WORK_LIGHT = 12
SC_GRAB_TEXT = 16
SC_WORK = 20
SC_WORK_BUTTON = 24
SC_WORK_BUTTON_TEXT = 28
SC_WORK_TEXT = 32
SC_WORK_GRAPH = 36
SC_BASE_SIZE = 40
SC_MAX_SIZE = 192
SYSTEM_GET_BUTTON_STYLE = 123  ; 0 flat, 1 gradient
SYSTEM_SET_BUTTON_STYLE = 124  ; RSI bit 0, notify all windows
SYSTEM_SET_SKIN = 122          ; RSI = raw SKIN v1, RDX = size. Returns 0 or -errno.
; 48.8/13. RSI = NUL-terminated path, RDX = FILE_PATH_* or 0 for
; default UTF-8 with optional tag. Raw SKIN and KPCK files accepted.
SYSTEM_SET_SKIN_PATH = 162     ; RAX = 0 or negative error
; 48.7. Original SKIN_PARAMS margins, in source pixels.
SYSTEM_SKIN_MARGINS = 163      ; RAX = left<<16 | right, RDX = top<<16 | bottom
SKIN_MAX_BYTES = 65536
SYSTEM_RELOAD_SAVER = 125      ; reload [screensaver] and reset the idle deadline
; Original 39.2/3 read source pixels, independent of the current viewport.
; When ROW info is zero the default/gradient source is the 1024x768 cache.
SYSTEM_BACKGROUND_PIXEL = 168 ; RSI BGR byte offset, RAX = 0x00RRGGBB or -errno
SYSTEM_BACKGROUND_RECT = 169  ; RSI packed dword output, RDX = x<<16 | y,
                              ; R10 = w<<16 | h. RAX = 0 or negative error.
; Original 15.4. RSI = BACKGROUND_TILE or BACKGROUND_STRETCH. Re-map
; the current raster without uploading or persisting it. Default and
; gradient are materialized as logical desktop rasters. RAX = status.
SYSTEM_BACKGROUND_MODE = 170
SYSTEM_BACKGROUND_ROW = 126    ; RSI writable BGRX row, RDX logical y, R10 byte capacity
; RDX=-1 returns width | height<<16 | mode<<32, or zero for a non-raster.
; RDX=65536+y reads the original row of a raster wider than 1024 pixels.

; Native 65 (and 7 at depth 24). RSI pixels, EDX width<<16 | height,
; R10D client x<<16 | y (unsigned). Right/bottom clipped to the client.
; R8 palette of 2^depth dword RGB entries for 1/2/4/8, ignored otherwise.
; R9D depth. R9 high dword = signed bytes to add after each packed row.
; Low depths are MSB-first. 9 = gray byte, 15/16 = RGB555/565 words,
; 24/32 = BGR/BGRX. Returns 0, -1 invalid format/size, -11 bad buffer.
SYSTEM_PUT_IMAGE = 154
IMAGE_ROW_DELTA_SHIFT = 32

; Native 73, copy a 32-bit bitmap. RSI flags, RDX -> 48-byte record.
; The source and destination rectangles are clipped together. Destination
; offsets refer to the frame unless BLIT_CLIENT_RELATIVE is set. The title
; bar is protected in either mode. Only the original copy ROP is supported.
SYSTEM_BLIT_BITMAP = 155
BLIT_CLIENT_RELATIVE = 1 shl 29
BLIT_DST_X = 0                  ; signed dword
BLIT_DST_Y = 4
BLIT_WIDTH = 8                  ; unsigned requested extent, no scaling
BLIT_HEIGHT = 12
BLIT_SRC_X = 16                 ; signed dword
BLIT_SRC_Y = 20
BLIT_SRC_WIDTH = 24            ; unsigned bitmap dimensions
BLIT_SRC_HEIGHT = 28
BLIT_PIXELS = 32               ; qword, points to first logical BGRX row
BLIT_STRIDE = 40               ; signed dword bytes, abs >= source width*4
BLIT_RESERVED = 44             ; dword zero
BLIT_RECORD_BYTES = 48

; Native 1, 13 and 38. ESI / EDX are the X / Y arguments, R10D is
; 0x00RRGGBB. Unsigned client coordinates, clipped to the current window.
SYSTEM_PUT_PIXEL = 156          ; x, y
SYSTEM_DRAW_RECT = 157          ; x<<16 | width, y<<16 | height
SYSTEM_DRAW_LINE = 158          ; x1<<16 | x2, y1<<16 | y2, both ends included
DRAW_INVERT = 0x01000000        ; pixel and line, ignores RGB
DRAW_GRADIENT = 0x80000000      ; rectangle, blue decreases by one per row

; Native 4 / 47. ESI packs signed client x<<16 | y. EDX is RGB plus
; flags below. R9D is background RGB, or R9 points at {u32 width,height;
; u32 pixels[height][width]} for redirected drawing. These modes exclude
; one another. Scale bits 24..26 hold the multiplier minus one (1..8).
SYSTEM_DRAW_TEXT = 159        ; R10 string, R8D character count
SYSTEM_DRAW_NUMBER = 160      ; R10 value or address, R8D format
DRAW_TEXT_BUFFER = 1 shl 27
DRAW_TEXT_6X9 = 0             ; CP866
DRAW_TEXT_8X16 = 1 shl 28     ; CP866
DRAW_TEXT_UTF16 = 2 shl 28    ; Unicode 8x16, length counts 16-bit units
DRAW_TEXT_UTF8 = 3 shl 28     ; Unicode 8x16, length counts scalars
DRAW_TEXT_BACKGROUND = 1 shl 30
DRAW_TEXT_TERMINATED = 1 shl 31 ; ignores R8D, original limit 256 glyphs
DRAW_TEXT_MAX_GLYPHS = 2048   ; maximum counted run before right clipping
; For numbers use the CP866 fonts. Bits 16..21 request 1..60 digits.
; Decimal dword by default. QWORD requires POINTER. Excess high digits
; are dropped and leading zeroes are printed unless suppressed.
DRAW_NUMBER_POINTER = 1
DRAW_NUMBER_HEX = 1 shl 8
DRAW_NUMBER_BINARY = 2 shl 8
DRAW_NUMBER_QWORD = 1 shl 30
DRAW_NUMBER_TRIM = 1 shl 31
