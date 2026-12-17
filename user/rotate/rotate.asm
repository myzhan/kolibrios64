; zSea ROTATE. The START entry takes Request* in RDI and direction in ESI.
; Request.raw points to mutable RAW or RAW1 storage, length is its byte count.
; If the result grows, raw is replaced with a new PROCESS_BLOCK_ALLOC block.
; The caller retains ownership of the original storage in either case.
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,2,image_end-base,image_end-base,0,code_start-base
        dd START-base,start_name-base
        dd version-base,version_name-base
start_name db 'START',0
version_name db 'version',0
code_start:
version dd 0x10002
process_call:
        mov     eax,10
        syscall
        ret
include 'rotate.inc'

; transform(input, output, width, height, bytes_per_pixel, direction)
transform:
        push    rbp
        push    rbx
        xchg    rsi,rdi
        mov     ebx,edx
        mov     r8d,r8d
        mov     r10d,ebx
        mov     r11d,ecx
        imul    r10,r8
        imul    r11,r8
        lea     rbp,[.8]
        cmp     r8d,1
        je      .run
        lea     rbp,[.16]
        cmp     r8d,2
        je      .run
        lea     rbp,[.24]
        cmp     r8d,3
        je      .run
        lea     rbp,[.32]
        cmp     r8d,4
        je      .run
        lea     rbp,[.48]
        cmp     r8d,6
        je      .run
        lea     rbp,[.64]
.run:
        cld
        cmp     r9d,1
        jne     .ccw
        call    .clockwise
        jmp     .done
.ccw:
        cmp     r9d,2
        jne     .mirror
        call    .counter_clockwise
        jmp     .done
.mirror:
        cmp     r9d,3
        jne     .flip
        call    .Left_Right
        jmp     .done
.flip:
        call    .Up_Down
.done:
        pop     rbx
        pop     rbp
        ret
.48:
        lodsd
        mov     [rdi],eax
        lodsw
        mov     [rdi+4],ax
        ret
.64:
        lodsq
        mov     [rdi],rax
        ret
include 'loops.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES
