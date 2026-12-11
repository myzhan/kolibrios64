; Serial EEPROM model with eight address bits. The intentionally duplicated
; header describes an older board whose MAC is in bytes 0 through 5.
tulip_fixture_srom:
        dw 0x5452,0x1200,0x5634,0,0,0,0,0,0x5452,0x1200,0x5634,0,0
.end:
