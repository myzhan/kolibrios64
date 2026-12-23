; Resolve installed handlers for the stock associations. RSI is a NUL-
; terminated path (maximum 4095 bytes), RAX the executable or zero. Entries
; end with a second NUL; groups share one executable path.
native_file_handler:
        xor     r8d, r8d
        mov     ecx, ASSOC_DOCUMENT_BYTES
.scan:
        lodsb
        test    al, al
        jz      .suffix
        cmp     al, '/'
        jne     .dot
        xor     r8d, r8d
.dot:
        cmp     al, '.'
        cmove   r8, rsi
        loop    .scan
        jmp     .missing
.suffix:
        test    r8, r8
        jz      .missing
        lea     r9, [file_handlers]
.group:
        mov     eax, [r9]
        test    eax, eax
        jz      .missing
        lea     r10, [file_handlers]
        add     r10, rax
        add     r9, 4
.extension:
        mov     rsi, r8
        mov     rdi, r9
.compare:
        lodsb
        test    al, al
        jz      .end
        or      al, 32
        scasb
        je      .compare
        jmp     .next
.end:
        cmp     byte [rdi], 0
        je      .found
.next:
        cmp     byte [r9], 0
        lea     r9, [r9+1]
        jne     .next
        cmp     byte [r9], 0
        jne     .extension
        inc     r9
        jmp     .group
.found:
        mov     rax, r10
        ret
.missing:
        xor     eax, eax
        ret

file_handlers:
        dd assoc_chip8-file_handlers
        db 'ch8',0,0
        dd assoc_tinybasic-file_handlers
        db 'bas',0,0
        dd assoc_vorbis-file_handlers
        db 'ogg',0,'oga',0,0
        dd assoc_ttfview-file_handlers
        db 'ttf',0,0
        dd assoc_flac-file_handlers
        db 'flac',0,0
        dd assoc_midamp-file_handlers
        db 'mid',0,'midi',0,'kar',0,0
        dd assoc_webview-file_handlers
        db 'htm',0,'html',0,'docx',0,0
        dd assoc_unz-file_handlers
        db 'zip',0,0
        dd assoc_graph-file_handlers
        db 'grf',0,0
        dd assoc_fb2read-file_handlers
        db 'fb2',0,0
        dd assoc_rtfread-file_handlers
        db 'rtf',0,0
        dd assoc_view3ds-file_handlers
        db '3ds',0,'asc',0,'stl',0,0
        dd assoc_kiv-file_handlers
        db 'gif',0,'png',0,'jpg',0,'jpe',0,'jpeg',0,'bmp',0,'ico',0,'cur',0,'pcx',0
        db 'pbm',0,'pgm',0,'pnm',0,'ppm',0,'tga',0,'tif',0,'tiff',0,'wbmp',0,'xbm',0,'xcf',0,'z80',0,0
        dd assoc_cedit-file_handlers
        db 'txt',0,'log',0,'ini',0,'c',0,'cpp',0,'h',0,'pas',0,'pp',0,'lua',0,'ob07',0,'json',0,'asm',0,'inc',0,'mac',0,'inf',0,'conf',0,0
        dd 0
assoc_chip8 db '/PROGRAMS/CHIP8.BIN',0
assoc_tinybasic db '/PROGRAMS/TINYBAS.BIN',0
assoc_vorbis db '/PROGRAMS/VORBIS.BIN',0
assoc_ttfview db '/PROGRAMS/TTFVIEW.BIN',0
assoc_flac db '/PROGRAMS/FLAC.BIN',0
assoc_midamp db '/PROGRAMS/MIDAMP.BIN',0
assoc_graph db '/PROGRAMS/GRAPH.BIN',0
assoc_fb2read db '/PROGRAMS/FB2READ.BIN',0
assoc_rtfread db '/PROGRAMS/RTFREAD.BIN',0
assoc_view3ds db '/PROGRAMS/VIEW3DS.BIN',0
assoc_kiv db '/PROGRAMS/KIV.BIN',0
assoc_cedit db '/PROGRAMS/CEDIT.BIN',0
assoc_unz db '/PROGRAMS/UNZ.BIN',0
assoc_webview db '/PROGRAMS/WEBVIEW.BIN',0
