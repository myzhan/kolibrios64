HTTP_RESPONSE_CACHE = 1
PAGE_CACHE_SLOTS = 4
; Documents use a separate FIFO. The image and CSS block grows on demand.
CACHE_BODY = 16+URL_MAX+1
PAGE_CACHE_STRIDE = CACHE_BODY+RAW_MAX
CACHE_BYTES = PAGE_CACHE_SLOTS*PAGE_CACHE_STRIDE
macro response_cache_storage
        ; PageCache in page-cache.cmm
        cache_base rq 1
        page_cache_next rd 1
        rd 1
        asset_cache rq 1
        asset_used rd 1
        asset_capacity rd 1
        ; Request in cache-policy.cmm
        cache_start rq 1
        cache_deadline rq 1
        cache_key_size rd 1
        cache_kind rd 1
        cache_seconds rd 1
        cache_refresh db 1
        cache_share db 1
end macro
