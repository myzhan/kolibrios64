#include "trace.h"
/* ABI compatibility checks only. Inputs are public SDK self-test fixtures
   from user/ktcc/mbedtls/library, never application data or credentials. */
#include <string.h>
#include <mbedtls/cipher.h>
#include <mbedtls/aes.h>
#include <mbedtls/camellia.h>
#include <mbedtls/des.h>
#include <mbedtls/blowfish.h>
#include <mbedtls/arc4.h>
#include <mbedtls/xtea.h>

#define EXPECT(test) do { if (!(test)) { printf("Cipher check failed at line %d\n",__LINE__); return 1; } } while (0)
#define OK(expr) do { int rc=(expr); if (rc) { printf("Cipher line %d returned %d\n",__LINE__,rc); return 1; } } while (0)

typedef unsigned char byte;
/* First two blocks of aes.c CFB128/OFB and camellia.c CBC tests. */
static const byte sample[16]={0x2b,0x7e,0x15,0x16,0x28,0xae,0xd2,0xa6,
                              0xab,0xf7,0x15,0x88,0x09,0xcf,0x4f,0x3c};
static const byte initial[16]={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};
static const byte plain[32]={
    0x6b,0xc1,0xbe,0xe2,0x2e,0x40,0x9f,0x96,0xe9,0x3d,0x7e,0x11,0x73,0x93,0x17,0x2a,
    0xae,0x2d,0x8a,0x57,0x1e,0x03,0xac,0x9c,0x9e,0xb7,0x6f,0xac,0x45,0xaf,0x8e,0x51
};

/* Consume the output of a family-specific API with the generic one-shot API. */
static int read_back(const char *name,const byte *key,const byte *iv,
                     const byte *encoded,const byte *expected,size_t size)
{
    byte decoded[64];
    size_t len;
    const mbedtls_cipher_info_t *info=CALL(mbedtls_cipher_info_from_string)(name);
    EXPECT(info && size+info->block_size<=sizeof(decoded));
    mbedtls_cipher_context_t c;
    CALL(mbedtls_cipher_init)(&c);
    OK(CALL(mbedtls_cipher_setup)(&c,info));
    OK(CALL(mbedtls_cipher_setkey)(&c,key,info->key_bitlen,MBEDTLS_DECRYPT));
    if (info->mode==MBEDTLS_MODE_CBC)
        OK(CALL(mbedtls_cipher_set_padding_mode)(&c,MBEDTLS_PADDING_NONE));
    OK(CALL(mbedtls_cipher_crypt)(&c,iv,info->iv_size,encoded,size,decoded,&len));
    CALL(mbedtls_cipher_free)(&c);
    EXPECT(len==size && !memcmp(decoded,expected,size));
    return 0;
}

/* gcm.c, fourth 128-bit test case. Check both directions of interoperability
   using the same nonempty associated data and the published result. */
