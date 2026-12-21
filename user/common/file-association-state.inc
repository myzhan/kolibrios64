ASSOC_INI_CAP = 8192
ASSOC_PATH_BYTES = 4096          ; handler names and configuration values
ASSOC_DOCUMENT_BYTES = 4096    ; native process argument page
ASSOC_LIMIT = 12
ASSOC_CHAIN_LIMIT = 8
ASSOC_EXT_BYTES = 32

macro association_storage
        assoc_ini       rb ASSOC_INI_CAP
        assoc_entries   rb ASSOC_LIMIT * ASSOC_PATH_BYTES
        assoc_ext       rb ASSOC_EXT_BYTES
        assoc_ref       rb ASSOC_PATH_BYTES
        assoc_section   rb ASSOC_PATH_BYTES
        assoc_ini_path  rq 1
        assoc_ini_size  rd 1
        assoc_count     rd 1
end macro
