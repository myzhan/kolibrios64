; Native port of the KolibriOS CPUID processor information utility.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'

BACK = 0xf0f0f0
INK = 0x161616
MUTED = 0x585858
TAB_INACTIVE = 0xdce0e7
TAB_ACTIVE = 0xb7cbe2
CACHE_MAX = 12
CACHE_SIZE = 16
DTS_ROWS = 9
PAGE_COUNT = 4

virtual at 0x100600000
frame       rd CLIENT_W * CLIENT_H
page        rd 1
thermal_base rd 1
thermal_count rd 1
thermal_delay rd 1
thermal_last_base rd 1
thermal_last_delay rd 1
basic_max   rd 1
ext_max     rd 1
vendor      rb 13
brand       rb 49
hypervisor  rb 13
align 8
features    rd 6
family      rd 1
model       rd 1
stepping    rd 1
logical     rd 1
cache_count rd 1
cache       rb CACHE_MAX * CACHE_SIZE
number      rb 24
line        rb 64
end virtual

start:
        cld
        call    identify
.paint:
        call    paint
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        cmp     dword [page], 3
        jne     .block
        mov     esi, [thermal_delay]
.block:
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, eax
        jz      .paint
        test    eax, EVENT_KEY
        jnz     .key
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ebx, ax
        shr     eax, 16
        cmp     dword [page], 3
        jne     .tabs
        cmp     eax, 288
        jb      .tabs
        cmp     ebx, 110
        jb      .back_rows
        cmp     ebx, 510
        jae     .more_rows
.tabs:
        sub     eax, 30
        cmp     eax, 27
        jae     .wait
        sub     ebx, 16
        cmp     ebx, PAGE_COUNT * 116
        jae     .wait
        mov     eax, ebx
        xor     edx, edx
        mov     ecx, 116
        div     ecx
        jmp     .select
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        cmp     edx, 1
        je      .exit
        mov     eax, [page]
        cmp     eax, 3
        jne     .switch
        cmp     edx, 0x149
        je      .back_rows
        cmp     edx, 0x151
        je      .more_rows
.switch:
        cmp     edx, 0x14b
        je      .previous
        cmp     edx, 0x14d
        je      .next
        cmp     edx, 0x0f
        je      .next
        cmp     edx, 0x02
        jb      .wait
        cmp     edx, 0x05
        ja      .wait
        lea     eax, [rdx - 2]
        jmp     .select
.previous:
        test    eax, eax
        jnz     .dec_page
        mov     eax, PAGE_COUNT
.dec_page:
        dec     eax
        jmp     .select
.next:
        inc     eax
        xor     edx, edx
        cmp     eax, PAGE_COUNT
        cmovae  eax, edx
        jmp     .select
.more_rows:
        mov     eax,[thermal_base]
        add     eax,DTS_ROWS
        cmp     eax,[thermal_count]
        jae     .wait
        mov     [thermal_base],eax
        jmp     .paint
.back_rows:
        cmp     dword [thermal_base],0
        je      .wait
        sub     dword [thermal_base],DTS_ROWS
        jmp     .paint
.select:
        mov     dword [thermal_delay],0
        mov     [page], eax
        jmp     .paint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

identify:
        xor     eax, eax
        cpuid
        mov     [basic_max], eax
        mov     dword [vendor], ebx
        mov     dword [vendor + 4], edx
        mov     dword [vendor + 8], ecx
        cmp     eax, 1
        jb      .extended
        mov     eax, 1
        cpuid
        mov     [features], edx
        mov     [features + 4], ecx
        movzx   edx, bh
        test    edx, edx
        jnz     .logical_found
        inc     edx
.logical_found:
        mov     [logical], edx
        mov     edx, eax
        and     edx, 15
        mov     [stepping], edx
        mov     edx, eax
        shr     edx, 4
        and     edx, 15
        mov     esi, eax
        shr     esi, 8
        and     esi, 15
        mov     edi, esi
        cmp     esi, 6
        je      .model
        cmp     esi, 15
        jne     .store
        mov     edi, eax
        shr     edi, 20
        and     edi, 255
        add     edi, esi
.model:
        shr     eax, 12
        and     eax, 0xf0
        or      edx, eax
.store:
        mov     [model], edx
        mov     [family], edi
        test    ecx, 1 shl 31
        jz      .standard
        mov     eax, 0x40000000
        cpuid
        mov     dword [hypervisor], ebx
        mov     dword [hypervisor + 4], ecx
        mov     dword [hypervisor + 8], edx
.standard:
        cmp     dword [basic_max], 7
        jb      .extended
        mov     eax, 7
        xor     ecx, ecx
        cpuid
        mov     [features + 8], ebx
        mov     [features + 12], ecx
.extended:
        mov     eax, 0x80000000
        cpuid
        mov     [ext_max], eax
        cmp     eax, 0x80000001
        jb      .caches
        mov     eax, 0x80000001
        cpuid
        mov     [features + 16], edx
        mov     [features + 20], ecx
        cmp     dword [ext_max], 0x80000004
        jb      .caches
        lea     rdi, [brand]
        mov     esi, 0x80000002
.brand_leaf:
        mov     eax, esi
        cpuid
        stosd
        mov     eax, ebx
        stosd
        mov     eax, ecx
        stosd
        mov     eax, edx
        stosd
        inc     esi
        cmp     esi, 0x80000004
        jbe     .brand_leaf
.caches:
        mov     r12d, 4
        cmp     dword [basic_max], 4
        jb      .amd_deterministic
        call    deterministic_cache
        cmp     dword [cache_count], 0
        jne     .out
.amd_deterministic:
        cmp     dword [ext_max], 0x8000001d
        jb      .legacy
        test    dword [features + 20], 1 shl 22
        jz      .legacy
        mov     r12d, 0x8000001d
        call    deterministic_cache
        cmp     dword [cache_count], 0
        jne     .out
.legacy:
        cmp     dword [ext_max], 0x80000005
        jb      .out
        mov     eax, 0x80000005
        cpuid
        mov     ebx, edx
        mov     edx, 1 or (1 shl 8)
        call    legacy_l1
        mov     ecx, ebx
        mov     edx, 1 or (2 shl 8)
        call    legacy_l1
        cmp     dword [ext_max], 0x80000006
        jb      .out
        mov     eax, 0x80000006
        cpuid
        mov     ebx, edx
        mov     r8d, ecx
        and     r8d, 0xff
        mov     eax, ecx
        shr     eax, 16
        mov     edx, 2 or (3 shl 8)
        call    add_cache
        mov     r8d, ebx
        and     r8d, 0xff
        mov     eax, ebx
        shr     eax, 18
        shl     eax, 9
        mov     edx, 3 or (3 shl 8)
        call    add_cache
.out:
        ret

deterministic_cache:
        xor     esi, esi
.next:
        mov     eax, r12d
        mov     ecx, esi
        cpuid
        mov     edx, eax
        and     edx, 31
        jz      .done
        shl     edx, 8
        shr     eax, 5
        and     eax, 7
        or      edx, eax
        mov     r8d, ebx
        and     r8d, 0xfff
        inc     r8d
        mov     eax, ebx
        shr     eax, 12
        and     eax, 0x3ff
        inc     eax
        imul    rax, r8
        shr     ebx, 22
        inc     ebx
        imul    rax, rbx
        inc     rcx
        imul    rax, rcx
        shr     rax, 10
        call    add_cache
        inc     esi
        cmp     esi, CACHE_MAX
        jb      .next
.done:
        ret

legacy_l1:
        mov     r8d, ecx
        and     r8d, 0xff
        mov     eax, ecx
        shr     eax, 24
add_cache:
        test    rax, rax
        jz      .out
        mov     ecx, [cache_count]
        cmp     ecx, CACHE_MAX
        jae     .out
        shl     ecx, 4
        lea     r9, [cache]
        mov     [r9 + rcx], rax
        mov     [r9 + rcx + 8], edx
        mov     [r9 + rcx + 12], r8d
        inc     dword [cache_count]
.out:
        ret

paint:
        canvas_box 0, 0, CLIENT_W, CLIENT_H, BACK
        canvas_text 16, 7, INK, heading
        lea     r12, [tabs]
        mov     ebx, 16
        xor     r13d, r13d
.tab:
        mov     ecx, TAB_INACTIVE
        mov     eax, TAB_ACTIVE
        cmp     r13d, [page]
        cmove   ecx, eax
        canvas_box ebx, 30, 114, 27, ecx
        lea     edi, [rbx + 7]
        mov     esi, 36
        mov     edx, INK
        mov     rcx, [r12 + r13 * 8]
        call    draw_text
        add     ebx, 116
        inc     r13d
        cmp     r13d, PAGE_COUNT
        jb      .tab
        mov     eax, [page]
        cmp     eax, 1
        je      .features
        cmp     eax, 2
        je      .caches
        cmp     eax, 3
        je      .thermal

        canvas_text 22, 76, MUTED, vendor_label
        canvas_text 204, 76, INK, vendor
        canvas_text 22, 100, MUTED, brand_label
        mov     edi, 204
        mov     esi, 100
        mov     edx, INK
        lea     rcx, [brand]
.trim:
        cmp     byte [rcx], ' '
        jne     .brand_out
        inc     rcx
        jmp     .trim
.brand_out:
        lea     rax, [unknown]
        cmp     byte [rcx], 0
        cmove   rcx, rax
        call    draw_text
        canvas_text 22, 124, MUTED, family_label
        mov     eax, [family]
        mov     r14d, 124
        call    decimal_field
        canvas_text 22, 148, MUTED, model_label
        mov     eax, [model]
        mov     r14d, 148
        call    decimal_field
        canvas_text 22, 172, MUTED, stepping_label
        mov     eax, [stepping]
        mov     r14d, 172
        call    decimal_field
        canvas_text 22, 196, MUTED, logical_label
        mov     eax, [logical]
        mov     r14d, 196
        call    decimal_field
        canvas_text 22, 268, MUTED, online_label
        mov     edi, SYSTEM_CPU_ONLINE
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        js      .hypervisor
        mov     r14d, 268
        call    decimal_field
.hypervisor:
        canvas_text 22, 220, MUTED, hyper_label
        lea     rcx, [hypervisor]
        lea     rax, [unknown]
        cmp     byte [rcx], 0
        cmove   rcx, rax
        mov     edi, 204
        mov     esi, 220
        mov     edx, INK
        call    draw_text
        mov     edi, SYSTEM_CPU_TCTL
        mov     eax, SYS_SYSTEM
        syscall
        lea     r15, [tctl_label]
        test    rax, rax
        jns     .temperature
        mov     edi, SYSTEM_CPU_DTS
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        js      .present
        lea     r15, [dts_label]
.temperature:
        xor     edx, edx
        mov     ecx, 1000
        div     ecx
        push    rax
        mov     edi, 22
        mov     esi, 244
        mov     edx, MUTED
        mov     rcx, r15
        call    draw_text
        pop     rax
        mov     r14d, 244
        call    decimal_field
        jmp     .present
.features:
        lea     r12, [feature_table]
        xor     ebx, ebx
.flag:
        movzx   eax, byte [r12]
        lea     rcx, [features]
        xor     edx, edx
        bt      dword [rcx], eax
        setc    dl
        push    rdx
        mov     eax, ebx
        and     eax, 7
        imul    r14d, eax, 24
        add     r14d, 76
        mov     eax, ebx
        shr     eax, 3
        imul    r15d, eax, 202
        add     r15d, 22
        mov     edi, r15d
        mov     esi, r14d
        mov     edx, MUTED
        lea     rcx, [r12 + 2]
        call    draw_text
        pop     rax
        lea     rcx, [no]
        lea     rdx, [yes]
        test    eax, eax
        cmovnz  rcx, rdx
        lea     edi, [r15 + 104]
        mov     esi, r14d
        mov     edx, INK
        call    draw_text
        inc     ebx
        movzx   eax, byte [r12 + 1]
        lea     r12, [r12 + rax]
        lea     rax, [feature_end]
        cmp     r12, rax
        jb      .flag
        jmp     .present
.caches:
        cmp     dword [cache_count], 0
        jne     .cache_begin
        canvas_text 22, 76, MUTED, no_caches
        jmp     .present
.cache_begin:
        canvas_text 22, 71, MUTED, level_label
        canvas_text 88, 71, MUTED, type_label
        canvas_text 204, 71, MUTED, size_label
        canvas_text 336, 71, MUTED, line_label
        lea     r12, [cache]
        xor     ebx, ebx
        mov     r14d, 91
.cache:
        mov     eax, [r12 + 8]
        and     eax, 7
        mov     byte [line], 'L'
        add     al, '0'
        mov     [line + 1], al
        mov     byte [line + 2], 0
        canvas_text 22, r14d, INK, line
        mov     eax, [r12 + 8]
        shr     eax, 8
        cmp     eax, 4
        jb      .type
        xor     eax, eax
.type:
        lea     rcx, [cache_type]
        mov     rcx, [rcx + rax * 8]
        mov     edi, 88
        mov     esi, r14d
        mov     edx, INK
        call    draw_text
        mov     rax, [r12]
        call    decimal_field
        mov     eax, [r12 + 12]
        lea     rdi, [number]
        call    format_decimal
        canvas_text 336, r14d, INK, number
        add     r14d, 17
        add     r12, CACHE_SIZE
        inc     ebx
        cmp     ebx, [cache_count]
        jb      .cache
        jmp     .present
.thermal:
        ; Leave the last complete frame visible for one short retry when
        ; refreshing the same page. A slow sensor still shows Sampling.
        mov     eax,[thermal_delay]
        mov     [thermal_last_delay],eax
        mov     edi,SYSTEM_CPU_ONLINE
        mov     eax,SYS_SYSTEM
        syscall
        mov     [thermal_count],edx
        mov     dword [thermal_delay],100
        canvas_text 22,70,MUTED,index_label
        canvas_text 204,70,MUTED,apic_label
        canvas_text 336,70,MUTED,dts_label
        mov     ebx,[thermal_base]
        mov     r14d,94
