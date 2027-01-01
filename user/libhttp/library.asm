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
        dd image_end-base,8,image_end-base,memory_end-base,0,code_start-base
        dd prepare-base,prepare_name-base
        dd start_transfer-base,start_name-base
        dd receive-base,receive_name-base
        dd stop_transfer-base,stop_name-base
        dd response_target-base,target_name-base
        dd adopt-base,adopt_name-base
        dd prepare_ex-base,prepare_ex_name-base
        dd response_status_line-base,status_name-base
prepare_ex_name db 'prepare_ex',0
status_name db 'response_status_line',0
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
EXTERNAL_REQUEST = 1 shl 24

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
        xor     edx,edx
prepare_ex:
        test    rdi,rdi
        jz      busy
        test    rsi,rsi
        jz      busy
        cmp     qword [owner],0
        je      .ready
        cmp     [owner],rdi
        jne     busy
        cmp     dword [phase],COMPLETE
        jne     busy
        cmp     byte [tcp_open],0
        je      busy
.ready:
        preserve
        test    edx,1 shl 8
        setnz   [keep]
        mov     [owner],rdi
        mov     qword [status_ptr],0
        mov     dword [phase],IDLE
        mov     dword [status_code],0
        mov     qword [rdi+FLAGS],0
        and     edx,EXTERNAL_REQUEST
        mov     [rdi+FLAGS],edx          ; acknowledge optional caller storage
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
        ; A WebView relay is a separate route. Never retain it or
        ; confuse the proxy endpoint with a direct HTTP origin.
        lea     rsi,[url]
        call    link_http_scheme
        cmp     eax,1
        je      .direct
        mov     byte [keep],0
        jmp     .close
.direct:
        cmp     byte [tcp_open],0
        je      .build
        mov     eax,[remote_port]
        cmp     eax,[saved_port]
        jne     .close
        lea     rsi,[hostname]          ; normalized by http_read_authority
        lea     rdi,[saved_host]
.compare:
        lodsb
        scasb
        jne     .close
        test    al,al
        jnz     .compare
        jmp     .build
.close:
        call    close_http_connection
.build:
        cmp     byte [keep],0
        je      .publish
        mov     eax,[remote_port]
        mov     [saved_port],eax
        lea     rsi,[hostname]
        lea     rdi,[saved_host]
        mov     ecx,254
        rep movsb
        mov     eax,[req_len]
        sub     eax,http_close.end-http_close
        lea     rdi,[request]
        add     rdi,rax
        lea     rsi,[http_keep]
        mov     ecx,http_keep.end-http_keep
        rep movsb
        add     eax,http_keep.end-http_keep
        mov     [req_len],eax
.publish:
        mov     rdi,[owner]
        lea     rax,[request]
        mov     [rdi+REQUEST],rax
        mov     dword [rdi+CAPACITY],incoming-request
        mov     eax,[req_len]
        mov     [rdi+LENGTH],eax
        jmp     success
reject:
        call    close_http_connection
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
        lea     rcx,[request]
        cmp     eax,incoming-request
        jbe     .start
        test    dword [rdi+FLAGS],EXTERNAL_REQUEST
        jz      busy
        cmp     eax,[rdi+CAPACITY]
        jne     busy
        cmp     rcx,[rdi+REQUEST]
        je      busy
        mov     rcx,[rdi+REQUEST]
        test    rcx,rcx
        jz      busy
.start:
        and     dword [rdi+FLAGS],not EXTERNAL_REQUEST
        mov     [outbound],rcx
        mov     [req_len],eax
        preserve
        cmp     dword [rcx],'HEAD'
        sete    [no_body]
        cmp     byte [tcp_open],0
        je      .new
        ; Recheck after POST staging, before sending even one byte.
        ; A FIN can be handled by reconnecting. Unsolicited bytes
        ; are a framing error, never the reply to this request.
        call    peek_http
        je      .reuse
        test    rax,rax
        jg      .surplus
        call    close_http_connection
.new:
        call    begin_download
        cmp     dword [phase],FAILED
        je      failure
        jmp     success
