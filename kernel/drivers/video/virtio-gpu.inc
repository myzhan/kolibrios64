; VirtIO 1.x GPU, one 2D scanout.
; The desktop composes at its logical size. The scanout follows the host's pixel
; dimensions while preserving the aspect ratio of that logical canvas.

GPU_PCI_ID = 0x10501AF4
GPU_COMMON_VA = 0xFFFFC00020000000
GPU_NOTIFY_VA = GPU_COMMON_VA + 0x1000
GPU_CONFIG_VA = GPU_COMMON_VA + 0x2000
; Reserve the full 48 MiB backing range apart from PCI MMIO windows.
GPU_PIXELS_VA = 0xFFFFC00030000000
GPU_QUEUE_SIZE = 8
GPU_MAX_WIDTH = DISPLAY_MAX_WIDTH
GPU_MAX_HEIGHT = DISPLAY_MAX_HEIGHT
GPU_DEFAULT_WIDTH = VIDEO_ST_WIDTH * 2
GPU_DEFAULT_HEIGHT = VIDEO_ST_HEIGHT * 2
GPU_DEFAULT_SIZE = GPU_DEFAULT_WIDTH or (GPU_DEFAULT_HEIGHT shl 16)
GPU_MAX_PAGES = GPU_MAX_WIDTH * GPU_MAX_HEIGHT * 4 / MM_PAGE_SIZE
GPU_RESPONSE_BYTES = 24 + 16 * 24
GPU_REQUEST_BYTES = 32 + GPU_MAX_PAGES * 16
GPU_DISPLAY_EVENT = 1

GPU_GET_DISPLAY_INFO = 0x0100
GPU_CREATE_2D = 0x0101
GPU_UNREF = 0x0102
GPU_SET_SCANOUT = 0x0103
GPU_FLUSH = 0x0104
GPU_TRANSFER = 0x0105
GPU_ATTACH_BACKING = 0x0106
GPU_OK = 0x1100
GPU_DISPLAY_INFO = 0x1101
GPU_FORMAT_BGRX = 2

gpu_transport_init:
        video_enter
        xor     r12d, r12d
.scan:
        mov     ecx, r12d
        call    pci_next_function
        test    eax, eax
        jz      .bad
        lea     r12d, [rdx + 1]
        cmp     eax, GPU_PCI_ID
        jne     .scan
        mov     ebx, r8d
        mov     [gpu_pci], ebx
        lea     ecx, [rbx + 4]
        call    pci_cfg_read
        movzx   edx, ax
        or      edx, 0x406             ; memory space, bus master, INTx disable
        lea     ecx, [rbx + 4]
        call    pci_cfg_write

        mov     ecx, VIRTIO_PCI_CAP_COMMON
        mov     edx, ebx
        call    virtio_pci_capability
        test    eax, eax
        jnz     .bad
        cmp     r8d, 56
        jb      .bad
        mov     rcx, GPU_COMMON_VA
        mov     r8d, 56
        call    virtio_pci_map_registers
        test    eax, eax
        jnz     .bad
        mov     r12, rdx
        mov     byte [r12 + VIRTIO_PCI_DEVICE_STATUS], 0
        xor     r13d, r13d
.reset:
        cmp     byte [r12 + VIRTIO_PCI_DEVICE_STATUS], 0
        je      .features
        pause
        inc     r13d
        cmp     r13d, 0x100000
        jb      .reset
        jmp     .bad
