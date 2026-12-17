video_gpu_dirty:        db 0
video_gpu_online:       db 0
video_gpu_inflight:     db 0
        align 8
gpu_pci:                dd 0
gpu_output_id:          dd 0
gpu_notify:             dq 0
gpu_config:             dq 0
gpu_dma_delta:          dq 0
gpu_next_frame:         dq 0
gpu_pages:              dd 0
gpu_width:              dd 0
gpu_height:             dd 0
gpu_host_size:          dd 0
gpu_manual_size:        dd 0
gpu_preview_manual:     dd 0
gpu_preview_fallback:   dd 0
gpu_preview_owner:      dq 0
gpu_preview_deadline:   dq 0
        align 4096
gpu_descriptors:        db GPU_QUEUE_SIZE * 16 dup 0
gpu_available:          db 4 + GPU_QUEUE_SIZE * 2 dup 0
        align 4
gpu_used:               db 4 + GPU_QUEUE_SIZE * 8 dup 0
        align 16
gpu_response:           db GPU_RESPONSE_BYTES dup 0
        align 4096
gpu_request:            rb GPU_REQUEST_BYTES - 1
                        db 0
gpu_backing:            dq GPU_MAX_PAGES dup 0
