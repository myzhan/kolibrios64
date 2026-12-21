include '../common/hot-angles.inc'
RECORD_SIZE = HOT_ANGLES_WIDE_BYTES
SETTINGS_OPERATION = SYSTEM_HOT_ANGLES
SETTINGS_WRITE = HOT_ANGLES_WRITE_WIDE
parse_settings equ parse_angles
include '../common/import-settings.inc'
source_path db '/SYS/SETTINGS/HA.CFG',0
native_path db '/SETTINGS/HA64.CFG',0
ha_bss = import_bss
include 'core.inc'