static int authenticated(void)
{
    static const byte key[16]={0xfe,0xff,0xe9,0x92,0x86,0x65,0x73,0x1c,
                               0x6d,0x6a,0x8f,0x94,0x67,0x30,0x83,0x08};
    static const byte iv[12]={0xca,0xfe,0xba,0xbe,0xfa,0xce,0xdb,0xad,0xde,0xca,0xf8,0x88};
    static const byte ad[20]={0xfe,0xed,0xfa,0xce,0xde,0xad,0xbe,0xef,0xfe,0xed,
                              0xfa,0xce,0xde,0xad,0xbe,0xef,0xab,0xad,0xda,0xd2};
    static const byte input[60]={
        0xd9,0x31,0x32,0x25,0xf8,0x84,0x06,0xe5,0xa5,0x59,0x09,0xc5,0xaf,0xf5,0x26,0x9a,
        0x86,0xa7,0xa9,0x53,0x15,0x34,0xf7,0xda,0x2e,0x4c,0x30,0x3d,0x8a,0x31,0x8a,0x72,
        0x1c,0x3c,0x0c,0x95,0x95,0x68,0x09,0x53,0x2f,0xcf,0x0e,0x24,0x49,0xa6,0xb5,0x25,
        0xb1,0x6a,0xed,0xf5,0xaa,0x0d,0xe6,0x57,0xba,0x63,0x7b,0x39
    };
    static const byte output[60]={
        0x42,0x83,0x1e,0xc2,0x21,0x77,0x74,0x24,0x4b,0x72,0x21,0xb7,0x84,0xd0,0xd4,0x9c,
        0xe3,0xaa,0x21,0x2f,0x2c,0x02,0xa4,0xe0,0x35,0xc1,0x7e,0x23,0x29,0xac,0xa1,0x2e,
        0x21,0xd5,0x14,0xb2,0x54,0x66,0x93,0x1c,0x7d,0x8f,0x6a,0x5a,0xac,0x84,0xaa,0x05,
        0x1b,0xa3,0x0b,0x39,0x6a,0x0a,0xac,0x97,0x3d,0x58,0xe0,0x91
    };
    static const byte expected_tag[16]={0x5b,0xc9,0x4f,0xbc,0x32,0x21,0xa5,0xdb,
                                        0x94,0xfa,0xe9,0x5a,0xe7,0x12,0x1a,0x47};
    const int *list=CALL(mbedtls_cipher_list)();
    while (*list && *list!=MBEDTLS_CIPHER_AES_128_GCM) ++list;
    EXPECT(*list==MBEDTLS_CIPHER_AES_128_GCM);
    const mbedtls_cipher_info_t *info=CALL(mbedtls_cipher_info_from_type)(*list);
    EXPECT(info && info==CALL(mbedtls_cipher_info_from_string)("AES-128-GCM"));
    EXPECT(info==CALL(mbedtls_cipher_info_from_values)(MBEDTLS_CIPHER_ID_AES,128,MBEDTLS_MODE_GCM));

    mbedtls_cipher_context_t enc,dec;
    byte once[80],split[80],back[80],tag[16],split_tag[16];
    size_t n;
    CALL(mbedtls_cipher_init)(&enc);
    CALL(mbedtls_cipher_init)(&dec);
    OK(CALL(mbedtls_cipher_setup)(&enc,info));
    OK(CALL(mbedtls_cipher_setup)(&dec,info));
    OK(CALL(mbedtls_cipher_setkey)(&enc,key,128,MBEDTLS_ENCRYPT));
    OK(CALL(mbedtls_cipher_setkey)(&dec,key,128,MBEDTLS_DECRYPT));
    OK(CALL(mbedtls_cipher_auth_encrypt)(&enc,iv,sizeof(iv),ad,sizeof(ad),input,
                                          sizeof(input),once,&n,tag,sizeof(tag)));
    EXPECT(n==sizeof(output) && !memcmp(once,output,n) && !memcmp(tag,expected_tag,sizeof(tag)));
    for (int i=0;i<2;i++) {
        mbedtls_cipher_context_t *c=i ? &dec : &enc;
        const byte *src=i ? once : input;
        byte *dst=i ? back : split;
        OK(CALL(mbedtls_cipher_set_iv)(c,iv,sizeof(iv)));
        OK(CALL(mbedtls_cipher_reset)(c));
        OK(CALL(mbedtls_cipher_update_ad)(c,ad,sizeof(ad)));
        OK(CALL(mbedtls_cipher_update)(c,src,32,dst,&n));
        EXPECT(n==32);
        OK(CALL(mbedtls_cipher_update)(c,src+32,sizeof(input)-32,dst+32,&n));
        EXPECT(n==sizeof(input)-32);
        OK(CALL(mbedtls_cipher_finish)(c,dst+sizeof(input),&n));
        EXPECT(!n);
        if (i) OK(CALL(mbedtls_cipher_check_tag)(c,tag,sizeof(tag)));
        else OK(CALL(mbedtls_cipher_write_tag)(c,split_tag,sizeof(split_tag)));
    }
    EXPECT(!memcmp(once,split,sizeof(output)) && !memcmp(tag,split_tag,sizeof(tag)));
    EXPECT(!memcmp(back,input,sizeof(input)));
    memset(back,0,sizeof(back));
    OK(CALL(mbedtls_cipher_auth_decrypt)(&dec,iv,sizeof(iv),ad,sizeof(ad),split,
                                          sizeof(output),back,&n,split_tag,sizeof(split_tag)));
    EXPECT(n==sizeof(input) && !memcmp(back,input,n));
    CALL(mbedtls_cipher_free)(&enc);
    CALL(mbedtls_cipher_free)(&dec);
    return 0;
}

