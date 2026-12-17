use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

include '../../user/common/system.inc'
include '../../user/common/pci.inc'
include '../../user/common/file-write.inc'

TEST_BDF = 0x10 shl 3
TEST_ID = 0x00051b36
TEST_REGISTER = 0xe0
ROOT_PORT = 0x08 shl 3
OTHER_ROOT_PORT = 0x09 shl 3
AER_HEADER = 0x100
AER_CORRECTABLE_MASK = 0x114

virtual at 0x100600000
record rb PCI_RECORD_SIZE
ext_rows rb PCI_EXT_BATCH
end virtual

start:
        test    rdi,rdi
        jz      .basic
        cmp     dword [rdi],'ecam'
        jne     .basic
        call    check_ecam
        test    eax,eax
        jnz     .fail
        lea     rsi,[ecam_path]
        jmp     .report
.basic:
        lea     rsi,[record]
        xor     edx,edx
        mov     edi,SYSTEM_PCI_NEXT
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,PCI_ACCESS_DISABLED
        je      .disabled
        test    rax,rax
        jle     .fail
        mov     esi,dword [record+PCI_RECORD_BDF]
        mov     ebx,dword [record+PCI_RECORD_ID]

        xor     edx,edx
        mov     r10d,4
        call    config_read
        cmp     rax,rbx
        jne     .fail
        mov     edx,2
        mov     r10d,2
        call    config_read
        mov     ecx,ebx
        shr     ecx,16
        cmp     rax,rcx
        jne     .fail
        mov     edx,1
        mov     r10d,1
        call    config_read
        movzx   ecx,bh
        cmp     rax,rcx
        jne     .fail

        mov     edx,1
        mov     r10d,2
        call    config_read
        cmp     rax,-1
        jne     .fail
        mov     edx,256
        mov     r10d,1
        call    config_read
        cmp     rax,-6                  ; i440FX has no MCFG window
        jne     .fail
        xor     edx,edx
        mov     r10d,3
        call    config_read
        cmp     rax,-1
        jne     .fail
        mov     esi,PCI_BDF_END
        mov     r10d,4
        call    config_read
        cmp     rax,-1
        jne     .fail
        xor     edx,edx
        call    ext_caps
        cmp     rax,PCI_EXT_UNAVAILABLE
        jne     .fail
        mov     edx,PCI_BDF_END
        call    ext_caps
        cmp     rax,-1
        jne     .fail
        call    check_writes
        test    eax,eax
        jnz     .fail
        lea     rsi,[enabled_path]
        jmp     .report
.disabled:
        xor     edx,edx
        call    ext_caps
        cmp     rax,PCI_ACCESS_DISABLED
        jne     .fail
        xor     esi,esi
        xor     edx,edx
        mov     r10d,4
        call    config_read
        cmp     rax,PCI_ACCESS_DISABLED
        jne     .fail
        mov     esi,TEST_BDF
        mov     edx,TEST_REGISTER
        mov     r8d,0x12345678
        mov     r10d,4
        call    config_write
        cmp     rax,PCI_ACCESS_DISABLED
        jne     .fail
        lea     rsi,[disabled_path]
        jmp     .report
.fail:
        lea     rsi,[failed_path]
.report:
        lea     rdx,[marker]
        mov     r10d,2
        mov     edi,MUTATE_WRITE_FILE
        mov     eax,11
        syscall
        xor     edi,edi
        xor     eax,eax
        syscall

ext_caps:
        lea     rsi,[ext_rows]
        mov     edi,SYSTEM_PCI_EXT_CAPS
        mov     eax,SYS_SYSTEM
        syscall
        ret

config_read:
        mov     edi,SYSTEM_PCI_READ
        mov     eax,SYS_SYSTEM
        syscall
        ret

config_write:
        mov     edi,SYSTEM_PCI_WRITE
        mov     eax,SYS_SYSTEM
        syscall
        ret

