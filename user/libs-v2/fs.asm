; Native version of programs/develop/libraries/libs_v2/fs.c.
use64
include '../common/library.inc'
include '../common/volumes.inc'
base = 0x100400000
org base
        dq LIBRARY_V3_MAGIC
        dd image_end-base,24,image_end-base,image_end-base+4096,0,code_start-base
        dd 0,0
        dd fs_execute-base,fs_execute_name-base
        dd fs_open-base,fs_open_name-base
        dd fs_read-base,fs_read_name-base
        dd fs_write-base,fs_write_name-base
        dd fs_copy-base,fs_copy_name-base
        dd fs_move-base,fs_move_name-base
        dd fs_remove-base,fs_remove_name-base
        dd fs_rename-base,fs_rename_name-base
        dd fs_get_size-base,fs_get_size_name-base
        dd fs_get_entries_count-base,fs_get_entries_count_name-base
        dd fs_get_dir_info-base,fs_get_dir_info_name-base
        dd fs_get_dir_position-base,fs_get_dir_position_name-base
        dd fs_get_file_name-base,fs_get_file_name_name-base
        dd fs_get_full_path-base,fs_get_full_path_name-base
        dd fs_make_dir-base,fs_make_dir_name-base
        dd fs_callback_copy-base,fs_callback_copy_name-base
        dd fs_callback_move-base,fs_callback_move_name-base
        dd fs_callback_remove-base,fs_callback_remove_name-base
        dd fs_pointer_callback_copy-base,fs_pointer_callback_copy_name-base
        dd fs_pointer_callback_move-base,fs_pointer_callback_move_name-base
        dd fs_pointer_callback_remove-base,fs_pointer_callback_remove_name-base
        dd fs_version-base,fs_version_name-base
        dd fs_free-base,fs_free_name-base
        dd fs_walk-base,fs_walk_name-base
fs_execute_name db 'fs.execute',0
fs_open_name db 'fs.open',0
fs_read_name db 'fs.read',0
fs_write_name db 'fs.write',0
fs_copy_name db 'fs.copy',0
fs_move_name db 'fs.move',0
fs_remove_name db 'fs.remove',0
fs_rename_name db 'fs.rename',0
fs_get_size_name db 'fs.get_size',0
fs_get_entries_count_name db 'fs.get_entries_count',0
fs_get_dir_info_name db 'fs.get_dir_info',0
fs_get_dir_position_name db 'fs.get_dir_position',0
fs_get_file_name_name db 'fs.get_file_name',0
fs_get_full_path_name db 'fs.get_full_path',0
fs_make_dir_name db 'fs.make_dir',0
fs_callback_copy_name db 'fs.callback_copy',0
fs_callback_move_name db 'fs.callback_move',0
fs_callback_remove_name db 'fs.callback_remove',0
fs_pointer_callback_copy_name db 'fs.pointer_callback_copy',0
fs_pointer_callback_move_name db 'fs.pointer_callback_move',0
fs_pointer_callback_remove_name db 'fs.pointer_callback_remove',0
fs_version_name db 'fs.version',0
fs_free_name db 'fs.free',0
fs_walk_name db 'fs.walk',0
code_start:
fs_version db 'Ver. 1.3, Author:Pavel Yakovlev, http://vk.com/pavelyakov39',0
include '../inputbox/native.inc'
fs_generation:
        mov     edi,VOLUMES_SNAPSHOT
        mov     eax,SYS_VOLUMES
        syscall
        mov     rax,r9
        ret
fs_mutate:
        mov     r8,rcx
        bts     rdi,MUTATE_CHECK_MEDIA_BIT
        xor     r10d,r10d
        mov     eax,11
        syscall
        ret
include 'fs.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES
