hda_input_depth dd 0
hda_input_pin_wcaps dd 0
hda_input_pin_caps dd 0
hda_input_adc_caps dd 0
hda_input_adc_index db 0
hda_input_mic db 0
hda_input_prefer_jack db 0
hda_input_unsensed db 0             ; fixed or detector-less fallback exists
hda_input_sense_left db 0           ; busy measurement budget for this START
align 8
hda_input_empty dq 0,0              ; confirmed empty pins, shared across ADCs
hda_input_seen rb 128
hda_input_path rb HDA_INPUT_LIMIT * HDA_INPUT_STEP
; Per stage: at most 16 stereo mixer inputs and one stereo output.
; Selectors instead touch one input, one output and the connection.
; The pin adds a stereo gain pair and one control byte. Keep the ADC
; binding and power requests separate to restore them first and last.
hda_input_pending dd 0
hda_input_undo rd HDA_INPUT_LIMIT * 34 + 3
hda_input_converter dq 0
hda_input_power db 0,HDA_INPUT_LIMIT + 1
                rw HDA_INPUT_LIMIT + 1

; One active capture descriptor. Only its last stage may change live.
align 8
hda_hot_stage dq 0
hda_hot_mark dd 0
hda_hot_time dd 0
hda_hot_wcaps rd 16
hda_hot_caps rd 16
hda_hot_watch dw 0                    ; bit per expanded connection
hda_hot_fixed db 0ffh
hda_hot_prev db 0ffh
hda_hot_index db 0
hda_hot_waking db 0
hda_hot_busy db 0
hda_hot_drop db 0
hda_hot_power db 0,1
              dw 0
