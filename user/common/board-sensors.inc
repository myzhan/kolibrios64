; SYS_SYSTEM, RSI writable record, RDX record capacity.
; RAX status. Records report signed mC, RPM and ADC-pin mV.
SYSTEM_BOARD_SENSORS = 114
BOARD_SENSOR_ID = 0
BOARD_SENSOR_REVISION = 4
BOARD_SENSOR_TEMP = 8
BOARD_SENSOR_FAN = 20
BOARD_SENSOR_VOLT = 32
BOARD_SENSOR_SIZE = 72
BOARD_SENSOR_MISSING = 0x80000000
; The original 72-byte prefix stays stable. A caller providing the
; extended capacity receives the additional channels and a reserved dword.
BOARD_SENSOR_FAN_EXT = 72       ; fan4, fan5
BOARD_SENSOR_VOLT_EXT = 80      ; in9
BOARD_SENSOR_EXT_SIZE = 88
BOARD_SENSOR_VOLT_LAST = 88     ; eleventh voltage
BOARD_SENSOR_FULL_SIZE = 96
BOARD_SENSOR_ID_UGURU = 0x10000
