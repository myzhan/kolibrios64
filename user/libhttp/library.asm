; K64 native HTTP transport. One active transaction per default TCP socket.
; Caller owns the transfer record. Never retain a caller pointer after stop.
use64
include '../common/library.inc'
include '../common/system.inc'
include '../common/events.inc'
include '../common/process.inc'
include '../common/network.inc'
include '../common/pipe.inc'
include '../common/webview-download.inc'
HTTP_RAW_RESPONSE = 1
include '../common/http-api.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,6,image_end-base,memory_end-base,0,code_start-base
        dd prepare-base,prepare_name-base
        dd start_transfer-base,start_name-base
        dd receive-base,receive_name-base
        dd stop_transfer-base,stop_name-base
        dd response_target-base,target_name-base
        dd adopt-base,adopt_name-base
adopt_name db 'adopt',0
target_name db 'response_target',0
prepare_name db 'prepare',0
start_name db 'start',0
receive_name db 'receive',0
stop_name db 'stop',0

; K64HttpState layout in http.h
REQUEST = 0
CAPACITY = 8
LENGTH = 12
EXPECTED = 16
FLAGS = 24
STATUS = 28
DELIVERED = 32
FIELDS = 36
SPAN = 40
LINES = SPAN+4096

code_start:
macro preserve
        push    rbx
        push    rbp
        push    r12
        push    r13
        push    r14
        push    r15
end macro
adopt:
        cmp     qword [owner],0
        jne     busy
        test    rdi,rdi
        jz      busy
        test    rsi,rsi
        jz      busy
        test    rdx,rdx
        jz      busy
        preserve
        mov     rbx,rdx
        call    relay_argument
        jc      failure
        mov     [owner],rdi
        mov     [handoff_info],rbx
        mov     dword [rbx],0
        mov     byte [rbx+4],0
        xor     eax,eax
        mov     ecx,SPAN/8
        rep stosq
        call    load_http_proxy
        call    relay_begin
        jmp     success
prepare:
        cmp     qword [owner],0
        jne     busy
        preserve
        mov     [owner],rdi
        mov     dword [phase],IDLE
        mov     dword [status_code],0
        mov     qword [rdi+FLAGS],0
        mov     qword [rdi+DELIVERED],0
        mov     qword [rdi+EXPECTED],0
        lea     rdi,[url]
        mov     ecx,URL_MAX+1
.copy:
        lodsb
        stosb
        test    al,al
        jz      .parse
        loop    .copy
        jmp     reject
.parse:
        call    load_http_proxy
        call    parse_url
        jc      reject
        mov     rdi,[owner]
        lea     rax,[request]
        mov     [rdi+REQUEST],rax
        mov     dword [rdi+CAPACITY],incoming-request
        mov     eax,[req_len]
        mov     [rdi+LENGTH],eax
        jmp     success
reject:
        mov     qword [owner],0
        jmp     failure
busy:
        mov     eax,-1
        ret
start_transfer:
        test    rdi,rdi
        jz      busy
        cmp     [owner],rdi
        jne     busy
        cmp     dword [phase],IDLE
        jne     busy
        mov     eax,[rdi+LENGTH]
        cmp     eax,incoming-request
        ja      busy
        mov     [req_len],eax
        preserve
        call    begin_download
        cmp     dword [phase],FAILED
        je      failure
        jmp     success
receive:
        test    rdi,rdi
        jz      busy
        cmp     [owner],rdi
        jne     busy
        mov     dword [rdi+DELIVERED],0
        mov     eax,[phase]
        sub     eax,RESOLVE
        cmp     eax,RECEIVING-RESOLVE
        ja      busy
        preserve
        cmp     qword [relay_reader],0
        je      .socket
        call    relay_pump
        jmp     .update
.socket:
        call    advance_download
.update:
        mov     rdi,[owner]
        mov     eax,[status_code]
        mov     [rdi+STATUS],eax
        cmp     byte [has_length],0
        je      .chunk
        or      dword [rdi+FLAGS],8
        mov     rax,[expected]
        mov     [rdi+EXPECTED],rax
.chunk:
        cmp     byte [chunked],0
        je      .phase
        or      dword [rdi+FLAGS],16
.phase:
        cmp     dword [phase],FAILED
        je      failure
        cmp     dword [phase],COMPLETE
        je      .done
        cmp     dword [phase],RECEIVING
        jne     .pending
        or      dword [rdi+FLAGS],32
