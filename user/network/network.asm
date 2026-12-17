; Native programs/develop/libraries/network/network.asm.
use64
include '../common/library.inc'
include '../common/network.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,9,image_end-base,image_end-base+4096,0,code_start-base
        dd lib_init-base,init_name-base
        dd version-base,version_name-base
        dd inet_addr-base,addr_name-base
        dd inet_ntoa-base,ntoa_name-base
        dd getaddrinfo-base,gai_name-base
        dd getaddrinfo_start-base,begin_name-base
        dd getaddrinfo_process-base,process_name-base
        dd getaddrinfo_abort-base,abort_name-base
        dd freeaddrinfo-base,free_name-base
init_name db 'lib_init',0
version_name db 'version',0
addr_name db 'inet_addr',0
ntoa_name db 'inet_ntoa',0
gai_name db 'getaddrinfo',0
begin_name db 'getaddrinfo_start',0
process_name db 'getaddrinfo_process',0
abort_name db 'getaddrinfo_abort',0
free_name db 'freeaddrinfo',0
code_start:
align 4
version dd 0x00010001
include '../inputbox/native.inc'
dns_send:
        mov     r9d,ecx
        mov     r10d,edx
        mov     edx,esi
        mov     rsi,rdi
        mov     r8d,53
        mov     edi,SYSTEM_NET_DGRAM_SEND
        mov     eax,SYS_SYSTEM
        syscall
        ret
dns_receive:
        mov     r9d,edx
        push    rsi
        mov     rsi,rdi
        mov     edx,NET_UDP_PAYLOAD
        mov     edi,SYSTEM_NET_DGRAM_RECV
        mov     eax,SYS_SYSTEM
        syscall
        pop     rcx
        test    rax,rax
        js      .done
        cmp     edx,ecx
        jne     .ignore
        cmp     r8d,53
        je      .done
.ignore:
        mov     rax,NET_UDP_AGAIN
.done:
        ret
include 'network.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base+4096 <= LIBRARY_MAX_BYTES
