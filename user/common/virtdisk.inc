; Native file-backed raw disk service, SYS_SYSTEM operation 74.
SYSTEM_VIRTDISK = 74
VIRTDISK_LIST = 0         ; RAX = bitmask of attached image IDs
VIRTDISK_INFO = 1         ; RDX = ID, RAX = 512-byte sectors, RDX = 0 RO / 1 RW
VIRTDISK_ATTACH = 2       ; RDX = path, R10 bit 0 requests RW, bit 1 requires ISO
VIRTDISK_DETACH = 3       ; RDX = ID
VIRTDISK_VOLUMES = 4      ; RAX = bitmask of volumes (4 adjacent bits per ID)
VIRTDISK_PATH_BYTES = 128
VIRTDISK_PATH = 5         ; RDX = ID, R10 = writable 128-byte path buffer
