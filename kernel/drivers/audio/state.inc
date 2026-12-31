; PIT channel 2 is shared by every process. Zero means the gate is closed.
pc_speaker_deadline dq 0
pc_speaker_muted db 0
pc_speaker_bound db 0
pc_speaker_owner dq 0

pc_speaker_sequence rb SPEAKER_SEQUENCE_LIMIT*3
pc_speaker_pending rb SPEAKER_SEQUENCE_LIMIT*3
pc_speaker_count dd 0
pc_speaker_index dd 0

align 8
mpu401_owner dq 0
mpu401_present db 0

align 8
ac97_capture_owner dq 0
ac97_capture_pages dq 0
ac97_capture_next dd 0
ac97_capture_source dw 0
ac97_capture_gain dw 0
ac97_capture_dead db 0
align 8
ac97_owner dq 0
ac97_probed dd 0
ac97_next dd 0
ac97_mix dq 0
ac97_bus dq 0
align 8
ac97_pages rq 33                 ; BDL followed by one physical page per slot
ac97_sis db 0
ac97_qemu_ich db 0
align 4
ac97_mixer_trim dd 65536

align 8
sb16_owner dq 0
sb16_dma_buffer dq 0
sb16_progress dq 0
sb16_probed dd 0
sb16_head dd 0
sb16_queued dd 0
sb16_valid dd 0
sb16_phase dd 0
sb16_previous_left dd 0
sb16_previous_right dd 0
sb16_base dw 0
sb16_dma_channel db 0
sb16_active db 0
sb16_half db 0
pcm_backend db 0
align 8
pcm_volume_level dd 5
pcm_volume_mute dd 0
pcm_volume_sequence dq 0
pcm_mixer_levels dd PCM_MIXER_MAX, PCM_MIXER_MAX
align 4
sb16_input rb 4096
sb16_queue rb 32768

align 8
include 'hda-input-state.inc'
align 8
hda_capture_owner dq 0
hda_capture_samples rq HDA_SLOTS
hda_capture_adc dd 0
hda_capture_pin dd 0
hda_capture_next dd 0
hda_capture_unread dd 0
hda_capture_time dd 0
hda_capture_ctl db 0
hda_capture_dead db 0
hda_capture_amp rb 3                  ; restore mask, left, right
align 8
hda_owner dq 0
hda_stream dq 0
hda_dma dq 0
hda_samples rq HDA_SLOTS
hda_visited dq 0,0
hda_output_undo rq OUT_HEADER/8 + HDA_OUTPUT_RECORDS ; pin snapshots and per-widget changes
hda_output_power db 0,HDA_OUTPUT_POWER_NODES
                 rw HDA_OUTPUT_POWER_NODES
hda_dp_power db 0,3
             rw 3
align 8
hda_probed dd 0
hda_codec dd 0
hda_controller_id dd 0
hda_controller_bdf dd 0
hda_playback_fault dd 0              ; cached SYSTEM_HDA_DP 5, output only
hda_codec_mask dd 0
hda_dp_saved dd 0
hda_dp_address dd 0
hda_dp_pin dd 0
hda_dp_cvt dd 0
hda_dp_pin_caps dd 0                ; saved through pin and converter D0
hda_dp_frame dd 0
hda_dp_n_mask dd 0                  ; nonzero while clock fields need restoring
hda_dp_n_old dd 0
hda_dp_m_old dd 0
hda_dp_n_target dd 0
hda_dp_m_target dd 0
hda_dp_ticks dq 0
hda_dp_next dq 0
hda_dp_wake_retry dq 0
hda_dp_wake_due dq 0                 ; TSC deadline for the live low/high phase
hda_dp_confirm dq 0                  ; sustained operation restores retry budget
hda_dp_frame_until dq 0              ; timeout since the last observed scanout change
hda_dp_rate dd 0                     ; link clock used by this probe
hda_dp_config dw 0
hda_dp_cooldown db 0                 ; seconds between single recovery probes
hda_dp_incomplete db 0               ; at least one EDID block unreadable
hda_dp_stalled db 0                  ; waiting for the stopped pipe to advance
hda_dp_worked db 0                   ; previously verified on this same link
hda_dp_state db 0
hda_dp_fault db 0                    ; last failed check on this route
hda_dp_auto db 1                    ; cleared on probe or explicit user selection
hda_dp_deferred db 0                ; 1 early CNP probe missed display, 2 retry consumed
hda_dp_only db 0                    ; no analog route, even while DP is off
hda_dp_wake_owned db 0
hda_dp_wake_tried db 0               ; one live pulse until a stable or new link
hda_dp_busy db 0
hda_dp_owned db 0
hda_dp_pipe db 0
hda_dp_port db 0
hda_dp_attempt db 0
hda_dp_compact db 0                ; bridge rejected address-only I2C framing
hda_dp_block_no db 0
hda_dp_last_block db 0
hda_dp_block_tries db 0
hda_dp_block_used db 0              ; received byte count within this block
hda_dp_read_max db 0                ; limit for the next slice when used > 0
hda_dp_amp_channels db 0            ; channels to restore on the selected DP pin
hda_dp_amp_saved dw 0               ; original left/right gain and mute
hda_dp_amp_target dw 0              ; unmuted 0 dB, duplicated for mono reads
hda_dp_enabling db 0                ; final XMIT / pin SETs attempted
hda_dp_select db 0                  ; 0xff for a fixed connection
hda_dp_multi db 0                   ; nonzero when SST needs device entry 0
hda_dp_ict db 0                     ; nonzero IEC coding type to restore
hda_dp_pin_power db 0               ; WCAP_POWER, even when already in D0
hda_dp_cvt_power db 0
hda_dp_power_nid db 0               ; nonzero while DP_SYNC waits for D0
hda_dp_conn_count db 0
hda_dp_conn_index db 0
align 4
hda_dp_dirty dd 0
hda_dp_old rw DP_ROUTE_FIELDS
align 4
hda_dp_edid rb 128
hda_codec_id dd 0
hda_group dd 0
hda_first_node dd 0
hda_end_node dd 0
hda_corb_mask dd 0
hda_rirb_mask dd 0
hda_rirb_read dd 0
hda_speaker dd 0
hda_line_pin dd 0
hda_line_ctl dd 0
hda_line_detect db 0
hda_line_sense_caps db 0
align 4
hda_headphone dd 0
hda_primary_ctl dd 0
hda_jack_ctl dd 0
hda_jack_polled dd 0
hda_route_input rw 128
hda_mute_polled dd 0
hda_mute_target db 0
hda_mute_retries db 0
hda_mute_gain rw 128               ; muted SET_AMP payload, zero if unsupported
hda_pin_muted rq 2                 ; per-NID jack policy, independent of master mute
hda_jack_active db 0
hda_jack_sense_caps db 0
hda_jack_unsol db 0                ; latched headphone / line notification tags
hda_jack_pending db 0              ; coalesced events, both bits on ring overrun
hda_jack_retry db 0
hda_jack_candidate db 0            ; output mask awaiting a second sample
hda_sense_nid db 0                 ; triggered measurement awaiting GET
hda_sense_left db 0
hda_immediate db 0
align 4
hda_read_pos dd 0
hda_write_pos dd 0
hda_cleared dd 0
hda_polled dd 0
hda_input rb HDA_BUF_BYTES

align 8
es137x_owner dq 0
es137x_ring dq 0
es137x_last_poll dq 0
es137x_last_motion dq 0
es137x_probed dd 0
es137x_base dd 0
es137x_id dd 0
es137x_control dd 0
es137x_status dd 0                     ; persistent AC97 RESET# level
es137x_play_pos dd 0
es137x_write_pos dd 0
es137x_phase dd 0
es137x_previous_left dd 0
es137x_previous_right dd 0
es137x_input rb 4096

align 8
cmi_owner dq 0
cmi_ring dq 0
cmi_last_poll dq 0
cmi_last_motion dq 0
cmi_probed dd 0
cmi_base dd 0
cmi_play_pos dd 0
cmi_write_pos dd 0
cmi_input rb 4096

align 8
fm801_owner dq 0
fm801_ring dq 0
fm801_last_poll dq 0
fm801_last_motion dq 0
fm801_probed dd 0
fm801_base dd 0
fm801_play_pos dd 0
fm801_write_pos dd 0
fm801_input rb FM801_WRITE_BLOCK

align 8
pcm_dma_owner dq 0
pcm_dma_buffer dq 0
pcm_dma_position dq 0
pcm_dma_start dq 0
pcm_dma_halt dq 0
pcm_dma_last_poll dq 0
pcm_dma_last_motion dq 0
pcm_dma_read_pos dd 0
pcm_dma_write_pos dd 0
pcm_dma_input rb PCM_DMA_BLOCK

emu_probed dd 0
emu_base dd 0
geode_probed dd 0
align 8
geode_base dq 0

align 8
via_owner dq 0
via_ring dq 0
via_table dq 0
via_last_poll dq 0
via_last_motion dq 0
via_probed dd 0
via_base dd 0
via_channel dd 0
via_play_pos dd 0
via_write_pos dd 0
via_revision db 0
align 4
via_input rb VIA_PERIOD
