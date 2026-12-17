; Native port of programs/develop/libraries/utils, version 0.1.0 (BSD).
; Copyright Sergei Steshin (Akyltist), 2014. Decimal conversions by
; ManHunter / PCL. The numeric ABI retains the original 10-byte TBYTE.
use64
org 0
include '../common/library.inc'
        dq LIBRARY_V2_MAGIC
        dd image_end,3,image_end,image_end,0,code_start
        dd ftoa,szFtoa
        dd atof,szAtof
        dd random,szRandom
szFtoa db 'ftoa',0
szAtof db 'atof',0
szRandom db 'random',0
code_start:
include 'atof.inc'
include 'ftoa.inc'

; _rand.inc with a timestamp seed independent of caller-owned EBX.
; Return an integer in [0,99999].
random:
        rdtsc
        xor     eax,edx
        and     eax,0x7fffffff
        xor     edx,edx
        mov     ecx,127773
        div     ecx
        mov     ecx,eax
        mov     eax,16807
        mul     edx
        mov     edx,ecx
        mov     ecx,eax
        mov     eax,2836
        mul     edx
        sub     ecx,eax
        jg      @f
        add     ecx,0x7fffffff
@@:
        xor     edx,edx
        mov     eax,ecx
        mov     ecx,100000
        div     ecx
        mov     eax,edx
        ret
times 4096-$ db 0
image_end:
