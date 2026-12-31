/* KTCC command-line front end for diamond's Kolibri LZMA encoder.
   Use the desktop packer's candidate selection, shared branch filters,
   private workspace and transactional file writer without its GUI. */
#include <stdio.h>
#include <string.h>
#include <kolibri.h>
#define native_call k64_call
#include "pack.h"

static const char unpacked[]="Unpacked successful";

static const char *unpack_file(Byte *in,unsigned bytes,const char *dest)
{
    if (bytes<16 || load32(in)!=0x4b43504b) return "File is not packed.";
    unsigned size=load32(in+4),method=load32(in+8);
    if (!size || (method!=1 && method!=65 && method!=129)) return "Unknown packing method.";
    unsigned footer=method==1 ? 0 : 5;
    if (bytes<16+footer) return "File is damaged.";
    if (size>FILE_LIMIT) return "Unpacked file too large.";
    Byte *out=workspace(size);
    if (!out) return "Not enough memory.";

    /* The stream starts at the high zero byte of method. KPCK stores
       the next word reversed. BoxLib's TextEditor archive supplies
       the checked 7-Zip decode_kp also used by the desktop packer. */
    store32(in+12,__builtin_bswap32(load32(in+12)));
    if (!decode_kp(out,size,in+11,bytes-11-footer)) return "File is damaged.";
    if (footer && !restore(out,size,method==129,load32(in+bytes-5),in[bytes-1]))
        return "File is damaged.";
    return save(dest,out,size) ? unpacked : "Cannot save output file.";
}

static int usage(int status)
{
    puts("Usage: kpack [--nologo] [-d] [--] infile [outfile]");
    puts("Pack in place if outfile is omitted. Use -d or --unpack to decompress.");
    return status;
}

int main(int argc,char **argv)
{
    const char *input=NULL,*output=NULL;
    int logo=1,unpack=0,options=1;
    for (int i=1;i<argc;++i) {
        const char *s=argv[i];
        if (options && s[0]=='-') {
            if (!strcmp(s,"--nologo")) logo=0;
            else if (!strcmp(s,"-d") || !strcmp(s,"--unpack")) unpack=1;
            else if (!strcmp(s,"--")) options=0;
            else if (!strcmp(s,"--help") || !strcmp(s,"-h")) return usage(0);
            else return usage(2);
        } else if (!*s) return usage(2);
        else if (!input) input=s;
        else if (!output) output=s;
        else return usage(2);
    }
    if (!input) return usage(2);
    if (logo) {
        puts("KPack - Kolibri Packer");
        puts("Uses LZMA v4.32 compression library");
    }
    const char *message=process_file(input,output ? output : input,unpack ? unpack_file : pack_file);
    puts(message);
    return message==ratio_message || message==unpacked ? 0 : 1;
}
