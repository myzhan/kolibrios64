; Logical desktop coordinates, independent of the guest scanout size.
SYSTEM_POINTER_SCROLL = 50     ; RAX = signed wheel steps, RDX = sampled client x | y<<16
SYSTEM_SCREEN_INFO = 9         ; RAX = width | height << 16
SYSTEM_SCREEN_READ = 10        ; RSI = BGRX output, RDX = x | y << 16,
                               ; R10 = width | height << 16, RAX = bytes
SYSTEM_SCREEN_POINTER = 11     ; RAX = x | y << 16, RDX = mouse buttons
SYSTEM_SCREEN_CAPTURE = 12     ; take one stable full-desktop snapshot
SYSTEM_SCREEN_CAPTURE_READ = 13 ; read the snapshot like SYSTEM_SCREEN_READ
SYSTEM_SCREEN_DROP = 14        ; release the caller's snapshot
SYSTEM_SCREEN_WINDOW = 15      ; RSI = 1 to minimize own window, 0 to raise
SYSTEM_WINDOW_PLACE = 31       ; RSI = width | height << 16, RDX = left | top << 16,
                               ; R10 = window flags
WINDOW_TOPMOST = 1
SYSTEM_POINTER_WINDOW = 32     ; RAX = screen x | y << 16, RDX = owner PID (0 for desktop),
                               ; R8 = coordinates relative to the owner's frame
SYSTEM_SCREEN_PICK = 33        ; RSI = packed BGRX buffer, R10 = odd square side (1..63)
                               ; RDX = previous left press token, -1 to ignore old presses
                               ; RAX = bytes, RDX = current token, R8 = sampled center
SYSTEM_BACKGROUND = 34         ; RSI = packed BGRX, RDX = width | height << 16, R10 = mode
BACKGROUND_DEFAULT = 0
BACKGROUND_TILE = 1             ; up to BACKGROUND_MAX_WIDTH by BACKGROUND_MAX_HEIGHT pixels
BACKGROUND_GRADIENT = 2         ; stretched 2x2 color corners
BACKGROUND_STRETCH = 3          ; scaled to fill the desktop
BACKGROUND_PERSIST = 0x100      ; save the current backdrop to the boot volume
BACKGROUND_TILE_MAX = 256      ; conventional square tile used by native editors
BACKGROUND_MAX_WIDTH = 600
BACKGROUND_MAX_HEIGHT = 600
SYSTEM_WINDOW_TITLE = 35       ; RSI = caption bytes, RDX = length (0 resets)
SYSTEM_WINDOW_GEOMETRY = 40    ; RAX = displayed client left | top << 16, RDX = width | height << 16
SYSTEM_INPUT_ACTIVITY = 41     ; RAX = input sequence, RDX = keyboard modifier bits (bits 0,1 = Shift)
SYSTEM_WINDOW_CLOSE_EVENTS = 72 ; RSI = 1 to receive close requests, 0 for default close
SYSTEM_WINDOW_VISIBLE = 82     ; RSI = 0 withdraws own window and task button, 1 shows it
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
