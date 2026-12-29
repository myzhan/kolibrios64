; Shared by the normal EFI loader and the kernel's GOP output driver.
GOP_MIN_WIDTH = 320
GOP_MIN_HEIGHT = 200
GOP_MAX_SURFACE_BYTES = 64 * 1024 * 1024
GOP_DESKTOP_WIDTH = 1024
GOP_DESKTOP_HEIGHT = 768

GOP_VIEW_FIT = 0
GOP_VIEW_FILL = 1
GOP_VIEW_SAFE = 2
GOP_VIEW_INSET = 3              ; Fill the output, inset the desktop panel only
GOP_SAFE_INSET_DIVISOR = 20       ; five percent per edge
