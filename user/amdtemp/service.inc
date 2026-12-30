sensor_path db '/kolibrios/drivers/sensors/k10temp.sys',0

open_sensor:
        lea     rsi,[driver_path]
        cmp     byte [rsi],0
        jne     .load
        lea     rsi,[sensor_path]
.load:
        xor     edx,edx
        mov     edi,SYSTEM_DRIVER_LOAD_PATH
        mov     eax,SYS_SYSTEM
        syscall
        mov     [sensor_io+DRIVER_IO_HANDLE],rax
        ret

; EDX = hardware node. Node zero uses the original no-input request.
read_temperature:
        mov     [selected_node],edx
        xor     eax,eax
        test    edx,edx
        jz      .input
        lea     rax,[selected_node]
        mov     edx,4
.input:
        mov     [sensor_io+DRIVER_IO_INPUT],rax
        mov     [sensor_io+DRIVER_IO_INPUT_BYTES],rdx
        mov     qword [sensor_io+DRIVER_IO_CODE],K10TEMP_READ
        lea     rax,[record]
        mov     [sensor_io+DRIVER_IO_OUTPUT],rax
        mov     qword [sensor_io+DRIVER_IO_OUTPUT_BYTES],K10TEMP_SIZE
        push    rbx
        mov     ebx,4
.retry:
        mov     rax,[sensor_io+DRIVER_IO_HANDLE]
        test    rax,rax
        js      .out
        lea     rsi,[sensor_io]
        mov     edi,SYSTEM_DRIVER_CONTROL
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jz      .size
        dec     ebx
        jz      .out
        cmp     rax,-3
        jne     .busy
        call    open_sensor
        jmp     .retry
.busy:
        cmp     rax,-12
        jne     .out
        mov     esi,1
        mov     edi,PROC_SLEEP
        mov     eax,SYS_PROCESS
        syscall
        jmp     .retry
.size:
        cmp     rdx,K10TEMP_SIZE
        je      .out
        mov     rax,-1
.out:
        pop     rbx
        ret
