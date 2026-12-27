; The namespace rows describe the selected disk. Log page 02h describes
; the whole controller, including all its other namespaces.
macro nvme_decimal row, label, source
        canvas_text 16,row,MUTED,label
        mov     eax,dword [source]
        mov     r14d,row
        call    decimal_at
end macro

macro nvme_byte row, label, field
        canvas_text 16,row,MUTED,label
        movzx   eax,byte [nvme_log+field]
        mov     r14d,row
        call    decimal_at
end macro

macro nvme_counter row, label, field
        local fits, done
        canvas_text 16,row,MUTED,label
        cmp     qword [nvme_log+field+8],0
        je      fits
        canvas_text 232,row,INK,nvme_large
        jmp     done
fits:
        mov     rax,qword [nvme_log+field]
        mov     r14d,row
        call    decimal_at
done:
end macro

draw_nvme_health:
        nvme_decimal 70,nvme_nsid_label,disk+DISK_NVME_NSID
        nvme_decimal 90,nvme_block_label,disk+DISK_NVME_LBA_BYTES
        cmp     byte [nvme_ok],0
        jne     .log
        canvas_text 16,120,MUTED,nvme_unavailable
        ret
.log:
        canvas_text 16,114,INK,nvme_title
        nvme_byte 134,nvme_warning_label,NVME_HEALTH_WARN
        canvas_text 16,154,MUTED,nvme_temp_label
        movzx   eax,word [nvme_log+NVME_HEALTH_KELVIN]
        cmp     eax,273
        jb      .unknown
        cmp     eax,65535
        je      .unknown
        sub     eax,273
        mov     r14d,154
        call    decimal_at
        jmp     .spare
.unknown:
        canvas_text 232,154,INK,unknown
.spare:
        nvme_byte 174,nvme_spare_label,NVME_HEALTH_SPARE
        nvme_byte 194,nvme_used_label,NVME_HEALTH_USED
        nvme_counter 214,nvme_hours_label,NVME_HEALTH_POWER_HOURS
        nvme_counter 234,nvme_unsafe_label,NVME_HEALTH_UNSAFE
        nvme_counter 254,nvme_errors_label,NVME_HEALTH_ERRORS
        ret

nvme_title         db 'NVMe controller health',0
nvme_nsid_label    db 'Namespace ID',0
nvme_block_label   db 'Logical block (bytes)',0
nvme_warning_label db 'Critical warning mask',0
nvme_temp_label    db 'Temperature (C)',0
nvme_spare_label   db 'Available spare (%)',0
nvme_used_label    db 'Life used (%)',0
nvme_hours_label   db 'Power-on hours',0
nvme_unsafe_label  db 'Unsafe shutdowns',0
nvme_errors_label  db 'Media errors',0
nvme_unavailable   db 'NVMe health log unavailable',0
nvme_large         db '> 18446744073709551615',0