.features:
        mov     byte [r12 + VIRTIO_PCI_DEVICE_STATUS], 3
        mov     dword [r12 + VIRTIO_PCI_DEVICE_FEATURE_SELECT], 1
        test    dword [r12 + VIRTIO_PCI_DEVICE_FEATURE], 1   ; VERSION_1
        jz      .bad
        mov     dword [r12 + VIRTIO_PCI_DRIVER_FEATURE_SELECT], 0
        mov     dword [r12 + VIRTIO_PCI_DRIVER_FEATURE], 0
        mov     dword [r12 + VIRTIO_PCI_DRIVER_FEATURE_SELECT], 1
        mov     dword [r12 + VIRTIO_PCI_DRIVER_FEATURE], 1
        mov     byte [r12 + VIRTIO_PCI_DEVICE_STATUS], 11
        test    byte [r12 + VIRTIO_PCI_DEVICE_STATUS], 8
        jz      .bad
        mov     word [r12 + VIRTIO_PCI_QUEUE_SELECT], 0
        cmp     word [r12 + VIRTIO_PCI_QUEUE_ENTRIES], GPU_QUEUE_SIZE
        jb      .bad
        mov     word [r12 + VIRTIO_PCI_QUEUE_ENTRIES], GPU_QUEUE_SIZE

        mov     rcx, GPU_NOTIFY_VA
        mov     edx, ebx
        movzx   r8d, word [r12 + VIRTIO_PCI_QUEUE_NOTIFY_OFF]
        call    virtio_pci_map_notify
        test    eax, eax
        jnz     .bad
        mov     [gpu_notify], rdx

        mov     ecx, VIRTIO_PCI_CAP_DEVICE
        mov     edx, ebx
        call    virtio_pci_capability
        test    eax, eax
        jnz     .bad
        cmp     r8d, 12
        jb      .bad
        mov     rcx, GPU_CONFIG_VA
        mov     r8d, 12
        call    virtio_pci_map_registers
        test    eax, eax
        jnz     .bad
        cmp     dword [rdx + 8], 0
        je      .bad
        mov     [gpu_config], rdx

        ; The kernel image is physically contiguous. Resolve its offset
        ; once for the ring and the DMA command buffers in video data.
        sub     rsp, 64
        lea     rcx, [gpu_descriptors]
        lea     rdx, [rsp + 32]
        call    mm_vmm_resolve
        mov     rdx, [rsp + 32 + 48]
        add     rsp, 64
        test    eax, eax
        jnz     .bad
        sub     rdx, gpu_descriptors
        mov     [gpu_dma_delta], rdx
        mov     rax, gpu_descriptors
        add     rax, rdx
        mov     [r12 + VIRTIO_PCI_QUEUE_DESC], rax
        mov     rax, gpu_available
        add     rax, rdx
        mov     [r12 + VIRTIO_PCI_QUEUE_AVAIL], rax
        mov     rax, gpu_used
        add     rax, rdx
        mov     [r12 + VIRTIO_PCI_QUEUE_USED], rax
        mov     word [gpu_available], 1   ; poll completions without interrupts
        mov     word [r12 + VIRTIO_PCI_QUEUE_ENABLE], 1
        mov     byte [r12 + VIRTIO_PCI_DEVICE_STATUS], 15
        xor     eax, eax
        jmp     .out
.bad:
        mov     eax, VIDEO_ENOTSUP
.out:
        video_leave
        ret

; ECX = request bytes, EDX = expected reply type, R8D = minimum reply
; length. Only one descriptor chain may be owned by the device.
gpu_submit:
        video_enter
        mov     eax, VIDEO_EIO
        cmp     byte [video_gpu_inflight], 0
        jne     .out
        mov     r12d, edx
        mov     r13d, r8d
        mov     rax, [gpu_dma_delta]
        lea     rdx, [gpu_request]
        add     rdx, rax
        mov     [gpu_descriptors], rdx
        mov     [gpu_descriptors + 8], ecx
        mov     dword [gpu_descriptors + 12], 0x00010001
        lea     rdx, [gpu_response]
        add     rdx, rax
        mov     [gpu_descriptors + 16], rdx
        mov     dword [gpu_descriptors + 24], GPU_RESPONSE_BYTES
        mov     dword [gpu_descriptors + 28], 2
        movzx   ebx, word [gpu_available + 2]
        mov     eax, ebx
        and     eax, GPU_QUEUE_SIZE - 1
        mov     word [gpu_available + 4 + rax*2], 0
        mov     byte [video_gpu_inflight], 1
        lea     r14d, [rbx + 1]
        sfence
        mov     [gpu_available + 2], r14w
        mfence
        mov     rax, [gpu_notify]
        mov     word [rax], 0
        mov     ecx, 0x400000
