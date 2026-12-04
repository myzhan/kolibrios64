;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; FS-v1 M2 mutable data region. Every byte is a real zero byte in the
;; image (db dup, never rb): the loader copies the file, there is no
;; .bss clear pass. The region starts page aligned (the code before it
;; is padded by the foundation layout) and ends page aligned through
;; the tail padding below, so the foundation can map it RW/NX as whole
;; pages without dragging instructions in. Nothing may follow it.
;;
;; Runtime keeps one sector from the selected FAT. The diagnostic build
;; keeps the full FAT along with the fixed self test evidence buffers.
;;

align 4096
fs_data_start:

; mount state and the published geometry, one qword each
fs_ready:            dq 0           ; +0    1 after a successful fs_init
fs_spc:              dq 0           ; +8    sectors per cluster
fs_reserved:         dq 0           ; +16   reserved sectors
fs_nfats:            dq 0           ; +24   FAT copies
fs_spf:              dq 0           ; +32   sectors per FAT
fs_root_cluster:     dq 0           ; +40   first root cluster
fs_current_fat_lba:  dq 0           ; +48   first active FAT LBA
fs_total:            dq 0           ; +56   total sectors
fs_clusters:         dq 0           ; +64   data cluster count
fs_fat_lba:          dq 0           ; +72   first FAT LBA
fs_root_lba:         dq 0           ; +80   first root cluster LBA
fs_data_lba:         dq 0           ; +88   cluster 2 LBA
if defined K64_RUNTIME
fs_info_lba:         dq 0
fs_backup_info_lba:  dq 0
fs_iso_blocks:       dd 0
fs_iso_joliet:       dd 0
fs_iso_root_size:    dq 0
end if

; the single sector direct mapped cache bookkeeping
fs_sec_tag:          dq 0           ; +96   cached LBA
fs_sec_valid:        dq 0           ; +104  cache armed

; self test evidence counters
fs_test_mask:        dq 0           ; +112  leg failure bits
fs_test_reads:       dq 0           ; +120  completed sector fetches
fs_test_big_present: dq 0           ; +128  BIG.BIN probe verdict

; the static eight slot fd table, FS_FD_SIZE bytes per slot
fs_fd_table:         db FS_MAX_FDS * FS_FD_SIZE dup 0        ; +136

; path resolution scratch: the matched raw entry and the 8.3 name
fs_ent_buf:          db FS_ENTRY_SIZE dup 0                  ; +648
fs_name_buf:         db 16 dup 0                             ; +680

; the boot sector staging buffer of fs_init
fs_bpb_buf:          db FS_SECTOR_SIZE dup 0                 ; +696

; the single sector cache payload
fs_sec_cache:        db FS_SECTOR_SIZE dup 0                 ; +1208

; self test evidence buffers, the QEMU judge reads these byte for byte
fs_test_ibm_buf:     db 512 dup 0                            ; +1720
fs_test_tetris_buf:  db 512 dup 0                            ; +2232
fs_test_big_buf:     db 9216 dup 0                           ; +2744
fs_test_scratch:     db 512 dup 0                            ; +11960
fs_test_dirents:     db 96 dup 0                             ; +12472
fs_test_stat:        db FS_STAT_SIZE dup 0                   ; +12568

