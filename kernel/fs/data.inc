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
fs_iso_volume_desc:  dq 0
fs_ext_base:         dq 0
fs_ext_blocks:       dq 0
fs_ext_inodes:       dd 0
fs_ext_inodes_group: dd 0
fs_ext_inode_size:   dd 0
fs_ext_ro_features:  dd 0
fs_ext_block_size:   dd 0
fs_ext_desc_size:    dd 0
fs_ext_desc_block:   dd 0
fs_ext_features:     dd 0
fs_ext_csum_seed:    dd 0
fs_ext_can_overwrite: dd 0
fs_exfat_active:     dd 0
fs_exfat_cluster_shift: dd 0
fs_exfat_root_bytes: dq 0
fs_exfat_base:       dq 0
fs_exfat_writable:   dq 0
fs_ntfs_active:      dd 0
fs_ntfs_cluster_shift: dd 0
fs_ntfs_record_bytes: dd 0
fs_ntfs_index_bytes: dd 0
fs_ntfs_base:        dq 0
fs_ntfs_mft_offset:  dq 0
fs_ntfs_mirror_offset: dq 0
fs_ntfs_writable:    dq 0
fs_xfs_version:      dd 0
fs_xfs_block_shift:  dd 0
fs_xfs_ag_blocks:    dd 0
fs_xfs_ag_shift:     dd 0
fs_xfs_inode_shift:  dd 0
fs_xfs_inop_shift:   dd 0
fs_xfs_dir_shift:    dd 0
fs_xfs_filetype:     dd 0
fs_xfs_base:         dq 0
fs_xfs_uuid:         dq 0,0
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
fs_volume_device:    dd FS_MAX_VOLUMES dup 0
fs_volume_removable: dd 0              ; retains type while the slot is vacant
fs_volume_publish_count: dd 0
fs_media_generation: dq 0
fs_volume_medium:    db FS_VOLUME_SLOTS dup 0
align 8
fs_volume_geometry:  db FS_VOLUME_SLOTS * FS_VOLUME_GEOMETRY dup 0
align 8
fs_gpt_header:       db FS_SECTOR_SIZE dup 0
fs_gpt_entries:      db FS_GPT_MAX_BYTES dup 0
fs_ext_size:         dq 0
fs_ext_inode_location: dq 0
fs_ext_dir_index:    dq 0
fs_ext_dir_inode:    dd 0
fs_ext_name_size:    dd 0
fs_ext_pointer:      dd 0
fs_ext_inode_seed:   dd 0
fs_ext_desc:         db 4096 dup 0
fs_ext_inode:        db 4096 dup 0
fs_ext_name:         db 256 dup 0
fs_ext_saved_name:   db 256 dup 0
fs_ext_link_path:    db 2*FS_PATH_MAX dup 0
fs_ext_super_buf:    db 2*FS_SECTOR_SIZE dup 0
align 8
fs_jbd_pages:        dq 0
fs_jbd_pending:      dq 0
fs_jbd_super_block:  dq 0
fs_jbd_page_used:    dd 0
fs_jbd_features:     dd 0
fs_jbd_compat:       dd 0
fs_jbd_crc_v1:       dd 0
fs_jbd_length:       dd 0
fs_jbd_first:        dd 0
fs_jbd_cursor:       dd 0
fs_jbd_head:         dd 0
fs_jbd_remaining:    dd 0
fs_jbd_sequence:     dd 0
fs_jbd_transaction:  dd 0
fs_jbd_seed:         dd 0
fs_jbd_tag_size:     dd 0
fs_jbd_header_limit: dd 0
align 8
fs_jbd_hash:         dq JBD_BUCKETS dup 0
fs_jbd_super:        db 4096 dup 0
fs_jbd_header:       db 4096 dup 0
fs_jbd_data:         db 4096 dup 0
fs_jbd_home_super:   db 4096 dup 0
fs_ext_tree:         db 4096 dup 0
fs_ext_extent_nodes: dq 6 dup 0
fs_ext_extent_slots: dw 6 dup 0
fs_ext_extent_full:  db 6 dup 0
fs_ext_extent_key:   dd 0
fs_ext_htree_path:    dd 3 dup 0
fs_ext_htree_slots:   dw 3 dup 0
fs_ext_htree_full:    db 3 dup 0
fs_ext_htree_levels:  db 0
fs_ext_htree_version: db 0
fs_ext_htree_hash:    dd 0
fs_ext_htree_leaf:    dd 0
fs_ext_htree_map:     db 4096 dup 0
fs_ext_htree_left:    db 4096 dup 0
fs_ext_htree_right:   db 4096 dup 0
fs_ext_dir_data:     db 4096 dup 0
fs_ext_alloc_desc:   dq 0
fs_ext_alloc_bitmap: dq 0
fs_ext_alloc_group:  dd 0
fs_ext_alloc_bit:    dd 0
fs_ext_alloc_bitmap_data: db 4096 dup 0
fs_ext_alloc_data:   db 4096 dup 0
fs_ext_new_inode:    dq 0               ; on-disk byte offset
fs_ext_create_dir:   dq 0               ; directory block byte offset
fs_ext_parent_path:  db FS_PATH_MAX dup 0
fs_ext_rename_dir:   db 4096 dup 0
fs_ext_rename_dotdot: db 4096 dup 0
fs_ext_delete_buckets: dq 0
fs_ext_delete_log:     dq 0
fs_ext_namespace_dirty: db 0
fs_ext_new_number:   dd 0
fs_ext_dir_slot:     dd 0
fs_ext_dir_slot_len: dd 0
fs_ext_dir_previous: dd 0               ; bytes retained by the preceding entry
fs_ro_copy_buffer:   db FS_RO_COPY_CHUNK dup 0
fs_ntfs_boot:        db 512 dup 0
fs_ntfs_mft_ready:   db 0
fs_ntfs_mft_mirror_used: db 0
fs_ntfs_mft_head:    dq 0
fs_ntfs_mft_tail:    dq 0
fs_ntfs_mft_vcns:    dq 0
fs_ntfs_mft_init:    dq 0
; Keep scratch buffers file-backed while emitting their zeros in bulk.
macro fs_zero_buffer length*
        rb length - 1
        db 0
