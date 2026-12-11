;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;

; ------------------------------------------------------------------
; the virtio read backend: T_IN only, chunked through the bounce page
; in
; rcx = start LBA, rdx = caller buffer, r8 = sector count
; out
; eax = BLK_OK, BLK_EINVAL (n = 0), BLK_EFAULT (null buffer),
;       BLK_EOVERFLOW (range beyond capacity, no device traffic),
;       BLK_EIO (device fault or timeout, the backend disarms)
; one request in flight: desc 0 header -> desc 1 data -> desc 2 status
; ------------------------------------------------------------------

if defined K64_RUNTIME
; RDX points to a 20-byte kernel output buffer.
VIRTIO_BLK_F_FLUSH = 1 shl 9
VIRTIO_BLK_T_FLUSH = 4
VIRTIO_BLK_T_GET_ID = 8
VIRTIO_BLK_ID_BYTES = 20

blk_get_id:
        xor     ecx, ecx
        mov     r8d, 1
        mov     r9d, VIRTIO_BLK_T_GET_ID
        jmp     blk_virtio_transfer

blk_virtio_flush:
        test    dword [blk_virtio_features],VIRTIO_BLK_F_FLUSH
        jz      .unsupported
        xor     ecx,ecx
        xor     edx,edx
        mov     r8d,1
        mov     r9d,VIRTIO_BLK_T_FLUSH
        jmp     blk_virtio_transfer
.unsupported:
        mov     eax,BLK_ENOTSUP
        ret

blk_virtio_write:
        cmp     byte [blk_readonly], 0
        jne     .readonly
        mov     r9d, BLK_T_OUT
        jmp     blk_virtio_transfer
.readonly:
        mov     eax, BLK_EPERM
        ret
end if

blk_virtio_read:
if defined K64_RUNTIME
        xor     r9d, r9d
blk_virtio_transfer:
end if
        blk_enter
if defined K64_RUNTIME
        mov     [rsp + 32], r9d
end if
        cld
        cmp     qword [blk_ready], 0
        je      .notready
if defined K64_RUNTIME
        cmp     r9d,VIRTIO_BLK_T_FLUSH
        je      .prepare
end if
        test    r8, r8
        jz      .einval
        test    rdx, rdx
        jz      .efault
        mov     rax, rcx
        add     rax, r8
        jc      .erange
        cmp     rax, [blk_capacity]
        ja      .erange

.prepare:
        mov     r13, rcx                ; current LBA
        mov     r14, r8                 ; sectors left
        mov     r15, rdx                ; caller cursor
        mov     r12, [blk_qnum]
        dec     r12                     ; slot mask, qnum is a power of 2

        ; ring geometry, fixed for the whole transfer: r10 points at
        ; the avail ring, r11 at the used ring (legacy 4096 align)
if defined K64_RUNTIME
        mov     rsi, [blk_virtio_ring_va]
        lea     r8, [rsi + VIRTIO_BLK_DMA_REQ]
        lea     r10, [r12 + 1]
        call    virtio_pci_ring_offsets
        add     r10, rsi
        add     r11, rsi
else
        mov     rsi, blk_vring
        mov     rax, [blk_qnum]
        mov     rdx, rax
        shl     rax, 4                  ; avail_off = 16*q
        shl     rdx, 1
        lea     r11, [rax + rdx + 6]    ; 16*q + 6 + 2*q, pre align
        add     r11, BLK_VRING_ALIGN - 1
        and     r11, not (BLK_VRING_ALIGN - 1)
        add     r11, rsi                ; used ring VA
        lea     r10, [rsi + rax]        ; avail ring VA
end if

.chunk:
        mov     rbx, r14
        cmp     rbx, BLK_DMA_SECTORS
        jbe     .have_n
        mov     rbx, BLK_DMA_SECTORS
.have_n:
        ; the request header and the status sentinel
if defined K64_RUNTIME
        mov     rdx, r8
        mov     eax, [rsp + 32]
        mov     [rdx + BLK_REQ_HDR_OFF], eax
else
        mov     rdx, blk_req
        mov     dword [rdx + BLK_REQ_HDR_OFF], BLK_T_IN
end if
        mov     dword [rdx + BLK_REQ_HDR_OFF + 4], 0
        mov     [rdx + BLK_REQ_HDR_OFF + 8], r13
        mov     byte [rdx + BLK_REQ_STATUS_OFF], 0xFF

        ; desc 0: header, device readable, chains to the data
        mov     rax, [blk_req_phys]
        mov     [rsi + 0], rax
        mov     dword [rsi + 8], BLK_HEADER_SIZE
        mov     word [rsi + 12], BLK_DESC_F_NEXT
        mov     word [rsi + 14], BLK_DESC_DATA
if defined K64_RUNTIME
        cmp     dword [rsp+32],VIRTIO_BLK_T_FLUSH
        jne     .data_descriptor
        mov     word [rsi+14],BLK_DESC_STATUS
        mov     dword [rsi+24],0
        jmp     .status_descriptor
.data_descriptor:
end if
        ; desc 1: the bounce page, device writable, chains to status
        mov     rax, [blk_dma_phys]
        mov     [rsi + 16], rax
        mov     eax, ebx
        shl     eax, 9
if defined K64_RUNTIME
        cmp     dword [rsp + 32], VIRTIO_BLK_T_GET_ID
        jne     .data_length
        lea     rax, [rsi + VIRTIO_BLK_DMA_BOUNCE]
        mov     qword [rax], 0
        mov     qword [rax + 8], 0
        mov     dword [rax + 16], 0
        mov     eax, VIRTIO_BLK_ID_BYTES
