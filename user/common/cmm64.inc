; Startup and SysV wrappers for tools/cmm64.py.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,cmm_start-APP_BASE
        dq 1
include 'system.inc'
include 'screen.inc'
include 'shared-memory.inc'
; Clang may lower aggregate initialization and swaps to libcalls even
; with freestanding compilation. SysV size_t uses all 64 bits of RDX.
if used memset
memset:
        mov     r8,rdi
        mov     eax,esi
        mov     rcx,rdx
        rep stosb
        mov     rax,r8
        ret
end if
if used memcpy
memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep movsb
        ret
end if
if used cmm_spectrum_row
; SysV RDI = output, RSI = bitmap, EDX = row, ECX = FLASH phase.
cmm_spectrum_row:
        mov     eax,edx
include 'spectrum-screen.inc'
end if
if used cmm_inflate
        INFLATE_ZLIB = 1
        include 'inflate.inc'
; Decode one complete zlib stream into an exact-size destination.
cmm_inflate:
        push    r14
        push    r15
        mov     [cmm_png_pos],rdi
        add     rdi,rsi
        mov     [cmm_png_end],rdi
        mov     r14,rdx
        lea     r15,[rdx+rcx]
        call    inflate_start
        test    eax,eax
        jnz     .bad
.next:
        call    inflate_next
        test    eax,eax
        js      .end
        cmp     r14,r15
        jae     .bad
        mov     [r14],al
        inc     r14
        jmp     .next
.end:
        cmp     eax,-2
        jne     .bad
        mov     rax,[cmm_png_pos]
        cmp     rax,[cmm_png_end]
        jne     .bad
        cmp     r14,r15
        jne     .bad
        xor     eax,eax
        jmp     .done
.bad:
        mov     eax,-1
.done:
        pop     r15
        pop     r14
        ret
; Huffman decoding calls back while using its own register state.
inflate_source_byte:
        mov     rax,[cmm_png_pos]
        cmp     rax,[cmm_png_end]
        jae     .empty
        movzx   eax,byte [rax]
        inc     qword [cmm_png_pos]
        ret
.empty:
        mov     eax,-1
        ret
end if
if used cmm_screen_png
        include 'display-mode.inc'
        include 'screenshot-buffer.inc'
        SHOT_PNG = 1
        include 'screenshot-stream.inc'
        include 'screenshot-png.inc'
; SysV RDI = path. Preserve the PNG writer's nonvolatile registers.
cmm_screen_png:
        push    rbx
        push    r12
        push    rdi
        call    take_snapshot
        test    eax,eax
        jnz     .out
        mov     rsi,[rsp]
        call    write_snapshot
        mov     ebx,eax
        mov     edi,SYSTEM_SCREEN_DROP
        call    system_call
        mov     eax,ebx
.out:
        pop     rdi
        pop     r12
        pop     rbx
        ret
end if
virtual at 0x100600000
if used cmm_screen_png
        snapshot_storage
        align 16
end if
if used cmm_inflate
        cmm_png_pos rq 1
        cmm_png_end rq 1
        inflate_storage
        align 16
end if
if used cmm_present_buffer
        frame rq 1                   ; process block, independent of C-- object heap
else
; Checked clients can use the remaining space after static data.
; Legacy clients rely on an unconditional 800 x 600 allocation.
if used cmm_frame_pixels
        frame = (cmm_rw + (cmm_initial_end-cmm_initial) + 15) and -16
else
        frame rd 480000
end if
end if
frame_w rd 1
frame_h rd 1
align 16
CMM_DATA = $
end virtual

if used cmm_frame_pixels
        cmm_frame_pixels dd (0x1007ef000-frame)/4
end if
cmm_start:
        cld
        and     rsp,-16
        mov     r12,rdi
        lea     rsi,[cmm_initial]
        lea     rdi,[cmm_rw]
        mov     ecx,cmm_initial_end-cmm_initial
        rep movsb
        mov     rdi,r12
        call    cmm_entry
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2
cmm_call:
        xor     r9d,r9d             ; folder reads start at record zero
cmm_call_at:                        ; sixth SysV argument is already in r9
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        syscall
        ret
if used WaitProcess
WaitProcess:
        mov     rsi,rdi
        mov     edi,11                  ; PROC_WAIT_BLOCK
        mov     eax,10
        syscall
        test    rax,rax
        cmovz   rax,rdx
        ret
end if
if used cmm_screen_pick
cmm_screen_pick:
        mov     r10d,edx
        mov     r8,rsi
        mov     rdx,[rsi]
        mov     rsi,rdi
        mov     edi,SYSTEM_SCREEN_PICK
        mov     eax,SYS_SYSTEM
        push    r8                      ; R8 returns the sampled center
        syscall
        pop     r8
        test    rax,rax
        js      .done
        mov     [r8],rdx
.done:
        ret
end if
if used cmm_load_file
cmm_load_file:
        mov     rsi,rdi
        mov     edi,51                  ; PROCESS_LOAD_FILE
        mov     eax,10                  ; SYS_PROCESS
        syscall
        ret
end if
if used cmm_workarea
cmm_workarea:
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_SCREEN_WORKAREA
        syscall
        mov     eax,edx
        shl     r8,32
        or      rax,r8
        ret
end if
if used cmm_icon_region
cmm_icon_region:
        push    rsi
        lea     rax,[.keys]
        mov     rsi,[rax+rdi*8]
        xor     edx,edx
        xor     r10d,r10d
        mov     edi,PROCESS_REGION_OPEN
        mov     eax,10
        syscall
        pop     rsi
        test    rax,rax
        js      .missing
        cmp     rdx,rsi
        jae     .done
