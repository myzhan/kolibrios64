; Private one-way pipe, little endian. Header followed by URL and UTF-8
; leaf (no terminators), then DWORD length + payload per decoded span.
; Only a zero length commits. EOF without it means rollback.
macro webview_download_header
        relay_magic rd 1
        relay_kind rd 1               ; 1 file, 2 display in KIV
        relay_url_size rd 1
        relay_leaf_size rd 1
        relay_expected rq 1           ; -1 for unknown
        relay_header_size = $-relay_magic
        relay_span rd 1
end macro
