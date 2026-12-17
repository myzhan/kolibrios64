// Ported from programs/develop/libraries/base64/base64.c, Albom, 2010.
// Preserve the original sextet packing and string terminator, even for
// binary payloads. Never read or write a padded byte beyond the input.
#include "base64.h"

static const char base64_table[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/=";

int base64_encode(const char inp[], char outp[], int len)
{
    if (len < 0 || len > (0x7fffffff/4)*3) return -1;
    int j=-1;
    for (int i=0;i<len;i+=3) {
        unsigned char chr[3];
        chr[0]=(unsigned char)inp[i];
        chr[1]=i+1<len?(unsigned char)inp[i+1]:0;
        chr[2]=i+2<len?(unsigned char)inp[i+2]:0;

        outp[++j] = base64_table[ chr[0]>>2 ];
        outp[++j] = base64_table[ ((chr[0] & 3) << 4) | (chr[1] >> 4) ];
        outp[++j] = base64_table[ ((chr[1] & 15) << 2) | (chr[2] >> 6) ];
        outp[++j] = base64_table[ chr[2] & 63 ];
    }
    switch (len%3) {
        case 1: outp[j-1] = outp[j] = '='; break;
        case 2: outp[j] = '='; break;
    }
    outp[j+1] = 0;
    return j+1;
}

static int sextet(unsigned char ch) {
    if(ch>='A' && ch<='Z') return ch-'A';
    if(ch>='a' && ch<='z') return ch-'a'+26;
    if(ch>='0' && ch<='9') return ch-'0'+52;
    return ch=='+'?62:ch=='/'?63:-1;
}

int base64_decode(const char inp[], char outp[], int len)
{
    if (len<0) return -1;
    int j=-1,n=0,k=0;
    unsigned char chr[4];
    for (int i=0;i<len;i++) {
        unsigned char ch=inp[i];
        if (ch==' ' || (ch>=9 && ch<=13)) continue;
        if (n==4) return -1; // Data after a padded quartet.
        if (ch=='=') {
            if(n<2) return -1;
            k++;
            chr[n++]=0;
        } else {
            int digit=sextet(ch);
            if(k || digit<0) return -1;
            chr[n++]=digit;
        }
        if(n<4) continue;
        if((k==2 && (chr[1]&15)) || (k==1 && (chr[2]&3))) return -1;
        outp[++j] = ((chr[0] << 2) | (chr[1] >> 4));
        if(k<2) outp[++j] = ((chr[1] << 4) | (chr[2] >> 2));
        if(!k) outp[++j] = ((chr[2] & 0x03) << 6) | (chr[3] & 0x3f);
        if(!k) n=0;
    }
    if(n && n!=4) return -1;
    outp[j+1] = 0;
    return j+1;
}
