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
ac97_master_linear db 0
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
hda_probed dd 0
hda_codec dd 0
hda_group dd 0
hda_first_node dd 0
hda_end_node dd 0
hda_corb_mask dd 0
hda_rirb_mask dd 0
hda_rirb_read dd 0
hda_speaker dd 0
hda_headphone dd 0
hda_primary_ctl dd 0
hda_jack_ctl dd 0
hda_jack_polled dd 0
hda_route_input rw 128
hda_mute_polled dd 0
hda_mute_target db 0
hda_mute_retries db 0
hda_mute_gain rb 128               ; bit 7: output amp with mute, bits 6:0: gain
hda_jack_active db 0
hda_jack_trigger db 0
hda_jack_unsol db 0
hda_jack_pending db 0
hda_jack_retry db 0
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
