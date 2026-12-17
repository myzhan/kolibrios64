; Convert the original MSB-first rows once at assembly time.
text_cp866_font:
        file '../charsets/fonts/cp866-8x16.raw':128 * 16, 128 * 16
        repeat 128 * 16
                load glyph_row_value byte from text_cp866_font + % - 1
                glyph_row_value = ((glyph_row_value and 0x55) shl 1) or ((glyph_row_value shr 1) and 0x55)
                glyph_row_value = ((glyph_row_value and 0x33) shl 2) or ((glyph_row_value shr 2) and 0x33)
                store byte ((glyph_row_value shl 4) and 0xff) or (glyph_row_value shr 4) at text_cp866_font + % - 1
        end repeat