.reuse:
        call    reset_http_response
        mov     dword [phase],SENDING
        call    refresh_deadline
        jmp     success
.surplus:
        call    http_invalid_header
        jmp     failure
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
        cmp     dword [phase],RECEIVING
        jne     .advance
        cmp     qword [handoff_info],0
        jne     .advance
        call    read_response
        jmp     .update
.advance:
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
        mov     qword [outbound],0
        or      dword [rdi+FLAGS],32
.pending:
        mov     eax,1
        jmp     restore_regs
.done:
        or      dword [rdi+FLAGS],4
        and     dword [rdi+FLAGS],not 32
        cmp     byte [tcp_open],0
        je      success
        or      dword [rdi+FLAGS],32
        jmp     success
stop_transfer:
        test    rdi,rdi
        jz      busy
        cmp     [owner],rdi
        jne     busy
        preserve
        call    relay_close
        mov     qword [outbound],0
        mov     qword [handoff_info],0
        call    release_download
        mov     rdi,[owner]
        and     dword [rdi+FLAGS],not 32
        mov     qword [status_ptr],0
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

include 'session.inc'

; Keep the ABI's NUL-separated fields at the front and the status line
; at the far end. Both fit because every wire line costs two CRLF bytes
; and consume_response bounds their combined size by HTTP_HEADER_LIMIT.
http_capture_line:
        mov     rdi,[owner]
        cmp     dword [body_state],H_STATUS
        jne     .field
        mov     dword [rdi+FIELDS],0
        mov     dword [rdi+FLAGS],0
        mov     qword [rdi+EXPECTED],0
        cmp     byte [rsi+7],'1'
        sete    byte [rdi+FLAGS]
        lea     rdi,[rdi+LINES+HTTP_HEADER_LIMIT-1]
        sub     rdi,rcx
        mov     [status_ptr],rdi
        jmp     .copy
.field:
        test    ecx,ecx
        jz      .out
        cmp     dword [body_state],H_TRAILERS
        je      .connection
        cmp     dword [body_state],H_FIELDS
        jne     .out
        cmp     dword [status_code],200
        jb      .out
        mov     eax,[rdi+FIELDS]
        lea     edx,[rax+rcx+1]
        mov     [rdi+FIELDS],edx
        lea     rdi,[rdi+rax+LINES]
.copy:
        push    rsi
        push    rcx
        inc     ecx
        rep movsb
        pop     rcx
        pop     rsi
        cmp     dword [body_state],H_STATUS
        je      .out
.connection:
        cmp     byte [keep],0
        je      .out
        push    rsi
        push    rcx
        call    check_connection
        pop     rcx
        pop     rsi
.out:
        ret
response_status_line:
        xor     eax,eax
        test    rdi,rdi
        jz      .out
        cmp     [owner],rdi
        jne     .out
        test    dword [rdi+FLAGS],2
        jz      .out
        mov     rax,[status_ptr]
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
        jnz     .handoff
        cmp     dword [status_code],304
        jne     .header
        mov     byte [no_body],1
        jmp     .header
.handoff:
        mov     eax,[relay_kind]
        stosd
        lea     rsi,[url]
        mov     ecx,[relay_url_size]
        inc     ecx
        rep movsb
.header:
        mov     rdi,[owner]
        or      dword [rdi+FLAGS],2
        ; HEAD and 304 may advertise the representation length or
        ; coding. There must be no payload in this or a later read.
        cmp     qword [handoff_info],0
        jne     http_output_commit
        cmp     byte [no_body],0
        je      http_output_commit
        cmp     r12,r13
        je      http_output_commit
        or      dword [rdi+FLAGS],1 shl 16
        mov     eax,-1
        ret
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
outbound rq 1
handoff_info rq 1
status_ptr rq 1
saved_port rd 1
saved_host rb 254
keep rb 1
no_body rb 1
webview_download_receiver
http_client_storage
memory_end:
assert $-base <= LIBRARY_MAX_BYTES
end virtual
