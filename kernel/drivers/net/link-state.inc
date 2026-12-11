; CL = 1 for loss of carrier, 0 for a working link.
net_set_carrier:
        cmp     [net_carrier_down],cl
        je      .out
        mov     [net_carrier_down],cl
        test    cl,cl
        jnz     .out
        mov     byte [net_carrier_recovered],1
.out:
        ret
