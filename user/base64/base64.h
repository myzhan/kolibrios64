// SysV AMD64 exports from /LIB/BASE64.K64. As in the original base64.h,
// len counts bytes (including any embedded NULs in the binary input).
// Return bytes written excluding the trailing NUL, or -1 on malformed input.
// Allocate 4*ceil(len/3)+1 bytes for encode, 3*floor(len/4)+1 for decode.
int base64_encode(const char inp[], char outp[], int len);
int base64_decode(const char inp[], char outp[], int len);
