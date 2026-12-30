use64
include '../../user/common/system.inc'
include '../../user/common/window.inc'
include '../../user/common/screen.inc'
include '../../user/common/events.inc'
include '../../user/common/display-mode.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

virtual at 0x100600000
if defined WIDE_UPLOAD
        base rd 720*307
else
        base rd 320*200
end if
stage rb 1
end virtual

macro blit tag,params,flags,status
        mov     byte [stage],tag
        mov     edi,SYSTEM_BLIT_BITMAP
        mov     esi,flags
        mov     rdx,params
        mov     eax,13
        syscall
        cmp     rax,status
        jne     report
end macro

macro snapshot tag,operation,dest,bytes,status
        mov     byte [stage],tag
        mov     edi,SYSTEM_DISPLAY_MODE
        mov     esi,operation
        mov     rdx,dest
        mov     r10d,bytes
        mov     eax,13
        syscall
        cmp     rax,status
        jne     report
end macro

start:
if defined WIDE_UPLOAD
        ; A real, non-page-aligned bottom-up bitmap spanning nineteen
        ; stripes. Leave the original packed BLIT visible on every edge.
        source_pitch = 2851
if defined HIGH_UPLOAD
        ; Cross a PT boundary in reverse, starting three bytes before
        ; a page boundary. Require the whole heap to come from high RAM.
        heap_base = 0x100a00000
        heap_bytes = 3*1024*1024
        source_start = heap_base+0x1dfffd
        assert source_start + source_pitch*297 < heap_base+heap_bytes
        mov     byte [stage],'H'
        mov     edi,SYSTEM_HIGH_MEMORY
        mov     eax,SYS_SYSTEM
        syscall
        mov     r14,rdx
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     esi,heap_bytes
        mov     eax,SYS_SYSTEM
        syscall
        mov     rdx,heap_base
        cmp     rax,rdx
        jne     report
        mov     edi,SYSTEM_HIGH_MEMORY
        mov     eax,SYS_SYSTEM
        syscall
        sub     r14,rdx
        cmp     r14,heap_bytes
        jne     report
else
        source_start = 0x1006dfffd
        assert source_start > stage
        assert source_start + source_pitch*297 < 0x100800000
end if
        mov     byte [stage],'W'
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,720 or (307 shl 16)
        mov     edx,110 or (24 shl 16)
        xor     r10d,r10d
        mov     eax,13
        syscall
        test    rax,rax
        jnz     report
        lea     rdi,[base]
        mov     ecx,720*307
        mov     eax,0x294689
        rep stosd
        lea     rdi,[base]
        mov     esi,CLIENT_X
        mov     edx,CLIENT_Y
        mov     r10d,720
        mov     r8d,307
        mov     eax,SYS_BLIT
        syscall
        test    rax,rax
        jnz     report
        mov     rdi,source_start
        mov     edx,297
        xor     ecx,ecx
.line:
        lea     rsi,[rdi+711*4]
.pixel:
        imul    eax,ecx,0x192d65
        stosd
        inc     ecx
        cmp     rdi,rsi
        jb      .pixel
        add     rdi,source_pitch-711*4
        dec     edx
        jnz     .line
        blit 'R',wide_reverse,BLIT_CLIENT_RELATIVE,0
        blit 'S',wide_reverse,BLIT_CLIENT_RELATIVE,0
if defined HIGH_UPLOAD
        ; Release the heap. No successful translation may be reused by
        ; the next syscall, even for an identical source and destination.
        mov     byte [stage],'T'
        mov     edi,SYSTEM_HEAP_RESIZE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      report
        blit 'U',wide_reverse,BLIT_CLIENT_RELATIVE,-11
end if

        ; The source buffer can be recycled after the synchronous calls.
        ; Exercise the legacy sizes, a three-page snapshot, a bad last
        ; page and wrap in a real user mapping. Preserve the guard byte.
        mov     rbp,0x100600ffd
        snapshot '1',DISPLAY_FRAME_STATS,rbp,FRAME_STATS_BYTES,0
        snapshot '2',DISPLAY_DRAG_STATS,rbp,DRAG_STATS_BYTES,0
        snapshot '3',DISPLAY_UPLOAD_STATS,rbp,DRAG_STATS_BYTES,-1
        snapshot '4',DISPLAY_UPLOAD_STATS,0x100800000-UPLOAD_STATS_BYTES+1,UPLOAD_STATS_BYTES,-11
        mov     byte [rbp+UPLOAD_STATS_BYTES],0x5a
        snapshot '5',DISPLAY_UPLOAD_STATS,rbp,UPLOAD_STATS_BYTES,0
        cmp     byte [rbp+UPLOAD_STATS_BYTES],0x5a
        jne     report
        mov     r14,[rbp+DRAG_STATS_BYTES]
        cmp     r14,3
        jb      report
        lea     eax,[r14-1]
        and     eax,FRAME_SAMPLE_COUNT-1
        imul    eax,UPLOAD_SAMPLE_BYTES
        cmp     dword [rbp+rax+DRAG_STATS_BYTES+8+40],711*297*4
        jne     report
        mov     byte [stage],'6'
        mov     r15d,FRAME_SAMPLE_COUNT+1
