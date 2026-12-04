align 4
crc32_table:
repeat 256
        crc_entry = % - 1
        repeat 8
                if crc_entry and 1
                        crc_entry = (crc_entry shr 1) xor 0xedb88320
                else
                        crc_entry = crc_entry shr 1
                end if
        end repeat
        dd crc_entry
end repeat