.wait:
        cmp     [gpu_used + 2], r14w
        je      .complete
        pause
        dec     ecx
        jnz     .wait
        mov     eax, VIDEO_EIO
        jmp     .out
.complete:
        lfence
        mov     byte [video_gpu_inflight], 0
        and     ebx, GPU_QUEUE_SIZE - 1
        cmp     dword [gpu_used + 4 + rbx*8], 0
        jne     .error
        cmp     [gpu_used + 8 + rbx*8], r13d
        jb      .error
        cmp     [gpu_response], r12d
        jne     .error
        xor     eax, eax
        jmp     .out
.error:
        mov     eax, VIDEO_EIO
.out:
        video_leave
        ret

; EAX = command type. All current commands use an unfenced header.
gpu_header:
        mov     [gpu_request], eax
        mov     dword [gpu_request + 4], 0
        mov     qword [gpu_request + 8], 0
        mov     qword [gpu_request + 16], 0
        ret

gpu_submit_ok:
        mov     edx, GPU_OK
        mov     r8d, 24
        jmp     gpu_submit

; Read scanout 0's preferred dimensions when the frontend changes.
; A compositor may notify a zero size when the window is minimized.
gpu_query_mode:
        video_enter
        cmp     byte [video_gpu_inflight], 0
        jne     .out
        mov     rax, [gpu_config]
        mov     dword [rax + 4], GPU_DISPLAY_EVENT
        mov     eax, GPU_GET_DISPLAY_INFO
        call    gpu_header
        mov     ecx, 24
        mov     edx, GPU_DISPLAY_INFO
        mov     r8d, GPU_RESPONSE_BYTES
        call    gpu_submit
        test    eax, eax
        jnz     .out
        mov     ecx, [gpu_response + 32]
        mov     edx, [gpu_response + 36]
        mov     eax, VIDEO_ENOTREADY
        cmp     ecx,4
        jb      .out
        cmp     edx,4
        jb      .out
        mov     r8d,GPU_MAX_WIDTH
        cmp     ecx,r8d
        cmova   ecx,r8d
        mov     r8d,GPU_MAX_HEIGHT
        cmp     edx,r8d
        cmova   edx,r8d
        mov     eax,edx
        shl     eax,16
        or      eax,ecx
        mov     [gpu_host_size],eax
        xor     eax,eax
        cmp     dword [gpu_manual_size],0
        jne     .out
        call    gpu_set_mode
.out:
        video_leave
        ret

; ECX = required pages. Grow one retained, kernel-only backing mapping.
; Each successfully mapped page can serve future resources of any size.
gpu_grow_backing:
        video_enter
        mov     r12d, ecx
        mov     ebx, [gpu_pages]
        mov     r15d, ebx
.next:
        cmp     ebx, r12d
        jae     .ok
        call    pmm_alloc_page
        test    eax, eax
        jnz     .rollback
        mov     r13, rdx
        mov     rcx, GPU_PIXELS_VA
        mov     eax, ebx
        shl     rax, MM_PAGE_SHIFT
        add     rcx, rax
        mov     r8, MM_MAP_RW or MM_MAP_NX
        call    vmm_map_page
        test    eax, eax
        jnz     .free
        mov     [gpu_backing + rbx*8], r13
        inc     ebx
        mov     [gpu_pages], ebx
        jmp     .next
.free:
        mov     r14d, eax
        mov     rcx, r13
        call    pmm_free_page
        mov     eax, r14d
.rollback:
        mov     r14d, eax
