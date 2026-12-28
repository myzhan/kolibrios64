; Model analog ADCs with packed lists, muxes, mixers and a cyclic branch.
format pe64 efi
entry start
section '.text' code readable executable
include '../../kernel/fasm2_compat.inc'
include '../../kernel/app/api.inc'
include '../../user/common/system.inc'
FS_EIO = -9
HDA_GET_PARAMETER = 0f0000h
HDA_GET_CONNECTION = 0f0200h
HDA_GET_SELECT = 0f0100h
HDA_GET_FORMAT = 0a0000h
HDA_GET_CONV = 0f0600h
HDA_GET_PIN_DEFAULT = 0f1c00h
HDA_GET_PIN_CONTROL = 0f0700h
HDA_SET_CONNECTION = 070100h
HDA_SET_AMP = 030000h
HDA_SET_PIN = 070700h
HDA_GET_PIN_SENSE = 0f0900h
HDA_SET_PIN_SENSE = 070900h
HDA_SET_FORMAT = 020000h
HDA_SET_TAG = 070600h
HDA_FORMAT = 11h
HDA_MMIO equ capture_regs
HDA_BDL = 3072
HDA_SLOTS = 32
HDA_BUF_BYTES = PCM_CAPTURE_BYTES
HDA_RING_BYTES = HDA_SLOTS*HDA_BUF_BYTES
FS_EBUSY = -10
HDA_SET_POWER = 070500h
include '../../kernel/drivers/audio/hda-converter.inc'
include '../../kernel/drivers/audio/hda-power.inc'
include '../../kernel/drivers/audio/hda-pin-sense.inc'
include '../../kernel/drivers/audio/hda-capture.inc'

start:
        sub     rsp,40
        mov     r13d,PCM_CAPTURE_LINE
        ; Route 3 -> mic 4 / line 5. Pin 4 must never substitute for 5.
        call    find
        cmp     eax,1
        jne     failed
        cmp     dword [hda_capture_pin],5
        jne     failed
        call    hda_input_apply
        test    eax,eax
        jnz     failed
        cmp     byte [selector],1
        jne     failed
        call    hda_input_restore
        test    eax,eax
        jnz     failed
        cmp     byte [selector],0
        jne     failed
        mov     byte [stuck],1
        call    find
        cmp     eax,1
        jne     failed
        call    hda_input_apply
        cmp     eax,FS_EIO
        jne     failed
        call    hda_input_restore
        mov     byte [stuck],0
        ; Output path owns this widget. Neither a selector nor a mixer
        ; may be changed when it is feeding a live playback pin.
        mov     word [hda_route_input+6],1
        call    miss
        mov     dword [widget],020010bh
        call    miss
        mov     word [hda_route_input+6],0
        mov     dword [hda_speaker],5
        call    miss
        mov     dword [hda_speaker],0
        mov     dword [amp_caps],7
        call    miss
        mov     dword [amp_caps],80000007h
        mov     word [last],8004h       ; backward range
        call    miss
        mov     word [last],8005h       ; long range 4..5
        call    find
        cmp     eax,1
        jne     failed
        call    hda_input_apply
        test    eax,eax
        jnz     failed
        cmp     dword [amps],07078080h
        jne     failed
        call    verify_restore
        mov     r13d,PCM_CAPTURE_MIC
        call    find
        cmp     eax,1
        jne     failed
        call    hda_input_apply
        test    eax,eax
        jnz     failed
        cmp     dword [amps],80800707h
        jne     failed
        call    verify_restore
        ; Model a mixer that acknowledges but ignores a right-side mute.
        mov     byte [stuck],1
        call    find
        cmp     eax,1
        jne     failed
        call    hda_input_apply
        cmp     eax,FS_EIO
        jne     failed
        call    verify_restore
        mov     byte [stuck],0
        ; A line-in pin must stay unbiased even if the pin advertises
        ; microphone bias and firmware had already selected it.
        mov     r13d,PCM_CAPTURE_LINE
        call    find
        cmp     eax,1
        jne     failed
        mov     byte [hda_capture_ctl],24h
        call    hda_input_pin_enable
        test    eax,eax
        jnz     failed
        cmp     byte [pin_ctl],20h
        jne     failed
        cmp     word [pin_gain],0909h
        jne     failed
        call    restore_pin
        mov     r13d,PCM_CAPTURE_MIC
        lea     r12,[bias_cases]
