;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; UEFI loader for the 64-bit kernel. It loads KERNEL64.BIN, validates it,
;; builds page tables that keep the loader alive across the CR3 switch,
;; describes the machine in K64BOOTINFO, leaves boot services and hands
;; control to the kernel mapped at VIRT_KERNEL_BASE.
;;
format pe64 efi
entry main

assert EFI_LOADED_IMAGE_PROTOCOL.FilePath = 32
assert EFI_LOADED_IMAGE_PROTOCOL.LoadOptions = 56
assert EFI_LOADED_IMAGE_PROTOCOL.ImageBase = 64
assert EFI_LOADED_IMAGE_PROTOCOL.ImageSize = 72
section '.text' code executable readable

; fasm2 native macro headers: struct.inc, proc64.inc, TCHAR, DN and the
; fstcall wrapper, see kernel/fasm2_compat.inc
include '../fasm2_compat.inc'
include '../const.inc'

; FASM 1.x had to purge the DQ structure type because it shadowed the "dq"
; data directive. fasm2 is case sensitive, so "DQ" and "dq" coexist and the
; UEFI declarations below keep using DQ as their 8 byte field type.
include 'uefi64.inc'
include 'uefi_prints.inc'
include 'bootinfo.inc'
include 'smbios.inc'
include '../video/gop-limits.inc'

; page table entry bits
PAGE_PRESENT = 0x1
PAGE_RW      = 0x2
PAGE_PS      = 0x80

PAGE_SIZE = 0x1000

; Temporary identity map covering the first 4 GiB with 2 MiB pages. Every
; address the loader still touches after reloading CR3 (its own code, the
; current stack, globals, the memory map copy, K64BOOTINFO) must be below it.
; The limit itself belongs to the boot contract, see boot/bootinfo.inc.
IDENTITY_MAP_LIMIT     = K64_IDENTITY_MAP_LIMIT
IDENTITY_MAP_2M_PAGES  = IDENTITY_MAP_LIMIT/PAGE_SIZE/512
IDENTITY_MAP_2M_TABLES = IDENTITY_MAP_2M_PAGES/512

; Kernel image and its stack are mapped with 4 KiB pages taken from a fixed
; pool, so the number of mappable pages is bounded and never wraps a P1 table.
P1_POOL_PAGES = K64_BOOT_IMAGE_MAX/(512*PAGE_SIZE)
MAX_KERNEL_IMAGE_PAGES = P1_POOL_PAGES*512
MAX_KERNEL_FILE_SIZE   = MAX_KERNEL_IMAGE_PAGES*PAGE_SIZE

; kernel supplied stack_size limits
MIN_KERNEL_STACK_SIZE = PAGE_SIZE
MAX_KERNEL_STACK_SIZE = 0x1000000 ; 16 MiB

; memory map buffer sizing
MEMORY_MAP_INITIAL_PAGES = 8
MEMORY_MAP_MAX_PAGES     = 64

; how many times ExitBootServices may be retried with a fresh memory map
EXIT_BOOT_SERVICES_RETRIES = 4

; Bound the walk both by MaxMode and by the size of the local score table.
GOP_MAX_MODES     = 256

; COM1 is the only console that survives ExitBootServices, so the loader
; drives the UART itself once the first exit attempt was made. Every wait is
; bounded: a missing UART must not hang a machine that has no firmware left.
COM1_PORT           = 0x3f8
COM1_SPIN_LIMIT     = 0x100000
POST_EXIT_MAX_CHARS = 256

; The boot services tables stop being trustworthy at the very first
; ExitBootServices call, even when that call reports a stale memory map key
; and could be retried. boot_services_state guards every failure path, see
; boot_fail and boot_fail_status.
BOOT_SERVICES_ALIVE          = 0
BOOT_SERVICES_EXIT_ATTEMPTED = 1

; indices of VIRT_KERNEL_BASE in the paging structures
P4_INDEX_KERNEL = (VIRT_KERNEL_BASE shr 39) and 0x1FF
P3_INDEX_KERNEL = (VIRT_KERNEL_BASE shr 30) and 0x1FF
P2_INDEX_KERNEL = (VIRT_KERNEL_BASE shr 21) and 0x1FF

if (P4_INDEX_KERNEL <> 511) | (P3_INDEX_KERNEL <> 510) | (P2_INDEX_KERNEL <> 0)
        display "VIRT_KERNEL_BASE must map to PML4[511]/PDPT[510]/PD[0]", 13, 10
        err
end if

; the header layout is part of the boot contract, keep it in sync
if sizeof.KERNEL64_HEADER <> 40
        display "KERNEL64_HEADER must be 40 bytes", 13, 10
        err
end if

if sizeof.EFI_MEMORY_DESCRIPTOR <> K64_MEMORY_DESCRIPTOR_SIZE
        display "EFI_MEMORY_DESCRIPTOR size differs from the boot contract", 13, 10
        err
end if

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; stop the machine for good

halt_forever:
        cli
@@:
        hlt
        jmp     @b

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; configure COM1 for 115200 8N1
; the loader writes the UART registers itself because no firmware call is
; guaranteed to work once ExitBootServices was attempted
; destroys nothing that matters
proc com1_init uses rax rdx
        mov     dx, COM1_PORT + 1
        xor     al, al
        out     dx, al          ; no interrupts
        mov     dx, COM1_PORT + 3
        mov     al, 0x80
        out     dx, al          ; DLAB on
        mov     dx, COM1_PORT
        mov     al, 0x01
        out     dx, al          ; divisor 1, 115200 baud
        mov     dx, COM1_PORT + 1
        xor     al, al
        out     dx, al
        mov     dx, COM1_PORT + 3
        mov     al, 0x03
        out     dx, al          ; 8 bits, no parity, one stop bit
        mov     dx, COM1_PORT + 2
        mov     al, 0xC7
        out     dx, al          ; FIFO on, cleared
        mov     dx, COM1_PORT + 4
        mov     al, 0x03
        out     dx, al          ; DTR, RTS, OUT2
        ret
endp

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; write one byte to COM1
; in
; cl = byte
; the transmit register wait is bounded, a dead UART cannot hang the loader
proc com1_putc uses rbx
        mov     bl, cl
        mov     ecx, COM1_SPIN_LIMIT
.wait:
        mov     dx, COM1_PORT + 5
        in      al, dx
        test    al, 0x20        ; transmit holding register empty
        jnz     .ready
        dec     ecx
        jnz     .wait
        ret                     ; give up instead of spinning forever
.ready:
        mov     dx, COM1_PORT
        mov     al, bl
        out     dx, al
        ret
endp

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; write a zero terminated ASCII string to COM1
; in
; rcx = string
; the character count is bounded, a missing terminator cannot hang the loader
proc com1_puts uses rbx r12
        mov     rbx, rcx
        mov     r12, POST_EXIT_MAX_CHARS
.loop:
        test    r12, r12
        jz      .done
        movzx   eax, byte [rbx]
        test    eax, eax
        jz      .done
        mov     rcx, rax
        fstcall com1_putc, rcx
        inc     rbx
        dec     r12
        jmp     .loop
.done:
        ret
endp

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; write a zero terminated CHAR16 string to COM1
; in
; rcx = string
; the loader messages are ASCII, so dropping the high byte is lossless and
; also bounds the output to POST_EXIT_MAX_CHARS characters
proc com1_puts_tchar uses rbx r12
        mov     rbx, rcx
        mov     r12, POST_EXIT_MAX_CHARS
.loop:
        test    r12, r12
        jz      .done
        movzx   eax, word [rbx]
        test    eax, eax
        jz      .done
        mov     rcx, rax
        fstcall com1_putc, rcx
        add     rbx, 2
        dec     r12
        jmp     .loop
.done:
        ret
endp

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; write a 64-bit value as 0x prefixed hex to COM1
; in
; rcx = value
proc com1_puthex uses rbx r12
        mov     rbx, rcx
        mov     rcx, '0'
        fstcall com1_putc, rcx
        mov     rcx, 'x'
        fstcall com1_putc, rcx
        mov     r12, 60
.loop:
        mov     ecx, r12d
        mov     rax, rbx
        shr     rax, cl
        and     eax, 0xF
        cmp     eax, 10
        jb      .digit
        add     eax, 'A' - 10
        jmp     .emit
.digit:
        add     eax, '0'
.emit:
        mov     rcx, rax
        fstcall com1_putc, rcx
        sub     r12, 4
        jns     .loop
        ret
endp

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; report a fatal loader error over COM1 and halt
; this is the post ExitBootServices attempt entry point: no boot service and
; no UEFI console may be used any more, only port I/O
; in
; rcx = zero terminated CHAR16 message
; never returns
proc post_exit_fail
        xor     edx, edx
        fstcall post_exit_fail_status, rcx, rdx
        jmp     halt_forever
endp

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; report a fatal loader error and an EFI status over COM1 and halt
; in
; rcx = zero terminated CHAR16 message
; rdx = EFI_STATUS, zero when the failure has no status of its own
; never returns
proc post_exit_fail_status uses rbx r12
        mov     rbx, rcx
        mov     r12, rdx
        fstcall com1_init
        lea     rcx, [msg_post_exit_prefix]
        fstcall com1_puts_tchar, rcx
        mov     rcx, rbx
        fstcall com1_puts_tchar, rcx
        lea     rcx, [msg_status]
        fstcall com1_puts_tchar, rcx
        mov     rcx, r12
        fstcall com1_puthex, rcx
        lea     rcx, [msg_newline]
        fstcall com1_puts_tchar, rcx
        jmp     halt_forever
endp

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; print a fatal loader error and halt
; in
; rcx = zero terminated message
; destroys nothing that matters, never returns
; once ExitBootServices was called the console is not used any more, the
; guard below turns this into the COM1 only path
proc boot_fail uses rbx
        mov     rax, [boot_services_state]
        test    rax, rax
        jnz     .boot_services_gone
        mov     rbx, rcx
        fstcall efi_puts, msg_error_prefix
        fstcall efi_puts, rbx
        fstcall efi_puts, msg_newline
        jmp     halt_forever
.boot_services_gone:
        fstcall post_exit_fail, rcx
        jmp     halt_forever
endp

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; print a fatal loader error with an EFI status and halt
; in
; rcx = zero terminated message
; rdx = EFI_STATUS
; never returns
; same guard as boot_fail: no UEFI console after the first exit attempt
proc boot_fail_status uses rbx r12
        mov     rax, [boot_services_state]
        test    rax, rax
        jnz     .boot_services_gone
        mov     rbx, rcx
        mov     r12, rdx
        fstcall efi_puts, msg_error_prefix
        fstcall efi_puts, rbx
        fstcall efi_puts, msg_status
        fstcall efi_print_hex_fixed, r12
        fstcall efi_puts, msg_newline
        jmp     halt_forever
.boot_services_gone:
        fstcall post_exit_fail_status, rcx, rdx
        jmp     halt_forever
endp

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; close the file opened by load_file or get_file_size, if any
; in
; file_handle
; out
; file_handle = 0
proc close_file uses r10
        cmp     [file_handle], 0
        jz      .done
        mov     r10, [file_handle]
        ; fasm2 needs the size of an indirect callee spelled out
        fstcall qword [r10 + EFI_FILE_PROTOCOL.Close], r10
        mov     [file_handle], 0
.done:
        ret
endp

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; free the EFI_FILE_INFO buffer allocated by get_file_size, if any
; in
; info_ptr
; out
; info_ptr = 0
proc free_info_buffer uses r10
        cmp     [info_ptr], 0
        jz      .done
        mov     r10, [efi_table]
        mov     r10, qword [r10 + EFI_SYSTEM_TABLE.BootServices]
        fstcall qword [r10 + EFI_BOOT_SERVICES.FreePool], [info_ptr]
        mov     [info_ptr], 0
