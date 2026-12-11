; Show the original file information fields that the decoder retains.
zsea_file_info:
        canvas_box 16, 46, 608, 196, COLOR_PANEL
        canvas_text 28, 56, COLOR_TITLE, zsea_info_title
        canvas_text 28, 86, COLOR_MUTED, zsea_info_name
        canvas_text 140, 86, COLOR_TEXT, path
        canvas_text 28, 112, COLOR_MUTED, zsea_info_bytes
        mov     rax, [rbp + image_size]
        mov     r12d, 112
        call    zsea_info_number
        canvas_text 28, 138, COLOR_MUTED, zsea_info_width
        mov     eax, [rbp + image_width]
        mov     r12d, 138
        call    zsea_info_number
        canvas_text 28, 164, COLOR_MUTED, zsea_info_height
        mov     eax, [rbp + image_height]
        mov     r12d, 164
        call    zsea_info_number
        canvas_text 28, 190, COLOR_MUTED, zsea_info_depth
        mov     eax, [rbp + image_bits]
        mov     r12d, 190
        call    zsea_info_number
        jmp     present_canvas

zsea_info_number:
        lea     rdi, [rgb_dim]
        call    format_decimal
        canvas_text 140, r12d, COLOR_TEXT, rgb_dim
        ret

zsea_info_title  db 'File info', 0
zsea_info_name   db 'File name', 0
zsea_info_bytes  db 'File size', 0
zsea_info_width  db 'X size', 0
zsea_info_height db 'Y size', 0
zsea_info_depth  db 'Resolution', 0
