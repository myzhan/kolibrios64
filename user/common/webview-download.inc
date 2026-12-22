; WVD2: the child owns the default TCP connection before receiving the
; pipe. Little-endian header, URL, optional UTF-8 leaf (no terminators),
; then the unread tail of the TCP read containing the header terminator.
macro webview_download_header
        relay_magic rd 1
        relay_kind rd 1               ; 1 file, 2 display in KIV
        relay_url_size rd 1
        relay_leaf_size rd 1
        relay_expected rq 1           ; -1 for unknown
        relay_chunked rd 1
        relay_header_bytes rd 1       ; preserve the HTTP header + trailer limit
        relay_prefix_size rd 1
        relay_header_size = $-relay_magic
end macro

macro webview_download_receiver
        webview_download_header
        relay_reader rq 1
        relay_ptr rq 1
        relay_left rd 1
        relay_state rd 1
        relay_budget rd 1
        relay_leaf rb HTTP_LEAF_BYTES
end macro