.bias:
        movzx   eax,byte [r12]
        shl     eax,8
        or      eax,20h
        mov     [pin_caps],eax
        mov     al,[r12+1]
        mov     [hda_capture_ctl],al
        call    find
        cmp     eax,1
        jne     failed
        call    hda_input_pin_enable
        test    eax,eax
        jnz     failed
        mov     al,[r12+2]
        cmp     [pin_ctl],al
        jne     failed
        cmp     word [pin_gain],0909h
        jne     failed
        call    restore_pin
        add     r12,3
        cmp     byte [r12],0ffh
        jne     .bias
        ; A timeout after changing gain still requires full rollback.
        mov     byte [pin_error],1
        call    hda_input_pin_enable
        cmp     eax,FS_EIO
        jne     failed
        mov     byte [pin_error],0
        call    restore_pin
        ; Mono pin has no right amplifier. Preserve that register.
        and     dword [hda_input_pin_wcaps],not 1
        call    hda_input_pin_enable
        test    eax,eax
        jnz     failed
        cmp     word [pin_gain],8309h
        jne     failed
        call    restore_pin
        ; ADC 2 sees only the fixed mic. ADC 3 directly selects fixed
        ; mic 4 or external mic 5. Prefer a live jack across ADCs.
        ; Require a new trigger, including on a second capture request.
        mov     byte [adc_list],4
        mov     dword [widget],010010bh
        mov     dword [amp_caps],80031f07h
        mov     dword [hda_codec_id],14f15047h  ; per-input, unlike CX5045
        mov     dword [pin_caps],1026h
        mov     dword [pin4_default],80a00000h
        mov     dword [pin5_default],00a00000h
        mov     dword [presence],80000000h
        call    hda_capture_find
        test    eax,eax
        jnz     failed
        cmp     dword [hda_capture_adc],3
        jne     failed
        cmp     dword [hda_capture_pin],5
        jne     failed
        call    hda_capture_connect
        test    eax,eax
        jnz     failed
        cmp     byte [selector],1
        jne     failed
        cmp     dword [amps],07078304h ; index 0 must stay untouched
        jne     failed
        mov     r8d,31
        mov     r9d,80h
        call    set_gain
        jc      failed
        cmp     eax,801fh
        jne     failed
        cmp     dword [amps],801f8304h
        jne     failed
        cmp     byte [pin_ctl],24h
        jne     failed
        call    restore_pin
        call    verify_restore
        cmp     byte [selector],0
        jne     failed
        ; Same external mic on CX5045. The mux still selects 1, but
        ; the only legal gain address for GET, SET and undo is 0.
        mov     dword [hda_codec_id],14f15045h
        mov     byte [shared_adc],1
        call    hda_capture_connect
        test    eax,eax
        jnz     failed
        cmp     byte [selector],1
        jne     failed
        cmp     dword [amps],12210707h
        jne     failed
        mov     r8d,81h
        mov     r9d,2
        call    set_gain
        jc      failed
        cmp     eax,0281h
        jne     failed
        cmp     dword [amps],12210281h
        jne     failed
        call    verify_restore
        call    check_clean
        mov     dword [presence],0
        call    hda_capture_find
        test    eax,eax
        jnz     failed
        cmp     dword [hda_capture_pin],4
        jne     failed
        cmp     dword [hda_capture_adc],2
        jne     failed
        cmp     dword [hda_input_depth],1
        jne     failed
        ; ADC 2 has no input amp. Neither a previous ADC nor the pin
        ; amplifier may supply a stale gain control.
        mov     edx,PCM_CAPTURE_GAIN_CAPS
        call    hda_input_gain
        cmp     eax,APP_ENOENT
        jne     failed
        call    set_gain
        cmp     eax,APP_ENOENT
        jne     failed
        mov     dword [pin4_default],40a00000h
        call    hda_capture_find
        cmp     eax,APP_ENOENT
        jne     failed
        mov     dword [presence],-1
        call    hda_capture_find
        cmp     eax,FS_EIO
        jne     failed
        or      dword [pin5_default],100h
        call    hda_capture_find
        test    eax,eax
        jnz     failed
        cmp     dword [hda_capture_pin],5
        jne     failed
        cmp     byte [triggers],4
        jne     failed
        call    sleeping_jack
        call    input_detection_cases
        call    input_hot_cases
        call    input_cross_cases
        call    input_branch_cases
        mov     r13d,PCM_CAPTURE_LINE
        call    hda_capture_find
        cmp     eax,APP_ENOENT
        jne     failed
        ; Multi-input ADC 3 -> mono selector 6 -> stereo mixer 7.
        ; Both intermediate nodes have back edges. The first list
        ; initially ends in a cycle, then gains a valid line branch.
        mov     dword [hda_codec_id],10ec0256h
        mov     dword [hda_end_node],8
        mov     word [last],6
        mov     dword [pin5_default],0800000h
        mov     dword [pin_caps],1020h
        mov     byte [mix_source],3
        call    expect_missing
        mov     byte [mix_source],5
        mov     word [hda_route_input+7*2],1
        call    expect_missing
        mov     word [hda_route_input+7*2],0
        mov     dword [hda_line_pin],5
        call    expect_missing
        mov     dword [hda_line_pin],0
        mov     dword [mix_caps],0200501h ; cannot isolate two inputs
        call    expect_missing
        mov     dword [mix_caps],020050bh
        call    power_cycle
        call    find_deep
        ; A preconfigured converter requires no writes, even on STOP.
        mov     byte [tag],20h
        mov     word [adc_format],11h
        mov     byte [forbid_converter],1
        call    hda_capture_connect
        test    eax,eax
        jnz     failed
        call    verify_restore
        cmp     byte [tag],20h
        jne     failed
        cmp     word [adc_format],11h
        jne     failed
        mov     byte [forbid_converter],0
        mov     byte [tag],53h
        mov     word [adc_format],4011h
        mov     byte [power_error],1
        call    reject_connect
        mov     byte [power_error],0
        ; Never save FF as the pin or mux control for a later restore.
        mov     byte [bad_pin_read],1
        call    reject_connect
        mov     byte [bad_pin_read],0
        mov     byte [bad_selector],1
        call    reject_connect
        mov     byte [bad_selector],0
        ; Invalid right-channel snapshot must not lead to an amp SET.
        ; A right channel ignoring a stereo SET must also fail START,
        ; this time with both undo commands already recorded.
        mov     byte [forbid_pin],1
        mov     byte [bad_adc_read],1
        call    find_deep
        call    hda_capture_connect
        cmp     eax,FS_EIO
        jne     failed
        cmp     dword [hda_input_pending],1    ; mux only
        jne     failed
        call    verify_restore
        call    check_clean
        mov     byte [bad_adc_read],0
        mov     byte [stuck_adc_right],1
        call    find_deep
        call    hda_capture_connect
        cmp     eax,FS_EIO
        jne     failed
        cmp     dword [amps],12218307h
        jne     failed
        cmp     dword [hda_input_pending],3
        jne     failed
        call    verify_restore
        call    check_clean
        mov     byte [stuck_adc_right],0
        mov     byte [forbid_pin],0
        ; Firmware left VREF at 100%. If Line In ignores SET, IN_EN
        ; alone looks correct. No converter write may follow the error.
        mov     byte [forbid_converter],1
        mov     byte [ignore_pin],1
        call    reject_connect
        mov     byte [ignore_pin],0
        mov     byte [pin_flip],20h     ; input disabled
        call    reject_connect
        mov     byte [pin_flip],40h     ; output still driven
        call    reject_connect
        mov     byte [pin_flip],0
        mov     byte [bad_pin_read],1
        call    reject_connect
        mov     byte [bad_pin_read],2
        call    reject_connect
        mov     byte [bad_pin_read],0
        mov     byte [forbid_converter],0
        ; Correct stream with a wrong first channel is not a match.
        ; Both conversion failures must clear the attempted binding.
        mov     byte [format_flip],10h
        call    reject_connect
        mov     byte [format_flip],0
        mov     byte [tag_flip],1
        call    reject_connect
        mov     byte [tag_flip],20h
        call    reject_connect
        mov     byte [tag_flip],0
        mov     byte [tag_timeout],1
        call    reject_connect
        mov     byte [tag_timeout],0
        call    find_deep
        call    hda_capture_connect
        test    eax,eax
        jnz     failed
        cmp     byte [selector],1
        jne     failed
        cmp     byte [mux_sel],1
        jne     failed
        cmp     byte [mux_gain],6
        jne     failed
        cmp     byte [mux_output],11
        jne     failed
        cmp     dword [mix_gain],0c0c8080h
        jne     failed
        cmp     dword [amps],12210707h
        jne     failed
        cmp     byte [pin_ctl],20h
        jne     failed
        cmp     byte [tag],20h
        jne     failed
        call    live_gain
        call    verify_restore
        call    check_clean
        ; Switch to a fixed mic at the far end of the same chain.
        mov     r13d,PCM_CAPTURE_MIC
        mov     word [first],5
        mov     byte [mix_source],4
        mov     dword [pin4_default],80a00000h
        mov     dword [hda_first_node],3
        and     dword [widget],not 8   ; inherit non-muting group amp
        call    find_deep
        cmp     dword [hda_capture_pin],4
        jne     failed
        ; Timeout after the mixer applied the last gain. No pin or tag
        ; writes are due, including during rollback.
        mov     byte [mix_error],1
        mov     byte [forbid_pin],1
        call    hda_capture_connect
        cmp     eax,FS_EIO
        jne     failed
        cmp     dword [mix_gain],0c0c8080h
        jne     failed
        call    verify_restore
        call    check_clean
        mov     byte [forbid_pin],0
        mov     byte [pin_flip],4      ; mic lost the requested 80% bias
        call    reject_connect
        mov     byte [pin_flip],0
        ; A second START succeeds. Fail one undo verb after applying it
        ; and still require the whole stack, including both muxes, clean.
        call    find_deep
        call    hda_capture_connect
        test    eax,eax
        jnz     failed
        cmp     byte [pin_ctl],24h
        jne     failed
        mov     edx,PCM_CAPTURE_GAIN_CAPS
        call    hda_input_gain
        cmp     eax,021007h
        jne     failed
        mov     r8d,80h
        xor     r9d,r9d
        call    set_gain
        cmp     eax,APP_EINVAL
        jne     failed
        cmp     dword [amps],12210707h
        jne     failed
        mov     byte [pin_error],1
        call    hda_input_restore
        cmp     eax,FS_EIO
        jne     failed
        mov     byte [pin_error],0
        call    check_clean
        ; ADC -> 8..23 exceeds the stack. A second edge to 9 must
        ; revisit the common suffix and fit exactly at the limit.
        mov     r13d,PCM_CAPTURE_LINE
        mov     dword [hda_end_node],24
        mov     word [first],8
        mov     word [last],8
        call    expect_missing
        mov     word [last],9
        call    hda_capture_find
        test    eax,eax
        jnz     failed
        cmp     dword [hda_input_depth],HDA_INPUT_LIMIT
        jne     failed
        cmp     byte [hda_input_path+HDA_INPUT_STEP+IN_NID],9
        jne     failed
        call    hda_capture_connect
        test    eax,eax
        jnz     failed
        cmp     byte [selector],1
        jne     failed
        call    verify_restore
        call    check_clean
        ; An early matching pin cannot rescue a list that expands
        ; past the four-bit amplifier index.
        mov     word [first],5
        mov     word [last],8000h+21
        call    expect_missing
        mov     eax,33
        jmp     finish