.done:
        ret
endp

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; read a file into a buffer, closing it in any case
; in
; rcx = EFI_FILE_PROTOCOL of the root directory
; rdx = file path (CHAR16, zero terminated)
; r8  = destination buffer
; r9  = number of bytes that must be read
; out
; lf_read_size = number of bytes actually read
; a short read is a fatal error, the caller never sees one
proc load_file uses r12 r13 r14
        mov     [lf_root], rcx
        mov     [lf_name], rdx
        mov     [lf_buffer], r8
        mov     [lf_expected], r9

        mov     [file_handle], 0
        mov     r10, rcx
        mov     r11, rdx
        fstcall qword [r10 + EFI_FILE_PROTOCOL.Open], r10, file_handle, r11, EFI_FILE_MODE_READ, 0
        test    rax, rax
        jz      .opened
        fstcall boot_fail_status, msg_error_open_file, rax
.opened:
if ~ defined K64_SMOKE_TEST
        ; Only a split RAM disk continues into further buffers.
        xor     r14d, r14d
        lea     r13, [ramdisk_tail]
        cmp     qword [r13], 0
        je      .read_extent
        mov     rax, [lf_name]
        mov     rdx, [selected_ramdisk_path]
        cmp     rax, rdx
        jne     .read_extent
        mov     r14, [ramdisk_size]
        sub     r14, K64_RAMDISK_SPLIT_BYTES
end if
.read_extent:
        mov     rax, [lf_expected]
        mov     [lf_read_size], rax
        mov     r10, [file_handle]
        lea     rdx, [lf_read_size]
        mov     r8, [lf_buffer]
        fstcall qword [r10 + EFI_FILE_PROTOCOL.Read], r10, rdx, r8
        mov     r12, rax
if ~ defined K64_SMOKE_TEST
        ; Keep the file open and validate each read, including the
        ; exact (possibly shorter) byte count in the last extent.
        test    r12, r12
        jnz     .close
        test    r14, r14
        jz      .close
        mov     rax, [lf_read_size]
        cmp     rax, [lf_expected]
        jne     .close
        mov     rax, [r13]
        mov     [lf_buffer], rax
        add     r13, 8
        mov     eax, K64_RAMDISK_CHUNK_BYTES
        cmp     qword [ramdisk_size], K64_RAMDISK_SMALL_LIMIT
        jbe     .chunk_read_size
        mov     eax, K64_RAMDISK_LARGE_CHUNK
        cmp     qword [ramdisk_size], K64_RAMDISK_LARGE_LIMIT
        jbe     .chunk_read_size
        mov     eax, K64_RAMDISK_EXTENDED_CHUNK
.chunk_read_size:
        cmp     r14, rax
        cmovb   rax, r14
        mov     [lf_expected], rax
        sub     r14, rax
        jmp     .read_extent
.close:
end if
        fstcall close_file
        test    r12, r12
        jz      .read_ok
        fstcall boot_fail_status, msg_error_read_file, r12
.read_ok:
        mov     rax, [lf_read_size]
        cmp     rax, [lf_expected]
        jz      .done
        fstcall boot_fail_status, msg_error_short_read, rax
.done:
        ret
endp

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; get the size of a file
; in
; rcx = EFI_FILE_PROTOCOL of the root directory
; rdx = file path
; out
; rax = file size in bytes, any error is fatal
proc get_file_size uses r12 r13 r14
        mov     r14, r8                 ; nonzero permits EFI_NOT_FOUND
        mov     [file_handle], 0
        mov     [info_ptr], 0
        mov     [info_size], 0

        mov     r10, rcx
        mov     r11, rdx
        fstcall qword [r10 + EFI_FILE_PROTOCOL.Open], r10, file_handle, r11, EFI_FILE_MODE_READ, 0
        test    rax, rax
        jz      .opened
        test    r14, r14
        jz      .open_failed
        mov     r12, EFI_NOT_FOUND
        cmp     rax, r12
        jne     .open_failed
        mov     rax, -1
        ret
.open_failed:
        fstcall boot_fail_status, msg_error_open_file, rax
.opened:
        ; a null buffer makes GetInfo report the required size
        mov     r10, [file_handle]
        fstcall qword [r10 + EFI_FILE_PROTOCOL.GetInfo], r10, fid_guid, info_size, 0
        mov     r12, rax
        mov     r13, EFI_BUFFER_TOO_SMALL
        cmp     rax, r13
        jz      .got_size
        fstcall close_file
        fstcall boot_fail_status, msg_error_get_file_size, r12
.got_size:
        ; a short EFI_FILE_INFO is fine, the fixed part plus a name is enough
        mov     rax, [info_size]
        mov     r13, EFI_FILE_INFO.FileName + 2
        cmp     rax, r13
        jb      .small_info
        ; EFI_FILE_INFO is variable sized, allocate exactly what GetInfo wants
        mov     r10, [efi_table]
        mov     r10, qword [r10 + EFI_SYSTEM_TABLE.BootServices]
        fstcall qword [r10 + EFI_BOOT_SERVICES.AllocatePool], EFI_LOADER_DATA, [info_size], info_ptr
        mov     r12, rax
        test    rax, rax
        jz      .allocated
        fstcall close_file
        fstcall boot_fail_status, msg_error_allocate_pool, r12
.allocated:
        mov     r10, [file_handle]
        fstcall qword [r10 + EFI_FILE_PROTOCOL.GetInfo], r10, fid_guid, info_size, [info_ptr]
        mov     r12, rax
        test    rax, rax
        jz      .info_ok
        fstcall free_info_buffer
        fstcall close_file
        fstcall boot_fail_status, msg_error_get_file_size, r12
.info_ok:
        mov     rax, [info_ptr]
        mov     r12, qword [rax + EFI_FILE_INFO.FileSize]
        fstcall free_info_buffer
        fstcall close_file
        mov     rax, r12
        ret
.small_info:
        fstcall close_file
        fstcall boot_fail, msg_error_file_info_size
endp

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; allocate pages for the memory map buffer
; in
; memory_map_pages
; out
; memory_map_addr, rax = EFI_STATUS
; the address is zeroed before the call, so a failed allocation can never
; leave a stale pointer behind
proc alloc_memory_map uses r10
        mov     [memory_map_addr], 0
        mov     r10, [efi_table]
        mov     r10, qword [r10 + EFI_SYSTEM_TABLE.BootServices]
        ; EfiLoaderData is the only legal type for pages owned by an image
        fstcall qword [r10 + EFI_BOOT_SERVICES.AllocatePages], EFI_ALLOCATE_ANY_PAGES, \
                EFI_LOADER_DATA, [memory_map_pages], memory_map_addr
        test    rax, rax
        jnz     .done
        ; a successful allocation never hands out page zero, but a zero here
        ; would be a silent dangling pointer in BootInfo
        cmp     [memory_map_addr], 0
        jnz     .done
        mov     rax, EFI_OUT_OF_RESOURCES
.done:
        ret
endp

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; release the memory map buffer, if any
; out
; rax = EFI_STATUS
; the address and the page count are only cleared when FreePages reported
; success, so a failed release neither loses the pointer nor frees twice
proc free_memory_map uses r10 r11
        cmp     [memory_map_addr], 0
        jz      .nothing
        mov     r10, [efi_table]
        mov     r10, qword [r10 + EFI_SYSTEM_TABLE.BootServices]
        mov     r11, [memory_map_addr]
        ; the page count belongs to the buffer that is still mapped
        fstcall qword [r10 + EFI_BOOT_SERVICES.FreePages], r11, [memory_map_pages]
        test    rax, rax
        jnz     .done
        mov     [memory_map_addr], 0
        mov     [memory_map_pages], 0
.done:
        ret
.nothing:
        xor     eax, eax
        ret
endp

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; double the memory map buffer after a BUFFER_TOO_SMALL answer
; out
; rax = 1 on success, 0 on failure with memory_map_error_msg and
; memory_map_error_status describing it
; the live buffer is released with the page count it was allocated with, and
; the bigger page count is published only after that release succeeded
proc grow_memory_map uses rbx r12
        mov     r12, [memory_map_pages] ; page count of the live buffer
        mov     rax, r12
        shl     rax, 1
        mov     rbx, MEMORY_MAP_MAX_PAGES
        cmp     rax, rbx
        jbe     .fits
        mov     rcx, msg_error_memory_map_too_big
        xor     edx, edx
        jmp     .fail
.fits:
        mov     rbx, rax ; page count the buffer is going to have
        fstcall free_memory_map
        test    rax, rax
        jnz     .free_failed
        ; the old buffer is gone for good, the release above used the old
        ; count from memory_map_pages: only now the new size may take over
        mov     [memory_map_pages], rbx
        fstcall alloc_memory_map
        test    rax, rax
        jnz     .alloc_failed
        mov     eax, 1
        ret
.free_failed:
        ; memory_map_addr and memory_map_pages still describe the live buffer
        mov     rcx, msg_error_free_pages
        mov     rdx, rax
        jmp     .fail
.alloc_failed:
        mov     rcx, msg_error_allocate_pages
        mov     rdx, rax
.fail:
        mov     [memory_map_error_msg], rcx
        mov     [memory_map_error_status], rdx
        xor     eax, eax
        ret
endp

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; fetch the UEFI memory map into a buffer that is kept for the kernel
; out
; memory_map_* are filled, rax = 1 on success, 0 on failure with
; memory_map_error_msg and memory_map_error_status describing it
; nothing here prints: the caller decides whether the UEFI console or the
; COM1 only path is still allowed
proc get_memory_map uses rbx r12
        mov     [memory_map_error_msg], 0
        mov     [memory_map_error_status], 0
        ; a fresh map replaces the previous one, if any
        fstcall free_memory_map
        test    rax, rax
        jnz     .free_failed
        mov     [memory_map_pages], MEMORY_MAP_INITIAL_PAGES
        fstcall alloc_memory_map
        test    rax, rax
        jnz     .alloc_failed
.retry:
        mov     rax, [memory_map_pages]
        shl     rax, 12
        mov     [memory_map_size], rax
        mov     [memory_map_desc_size], 0
        mov     [memory_map_desc_version], 0
        mov     [memory_map_key], 0
        mov     r10, [efi_table]
        mov     r10, qword [r10 + EFI_SYSTEM_TABLE.BootServices]
        fstcall qword [r10 + EFI_BOOT_SERVICES.GetMemoryMap], memory_map_size, \
                [memory_map_addr], memory_map_key, memory_map_desc_size, memory_map_desc_version
        test    rax, rax
        jz      .got_map
        mov     rbx, EFI_BUFFER_TOO_SMALL
        cmp     rax, rbx
        jnz     .call_failed
        ; the buffer is too small: grow it, then start over
        fstcall grow_memory_map
        test    rax, rax
        jz      .failed
        jmp     .retry
.got_map:
        mov     rbx, [memory_map_desc_size]
        test    rbx, rbx
        jz      .bad_desc_size
        mov     rax, sizeof.EFI_MEMORY_DESCRIPTOR
        cmp     rbx, rax
        jb      .bad_desc_size
        mov     rax, [memory_map_size]
        xor     rdx, rdx
        div     rbx
        test    rax, rax
        jz      .bad_desc_size
        mov     [memory_map_desc_count], rax
        mov     eax, 1
        ret
.call_failed:
        mov     rcx, msg_error_get_memory_map
        mov     rdx, rax
        jmp     .fail
.free_failed:
        ; the live buffer was not released and is still described correctly
        mov     rcx, msg_error_free_pages
        mov     rdx, rax
        jmp     .fail
.alloc_failed:
        mov     rcx, msg_error_allocate_pages
        mov     rdx, rax
        jmp     .fail
.bad_desc_size:
        mov     rcx, msg_error_memory_map_desc_size
        xor     edx, edx