.repeat:
        lea     rdi,[base]
        mov     esi,CLIENT_X
        mov     edx,CLIENT_Y
        mov     r10d,1
        mov     r8d,1
        mov     eax,SYS_BLIT
        syscall
        test    rax,rax
        jnz     report
        dec     r15d
        jnz     .repeat
        snapshot '7',DISPLAY_UPLOAD_STATS,rbp,UPLOAD_STATS_BYTES,0
        add     r14,FRAME_SAMPLE_COUNT+1
        cmp     [rbp+DRAG_STATS_BYTES],r14
        jne     report
        lea     rsi,[rbp+DRAG_STATS_BYTES+8]
        mov     ecx,FRAME_SAMPLE_COUNT
.slot:
        cmp     dword [rsi+40],4
        jne     report
        cmp     dword [rsi+44],4
        ja      report
        cmp     qword [rsi+48],0        ; neither bulk nor parallel
        jne     report
        add     rsi,UPLOAD_SAMPLE_BYTES
        loop    .slot
        mov     byte [stage],'0'
        jmp     report
wide_reverse:
        dd 3,5,711,297,0,0,711,297
        dq source_start+296*source_pitch
        dd -source_pitch,0
else
        mov     byte [stage],'P'
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,320 or (200 shl 16)
        mov     edx,110 or (110 shl 16)
        xor     r10d,r10d
        mov     eax,13
        syscall
        test    rax,rax
        jnz     report

        ; Exercise ordinary packed BLIT too, so any unclipped write is visible.
        lea     rdi,[base]
        mov     ecx,320*200
        mov     eax,0x294689
        rep stosd
        lea     rdi,[base]
        mov     esi,CLIENT_X
        mov     edx,CLIENT_Y
        mov     r10d,320
        mov     r8d,200
        mov     eax,SYS_BLIT
        syscall
        test    rax,rax
        jnz     report

        blit '1',normal,BLIT_CLIENT_RELATIVE,0
        blit '2',top_left,BLIT_CLIENT_RELATIVE,0
        blit '3',negative_source,BLIT_CLIENT_RELATIVE,0
        blit '4',through_title,0,0
        blit '5',bottom_right,BLIT_CLIENT_RELATIVE,0
        blit '6',reverse,BLIT_CLIENT_RELATIVE,0
        ; Reverse odd pitch. The low row starts three bytes before a
        ; page boundary, splitting the X channel from its BGR bytes.
        mov     rdi,0x10064fffd
        xor     edx,edx
.rows:
        xor     ecx,ecx
.cols:
        imul    eax,edx,33
        add     eax,ecx
        imul    eax,010101h
        add     eax,0x8100f100
        mov     [rdi+rcx*4],eax
        inc     ecx
        cmp     ecx,33
        jb      .cols
        add     rdi,137
        inc     edx
        cmp     edx,3
        jb      .rows
        blit 'D',odd_reverse,BLIT_CLIENT_RELATIVE,0
        blit 'E',odd_reverse,BLIT_CLIENT_RELATIVE,0
        blit '7',invisible,0,0
        blit '8',normal,BLIT_CLIENT_RELATIVE or 1,-6
        blit '9',0x100800000-BLIT_RECORD_BYTES+1,0,-11
        blit 'A',short_pitch,BLIT_CLIENT_RELATIVE,-1
        blit 'B',reserved,BLIT_CLIENT_RELATIVE,-1
        blit 'C',bad_tail,BLIT_CLIENT_RELATIVE,-11
        mov     byte [stage],'0'
end if
report:
        xor     edi,edi
        lea     rsi,[result]
        lea     rdx,[stage]
        mov     r10d,1
        mov     eax,11
        syscall
.wait:
        mov     edi,EVENT_KEY
        mov     esi,100
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_KEY
        jz      .wait
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

macro bitmap name,x,y,w,h,sx,sy,data,pitch,extra
name:
        dd x,y,w,h,sx,sy,12,8
        dq data
        dd pitch,extra
        assert $-name = BLIT_RECORD_BYTES
end macro
bitmap normal,8,10,7,3,2,1,pixels,56,0
bitmap top_left,-4,-1,11,6,-2,2,pixels,56,0
bitmap negative_source,20,30,10,9,-3,-2,pixels,56,0
bitmap through_title,100,22,6,7,3,0,pixels,56,0
bitmap bottom_right,317,198,-1,-1,1,2,pixels,56,0
bitmap reverse,40,50,9,6,4,5,pixels+7*56,-56,0
bitmap invisible,0x80000000,0x80000000,12,8,0,0,0,56,0
bitmap short_pitch,8,10,7,3,2,1,pixels,47,0
bitmap reserved,8,10,7,3,2,1,pixels,56,1
bitmap bad_tail,8,10,7,3,0,0,0x100800000-112,56,0
odd_reverse:
        dd 257,103,33,3,0,0,33,3
        dq 0x10064fffd+2*137
        dd -137,0
result db '/RESULT.TXT',0
pixels:
repeat 14*8
        dd 0x8100f100+(%-1)*0x10101
end repeat
