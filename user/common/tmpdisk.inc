; SYS_SYSTEM operation 73. Only live temporary IDs appear in LIST.
SYSTEM_TMPDISK = 73
TMPDISK_LIST = 0                 ; RAX = bitmask of /tmp0/ through /tmp9/
TMPDISK_INFO = 1                 ; RDX = ID, RAX = logical MiB or error
TMPDISK_CREATE = 2               ; RDX = ID, R10 = logical MiB
TMPDISK_REMOVE = 3               ; RDX = ID, returns EBUSY while in use
TMPDISK_CREATE_SECTORS = 4       ; RDX = ID, R10 = exact count of 512-byte sectors
TMPDISK_INFO_SECTORS = 5         ; RDX = ID, RAX = sector count or error
TMPDISK_MIN_MIB = 33
TMPDISK_MAX_MIB = 1024
TMPDISK_SECTORS_MIB = 2048
TMPDISK_MIN_SECTORS = TMPDISK_MIN_MIB*TMPDISK_SECTORS_MIB
