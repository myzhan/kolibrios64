;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; Boot contract shared by the UEFI loader (boot/bootx64.asm) and the
;; 64-bit kernel (kernel64.asm). Both sides include this file, so the
;; KERNEL64 file header and the BootInfo structure are defined once.
;;
;; Handover rules:
;;  - the kernel image (header included) is loaded contiguously and mapped
;;    at VIRT_KERNEL_BASE, so the kernel runs at link time addresses;
;;  - the kernel stack directly follows the image and is mapped the same way;
;;  - the kernel entry point is called with RCX = physical address of
;;    K64BOOTINFO, which stays readable through the loader's temporary
;;    identity map. The entry point must switch RSP to the high half stack
;;    before using it;
;;  - boot services are already gone, so the loader must not be called back.
;;

; magic stored at the very beginning of KERNEL64.BIN
KERNEL64_MAGIC = 'KERNEL64'

; header at the very beginning of KERNEL64.BIN; at run time it is also the
; first bytes mapped at VIRT_KERNEL_BASE
struct KERNEL64_HEADER
        magic              dq ? ; 'KERNEL64', checked by the loader
        entry_point_offset dq ? ; k64_entry - VIRT_KERNEL_BASE
        stack_size         dq ? ; bytes of stack the kernel asks for, page aligned
        phys_start         dq ? ; filled by the loader: physical base of the image
        phys_end           dq ? ; filled by the loader: physical end of image+stack
ends

K64BOOTINFO_SIGNATURE = 'K64BOOTI'
K64BOOTINFO_VERSION   = 1

; The loader keeps a temporary identity map of the low 4 GiB alive across the
; CR3 switch, so every pointer handed over (K64BOOTINFO itself, the memory map
; copy, the loader code that jumps into the kernel) must stay below this limit.
K64_IDENTITY_MAP_LIMIT = 0x100000000
K64_BOOT_IMAGE_MAX = 0x4000000 ; kernel image and boot stack, 64 MiB

; Feature flags. A flag may only be set when the matching data is valid,
; so the loader always sets MEMORY_MAP and sets FRAMEBUFFER only when the
; GOP handover really captured a usable linear framebuffer.
K64BOOTINFO_FLAG_MEMORY_MAP  = 0x01
K64BOOTINFO_FLAG_FRAMEBUFFER = 0x02 ; GOP framebuffer captured before ExitBootServices
K64BOOTINFO_FLAG_RSDP        = 0x04 ; ACPI configuration table pointer is present
K64BOOTINFO_FLAG_INITRAMFS   = 0x08 ; FAT32 disk image copied by firmware
K64BOOTINFO_FLAG_EFI_RESET   = 0x10 ; physical-mode UEFI ResetSystem entry
K64BOOTINFO_FLAG_ABIT_BOARD  = 0x20 ; SMBIOS confirmed an Abit baseboard
K64BOOTINFO_FLAG_RAMDISK_SPLIT = 0x40 ; reserved qwords hold tail extent addresses
K64BOOTINFO_FLAG_KNOWN       = 0x7F
K64_RAMDISK_SPLIT_BYTES      = 36 * 1024 * 1024
K64_RAMDISK_CHUNK_BYTES = 4 * 1024 * 1024
; Image size selects the tail layout without changing BootInfo v1.
; Keep 4 MiB tails through 64 MiB and 8 MiB tails through 92 MiB.
K64_RAMDISK_SMALL_LIMIT = 64 * 1024 * 1024
K64_RAMDISK_LARGE_CHUNK = 8 * 1024 * 1024
K64_RAMDISK_LARGE_LIMIT = 92 * 1024 * 1024
K64_RAMDISK_EXTENDED_CHUNK = 16 * 1024 * 1024
K64_BOOT_RAMDISK_MAX         = 148 * 1024 * 1024

; Size of the UEFI EFI_MEMORY_DESCRIPTOR that memmap_addr points to:
; Type(4) Pad(4) PhysicalStart(8) VirtualStart(8) NumberOfPages(8)
; Attribute(8). The kernel only needs the stride here, the loader asserts that
; its own struct matches.
K64_MEMORY_DESCRIPTOR_SIZE = 40

; Versioned boot information, filled by the loader right before
; ExitBootServices. Unimplemented features are left as explicit zeros
; with their flag cleared, they are never faked.
; All addresses are physical unless stated otherwise.
struct K64BOOTINFO
        signature            dq ? ; K64BOOTINFO_SIGNATURE
        version              dd ? ; K64BOOTINFO_VERSION
        struct_size          dd ? ; sizeof.K64BOOTINFO, only grows with version
        flags                dq ? ; K64BOOTINFO_FLAG_*

        memmap_addr          dq ? ; physical address of the UEFI memory map copy
        memmap_size          dq ? ; size of that copy in bytes
        memmap_desc_size     dd ? ; size of a single EFI_MEMORY_DESCRIPTOR
        memmap_desc_version  dd ? ; descriptor version returned by GetMemoryMap
        memmap_desc_count    dq ? ; memmap_size / memmap_desc_size

        kernel_phys_start    dq ? ; physical base of the loaded image
        kernel_phys_end      dq ? ; physical end of image plus stack
        stack_phys_start     dq ? ; physical base of the kernel stack
        stack_phys_end       dq ? ; physical end of the kernel stack

        gop_framebuffer_addr dq ? ; physical base of the GOP linear framebuffer, zero without FLAG_FRAMEBUFFER
        gop_framebuffer_size dq ? ; framebuffer size in bytes, zero without the flag
        gop_width            dd ? ; horizontal resolution in pixels, zero without the flag
        gop_height           dd ? ; vertical resolution in pixels, zero without the flag
        gop_pixel_format     dd ? ; EFI_GRAPHICS_PIXEL_FORMAT as reported, never BltOnly, zero without the flag
        gop_pixels_per_line  dd ? ; scanline stride in pixels, zero without the flag

        rsdp_addr            dq ? ; optional physical ACPI root pointer
        initramfs_addr       dq ? ; optional page-aligned disk image
        initramfs_size       dq ? ; optional size in bytes

        efi_reset_system     dq ? ; optional runtime entry, never a boot service
        reserved             rq 7 ; up to seven 4 or 8 MiB tail extents with RAMDISK_SPLIT, unused slots zero
ends

; the layout above must stay 8-byte aligned and stable within the version
if sizeof.K64BOOTINFO mod 8
        display "K64BOOTINFO must stay 8-byte aligned", 13, 10
        err
end if
