HTTP_SESSION_COOKIES = 1
COOKIE_JAR_MAX = 16384
COOKIE_HEADER_MAX = 4096
macro cookie_storage
        cookie_direct db 1
        cookie_sent db 1
        cookie_used rd 1
        cookie_jar rb COOKIE_JAR_MAX
end macro