; ADC 3 requests D3, mux 6 D1, mixer 7 D2, pin 5 D3.
; PS-Act may still be D0. Never copy the actual state into PS-Set.
power_cycle:
        sub     rsp,40
        or      dword [widget],400h
        mov     byte [power_test],1
        mov     dword [requests+3],01030003h
        mov     byte [requests+7],2
        call    hda_capture_find
        test    eax,eax
        jnz     failed
        ; A descriptor reset or page allocation can fail here.
        call    check_requests
        call    converter_cases
        call    connect_awake
        call    verify_restore
        call    check_power
        ; A late bind failure must undo gain and tag before sleeping.
        mov     byte [tag_timeout],1
        call    reject_connect
        mov     byte [tag_timeout],0
        call    check_power
        ; An invalid mixer snapshot must leave the pin asleep.
        mov     byte [invalid_power],1
        call    reject_connect
        cmp     dword [power_order],63h
        jne     failed
        call    check_requests
        mov     byte [invalid_power],2
        call    reject_connect
        mov     byte [invalid_power],0
        cmp     dword [power_order],63h
        jne     failed
        call    check_requests
        ; The mixer accepted SET D0, but the response was lost.
        mov     byte [wake_timeout],1
        call    reject_connect
        mov     byte [wake_timeout],0
        cmp     dword [power_order],763h
        jne     failed
        call    check_requests
        ; An acknowledged mismatch gets exactly one retry. A lost
        ; response still reports failure and does not replay the SET.
        call    connect_awake
        mov     byte [ignore_sleep],1
        call    verify_restore
        cmp     dword [power_order],57763h
        jne     failed
        call    check_requests
        call    connect_awake
        mov     byte [ignore_sleep],2
        call    hda_input_restore
        cmp     eax,FS_EIO
        jne     failed
        cmp     dword [power_order],57763h
        jne     failed
        cmp     byte [requests+7],0
        jne     failed
        mov     byte [requests+7],2
        call    check_requests
        call    connect_awake
        mov     byte [sleep_timeout],1
        call    hda_input_restore
        cmp     eax,FS_EIO
        jne     failed
        mov     byte [sleep_timeout],0
        call    check_power
        and     dword [widget],not 400h
        mov     byte [power_test],0
        mov     byte [requests+7],0
        add     rsp,40
        ret