.unmap:
        cmp     ebx, r15d
        je      .rolled_back
        dec     ebx
        mov     rcx, GPU_PIXELS_VA
        mov     eax, ebx
        shl     rax, MM_PAGE_SHIFT
        add     rcx, rax
        call    vmm_unmap_page
        test    eax, eax
        jnz     .out
        mov     [gpu_pages], ebx
        mov     rcx, rdx
        call    pmm_free_page
        test    eax, eax
        jnz     .out
        jmp     .unmap
.rolled_back:
        mov     eax, r14d
        jmp     .out
.ok:
        xor     eax, eax
.out:
        video_leave
        ret

; R12D = resource, R13D = scanout width, R14D = scanout height.
; Prepare a rectangle at the origin for the three rect commands.
gpu_rectangle:
        sub     rsp, 40
        call    gpu_header
        add     rsp, 40
        mov     qword [gpu_request + 24], 0
        mov     [gpu_request + 32], r13d
        mov     [gpu_request + 36], r14d
        ret

gpu_transfer:
        sub     rsp, 40
        mov     eax, GPU_TRANSFER
        call    gpu_rectangle
        add     rsp, 40
        mov     qword [gpu_request + 40], 0
        mov     [gpu_request + 48], r12d
        mov     dword [gpu_request + 52], 0
        mov     ecx, 56
        jmp     gpu_submit_ok

gpu_flush:
        sub     rsp, 40
        mov     eax, GPU_FLUSH
        call    gpu_rectangle
        add     rsp, 40
        mov     [gpu_request + 40], r12d
        mov     dword [gpu_request + 44], 0
        mov     ecx, 48
        jmp     gpu_submit_ok

; ECX = resource to release, after changing the scanout.
gpu_drop:
        cmp     byte [video_gpu_inflight], 0
        jne     .out
        sub     rsp, 40
        mov     eax, GPU_UNREF
        call    gpu_header
        add     rsp, 40
        mov     [gpu_request + 24], ecx
        mov     dword [gpu_request + 28], 0
        mov     ecx, 32
        jmp     gpu_submit_ok
.out:
        ret

; ECX/EDX = requested dimensions. Keep old scanout until a rendered
; replacement is ready. Consecutive pages share one DMA entry.
gpu_set_mode:
        video_enter
        mov     eax, VIDEO_ENOTSUP
        cmp     ecx, 4
        jb      .out
        cmp     edx, 4
        jb      .out
        cmp     byte [video_gpu_inflight], 0
        jne     .out
        mov     r13d, GPU_MAX_WIDTH
        cmp     ecx, r13d
        cmovb   r13d, ecx
        mov     r14d, GPU_MAX_HEIGHT
        cmp     edx, r14d
        cmovb   r14d, edx
        cmp     r13d, [gpu_width]
        jne     .allocate
        cmp     r14d, [gpu_height]
        je      .unchanged
.allocate:
        mov     r15d, r13d
        imul    r15d, r14d
        lea     r15d, [r15d * 4 + MM_PAGE_SIZE - 1]
        shr     r15d, MM_PAGE_SHIFT
        mov     ecx, r15d
        call    gpu_grow_backing
        test    eax, eax
        jnz     .out
        mov     r12d, 1
        cmp     dword [gpu_output_id], 1
        jne     .create
        mov     r12d, 2
.create:
        mov     eax, GPU_CREATE_2D
        call    gpu_header
        mov     [gpu_request + 24], r12d
        mov     dword [gpu_request + 28], GPU_FORMAT_BGRX
        mov     [gpu_request + 32], r13d
        mov     [gpu_request + 36], r14d
        mov     ecx, 40
        call    gpu_submit_ok
        test    eax, eax
        jnz     .out

        mov     eax, GPU_ATTACH_BACKING
        call    gpu_header
        mov     [gpu_request + 24], r12d
        lea     rdi, [gpu_request + 32]
        xor     ebx, ebx
        xor     ecx, ecx
