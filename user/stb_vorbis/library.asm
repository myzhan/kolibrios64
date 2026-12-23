; Keep the original six KolibriOS Vorbis exports in order.
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,14,image_end-base,image_end-base+4096,0,code_start-base
        dd lib_init-base,name_lib_init-base
        dd version-base,name_version-base
        dd stb_vorbis_open_pushdata-base,name_pushdata_open-base
        dd stb_vorbis_decode_frame_pushdata-base,name_pushdata_decode-base
        dd stb_vorbis_flush_pushdata-base,name_pushdata_flush-base
        dd convert_channels_short_interleaved-base,name_convert_channels_short_interleaved-base
        dd stb_vorbis_open_file_section-base,name_open_file_section-base
        dd stb_vorbis_open_memory-base,name_open_memory-base
        dd stb_vorbis_close-base,name_close-base
        dd stb_vorbis_get_info-base,name_get_info-base
        dd stb_vorbis_get_error-base,name_get_error-base
        dd stb_vorbis_get_samples_short_interleaved-base,name_get_samples_short_interleaved-base
        dd stb_vorbis_seek-base,name_seek-base
        dd stb_vorbis_stream_length_in_samples-base,name_stream_length_in_samples-base
name_lib_init db 'lib_init',0
name_version db 'version',0
name_pushdata_open db 'pushdata_open',0
name_pushdata_decode db 'pushdata_decode',0
name_pushdata_flush db 'pushdata_flush',0
name_convert_channels_short_interleaved db 'convert_channels_short_interleaved',0
name_open_file_section db 'open_file_section',0
name_open_memory db 'open_memory',0
name_close db 'close',0
name_get_info db 'get_info',0
name_get_error db 'get_error',0
name_get_samples_short_interleaved db 'get_samples_short_interleaved',0
name_seek db 'seek',0
name_stream_length_in_samples db 'stream_length_in_samples',0
code_start:
align 4
version dd 0x00010001
lib_init:
        mov     eax,1
        ret
include '../inputbox/native.inc'
memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep movsb
        ret
memset:
        mov     r8,rdi
        mov     eax,esi
        mov     rcx,rdx
        rep stosb
        mov     rax,r8
        ret
memcmp:
        xor     eax,eax
        mov     rcx,rdx
        repe cmpsb
        je      .done
        movzx   eax,byte [rdi-1]
        movzx   edx,byte [rsi-1]
        sub     eax,edx
.done:
        ret
cos:
        sub     rsp,8
        movsd   [rsp],xmm0
        fld     qword [rsp]
        fcos
        jmp     result64
sin:
        sub     rsp,8
        movsd   [rsp],xmm0
        fld     qword [rsp]
        fsin
        jmp     result64
ldexp:
        sub     rsp,8
        mov     [rsp],edi
        fild    dword [rsp]
        movsd   [rsp],xmm0
        fld     qword [rsp]
        fscale
        fstp    st1
result64:
        fstp    qword [rsp]
        movsd   xmm0,[rsp]
        add     rsp,8
        ret
include 'library.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base+4096 <= LIBRARY_MAX_BYTES