.fail:
        mov     [memory_map_error_msg], rcx
        mov     [memory_map_error_status], rdx
.failed:
        xor     eax, eax
        ret
endp

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; the memory map copy must stay inside the temporary identity map and inside
; the pages that were allocated for it, otherwise the kernel could not read it
; out
; rax = 1 when the range is sane, 0 otherwise
proc check_memory_map_range uses r10
        mov     rax, [memory_map_addr]
        test    rax, rax
        jz      .bad
        mov     r10, IDENTITY_MAP_LIMIT
        cmp     rax, r10
        jae     .bad
        add     rax, [memory_map_size]
        jc      .bad
        cmp     rax, r10
        ja      .bad
        ; and it must not reach beyond the pages that back it
        mov     rax, [memory_map_pages]
        shl     rax, 12
        cmp     [memory_map_size], rax
        ja      .bad
        mov     eax, 1
        ret
.bad:
        xor     eax, eax
        ret
endp

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; publish the current memory map to the kernel
; every field the kernel reads is refreshed together with the pointer, so the
; handover can never advertise a released or stale map
proc store_bootinfo_memmap
        mov     rax, [memory_map_addr]
        mov     qword [bootinfo + K64BOOTINFO.memmap_addr], rax
        mov     rax, [memory_map_size]
        mov     qword [bootinfo + K64BOOTINFO.memmap_size], rax
        mov     rax, [memory_map_desc_size]
        mov     dword [bootinfo + K64BOOTINFO.memmap_desc_size], eax
        mov     rax, [memory_map_desc_version]
        mov     dword [bootinfo + K64BOOTINFO.memmap_desc_version], eax
        mov     rax, [memory_map_desc_count]
        mov     qword [bootinfo + K64BOOTINFO.memmap_desc_count], rax
        ret
endp

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; stage the GOP framebuffer description for the kernel
; out
; gop_valid = 1 with gop_fb_* filled, or 0 with everything left zero
; graphics is optional: every failure leaves the staging area zero and the
; FRAMEBUFFER flag clear, nothing here ever panics. The GOP Mode and Info
; structures are EfiBootServicesData, so this must run before
; ExitBootServices; the values are copied into BootInfo afterwards.
proc gop_handover uses rbx r12 r13 r14 r15
        mov     [gop_valid], 0
        mov     [gop_interface], 0

        ; the only GOP instance the firmware offers, through the same boot
        ; services pointer path every other firmware call uses
        mov     [gop_query_info], 0
        mov     [gop_query_size], 0
        mov     r10, [efi_table]
        mov     r10, qword [r10 + EFI_SYSTEM_TABLE.BootServices]
        fstcall qword [r10 + EFI_BOOT_SERVICES.LocateProtocol], gop_guid, 0, gop_interface
        test    rax, rax
        jz      .located
        fstcall efi_puts, msg_gop_absent
        fstcall efi_puts, msg_newline
        ret
.located:
        mov     r10, [gop_interface]
        test    r10, r10
        jz      .no_framebuffer
        mov     r11, qword [r10 + EFI_GRAPHICS_OUTPUT_PROTOCOL.Mode]
        test    r11, r11
        jz      .no_framebuffer
if ~ defined K64_SMOKE_TEST
        fstcall gop_read_preferred
        mov     r10, [gop_interface]
        mov     r11, qword [r10 + EFI_GRAPHICS_OUTPUT_PROTOCOL.Mode]
        test    r11, r11
        jz      .no_framebuffer
        cmp     dword [gop_preferred_width], 0
        jne     .enumerate
if defined K64_GOP_4K
        ; No usable EDID on this output. Keep the usual fallback ranking
        ; for every candidate except the explicitly requested UHD mode.
        mov     byte [gop_try_uhd],1
end if
        cmp     qword [r11 + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.SizeOfInfo], sizeof.EFI_GRAPHICS_OUTPUT_MODE_INFORMATION
        jb      .enumerate
        mov     rcx, qword [r11 + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.Info]
        test    rcx, rcx
        jz      .enumerate
        mov     r13, rcx
        call    gop_mode_score
        test    eax, eax
        jz      .no_preference
        mov     eax, dword [r13 + EFI_GRAPHICS_OUTPUT_MODE_INFORMATION.HorizontalResolution]
        cmp     eax, GOP_DESKTOP_WIDTH
        jb      .no_preference
        mov     edx, dword [r13 + EFI_GRAPHICS_OUTPUT_MODE_INFORMATION.VerticalResolution]
        cmp     edx, GOP_DESKTOP_HEIGHT
        jb      .no_preference
        mov     [gop_preferred_width], eax
        mov     [gop_preferred_height], edx
.no_preference:
        mov     r10, [gop_interface]
        mov     r11, qword [r10 + EFI_GRAPHICS_OUTPUT_PROTOCOL.Mode]
.enumerate:
end if
        xor     r12d, r12d
        mov     ebx, GOP_MAX_MODES
        mov     eax, dword [r11 + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.MaxMode]
        cmp     ebx, eax
        cmova   ebx, eax
.scan:
        cmp     r12d, ebx
        jae     .pick_mode
        xor     r13d, r13d
        mov     [gop_query_info], 0
        mov     r10, [gop_interface]
        fstcall qword [r10 + EFI_GRAPHICS_OUTPUT_PROTOCOL.QueryMode], \
                r10, r12, gop_query_size, gop_query_info
        test    rax, rax
        jnz     .record
        mov     rcx, [gop_query_info]
        test    rcx, rcx
        jz      .record
        cmp     [gop_query_size], sizeof.EFI_GRAPHICS_OUTPUT_MODE_INFORMATION
        jb      .free_info
        call    gop_mode_score
        mov     r13d, eax
.free_info:
        mov     r10, [efi_table]
        mov     r10, qword [r10 + EFI_SYSTEM_TABLE.BootServices]
        fstcall qword [r10 + EFI_BOOT_SERVICES.FreePool], [gop_query_info]
.record:
        lea     r10, [gop_scores]
        mov     dword [r10 + r12*4], r13d
        inc     r12d
        jmp     .scan

.pick_mode:
        mov     [gop_match], 0
        xor     r14d, r14d
        xor     r15d, r15d
        lea     r10, [gop_scores]
.best:
        cmp     r14d, ebx
        jae     .best_done
        mov     eax, dword [r10 + r14*4]
        cmp     eax, r15d
        cmova   r12d, r14d
        cmova   r15d, eax
        inc     r14d
        jmp     .best
.best_done:
        test    r15d, r15d
        jz      .candidate
        mov     [gop_match], 1
.candidate:
        cmp     [gop_match], 0
        je      .mode_ready
        mov     r10, [gop_interface]
        mov     r11, qword [r10 + EFI_GRAPHICS_OUTPUT_PROTOCOL.Mode]
        test    r11, r11
        jz      .no_framebuffer
        mov     eax, dword [r11 + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.Mode]
        cmp     eax, r12d
        je      .mode_ready
        fstcall qword [r10 + EFI_GRAPHICS_OUTPUT_PROTOCOL.SetMode], r10, r12
        test    rax, rax
        jz      .mode_ready
        fstcall efi_puts, msg_gop_setmode_failed
        fstcall efi_puts, msg_newline
.reject_mode:
        lea     r10, [gop_scores]
        mov     dword [r10 + r12*4], 0
        jmp     .pick_mode
.mode_ready:

        ; Revalidate the live mode, including the physical aperture reported
        ; only after SetMode. A bad winner must not hide other usable modes.
        mov     r10, [gop_interface]
        mov     r11, qword [r10 + EFI_GRAPHICS_OUTPUT_PROTOCOL.Mode]
        test    r11, r11
        jz      .no_framebuffer
        mov     r13, qword [r11 + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.Info]
        test    r13, r13
        jz      .unusable_mode
        cmp     qword [r11 + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.SizeOfInfo], sizeof.EFI_GRAPHICS_OUTPUT_MODE_INFORMATION
        jb      .unusable_mode
        mov     ecx, dword [r13 + EFI_GRAPHICS_OUTPUT_MODE_INFORMATION.PixelFormat]
        cmp     ecx, EFI_GRAPHICS_PIXEL_FORMAT.PixelBltOnly
        je      .unusable_mode
if ~ defined K64_SMOKE_TEST
        mov     rcx, r13
        call    gop_mode_score
        test    eax, eax
        jz      .unusable_mode
        mov     r10, [gop_interface]
        mov     r11, qword [r10 + EFI_GRAPHICS_OUTPUT_PROTOCOL.Mode]
        cmp     qword [r11 + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.FrameBufferSize], rdx
        jb      .unusable_mode
        mov     rax, qword [r11 + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.FrameBufferBase]
        mov     ecx, eax
        and     ecx, PAGE_SIZE-1
        add     rcx, rdx
        cmp     rcx, GOP_MAX_SURFACE_BYTES
        ja      .unusable_mode
        add     rdx, rax
        jc      .unusable_mode
        mov     rcx, 1 shl 52
        cmp     rdx, rcx
        ja      .unusable_mode
end if
        mov     rax, qword [r11 + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.FrameBufferBase]
        mov     rdx, qword [r11 + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.FrameBufferSize]
        test    rax, rax
        jz      .unusable_mode
        test    rdx, rdx
        jz      .unusable_mode
        mov     rcx, rax
        add     rcx, rdx
        jc      .unusable_mode
if defined K64_SMOKE_TEST
        mov     r8, IDENTITY_MAP_LIMIT
        cmp     rcx, r8
        ja      .unusable_mode
end if
        mov     [gop_fb_addr], rax
        mov     [gop_fb_size], rdx
        mov     eax, dword [r13 + EFI_GRAPHICS_OUTPUT_MODE_INFORMATION.HorizontalResolution]
        mov     [gop_width], eax
        mov     eax, dword [r13 + EFI_GRAPHICS_OUTPUT_MODE_INFORMATION.VerticalResolution]
        mov     [gop_height], eax
        mov     rcx,r13
        call    gop_pixel_format
        cmp     eax,1
        ja      .unusable_mode
        mov     [gop_format], eax
        mov     eax, dword [r13 + EFI_GRAPHICS_OUTPUT_MODE_INFORMATION.PixelsPerScanLine]
        mov     [gop_ppl], eax
        mov     [gop_valid], 1
.mode_ready_diag:
        fstcall efi_puts, msg_gop_mode
        mov     r10, [gop_interface]
        mov     r11, qword [r10 + EFI_GRAPHICS_OUTPUT_PROTOCOL.Mode]
        mov     eax, dword [r11 + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.Mode]
        fstcall efi_print_hex_no_lz, rax
        fstcall efi_puts, msg_gop_res
        mov     eax, [gop_width]
        fstcall efi_print_hex_no_lz, rax
        fstcall efi_puts, msg_gop_x
        mov     eax, [gop_height]
        fstcall efi_print_hex_no_lz, rax
        fstcall efi_puts, msg_gop_format
        mov     eax, [gop_format]
        fstcall efi_print_hex_no_lz, rax
        fstcall efi_puts, msg_gop_fb
        fstcall efi_print_hex_fixed, [gop_fb_addr]
        fstcall efi_puts, msg_newline
        ret
.unusable_mode:
        cmp     [gop_match], 0
        jne     .reject_mode
.no_framebuffer:
        mov     [gop_valid], 0
        fstcall efi_puts, msg_gop_no_fb
        fstcall efi_puts, msg_newline
        ret
endp