.pending:
        mov     eax,1
        jmp     restore_regs
.done:
        and     dword [rdi+FLAGS],not 32
        or      dword [rdi+FLAGS],4
        jmp     success
stop_transfer:
        test    rdi,rdi
        jz      busy
        cmp     [owner],rdi
        jne     busy
        preserve
        call    relay_close
        mov     qword [handoff_info],0
        call    release_download
        mov     qword [owner],0
success:
        xor     eax,eax
        jmp     restore_regs
failure:
        mov     rdi,[owner]
        test    rdi,rdi
        jz      .return
        and     dword [rdi+FLAGS],not 32
        test    dword [rdi+FLAGS],0xf0000
        jnz     .return
        or      dword [rdi+FLAGS],1 shl 18
.return:
        mov     eax,-1
restore_regs:
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbp
        pop     rbx
        ret

; Header lines include a CRLF on the wire so NUL termination fits within
; HTTP_HEADER_LIMIT. Ignore interim fields, chunk sizes and trailers.
http_capture_line:
        mov     rdi,[owner]
        cmp     dword [body_state],H_STATUS
        jne     .field
        mov     dword [rdi+FIELDS],0
        mov     dword [rdi+FLAGS],0
        mov     qword [rdi+EXPECTED],0
        cmp     byte [rsi+7],'1'
        sete    byte [rdi+FLAGS]
        ret
.field:
        cmp     dword [body_state],H_FIELDS
        jne     .out
        test    ecx,ecx
        jz      .out
        mov     eax,[rdi+FIELDS]
        lea     edx,[rax+rcx+1]
        mov     [rdi+FIELDS],edx
        lea     rdi,[rdi+rax+LINES]
        push    rsi
        push    rcx
        inc     ecx
        rep movsb
        pop     rcx
        pop     rsi
.out:
        ret
http_timeout:
        mov     rdi,[owner]
        or      dword [rdi+FLAGS],1 shl 19
        jmp     download_http_error
http_invalid_header:
        mov     rdi,[owner]
        or      dword [rdi+FLAGS],1 shl 16
        jmp     download_http_error
http_output_begin:
        mov     rdi,[handoff_info]
        test    rdi,rdi
        jz      .header
        mov     eax,[relay_kind]
        stosd
        lea     rsi,[url]
        mov     ecx,[relay_url_size]
        inc     ecx
        rep movsb
.header:
        mov     rdi,[owner]
        or      dword [rdi+FLAGS],2
http_output_abort:
http_output_commit:
        xor     eax,eax
        ret
http_output_write:
        mov     rdi,[owner]
        mov     eax,[rdi+DELIVERED]
        add     [rdi+DELIVERED],edx
        lea     rdi,[rdi+rax+SPAN]
        mov     ecx,edx
        rep movsb
        xor     eax,eax
        ret

; After the request has gone out its buffer can hold the absolute
; redirect URL. The other result is a validated single filename.
response_target:
        xor     eax,eax
        test    rdi,rdi
        jz      .out
        cmp     [owner],rdi
        jne     .out
        test    dword [rdi+FLAGS],2
        jz      .out
        mov     edx,[status_code]
        sub     edx,300
        cmp     edx,100
        jae     .filename
        cmp     dword [phase],COMPLETE
        jne     .out
        cmp     byte [location],0
        je      .out
        lea     rsi,[location]
        call    resolve_http_reference
        mov     eax,0
        jc      .out
        lea     rax,[next_url]
        ret
.filename:
        lea     rax,[suggested_path+1]
        cmp     byte [content_name],0
        je      .out
        lea     rax,[content_name]
.out:
        ret
next_url = request
include '../common/http-redirect.inc'
include '../common/http-client.inc'
include '../common/http-response.inc'
include '../common/http-handoff.inc'
include '../common/dns-query.inc'
include '../common/parse-ipv4.inc'
include '../common/fileio.inc'
include '../common/utf8.inc'
include '../common/ini.inc'
downloading db 'pending',0
completed db 'done',0
disk_full db 'full',0
file_error db 'output',0
dns_error db 'dns',0
http_error db 'http',0
times ((-($-base)) and 4095) db 0
image_end:
virtual at image_end
owner rq 1
handoff_info rq 1
webview_download_receiver
http_client_storage
memory_end:
assert $-base <= LIBRARY_MAX_BYTES
end virtual