.entry:
        mov     rax, [gpu_backing + rbx*8]
        mov     [rdi], rax
        xor     edx, edx
.extend:
        inc     ebx
        add     edx, MM_PAGE_SIZE
        cmp     ebx, r15d
        jae     .emit
        lea     r8, [rax + rdx]
        cmp     [gpu_backing + rbx*8], r8
        je      .extend
.emit:
        mov     [rdi + 8], rdx
        add     rdi, 16
        inc     ecx
        cmp     ebx, r15d
        jb      .entry
        mov     [gpu_request + 28], ecx
        shl     ecx, 4
        add     ecx, 32
        call    gpu_submit_ok
        test    eax, eax
        jnz     .discard

        mov     ecx, r13d
        mov     edx, r14d
        call    gpu_render
        call    gpu_transfer
        test    eax, eax
        jnz     .discard
        mov     eax, GPU_SET_SCANOUT
        call    gpu_rectangle
        mov     dword [gpu_request + 40], 0
        mov     [gpu_request + 44], r12d
        mov     ecx, 48
        call    gpu_submit_ok
        test    eax, eax
        jnz     .discard

        mov     ebx, [gpu_output_id]
        mov     [gpu_output_id], r12d
        mov     [gpu_width], r13d
        mov     [gpu_height], r14d
        mov     byte [video_gpu_dirty], 1
        call    gpu_flush
        test    eax, eax
        jnz     .cleanup
        mov     byte [video_gpu_dirty], 0
.cleanup:
        test    ebx, ebx
        jz      .unchanged
        mov     ecx, ebx
        call    gpu_drop
.unchanged:
        xor     eax, eax
        jmp     .out
.discard:
        mov     ecx, r12d
        call    gpu_drop
        mov     eax, VIDEO_EIO
.out:
        video_leave
        ret

; ECX/EDX = physical output dimensions.
gpu_render:
        sub     rsp, 56
        mov     r8, GPU_PIXELS_VA
        mov     r9d, ecx
        mov     dword [rsp+32], VIDEO_FMT_BGRX
        mov     dword [rsp+40], GOP_VIEW_FIT
        call    video_render_scanout
        add     rsp, 56
        ret

video_gpu_init:
        video_enter
        call    gpu_transport_init
        test    eax, eax
        jnz     .out
        call    gpu_query_mode
        test    eax, eax
        jz      .enable
        mov     ecx, GPU_DEFAULT_WIDTH
        mov     edx, GPU_DEFAULT_HEIGHT
        call    gpu_set_mode
        test    eax, eax
        jnz     .out
.enable:
        mov     byte [video_gpu_online], 1
.out:
        video_leave
        ret

video_gpu_pump:
        cmp     byte [video_gpu_online], 0
        je      .inactive
        cmp     byte [video_gpu_inflight], 0
        jne     .inactive
        video_enter
        mov     rax, [gpu_config]
        test    dword [rax], GPU_DISPLAY_EVENT
        jz      .present
        call    gpu_query_mode
.present:
        call    video_display_expire
        cmp     byte [video_gpu_dirty], 0
        je      .out
        cmp     byte [video_gpu_inflight], 0
        jne     .out
        mov     rax, [irq_tick_count]
        cmp     rax, [gpu_next_frame]
        jb      .out
        add     rax, 3                 ; at most ~33 fps for ordinary damage
        mov     [gpu_next_frame], rax
        mov     r12d, [gpu_output_id]
        mov     r13d, [gpu_width]
        mov     r14d, [gpu_height]
        mov     ecx, r13d
        mov     edx, r14d
        call    gpu_render
        call    gpu_transfer
        test    eax, eax
        jnz     .out
        call    gpu_flush
        test    eax, eax
        jnz     .out
        mov     byte [video_gpu_dirty], 0
.out:
        video_leave
.inactive:
        ret
