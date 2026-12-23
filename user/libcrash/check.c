#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef unsigned long long Length;
typedef struct {
    void (*init)(void *);
    void (*update)(void *, const void *, Length);
    void (*finish)(void *);
    void (*oneshot)(void *, const void *, Length);
} Hash;
#define HASH(name) \
    void name##_init(void *); \
    void name##_update(void *, const void *, Length); \
    void name##_finish(void *); \
    void name##_oneshot(void *, const void *, Length); \
    static const Hash name = {name##_init, name##_update, name##_finish, name##_oneshot}
HASH(crc32);
HASH(md5);
HASH(sha2_224);
HASH(sha2_256);

void sha256_init(void *);
void sha256_update(void *, const void *, Length);
void sha256_finish(void *, void *);
void sha256_oneshot(void *, const void *, Length);

static void vector(Hash hash, const char *input, const char *expected) {
    _Alignas(16) unsigned char ctx[0x500], streamed[0x500];
    char hex[65];
    size_t n = strlen(input), bytes = strlen(expected)/2;
    hash.oneshot(ctx, input, n);
    for (size_t i=0; i<bytes; ++i) snprintf(hex+2*i, 3, "%02x", ctx[i]);
    assert(!strcmp(expected,hex));
    for (size_t split=0; split<=n; ++split) {
        hash.init(streamed);
        hash.update(streamed,input,split);
        hash.update(streamed,NULL,0);
        hash.update(streamed,input+split,n-split);
        hash.finish(streamed);
        assert(!memcmp(ctx,streamed,bytes));
    }
    if (hash.init == sha2_256.init) {
        unsigned char out[32];
        sha256_init(streamed);
        sha256_update(streamed,input,n);
        sha256_finish(streamed,out);
        assert(!memcmp(ctx,out,32));
        sha256_oneshot(streamed,input,n);
        assert(!memcmp(ctx,streamed,32));
    }
}
int main(void) {
    vector(crc32, "123456789", "cbf43926");
    vector(md5, "abc", "900150983cd24fb0d6963f7d28e17f72");
    vector(sha2_224, "abc", "23097d223405d8228642a477bda255b32aadbce4bda0b3f7e36c9da7");
    vector(sha2_256, "abc", "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    // Independent hashlib and zlib results for repeated 'a' across padding and block boundaries.
    char msg[130];
    msg[0]=0;
    vector(crc32, msg, "00000000");
    vector(md5, msg, "d41d8cd98f00b204e9800998ecf8427e");
    vector(sha2_224, msg, "d14a028c2a3a2bc9476102bb288234c415a2b01f828ea62ac5b3e42f");
    vector(sha2_256, msg, "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    memset(msg, 'a', 55); msg[55]=0;
    vector(crc32, msg, "aadfe34e");
    vector(md5, msg, "ef1772b6dff9a122358552954ad0df65");
    vector(sha2_224, msg, "fb0bd626a70c28541dfa781bb5cc4d7d7f56622a58f01a0b1ddd646f");
    vector(sha2_256, msg, "9f4390f8d30c2dd92ec9f095b65e2b9ae9b0a925a5258e241c9f1e910f734318");
    memset(msg, 'a', 56); msg[56]=0;
    vector(crc32, msg, "79790d37");
    vector(md5, msg, "3b0c8ac703f828b04c6c197006d17218");
    vector(sha2_224, msg, "d40854fc9caf172067136f2e29e1380b14626bf6f0dd06779f820dcd");
    vector(sha2_256, msg, "b35439a4ac6f0948b6d6f9e3c6af0f5f590ce20f1bde7090ef7970686ec6738a");
    memset(msg, 'a', 63); msg[63]=0;
    vector(crc32, msg, "6824c5de");
    vector(md5, msg, "b06521f39153d618550606be297466d5");
    vector(sha2_224, msg, "1d4e051f4d6fed2a63fd2421e65834cec00d64456553de3496ae8b1d");
    vector(sha2_256, msg, "7d3e74a05d7db15bce4ad9ec0658ea98e3f06eeecf16b4c6fff2da457ddc2f34");
    memset(msg, 'a', 64); msg[64]=0;
    vector(crc32, msg, "89b46555");
    vector(md5, msg, "014842d480b571495a4a0363793f7367");
    vector(sha2_224, msg, "a88cd5cde6d6fe9136a4e58b49167461ea95d388ca2bdb7afdc3cbf4");
    vector(sha2_256, msg, "ffe054fe7ae0cb6dc65c3af9b61d5209f439851db43d0ba5997337df154668eb");
    memset(msg, 'a', 65); msg[65]=0;
    vector(crc32, msg, "f33faf5d");
    vector(md5, msg, "c743a45e0d2e6a95cb859adae0248435");
    vector(sha2_224, msg, "ff8716f600af42959d0efb52e1f21b01bb328733009344d511c299fb");
    vector(sha2_256, msg, "635361c48bb9eab14198e76ea8ab7f1a41685d6ad62aa9146d301d4f17eb0ae0");
    memset(msg, 'a', 119); msg[119]=0;
    vector(crc32, msg, "4144ebae");
    vector(md5, msg, "8a7bd0732ed6a28ce75f6dabc90e1613");
    vector(sha2_224, msg, "e000e6709d26667b631faa7fc1bd404eb4774003c5fb4f51a0184875");
    vector(sha2_256, msg, "31eba51c313a5c08226adf18d4a359cfdfd8d2e816b13f4af952f7ea6584dcfb");
    memset(msg, 'a', 120); msg[120]=0;
    vector(crc32, msg, "d9987447");
    vector(md5, msg, "5f61c0ccad4cac44c75ff505e1f1e537");
    vector(sha2_224, msg, "66924e30a9929327e7a6cf03747397226ed2efc180ebe3dea7132a79");
    vector(sha2_256, msg, "2f3d335432c70b580af0e8e1b3674a7c020d683aa5f73aaaedfdc55af904c21c");
    memset(msg, 'a', 127); msg[127]=0;
    vector(crc32, msg, "f0bebe96");
    vector(md5, msg, "020406e1d05cdc2aa287641f7ae2cc39");
    vector(sha2_224, msg, "0822db3f33424aead078f71ed05f30edc077a3c254b7c79c89a7a4a1");
    vector(sha2_256, msg, "c57e9278af78fa3cab38667bef4ce29d783787a2f731d4e12200270f0c32320a");
    memset(msg, 'a', 128); msg[128]=0;
    vector(crc32, msg, "f12b368c");
    vector(md5, msg, "e510683b3f5ffe4093d021808bc6ff70");
    vector(sha2_224, msg, "39873a2441c56608137850f4c54dde157710b9a2b83c8bdc756dd643");
    vector(sha2_256, msg, "6836cf13bac400e9105071cd6af47084dfacad4e5e302c94bfed24e013afb73e");
    memset(msg, 'a', 129); msg[129]=0;
    vector(crc32, msg, "0c485a7e");
    vector(md5, msg, "b325dc1c6f5e7a2b7cf465b9feab7948");
    vector(sha2_224, msg, "321318841bcc3d0da8185fdd8643f3e4ac629d18f298fc141324074f");
    vector(sha2_256, msg, "c12cb024a2e5551cca0e08fce8f1c5e314555cc3fef6329ee994a3db752166ae");
    puts("PASS libcrash CRC32, MD5, SHA-224 and SHA-256 vectors and streaming splits");
    return 0;
}