.missing:
        xor     eax,eax
.done:
        ret
.keys   dq 'ICONS32','ICONS18','ICONS18W'
end if
if used cmm_menu_geometry
cmm_menu_geometry:
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_WINDOW_GEOMETRY
        syscall
        test    rax,rax
        js      .missing
        shl     rdx,32
        or      rax,rdx
        ret
.missing:
        xor     eax,eax
        ret
end if
if used cmm_menu_result
cmm_menu_result:
        mov     rsi,rdi
        mov     edi,5                   ; reap this child only
        mov     eax,10
        syscall
        test    rax,rax
        jnz     .cancel
        cmp     rdx,128
        ja      .cancel
        mov     eax,edx
        ret
.cancel:
        xor     eax,eax
        ret
end if
cmm_read_input:
        mov     eax,edi
        mov     edi,0x434c4e54
        syscall
        mov     eax,eax
        shl     rdx,32
        or      rax,rdx
        ret
if used cmm_key_modifiers
cmm_key_modifiers:
        mov     edi,SYSTEM_INPUT_ACTIVITY
        mov     eax,SYS_SYSTEM
        syscall
        mov     eax,r8d
        and     eax,63
        and     r8d,INPUT_SIDE_LWIN or INPUT_SIDE_RWIN
        shl     r8d,3
        or      eax,r8d
        and     edx,INPUT_ACTIVITY_LOCKS
        shl     edx,2
        or      eax,edx
        ret
end if
cmm_ticks:
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_UPTIME
        syscall
        mov     rax,rdx
        ret
if used cmm_present_buffer
cmm_present_buffer:                  ; RDI = current client pixels
else
cmm_present:
        lea     rdi,[frame]
end if
        mov     eax,1
        mov     esi,192
        mov     edx,224
        mov     r10d,[frame_w]
        mov     r8d,[frame_h]
        syscall
        ret
cmm_checkbox_image:
        mov     eax,10
        mov     edi,PROCESS_REGION_OPEN
        mov     rsi,'CHECKBOX'
        xor     edx,edx
        xor     r10d,r10d
        syscall
        test    rax,rax
        js      .missing
        cmp     rdx,13*13*3
        jae     .done
.missing:
        xor     eax,eax
.done:
        ret
cmm_font6:
        file '../../kernel/desktop/assets/classic-font.raw'
cmm_font8:
        file '../charsets/fonts/Unicode-8x16.raw':0,128*16
include 'font866.inc'
if used compact_unicode_glyph
text_unicode_font:
        file '../charsets/fonts/Unicode-8x16.raw'
text_unicode_font_end:
        include 'compact-text.inc'
end if
if used load_bounded
        include 'fileio.inc'
end if
if used cmm_box_event
cmm_box_event:
        mov     eax,SYS_SYSTEM
        mov     edi,204                 ; SYSTEM_READ_KEY_EVENT
        syscall
        ; Keep the original Unicode scalar in bits 8..28 alongside the
        ; legacy CP866 byte. Both belong to the same queued layout.
        mov     r10d,eax
        shl     r10d,8
        cmp     eax,128
        jb      .ready
        cmp     eax,0xffff
        ja      .unmapped
        lea     rdi,[clip_cp866_map]
        mov     ecx,128
        repne scasw
        jne     .unmapped
        mov     eax,255
        sub     eax,ecx
        jmp     .ready
.unmapped:
        xor     eax,eax
.ready:
        or      eax,r10d
        ; Preserve the E0 flag above the two modifier bytes. Keep the
        ; original byte offsets for native consumers of cmm_box_event.
        and     edx,0x1ff
        mov     ecx,edx
        and     ecx,0x100
        shl     rcx,48
        or      rax,rcx
        movzx   edx,dl
        shl     rdx,32
        shl     r9,40
        or      rax,rdx
        or      rax,r9
        ret
end if

if used cmm_clip_count | used cmm_clip_read | used cmm_clip_convert | used cmm_clip_expand
include 'clipboard.inc'
cmm_clip_count:
        push    rdi
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_CLIP_COUNT
        syscall
        pop     rdi
        mov     [rdi],rdx
        ret

; (index, destination, capacity, revision, metadata) -> count or -errno.
cmm_clip_read:
        push    r8
        mov     r8,rcx
        mov     r10,rdx
        mov     rdx,rsi
        mov     rsi,rdi
        mov     r9,-1
        mov     edi,SYSTEM_CLIP_TYPED_SNAPSHOT
        mov     eax,SYS_SYSTEM
        syscall
        pop     rdi
        mov     [rdi],edx
        mov     [rdi+4],r9d
        ret

; Convert a legacy clipboard payload in place using a separate scratch area.
cmm_clip_convert:
        mov     r9d,ecx
        mov     r10d,edx
        mov     eax,edx
        xchg    rdi,rsi
        mov     r8d,CLIP_CP866
        call    clipboard_convert
        jnc     .done
        mov     rax,-1
.done:
        ret
if used cmm_clip_expand
; Each buffer holds 3 * length bytes for legacy single-byte code pages.
cmm_clip_expand:
        mov     r9d,ecx
        lea     r10d,[rdx+rdx*2]
        mov     eax,edx
        xchg    rdi,rsi
        mov     r8d,CLIP_UTF8
        call    clipboard_convert
        jnc     .done
        mov     rax,-1
.done:
        ret
end if
include 'clipboard-text.inc'
else if used cmm_box_event
clip_cp866_map:
include 'cp866-unicode.inc'
end if

if used docpack_receive
include 'process.inc'
include 'events.inc'
include 'docpack-ipc.inc'
end if