end macro
fs_ntfs_mft_extent:  fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_mft:         fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_record:      fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_directory:   fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_index:       fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_live_node:   fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_live_dir:    dq 0
fs_ntfs_live_mask:   dq 0
fs_ntfs_live_window: dd 0
fs_ntfs_list_bytes:  dd 0
fs_ntfs_list_base:   dq 0
fs_ntfs_list_record: dq 0
fs_ntfs_attr_list:   fs_zero_buffer NTFS_MAX_ATTRIBUTE_LIST
fs_ntfs_selected_ref: dq 0
fs_ntfs_log_page:    fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_bitmap_window: db NTFS_BITMAP_WINDOW dup 0
fs_ntfs_resize_record: fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_replaced_record: fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_replaced_pairs: fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_resize_index: fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_resize_spans: db (NTFS_INDEX_MAX_SPANS*NTFS_INDEX_SPAN_BYTES) dup 0
fs_ntfs_resize_index_plan: dq 0
fs_ntfs_resize_pairs: fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_resize_payload: fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_split_entries:  fs_zero_buffer (NTFS_MAX_RECORD+1024)
fs_ntfs_split_parent:   fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_split_mapping:  fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_split_bridge:   fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_split_bitmap_before: fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_split_bitmap_after:  fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_split_new_extents: fs_zero_buffer NTFS_SPLIT_EXTENT_ARENA_BYTES
fs_ntfs_split_list_record: fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_split_list_mapping: fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_split_list_payload: fs_zero_buffer NTFS_MAX_ATTRIBUTE_LIST
fs_ntfs_split_list_pairs: dq 0
fs_ntfs_split_list_retired: dq 0
fs_ntfs_split_next_free_lcn: dq 0
fs_ntfs_split_extent_refs: dq (NTFS_SPLIT_EXTENT_ARENA_BYTES/512) dup 0
fs_ntfs_split_extent_count: dd 0
fs_ntfs_split_indexed_ref: dq 0
fs_ntfs_split_next_vcn: dq 0
fs_ntfs_split_previous_lcn: dq 0
fs_ntfs_split_tail_owner: dq 0
fs_ntfs_split_tail_terminator: dd 0
fs_ntfs_split_tail_instance: dw 0
fs_ntfs_split_pending: db 0
fs_ntfs_split_branch:   fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_insert_dir_owner: dq 0
fs_ntfs_insert_root_buffer: dq 0
fs_ntfs_insert_root_owner: dq 0
fs_ntfs_insert_alloc_owner: dq 0
fs_ntfs_insert_bitmap_owner: dq 0
fs_ntfs_insert_root_instance: dw 0
fs_ntfs_insert_alloc_instance: dw 0
fs_ntfs_insert_bitmap_instance: dw 0
fs_ntfs_insert_ancestors: dd 0
fs_ntfs_insert_path:     db (NTFS_INDEX_MAX_DEPTH*NTFS_INDEX_PATH_ENTRY) dup 0
fs_ntfs_split_slots:     dq (2*NTFS_INDEX_MAX_DEPTH+1) dup 0
fs_ntfs_cow_entries:     fs_zero_buffer (NTFS_MAX_RECORD+1024)
fs_ntfs_cow_pivot:       db 608 dup 0
fs_ntfs_delete_key:      db 608 dup 0
fs_ntfs_parent_name:     db (66+2*FS_LFN_MAX_UNITS) dup 0
fs_ntfs_empty_slots:     dd NTFS_INDEX_MAX_DEPTH dup 0
fs_ntfs_cow_branch_tail: dq 0
fs_ntfs_cow_slot_count:  dd 0
fs_ntfs_data_first:  fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_data_extent: fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_index_root_record: fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_index_alloc_record: fs_zero_buffer NTFS_MAX_RECORD
fs_ntfs_index_bitmap_record: fs_zero_buffer NTFS_MAX_RECORD
fs_xfs_superblock:   fs_zero_buffer 4096
fs_xfs_inode:        fs_zero_buffer 2048
fs_xfs_dir:          fs_zero_buffer 65536
fs_xfs_dir_index:    fs_zero_buffer 65536
fs_xfs_btree:        fs_zero_buffer 65536
fs_xfs_inode_bytes:  dq 0
fs_xfs_inode_number: dq 0
fs_xfs_fork:         dq 0
fs_xfs_fork_bytes:   dd 0
fs_xfs_extent_count: dq 0
fs_xfs_lookup_name:  dq 0
fs_xfs_lookup_bytes: dq 0
fs_exfat_boot:       db 512 dup 0
fs_exfat_sector:     db 512 dup 0
fs_exfat_set:        db 8192 dup 0
fs_exfat_set_lbas:   dq 256 dup 0
fs_exfat_set_pos:    dq 0
fs_exfat_io_lba:     dq 0
fs_exfat_bitmap:     dq 0
fs_stream_name_length: dd 0
fs_stream_upcase_ready: db 0
fs_exfat_upcase_first: dq 0
fs_stream_object_id:  dq 0
fs_stream_object_bytes: dq 0
fs_stream_valid_bytes: dq 0
fs_exfat_upcase_disk: db 131072 dup 0
fs_stream_upcase:     dw 65536 dup 0
fs_stream_path_stack: db (FS_PATH_MAX/2)*16 dup 0
fs_stream_utf8:       db (UTF8_DIRENT_LONG_SIZE-UTF8_DIRENT_NAME) dup 0
fs_iso_buffer:       db ISO_BLOCK dup 0
fs_iso_utf8:         db (UTF8_DIRENT_LONG_SIZE-UTF8_DIRENT_NAME) dup 0
fs_iso_cached:       dq -1
fs_iso_bytes:        dq 0
fs_iso_identifier:   db 255 dup 0
fs_label_utf8:       db VOLUME_LABEL_BYTES dup 0
fs_label_units:      dw 11 dup 0
fs_label_lengths:    dd FS_VOLUME_SLOTS dup -1
fs_label_cache:      db FS_VOLUME_SLOTS * VOLUME_LABEL_BYTES dup 0
fs_ro_tree_frames:   db (FS_RO_COPY_DEPTH+1)*FS_RO_TREE_FRAME dup 0
fs_volume_failed:    db FS_VOLUME_SLOTS dup 0
fs_volume_hints_clear: db FS_VOLUME_SLOTS dup 0
fs_volume_scan:      dd FS_VOLUME_SLOTS dup 2
fs_space_cursor:      rq FS_VOLUME_SLOTS
fs_space_free:        rq FS_VOLUME_SLOTS
fs_exfat_scan_cluster: rd FS_VOLUME_SLOTS
fs_exfat_scan_ahead:   rd FS_VOLUME_SLOTS
tmpdisk_present:     dd 0
fs_lfn_units:        dw (FS_LFN_MAX_SLOTS * FS_LFN_SLOT_UNITS) dup 0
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
fs_alias_name:       db '/',0
                     db DIRECTORY_ALIAS_MAX dup 0
        align 8
