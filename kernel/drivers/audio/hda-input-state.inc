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
hda_input_marks rd HDA_INPUT_LIMIT     ; undo count before each active stage
hda_input_pending dd 0
hda_input_undo rd HDA_INPUT_LIMIT * 34 + 3
hda_input_converter dq 0
hda_input_power db 0,HDA_INPUT_LIMIT + 1
                rw HDA_INPUT_LIMIT + 1

; One active capture descriptor. Same-ADC changes need no DMA reset.
align 8
hda_hot_stage dq 0
hda_hot_time dd 0
hda_hot_codec dd 0
hda_hot_wcaps rd 128
hda_hot_caps rd 128
hda_hot_watch dq 0,0                  ; bit per eligible pin in firmware order
hda_hot_nid rb 128
hda_hot_slot rb 128                   ; reverse map from NID to ordered pin
hda_hot_count db 0
hda_hot_collect db 0
hda_hot_fixed db 0ffh
hda_hot_prev db 0ffh
hda_hot_index db 0
hda_hot_waking db 0
hda_hot_busy db 0
hda_hot_drop db 0
hda_hot_power db 0,1
              dw 0

; Each path uses one NID/index pair per stage. Connection lists are
; invariant for a given NID and shared by all candidate paths.
align 8
hda_cross_nodes rb 128 * HDA_INPUT_STEP
hda_cross_paths rb 128 * CROSS_PATH_SIZE
hda_cross_saved rb HDA_INPUT_LIMIT * HDA_INPUT_STEP
hda_cross_depth dd 0
hda_cross_amp dd 0
hda_cross_old_gain dw 0
hda_cross_new_gain dw 0
hda_cross_waking db 0
hda_cross_power db 0,HDA_INPUT_LIMIT + 1
                rw HDA_INPUT_LIMIT + 1
