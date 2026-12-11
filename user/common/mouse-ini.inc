mouse_ini_section db 'mouse',0
mouse_driver_section db 'loaded drivers',0
mouse_ini_keys dq mouse_speed_key,mouse_accel_key,mouse_click_key,mouse_pad_key,mouse_wrap_key,mouse_com_key
               dq mouse_ps2_legacy_wheels_key
mouse_speed_key db 'speed',0
mouse_accel_key db 'acceleration',0
mouse_click_key db 'double_click_delay',0
mouse_pad_key db 'emulation',0
mouse_wrap_key db 'wrap_edges',0
mouse_com_key db 'com_mouse',0
mouse_ps2_legacy_wheels_key db 'ps2_legacy_wheels',0