fs_alias_path:       db FS_PATH_MAX dup 0
fs_aux_path:         db FS_PATH_MAX dup 0
fs_aux_stat:         db FS_STAT_SIZE dup 0
fs_aux_retry:        dq 0
fs_mutation_path:    db FS_PATH_MAX dup 0
fs_write_name:       db 11 dup 0
fs_write_entry:      db FS_ENTRY_SIZE dup 0
fs_write_sector:     db FS_SECTOR_SIZE dup 0
fs_copy_sector:      db FS_SECTOR_SIZE dup 0
; Working copy during one serialized filesystem call. Suspended contexts
; and destination paths reside in their originating process slots.
fs_job_context:
fs_job_read_mask:    dd 0
fs_job_write_mask:   dd 0
fs_job_input_serial: dq 0
fs_job_output_serial:dq 0
fs_job_media:        dq 0
fs_job_source:       dd 0
fs_job_target:       dd 0
fs_job_seen:         dq 0
fs_job_slot:         dq 0,0
fs_job_lfn_slots:    dq (FS_LFN_MAX_SLOTS * 2) dup 0
fs_job_lfns:         db 0
fs_job_mode:         db 0
fs_job_frames:       dq 0
fs_job_log:          dq 0
fs_job_parent:       dq 0
fs_job_root:         dq 0
fs_job_entry:        dq 0
fs_job_record:       dq 0
fs_job_cluster:      dq 0
fs_job_remaining:    dq 0
fs_job_bytes:        dq 0
fs_job_budget:       dd 0
fs_job_running:      db 0
fs_job_lost:         db 0
fs_job_metadata:     db FS_ENTRY_SIZE dup 0
FS_JOB_CONTEXT_SIZE = $ - fs_job_context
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
