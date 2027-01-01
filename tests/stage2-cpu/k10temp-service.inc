; Use the identical fasm2-assembled service procedures installed in k10temp.sys.
; Only the ring transition is replaced by a direct call to the fixture driver.
include '../../user/common/k10temp.inc'
include '../../user/common/drivers.inc'
include '../../drivers/sensors/k10temp.inc'
assert k10temp_device+8 <= driver_bss+256

read_sensor:
        mov     edx,edi
        mov     rdi,rsi
        xor     eax,eax
        mov     ecx,AMD_THERMAL_SIZE/8
        rep stosq
        mov     rcx,rsi
        jmp     k10temp_snapshot

invoke_service:
        lea     rdi,[sensor_request]
        lea     rsi,[sensor_result]
        jmp     service_proc

check_k10_service:
        push    rbp
        mov     rbp,rsp
        and     rsp,-16
        ; A node with package limits but no die or CCD temperatures.
        mov     dword [snapshot_case],1
        mov     qword [sensor_request+DRIVER_REQUEST_INPUT_BYTES],4
        mov     dword [sensor_request+DRIVER_REQUEST_DATA],1
        call    invoke_service
        cmp     eax,K10TEMP_SIZE
        jne     failed
        lea     rsi,[sensor_result]
        lea     rdi,[expected_legacy]
        mov     ecx,K10TEMP_SIZE/4
        repe cmpsd
        jne     failed
        ; No input selects node zero even when a stale node number remains.
        ; Missing channels must not retain the previous node's limits.
        mov     dword [snapshot_case],2
        call    detect_amd
        test    eax,eax
        jnz     failed
        mov     qword [sensor_request+DRIVER_REQUEST_INPUT_BYTES],0
        call    invoke_service
        cmp     eax,K10TEMP_SIZE
        jne     failed
        lea     rsi,[sensor_result]
        lea     rdi,[expected_zen]
        mov     ecx,K10TEMP_SIZE/4
        repe cmpsd
        jne     failed
        mov     dword [snapshot_case],4
        mov     qword [sensor_request+DRIVER_REQUEST_INPUT_BYTES],4
        call    invoke_service
        cmp     eax,-7
        jne     failed
        mov     dword [sensor_request+DRIVER_REQUEST_DATA],AMD_THERMAL_NODES
        call    invoke_service
        cmp     eax,-1
        jne     failed
        mov     dword [sensor_request+DRIVER_REQUEST_DATA],0
        mov     dword [sensor_request+DRIVER_REQUEST_INPUT_BYTES+4],1
        call    invoke_service
        cmp     eax,-1
        jne     failed
        mov     qword [sensor_request+DRIVER_REQUEST_INPUT_BYTES],0
        mov     dword [sensor_request+DRIVER_REQUEST_OUTPUT_BYTES+4],1
        call    invoke_service
        cmp     eax,-1
        jne     failed
        mov     dword [sensor_request+DRIVER_REQUEST_OUTPUT_BYTES+4],0
        mov     dword [sensor_request+DRIVER_REQUEST_CODE+4],1
        call    invoke_service
        cmp     eax,-1
        jne     failed
        lea     rsi,[sensor_result]
        lea     rdi,[expected_zen]
        mov     ecx,K10TEMP_SIZE/4
        repe cmpsd
        jne     failed
        cmp     dword [sensor_result+K10TEMP_SIZE],0x12345678
        jne     failed
        mov     rsp,rbp
        pop     rbp
        ret

expected_legacy dd 42125,-1,8 dup (-1),70000,82000,78500
expected_zen dd 70000,50000,6000,-1,-1000,5 dup (-1),-1,-1,-1