static int aes(void)
{
    static const byte cfb[32]={
        0x3b,0x3f,0xd9,0x2e,0xb7,0x2d,0xad,0x20,0x33,0x34,0x49,0xf8,0xe8,0x3c,0xfb,0x4a,
        0xc8,0xa6,0x45,0x37,0xa0,0xb3,0xa9,0x3f,0xcd,0xe3,0xcd,0xad,0x9f,0x1c,0xe5,0x8b
    };
    static const byte ofb[32]={
        0x3b,0x3f,0xd9,0x2e,0xb7,0x2d,0xad,0x20,0x33,0x34,0x49,0xf8,0xe8,0x3c,0xfb,0x4a,
        0x77,0x89,0x50,0x8d,0x16,0x91,0x8f,0x03,0xf5,0x3c,0x52,0xda,0xc5,0x4e,0xd8,0x25
    };
    mbedtls_aes_context c;
    byte iv[16],stream[16],out[32],block[16],other[32];
    size_t off=0;
    CALL(mbedtls_aes_init)(&c);
    OK(CALL(mbedtls_aes_setkey_enc)(&c,sample,128));
    OK(CALL(mbedtls_aes_crypt_ecb)(&c,MBEDTLS_AES_ENCRYPT,plain,block));
    CALL(mbedtls_aes_encrypt)(&c,plain,out);
    OK(CALL(mbedtls_internal_aes_encrypt)(&c,plain,other));
    EXPECT(!memcmp(out,block,16) && !memcmp(other,block,16));
    memcpy(iv,initial,16);
    OK(CALL(mbedtls_aes_crypt_cfb128)(&c,MBEDTLS_AES_ENCRYPT,7,&off,iv,plain,out));
    EXPECT(off==7);
    OK(CALL(mbedtls_aes_crypt_cfb128)(&c,MBEDTLS_AES_ENCRYPT,25,&off,iv,plain+7,out+7));
    EXPECT(!off && !memcmp(out,cfb,32));
    memcpy(iv,initial,16);
    OK(CALL(mbedtls_aes_crypt_ofb)(&c,32,&off,iv,plain,out));
    EXPECT(!off && !memcmp(out,ofb,32));
    memcpy(iv,initial,16);
    OK(CALL(mbedtls_aes_crypt_cfb8)(&c,MBEDTLS_AES_ENCRYPT,29,iv,plain,out));
    memcpy(iv,initial,16);
    OK(CALL(mbedtls_aes_crypt_cfb8)(&c,MBEDTLS_AES_DECRYPT,29,iv,out,other));
    EXPECT(!memcmp(plain,other,29));
    memcpy(iv,initial,16);
    OK(CALL(mbedtls_aes_crypt_ctr)(&c,29,&off,iv,stream,plain,out));
    EXPECT(off==13);
    OK(read_back("AES-128-CTR",sample,initial,out,plain,29));
    memcpy(iv,initial,16);
    OK(CALL(mbedtls_aes_crypt_cbc)(&c,MBEDTLS_AES_ENCRYPT,32,iv,plain,out));
    OK(read_back("AES-128-CBC",sample,initial,out,plain,32));
    OK(CALL(mbedtls_aes_setkey_dec)(&c,sample,128));
    CALL(mbedtls_aes_decrypt)(&c,block,out);
    OK(CALL(mbedtls_internal_aes_decrypt)(&c,block,other));
    EXPECT(!memcmp(out,plain,16) && !memcmp(other,plain,16));
    CALL(mbedtls_aes_free)(&c);
    return 0;
}

static int xts(void)
{
    /* aes.c, second 32-byte XTS fixture. */
    static const byte unit[16]={0x33,0x33,0x33,0x33,0x33};
    static const byte result[32]={
        0xc4,0x54,0x18,0x5e,0x6a,0x16,0x93,0x6e,0x39,0x33,0x40,0x38,0xac,0xef,0x83,0x8b,
        0xfb,0x18,0x6f,0xff,0x74,0x80,0xad,0xc4,0x28,0x93,0x82,0xec,0xd6,0xd3,0x94,0xf0
    };
    mbedtls_aes_xts_context c;
    byte key[32],input[32],out[32],back[32];
    memset(key,0x11,16);
    memset(key+16,0x22,16);
    memset(input,0x44,32);
    CALL(mbedtls_aes_xts_init)(&c);
    OK(CALL(mbedtls_aes_xts_setkey_enc)(&c,key,256));
    OK(CALL(mbedtls_aes_crypt_xts)(&c,MBEDTLS_AES_ENCRYPT,32,unit,input,out));
    EXPECT(!memcmp(result,out,32));
    OK(CALL(mbedtls_aes_xts_setkey_dec)(&c,key,256));
    OK(CALL(mbedtls_aes_crypt_xts)(&c,MBEDTLS_AES_DECRYPT,32,unit,out,back));
    EXPECT(!memcmp(back,input,32));
    CALL(mbedtls_aes_xts_free)(&c);
    return 0;
}