; RCX: validated-size GOP mode information. Return zero for an unusable
; mode, otherwise EAX is its preference and RDX is the visible byte span.
; Normalize only exact four-byte RGBX/BGRX layouts. The kernel writes
; 32-bit pixels, so a 24-bit packed mask cannot use this fast path.
proc gop_pixel_format
        mov     eax,[rcx+EFI_GRAPHICS_OUTPUT_MODE_INFORMATION.PixelFormat]
        cmp     eax,EFI_GRAPHICS_PIXEL_FORMAT.PixelBitMask
        jne     .done
        lea     rdx,[rcx+EFI_GRAPHICS_OUTPUT_MODE_INFORMATION.PixelInformation]
        cmp     dword [rdx+EFI_PIXEL_BITMASK.ReservedMask],0xff000000
        jne     .done
        cmp     dword [rdx+EFI_PIXEL_BITMASK.GreenMask],0xff00
        jne     .done
        cmp     dword [rdx+EFI_PIXEL_BITMASK.RedMask],0xff
        jne     .blue
        cmp     dword [rdx+EFI_PIXEL_BITMASK.BlueMask],0xff0000
        jne     .done
        xor     eax,eax
        ret
.blue:
        cmp     dword [rdx+EFI_PIXEL_BITMASK.RedMask],0xff0000
        jne     .done
        cmp     dword [rdx+EFI_PIXEL_BITMASK.BlueMask],0xff
        jne     .done
        mov     eax,1
.done:
        ret
endp

proc gop_mode_score
        call    gop_pixel_format
        cmp     eax,1
        ja      .reject
        mov     eax, dword [rcx + EFI_GRAPHICS_OUTPUT_MODE_INFORMATION.HorizontalResolution]
        mov     edx, dword [rcx + EFI_GRAPHICS_OUTPUT_MODE_INFORMATION.VerticalResolution]
if defined K64_SMOKE_TEST
        cmp     eax, 1024
        jne     .reject
        cmp     edx, 768
        jne     .reject
        mov     eax, 1
        ret
else
        cmp     eax, GOP_MIN_WIDTH
        jb      .reject
        cmp     edx, GOP_MIN_HEIGHT
        jb      .reject
        mov     r8d, dword [rcx + EFI_GRAPHICS_OUTPUT_MODE_INFORMATION.PixelsPerScanLine]
        cmp     r8d, eax
        jb      .reject
        ; Two uint32 values fit in the 64-bit product. Check the pixel
        ; count before converting it to bytes.
        imul    r8, rdx
        cmp     r8, GOP_MAX_SURFACE_BYTES / 4
        ja      .reject
        shl     r8, 2
        ; Prefer the display's exact mode, then the largest mode that
        ; fits its native dimensions. If only larger modes are offered,
        ; try the smallest one first. Without a preference, favor integer
        ; scaling of the standard desktop and then the largest usable area.
if defined K64_GOP_4K
        cmp     byte [gop_try_uhd],1
        jne     .normal
        cmp     eax,3840
        jne     .normal
        cmp     edx,2160
        jne     .normal
        mov     eax,1 shl 27
        jmp     .ready
.normal:
end if
        mov     r9d, eax
        imul    eax, edx
        cmp     dword [gop_preferred_width], 0
        je      .integer_scale
        cmp     r9d, [gop_preferred_width]
        ja      .larger
        cmp     edx, [gop_preferred_height]
        ja      .larger
        add     eax, 1 shl 25
        cmp     r9d, [gop_preferred_width]
        jne     .ready
        cmp     edx, [gop_preferred_height]
        jne     .ready
        add     eax, 1 shl 25
        jmp     .ready
.larger:
        neg     eax
        add     eax, (GOP_MAX_SURFACE_BYTES / 4) + 1
        jmp     .ready
.integer_scale:
        test    r9d, GOP_DESKTOP_WIDTH-1
        jnz     .ready
        imul    r9d, GOP_DESKTOP_HEIGHT
        imul    edx, GOP_DESKTOP_WIDTH
        cmp     r9d, edx
        jne     .ready
        add     eax, 1 shl 25
.ready:
        mov     rdx, r8
        ret
end if
.reject:
        xor     eax, eax
        ret
endp

if ~ defined K64_SMOKE_TEST
; Read active or discovered EDID on the handle that owns the selected GOP.
; Reading another output's EDID could select a mode this display cannot show.
proc gop_read_preferred uses rbx r12 r13
        mov     dword [gop_preferred_width], 0
        mov     dword [gop_preferred_height], 0
        mov     r10, [efi_table]
        mov     r10, qword [r10 + EFI_SYSTEM_TABLE.BootServices]
        fstcall qword [r10 + EFI_BOOT_SERVICES.LocateHandleBuffer], \
                2, gop_guid, 0, gop_handle_count, gop_handles  ; ByProtocol
        test    rax, rax
        jnz     .done
        mov     rbx, [gop_handles]
        test    rbx, rbx
        jz      .done
        mov     r12d, GOP_MAX_MODES
        cmp     r12, [gop_handle_count]
        cmova   r12, [gop_handle_count]
        mov     r13, rbx
.next:
        test    r12, r12
        jz      .free
        mov     r10, [efi_table]
        mov     r10, qword [r10 + EFI_SYSTEM_TABLE.BootServices]
        fstcall qword [r10 + EFI_BOOT_SERVICES.HandleProtocol], \
                [r13], gop_guid, gop_probe_interface
        test    rax, rax
        jnz     .advance
        mov     rax, [gop_probe_interface]
        cmp     rax, [gop_interface]
        je      .matched
.advance:
        add     r13, 8
        dec     r12
        jmp     .next
.matched:
        lea     r12, [gop_edid_guid]
.probe_edid:
        mov     r10, [efi_table]
        mov     r10, qword [r10 + EFI_SYSTEM_TABLE.BootServices]
        fstcall qword [r10 + EFI_BOOT_SERVICES.HandleProtocol], \
                [r13], r12, gop_edid_interface
        test    rax, rax
        jnz     .retry_edid
        mov     r10, [gop_edid_interface]
        test    r10, r10
        jz      .retry_edid
        mov     edx,[r10]               ; SizeOfEdid
        cmp     edx,128
        jb      .retry_edid
        mov     rcx, qword [r10 + 8]    ; Edid
        call    gop_parse_edid
        cmp     dword [gop_preferred_width], 0
        jne     .free
.retry_edid:
        lea     rax, [gop_edid_discovered_guid]
        cmp     r12, rax
        je      .free
        mov     r12, rax
        jmp     .probe_edid
.free:
        mov     r10, [efi_table]
        mov     r10, qword [r10 + EFI_SYSTEM_TABLE.BootServices]
        fstcall qword [r10 + EFI_BOOT_SERVICES.FreePool], rbx
.done:
        ret
endp

; RCX = EDID buffer, EDX = actual byte count supplied by the firmware.
; Explicit CTA preferences precede the legacy base DTD, preferred
; DisplayID, ordinary CTA and unmarked DisplayID fallback order.
; Only the dimensions are used to rank actual firmware GOP modes.
proc gop_parse_edid
        test    rcx,rcx
        jz      .done
        shr     edx,7
        jz      .done
        dec     edx
        movzx   r8d,byte [rcx+126]
        cmp     r8d,edx
        cmova   r8d,edx
        mov     rax,0x00ffffffffffff00
        cmp     [rcx],rax
        jne     .done
        call    gop_edid_checksum
        jnz     .done
        call    gop_video_preference
        jnc     .set
        lea     r9,[rcx+54]
        call    gop_edid_timing
        jnc     .set
        ; A CTA video block can precede an explicit DisplayID preference.
        ; Keep the first unmarked candidate only as a last resort.
        push    rcx
        push    r8
.displayid:
        test    r8d,r8d
        jz      .cta
        dec     r8d
        add     rcx,128
        cmp     byte [rcx],70h
        jne     .displayid
        call    gop_edid_checksum
        jnz     .displayid
        call    gop_displayid_timing
        jc      .preferred
        test    eax,eax
        jz      .displayid
        cmp     dword [gop_preferred_width],0
        jne     .displayid
        mov     [gop_preferred_width],eax
        mov     [gop_preferred_height],edx
        jmp     .displayid
.preferred:
        pop     r8
        pop     rcx
        jmp     .set
.cta:
        pop     r8
        pop     rcx
.next_block:
        test    r8d,r8d
        jz      .done
        dec     r8d
        add     rcx,128
        cmp     byte [rcx],2
        jne     .next_block
        call    gop_edid_checksum
        jnz     .next_block
        call    gop_cta_collection
        jc      .next_block
        lea     r9,[rcx+r10]
        test    byte [rcx+3],15
        jz      .video
        cmp     r10d,109
        ja      .next_block
        call    gop_edid_timing
        jnc     .set
.video:
        cmp     byte [rcx+1],3
        jb      .next_block
        mov     r9d,4
.data:
        cmp     r9d,r10d
        jae     .next_block
        movzx   eax,byte [rcx+r9]
        inc     r9d
        mov     r11d,eax
        and     r11d,31
        add     r11d,r9d
        cmp     r11d,r10d
        ja      .next_block
        shr     eax,5
        cmp     eax,2
        je      .svd
        mov     r9d,r11d
        jmp     .data
.svd:
        cmp     r9d,r11d
        jae     .data
        movzx   eax,byte [rcx+r9]
        inc     r9d
        cmp     eax,192                ; VICs above 192 are not native flags
        ja      .svd
        and     eax,127
        call    gop_cta_vic
        jc      .svd
.set:
        mov     [gop_preferred_width],eax
        mov     [gop_preferred_height],edx
.done:
        ret
endp

; RCX = checksummed CTA extension. Return R10D = end of data blocks.
; Validate the complete collection before using any earlier preference.
proc gop_cta_collection
        movzx   r10d,byte [rcx+2]
        cmp     r10d,4
        jb      .bad
        cmp     r10d,127
        ja      .bad
        cmp     byte [rcx+1],3
        jb      .ok
        mov     r9d,4
.next:
        cmp     r9d,r10d
        je      .ok
        ja      .bad
        movzx   eax,byte [rcx+r9]
        and     eax,31
        lea     r9d,[r9+rax+1]
        jmp     .next
.bad:
        stc
        ret
.ok:
        clc
        ret
endp

; RCX = EDID base, R8D = number of complete extensions. RDI points to
; 16 zeroed width/height pairs for CTA SVR 145..160. Type VII counts
; once per block, Type X once per descriptor. Type VIII uses SVR 254
; and does not participate in this numbering. Preserve the positions
; of timings we cannot use, including interlaced and 4:2:0 entries.
proc gop_cta_vtdbs
        push    rbx
        push    rsi
        lea     rbx,[rdi+16*8]
.next:
        test    r8d,r8d
        jz      .done
        dec     r8d
        add     rcx,128
        cmp     byte [rcx],2
        jne     .next
        call    gop_edid_checksum
        jnz     .done
        cmp     byte [rcx+1],3
        jb      .next
        cmp     byte [rcx+2],0
        je      .next
        call    gop_cta_collection
        jc      .done
        mov     r11d,4
.block:
        cmp     r11d,r10d
        jae     .next
        movzx   eax,byte [rcx+r11]
        lea     r9d,[r11+1]
        mov     r11d,eax
        and     r11d,31
        add     r11d,r9d
        cmp     al,0xe1
        jb      .block
        cmp     byte [rcx+r9],22h
        je      .type7
        cmp     byte [rcx+r9],2ah
        jne     .block
        ; Type X has a revision byte and one or more equal-sized
        ; records. A truncated record makes later ordinals ambiguous.
        cmp     al,0xe8
        jb      .done
        movzx   esi,byte [rcx+r9+1]
        test    esi,8fh
        jnz     .done
        shr     esi,4
        add     esi,6
        add     r9d,2
        mov     eax,r11d
        sub     eax,r9d
        xor     edx,edx
        div     esi
        test    edx,edx
        jnz     .done
.type10:
        test    byte [rcx+r9],80h
        jnz     .advance
        movzx   eax,word [rcx+r9+1]
        movzx   edx,word [rcx+r9+3]
        jmp     .size
