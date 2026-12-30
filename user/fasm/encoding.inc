; SPDX-License-Identifier: GPL-2.0-only
; fasm2 port of programs/encoding.inc and kernel/trunk/encoding.inc
; Copyright (C) KolibriOS team 2013-2026

if ~ definite __kos_encoding_loaded
__kos_encoding_loaded = 1

; Keep code page data in virtual areas. The assembler does two lookups
; per table entry when building the reverse maps and one per non-ASCII
; character during conversion. Nothing is added to the output image.
namespace __kos_encoding
    virtual at 0
        pages::
        ; CP866 bytes 80h through FFh in order, as Unicode code points.
        dw 0x0410, 0x0411, 0x0412, 0x0413, 0x0414, 0x0415, 0x0416, 0x0417
        dw 0x0418, 0x0419, 0x041A, 0x041B, 0x041C, 0x041D, 0x041E, 0x041F
        dw 0x0420, 0x0421, 0x0422, 0x0423, 0x0424, 0x0425, 0x0426, 0x0427
        dw 0x0428, 0x0429, 0x042A, 0x042B, 0x042C, 0x042D, 0x042E, 0x042F
        dw 0x0430, 0x0431, 0x0432, 0x0433, 0x0434, 0x0435, 0x0436, 0x0437
        dw 0x0438, 0x0439, 0x043A, 0x043B, 0x043C, 0x043D, 0x043E, 0x043F
        dw 0x2591, 0x2592, 0x2593, 0x2502, 0x2524, 0x2561, 0x2562, 0x2556
        dw 0x2555, 0x2563, 0x2551, 0x2557, 0x255D, 0x255C, 0x255B, 0x2510
        dw 0x2514, 0x2534, 0x252C, 0x251C, 0x2500, 0x253C, 0x255E, 0x255F
        dw 0x255A, 0x2554, 0x2569, 0x2566, 0x2560, 0x2550, 0x256C, 0x2567
        dw 0x2568, 0x2564, 0x2565, 0x2559, 0x2558, 0x2552, 0x2553, 0x256B
        dw 0x256A, 0x2518, 0x250C, 0x2588, 0x2584, 0x258C, 0x2590, 0x2580
        dw 0x0440, 0x0441, 0x0442, 0x0443, 0x0444, 0x0445, 0x0446, 0x0447
        dw 0x0448, 0x0449, 0x044A, 0x044B, 0x044C, 0x044D, 0x044E, 0x044F
        dw 0x0401, 0x0451, 0x0404, 0x0454, 0x0407, 0x0457, 0x040E, 0x045E
        dw 0x00B0, 0x2219, 0x00B7, 0x221A, 0x2116, 0x00A4, 0x25A0, 0x00A0
        ; CP850 bytes 80h through FFh in order, as Unicode code points.
        dw 0x00C7, 0x00FC, 0x00E9, 0x00E2, 0x00E4, 0x00E0, 0x00E5, 0x00E7
        dw 0x00EA, 0x00EB, 0x00E8, 0x00EF, 0x00EE, 0x00EC, 0x00C4, 0x00C5
        dw 0x00C9, 0x00E6, 0x00C6, 0x00F4, 0x00F6, 0x00F2, 0x00FB, 0x00F9
        dw 0x00FF, 0x00D6, 0x00DC, 0x00F8, 0x00A3, 0x00D8, 0x00D7, 0x0192
        dw 0x00E1, 0x00ED, 0x00F3, 0x00FA, 0x00F1, 0x00D1, 0x00AA, 0x00BA
        dw 0x00BF, 0x00AE, 0x00AC, 0x00BD, 0x00BC, 0x00A1, 0x00AB, 0x00BB
        dw 0x2591, 0x2592, 0x2593, 0x2502, 0x2524, 0x00C1, 0x00C2, 0x00C0
        dw 0x00A9, 0x2563, 0x2551, 0x2557, 0x255D, 0x00A2, 0x00A5, 0x2510
        dw 0x2514, 0x2534, 0x252C, 0x251C, 0x2500, 0x253C, 0x00E3, 0x00C3
        dw 0x255A, 0x2554, 0x2569, 0x2566, 0x2560, 0x2550, 0x256C, 0x00A4
        dw 0x00F0, 0x00D0, 0x00CA, 0x00CB, 0x00C8, 0x0131, 0x00CD, 0x00CE
        dw 0x00CF, 0x2518, 0x250C, 0x2588, 0x2584, 0x00A6, 0x00CC, 0x2580
        dw 0x00D3, 0x00DF, 0x00D4, 0x00D2, 0x00F5, 0x00D5, 0x00B5, 0x00FE
        dw 0x00DE, 0x00DA, 0x00DB, 0x00D9, 0x00FD, 0x00DD, 0x00AF, 0x00B4
        dw 0x00AD, 0x00B1, 0x2017, 0x00BE, 0x00B6, 0x00A7, 0x00F7, 0x00B8
        dw 0x00B0, 0x00A8, 0x00B7, 0x00B9, 0x00B3, 0x00B2, 0x25A0, 0x00A0
    end virtual
    limit = 25A1h
    virtual at 0
        reverse::
        db 2 * limit dup 0
        repeat 256
            load scalar:word from pages:2*(%-1)
            store 128 + ((%-1) and 127):byte at reverse:((%-1) shr 7)*limit + scalar
        end repeat
    end virtual
