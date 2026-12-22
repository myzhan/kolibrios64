URL_MAX = PROCESS_ARGUMENT_BYTES - 1
HTTP_LEAF_BYTES = 255*3 + 1     ; largest UTF-8 encoding of 255 UTF-16 units
DNS_HEADER = 12
DNS_PORT = 53
REPLY_LIMIT = 1
HTTP_LINE_MAX = 8192
HTTP_HEADER_LIMIT = 32768
IDLE = 0
SAVE_AS = 1
RESOLVE = 2
SENDING = 3
RECEIVING = 4
COMPLETE = 5
FAILED = 6
H_STATUS = 0
H_FIELDS = 1
H_LENGTH = 2
H_TO_EOF = 3
H_CHUNK = 4
H_CHUNK_DATA = 5
H_CHUNK_CR = 6
H_CHUNK_LF = 7
H_TRAILERS = 8
H_DONE = 9

H_REDIRECT = 10

macro http_client_storage
        url rb URL_MAX+1
if ~ defined HTTP_RAW_RESPONSE
        destination rb PROCESS_PATH_BYTES
end if
        hostname rb 254
        authority rb 262
        proxy_address rb 256
        ; A UTF-8 byte becomes %XX directly or %25XX inside the relay URL.
        request rb 5*URL_MAX+256+400
if defined HTTP_REQUEST_EXTRA
        rb HTTP_REQUEST_EXTRA
end if
if defined HTTP_SESSION_COOKIES
        rb COOKIE_HEADER_MAX
end if
        incoming rb 4096
        header_line rb HTTP_LINE_MAX+1
        query rb DNS_HEADER+255+4
        answer rb NET_UDP_PAYLOAD
        addresses rd REPLY_LIMIT
        reply_count rd 1
        query_length rd 1
        config rb NET_CONFIG_SIZE
        remote_port rd 1
        req_len rd 1
        req_sent rd 1
        total_read rq 1
        expected rq 1
        remain rq 1
        deadline rq 1
        line_len rd 1
        header_bytes rd 1
if defined HTTP_CAPTURE_CONTENT_TYPE
        http_attachment rb 1
        http_text_plain rb 1
        http_content_type rb HTTP_LINE_MAX+1
end if
        status_code rd 1
        phase rd 1
        body_state rd 1
        line_cr db 1
        has_length db 1
        chunked db 1
        staged db 1
        udp_open db 1
        tcp_open db 1
        message rq 1
        suggested_path rb HTTP_LEAF_BYTES+1
        content_name rb HTTP_LEAF_BYTES
        location rb URL_MAX+1
if ~ defined HTTP_RAW_RESPONSE
        next_url rb URL_MAX+1
end if
        redirects rd 1
end macro