.type7:
        cmp     al,0xf6                 ; extended tag + rev + 20 bytes
        jne     .done
        cmp     byte [rcx+r9+1],2
        jne     .advance7
        test    byte [rcx+r9+5],90h
        jnz     .advance7
        movzx   eax,word [rcx+r9+6]
        movzx   edx,word [rcx+r9+14]
        mov     r9d,r11d
        xor     esi,esi
.size:
        inc     eax
        cmp     eax,GOP_MIN_WIDTH
        jb      .advance
        inc     edx
        cmp     edx,GOP_MIN_HEIGHT
        jb      .advance
        mov     [rdi],eax
        mov     [rdi+4],edx
.advance:
        add     r9d,esi
        add     rdi,8
        cmp     rdi,rbx
        jae     .done
        cmp     r9d,r11d
        jb      .type10
        jmp     .block
.advance7:
        add     rdi,8
        cmp     rdi,rbx
        jb      .block
.done:
        pop     rsi
        pop     rbx
        ret
endp

; RCX = EDID base, R8D = number of complete advertised extensions.
; The CTA Video Format Preference block can refer forward to a DTD.
; Index the first 16 real descriptors in wire order, including interlaced
; entries. Do not renumber later DTDs across a corrupt CTA extension.
proc gop_video_preference
        push    rbx
        push    rsi
        push    rdi
        sub     rsp,32*8
        mov     rbx,rcx
        mov     esi,r8d
        test    r8d,r8d
        jz      .missing
        lea     rdi,[rsp+16*8]
        mov     ecx,16
        xor     eax,eax
        cld
        rep stosq
        lea     rdi,[rsp+16*8]
        mov     rcx,rbx
        call    gop_cta_vtdbs
        mov     rcx,rbx
        mov     r8d,esi
        xor     edi,edi
        mov     r10d,54
.descriptor:
        cmp     r10d,109
        ja      .next
        cmp     word [rcx+r10],0
        je      .skip
        lea     rax,[rcx+r10]
        mov     [rsp+rdi*8],rax
        inc     edi
        cmp     edi,16
        je      .scan
.skip:
        add     r10d,18
        jmp     .descriptor
.next:
        test    r8d,r8d
        jz      .scan
        dec     r8d
        add     rcx,128
        cmp     byte [rcx],2
        jne     .next
        call    gop_edid_checksum
        jnz     .scan
        cmp     byte [rcx+2],0
        je      .next
        call    gop_cta_collection
        jc      .scan
        jmp     .descriptor
.scan:
        mov     rcx,rbx
        mov     r8d,esi
.extension:
        test    r8d,r8d
        jz      .missing
        dec     r8d
        add     rcx,128
        cmp     byte [rcx],2
        jne     .extension
        cmp     byte [rcx+1],3
        jb      .extension
        call    gop_edid_checksum
        jnz     .extension
        call    gop_cta_collection
        jc      .extension
        mov     r11d,4
.block:
        cmp     r11d,r10d
        jae     .extension
        movzx   eax,byte [rcx+r11]
        lea     r9d,[r11+1]
        mov     r11d,eax
        and     r11d,31
        add     r11d,r9d
        cmp     al,0xe2                 ; extended tag plus one or more SVRs
        jb      .block
        cmp     byte [rcx+r9],0x0d
        jne     .block
.svr:
        inc     r9d
        cmp     r9d,r11d
        jae     .block
        movzx   eax,byte [rcx+r9]
        cmp     eax,128
        ja      .reference
        call    gop_cta_vic
        jc      .svr
        jmp     .found
.reference:
        ; Adjacent ranges use independent, one-based numbering.
        cmp     eax,145
        jb      .dtd
        cmp     eax,160
        ja      .svr
        sub     eax,145
        mov     edx,[rsp+16*8+rax*8+4]
        mov     eax,[rsp+16*8+rax*8]
        test    eax,eax
        jz      .svr
        jmp     .found
.dtd:
        sub     eax,129
        cmp     eax,edi
        jae     .svr
        mov     rax,[rsp+rax*8]
        push    r9
        mov     r9,rax
        call    gop_edid_timing
        pop     r9
        jc      .svr
.found:
        clc
        jmp     .out
.missing:
        stc
.out:
        lea     rsp,[rsp+32*8]
        mov     rcx,rbx
        mov     r8d,esi
        pop     rdi
        pop     rsi
        pop     rbx
        ret
endp

; Map progressive CTA VICs to active pixels. GOP selects dimensions,
; leaving the actual link timing and refresh rate to firmware.
proc gop_cta_vic
        cmp     eax,16
        je      .fhd
        cmp     eax,31
        je      .fhd
        cmp     eax,111
        je      .fhd
        cmp     eax,112
        je      .fhd
        cmp     eax,93
        jb      .unknown
        cmp     eax,97
        jbe     .uhd
        cmp     eax,102
        jbe     .dci
        cmp     eax,107
        jbe     .uhd
        cmp     eax,114
        jb      .unknown
        cmp     eax,115
        je      .dci
        cmp     eax,120
        ja      .unknown
.uhd:
        mov     eax,3840
        jmp     .four_k
.dci:
        mov     eax,4096
.four_k:
        mov     edx,2160
        clc
        ret
.fhd:
        mov     eax,1920
        mov     edx,1080
        clc
        ret
.unknown:
        stc
        ret
endp

; RCX = one checksummed 128-byte extension. Preserve RCX and R8.
; EAX/EDX = dimensions or zero, CF = explicit preference. Validate
; the entire inner section before accepting even the first timing.
proc gop_displayid_timing
        push    rbx
        push    rsi
        push    rdi
        mov     al,[rcx+1]
        and     al,0f0h
        cmp     al,10h
        je      .section
        cmp     al,20h
        jne     .bad
.section:
        movzx   r10d,byte [rcx+2]
        add     r10d,5                 ; inner checksum precedes EDID byte 127
        cmp     r10d,126
        ja      .bad
        mov     edx,r10d
        xor     eax,eax
.checksum:
        add     al,[rcx+rdx]
        dec     edx
        jnz     .checksum
        test    al,al
        jnz     .bad
        xor     ebx,ebx                ; BL = preferred, BH = block revision
        xor     esi,esi
        xor     edi,edi
        mov     r9d,5
.block:
        cmp     r9d,r10d
        je      .result
        lea     eax,[r9+3]
        cmp     eax,r10d
        ja      .bad
        movzx   r11d,byte [rcx+r9+2]
        add     r11d,eax
        cmp     r11d,r10d
        ja      .bad
        mov     al,[rcx+r9]
        movzx   edx,byte [rcx+r9+1]
        mov     bh,dl
        cmp     byte [rcx+1],20h
        jae     .v2
        cmp     al,03h                 ; Type I
        jne     .skip
        cmp     bh,1
        ja      .skip
        jmp     .timings
.v2:
        cmp     al,22h                 ; Type VII
        jne     .skip
        and     bh,0f7h                ; same 20-byte layout with DSC flag
        cmp     bh,2
        ja      .skip
.timings:
        add     r9d,3
.timing:
        cmp     r9d,r11d
        je      .block
        lea     eax,[r9+20]
        cmp     eax,r11d
        ja      .bad
        test    bl,bl
        jnz     .advance
        mov     dl,[rcx+r9+3]
        test    dl,10h                 ; interlaced
        jnz     .advance
        and     dl,80h
        jz      .unmarked
        cmp     bh,2                   ; revision 2 bit 7 is YCbCr 4:2:0
        jae     .advance
        jmp     .dimensions
.unmarked:
        test    esi,esi
        jnz     .advance
.dimensions:
        movzx   eax,word [rcx+r9+4]
        inc     eax
        cmp     eax,GOP_MIN_WIDTH
        jb      .advance
        movzx   edx,word [rcx+r9+12]
        inc     edx
        cmp     edx,GOP_MIN_HEIGHT
        jb      .advance
        mov     esi,eax
        mov     edi,edx
        test    byte [rcx+r9+3],80h
        setnz   bl
.advance:
        add     r9d,20
        jmp     .timing
.skip:
        mov     r9d,r11d
        jmp     .block
.bad:
        xor     esi,esi
        xor     edi,edi
        xor     ebx,ebx
.result:
        mov     eax,esi
        mov     edx,edi
        bt      ebx,0
        pop     rdi
        pop     rsi
        pop     rbx
        ret
endp

proc gop_edid_checksum
        xor     eax,eax
        mov     edx,128
.sum:
        add     al,[rcx+rdx-1]
        dec     edx
        jnz     .sum
        test    al,al
        ret
endp

proc gop_edid_timing
        cmp     word [r9],0
        je      .invalid
        test    byte [r9+17],0x80
        jnz     .invalid
        movzx   eax,byte [r9+4]
        and     eax,0xf0
        shl     eax,4
        mov     al,[r9+2]
        cmp     eax,GOP_MIN_WIDTH
        jb      .invalid
        movzx   edx,byte [r9+7]
        and     edx,0xf0
        shl     edx,4
        mov     dl,[r9+5]
        cmp     edx,GOP_MIN_HEIGHT
        ret
.invalid:
        stc
        ret
endp
end if

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; publish the staged GOP description to the kernel
; the flag is only set when the staging area really holds a framebuffer, so
; a failed handover can never advertise one
proc store_bootinfo_gop
        cmp     [gop_valid], 0
        je      .done
        mov     rax, [gop_fb_addr]
        mov     qword [bootinfo + K64BOOTINFO.gop_framebuffer_addr], rax
        mov     rax, [gop_fb_size]
        mov     qword [bootinfo + K64BOOTINFO.gop_framebuffer_size], rax
        mov     eax, [gop_width]
        mov     dword [bootinfo + K64BOOTINFO.gop_width], eax
        mov     eax, [gop_height]
        mov     dword [bootinfo + K64BOOTINFO.gop_height], eax
        mov     eax, [gop_format]
        mov     dword [bootinfo + K64BOOTINFO.gop_pixel_format], eax
        mov     eax, [gop_ppl]
        mov     dword [bootinfo + K64BOOTINFO.gop_pixels_per_line], eax
        or      qword [bootinfo + K64BOOTINFO.flags], K64BOOTINFO_FLAG_FRAMEBUFFER
.done:
        ret
endp

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; build the page tables used from the CR3 switch on
; in
; rcx = physical base of the kernel image
; rdx = number of 4 KiB pages occupied by the image and its stack
; out
; table_p4 is ready for CR3, any inconsistency is fatal
proc build_page_tables uses rbx r12 r13 r14 r15
        mov     [pt_phys], rcx
        mov     [pt_pages], rdx

        ; 1. the tables live in one contiguous, page aligned block
        lea     rdi, [page_tables]
        mov     rcx, (page_tables_end - page_tables)/8
        xor     rax, rax
        cld
        rep     stosq

        ; 2. temporary identity map of the first 4 GiB, 2 MiB pages
        lea     rax, [table_p3_ident]
        or      rax, PAGE_PRESENT or PAGE_RW
        mov     [table_p4], rax

        lea     rbx, [table_p2_ident]
        xor     r12, r12
.ident_p3:
        mov     rax, rbx
        or      rax, PAGE_PRESENT or PAGE_RW
        mov     [table_p3_ident + r12*8], rax
        add     rbx, PAGE_SIZE
        inc     r12
        cmp     r12, IDENTITY_MAP_2M_TABLES
        jb      .ident_p3

        lea     rdi, [table_p2_ident]
        xor     r12, r12
        mov     r13, IDENTITY_MAP_2M_PAGES