static int camellia(void)
{
    static const byte expected[32]={
        0x16,0x07,0xcf,0x49,0x4b,0x36,0xbb,0xf0,0x0d,0xae,0xb0,0xb5,0x03,0xc8,0x31,0xab,
        0xa2,0xf2,0xcf,0x67,0x16,0x29,0xef,0x78,0x40,0xc5,0xa5,0xdf,0xb5,0x07,0x48,0x87
    };
    mbedtls_camellia_context c;
    byte out[32],iv[16],block[16],stream[16];
    size_t off=0;
    CALL(mbedtls_camellia_init)(&c);
    OK(CALL(mbedtls_camellia_setkey_enc)(&c,sample,128));
    OK(CALL(mbedtls_camellia_crypt_ecb)(&c,MBEDTLS_CAMELLIA_ENCRYPT,plain,block));
    memcpy(iv,initial,16);
    OK(CALL(mbedtls_camellia_crypt_cbc)(&c,MBEDTLS_CAMELLIA_ENCRYPT,32,iv,plain,out));
    EXPECT(!memcmp(out,expected,32));
    memcpy(iv,initial,16);
    OK(CALL(mbedtls_camellia_crypt_cfb128)(&c,MBEDTLS_CAMELLIA_ENCRYPT,27,&off,iv,plain,out));
    EXPECT(off==11);
    OK(read_back("CAMELLIA-128-CFB128",sample,initial,out,plain,27));
    memcpy(iv,initial,16);
    off=0;
    OK(CALL(mbedtls_camellia_crypt_ctr)(&c,27,&off,iv,stream,plain,out));
    EXPECT(off==11);
    OK(read_back("CAMELLIA-128-CTR",sample,initial,out,plain,27));
    OK(CALL(mbedtls_camellia_setkey_dec)(&c,sample,128));
    OK(CALL(mbedtls_camellia_crypt_ecb)(&c,MBEDTLS_CAMELLIA_DECRYPT,block,out));
    EXPECT(!memcmp(plain,out,16));
    CALL(mbedtls_camellia_free)(&c);
    return 0;
}

/* The following legacy entry points are exercised solely for compatibility
   with the original exported ABI. Use only des.c's normal public fixture. */
static int des(void)
{
    static const byte key[24]={
        0x01,0x23,0x45,0x67,0x89,0xab,0xcd,0xef,
        0x23,0x45,0x67,0x89,0xab,0xcd,0xef,0x01,
        0x45,0x67,0x89,0xab,0xcd,0xef,0x01,0x23
    };
    static const byte input[8]={0x4e,0x6f,0x77,0x20,0x69,0x73,0x20,0x74};
    static const byte start[8]={0x12,0x34,0x56,0x78,0x90,0xab,0xcd,0xef};
    byte copy[8],iv[8],out[8],block[8];
    mbedtls_des_context c;
    memcpy(copy,key,8);
    CALL(mbedtls_des_key_set_parity)(copy);
    EXPECT(!memcmp(copy,key,8));
    OK(CALL(mbedtls_des_key_check_key_parity)(copy));
    OK(CALL(mbedtls_des_key_check_weak)(copy));
    CALL(mbedtls_des_init)(&c);
    CALL(mbedtls_des_setkey)(c.sk,copy);
    OK(CALL(mbedtls_des_crypt_ecb)(&c,input,block));
    OK(CALL(mbedtls_des_setkey_enc)(&c,key));
    OK(CALL(mbedtls_des_crypt_ecb)(&c,input,out));
    EXPECT(!memcmp(out,block,8));
    memcpy(iv,start,8);
    OK(CALL(mbedtls_des_crypt_cbc)(&c,MBEDTLS_DES_ENCRYPT,8,iv,input,out));
    OK(read_back("DES-CBC",key,start,out,input,8));
    OK(CALL(mbedtls_des_setkey_dec)(&c,key));
    OK(CALL(mbedtls_des_crypt_ecb)(&c,block,out));
    EXPECT(!memcmp(out,input,8));
    CALL(mbedtls_des_free)(&c);
    mbedtls_des3_context triple;
    CALL(mbedtls_des3_init)(&triple);
    for (int count=2;count<=3;count++) {
        if (count==2) OK(CALL(mbedtls_des3_set2key_enc)(&triple,key));
        else OK(CALL(mbedtls_des3_set3key_enc)(&triple,key));
        OK(CALL(mbedtls_des3_crypt_ecb)(&triple,input,block));
        memcpy(iv,start,8);
        OK(CALL(mbedtls_des3_crypt_cbc)(&triple,MBEDTLS_DES_ENCRYPT,8,iv,input,out));
        OK(read_back(count==2 ? "DES-EDE-CBC" : "DES-EDE3-CBC",key,start,out,input,8));
        if (count==2) OK(CALL(mbedtls_des3_set2key_dec)(&triple,key));
        else OK(CALL(mbedtls_des3_set3key_dec)(&triple,key));
        OK(CALL(mbedtls_des3_crypt_ecb)(&triple,block,out));
        EXPECT(!memcmp(out,input,8));
    }
    CALL(mbedtls_des3_free)(&triple);
    return 0;
}

