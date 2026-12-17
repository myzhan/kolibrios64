; Central directory record shared by Unz, MiniUnz and KFar.
virtual at 0
        member_offset rd 1
        member_packed rd 1
        member_size   rd 1
        member_crc    rd 1
        member_flags  rw 1
        member_method rw 1
        member_length rw 1
        member_path_length rw 1
        member_mode   rw 1
        member_dir    db 1
        member_selected db 1
        member_zip64  db 1
        member_dos    rd 1
        member_name   rb PATH_BYTES
        member_path   rb PATH_BYTES
        align 8
        MEMBER_BYTES = $
end virtual