connect_awake:
        sub     rsp,40
        call    hda_capture_connect
        add     rsp,40
        test    eax,eax
        jnz     failed
        cmp     dword [requests+3],0
        jne     failed
        cmp     byte [requests+7],0
        jne     failed
        cmp     byte [tag],20h
        jne     failed
        ret
check_power:
        cmp     dword [power_order],5763h
        jne     failed
check_requests:
        cmp     dword [requests+3],01030003h
        jne     failed
        cmp     byte [requests+7],2
        jne     failed
        mov     dword [power_order],0
        jmp     check_clean

set_gain:
        mov     edx,PCM_CAPTURE_GAIN_SET
        jmp     hda_input_gain

live_gain:
        sub     rsp,40
        mov     r15d,[hda_input_pending]
        mov     edx,PCM_CAPTURE_GAIN_CAPS
        call    hda_input_gain
        cmp     eax,01031f07h
        jne     failed
        mov     r8d,32
        xor     r9d,r9d
        call    set_gain
        cmp     eax,APP_EINVAL
        jne     failed
        xor     r8d,r8d
        mov     r9,100000001h
        call    set_gain
        cmp     eax,APP_EINVAL
        jne     failed
        cmp     dword [amps],12210707h
        jne     failed
        mov     r8d,83h
        mov     r9d,13
        call    set_gain
        jc      failed
        cmp     eax,0d83h
        jne     failed
        ; Change hardware behind the driver's back. GET and rollback
        ; must use actual values, including the left mute bit.
        mov     byte [amps+1],11
        mov     edx,PCM_CAPTURE_GAIN_GET
        call    hda_input_gain
        cmp     eax,0b83h
        jne     failed
        mov     byte [bad_adc_read],1
        call    adjust_gain
        jc      failed
        cmp     eax,FS_EIO
        jne     failed
        mov     byte [bad_adc_read],0
        mov     byte [stuck_adc_right],1
        call    adjust_gain
        jc      failed
        cmp     eax,FS_EIO
        jne     failed
        mov     byte [stuck_adc_right],0
        cmp     dword [amps],12210b83h
        jne     failed
        ; One timeout after SET can be recovered. Two consecutive
        ; failures must signal the caller to release the stream.
        mov     byte [right_timeouts],1
        call    adjust_gain
        jc      failed
        cmp     eax,FS_EIO
        jne     failed
        cmp     dword [amps],12210b83h
        jne     failed
        call    adjust_gain
        jc      failed
        cmp     eax,0a09h
        jne     failed
        mov     byte [right_timeouts],2
        mov     r8d,4
        mov     r9d,5
        call    set_gain
        jnc     failed
        cmp     [hda_input_pending],r15d
        jne     failed
        cmp     byte [selector],1
        jne     failed
        cmp     dword [mix_gain],0c0c8080h
        jne     failed
        cmp     byte [tag],20h
        jne     failed
        add     rsp,40
        ret
adjust_gain:
        mov     r8d,9
        mov     r9d,10
        jmp     set_gain

expect_missing:
        sub     rsp,40
        call    hda_capture_find
        add     rsp,40
        cmp     eax,APP_ENOENT
        jne     failed
        jmp     check_clean
reject_connect:
        sub     rsp,40
        call    hda_capture_connect
        cmp     eax,FS_EIO
        jne     failed
        call    verify_restore
        add     rsp,40
        jmp     check_clean
find_deep:
        sub     rsp,40
        call    hda_capture_find
        add     rsp,40
        test    eax,eax
        jnz     failed
        cmp     dword [hda_input_depth],3
        jne     failed
        ret
check_clean:
        cmp     byte [hda_input_power],0
        jne     failed
        cmp     byte [hda_input_converter+OUT_DIRTY],0
        jne     failed
        cmp     dword [hda_input_pending],0
        jne     failed
        mov     al,53h
        cmp     byte [cross_test],0
        je      .tag
        xor     eax,eax
.tag:
        cmp     [tag],al
        jne     failed
        cmp     word [adc_format],4011h
        jne     failed
        cmp     byte [pin_ctl],25h
        jne     failed
        cmp     word [pin_gain],8384h
        jne     failed
        cmp     byte [selector],0
        jne     failed
        cmp     byte [mux_sel],0
        jne     failed
        cmp     byte [mux_gain],81h
        jne     failed
        cmp     byte [mux_output],82h
        jne     failed
        cmp     dword [amps],12218304h
        jne     failed
        cmp     dword [mix_gain],92831425h
        jne     failed
        ret
restore_pin:
        sub     rsp,40
        call    hda_input_restore
        add     rsp,40
        test    eax,eax
        jnz     failed
        cmp     word [pin_gain],8384h
        jne     failed
        mov     al,[hda_capture_ctl]
        cmp     [pin_ctl],al
        jne     failed
        ret
bias_cases:
        ; VREF mask, saved firmware control, expected input control
        db 32h,0,24h, 32h,21h,21h, 22h,0,21h, 20h,0,25h
        db 05h,22h,20h, 00h,0,20h, 12h,25h,24h, 0ffh
failed:
        mov     eax,34
finish:
        out     0f4h,eax
        hlt
verify_restore:
        sub     rsp,40
        call    hda_input_restore
        add     rsp,40
        test    eax,eax
        jnz     failed
        cmp     dword [amps],12218304h
        jne     failed
        ret
miss:
        sub     rsp,40
        call    find
        add     rsp,40
        test    eax,eax
        jnz     failed
        ret
find:
        mov     ebx,2
        mov     ebp,0100101h
        jmp     hda_capture_route

include 'hda-input-power-model.inc'
include 'hda-input-detect-model.inc'
include 'hda-input-hot-model.inc'
include 'hda-input-cross-model.inc'
include 'hda-input-branch-model.inc'

hda_output_settle:
        cmp     byte [delay_error],0
        jne     .error
        mov     byte [settled],1
        clc
        ret
.error:
        stc
        ret
pcm_io_delay:
        cmp     eax,1000
        jne     failed
        inc     dword [power_delays]
        cmp     byte [sense_delay_error],1
        cmc
        ret

hda_verb:
        cmp     byte [cross_test],0
        je      .verb
        cmp     dword [hda_codec],0
        jne     failed
        cmp     byte [hda_dp_busy],0
        jne     failed
        cmp     ecx,2
        je      cross_adc
.verb:
        cmp     edx,0f0500h
        je      .power_get
        mov     eax,edx
        and     eax,0fff00h
        cmp     eax,070500h
        je      .power_set
        jmp     .normal
.power_get:
        cmp     ecx,7
        je      .read_request
        cmp     byte [power_test],1
        jne     failed
        cmp     ecx,3
        je      .read_request
        cmp     ecx,5
        je      .read_request
        cmp     ecx,6
        jne     failed
.read_request:
        movzx   eax,byte [requests+rcx]
        cmp     ecx,7
        jne     .ok
        cmp     word [lag],0
        je      .valid
        dec     word [lag]
        or      eax,30h
.valid:
        cmp     byte [invalid_power],0
        je      .power_valid
        mov     eax,-1
        cmp     byte [invalid_power],1
        je      .ok
        mov     eax,0fh               ; reserved request without PS-Error
        jmp     .ok
.power_valid:
        cmp     byte [power_error],0
        je      .ok
        or      eax,100h
        jmp     .ok
.power_set:
        cmp     byte [power_test],1     ; ready D0 needs no write
        jne     failed
        cmp     ecx,7
        ja      failed
        test    dl,dl
        jnz     .sleep
        cmp     byte [requests+rcx],0
        je      failed                  ; pending D0 must not be rewritten
        mov     byte [requests+rcx],0
        cmp     byte [sense_fault],1
        je      .lost
        cmp     ecx,7
        jne     .ok
        cmp     byte [wake_timeout],0
        je      .ok
.lost:
        stc
        ret
.sleep:
        cmp     byte [branch_test],0
        je      .normal_sleep
        shl     dword [power_order],4
        or      [power_order],ecx
        jmp     .save
.normal_sleep:
        cmp     byte [hot_test],0
        je      .not_live
        cmp     ecx,3
        je      .save
        cmp     ecx,5
        jne     failed
        cmp     byte [pin5_ctl],21h
        jne     failed
        jmp     .save
.not_live:
        cmp     byte [tag],53h
        jne     failed
        cmp     word [adc_format],4011h
        jne     failed
        cmp     byte [pin_ctl],25h
        je      .pin_restored
        cmp     byte [allow_dirty_pin],1
        jne     failed