end namespace

; Read one Unicode scalar. A malformed sequence is an assembly error even
; if the destination could represent the decoded low bits.
macro fetch_utf8_char area*, pos*, scalar*
    local lead, more, minval, next
    load lead:byte from area:pos
    pos = pos + 1
    if lead < 80h
        scalar = lead
    else
        if lead >= 0C2h & lead <= 0DFh
            scalar = lead and 1Fh
            more = 1
            minval = 80h
        else if lead >= 0E0h & lead <= 0EFh
            scalar = lead and 0Fh
            more = 2
            minval = 800h
        else if lead >= 0F0h & lead <= 0F4h
            scalar = lead and 7
            more = 3
            minval = 10000h
        else
            err 'Invalid UTF-8 leading byte'
            more = 0
            minval = 0
            scalar = 0
        end if
        if pos + more > sizeof area
            err 'Truncated UTF-8 sequence'
            pos = sizeof area
            scalar = 0
        else
            repeat more
                load next:byte from area:pos
                pos = pos + 1
                if (next and 0C0h) <> 80h
                    err 'Invalid UTF-8 continuation byte'
                end if
                scalar = (scalar shl 6) or (next and 3Fh)
            end repeat
            if scalar < minval | (scalar >= 0D800h & scalar <= 0DFFFh) | scalar > 10FFFFh
                err 'Invalid UTF-8 scalar'
                scalar = 0
            end if
        end if
    end if
end macro

macro __kos_dos_byte page*, scalar*, message*
    local value
    value = 0
    if scalar >= 0 & scalar < 80h
        db scalar
    else
        if scalar >= 80h & scalar < __kos_encoding.limit
            load value:byte from __kos_encoding.reverse:page * __kos_encoding.limit + scalar
        end if
        if value = 0
            err message
        end if
        db value
    end if
end macro

macro cp866char scalar*
    __kos_dos_byte 0, scalar, 'Failed to convert to CP866'
end macro
macro cp850char scalar*
    __kos_dos_byte 1, scalar, 'Failed to convert to CP850'
end macro
macro latin1char scalar*
    if scalar >= 0 & scalar < 100h
        db scalar
    else if scalar = 2500h | scalar = 2502h | scalar = 250Ch | scalar = 2510h | \
            scalar = 2514h | scalar = 2518h | scalar = 252Ch | scalar = 2534h | scalar = 2551h
        ; KolibriOS uses DOS box drawing even in the Latin-1 boot strings.
        cp850char scalar
    else
        err 'Failed to convert to Latin-1'
    end if
end macro

; Evaluate a single db list first. This permits embedded zeroes, numeric
; expressions and multi-byte UTF-8 sequences split across arguments.
macro convert_utf8 encoder*, args*&
    local area, count, pos, scalar
    virtual at 0
        area:: db args
        count = $
    end virtual
    pos = 0
    while pos < count
        fetch_utf8_char area, pos, scalar
        if scalar < 80h
            db scalar
        else
            encoder scalar
        end if
    end while
end macro

iterate encoding, cp866, cp850, latin1
    macro encoding args*&
        convert_utf8 encoding#char, args
    end macro
    struc (name) encoding args*&
        label name:byte
        convert_utf8 encoding#char, args
    end struc
end iterate
end if
