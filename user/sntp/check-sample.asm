use64
org 0
include '../common/events.inc'
        call    ntp_sample
        jnc     .ok
        mov     rax, -1
        mov     rdx, -1
.ok:
        ret
include 'sample.inc'