.pin_restored:
        cmp     dword [amps],12218304h
        jne     failed
        shl     dword [power_order],4
        or      [power_order],ecx
        cmp     ecx,7
        jne     .save
        cmp     byte [ignore_sleep],0
        je      .save
        dec     byte [ignore_sleep]
        jmp     .ok
.save:
        mov     byte [requests+rcx],dl
        cmp     byte [sense_fault],2
        je      .lost
        cmp     ecx,7
        jne     .ok
        cmp     byte [sleep_timeout],0
        je      .ok
        stc
        ret
.normal:
        cmp     ecx,1
        jne     .widget
        mov     eax,021007h
        cmp     edx,HDA_GET_PARAMETER+0dh
        je      .ok
        cmp     edx,HDA_GET_PARAMETER+0ah
        jne     failed
        mov     eax,020040h
        jmp     .ok
.widget:
        cmp     ecx,2
        jne     .multi
        mov     eax,0100101h
        cmp     edx,HDA_GET_PARAMETER+9
        je      .ok
        mov     eax,1
        cmp     edx,HDA_GET_PARAMETER+0eh
        je      .ok
        cmp     edx,HDA_GET_CONNECTION
        jne     failed
        mov     eax,[adc_list]         ; only first short entry is valid
        jmp     .ok
.multi:
        cmp     ecx,8
        jae     .chain
        cmp     ecx,3
        je      .route
        cmp     ecx,6
        je      .mux
        cmp     ecx,7
        je      .mix
        cmp     ecx,4
        jb      failed
        cmp     ecx,5
        ja      failed
        movzx   eax,byte [power_test]
        cmp     byte [hot_test],0
        je      .pin_caps
        cmp     ecx,5
        je      .pin_caps
        xor     eax,eax
.pin_caps:
        shl     eax,10
        or      eax,040000bh
        cmp     edx,HDA_GET_PARAMETER+9
        je      .ok
        mov     eax,80001209h
        cmp     edx,HDA_GET_PARAMETER+0dh
        je      .ok
        movzx   eax,byte [pin_gain]
        cmp     edx,0b2000h
        je      .ok
        movzx   eax,byte [pin_gain+1]
        cmp     edx,0b0000h
        je      .ok
        mov     eax,edx
        and     eax,0fff00h
        cmp     eax,HDA_SET_PIN
        je      .control
        and     eax,0fc000h
        cmp     eax,HDA_SET_AMP+4000h
        je      .pin_amp
        mov     eax,[pin_caps]
        cmp     byte [hot_test],0
        je      .pin_parameter
        cmp     ecx,5
        jne     .pin_parameter
        or      eax,200h             ; supports its own 50% bias
.pin_parameter:
        cmp     edx,HDA_GET_PARAMETER+0ch
        je      .ok
        cmp     edx,0f0700h
        je      .read_control
        cmp     edx,HDA_SET_PIN_SENSE
        je      .trigger
        cmp     edx,HDA_GET_PIN_SENSE
        je      .sense
        cmp     edx,HDA_GET_PIN_DEFAULT
        jne     failed
        mov     eax,[pin4_default]
        cmp     ecx,4
        je      .ok
        mov     eax,[pin5_default]
        jmp     .ok
.trigger:
        cmp     byte [requests+rcx],0
        jne     failed
        cmp     byte [armed4+rcx-4],0
        jne     failed
        inc     byte [triggers4+rcx-4]
        mov     byte [armed4+rcx-4],1
        xor     ecx,ecx
        jmp     .ok
.sense:
        cmp     byte [requests+rcx],0
        jne     failed
        cmp     byte [armed4+rcx-4],1
        jne     failed
        cmp     byte [pending4+rcx-4],0
        je      .ready
        dec     byte [pending4+rcx-4]
        mov     eax,-1
        jnz     .ok
        shr     eax,1
        jmp     .ok
.ready:
        mov     byte [armed4+rcx-4],0
        mov     eax,[presence4+4*rcx-16]
        jmp     .ok
.pin_amp:
        cmp     byte [forbid_pin],0
        jne     failed
        test    edx,2000h
        jz      .right_pin
        mov     byte [pin_gain],dl
.right_pin:
        test    edx,1000h
        jz      .ok
        mov     byte [pin_gain+1],dl
        jmp     .ok
.read_control:
        movzx   eax,[pin_ctl]
        cmp     byte [hot_test],0
        je      .read_fault
        cmp     ecx,5
        jne     .read_fault
        movzx   eax,[pin5_ctl]
.read_fault:
        cmp     byte [bad_pin_read],0
        je      .ok
        mov     eax,-1
        cmp     byte [bad_pin_read],1
        je      .ok
        stc
        ret
.control:
        cmp     byte [hot_test],0
        je      .generic
        cmp     ecx,5
        jne     .generic
        mov     [pin5_ctl],dl
        cmp     byte [pin5_lost],0
        je      .ok
        dec     byte [pin5_lost]
        stc
        ret
.generic:
        cmp     byte [forbid_pin],0
        jne     failed
        cmp     byte [ignore_pin],0
        jne     .ok
        cmp     dl,25h                 ; keep the firmware restore intact
        jne     .new_control
        cmp     byte [ignore_restore],0
        je      .store_control
        dec     byte [ignore_restore]
        jmp     .ok
.new_control:
        xor     dl,[pin_flip]
.store_control:
        mov     [pin_ctl],dl
        cmp     byte [pin_error],0
        je      .ok
        stc
        ret
