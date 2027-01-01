; K64 supplies service registration and the request/reply loop.
include '../service.inc'
assert DRIVER_REQUEST_CODE = 8 & DRIVER_REQUEST_INPUT_BYTES = 16
assert DRIVER_REQUEST_OUTPUT_BYTES = 24 & DRIVER_REQUEST_DATA = 32
service_name db 'test_drv',0
include 'test_drv.inc'
