; The I2C slot participates in pointer ownership only. USB inventory
; and keyboard/consumer scans stop before this endpoint.
i2c_endpoint: db XHCI_HID_ENDPOINT_SIZE dup 0
i2c_context: db I2C_CONTEXT dup 0
i2c_count: dd 0
i2c_index: dd 0
i2c_mapped: dd 0
i2c_online: db 0
i2c_amd: db 0
align 4
i2c_settings: dd 100,1,45,64,0,1,1,1,15,50