.chain:
        cmp     ecx,23
        ja      failed
        mov     eax,0300101h
        cmp     edx,HDA_GET_PARAMETER+9
        je      .ok
        mov     eax,1
        cmp     edx,HDA_GET_PARAMETER+0eh
        je      .ok
        cmp     edx,HDA_GET_CONNECTION
        jne     failed
        lea     eax,[rcx+1]
        cmp     ecx,23
        jne     .ok
        mov     eax,5
        jmp     .ok
.mux:
        movzx   eax,byte [power_test]
        shl     eax,10
        or      eax,[mux_caps]
        cmp     edx,HDA_GET_PARAMETER+9
        je      .ok
        mov     eax,2
        cmp     edx,HDA_GET_PARAMETER+0eh
        je      .ok
        movzx   eax,word [mux_inputs]
        cmp     edx,HDA_GET_CONNECTION
        je      .ok
        mov     eax,6
        cmp     edx,HDA_GET_PARAMETER+0dh
        je      .ok
        mov     eax,11
        cmp     edx,HDA_GET_PARAMETER+12h
        je      .ok
        movzx   eax,[mux_sel]
        cmp     edx,0f0100h
        je      .ok
        movzx   eax,[mux_gain]
        cmp     edx,0b2001h
        je      .ok
        movzx   eax,[mux_output]
        cmp     edx,0ba000h
        je      .ok
        mov     eax,edx
        and     eax,0fff00h
        cmp     eax,HDA_SET_CONNECTION
        jne     .mux_amp
        mov     [mux_sel],dl
        jmp     .ok
.mux_amp:
        cmp     eax,HDA_SET_AMP+6100h
        jne     .mux_out
        mov     [mux_gain],dl
        jmp     .ok
.mux_out:
        cmp     eax,HDA_SET_AMP+0a000h
        jne     failed
        cmp     byte [ignore_mux_gain],0
        jne     .ok
        mov     [mux_output],dl
        jmp     .ok
.mix:
        mov     eax,[mix_caps]
        cmp     edx,HDA_GET_PARAMETER+9
        je      .ok
        mov     eax,2
        cmp     edx,HDA_GET_PARAMETER+0eh
        je      .ok
        movzx   eax,[mix_source]
        shl     eax,8
        mov     al,[mix_first]
        cmp     edx,HDA_GET_CONNECTION
        je      .ok
        mov     eax,8000000ch
        cmp     edx,HDA_GET_PARAMETER+0dh
        je      .ok
        cmp     byte [requests+7],0
        jne     failed
        lea     r8,[mix_gain]
        mov     eax,edx
        and     eax,0fff00h
        jmp     .indexed
.tag:
        cmp     byte [cross_test],0
        je      .ordinary
        cmp     byte [capture_regs+80h],0
        jne     failed
        cmp     byte [cross_tag],0
        jne     failed
.ordinary:
        cmp     byte [forbid_pin],0
        jne     failed
        cmp     byte [forbid_converter],0
        jne     failed
        inc     byte [tag_writes]
        cmp     dl,20h
        jne     .store_tag
        xor     dl,[tag_flip]
.store_tag:
        mov     [tag],dl
        cmp     byte [lose_tag],0
        je      .ok
        dec     byte [lose_tag]
        stc
        ret
.format:
        cmp     byte [forbid_converter],0
        jne     failed
        cmp     byte [settled],1
        jne     failed
        mov     byte [settled],0
        inc     byte [format_writes]
        cmp     dx,4011h
        je      .old_format
        xor     dl,[format_flip]
        mov     [adc_format],dx
        cmp     byte [lose_format],0
        je      .ok
        stc
        ret
.old_format:
        cmp     byte [tag],0
        jne     failed
        cmp     byte [ignore_format],0
        je      .restore_format
        dec     byte [ignore_format]
        jmp     .ok
.restore_format:
        mov     [adc_format],dx
        jmp     .ok
.read_tag:
        movzx   eax,[tag]
        cmp     byte [bad_snapshot],2
        je      .invalid_snapshot
        cmp     al,20h
        jne     .ok
        cmp     byte [tag_timeout],0
        je      .ok
        stc
        ret
.read_format:
        movzx   eax,[adc_format]
        cmp     byte [bad_snapshot],1
        jne     .ok
.invalid_snapshot:
        mov     eax,-1
        jmp     .ok
.route:
        cmp     byte [branch_protect],0
        je      .adc
        ; Changes beyond the ADC must not write its mux, gain or tag.
        cmp     edx,080000h
        jb      failed
.adc:
        cmp     edx,020011h
        je      .format
        cmp     edx,024011h
        je      .format
        cmp     edx,0a0000h
        je      .read_format
        cmp     edx,0f0600h
        je      .read_tag
        cmp     edx,070620h
        je      .tag
        cmp     edx,070653h
        je      .tag
        cmp     edx,070600h
        je      .tag
        mov     eax,[widget]
        cmp     edx,HDA_GET_PARAMETER+9
        je      .ok
        mov     eax,[amp_caps]
        cmp     edx,HDA_GET_PARAMETER+0dh
        je      .ok
        mov     eax,82h
        cmp     edx,HDA_GET_PARAMETER+0eh
        je      .ok
        mov     eax,dword [first]
        cmp     edx,HDA_GET_CONNECTION
        je      .ok
        movzx   eax,[selector]
        cmp     byte [bad_selector],0
        je      .selector
        mov     eax,-1