.read:
        cmp     ebx,[thermal_count]
        jae     .navigation
        mov     edi,SYSTEM_CPU_DTS_INDEX
        mov     esi,ebx
        mov     eax,SYS_SYSTEM
        syscall
        mov     r12,rax
        mov     r13d,r8d
        mov     eax,edx
        call    decimal_field
        mov     eax,ebx
        lea     rdi,[number]
        call    format_decimal
        canvas_text 22,r14d,INK,number
        lea     rcx,[offline]
        test    r13d,r13d
        jz      .status
        cmp     r13d,1
        jne     .result
        mov     dword [thermal_delay],10
        lea     rcx,[sampling]
        jmp     .status
.result:
        lea     rcx,[unknown]
        test    r12,r12
        js      .status
        mov     rax,r12
        xor     edx,edx
        mov     ecx,1000
        div     ecx
        lea     rdi,[number]
        call    format_decimal
        lea     rcx,[number]
.status:
        mov     edi,336
        mov     esi,r14d
        mov     edx,INK
        call    draw_text
        inc     ebx
        add     r14d,21
        cmp     r14d,94+DTS_ROWS*21
        jb      .read
.navigation:
        mov     eax,[thermal_base]
        cmp     eax,[thermal_last_base]
        jne     .publish
        cmp     dword [thermal_last_delay],100
        jne     .publish
        cmp     dword [thermal_delay],10
        jne     .publish
        ret
.publish:
        mov     [thermal_last_base],eax
        cmp     dword [thermal_base],0
        je      .next_page
        canvas_text 22,292,INK,prev_cpus
.next_page:
        cmp     ebx,[thermal_count]
        jae     .present
        canvas_text 518,292,INK,next_cpus
.present:
        jmp     present_canvas

decimal_field:
        lea     rdi, [number]
        call    format_decimal
        canvas_text 204, r14d, INK, number
        ret

heading        db 'CPUID - Processor Information', 0
thermal_tab    db 'Sensors',0
index_label    db 'Logical CPU',0
apic_label     db 'APIC ID',0
sampling       db 'Sampling...',0
offline        db 'Offline',0
prev_cpus      db '< PgUp',0
next_cpus      db 'PgDn >',0
summary_tab    db 'Processor', 0
features_tab   db 'Features', 0
caches_tab     db 'Caches', 0
vendor_label   db 'Vendor', 0
dts_label      db 'Core temp (degrees C)', 0
tctl_label     db 'Tctl (degrees C)', 0
brand_label    db 'Internal name', 0
family_label   db 'Family', 0
model_label    db 'Model', 0
stepping_label db 'Stepping', 0
logical_label  db 'Logical processors', 0
online_label   db 'Online OS processors', 0
hyper_label    db 'Hypervisor', 0
unknown        db 'Unavailable', 0
no_caches      db 'No cache geometry reported by CPUID.', 0
level_label    db 'Level', 0
type_label     db 'Type', 0
size_label     db 'Size (KiB)', 0
line_label     db 'Line (bytes)', 0
data_cache     db 'Data', 0
instr_cache    db 'Instruction', 0
unified_cache  db 'Unified', 0
yes            db 'Yes', 0
no             db 'No', 0

align 8
tabs       dq summary_tab, features_tab, caches_tab, thermal_tab
cache_type dq unknown, data_cache, instr_cache, unified_cache

macro flag label, bank, bit
        local next
        db bank * 32 + bit, next - $
        db label, 0
next:
end macro

feature_table:
        flag 'FPU', 0, 0
        flag 'MMX', 0, 23
        flag 'SSE', 0, 25
        flag 'SSE2', 0, 26
        flag 'SSE3', 1, 0
        flag 'SSSE3', 1, 9
        flag 'SSE4.1', 1, 19
        flag 'SSE4.2', 1, 20
        flag 'POPCNT', 1, 23
        flag 'AES', 1, 25
        flag 'AVX', 1, 28
        flag 'FMA', 1, 12
        flag 'RDRAND', 1, 30
        flag 'AVX2', 2, 5
        flag 'BMI1', 2, 3
        flag 'BMI2', 2, 8
        flag 'AVX-512F', 2, 16
        flag 'SMEP', 2, 7
        flag 'SMAP', 2, 20
        flag 'SHA', 2, 29
        flag 'UMIP', 3, 2
        flag 'NX', 4, 20
        flag 'Long mode', 4, 29
        flag 'SVM', 5, 2
feature_end:

include '../common/canvas.inc'
