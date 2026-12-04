; Runtime state of the optional Microsoft serial mouse.
serial_mouse_buttons       db 0
serial_mouse_state         db 0
serial_mouse_phase         db 0
serial_mouse_index         db 0
serial_mouse_lcr           db 0
serial_mouse_mcr           db 0
serial_mouse_ier           db 0
serial_mouse_offset        db 0
serial_mouse_packet        db 0,0
serial_mouse_identity      db 0
serial_mouse_identity_end  db 0
serial_mouse_port          dw 0
serial_mouse_div           db 0,0
align 8
serial_mouse_deadline      dq 0
