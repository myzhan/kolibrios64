/* Build in KTCC with "tcc selftest.c -lcryptal -o test.bin". */
#include <stdio.h>
#include <string.h>
#include <cryptal/aes.h>
#include <cryptal/arcfour.h>
#include <cryptal/base64.h>
#include <cryptal/blowfish.h>
#include <cryptal/des.h>
#include <cryptal/des.h>  /* Verify the guard on repeated inclusion. */
#include <cryptal/md2.h>
#include <cryptal/md5.h>
#include <cryptal/rot-13.h>
#include <cryptal/sha1.h>
#include <cryptal/sha256.h>

#define CHECK(expr) do { if (!(expr)) { printf("Failed line %d\n", __LINE__); return 1; } } while (0)

static int matches(const BYTE *bytes, size_t count, const char *hex)
{
    static const char digits[] = "0123456789abcdef";
    size_t i;
    if (strlen(hex) != count * 2) return 0;
    for (i = 0; i < count; ++i)
        if (digits[bytes[i] >> 4] != hex[i*2] || digits[bytes[i] & 15] != hex[i*2+1])
            return 0;
    return 1;
}

static int digests(void)
{
    const BYTE msg[] = "abc";
    BYTE out[SHA256_BLOCK_SIZE];
    MD2_CTX m2;
    MD5_CTX m5;
    SHA1_CTX s1;
    SHA256_CTX s2;

    md2_init(&m2);
    md2_update(&m2, msg, 1);
    md2_update(&m2, msg+1, 2);
    md2_final(&m2, out);
    CHECK(matches(out, MD2_BLOCK_SIZE, "da853b0d3f88d99b30283a69e6ded6bb"));
    md5_init(&m5);
    md5_update(&m5, msg, 2);
    md5_update(&m5, msg+2, 1);
    md5_final(&m5, out);
    CHECK(matches(out, MD5_BLOCK_SIZE, "900150983cd24fb0d6963f7d28e17f72"));
    sha1_init(&s1);
    sha1_update(&s1, msg, 1);
    sha1_update(&s1, msg+1, 2);
    sha1_final(&s1, out);
    CHECK(matches(out, SHA1_BLOCK_SIZE, "a9993e364706816aba3e25717850c26c9cd0d89d"));
    sha256_init(&s2);
    sha256_update(&s2, msg, 2);
    sha256_update(&s2, msg+2, 1);
    sha256_final(&s2, out);
    CHECK(matches(out, SHA256_BLOCK_SIZE,
                  "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"));
    puts("MD2 MD5 SHA1 SHA256 OK");
    return 0;
}

static int modes(void)
{
    /* SP 800-38A, first two blocks. */
    static const BYTE key[] = {
        0x2b,0x7e,0x15,0x16,0x28,0xae,0xd2,0xa6,0xab,0xf7,0x15,0x88,0x09,0xcf,0x4f,0x3c
    };
    static const BYTE msg[] = {
        0x6b,0xc1,0xbe,0xe2,0x2e,0x40,0x9f,0x96,0xe9,0x3d,0x7e,0x11,0x73,0x93,0x17,0x2a,
        0xae,0x2d,0x8a,0x57,0x1e,0x03,0xac,0x9c,0x9e,0xb7,0x6f,0xac,0x45,0xaf,0x8e,0x51
    };
    BYTE iv[16], ctr[16], ccmkey[16], nonce[12], payload[4], out[40], buf[32];
    WORD schedule[60], len, n;
    int i, valid;
    for (i = 0; i < 16; ++i) {
        iv[i] = i;
        ctr[i] = 0xf0+i;
        ccmkey[i] = 0x40+i;
    }
    aes_key_setup(key, schedule, 128);
    aes_encrypt(msg, out, schedule, 128);
    CHECK(matches(out, AES_BLOCK_SIZE, "3ad77bb40d7a3660a89ecaf32466ef97"));
    aes_decrypt(out, buf, schedule, 128);
    CHECK(!memcmp(buf, msg, 16));
    CHECK(!aes_encrypt_cbc(msg, 15, out, schedule, 128, iv));
    CHECK(aes_encrypt_cbc(msg, 32, out, schedule, 128, iv));
    CHECK(matches(out, 32, "7649abac8119b246cee98e9b12e9197d5086cb9b507219ee95db113a917678b2"));
    CHECK(aes_encrypt_cbc_mac(msg, 32, buf, schedule, 128, iv));
    CHECK(!memcmp(buf, out+16, 16));
    CHECK(aes_decrypt_cbc(out, 32, buf, schedule, 128, iv));
    CHECK(!memcmp(buf, msg, 32));
    aes_encrypt_ctr(msg, 19, out, schedule, 128, ctr);
    CHECK(matches(out, 19, "874d6191b620e3261bef6864990db6ce9806f6"));
    aes_decrypt_ctr(out, 19, out, schedule, 128, ctr);
    CHECK(!memcmp(out, msg, 19));
    increment_iv(ctr, 2);
    CHECK(ctr[14] == 0xff && ctr[15] == 0);

    /* SP 800-38C, example 1. */
    for (i = 0; i < 12; ++i) nonce[i] = 0x10+i;
    for (i = 0; i < 4; ++i) payload[i] = 0x20+i;
    CHECK(aes_encrypt_ccm(payload, 4, iv, 8, nonce, 7, out, &len, 4, ccmkey, 128));
    CHECK(len == 8 && matches(out, len, "7162015b4dac255d"));
    CHECK(aes_decrypt_ccm(out, len, iv, 8, nonce, 7, buf, &n, 4, &valid, ccmkey, 128));
    CHECK(valid && n == 4 && !memcmp(buf, payload, 4));
    puts("AES ECB CBC CBC-MAC CTR CCM OK");
    return 0;
}

static int legacy(void)
{
    static const BYTE key[] = {
        0x13,0x34,0x57,0x79,0x9b,0xbc,0xdf,0xf1,
        0xfe,0xdc,0xba,0x98,0x76,0x54,0x32,0x10,
        0x89,0xab,0xcd,0xef,0x01,0x23,0x45,0x67
    };
    static const BYTE msg[] = {0x01,0x23,0x45,0x67,0x89,0xab,0xcd,0xef};
    static const BYTE zero[8] = {0};
    static const BYTE stream_key[] = {1,2,3,4,5};
    BYTE state[256], schedule[3][16][6], out[16], buf[8];
    BLOWFISH_KEY bf;

    des_key_setup(key, schedule[0], DES_ENCRYPT);
    des_crypt(msg, out, (const BYTE (*)[6])schedule[0]);
    CHECK(matches(out, DES_BLOCK_SIZE, "85e813540f0ab405"));
    des_key_setup(key, schedule[0], DES_DECRYPT);
    des_crypt(out, buf, (const BYTE (*)[6])schedule[0]);
    CHECK(!memcmp(buf, msg, 8));
    three_des_key_setup(key, schedule, DES_ENCRYPT);
    three_des_crypt(msg, out, (const BYTE (*)[16][6])schedule);
    three_des_key_setup(key, schedule, DES_DECRYPT);
    three_des_crypt(out, buf, (const BYTE (*)[16][6])schedule);
    CHECK(!memcmp(buf, msg, 8));
    blowfish_key_setup(zero, &bf, 8);
    blowfish_encrypt(zero, out, &bf);
    CHECK(matches(out, BLOWFISH_BLOCK_SIZE, "4ef997456198dd78"));
    blowfish_decrypt(out, buf, &bf);
    CHECK(!memcmp(buf, zero, 8));
    arcfour_key_setup(state, stream_key, sizeof(stream_key));
    arcfour_generate_stream(state, out, 16);
    CHECK(matches(out, 16, "b2396305f03dc027ccc3524a0a1118a8"));
    puts("DES 3DES Blowfish ARCFOUR OK");
    return 0;
}

static int codecs(void)
{
    static const BYTE msg[] = {0,1,2,0xfe,0xff};
    char text[] = "KolibriOS 64!";
    BYTE out[8], buf[5];
    CHECK(base64_encode(msg, NULL, sizeof(msg), 0) == 8);
    CHECK(base64_encode(msg, out, sizeof(msg), 0) == 8);
    CHECK(!memcmp(out, "AAEC/v8=", 8));
    CHECK(base64_decode(out, NULL, 8) == sizeof(msg));
    CHECK(base64_decode(out, buf, 8) == sizeof(msg));
    CHECK(!memcmp(buf, msg, sizeof(msg)));
    rot13(text);
    CHECK(!strcmp(text, "XbyvoevBF 64!"));
    rot13(text);
    CHECK(!strcmp(text, "KolibriOS 64!"));
    puts("Base64 ROT13 OK");
    return 0;
}

int main(void)
{
    CHECK(sizeof(WORD) == 4 && sizeof(BYTE) == 1);
    return digests() || modes() || legacy() || codecs();
}