static int blowfish(void)
{
    mbedtls_blowfish_context c;
    byte iv[8],stream[8],out[32],back[8];
    size_t off=0;
    CALL(mbedtls_blowfish_init)(&c);
    OK(CALL(mbedtls_blowfish_setkey)(&c,sample,128));
    OK(CALL(mbedtls_blowfish_crypt_ecb)(&c,MBEDTLS_BLOWFISH_ENCRYPT,plain,out));
    OK(CALL(mbedtls_blowfish_crypt_ecb)(&c,MBEDTLS_BLOWFISH_DECRYPT,out,back));
    EXPECT(!memcmp(back,plain,8));
    memcpy(iv,initial,8);
    OK(CALL(mbedtls_blowfish_crypt_cbc)(&c,MBEDTLS_BLOWFISH_ENCRYPT,32,iv,plain,out));
    OK(read_back("BLOWFISH-CBC",sample,initial,out,plain,32));
    memcpy(iv,initial,8);
    OK(CALL(mbedtls_blowfish_crypt_cfb64)(&c,MBEDTLS_BLOWFISH_ENCRYPT,23,&off,iv,plain,out));
    EXPECT(off==7);
    OK(read_back("BLOWFISH-CFB64",sample,initial,out,plain,23));
    memcpy(iv,initial,8);
    off=0;
    OK(CALL(mbedtls_blowfish_crypt_ctr)(&c,23,&off,iv,stream,plain,out));
    EXPECT(off==7);
    OK(read_back("BLOWFISH-CTR",sample,initial,out,plain,23));
    CALL(mbedtls_blowfish_free)(&c);
    return 0;
}

static int arc4(void)
{
    /* arc4.c, first test case, split at byte 3. */
    static const byte sample8[8]={0x01,0x23,0x45,0x67,0x89,0xab,0xcd,0xef};
    static const byte expected[8]={0x75,0xb7,0x87,0x80,0x99,0xe0,0xc5,0x96};
    mbedtls_arc4_context c;
    byte out[8],back[8];
    CALL(mbedtls_arc4_init)(&c);
    CALL(mbedtls_arc4_setup)(&c,sample8,8);
    OK(CALL(mbedtls_arc4_crypt)(&c,3,sample8,out));
    OK(CALL(mbedtls_arc4_crypt)(&c,5,sample8+3,out+3));
    EXPECT(!memcmp(out,expected,8));
    CALL(mbedtls_arc4_setup)(&c,sample8,8);
    OK(CALL(mbedtls_arc4_crypt)(&c,8,out,back));
    EXPECT(!memcmp(back,sample8,8));
    CALL(mbedtls_arc4_free)(&c);
    return 0;
}

static int xtea(void)
{
    /* xtea.c, first ECB fixture, plus a CBC round trip. */
    static const byte input[8]={'A','B','C','D','E','F','G','H'};
    static const byte expected[8]={0x49,0x7d,0xf3,0xd0,0x72,0x61,0x2c,0xb5};
    mbedtls_xtea_context c;
    byte iv[8],out[32],back[32];
    CALL(mbedtls_xtea_init)(&c);
    CALL(mbedtls_xtea_setup)(&c,initial);
    OK(CALL(mbedtls_xtea_crypt_ecb)(&c,MBEDTLS_XTEA_ENCRYPT,input,out));
    EXPECT(!memcmp(out,expected,8));
    memcpy(iv,initial,8);
    OK(CALL(mbedtls_xtea_crypt_cbc)(&c,MBEDTLS_XTEA_ENCRYPT,32,iv,plain,out));
    memcpy(iv,initial,8);
    OK(CALL(mbedtls_xtea_crypt_cbc)(&c,MBEDTLS_XTEA_DECRYPT,32,iv,out,back));
    EXPECT(!memcmp(plain,back,32));
    CALL(mbedtls_xtea_free)(&c);
    return 0;
}

int main(void)
{
    OK(authenticated());
    OK(aes());
    OK(xts());
    OK(camellia());
    OK(des());
    OK(blowfish());
    OK(arc4());
    OK(xtea());
    puts("Cipher one-shot and streaming interfaces OK");
    return 0;
}