.selector:
        cmp     edx,0f0100h
        je      .ok
        mov     eax,edx
        and     eax,0fff00h
        cmp     eax,HDA_SET_CONNECTION
        jne     .amp
        cmp     byte [stuck],0
        jne     .ok
        mov     [selector],dl
        jmp     .ok
.amp:
        lea     r8,[amps]
        cmp     byte [shared_adc],0
        je      .indexed
        ; Decode raw wire verbs independently of the production helper.
        cmp     edx,0b2000h
        je      .indexed
        cmp     edx,0b0000h
        jne     .shared_set
        cmp     byte [bad_adc_read],0
        je      .indexed
        mov     eax,-1
        jmp     .ok
.shared_set:
        cmp     byte [bad_adc_read],0
        jne     failed
        mov     ecx,edx
        and     ecx,0fcf00h
        cmp     ecx,034000h            ; input SET, index 0
        jne     failed
        cmp     edx,03500ah
        jne     .startup
        cmp     byte [stuck_adc_right],0
        jne     .ok
.startup:
        cmp     edx,037007h
        jne     .indexed
        cmp     byte [stuck_adc_right],0
        je      .indexed
        mov     byte [amps],dl
        jmp     .ok
.indexed:
        cmp     eax,0b2000h
        je      .get
        cmp     eax,0b0000h
        jne     .set
        inc     r8
.get:
        movzx   ecx,dl
        cmp     ecx,1
        ja      failed
        movzx   eax,byte [r8+rcx*2]
        jmp     .ok
.set:
        and     eax,0fc000h
        cmp     eax,HDA_SET_AMP+4000h
        jne     failed
        mov     ecx,edx
        shr     ecx,8
        and     ecx,15
        cmp     ecx,1
        ja      failed
        test    edx,2000h
        jz      .right
        mov     [r8+rcx*2],dl
.right:
        test    edx,1000h
        jz      .ok
        cmp     dl,80h
        jne     .write
        cmp     byte [stuck],0
        jne     .ok
.write:
        mov     [r8+rcx*2+1],dl
        cmp     byte [right_timeouts],0
        je      .mix_error
        dec     byte [right_timeouts]
        stc
        ret
.mix_error:
        cmp     edx,HDA_SET_AMP+710ch
        jne     .ok
        cmp     byte [mix_error],0
        je      .ok
        mov     byte [mix_error],0
        stc
        ret
.ok:
        clc
        ret

section '.data' data readable writeable
include '../../kernel/drivers/audio/hda-input-state.inc'
capture_regs dw 0100h
        rb 254
hda_capture_owner dq 0
hda_capture_dead db 0
hda_dp_only db 0
hda_codec dd 0
hda_dp_busy db 0
hda_dp_owned db 0
hda_dp_address dd 0
hda_dp_pin dd 0
hda_dp_cvt dd 0
hda_stream dq 0
hda_owner dq 0
cross_test db 0
cross_tag db 0
cross_pin db 4
cross_format dw 4011h
cross_gain dw 4241h
cross_resets dd 0
branch_test db 0
branch_protect db 0
branch_offset dd 0
branch_sink rb PCM_CAPTURE_BYTES
hda_capture_next dd 0
hda_capture_unread dd 0
hda_capture_time dd 0
hda_capture_samples rq HDA_SLOTS
hda_dma dq 0
hot_test db 0
hot_pages dd 0
hot_copies dd 0
pin5_lost db 0
pin5_ctl db 21h
mix_first db 6
mux_caps dd 030010eh
mux_inputs dw 0703h
hot_bdl rb 4096
hot_pcm rb HDA_RING_BYTES
hda_first_node dd 2
hda_end_node dd 6
hda_group dd 1
hda_speaker dd 0
hda_headphone dd 0
hda_capture_pin dd 0
hda_capture_adc dd 0
hda_codec_id dd 0
shared_adc db 0
bad_adc_read db 0
stuck_adc_right db 0
right_timeouts db 0
hda_line_pin dd 0
hda_capture_ctl db 0
hda_route_input rw 128
widget dd 0300101h
amp_caps dd 80000007h
amps dd 12218304h
selector db 0
stuck db 0
adc_list dd 0fffffe03h
first dw 4
last dw 5
mix_caps dd 020050bh
mix_gain dd 92831425h
mix_source db 5
mix_error db 0
mux_sel db 0
mux_gain db 81h
mux_output db 82h
tag db 53h
adc_format dw 4011h
tag_writes db 0
format_writes db 0
settled db 0
delay_error db 0
lose_tag db 0
lose_format db 0
ignore_format db 0
bad_snapshot db 0
power_delays dd 0
lag dw 0
sense_fault db 0
ignore_mux_gain db 0
format_flip db 0
tag_flip db 0
tag_timeout db 0
forbid_converter db 0
bad_selector db 0
ignore_pin db 0
ignore_restore db 0
allow_dirty_pin db 0
pin_flip db 0
bad_pin_read db 0
forbid_pin db 0
power_error db 0
power_test db 0
requests dq 0
power_order dd 0
invalid_power db 0
wake_timeout db 0
sleep_timeout db 0
ignore_sleep db 0
pin_ctl db 0
pin_error db 0
pin_gain dw 8384h
pin_caps dd 3220h
pin4_default dd 0a00000h
pin5_default dd 0800000h
presence4 dd 0
presence dd 0
triggers4 db 0
triggers db 0
armed4 db 0
armed db 0
pending4 db 0
pending5 db 0
sense_delay_error db 0
