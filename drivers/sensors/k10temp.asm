; drivers/sensors/k10temp/k10temp.c service ABI. Privileged PCI and SMN
; access stays in kernel/drivers/sensors, including model-specific offsets.
define DRIVER_INIT detect_amd
include '../service.inc'
include '../../user/common/amd-thermal.inc'
include '../../user/common/k10temp.inc'
virtual at driver_bss
snapshot rb AMD_THERMAL_SIZE
end virtual
service_name db 'k10temp',0

read_sensor:
        lea     rsi,[snapshot]
        mov     edi,SYSTEM_AMD_THERMAL
        mov     eax,SYS_SYSTEM
        syscall
        ret

detect_amd:
        push    rbx
        xor     ebx,ebx
.next:
        mov     edx,ebx
        call    read_sensor
        test    eax,eax
        jz      .found
        inc     ebx
        cmp     ebx,AMD_THERMAL_NODES
        jb      .next
.found:
        pop     rbx
        ret

service_proc:
        mov     eax,-1
        cmp     qword [rdi+DRIVER_REQUEST_CODE],K10TEMP_READ
        jne     .out
        cmp     qword [rdi+DRIVER_REQUEST_OUTPUT_BYTES],K10TEMP_SIZE
        jne     .out
        xor     edx,edx
        cmp     qword [rdi+DRIVER_REQUEST_INPUT_BYTES],0
        je      .read
        cmp     qword [rdi+DRIVER_REQUEST_INPUT_BYTES],4
        jne     .out
        mov     edx,[rdi+DRIVER_REQUEST_DATA]
        cmp     edx,AMD_THERMAL_NODES
        jae     .out
.read:
        push    rbx
        mov     rbx,rsi
        call    read_sensor
        test    eax,eax
        jnz     .missing
        mov     rdi,rbx
        mov     eax,-1
        mov     ecx,K10TEMP_SIZE/4
        rep stosd
        lea     rsi,[snapshot]
        mov     eax,[rsi+AMD_THERMAL_TCTL]
        mov     [rbx+K10TEMP_TCTL],eax
        mov     edx,[rsi+AMD_THERMAL_FLAGS]
        test    edx,AMD_THERMAL_HAVE_DIE
        jz      .maximum
        mov     eax,[rsi+AMD_THERMAL_TDIE]
        mov     [rbx+K10TEMP_TDIE],eax
.maximum:
        test    edx,AMD_THERMAL_HAVE_MAX
        jz      .critical
        mov     eax,[rsi+AMD_THERMAL_MAX]
        mov     [rbx+K10TEMP_MAX],eax
.critical:
        test    edx,AMD_THERMAL_HAVE_CRIT
        jz      .ccds
        mov     rax,[rsi+AMD_THERMAL_CRIT]
        mov     [rbx+K10TEMP_CRIT],rax
.ccds:
        xor     ecx,ecx
.next:
        bt      dword [rsi+AMD_THERMAL_CCD_MASK],ecx
        jnc     .skip
        mov     eax,[rsi+AMD_THERMAL_CCD+rcx*4]
        mov     [rbx+K10TEMP_CCD+rcx*4],eax
.skip:
        inc     ecx
        cmp     ecx,AMD_THERMAL_CCD_COUNT
        jb      .next
        mov     eax,K10TEMP_SIZE
        pop     rbx
.out:
        ret
.missing:
        mov     eax,-7
        pop     rbx
        ret
