; SYS_SYSTEM operation 73. Only live temporary IDs appear in LIST.
SYSTEM_TMPDISK = 73
TMPDISK_LIST = 0                 ; RAX = bitmask of /tmp0/ through /tmp9/
TMPDISK_INFO = 1                 ; RDX = ID, RAX = logical MiB or error
TMPDISK_CREATE = 2               ; RDX = ID, R10 = logical MiB
TMPDISK_REMOVE = 3               ; RDX = ID, returns EBUSY while in use
