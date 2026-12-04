; Four bits per row (leftmost cell in bit zero), in the stock rotation order.
shapes:
        dw 0x0270   ; t_block_0
        dw 0x0232   ; t_block_1
        dw 0x0072   ; t_block_2
        dw 0x0262   ; t_block_3
        dw 0x2222   ; i_block_0
        dw 0x00f0   ; i_block_1
        dw 0x0066   ; q_block_0
        dw 0x0360   ; s_block_0
        dw 0x0231   ; s_block_1
        dw 0x0170   ; l_block_0
        dw 0x0223   ; l_block_1
        dw 0x0074   ; l_block_2
        dw 0x0622   ; l_block_3
        dw 0x0322   ; g_block_0
        dw 0x0470   ; g_block_1
        dw 0x0226   ; g_block_2
        dw 0x0071   ; g_block_3
        dw 0x0630   ; k_block_0
        dw 0x0132   ; k_block_1
next_shape:
        db 3,0,1,2,5,4,6,8,7,12,9,10,11,14,15,16,13,18,17
start_shapes:
        db 0,1,2,3,4,5,4,5,6,6,6,6,7,8,7,8,9,10,11,12,13,14,15,16,17,18,17,18
