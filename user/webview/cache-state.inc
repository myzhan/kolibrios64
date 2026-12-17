HTTP_RESPONSE_CACHE = 1
CACHE_SLOTS = 12
CACHE_LIMIT = 128*1024
PAGE_CACHE_SLOTS = 4
; Deadline, payload size, kind, plain-text flag, HTTP charset, padding, URL.
; Keep documents separate so image-heavy pages cannot evict their own HTML.
CACHE_BODY = 16+URL_MAX+1
CACHE_STRIDE = CACHE_BODY+CACHE_LIMIT
PAGE_CACHE_STRIDE = CACHE_BODY+RAW_MAX
PAGE_CACHE_OFFSET = CACHE_SLOTS*CACHE_STRIDE
CACHE_BYTES = PAGE_CACHE_OFFSET+PAGE_CACHE_SLOTS*PAGE_CACHE_STRIDE
macro response_cache_storage
        cache_base rq 1
        cache_start rq 1
        cache_seconds rd 1
        cache_next rd 1
        page_cache_next rd 1
        cache_key_size rd 1
        cache_refresh db 1
end macro