.ident_page:
        mov     rax, r12
        shl     rax, 21
        or      rax, PAGE_PRESENT or PAGE_RW or PAGE_PS
        mov     [rdi], rax
        add     rdi, 8
        inc     r12
        cmp     r12, r13
        jb      .ident_page

        ; 3. kernel image and stack at VIRT_KERNEL_BASE, 4 KiB pages
        lea     rax, [table_p3_kernel]
        or      rax, PAGE_PRESENT or PAGE_RW
        mov     [table_p4 + P4_INDEX_KERNEL*8], rax

        lea     rax, [table_p2_kernel]
        or      rax, PAGE_PRESENT or PAGE_RW
        mov     [table_p3_kernel + P3_INDEX_KERNEL*8], rax

        mov     r14, [pt_phys]
        mov     r15, [pt_pages]
        xor     r12, r12 ; index of the P1 table taken from the pool
.attach_p1:
        ; an image that fills the pool exactly needs no further table
        test    r15, r15
        jz      .done
        mov     rbx, P1_POOL_PAGES
        cmp     r12, rbx
        jae     .pool_exhausted
        mov     rax, r12
        shl     rax, 12
        lea     rax, [rax + table_p1_pool]
        mov     r10, rax ; current P1 table
        or      rax, PAGE_PRESENT or PAGE_RW
        mov     rcx, P2_INDEX_KERNEL
        add     rcx, r12
        mov     [table_p2_kernel + rcx*8], rax
        xor     r13, r13
.map_page:
        test    r15, r15
        jz      .done
        mov     rax, r14
        or      rax, PAGE_PRESENT or PAGE_RW
        mov     [r10 + r13*8], rax
        add     r14, PAGE_SIZE
        dec     r15
        inc     r13
        cmp     r13, 512
        jb      .map_page
        inc     r12
        jmp     .attach_p1
.done:
        ret
.pool_exhausted:
        fstcall boot_fail, msg_error_page_table_pool
endp

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; call ExitBootServices, refreshing the memory map if its key moved
; out
; returns with boot services gone, any earlier failure is fatal
; from the first call on nothing here may use the UEFI console: boot_fail and
; boot_fail_status route every failure to the COM1 only path. GetMemoryMap,
; FreePages and AllocatePages are only reached when ExitBootServices returned
; an error, which leaves boot services running by definition.
proc exit_boot_services uses rbx r12
        mov     [boot_services_state], BOOT_SERVICES_EXIT_ATTEMPTED
        mov     r12, EXIT_BOOT_SERVICES_RETRIES
.attempt:
        mov     r10, [efi_table]
        mov     r10, qword [r10 + EFI_SYSTEM_TABLE.BootServices]
        fstcall qword [r10 + EFI_BOOT_SERVICES.ExitBootServices], [efi_handle], [memory_map_key]
        test    rax, rax
        jz      .done
        mov     rbx, rax
        mov     rcx, EFI_INVALID_PARAMETER
        cmp     rax, rcx
        jnz     .failed
        ; the map key is stale but boot services answered: fetch a fresh map,
        ; republish it completely, then retry with the key it carries
        fstcall get_memory_map
        test    rax, rax
        jz      .map_failed
        fstcall check_memory_map_range
        test    rax, rax
        jz      .map_not_mapped
        fstcall store_bootinfo_memmap
        dec     r12
        jnz     .attempt
        mov     rbx, EFI_INVALID_PARAMETER
.failed:
        mov     rcx, msg_error_exit_boot_services
        mov     rdx, rbx
        fstcall post_exit_fail_status, rcx, rdx
        jmp     halt_forever
.map_failed:
        mov     rcx, [memory_map_error_msg]
        mov     rdx, [memory_map_error_status]
        fstcall post_exit_fail_status, rcx, rdx
        jmp     halt_forever
.map_not_mapped:
        mov     rcx, msg_error_memmap_not_mapped
        xor     edx, edx
        fstcall post_exit_fail_status, rcx, rdx
        jmp     halt_forever
.done:
        ret
endp

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; entry point

proc main _efi_handle, _efi_table
        mov     [efi_handle], rcx
        mov     [efi_table], rdx

        ; reset the console
        mov     rax, [efi_table]
        mov     rax, qword [rax + EFI_SYSTEM_TABLE.ConOut]
        fstcall qword [rax + EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL.Reset], rax, 1
        test    rax, rax
        jz      .console_ok
        jmp     halt_forever
.console_ok:
        ; disable the default watchdog timer, otherwise the pc reboots in 5 min
        mov     rax, [efi_table]
        mov     rax, qword [rax + EFI_SYSTEM_TABLE.BootServices]
        fstcall qword [rax + EFI_BOOT_SERVICES.SetWatchdogTimer], 0, 0, 0, 0
        test    rax, rax
        jz      .watchdog_ok
        fstcall boot_fail_status, msg_error_disable_watchdog, rax
.watchdog_ok:
        fstcall efi_set_text_color, EFI_LIGHTGREEN
        fstcall efi_puts, msg_hello_k64_loader
        fstcall efi_set_text_color, EFI_LIGHTGRAY

        fstcall efi_puts, msg_firmware_vendor
        mov     rax, [efi_table]
        fstcall efi_puts, qword [rax + EFI_SYSTEM_TABLE.FirmwareVendor]
        fstcall efi_puts, msg_newline

;;;;;;;;;;;;;;;;; everything the loader still uses must stay inside the
;;;;;;;;;;;;;;;;; identity map, the current stack included
        mov     rax, IDENTITY_MAP_LIMIT
        cmp     rsp, rax
        jb      .stack_mapped
        fstcall boot_fail, msg_error_stack_not_mapped
.stack_mapped:

        mov     rax, [efi_table]
        mov     r10, qword [rax + EFI_SYSTEM_TABLE.BootServices]
        fstcall qword [r10 + EFI_BOOT_SERVICES.HandleProtocol], [efi_handle], lip_guid, lip_interface
        test    rax, rax
        jz      .lip_ok
        fstcall boot_fail_status, msg_error_efi_lip_handle, rax
.lip_ok:
        mov     r10, [lip_interface]
        mov     rax, qword [r10 + EFI_LOADED_IMAGE_PROTOCOL.ImageBase]
        mov     rdx, qword [r10 + EFI_LOADED_IMAGE_PROTOCOL.ImageSize]
        mov     rcx, IDENTITY_MAP_LIMIT
        cmp     rax, rcx
        jae     .image_not_mapped
        add     rax, rdx
        jc      .image_not_mapped
        cmp     rax, rcx
        ja      .image_not_mapped
        jmp     .image_ok
.image_not_mapped:
        fstcall boot_fail, msg_error_image_not_mapped
.image_ok:
        ; Match the installed boot entry on the loader's own volume.
        ; Keep the removable-media layout for all other paths, including
        ; firmware without a FilePath. Never mix the two payload roots.
        mov     r10, [lip_interface]
        mov     r10, [r10 + EFI_LOADED_IMAGE_PROTOCOL.FilePath]
        test    r10, r10
        jz      .path_ready
        cmp     word [r10], 0x0404       ; MEDIA_DEVICE_PATH / FILEPATH
        jne     .path_ready
        cmp     word [r10+2], 4 + installed_loader_end - installed_loader
        jne     .path_ready
        lea     r11, [installed_loader]
        mov     ecx, (installed_loader_end - installed_loader) / 2
.compare_install:
        movzx   eax, word [r10 + 4]
        sub     eax, 'a'
        cmp     eax, 'z'-'a'
        ja      .literal
        sub     eax, 32
.literal:
        add     eax, 'a'
        cmp     ax, [r11]
        jne     .path_ready
        add     r10, 2
        add     r11, 2
        dec     ecx
        jnz     .compare_install
        lea     rax, [installed_kernel]
        mov     [selected_kernel_path], rax
if ~ defined K64_SMOKE_TEST
        lea     rax, [installed_ramdisk]
        mov     [selected_ramdisk_path], rax
end if
.path_ready:

;;;;;;;;;;;;;;;;; open the volume the loader was started from
        mov     r11, [lip_interface]
        mov     rax, [efi_table]
        mov     r10, qword [rax + EFI_SYSTEM_TABLE.BootServices]
        fstcall qword [r10 + EFI_BOOT_SERVICES.HandleProtocol], \
                qword [r11 + EFI_LOADED_IMAGE_PROTOCOL.DeviceHandle], sfsp_guid, sfsp_interface
        test    rax, rax
        jz      .sfsp_ok
        fstcall boot_fail_status, msg_error_lip_dev_sfsp, rax
.sfsp_ok:
        mov     r10, [sfsp_interface]
        fstcall qword [r10 + EFI_SIMPLE_FILE_SYSTEM_PROTOCOL.OpenVolume], r10, volume_root
        test    rax, rax
        jz      .volume_ok
        fstcall boot_fail_status, msg_error_sfsp_openvolume, rax
.volume_ok:

;;;;;;;;;;;;;;;;; validate the kernel file size
        fstcall efi_puts, msg_reading_kernel_size
        mov     rcx, [volume_root]
        mov     rdx, [selected_kernel_path]
        fstcall get_file_size, rcx, rdx, 0
        mov     [kernel_file_size], rax
        test    rax, rax
        jz      .empty_file
        mov     rcx, MAX_KERNEL_FILE_SIZE
        cmp     rax, rcx
        ja      .huge_file
        mov     rcx, sizeof.KERNEL64_HEADER
        cmp     rax, rcx
        jbe     .tiny_file

        fstcall efi_puts, msg_kernel_file_size
        fstcall efi_print_hex_no_lz, [kernel_file_size]
        fstcall efi_puts, msg_newline
        jmp     .size_ok
.empty_file:
        fstcall boot_fail, msg_error_kernel_file_empty
.huge_file:
        fstcall boot_fail, msg_error_kernel_file_too_big
.tiny_file:
        fstcall boot_fail, msg_error_kernel_file_too_small
.size_ok:

;;;;;;;;;;;;;;;;; read and validate the kernel header
        mov     rcx, [volume_root]
        mov     rdx, [selected_kernel_path]
        lea     r8, [kernel_header_buf]
        mov     r9, sizeof.KERNEL64_HEADER
        fstcall load_file, rcx, rdx, r8, r9

        mov     rax, qword [kernel_header_buf + KERNEL64_HEADER.magic]
        mov     rcx, KERNEL64_MAGIC
        cmp     rax, rcx
        jz      .magic_ok
        fstcall boot_fail, msg_error_kernel_magic
.magic_ok:
        mov     rax, qword [kernel_header_buf + KERNEL64_HEADER.entry_point_offset]
        mov     rcx, sizeof.KERNEL64_HEADER
        cmp     rax, rcx
        jb      .bad_entry
        cmp     rax, [kernel_file_size]
        jae     .bad_entry
        mov     [kernel_entry_offset], rax

        mov     rax, qword [kernel_header_buf + KERNEL64_HEADER.stack_size]
        mov     rcx, MIN_KERNEL_STACK_SIZE
        cmp     rax, rcx
        jb      .bad_stack
        mov     rcx, MAX_KERNEL_STACK_SIZE
        cmp     rax, rcx
        ja      .bad_stack
        test    rax, PAGE_SIZE-1
        jnz     .bad_stack

        fstcall efi_puts, msg_kernel_entry
        fstcall efi_print_hex_no_lz, [kernel_entry_offset]
        fstcall efi_puts, msg_kernel_stack
        fstcall efi_print_hex_no_lz, qword [kernel_header_buf + KERNEL64_HEADER.stack_size]
        fstcall efi_puts, msg_newline
        jmp     .header_ok
.bad_entry:
        fstcall boot_fail, msg_error_kernel_entry
.bad_stack:
        fstcall boot_fail, msg_error_kernel_stack
.header_ok:

;;;;;;;;;;;;;;;;; count the pages needed by the image and its stack
        mov     rax, [kernel_file_size]
        add     rax, PAGE_SIZE-1
        jc      .too_many_pages
        and     rax, -PAGE_SIZE
        shr     rax, 12
        mov     [kernel_file_pages], rax

        mov     rax, qword [kernel_header_buf + KERNEL64_HEADER.stack_size]
        shr     rax, 12
        mov     [kernel_stack_pages], rax

        mov     rax, [kernel_file_pages]
        add     rax, [kernel_stack_pages]
        jc      .too_many_pages
        mov     rcx, MAX_KERNEL_IMAGE_PAGES
        cmp     rax, rcx
        ja      .too_many_pages
        mov     [kernel_total_pages], rax

        fstcall efi_puts, msg_kernel_pages
        fstcall efi_print_hex_no_lz, [kernel_file_pages]
        fstcall efi_puts, msg_kernel_stack_pages
        fstcall efi_print_hex_no_lz, [kernel_stack_pages]
        fstcall efi_puts, msg_newline
        jmp     .pages_ok
.too_many_pages:
        fstcall boot_fail, msg_error_kernel_too_many_pages
.pages_ok:

;;;;;;;;;;;;;;;;; reserve and load the kernel image
        mov     [kernel_phys_base], 0
        mov     rax, [efi_table]
        mov     r10, qword [rax + EFI_SYSTEM_TABLE.BootServices]
        fstcall qword [r10 + EFI_BOOT_SERVICES.AllocatePages], EFI_ALLOCATE_ANY_PAGES, \
                EFI_LOADER_DATA, [kernel_total_pages], kernel_phys_base
        test    rax, rax
        jz      .allocated
        fstcall boot_fail_status, msg_error_allocate_pages, rax
.allocated:
        mov     rax, [kernel_phys_base]
        test    rax, rax
        jz      .bad_allocation
        mov     rcx, [kernel_total_pages]
        shl     rcx, 12
        add     rcx, rax
        jc      .bad_allocation
        mov     [kernel_phys_end], rcx
        jmp     .range_ok
.bad_allocation:
        fstcall boot_fail, msg_error_allocate_pages
.range_ok:
        ; the stack starts right after the page aligned image
        mov     rax, [kernel_file_pages]
        shl     rax, 12
        add     rax, [kernel_phys_base]
        mov     [kernel_stack_phys_start], rax

        mov     rcx, [volume_root]
        mov     rdx, [selected_kernel_path]
        mov     r8, [kernel_phys_base]
        mov     r9, [kernel_file_size]
        fstcall load_file, rcx, rdx, r8, r9

        ; tell the kernel where it lives
        mov     rax, [kernel_phys_base]
        mov     rcx, [kernel_phys_end]
        mov     qword [rax + KERNEL64_HEADER.phys_start], rax
        mov     qword [rax + KERNEL64_HEADER.phys_end], rcx

        fstcall efi_puts, msg_kernel_phys
        fstcall efi_print_hex_fixed, [kernel_phys_base]
        fstcall efi_puts, msg_comma
        fstcall efi_print_hex_fixed, [kernel_phys_end]
        fstcall efi_puts, msg_kernel_stack_phys
        fstcall efi_print_hex_fixed, [kernel_stack_phys_start]
        fstcall efi_puts, msg_comma
        fstcall efi_print_hex_fixed, [kernel_phys_end]
        fstcall efi_puts, msg_newline

;;;;;;;;;;;;;;;;; build the page tables that survive the CR3 switch
        mov     rcx, [kernel_phys_base]
        mov     rdx, [kernel_total_pages]
        fstcall build_page_tables, rcx, rdx

;;;;;;;;;;;;;;;;; stage the GOP handover while boot services still run;
;;;;;;;;;;;;;;;;; SetMode may allocate, so this stays before the map fetch
        fstcall gop_handover
if ~ defined K64_SMOKE_TEST
        fstcall load_boot_ramdisk
end if

;;;;;;;;;;;;;;;;; keep a copy of the memory map for the kernel
        fstcall get_memory_map
        test    rax, rax
        jnz     .memmap_fetched
        mov     rcx, [memory_map_error_msg]
        mov     rdx, [memory_map_error_status]
        fstcall boot_fail_status
.memmap_fetched:
        ; the copy is read by the kernel through the identity map, so it must
        ; fit below it; the ExitBootServices retry repeats the same check
        fstcall check_memory_map_range
        test    rax, rax
        jnz     .memmap_mapped
        fstcall boot_fail, msg_error_memmap_not_mapped
.memmap_mapped:

        fstcall efi_puts, msg_memory_map
        fstcall efi_print_hex_fixed, [memory_map_addr]
        fstcall efi_puts, msg_comma
        fstcall efi_print_hex_no_lz, [memory_map_size]
        fstcall efi_puts, msg_memory_map_desc
        fstcall efi_print_hex_no_lz, [memory_map_desc_size]
        fstcall efi_puts, msg_comma
        fstcall efi_print_hex_no_lz, [memory_map_desc_count]
        fstcall efi_puts, msg_newline

;;;;;;;;;;;;;;;;; describe the machine for the kernel
        lea     rdi, [bootinfo]
        mov     rcx, sizeof.K64BOOTINFO/8
        xor     rax, rax
        cld
        rep     stosq

        mov     rax, K64BOOTINFO_SIGNATURE
        mov     qword [bootinfo + K64BOOTINFO.signature], rax
        mov     dword [bootinfo + K64BOOTINFO.version], K64BOOTINFO_VERSION
        mov     dword [bootinfo + K64BOOTINFO.struct_size], sizeof.K64BOOTINFO
        mov     qword [bootinfo + K64BOOTINFO.flags], K64BOOTINFO_FLAG_MEMORY_MAP

        fstcall store_bootinfo_memmap

        mov     rax, [kernel_phys_base]
        mov     qword [bootinfo + K64BOOTINFO.kernel_phys_start], rax
        mov     rax, [kernel_phys_end]
        mov     qword [bootinfo + K64BOOTINFO.kernel_phys_end], rax
        mov     rax, [kernel_stack_phys_start]
        mov     qword [bootinfo + K64BOOTINFO.stack_phys_start], rax
        mov     rax, [kernel_phys_end]
        mov     qword [bootinfo + K64BOOTINFO.stack_phys_end], rax

        ; Publish only handover fields supplied by the firmware.
        fstcall store_bootinfo_gop
if ~ defined K64_SMOKE_TEST
        mov     rax, [efi_table]
        mov     rax, [rax + EFI_SYSTEM_TABLE.RuntimeServices]
        test    rax, rax
        jz      .no_efi_reset
        mov     rdx, 'RUNTSERV'
        cmp     [rax], rdx
        jne     .no_efi_reset
        cmp     dword [rax+12], EFI_RUNTIME_SERVICES.ResetSystem + 8
        jb      .no_efi_reset
        mov     rax, [rax + EFI_RUNTIME_SERVICES.ResetSystem]
        test    rax, rax
        jz      .no_efi_reset
        mov     rdx, rax
        shr     rdx, 32
        jnz     .no_efi_reset
        mov     qword [bootinfo + K64BOOTINFO.efi_reset_system], rax
        or      qword [bootinfo + K64BOOTINFO.flags], K64BOOTINFO_FLAG_EFI_RESET
.no_efi_reset:
        mov     rcx,[efi_table]
        call    smbios_abit_board
        test    eax,eax
        jz      .no_abit
        or      qword [bootinfo+K64BOOTINFO.flags],K64BOOTINFO_FLAG_ABIT_BOARD
.no_abit:
        ; The firmware configuration table is still owned by boot services.
        ; Prefer ACPI 2.0. The kernel validates the table bytes against the
        ; final memory descriptors before it uses any firmware address.
        mov     rax, [efi_table]
        mov     rcx, [rax + EFI_SYSTEM_TABLE.NumberOfTableEntries]
        mov     rsi, [rax + EFI_SYSTEM_TABLE.ConfigurationTable]
        test    rsi, rsi
        jz      .no_acpi
        cmp     rcx, 4096
        ja      .no_acpi
        xor     edi, edi
.acpi_guid:
        test    rcx, rcx
        jz      .publish_acpi
        mov     rdx, [rsi+16]
        test    rdx, rdx
        jz      .next_guid
        mov     rax, rdx
        shr     rax, 32
        jnz     .next_guid
        mov     rax, 0x11d3e4f18868e871
        cmp     [rsi], rax
        jne     .acpi_v1
        mov     rax, 0x81883cc7800022bc
        cmp     [rsi+8], rax
        jne     .next_guid
        mov     rdi, rdx
        jmp     .publish_acpi
.acpi_v1:
        mov     rax, 0x11d32d88eb9d2d30
        cmp     [rsi], rax
        jne     .next_guid
        mov     rax, 0x4dc13f279000169a
        cmp     [rsi+8], rax
        cmove   rdi, rdx
.next_guid:
        add     rsi, sizeof.EFI_CONFIGURATION_TABLE
        dec     rcx
        jmp     .acpi_guid
.publish_acpi:
        test    rdi, rdi
        jz      .no_acpi
        mov     qword [bootinfo + K64BOOTINFO.rsdp_addr], rdi
        or      qword [bootinfo + K64BOOTINFO.flags], K64BOOTINFO_FLAG_RSDP
.no_acpi:
        mov     rax, [ramdisk_size]
        test    rax, rax
        jz      .no_ramdisk
        mov     qword [bootinfo + K64BOOTINFO.initramfs_size], rax
        mov     rax, [ramdisk_base]
        mov     qword [bootinfo + K64BOOTINFO.initramfs_addr], rax
        or      qword [bootinfo + K64BOOTINFO.flags], K64BOOTINFO_FLAG_INITRAMFS
        mov     rax, [ramdisk_tail]
        test    rax, rax
        jz      .no_ramdisk
        repeat 7
                mov     rax, qword [ramdisk_tail + (%-1)*8]
                mov     qword [bootinfo + K64BOOTINFO.reserved + (%-1)*8], rax
        end repeat
        or      qword [bootinfo + K64BOOTINFO.flags], K64BOOTINFO_FLAG_RAMDISK_SPLIT
.no_ramdisk:
end if
        fstcall efi_puts, msg_bootinfo
        lea     rax, [bootinfo]
        fstcall efi_print_hex_fixed, rax
        fstcall efi_puts, msg_comma
        fstcall efi_print_hex_no_lz, sizeof.K64BOOTINFO
        fstcall efi_puts, msg_newline

;;;;;;;;;;;;;;;;; no way back after this call
        ; interrupts must not fire into firmware code once it is gone
        cli
        fstcall exit_boot_services

        ; boot services are gone: only registers, our page tables and COM1
        lea     rax, [table_p4]
        mov     cr3, rax

        ; the temporary identity map keeps this code and the stack alive,
        ; while the kernel itself runs from the high half
        lea     rcx, [bootinfo] ; physical address, still reachable
        mov     rax, [kernel_entry_offset]
        add     rax, VIRT_KERNEL_BASE
        jmp     rax

        jmp     halt_forever
endp

