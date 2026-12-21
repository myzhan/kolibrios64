include '../common/dock.inc'
RECORD_SIZE = DOCK_WIDE_BYTES
SETTINGS_OPERATION = SYSTEM_DOCK
SETTINGS_WRITE = DOCK_WRITE_WIDE
parse_settings equ parse_dock
include '../common/import-settings.inc'
source_path db '/SYS/SETTINGS/DOCKY.INI',0
native_path db '/SETTINGS/DOCKY64.CFG',0
docky_bss = import_bss
include 'core.inc'