; runtime FAT window or page-aligned diagnostic FAT storage
align 4096
if defined K64_RUNTIME
fs_fat_sector_tag:   dq -1
fs_fat_window:       db FS_SECTOR_SIZE dup 0
fs_active_volume:    dd -1
fs_volume_count:     dd 0
fs_volume_publish_count: dd 0
fs_sdhci_generation: dq 0
fs_volume_medium:    db FS_VOLUME_SLOTS dup 0
align 8
fs_volume_geometry:  db FS_VOLUME_SLOTS * FS_VOLUME_GEOMETRY dup 0
align 8
fs_gpt_header:       db FS_SECTOR_SIZE dup 0
fs_gpt_entries:      db FS_GPT_MAX_BYTES dup 0
fs_iso_buffer:       db ISO_BLOCK dup 0
fs_iso_utf8:         db (UTF8_DIRENT_SIZE-UTF8_DIRENT_NAME) dup 0
fs_iso_cached:       dq -1
fs_iso_bytes:        dq 0
fs_iso_identifier:   db 255 dup 0
fs_iso_tree_frames:  db (ISO_COPY_DEPTH+1)*ISO_TREE_FRAME dup 0
fs_volume_failed:    db FS_VOLUME_SLOTS dup 0
fs_volume_hints_clear: db FS_VOLUME_SLOTS dup 0
fs_volume_scan:      dd FS_VOLUME_SLOTS dup 2
tmpdisk_present:     dd 0
fs_lfn_units:        dw (FS_PATH_MAX + FS_LFN_SLOT_UNITS) dup 0
fs_lfn_slots:        db 0
fs_lfn_next:         db FS_LFN_INACTIVE
fs_lfn_sum:          db 0
fs_lfn_disk_slots:   db 0
fs_lfn_disk_units:   dw (FS_LFN_MAX_SLOTS * FS_LFN_SLOT_UNITS) dup 0
fs_entry_lfn_count:  db 0
fs_entry_lfn_matched: db 0
fs_entry_lfn_slots:  dq (FS_LFN_MAX_SLOTS * 2) dup 0
fs_rename_old_slots: dq (FS_LFN_MAX_SLOTS * 2) dup 0
fs_move_parent_lba:  dq 0
fs_move_parent_old:  db FS_ENTRY_SIZE dup 0
fs_move_parent_new:  db FS_ENTRY_SIZE dup 0
fs_write_lfn_count:  db 0
fs_write_lfn_slots:  dq ((FS_LFN_MAX_SLOTS + 1) * 2) dup 0
fs_write_end_lba:    dq 0
fs_write_end_offset: dq 0
fs_write_consumes_end: db 0
fs_lfn_write_slot:    db FS_ENTRY_SIZE dup 0
fs_free_lba:         dq 0
fs_free_offset:      dq 0
fs_free_next_lba:    dq 0
fs_entry_lba:        dq 0
fs_entry_offset:     dq 0
fs_dir_tail:         dq 0
fs_parent:           dq 0
fs_dir_items:        dd 0
fs_write_failed:     db 0
fs_parent_path:      db FS_PATH_MAX dup 0
fs_system_dir:       db "0:/kolibrios",0
                     db FS_PATH_MAX-($-fs_system_dir) dup 0
fs_aux_path:         db FS_PATH_MAX dup 0
fs_aux_stat:         db FS_STAT_SIZE dup 0
fs_mutation_path:    db FS_PATH_MAX dup 0
fs_write_name:       db 11 dup 0
fs_write_entry:      db FS_ENTRY_SIZE dup 0
fs_write_sector:     db FS_SECTOR_SIZE dup 0
fs_copy_sector:      db FS_SECTOR_SIZE dup 0
fs_tree_source:      dd 0
fs_tree_target:      dd 0
fs_tree_frames:      dq 0
fs_tree_log:         dq 0
fs_tree_mode:        db 0
fs_tree_source_slot: dq 0, 0
fs_tree_source_lfns: db 0
fs_tree_seen:        dq 0
fs_tree_dots:        db 2 * FS_ENTRY_SIZE dup 0
fs_tree_end_slot:    db FS_ENTRY_SIZE dup 0
else
fs_fat_cache:        db FS_FAT_CACHE_SECTORS * FS_SECTOR_SIZE dup 0
fs_frozen_data_end = fs_data_end
end if

; tail padding, emitted as data so the file keeps every zero byte
        db (FS_PAGE_SIZE - (($ - fs_data_start) and (FS_PAGE_SIZE-1))) and (FS_PAGE_SIZE-1) dup 0
fs_data_end:

if (fs_data_end - fs_data_start) mod FS_PAGE_SIZE
        display "fs data block is not page aligned", 13, 10
        err
end if
if ~ defined K64_RUNTIME
if (fs_fat_cache - fs_data_start) mod FS_PAGE_SIZE
        display "FAT cache is not page aligned", 13, 10
        err
end if
if fs_fat_cache - fs_data_start <> 4 * FS_PAGE_SIZE
        display "FAT cache must start at the second 16 KiB boundary", 13, 10
        err
end if
if fs_frozen_data_end - fs_data_start <> (4 * FS_PAGE_SIZE + FS_FAT_CACHE_SECTORS * FS_SECTOR_SIZE)
        display "fs data budget changed from the frozen 32 KiB", 13, 10
        err
end if
end if