if ~ defined K64_SMOKE_TEST
; Allocate LoaderData below the low identity map and before the map snapshot.
proc load_boot_ramdisk uses r12 r13 r14
        mov     qword [ramdisk_size], 0
        ; A private installation is a matched set. An absent RAM disk
        ; must not silently switch it to an unrelated hardware volume.
        ; The fallback layout also serves disk-only diagnostic boots.
        xor     r8d, r8d
        lea     rax, [ramdisk_path]
        cmp     rax, [selected_ramdisk_path]
        sete    r8b
        fstcall get_file_size, [volume_root], [selected_ramdisk_path], r8
        cmp     rax, -1
        je      .done
        test    rax, rax
        jz      .invalid
        cmp     rax, K64_BOOT_RAMDISK_MAX
        ja      .invalid
        test    eax, 511
        jnz     .invalid
        mov     [ramdisk_size], rax
        add     rax, PAGE_SIZE - 1
        shr     rax, 12
        mov     r12, rax
        mov     rax, IDENTITY_MAP_LIMIT - 1
        mov     [ramdisk_base], rax
        mov     r10, [efi_table]
        mov     r10, [r10 + EFI_SYSTEM_TABLE.BootServices]
        fstcall qword [r10 + EFI_BOOT_SERVICES.AllocatePages], EFI_ALLOCATE_MAX_ADDRESS, \
            EFI_LOADER_DATA, r12, ramdisk_base
        test    rax, rax
        jz      .read
        ; Some firmware maps leave enough free pages but no single extent
        ; large enough for both the kernel and the full desktop volume.
        cmp     qword [ramdisk_size], K64_RAMDISK_SPLIT_BYTES
        jbe     .allocation_error
        mov     rax, IDENTITY_MAP_LIMIT - 1
        mov     [ramdisk_base], rax
        mov     r10, [efi_table]
        mov     r10, [r10 + EFI_SYSTEM_TABLE.BootServices]
        fstcall qword [r10 + EFI_BOOT_SERVICES.AllocatePages], EFI_ALLOCATE_MAX_ADDRESS, \
            EFI_LOADER_DATA, K64_RAMDISK_SPLIT_BYTES / PAGE_SIZE, ramdisk_base
        test    rax, rax
        jnz     .allocation_error
        sub     r12, K64_RAMDISK_SPLIT_BYTES / PAGE_SIZE
        lea     r13, [ramdisk_tail]
.chunk:
        mov     rax, IDENTITY_MAP_LIMIT - 1
        mov     [r13], rax
        mov     r14d, K64_RAMDISK_CHUNK_BYTES / PAGE_SIZE
        cmp     qword [ramdisk_size], K64_RAMDISK_SMALL_LIMIT
        jbe     .chunk_pages
        mov     r14d, K64_RAMDISK_LARGE_CHUNK / PAGE_SIZE
        cmp     qword [ramdisk_size], K64_RAMDISK_LARGE_LIMIT
        jbe     .chunk_pages
        mov     r14d, K64_RAMDISK_EXTENDED_CHUNK / PAGE_SIZE
.chunk_pages:
        cmp     r12, r14
        cmovb   r14, r12
        mov     r10, [efi_table]
        mov     r10, [r10 + EFI_SYSTEM_TABLE.BootServices]
        fstcall qword [r10 + EFI_BOOT_SERVICES.AllocatePages], EFI_ALLOCATE_MAX_ADDRESS, \
            EFI_LOADER_DATA, r14, r13
        test    rax, rax
        jnz     .allocation_error
        add     r13, 8
        sub     r12, r14
        jnz     .chunk
        fstcall load_file, [volume_root], [selected_ramdisk_path], [ramdisk_base], K64_RAMDISK_SPLIT_BYTES
        jmp     .done
.allocation_error:
        fstcall boot_fail_status, msg_error_allocate_pages, rax
.read:
        fstcall load_file, [volume_root], [selected_ramdisk_path], [ramdisk_base], [ramdisk_size]
.done:
        ret
.invalid:
        fstcall boot_fail, msg_ramdisk_invalid
endp
end if

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
section '.data' data readable writeable
efi_handle  dq 0
efi_table   dq 0

selected_kernel_path dq kernel_file_path
if ~ defined K64_SMOKE_TEST
selected_ramdisk_path dq ramdisk_path
end if
lip_interface   dq 0
sfsp_interface  dq 0

hex_codes:
        db '0123456789ABCDEF', 0

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
section '.rodata' data readable

gop_guid        db EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID
if ~ defined K64_SMOKE_TEST
gop_edid_guid:  dd 0xbd8c1056
                dw 0x9f36, 0x44ec
                db 0x92, 0xa8, 0xa6, 0x33, 0x7f, 0x81, 0x79, 0x86
gop_edid_discovered_guid:
                dd 0x1c0c34f6
                dw 0xd380, 0x41fa
                db 0xa0, 0x49, 0x8a, 0xd0, 0x6c, 0x1a, 0x66, 0xaa
end if
lip_guid        db EFI_LOADED_IMAGE_PROTOCOL_GUID
sfsp_guid       db EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID
pcirbiop_guid   db EFI_PCI_ROOT_BRIDGE_IO_PROTOCOL_GUID
fid_guid        db EFI_FILE_INFO_ID

if ~ defined K64_SMOKE_TEST
ramdisk_path du '\EFI\RAMDISK.IMG', 0
msg_ramdisk_invalid du 'RAMDISK.IMG must be sector-aligned and at most 148 MiB', 0
end if

kernel_file_path du '\EFI\KERNEL64.BIN', 0
installed_loader du '\EFI\KOLIBRIOS64\BOOTX64.EFI', 0
installed_loader_end:
installed_kernel du '\EFI\KolibriOS64\KERNEL64.BIN', 0
if ~ defined K64_SMOKE_TEST
installed_ramdisk du '\EFI\KolibriOS64\RAMDISK.IMG', 0
end if

msg_hello_k64_loader du "Kolibri64 EFI bootloader", 13, 10, 0
msg_firmware_vendor du "UEFI vendor: ", 0
msg_reading_kernel_size du "Reading kernel file size..", 13, 10, 0
msg_kernel_file_size du "Kernel file size: ", 0
msg_kernel_entry du "Kernel entry offset: ", 0
msg_kernel_stack du ", stack size: ", 0
msg_kernel_pages du "Kernel image pages: ", 0
msg_kernel_stack_pages du ", stack pages: ", 0
msg_kernel_phys du "Kernel image: [", 0
msg_kernel_stack_phys du "), stack: [", 0
msg_memory_map du "Memory map: ", 0
msg_memory_map_desc du ", descriptor size ", 0
msg_bootinfo du "BootInfo: ", 0
msg_comma du ", ", 0

msg_gop_absent du "GOP: no graphics output protocol, framebuffer handover skipped", 0
msg_gop_setmode_failed du "GOP: SetMode failed, trying another mode", 0
msg_gop_no_fb du "GOP: no usable linear framebuffer, handover skipped", 0
msg_gop_mode du "GOP: mode ", 0
msg_gop_res du ", ", 0
msg_gop_x du "x", 0
msg_gop_format du ", format ", 0
msg_gop_fb du ", fb ", 0

msg_error_prefix du "ERROR: ", 0
msg_status du " status=", 0
msg_newline du 13, 10, 0

; the post ExitBootServices path talks to COM1 only, so its banner must be
; distinct from the UEFI console one in a serial log
msg_post_exit_prefix du "K64-LOADER-FAIL: ", 0

msg_error_disable_watchdog du "failed to disable the watchdog timer", 0
msg_error_open_file        du "can't open ", 0
msg_error_read_file        du "can't read ", 0
msg_error_short_read       du "short read, bytes read: ", 0
msg_error_efi_lip_handle   du "handle has no loaded image protocol", 0
msg_error_lip_dev_sfsp     du "device handle has no simple file system protocol", 0
msg_error_sfsp_openvolume  du "OpenVolume failed", 0
msg_error_get_file_size    du "GetInfo failed", 0
msg_error_file_info_size   du "EFI_FILE_INFO is smaller than expected", 0
msg_error_allocate_pool    du "AllocatePool failed", 0
msg_error_allocate_pages   du "AllocatePages failed", 0
msg_error_free_pages       du "FreePages failed", 0
msg_error_get_memory_map   du "GetMemoryMap failed", 0
msg_error_memory_map_too_big    du "memory map does not fit the buffer limit", 0
msg_error_memory_map_desc_size  du "GetMemoryMap returned a bad descriptor size", 0
msg_error_kernel_file_empty     du "kernel file is empty", 0
msg_error_kernel_file_too_big   du "kernel file is too big for the page table pool", 0
msg_error_kernel_file_too_small du "kernel file is smaller than its header", 0
msg_error_kernel_magic          du "kernel file has no KERNEL64 magic", 0
msg_error_kernel_entry          du "kernel entry offset is out of range", 0
msg_error_kernel_stack          du "kernel stack size is out of range", 0
msg_error_kernel_too_many_pages du "kernel image and stack need too many pages", 0
msg_error_page_table_pool       du "page table pool overrun", 0
msg_error_image_not_mapped      du "loader image is above the identity map", 0
msg_error_stack_not_mapped      du "loader stack is above the identity map", 0
msg_error_memmap_not_mapped     du "memory map copy is above the identity map", 0
msg_error_exit_boot_services    du "ExitBootServices failed", 0

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; not discardable on purpose: the page tables live here and the CR3 switch
; depends on them, so their pages must stay backed for good
section '.bss' data readable writeable
memory_map_addr         dq ?
memory_map_size         dq ?
memory_map_desc_size    dq ?
memory_map_desc_version dq ?
memory_map_desc_count   dq ?
memory_map_key          dq ?
memory_map_pages        dq ?

; get_memory_map reports failures through these instead of printing, so the
; caller can pick the UEFI console or the COM1 only path
memory_map_error_msg    dq ?
memory_map_error_status dq ?

; BOOT_SERVICES_*, set right before the first ExitBootServices call
boot_services_state     dq ?

volume_root             dq ?
file_handle             dq ? ; for load_file, get_file_size
info_ptr                dq ? ; for get_file_size
info_size               dq ? ; for get_file_size

; GOP handover staging: filled before ExitBootServices because the Mode and
; Info structures are EfiBootServicesData, published to BootInfo afterwards
gop_interface           dq ? ; the located EFI_GRAPHICS_OUTPUT_PROTOCOL
gop_query_size          dq ? ; QueryMode: size of the returned Info
gop_query_info          dq ? ; QueryMode: the returned Info pointer
if ~ defined K64_SMOKE_TEST
gop_handle_count        dq ?
gop_handles             dq ?
gop_probe_interface     dq ?
gop_edid_interface      dq ?
gop_preferred_width     dd ?
gop_preferred_height    dd ?
end if
gop_valid               dq ? ; 1 when the staging area holds a framebuffer
gop_fb_addr             dq ?
gop_fb_size             dq ?
gop_width               dd ?
gop_height              dd ?
gop_format              dd ?
gop_ppl                 dd ?
gop_match               db ? ; 1 when the score table supplied a candidate
align 4
gop_scores              rd GOP_MAX_MODES
if defined K64_GOP_4K
gop_try_uhd             db ?
align 8
end if

; the staging byte above must not drag the 8 byte aligned variables that
; follow it (lf_*, kernel_*, and especially bootinfo, whose physical address
; the kernel validates) off their natural alignment
align 8
lf_root                 dq ?
lf_name                 dq ?
lf_buffer               dq ?
lf_expected             dq ?
lf_read_size            dq ?

kernel_header_buf        KERNEL64_HEADER
if ~ defined K64_SMOKE_TEST
ramdisk_base             dq ?
ramdisk_tail             dq 7 dup 0
ramdisk_size             dq ?
end if
kernel_file_size         dq ?
kernel_file_pages        dq ?
kernel_stack_pages       dq ?
kernel_total_pages       dq ?
kernel_phys_base         dq ?
kernel_phys_end          dq ?
kernel_stack_phys_start  dq ?
kernel_entry_offset      dq ?

pt_phys                  dq ? ; build_page_tables: physical base of the image
pt_pages                 dq ? ; build_page_tables: image + stack pages

; the kernel validates the physical address of BootInfo is 8 byte aligned,
; so the alignment is asserted here rather than inherited from the layout
align 8
bootinfo                 K64BOOTINFO

align PAGE_SIZE
page_tables:
table_p4          rq 512
table_p3_ident    rq 512
table_p2_ident    rq 512*IDENTITY_MAP_2M_TABLES
table_p3_kernel   rq 512
table_p2_kernel   rq 512
table_p1_pool     rq 512*P1_POOL_PAGES
page_tables_end:

section '.reloc' fixups data discardable
