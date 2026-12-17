; SYS_SYSTEM / SYSTEM_BATTERY. RSI = zero-based battery slot, RDX = record.
; Slot zero also returns AC source when there are no batteries. All fields
; are u32. Unknown values are -1, including unsupported firmware methods.
SYSTEM_BATTERY = 128
BATTERY_SLOTS = 8
BATTERY_COUNT = 0
BATTERY_AC = 4                  ; 0 offline, 1 online
BATTERY_PRESENT = 8
BATTERY_STATE = 12             ; discharge 1, charge 2, critical 4
BATTERY_PERCENT = 16
BATTERY_MINUTES = 20           ; estimated time to empty while discharging
BATTERY_REMAINING = 24
BATTERY_FULL = 28
BATTERY_RATE = 32
BATTERY_VOLTAGE = 36           ; mV
BATTERY_UNIT = 40              ; 0 mWh/mW, 1 mAh/mA
BATTERY_DESIGN = 44
BATTERY_WARNING = 48
BATTERY_LOW = 52
BATTERY_BYTES = 56