check_writes:
        mov     esi,TEST_BDF
        xor     edx,edx
        mov     r10d,4
        call    config_read
        cmp     rax,TEST_ID
        jne     .fail
        mov     edx,TEST_REGISTER
        call    config_read
        mov     ebx,eax

        mov     r8d,0x12345678
        call    config_write
        test    rax,rax
        jnz     .restore_failed
        call    config_read
        cmp     rax,0x12345678
        jne     .restore_failed

        mov     edx,TEST_REGISTER+3
        mov     r10d,1
        mov     r8d,0xfeedbea7
        call    config_write
        test    rax,rax
        jnz     .restore_failed
        mov     edx,TEST_REGISTER
        mov     r10d,4
        call    config_read
        mov     ecx,0xa7345678
        cmp     rax,rcx
        jne     .restore_failed

        mov     edx,TEST_REGISTER+2
        mov     r10d,2
        mov     r8d,0xfeed55aa
        call    config_write
        test    rax,rax
        jnz     .restore_failed
        mov     edx,TEST_REGISTER
        mov     r10d,4
        call    config_read
        cmp     rax,0x55aa5678
        jne     .restore_failed

        mov     edx,TEST_REGISTER+1
        xor     r8d,r8d
        mov     r10d,2
        call    config_write
        cmp     rax,-1
        jne     .restore_failed
        mov     edx,4096
        mov     r10d,1
        call    config_write
        cmp     rax,-1
        jne     .restore_failed
        mov     edx,TEST_REGISTER
        mov     r10d,4
        call    config_read
        cmp     rax,0x55aa5678
        jne     .restore_failed

        call    .restore
        test    rax,rax
        jnz     .fail
        call    config_read
        cmp     rax,rbx
        jne     .fail
        xor     eax,eax
        ret
.restore_failed:
        call    .restore
.fail:
        mov     eax,1
        ret
.restore:
        mov     edx,TEST_REGISTER
        mov     r10d,4
        mov     r8d,ebx
        jmp     config_write

check_ecam:
        mov     esi,ROOT_PORT
        mov     edx,AER_HEADER
        mov     r10d,4
        call    config_read
        mov     r14,rax
        cmp     ax,1                   ; Advanced Error Reporting capability ID
        jne     .fail
        mov     r10d,2
        call    config_read
        cmp     rax,1
        jne     .fail
        inc     edx
        mov     r10d,1
        call    config_read
        test    rax,rax
        jnz     .fail

        mov     edx,OTHER_ROOT_PORT
        call    ext_caps
        test    rax,rax
        jle     .fail
        cmp     word [ext_rows+PCI_RES_BDF],OTHER_ROOT_PORT
        jne     .fail
        mov     edx,ROOT_PORT
        call    ext_caps
        test    rax,rax
        jle     .fail
        cmp     rax,PCI_EXT_MAX
        ja      .fail
        cmp     word [ext_rows+PCI_RES_BDF],ROOT_PORT
        jne     .fail
        cmp     byte [ext_rows+PCI_RES_KIND],PCI_RES_EXT
        jne     .fail
        cmp     word [ext_rows+PCI_EXT_OFFSET],AER_HEADER
        jne     .fail
        cmp     dword [ext_rows+PCI_EXT_HEADER],r14d
        jne     .fail
        test    byte [ext_rows+PCI_RES_FLAGS],PCI_CAP_HAS_DATA
        jz      .fail
        mov     esi,ROOT_PORT
        mov     edx,AER_CORRECTABLE_MASK
        mov     r10d,4
        call    config_read
        test    rax,rax
        js      .fail
        mov     ebx,eax
        mov     esi,OTHER_ROOT_PORT
        mov     edx,AER_HEADER
        call    config_read
        cmp     ax,1
        jne     .fail
        mov     edx,AER_CORRECTABLE_MASK
        call    config_read
        test    rax,rax
        js      .fail
        mov     r12d,eax
        mov     r13d,1
.width:
        mov     esi,ROOT_PORT
        mov     r10d,r13d
        mov     r8d,ebx
        xor     r8d,1                  ; toggle the Receiver Error mask only
        call    config_write
        test    rax,rax
        jnz     .restore_failed
        mov     esi,OTHER_ROOT_PORT
        mov     r10d,4
        call    config_read
        cmp     rax,r12
        jne     .restore_failed
        mov     esi,ROOT_PORT
        call    config_read
        mov     ecx,ebx
        xor     ecx,1
        cmp     rax,rcx
        jne     .restore_failed
        call    .restore
        test    rax,rax
        jnz     .fail
        call    config_read
        cmp     rax,rbx
        jne     .fail
        shl     r13d,1
        cmp     r13d,4
        jbe     .width

        mov     edx,AER_HEADER
        call    config_read
        cmp     rax,r14
        jne     .fail
        xor     eax,eax
        ret
.restore_failed:
        call    .restore
.fail:
        mov     eax,1
        ret
.restore:
        mov     esi,ROOT_PORT
        mov     r8d,ebx
        mov     r10d,4
        jmp     config_write

enabled_path db '/PCION.OK',0
disabled_path db '/PCIOFF.OK',0
ecam_path db '/PCIECAM.OK',0
failed_path db '/PCIFAIL.OK',0
marker db 'OK'