.data_length:
end if
        mov     [rsi + 24], eax
        mov     word [rsi + 28], BLK_DESC_F_WRITE or BLK_DESC_F_NEXT
        mov     word [rsi + 30], BLK_DESC_STATUS
if defined K64_RUNTIME
        cmp     dword [rsp + 32], BLK_T_OUT
        jne     .status_descriptor
        mov     word [rsi + 28], BLK_DESC_F_NEXT
        mov     rax, rsi
        lea     rdi, [rsi + VIRTIO_BLK_DMA_BOUNCE]
        mov     rsi, r15
        mov     ecx, [rax + 24]
        rep     movsb
        mov     rsi, rax
.status_descriptor:
end if
        ; desc 2: the status byte, device writable, end of chain
        mov     rax, [blk_req_phys]
        add     rax, BLK_REQ_STATUS_OFF
        mov     [rsi + 32], rax
        mov     dword [rsi + 40], BLK_STATUS_SIZE
        mov     word [rsi + 44], BLK_DESC_F_WRITE
        mov     word [rsi + 46], 0

        ; publish the head in the avail ring, free running u16 idx
        movzx   edx, word [r10 + 2]
        mov     r9d, edx
        and     r9d, r12d
        mov     word [r10 + 4 + r9*2], BLK_DESC_HEAD
        inc     edx
        mov     word [r10 + 2], dx

        ; notify queue 0
if defined K64_RUNTIME
        mov     rax, [blk_modern_notify]
        test    rax, rax
        jz      .notify_legacy
        mfence
        mov     word [rax], BLK_QUEUE_SEL
        jmp     .wait
.notify_legacy:
end if
        mov     ecx, BLK_PIO_QUEUE_NOTIFY
        mov     edx, BLK_QUEUE_SEL
        call    blk_pio_out16
.wait:

        ; poll the used idx with a bounded pause budget, IF stays 0
        mov     r9d, BLK_POLL_MAX
        movzx   edx, word [blk_last_used]
        inc     edx
        and     edx, BLK_U16_MASK
.poll:
        cmp     word [r11 + 2], dx
        je      .done
        pause
        dec     r9d
        jnz     .poll
        jmp     .eio
.done:
if defined K64_RUNTIME
        lfence
end if
        ; the used entry must name our head and count data + status
        movzx   r9d, word [blk_last_used]
        and     r9d, r12d
        cmp     dword [r11 + 4 + r9*8], BLK_DESC_HEAD
        jne     .eio
if defined K64_RUNTIME
        mov     eax, [rsi + 24]
        cmp     dword [rsp + 32], VIRTIO_BLK_T_GET_ID
        jne     .transfer_status
        cmp     byte [r8 + BLK_REQ_STATUS_OFF], BLK_S_OK
        jne     .id_error
.transfer_status:
        xor     ecx, ecx
        cmp     dword [rsp + 32], BLK_T_OUT
        cmove   eax, ecx
else
        mov     eax, ebx
        shl     eax, 9
end if
        inc     eax
        cmp     dword [r11 + 8 + r9*8], eax
        jne     .eio
if defined K64_RUNTIME
        cmp     byte [r8 + BLK_REQ_STATUS_OFF], BLK_S_OK
else
        cmp     byte [blk_req + BLK_REQ_STATUS_OFF], BLK_S_OK
end if
        jne     .eio
        mov     [blk_last_used], rdx

if defined K64_RUNTIME
        cmp     dword [rsp + 32], BLK_T_OUT
        je      .advance
        cmp     dword [rsp + 32], VIRTIO_BLK_T_FLUSH
        je      .success
end if

        ; copy the bounce page into the caller buffer, DF = 0
        mov     rax, rsi
        mov     rdi, r15
if defined K64_RUNTIME
        lea     rsi, [rsi + VIRTIO_BLK_DMA_BOUNCE]
        mov     ecx, [rax + 24]
else
        mov     rsi, blk_dma
        mov     rcx, rbx
        shl     rcx, 9
end if
        rep movsb
        mov     rsi, rax
if defined K64_RUNTIME
        cmp     dword [rsp + 32], VIRTIO_BLK_T_GET_ID
        je      .success
end if
        inc     qword [blk_test_reads]
if defined K64_RUNTIME
.advance:
end if
        add     r13, rbx
        mov     rax, rbx
        shl     rax, 9
        add     r15, rax
        sub     r14, rbx
        jnz     .chunk

if defined K64_RUNTIME
.success:
end if
        xor     eax, eax
        blk_leave
        ret

if defined K64_RUNTIME
.id_error:
        ; A completed optional request may return an error with no ID.
        mov     ecx, [r11 + 8 + r9 * 8]
        dec     ecx
        cmp     ecx, VIRTIO_BLK_ID_BYTES
        ja      .eio
        mov     [blk_last_used], rdx
        cmp     byte [r8 + BLK_REQ_STATUS_OFF], BLK_S_UNSUPP
        mov     eax, BLK_EIO
        mov     ecx, BLK_ENOTSUP
        cmove   eax, ecx
        blk_leave
        ret
end if

.notready:
        mov     eax, BLK_ENOTREADY
        blk_leave
        ret
.einval:
        mov     eax, BLK_EINVAL
        blk_leave
        ret
.efault:
        mov     eax, BLK_EFAULT
        blk_leave
        ret
.erange:
        mov     eax, BLK_EOVERFLOW
        blk_leave
        ret
.eio:
        ; fail stop: a desynchronised ring must never serve again
        mov     qword [blk_ready], 0
        mov     qword [blk_backend], 0
if defined K64_RUNTIME
        mov     qword [blk_write_backend], 0
end if
        mov     eax, BLK_EIO
        blk_leave
        ret
